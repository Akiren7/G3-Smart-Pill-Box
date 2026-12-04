// =============================================================================
// alarms.cpp - Station LEDs and buzzer (see alarms.h)
// =============================================================================
#include "alarms.h"
#include "config.h"
#include "beeper.h"
#include <avr/pgmspace.h>

namespace {
  uint8_t activeBits = 0;        // alarms waiting for ACK
  bool isMuted = false;
  uint32_t mutedAt = 0;

  // Beep patterns in ms: on, off, on, off ... (the last "off" is the pause)
  const uint16_t PAT_URGENT[] PROGMEM = {150, 100, 150, 100, 150, 800};   // vital / tamper
  const uint16_t PAT_NORMAL[] PROGMEM = {300, 200, 300, 1200};            // missed / link lost
  const uint16_t PAT_INFO[]   PROGMEM = {80};                             // dose due
}

namespace Alarms {
  void begin() {
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_YELLOW_PIN, OUTPUT);
    pinMode(LED_RED_PIN, OUTPUT);
    Beeper::begin(BUZZER_PIN);
  }

  void raise(uint8_t bit) { activeBits |= bit; }

  void clear(uint8_t bit) {
    activeBits &= ~bit;
    if (activeBits == 0) Beeper::stop();
  }

  bool acknowledgeAll() {
    bool had = activeBits != 0;
    activeBits = 0;
    Beeper::stop();
    return had;
  }

  uint8_t active() { return activeBits; }

  void setMuted(bool on) {
    isMuted = on;
    mutedAt = millis();
    if (on) Beeper::stop();
  }

  bool muted() { return isMuted; }

  uint32_t mutedMinutesLeft() {
    if (!isMuted) return 0;
    uint32_t used = millis() - mutedAt;
    return used >= MUTE_MS ? 0 : (MUTE_MS - used + 59999UL) / 60000UL;
  }

  void infoBeep() {
    if (!isMuted && activeBits == 0) Beeper::play(PAT_INFO, 1);
  }

  void update(bool linkOk, bool linkLost, bool anyDue, bool anyMissed) {
    uint32_t now = millis();
    if (isMuted && now - mutedAt >= MUTE_MS) isMuted = false;   // mute time is over

    // ---- LEDs ----
    bool blink = (now / 500) % 2;                                // toggles every 0.5 s
    bool red;
    if (activeBits) red = blink;                                 // not acknowledged
    else red = linkLost || anyMissed;                            // acknowledged, still a problem
    bool yellow = anyDue;
    bool green = linkOk && !activeBits && !anyMissed && !anyDue;
    digitalWrite(LED_RED_PIN, red);
    digitalWrite(LED_YELLOW_PIN, yellow);
    digitalWrite(LED_GREEN_PIN, green);

    // ---- buzzer: repeat the alarm pattern until ACK or MUTE ----
    if (activeBits && !isMuted && !Beeper::busy()) {
      if (activeBits & (ALARM_VITAL | ALARM_TAMPER)) Beeper::play(PAT_URGENT, 6);
      else Beeper::play(PAT_NORMAL, 4);
    }
    Beeper::update();
  }
}
