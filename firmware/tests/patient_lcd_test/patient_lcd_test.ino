// Patient unit LCD test: shows the simulated pulse (pot on A3) and the two buttons.
// The LCD has a PCF8574 I2C backpack. The sketch finds the address by itself
// (0x27 = PCF8574T chip, 0x3F = PCF8574AT chip) and prints it to the Serial Monitor.
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd27(0x27, 16, 2);
LiquidCrystal_I2C lcd3F(0x3F, 16, 2);
LiquidCrystal_I2C *lcd = &lcd27;   // points to the LCD object that answered

const uint8_t FINGER_BTN = 2;
const uint8_t SPO2_BTN = 4;
const uint8_t PULSE_POT = A3;

// Returns true if a device answers at this I2C address
bool i2cFound(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

void setup() {
  Serial.begin(9600);
  pinMode(FINGER_BTN, INPUT_PULLUP);
  pinMode(SPO2_BTN, INPUT_PULLUP);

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
  lcd->print(F("G3 Patient LCD"));
}

void loop() {
  int bpm = map(analogRead(PULSE_POT), 0, 1023, 40, 140);
  bool finger = digitalRead(FINGER_BTN) == LOW;
  bool lowSpo2 = digitalRead(SPO2_BTN) == LOW;

  char line[17];   // 16 characters + string terminator
  snprintf(line, sizeof(line), "HR%3d F%d S%d    ", bpm, finger, lowSpo2);
  lcd->setCursor(0, 1);
  lcd->print(line);
  delay(200);
}
