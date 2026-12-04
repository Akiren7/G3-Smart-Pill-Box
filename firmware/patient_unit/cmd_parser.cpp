// =============================================================================
// cmd_parser.cpp - Text command parser (see cmd_parser.h)
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#include "cmd_parser.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <avr/pgmspace.h>

bool LineReader::read(Stream& in) {
  while (in.available()) {
    char c = in.read();
    if (c == '\r' || c == '\n') {
      if (len == 0) continue;          // empty line or the \n after a \r
      buf[len] = '\0';
      len = 0;
      return true;
    }
    if (len < CMD_LINE_MAX - 1) buf[len++] = c;   // longer lines are cut
  }
  return false;
}

namespace {
  // Reads a compartment number 1..3 and converts it to 0..2 (NO_COMPARTMENT if invalid)
  uint8_t parseCompartment(const char* token) {
    if (!token) return NO_COMPARTMENT;
    long n = strtol(token, nullptr, 10);
    if (n < 1 || n > NUM_COMPARTMENTS) return NO_COMPARTMENT;
    return (uint8_t)(n - 1);
  }
}

bool parseCommand(char* line, Message& out, const __FlashStringHelper*& error) {
  for (char* p = line; *p; p++) *p = toupper(*p);   // accept "cmd demo 1" too

  char* word = strtok(line, " \t");
  if (!word || strcmp_P(word, PSTR("CMD")) != 0) { error = F("line must start with CMD"); return false; }

  char* name = strtok(nullptr, " \t");
  char* arg1 = strtok(nullptr, " \t");
  char* arg2 = strtok(nullptr, " \t");
  if (!name) { error = F("missing command"); return false; }

  if (strcmp_P(name, PSTR("TIME")) == 0) {
    uint32_t t = arg1 ? strtoul(arg1, nullptr, 10) : 0;
    if (t < 1000000000UL) { error = F("bad time, use local unix seconds"); return false; }
    out = makeMessage(CMD_SET_TIME);
    out.timestamp = t;
    return true;
  }

  if (strcmp_P(name, PSTR("DEMO")) == 0 || strcmp_P(name, PSTR("UNLOCK")) == 0) {
    uint8_t c = parseCompartment(arg1);
    if (c == NO_COMPARTMENT) { error = F("compartment must be 1-3"); return false; }
    out = makeMessage(name[0] == 'D' ? CMD_DEMO_TRIGGER : CMD_REMOTE_UNLOCK, c);
    return true;
  }

  if (strcmp_P(name, PSTR("SCHED")) == 0) {
    uint8_t c = parseCompartment(arg1);
    if (c == NO_COMPARTMENT) { error = F("compartment must be 1-3"); return false; }
    char* colon = arg2 ? strchr(arg2, ':') : nullptr;
    if (!colon) { error = F("time must be HH:MM"); return false; }
    long h = strtol(arg2, nullptr, 10);
    long m = strtol(colon + 1, nullptr, 10);
    if (h < 0 || h > 23 || m < 0 || m > 59) { error = F("time must be HH:MM"); return false; }
    out = makeMessage(CMD_SET_SCHEDULE, c);
    out.hour = (uint8_t)h;
    out.minute = (uint8_t)m;
    return true;
  }

  if (strcmp_P(name, PSTR("STATUS")) == 0) { out = makeMessage(CMD_STATUS_REQUEST); return true; }
  if (strcmp_P(name, PSTR("RESET")) == 0)  { out = makeMessage(CMD_RESET_DAY); return true; }

  error = F("unknown command");
  return false;
}
