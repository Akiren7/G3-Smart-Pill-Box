// =============================================================================
// G3 Smart Pill Box - CAREGIVER STATION (Arduino Uno #2, connected to the PC)
// COM0454 Embedded Systems, Fall 2026
//
// What this unit does:
//   - receives the events of the Patient Unit over the wired serial link
//     (dose due / taken / missed, vital signs, alerts, heartbeat every 10 s)
//   - shows the link status, the clock and the last event on the LCD
//   - LEDs: green = OK, yellow = dose due, red = alarm; buzzer for alarms
//   - buttons: ACK (acknowledge alarm), UNLOCK (remote unlock of a missed
//     dose), MUTE (silence the buzzer for 5 minutes)
//   - shows "LINK LOST" if no message arrives for 30 seconds
//   - forwards every event to the PC dashboard as a JSON line and executes
//     the PC commands (CMD TIME / DEMO / UNLOCK / SCHED / STATUS / RESET)
//
// Files:
//   config.h      pins, timings, LCD settings
//   protocol.h    message format shared with the patient unit
//   link.*        serial link with checksum, ACK and retries
//   alarms.*      LEDs and buzzer, beeper.* buzzer patterns
//   pc_bridge.*   JSON output and command input (cmd_parser.*)
//   lcd_panel.*   LCD driver (finds the I2C address by itself)
//
// Rules: no delay() in the main loop, no String objects, texts in flash (F()).
// =============================================================================
#include "config.h"
#include "protocol.h"
#include "link.h"
#include "lcd_panel.h"
#include "alarms.h"
#include "pc_bridge.h"

// ---------------------------------------------------------------------------
// What the station knows about the patient unit
// ---------------------------------------------------------------------------
uint8_t doseState[NUM_COMPARTMENTS]  = {ST_LOCKED, ST_LOCKED, ST_LOCKED};
uint8_t doseHour[NUM_COMPARTMENTS]   = {8, 13, 20};
uint8_t doseMinute[NUM_COMPARTMENTS] = {0, 0, 0};
int8_t  lastMissed = -1;              // compartment of the last missed dose (for UNLOCK)

enum LinkState : uint8_t { LINK_WAIT, LINK_OK, LINK_LOST };
LinkState linkState = LINK_WAIT;      // WAIT = nothing received yet since start-up
bool heardPatient = false;

// ---------------------------------------------------------------------------
// Station clock: set by the PC (CMD TIME) or taken from the patient heartbeat
// ---------------------------------------------------------------------------
uint32_t clockBase = 0;               // local unix time received
uint32_t clockBaseMs = 0;             // millis() at that moment

uint32_t stationNow() {
  if (clockBase == 0) return 0;
  return clockBase + (millis() - clockBaseMs) / 1000UL;
}

void setStationClock(uint32_t t) {
  clockBase = t;
  clockBaseMs = millis();
}

// ---------------------------------------------------------------------------
// LCD texts
// ---------------------------------------------------------------------------
char eventText[17] = "";              // last event, e.g. "Morning: TAKEN"
char vitalsText[17] = "";             // vital signs of the last event, e.g. "HR 78  SpO2 97%"
char messageText[17] = "";            // short button feedback
uint32_t messageUntil = 0;
uint32_t lastDisplay = 0;
uint32_t lastStatusJson = 0;

// Short state names that fit on the LCD next to the compartment name
const __FlashStringHelper* shortState(uint8_t s) {
  switch (s) {
    case ST_LOCKED:      return F("LOCKED");
    case ST_DUE:         return F("DUE");
    case ST_OPENED:      return F("OPENED");
    case ST_MEASURING:   return F("MEASURE");
    case ST_TAKEN:       return F("TAKEN");
    case ST_MISSED:      return F("MISSED!");
    case ST_LATE_WINDOW: return F("LATE");      // late window opened by the caregiver
    case ST_TAKEN_LATE:  return F("LATE OK");   // taken in the late window
    default:             return F("?");
  }
}

void setEvent(uint8_t c) {
  snprintf_P(eventText, sizeof(eventText), PSTR("%S: %S"),
             (PGM_P)compartmentName(c), (PGM_P)shortState(doseState[c]));
}

void setVitals(uint8_t hr, uint8_t spo2) {
  if (hr == 0) vitalsText[0] = '\0';   // not measured
  else snprintf_P(vitalsText, sizeof(vitalsText), PSTR("HR %u  SpO2 %u%%"), hr, spo2);
}

void showMessage(const char* text) {
  strncpy(messageText, text, 16);
  messageText[16] = '\0';
  messageUntil = millis() + MESSAGE_MS;
}

void updateDisplay() {
  uint32_t now = millis();
  if (now - lastDisplay < DISPLAY_MS) return;
  lastDisplay = now;

  char l1[17], l2[17];
  // Line 1: link status + clock, e.g. "LINK OK    14:05"
  PGM_P link = (linkState == LINK_OK)   ? PSTR("LINK OK   ")
             : (linkState == LINK_LOST) ? PSTR("LINK LOST!")
                                        : PSTR("LINK WAIT ");
  uint32_t t = stationNow();
  if (t) snprintf_P(l1, sizeof(l1), PSTR("%S %02u:%02u"), link, (uint8_t)((t / 3600) % 24), (uint8_t)((t / 60) % 60));
  else   snprintf_P(l1, sizeof(l1), PSTR("%S --:--"), link);

  // Line 2: button feedback, link warning, or the last event (alternating with vital signs)
  if ((int32_t)(messageUntil - now) > 0)        strcpy(l2, messageText);
  else if (linkState == LINK_LOST)              strcpy_P(l2, PSTR("Check link cable"));
  else if (eventText[0] == '\0')                strcpy_P(l2, linkState == LINK_OK ? PSTR("No events yet") : PSTR("Waiting patient"));
  else if (vitalsText[0] && (now / EVENT_ALTERNATE_MS) % 2) strcpy(l2, vitalsText);
  else                                          strcpy(l2, eventText);

  LcdPanel::show(l1, l2);
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------
bool anyState(uint8_t a, uint8_t b = 0xFF, uint8_t c = 0xFF, uint8_t d = 0xFF) {
  for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
    uint8_t s = doseState[i];
    if (s == a || s == b || s == c || s == d) return true;
  }
  return false;
}

void sendTimeToPatient() {
  Message m = makeMessage(CMD_SET_TIME);
  m.timestamp = stationNow();
  Link::sendReliable(m);
}

PGM_P linkName() {
  return linkState == LINK_OK ? PSTR("OK") : linkState == LINK_LOST ? PSTR("LOST") : PSTR("WAIT");
}

// {"type":"HEARTBEAT","link":"OK","states":[0,0,0],"ts":...}
void printHeartbeatJson() {
  Pc::event(F("HEARTBEAT"));
  Pc::fieldText(F("link"), (const __FlashStringHelper*)linkName());
  Pc::fieldStates(doseState);
  Pc::field(F("alarms"), Alarms::active());
  Pc::field(F("muted"), Alarms::muted());
  Pc::end(stationNow());
}

// Answer to CMD STATUS: everything the station knows
void printStatusJson() {
  Pc::event(F("STATUS"));
  Pc::fieldText(F("link"), (const __FlashStringHelper*)linkName());
  Pc::fieldStates(doseState);
  for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
    static const char key0[] PROGMEM = "sched1";
    static const char key1[] PROGMEM = "sched2";
    static const char key2[] PROGMEM = "sched3";
    PGM_P k = i == 0 ? key0 : i == 1 ? key1 : key2;
    Pc::fieldTime((const __FlashStringHelper*)k, doseHour[i], doseMinute[i]);
  }
  Pc::field(F("alarms"), Alarms::active());
  Pc::field(F("muted"), Alarms::muted());
  Pc::end(stationNow());
}

// ---------------------------------------------------------------------------
// Messages from the patient unit
// ---------------------------------------------------------------------------
void onPatientMessage(const Message& m) {
  heardPatient = true;
  uint8_t c = m.compartment;
  if (m.type != MSG_HEARTBEAT && c >= NUM_COMPARTMENTS) return;   // invalid compartment

  switch (m.type) {
    case MSG_HEARTBEAT: {
      for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) doseState[i] = unpackState(m.heartRate, i);
      // Keep both clocks equal: the station restarted -> take the patient time,
      // the patient restarted or drifted -> send our time
      uint32_t mine = stationNow();
      if (mine == 0) {
        if (m.timestamp) setStationClock(m.timestamp);
      } else {
        uint32_t diff = m.timestamp > mine ? m.timestamp - mine : mine - m.timestamp;
        if (m.timestamp == 0 || diff > CLOCK_TOLERANCE_S) sendTimeToPatient();
      }
      break;
    }

    case MSG_DOSE_DUE:
      doseState[c] = ST_DUE;
      setEvent(c);
      vitalsText[0] = '\0';
      Alarms::infoBeep();
      Pc::event(F("DOSE_DUE"));
      Pc::field(F("comp"), c + 1);
      Pc::end(stationNow());
      break;

    case MSG_STATE:
      doseState[c] = m.state;
      setEvent(c);
      if (m.state == ST_LATE_WINDOW) Alarms::clear(ALARM_MISSED);
      Pc::event(F("STATE"));
      Pc::field(F("comp"), c + 1);
      Pc::field(F("state"), m.state);
      Pc::fieldText(F("name"), stateName(m.state));
      Pc::end(stationNow());
      break;

    case MSG_VITALS:
      setVitals(m.heartRate, m.spo2);
      Pc::event(F("VITALS"));
      Pc::field(F("comp"), c + 1);
      Pc::field(F("hr"), m.heartRate);
      Pc::field(F("spo2"), m.spo2);
      Pc::end(stationNow());
      break;

    case MSG_DOSE_TAKEN:
      doseState[c] = m.state;
      setEvent(c);
      setVitals(m.heartRate, m.spo2);
      Pc::event(F("DOSE_TAKEN"));
      Pc::field(F("comp"), c + 1);
      Pc::field(F("late"), m.state == ST_TAKEN_LATE ? 1 : 0);
      Pc::field(F("hr"), m.heartRate);
      Pc::field(F("spo2"), m.spo2);
      Pc::end(stationNow());
      break;

    case MSG_DOSE_MISSED:
      doseState[c] = ST_MISSED;
      lastMissed = c;
      setEvent(c);
      vitalsText[0] = '\0';
      Alarms::raise(ALARM_MISSED);
      Pc::event(F("DOSE_MISSED"));
      Pc::field(F("comp"), c + 1);
      Pc::end(stationNow());
      break;

    case MSG_VITAL_ALERT:
      snprintf_P(eventText, sizeof(eventText), PSTR("VITAL! HR%u S%u"), m.heartRate, m.spo2);
      vitalsText[0] = '\0';
      Alarms::raise(ALARM_VITAL);
      Pc::event(F("ALERT"));
      Pc::fieldText(F("kind"), F("VITAL"));
      Pc::field(F("comp"), c + 1);
      Pc::field(F("hr"), m.heartRate);
      Pc::field(F("spo2"), m.spo2);
      Pc::end(stationNow());
      break;

    case MSG_TAMPER:
      snprintf_P(eventText, sizeof(eventText), PSTR("TAMPER! %S"), (PGM_P)compartmentName(c));
      vitalsText[0] = '\0';
      Alarms::raise(ALARM_TAMPER);
      Pc::event(F("ALERT"));
      Pc::fieldText(F("kind"), F("TAMPER"));
      Pc::field(F("comp"), c + 1);
      Pc::end(stationNow());
      break;

    case MSG_SCHEDULE:
      doseHour[c] = m.hour;
      doseMinute[c] = m.minute;
      Pc::event(F("SCHED"));
      Pc::field(F("comp"), c + 1);
      Pc::fieldTime(F("time"), m.hour, m.minute);
      Pc::end(stationNow());
      break;

    default:
      break;
  }
}

// ---------------------------------------------------------------------------
// Link supervision: LINK LOST after LINK_TIMEOUT_MS without any message
// ---------------------------------------------------------------------------
void updateLinkState() {
  bool fresh = millis() - Link::lastRxMillis() < LINK_TIMEOUT_MS;
  if (heardPatient && fresh && linkState != LINK_OK) {
    linkState = LINK_OK;
    Alarms::clear(ALARM_LINK);
    Link::sendReliable(makeMessage(CMD_STATUS_REQUEST));   // refresh states and schedule
    Pc::event(F("LINK"));
    Pc::fieldText(F("status"), F("OK"));
    Pc::end(stationNow());
  } else if (!fresh && linkState != LINK_LOST) {
    linkState = LINK_LOST;
    Alarms::raise(ALARM_LINK);
    Pc::event(F("LINK"));
    Pc::fieldText(F("status"), F("LOST"));
    Pc::end(stationNow());
  }
}

// ---------------------------------------------------------------------------
// Commands from the PC
// ---------------------------------------------------------------------------
void handlePcCommand(Message& cmd) {
  bool linkOk = (linkState == LINK_OK);
  switch (cmd.type) {
    case CMD_SET_TIME:
      setStationClock(cmd.timestamp);
      if (linkOk) Link::sendReliable(cmd);   // otherwise sent after the next heartbeat
      Pc::ok();
      break;

    case CMD_STATUS_REQUEST:
      printStatusJson();
      if (linkOk) Link::sendReliable(cmd);
      Pc::ok();
      break;

    case CMD_REMOTE_UNLOCK:
      if (!linkOk) { Pc::error(F("link lost")); break; }
      if (doseState[cmd.compartment] != ST_MISSED) { Pc::error(F("dose is not missed")); break; }
      Link::sendReliable(cmd);
      Alarms::clear(ALARM_MISSED);
      Pc::ok();
      break;

    default:   // CMD_DEMO_TRIGGER, CMD_SET_SCHEDULE, CMD_RESET_DAY
      if (!linkOk) { Pc::error(F("link lost")); break; }
      Link::sendReliable(cmd);
      Pc::ok();
      break;
  }
}

void readPcCommands() {
  Message cmd;
  bool valid = false;
  const __FlashStringHelper* err = nullptr;
  if (!Pc::readCommand(cmd, valid, err)) return;
  if (valid) handlePcCommand(cmd);
  else Pc::error(err);
}

// ---------------------------------------------------------------------------
// Buttons (to GND, internal pull-ups, debounced)
// ---------------------------------------------------------------------------
struct Button {
  uint8_t  pin;
  bool     pressed;       // debounced state
  bool     lastRaw;
  uint32_t changedAt;
};
Button buttons[3] = {
  {BTN_ACK_PIN, false, false, 0},
  {BTN_UNLOCK_PIN, false, false, 0},
  {BTN_MUTE_PIN, false, false, 0},
};

void onAckButton() {
  bool had = Alarms::acknowledgeAll();
  char text[17];
  strcpy_P(text, had ? PSTR("Alarm cleared") : PSTR("No alarm"));
  showMessage(text);
  Pc::event(F("BUTTON"));
  Pc::fieldText(F("name"), F("ACK"));
  Pc::end(stationNow());
}

void onUnlockButton() {
  // Unlock the last missed compartment, or any missed one
  int8_t c = -1;
  if (lastMissed >= 0 && doseState[lastMissed] == ST_MISSED) c = lastMissed;
  for (uint8_t i = 0; i < NUM_COMPARTMENTS && c < 0; i++) if (doseState[i] == ST_MISSED) c = i;

  char text[17];
  if (c < 0) {
    strcpy_P(text, PSTR("No missed dose"));
  } else if (linkState != LINK_OK) {
    strcpy_P(text, PSTR("Link lost!"));
  } else {
    Link::sendReliable(makeMessage(CMD_REMOTE_UNLOCK, c));
    Alarms::clear(ALARM_MISSED);
    snprintf_P(text, sizeof(text), PSTR("Unlocking lid %u"), c + 1);
  }
  showMessage(text);
  Pc::event(F("BUTTON"));
  Pc::fieldText(F("name"), F("UNLOCK"));
  Pc::field(F("comp"), c + 1);   // 0 = nothing to unlock
  Pc::end(stationNow());
}

void onMuteButton() {
  bool mute = !Alarms::muted();   // second press turns the sound back on
  Alarms::setMuted(mute);
  char text[17];
  if (mute) snprintf_P(text, sizeof(text), PSTR("Muted %lu min"), MUTE_MS / 60000UL);
  else strcpy_P(text, PSTR("Sound on"));
  showMessage(text);
  Pc::event(F("BUTTON"));
  Pc::fieldText(F("name"), F("MUTE"));
  Pc::field(F("muted"), mute);
  Pc::end(stationNow());
}

void readButtons() {
  uint32_t now = millis();
  for (uint8_t i = 0; i < 3; i++) {
    Button& b = buttons[i];
    bool raw = digitalRead(b.pin) == LOW;
    if (raw != b.lastRaw) { b.lastRaw = raw; b.changedAt = now; }
    if (now - b.changedAt < BUTTON_DEBOUNCE_MS || raw == b.pressed) continue;
    b.pressed = raw;
    if (!raw) continue;                 // act on press, not on release
    if (i == 0) onAckButton();
    else if (i == 1) onUnlockButton();
    else onMuteButton();
  }
}

// ---------------------------------------------------------------------------
void setup() {
  Pc::begin();
  for (uint8_t i = 0; i < 3; i++) pinMode(buttons[i].pin, INPUT_PULLUP);
  randomSeed(analogRead(A3) ^ micros());     // random start for message numbers
  Alarms::begin();
  bool lcdFound = LcdPanel::begin(F("G3 Caregiver"));
  Link::begin(onPatientMessage);

  Pc::event(F("BOOT"));
  Pc::fieldText(F("unit"), F("STATION"));
  Pc::field(F("lcd"), lcdFound ? LcdPanel::address() : 0);
  Pc::end(0);

  // Ask the patient unit for its states and schedule
  Link::sendReliable(makeMessage(CMD_STATUS_REQUEST));
}

void loop() {
  Link::update();          // receive patient messages, ACKs, retries
  updateLinkState();
  readPcCommands();
  readButtons();

  bool linkOk = linkState == LINK_OK;
  Alarms::update(linkOk, linkState == LINK_LOST,
                 anyState(ST_DUE, ST_OPENED, ST_MEASURING, ST_LATE_WINDOW),
                 anyState(ST_MISSED));
  updateDisplay();

  if (millis() - lastStatusJson >= STATUS_JSON_MS) {   // regular status line for the PC
    lastStatusJson = millis();
    printHeartbeatJson();
  }
}
