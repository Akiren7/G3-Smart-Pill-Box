// I2C scanner: prints the address of every I2C device (LCD is usually 0x27 or 0x3F)
#include <Wire.h>

void setup() {
  Serial.begin(9600);
  Wire.begin();
  uint8_t found = 0;
  for (uint8_t addr = 1; addr < 127; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      Serial.print(F("Found device at 0x"));
      if (addr < 16) Serial.print('0');
      Serial.println(addr, HEX);
      found++;
    }
  }
  if (!found) Serial.println(F("No I2C device. Check SDA->A4, SCL->A5, VCC, GND."));
}

void loop() {}
