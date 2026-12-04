// =============================================================================
// lcd_panel.cpp - 16x2 LCD helper (see lcd_panel.h)
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#include "lcd_panel.h"
#include "config.h"

#if LCD_PARALLEL
  #include <LiquidCrystal.h>
  LiquidCrystal lcd(LCD_PIN_RS, LCD_PIN_E, LCD_PIN_D4, LCD_PIN_D5, LCD_PIN_D6, LCD_PIN_D7);
#else
  #include <Wire.h>
  #include <LiquidCrystal_I2C.h>
  LiquidCrystal_I2C lcdMain(LCD_I2C_ADDR, 16, 2);
  LiquidCrystal_I2C lcdAlt(LCD_I2C_ALT_ADDR, 16, 2);
  LiquidCrystal_I2C* lcdPtr = &lcdMain;   // the LCD object that answered
#endif

namespace {
  char shown[2][17];      // text currently on the display (to skip unchanged lines)
  uint8_t usedAddress = 0;

#if !LCD_PARALLEL
  // Returns true if a device acknowledges this I2C address
  bool i2cFound(uint8_t addr) {
    Wire.beginTransmission(addr);
    return Wire.endTransmission() == 0;
  }
#endif

  void writeLine(uint8_t row, const char* text) {
    char padded[17];
    snprintf_P(padded, sizeof(padded), PSTR("%-16s"), text);   // left aligned, filled with spaces
    if (strcmp(padded, shown[row]) == 0) return;        // nothing changed
    strcpy(shown[row], padded);
#if LCD_PARALLEL
    lcd.setCursor(0, row);
    lcd.print(padded);
#else
    lcdPtr->setCursor(0, row);
    lcdPtr->print(padded);
#endif
  }
}

namespace LcdPanel {
  bool begin(const __FlashStringHelper* title) {
    bool found = true;
#if LCD_PARALLEL
    lcd.begin(16, 2);
    usedAddress = 0;
#else
    Wire.begin();
    Wire.setWireTimeout(25000, true);   // never hang the program if the I2C bus is stuck
    if (i2cFound(LCD_I2C_ADDR))          lcdPtr = &lcdMain;
    else if (i2cFound(LCD_I2C_ALT_ADDR)) lcdPtr = &lcdAlt;
    else { lcdPtr = &lcdMain; found = false; }   // keep the default, the program works without LCD
    usedAddress = (lcdPtr == &lcdMain) ? LCD_I2C_ADDR : LCD_I2C_ALT_ADDR;
    lcdPtr->init();
    lcdPtr->backlight();
    Wire.setWireTimeout(25000, true);   // init() calls Wire.begin() again
#endif
    shown[0][0] = '\0';
    shown[1][0] = '\0';
    char first[17];
    strncpy_P(first, (const char*)title, 16);
    first[16] = '\0';
    char second[17];
    strcpy_P(second, PSTR("Starting..."));
    show(first, second);
    return found;
  }

  void show(const char* line1, const char* line2) {
    writeLine(0, line1);
    writeLine(1, line2);
  }

  uint8_t address() { return usedAddress; }
}
