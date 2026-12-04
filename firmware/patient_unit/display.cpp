// =============================================================================
// display.cpp - Patient Unit LCD content (see display.h)
// =============================================================================
#include "display.h"
#include "config.h"
#include "protocol.h"
#include "lcd_panel.h"
#include "dose_fsm.h"
#include "schedule.h"
#include "hardware.h"
#include "link.h"

namespace {
  char flash1[17], flash2[17];   // short message text
  uint32_t flashUntil = 0;       // millis() when the short message ends
  uint32_t lastUpdate = 0;

  // Higher number = more important to show on the LCD
  uint8_t priority(uint8_t s) {
    if (s == ST_OPENED || s == ST_MEASURING) return 3;
    if (s == ST_DUE || s == ST_LATE_WINDOW)  return 2;
    return 0;
  }

  // Lines for a compartment that is due or being taken
  void compartmentLines(uint8_t i, char* l1, char* l2) {
    uint8_t s = Doses::state(i);
    uint16_t left = Doses::secondsLeft(i);
    switch (s) {
      case ST_DUE:
        snprintf_P(l1, 17, PSTR("%S medicine"), (PGM_P)compartmentName(i));
        snprintf_P(l2, 17, PSTR("Open lid %u  %u:%02u"), i + 1, left / 60, left % 60);
        break;
      case ST_LATE_WINDOW:
        strcpy_P(l1, PSTR("Caregiver unlock"));
        snprintf_P(l2, 17, PSTR("Open lid %u  %u:%02u"), i + 1, left / 60, left % 60);
        break;
      case ST_OPENED:
        strcpy_P(l1, PSTR("Place finger on"));
        strcpy_P(l2, PSTR("the sensor"));
        break;
      case ST_MEASURING:
        if (!Doses::measured(i)) {
          snprintf_P(l1, 17, PSTR("Measuring... %us"), Doses::measureSecondsLeft(i));
          snprintf_P(l2, 17, PSTR("HR %3u bpm"), Vitals::heartRate());   // live value of the simulator
        } else {
          snprintf_P(l1, 17, PSTR("HR %u SpO2 %u%%"), Doses::heartRate(i), Doses::spo2(i));
          strcpy_P(l2, PSTR("Close the lid"));
        }
        break;
    }
  }

  // Lines when nothing is happening: clock, link and next dose
  void idleLines(char* l1, char* l2) {
    bool linkOk = millis() - Link::lastRxMillis() < LINK_TIMEOUT_MS;
    PGM_P linkText = linkOk ? PSTR("   Link OK") : PSTR("Link lost!");
    if (Schedule::timeSet()) {
      uint16_t m = Schedule::minuteOfDay();
      snprintf_P(l1, 17, PSTR("%02u:%02u %S"), m / 60, m % 60, linkText);
    } else {
      snprintf_P(l1, 17, PSTR("--:-- %S"), linkText);
    }

    if (!Schedule::timeSet()) { strcpy_P(l2, PSTR("Clock not set")); return; }

    // Next compartment that is still waiting for its dose time today
    uint16_t nowMin = Schedule::minuteOfDay();
    int8_t next = -1;
    uint16_t nextMin = 0;
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      uint16_t doseMin = Schedule::hour(i) * 60 + Schedule::minute(i);
      if (Doses::state(i) == ST_LOCKED && doseMin > nowMin && (next < 0 || doseMin < nextMin)) {
        next = i;
        nextMin = doseMin;
      }
    }
    if (next < 0) strcpy_P(l2, PSTR("No more today"));
    else snprintf_P(l2, 17, PSTR("Next: %02u:%02u (#%u)"), nextMin / 60, nextMin % 60, next + 1);
  }
}

namespace Display {
  void begin() {
    bool found = LcdPanel::begin(F("G3 Smart PillBox"));
    Serial.print(F("[LCD] "));
    if (found) { Serial.print(F("found at 0x")); Serial.println(LcdPanel::address(), HEX); }
    else Serial.println(F("not found (the unit works without it)"));
  }

  void flash(const char* line1, const char* line2, uint16_t ms) {
    strncpy(flash1, line1, 16); flash1[16] = '\0';
    strncpy(flash2, line2, 16); flash2[16] = '\0';
    flashUntil = millis() + ms;
  }

  void update() {
    uint32_t now = millis();
    if (now - lastUpdate < DISPLAY_MS) return;
    lastUpdate = now;

    char l1[17], l2[17];
    if ((int32_t)(flashUntil - now) > 0) {       // a short message is active
      LcdPanel::show(flash1, flash2);
      return;
    }

    // Show the most important compartment, if any
    int8_t pick = -1;
    uint8_t best = 0;
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      uint8_t p = priority(Doses::state(i));
      if (p > best) { best = p; pick = i; }
    }
    if (pick >= 0) compartmentLines(pick, l1, l2);
    else idleLines(l1, l2);
    LcdPanel::show(l1, l2);
  }
}
