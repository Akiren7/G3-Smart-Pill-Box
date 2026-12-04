// =============================================================================
// schedule.cpp - Software clock + EEPROM storage (see schedule.h)
// =============================================================================
#include "schedule.h"
#include "config.h"
#include "protocol.h"
#include <EEPROM.h>

namespace {
  // Layout of the data in EEPROM
  struct Stored {
    uint8_t  magic;                       // tells if the EEPROM was written by this program
    uint16_t day;                         // day number of the saved states
    uint8_t  state[NUM_COMPARTMENTS];     // DoseState of each compartment
    uint8_t  hour[NUM_COMPARTMENTS];      // dose times
    uint8_t  minute[NUM_COMPARTMENTS];
  };
  const uint8_t MAGIC = 0x5B;   // change it to force default values after a layout change
  const int EEPROM_ADDR = 0;

  Stored data;
  uint32_t baseUnix = 0;        // time received from the PC
  uint32_t baseMillis = 0;      // millis() at that moment

  void writeAll() { EEPROM.put(EEPROM_ADDR, data); }   // put() only writes changed bytes
}

namespace Schedule {
  void begin() {
    EEPROM.get(EEPROM_ADDR, data);
    if (data.magic != MAGIC) {            // first start: use the defaults
      data.magic = MAGIC;
      data.day = 0;
      for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
        data.state[i]  = ST_LOCKED;
        data.hour[i]   = DEFAULT_HOUR[i];
        data.minute[i] = DEFAULT_MINUTE[i];
      }
      writeAll();
    }
  }

  // ---------------- clock ----------------
  void setTime(uint32_t localUnix) {
    baseUnix = localUnix;
    baseMillis = millis();
  }

  bool timeSet() { return baseUnix != 0; }

  uint32_t now() {
    if (!timeSet()) return 0;
    return baseUnix + (millis() - baseMillis) / 1000UL;
  }

  uint16_t minuteOfDay() { return (now() % 86400UL) / 60UL; }
  uint16_t dayNumber()   { return now() / 86400UL; }

  // ---------------- dose times ----------------
  uint8_t hour(uint8_t i)   { return data.hour[i]; }
  uint8_t minute(uint8_t i) { return data.minute[i]; }

  void setDoseTime(uint8_t i, uint8_t h, uint8_t m) {
    if (i >= NUM_COMPARTMENTS) return;
    data.hour[i] = h;
    data.minute[i] = m;
    writeAll();
  }

  // ---------------- saved states ----------------
  uint8_t savedState(uint8_t i) { return data.state[i]; }

  void saveState(uint8_t i, uint8_t state) {
    if (data.state[i] == state) return;
    data.state[i] = state;
    writeAll();
  }

  uint16_t savedDay() { return data.day; }

  void saveDay(uint16_t day) {
    data.day = day;
    writeAll();
  }
}
