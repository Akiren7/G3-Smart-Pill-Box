// =============================================================================
// beeper.h - Non-blocking beep patterns for the 5 V active buzzer
//
// An active buzzer beeps by itself when its pin is HIGH, so tone() is not
// needed. A pattern is a list of durations in milliseconds stored in flash:
// { on, off, on, off, ... }. update() switches the pin with millis(), so the
// rest of the program keeps running while the buzzer plays (no delay()).
//
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#pragma once
#include <Arduino.h>

namespace Beeper {
  void begin(uint8_t pin);
  // pattern must be declared with PROGMEM; len = number of durations
  void play(const uint16_t* pattern, uint8_t len);
  void stop();
  bool busy();
  void update();   // call every loop
}
