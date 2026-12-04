// =============================================================================
// lcd_panel.h - 16x2 character LCD helper
//
// Our LCDs have a PCF8574 I2C backpack (4 wires: GND, VCC, SDA=A4, SCL=A5).
// The backpack address depends on the chip: 0x27 (PCF8574T) or 0x3F
// (PCF8574AT). begin() tries LCD_I2C_ADDR first and then LCD_I2C_ALT_ADDR,
// so either LCD works without changing the code.
// LCD_PARALLEL = 1 is only a fallback for the Proteus simulation of the station.
//
// show() pads the text to 16 characters and rewrites a line only when it
// changed, so the LCD does not flicker and the loop stays fast.
//
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#pragma once
#include <Arduino.h>

namespace LcdPanel {
  bool begin(const __FlashStringHelper* title);   // true if an I2C LCD answered
  void show(const char* line1, const char* line2);
  uint8_t address();                              // I2C address in use (0 = parallel)
}
