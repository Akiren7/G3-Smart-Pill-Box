// =============================================================================
// schedule.h - Software clock, dose times and saved dose states (EEPROM)
//
// RTC_SOFT: the DS3231 is replaced by a software clock:
//     now = time received from the PC + seconds passed since then (millis)
// The PC dashboard sends the local time (CMD TIME). Until then the clock is
// "not set" and scheduled doses are not checked (demo triggers still work).
//
// Dose times and today's dose states are kept in EEPROM, so after a power
// cut the box still knows that a dose was already taken today
// (overdose protection).
// =============================================================================
#pragma once
#include <Arduino.h>

namespace Schedule {
  void begin();                         // load saved data or defaults

  // ---- clock ----
  void setTime(uint32_t localUnix);
  bool timeSet();
  uint32_t now();                       // local unix seconds, 0 if not set
  uint16_t minuteOfDay();               // 0..1439
  uint16_t dayNumber();                 // days since 1 Jan 1970

  // ---- dose times ----
  uint8_t hour(uint8_t i);
  uint8_t minute(uint8_t i);
  void setDoseTime(uint8_t i, uint8_t hour, uint8_t minute);

  // ---- saved dose states ----
  uint8_t savedState(uint8_t i);
  void saveState(uint8_t i, uint8_t state);
  uint16_t savedDay();                  // day the saved states belong to
  void saveDay(uint16_t day);
}
