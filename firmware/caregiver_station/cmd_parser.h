// =============================================================================
// cmd_parser.h - Text commands typed on the PC (Serial Monitor, dashboard,
// Proteus Virtual Terminal)
//
//   CMD TIME <local unix>     set the clock
//   CMD DEMO <1-3>            make a compartment due now (demo mode)
//   CMD UNLOCK <1-3>          remote unlock of a missed dose
//   CMD SCHED <1-3> HH:MM     change a dose time
//   CMD STATUS                ask for the current status
//   CMD RESET                 all compartments back to LOCKED (rehearsals)
//
// Compartments are 1..3 for people; the parser converts them to 0..2.
// A line may end with \n, \r or both (the Proteus Virtual Terminal sends \r).
// A parsed command becomes a Message, the same structure that travels on the
// link, so both units can handle it with the same code.
//
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#pragma once
#include "protocol.h"

const uint8_t CMD_LINE_MAX = 40;

class LineReader {
 public:
  // Reads available characters. Returns true when a complete line is ready.
  bool read(Stream& in);
  char* line() { return buf; }
 private:
  char buf[CMD_LINE_MAX];
  uint8_t len = 0;
};

// Returns true and fills 'out' if the line is a valid command,
// otherwise returns false and sets 'error' to a short reason.
bool parseCommand(char* line, Message& out, const __FlashStringHelper*& error);
