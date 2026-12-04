// =============================================================================
// pc_bridge.cpp - JSON lines to the PC, text commands from the PC (see pc_bridge.h)
// The JSON is printed piece by piece with F() strings, so no big text buffer
// is needed in the 2 KB RAM.
// =============================================================================
#include "pc_bridge.h"
#include "config.h"
#include "cmd_parser.h"

namespace {
  LineReader reader;

  void key(const __FlashStringHelper* k) {
    Serial.print(F(",\""));
    Serial.print(k);
    Serial.print(F("\":"));
  }
}

namespace Pc {
  void begin() { Serial.begin(PC_BAUD); }

  bool readCommand(Message& cmd, bool& valid, const __FlashStringHelper*& err) {
    if (!reader.read(Serial)) return false;
    valid = parseCommand(reader.line(), cmd, err);
    return true;
  }

  void event(const __FlashStringHelper* type) {
    Serial.print(F("{\"type\":\""));
    Serial.print(type);
    Serial.print('"');
  }

  void field(const __FlashStringHelper* k, long value) {
    key(k);
    Serial.print(value);
  }

  void fieldText(const __FlashStringHelper* k, const __FlashStringHelper* value) {
    key(k);
    Serial.print('"');
    Serial.print(value);
    Serial.print('"');
  }

  void fieldTime(const __FlashStringHelper* k, uint8_t hour, uint8_t minute) {
    key(k);
    Serial.print('"');
    if (hour < 10) Serial.print('0');
    Serial.print(hour);
    Serial.print(':');
    if (minute < 10) Serial.print('0');
    Serial.print(minute);
    Serial.print('"');
  }

  void fieldStates(const uint8_t states[NUM_COMPARTMENTS]) {
    key(F("states"));
    Serial.print('[');
    for (uint8_t i = 0; i < NUM_COMPARTMENTS; i++) {
      if (i) Serial.print(',');
      Serial.print(states[i]);
    }
    Serial.print(']');
  }

  void end(uint32_t ts) {
    key(F("ts"));
    Serial.print(ts);
    Serial.println('}');
  }

  void ok() { Serial.println(F("{\"type\":\"CMD_OK\"}")); }

  void error(const __FlashStringHelper* reason) {
    Serial.print(F("{\"type\":\"CMD_ERR\",\"reason\":\""));
    Serial.print(reason);
    Serial.println(F("\"}"));
  }
}
