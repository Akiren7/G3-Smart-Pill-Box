// =============================================================================
// display.h - What the Patient Unit LCD shows
//   - a compartment that is being taken:  "Place finger on" / "Measuring..."
//   - a compartment that is due:          "Morning medicine" / "Open lid 1  0:45"
//   - otherwise the clock, link status and the next dose time
//   - short messages (flash) for a few seconds: "Dose taken", "Lid 2 is locked"
// =============================================================================
#pragma once
#include <Arduino.h>

namespace Display {
  void begin();
  void update();                                           // every DISPLAY_MS
  void flash(const char* line1, const char* line2, uint16_t ms);
}
