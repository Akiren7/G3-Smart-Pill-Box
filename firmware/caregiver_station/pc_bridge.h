// =============================================================================
// pc_bridge.h - Communication with the PC dashboard over USB (115200 baud)
//
// Station -> PC: one JSON object per line, for example
//   {"type":"DOSE_TAKEN","comp":1,"late":0,"hr":78,"spo2":97,"ts":1796000000}
//   {"type":"HEARTBEAT","link":"OK","states":[4,1,0],"ts":1796000000}
// PC -> station: text commands (see cmd_parser.h), answered with
//   {"type":"CMD_OK"}  or  {"type":"CMD_ERR","reason":"..."}
// Compartments are 1..3 in all JSON lines.
// =============================================================================
#pragma once
#include "protocol.h"

namespace Pc {
  void begin();
  // Returns true when a command line arrived. 'valid' tells if it could be parsed.
  bool readCommand(Message& cmd, bool& valid, const __FlashStringHelper*& error);

  // JSON building: event(type) ... fields ... end(ts)
  void event(const __FlashStringHelper* type);
  void field(const __FlashStringHelper* key, long value);
  void fieldText(const __FlashStringHelper* key, const __FlashStringHelper* value);
  void fieldTime(const __FlashStringHelper* key, uint8_t hour, uint8_t minute);   // "HH:MM"
  void fieldStates(const uint8_t states[NUM_COMPARTMENTS]);                      // "states":[a,b,c]
  void end(uint32_t ts);

  void ok();
  void error(const __FlashStringHelper* reason);
}
