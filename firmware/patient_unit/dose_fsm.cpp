// =============================================================================
// dose_fsm.cpp - Dose state machine (see dose_fsm.h for the diagram)
// =============================================================================
#include "dose_fsm.h"
#include "config.h"
#include "protocol.h"
#include "hardware.h"
#include "schedule.h"
#include "link.h"
#include "display.h"

namespace {
  struct Compartment {
    uint8_t  state;
    uint32_t since;          // millis() when the current state was entered
    uint32_t lastReminder;   // last reminder beep (DUE / LATE_WINDOW)
    uint32_t fingerSince;    // when the finger was placed (MEASURING)
    uint32_t closedSince;    // when the lid closed (OPENED / MEASURING), 0 = open
    uint32_t openSince;      // when a locked lid started to look open, 0 = closed
    bool     sawClosed;      // DUE / LATE_WINDOW: the lid was seen closed since the dose started
    bool     late;           // this intake comes from the late window
    bool     measured;       // vital signs measured for this intake
    uint8_t  hr;             // measured heart rate, 0 = not measured
    uint8_t  sp;             // measured SpO2, 0 = not measured
    bool     tamperReported; // TAMPER sent for the current forced opening
  };

  Compartment comp[NUM_COMPARTMENTS];
  int16_t lastMinute = -1;   // last minute of the day that was checked for dose times

  bool isUnlockedState(uint8_t s) {
    return s == ST_DUE || s == ST_OPENED || s == ST_MEASURING || s == ST_LATE_WINDOW;
  }

  // Sends an event about compartment i to the Caregiver Station (with ACK + retry)
  void sendToStation(uint8_t type, uint8_t i) {
    Message m = makeMessage(type, i);
    m.state = comp[i].state;
    m.heartRate = comp[i].hr;
    m.spo2 = comp[i].sp;
    m.timestamp = Schedule::now();
    Link::sendReliable(m);
  }

  void clearIntake(Compartment& c) {
    c.measured = false;
    c.hr = 0;
    c.sp = 0;
  }

  // Moves compartment i to a new state and performs the actions of that state
  void enter(uint8_t i, uint8_t newState) {
    Compartment& c = comp[i];
    uint8_t oldState = c.state;
    c.state = newState;
    c.since = millis();
    c.closedSince = 0;
    c.fingerSince = 0;
    c.openSince = 0;
    c.sawClosed = false;
    Schedule::saveState(i, newState);          // keep it after a power cut
    Leds::set(i, isUnlockedState(newState));   // LED on while the lid may be opened

    Serial.print(F("[FSM] "));
    Serial.print(compartmentName(i));
    Serial.print(F(": "));
    Serial.print(stateName(oldState));
    Serial.print(F(" -> "));
    Serial.println(stateName(newState));

    if ((newState == ST_DUE || newState == ST_LATE_WINDOW) && Lids::isOpen(i)) {
      Serial.print(F("[FSM] "));
      Serial.print(compartmentName(i));
      Serial.println(F(": lid looks open already, close it first (too much light? see CMD STATUS)"));
    }

    char l1[17], l2[17];   // LCD lines for short messages
    switch (newState) {
      case ST_LOCKED:
        Locks::lock(i);
        c.late = false;
        c.tamperReported = false;
        clearIntake(c);
        sendToStation(MSG_STATE, i);
        break;

      case ST_DUE:
        Locks::unlock(i);
        c.late = false;
        clearIntake(c);
        c.lastReminder = millis();
        Audio::say(AUD_DOSE_TIME, i);
        sendToStation(MSG_DOSE_DUE, i);
        break;

      case ST_LATE_WINDOW:
        Locks::unlock(i);
        c.late = true;
        clearIntake(c);
        c.lastReminder = millis();
        Audio::say(AUD_UNLOCKED, i);
        sendToStation(MSG_STATE, i);
        break;

      case ST_OPENED:
        Audio::say(AUD_PLACE_FINGER, i);
        sendToStation(MSG_STATE, i);
        break;

      case ST_MEASURING:
        c.fingerSince = millis();
        sendToStation(MSG_STATE, i);
        break;

      case ST_TAKEN:
      case ST_TAKEN_LATE:
        Locks::lock(i);
        c.tamperReported = false;
        Audio::say(AUD_TAKEN, i);
        sendToStation(MSG_DOSE_TAKEN, i);
        strcpy_P(l1, PSTR("Dose taken"));
        strcpy_P(l2, PSTR("Thank you!"));
        Display::flash(l1, l2, 3000);
        break;

      case ST_MISSED:
        Locks::lock(i);
        c.tamperReported = false;
        Audio::say(AUD_MISSED, i);
        sendToStation(MSG_DOSE_MISSED, i);
        snprintf_P(l1, sizeof(l1), PSTR("Missed dose %u"), i + 1);
        strcpy_P(l2, PSTR("Caregiver called"));
        Display::flash(l1, l2, 4000);
        break;
    }
  }

  // Time since a stamp. Stamps are stored as "now | 1" (0 means "not set"),
  // so a stamp can be 1 ms ahead of millis(). Count that as 0 ms: the unsigned
  // "now - stamp" would be about 49 days and end every wait at once.
  uint32_t elapsedSince(uint32_t stamp, uint32_t now) {
    int32_t d = (int32_t)(now - stamp);
    return d > 0 ? (uint32_t)d : 0;
  }

  // True when the lid has been closed for LOCK_DELAY_MS (so it can be locked)
  bool lidClosedLongEnough(Compartment& c, bool open, uint32_t now) {
    if (open) { c.closedSince = 0; return false; }
    if (c.closedSince == 0) { c.closedSince = now | 1; return false; }   // |1: never 0
    return elapsedSince(c.closedSince, now) >= LOCK_DELAY_MS;
  }

  void finishMeasurement(uint8_t i) {
    Compartment& c = comp[i];
    c.measured = true;
    c.hr = Vitals::heartRate();
    c.sp = Vitals::spo2();
    Serial.print(F("[VITALS] HR "));
    Serial.print(c.hr);
    Serial.print(F(" bpm, SpO2 "));
    Serial.print(c.sp);
    Serial.println('%');
    Audio::say(AUD_MEASURE_DONE, i);
    sendToStation(MSG_VITALS, i);
    if (Vitals::abnormal(c.hr, c.sp)) {
      Serial.println(F("[VITALS] abnormal -> alert"));
      sendToStation(MSG_VITAL_ALERT, i);
    }
  }

  // A locked compartment stayed bright: someone opened it by force
  void checkTamper(uint8_t i, bool open, uint32_t now) {
    Compartment& c = comp[i];
    if (!open) { c.tamperReported = false; c.openSince = 0; return; }
    if (c.tamperReported || Locks::moving(i) || now - c.since < TAMPER_GRACE_MS) return;
    if (c.openSince == 0) { c.openSince = now | 1; return; }   // |1: never 0
    if (elapsedSince(c.openSince, now) < TAMPER_CONFIRM_MS) return;   // a short shadow is not a tamper
    c.tamperReported = true;
    Serial.print(F("[FSM] TAMPER on "));
    Serial.println(compartmentName(i));
    Audio::say(AUD_LOCKED, i);
    sendToStation(MSG_TAMPER, i);
    char l1[17], l2[17];
    snprintf_P(l1, sizeof(l1), PSTR("Lid %u is locked"), i + 1);
    strcpy_P(l2, PSTR("Not time yet!"));
    Display::flash(l1, l2, 3000);
  }

  // New calendar day: yesterday's finished doses become LOCKED (ready for today)
  void startNewDay(uint16_t day) {
    Serial.println(F("[FSM] new day"));
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      uint8_t s = comp[i].state;
      if (s != ST_LOCKED && !isUnlockedState(s)) enter(i, ST_LOCKED);
    }
    Schedule::saveDay(day);
  }
}

namespace Doses {
  void begin() {
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      uint8_t s = Schedule::savedState(i);
      // A restart in the middle of a dose: never allow the dose twice
      if (s == ST_DUE || s == ST_LATE_WINDOW) s = ST_MISSED;
      if (s == ST_OPENED || s == ST_MEASURING) s = ST_TAKEN;
      if (s > ST_TAKEN_LATE) s = ST_LOCKED;   // unknown value in EEPROM
      Schedule::saveState(i, s);

      Compartment& c = comp[i];
      memset(&c, 0, sizeof(c));
      c.state = s;
      c.since = millis();
      Leds::set(i, false);
      Serial.print(F("[FSM] "));
      Serial.print(compartmentName(i));
      Serial.print(F(" restored as "));
      Serial.println(stateName(s));
    }
    // The servos are locked by Locks::begin()
  }

  void update() {
    uint32_t now = millis();
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      Compartment& c = comp[i];
      bool open = Lids::isOpen(i);

      switch (c.state) {
        case ST_DUE:
        case ST_LATE_WINDOW: {
          uint32_t window = (c.state == ST_DUE) ? DOSE_WINDOW_MS : LATE_WINDOW_MS;
          if (!open) c.sawClosed = true;
          if (open && c.sawClosed) {
            enter(i, ST_OPENED);                       // the patient opened the right lid
                                                       // (a lid that was already bright must close first)
          } else if (now - c.since >= window) {
            enter(i, ST_MISSED);                       // too late
          } else if (now - c.lastReminder >= DUE_REMINDER_MS) {
            c.lastReminder = now;                      // remind again
            Audio::say(c.state == ST_DUE ? AUD_DOSE_TIME : AUD_UNLOCKED, i);
          }
          break;
        }

        case ST_OPENED:
          if (lidClosedLongEnough(c, open, now)) {
            enter(i, c.late ? ST_TAKEN_LATE : ST_TAKEN);   // closed without measuring
          } else if (Vitals::fingerPresent()) {
            enter(i, ST_MEASURING);
          }
          break;

        case ST_MEASURING:
          if (!c.measured) {
            if (!Vitals::fingerPresent()) { enter(i, ST_OPENED); break; }   // finger removed too early
            if (now - c.fingerSince >= VITAL_MEASURE_MS) finishMeasurement(i);
          }
          if (lidClosedLongEnough(c, open, now)) enter(i, c.late ? ST_TAKEN_LATE : ST_TAKEN);
          break;

        default:   // LOCKED, TAKEN, MISSED, TAKEN_LATE: the lid must stay closed
          checkTamper(i, open, now);
          break;
      }
    }
  }

  void everySecond() {
    if (!Schedule::timeSet()) return;              // no clock yet: only demo triggers work
    uint16_t day = Schedule::dayNumber();
    if (day != Schedule::savedDay()) startNewDay(day);

    int16_t minute = Schedule::minuteOfDay();
    if (minute == lastMinute) return;
    lastMinute = minute;
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      int16_t doseMinute = Schedule::hour(i) * 60 + Schedule::minute(i);
      if (comp[i].state == ST_LOCKED && minute == doseMinute) enter(i, ST_DUE);
    }
  }

  void onTimeSet(bool bigJump) {
    // After the first sync (or a big change) start from the current minute, so
    // doses whose time has already passed are not started suddenly.
    if (bigJump) lastMinute = Schedule::minuteOfDay();
    uint16_t day = Schedule::dayNumber();
    if (day != Schedule::savedDay()) startNewDay(day);
  }

  bool demoTrigger(uint8_t i) {
    if (i >= NUM_COMPARTMENTS) return false;
    uint8_t s = comp[i].state;
    if (s == ST_OPENED || s == ST_MEASURING) return false;   // already being taken
    enter(i, ST_DUE);
    return true;
  }

  bool remoteUnlock(uint8_t i) {
    if (i >= NUM_COMPARTMENTS) return false;
    uint8_t s = comp[i].state;
    if (s == ST_MISSED) { enter(i, ST_LATE_WINDOW); return true; }
    return s == ST_DUE || s == ST_LATE_WINDOW;   // already unlocked
  }

  void resetDay() {
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) enter(i, ST_LOCKED);
    if (Schedule::timeSet()) Schedule::saveDay(Schedule::dayNumber());
  }

  uint8_t state(uint8_t i) { return comp[i].state; }

  uint16_t secondsLeft(uint8_t i) {
    const Compartment& c = comp[i];
    uint32_t window = (c.state == ST_LATE_WINDOW) ? LATE_WINDOW_MS : DOSE_WINDOW_MS;
    uint32_t used = millis() - c.since;
    return used >= window ? 0 : (window - used) / 1000UL;
  }

  uint8_t measureSecondsLeft(uint8_t i) {
    uint32_t held = millis() - comp[i].fingerSince;
    return held >= VITAL_MEASURE_MS ? 0 : (VITAL_MEASURE_MS - held + 999) / 1000UL;
  }

  bool measured(uint8_t i)    { return comp[i].measured; }
  uint8_t heartRate(uint8_t i){ return comp[i].hr; }
  uint8_t spo2(uint8_t i)     { return comp[i].sp; }
}
