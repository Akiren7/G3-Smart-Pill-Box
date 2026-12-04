// Caregiver station I/O test: buttons light LEDs + buzzer, LCD shows button states.
// Our LCDs have a PCF8574 I2C backpack. The sketch finds the address by itself
// (0x27 = PCF8574T chip, 0x3F = PCF8574AT chip) and prints it to the Serial Monitor.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd27(0x27, 16, 2);
LiquidCrystal_I2C lcd3F(0x3F, 16, 2);
LiquidCrystal_I2C *lcd = &lcd27;   // points to the LCD object that answered

const uint8_t BTN[3] = {2, 3, 4};   // ACK, UNLOCK, MUTE
const uint8_t LED[3] = {6, 7, 8};   // green, yellow, red
const uint8_t BUZZER = 5;

// Returns true if a device answers at this I2C address
bool i2cFound(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) { pinMode(BTN[i], INPUT_PULLUP); pinMode(LED[i], OUTPUT); }
  pinMode(BUZZER, OUTPUT);

  Wire.begin();
  if (i2cFound(0x27)) {
    lcd = &lcd27;
    Serial.println(F("LCD found at 0x27"));
  } else if (i2cFound(0x3F)) {
    lcd = &lcd3F;
    Serial.println(F("LCD found at 0x3F"));
  } else {
    Serial.println(F("No LCD found. Check SDA->A4, SCL->A5, VCC->5V, GND."));
  }
  lcd->init();
  lcd->backlight();
  lcd->print(F("G3 Station test"));
}

void loop() {
  lcd->setCursor(0, 1);
  bool any = false;
  for (uint8_t i = 0; i < 3; i++) {
    bool pressed = digitalRead(BTN[i]) == LOW;
    digitalWrite(LED[i], pressed);
    lcd->print(pressed ? '1' : '0');
    lcd->print(' ');
    any |= pressed;
  }
  digitalWrite(BUZZER, any);
  delay(50);
}
