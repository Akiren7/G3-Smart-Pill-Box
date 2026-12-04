// Patient unit I/O test: LEDs chase, buttons, pot, buzzer
const uint8_t LEDS[3] = {7, 8, 11};
const uint8_t BUZZER = 12, BTN_FINGER = 2, BTN_SPO2 = 4, POT = A3;

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) pinMode(LEDS[i], OUTPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(13, OUTPUT);
  pinMode(BTN_FINGER, INPUT_PULLUP);
  pinMode(BTN_SPO2, INPUT_PULLUP);
  Serial.println(F("Patient I/O test"));
}

void loop() {
  static uint8_t k = 0;
  for (uint8_t i = 0; i < 3; i++) digitalWrite(LEDS[i], i == k);
  k = (k + 1) % 3;

  bool finger = digitalRead(BTN_FINGER) == LOW;
  bool lowSpo2 = digitalRead(BTN_SPO2) == LOW;
  digitalWrite(BUZZER, finger);      // finger button -> buzzer on
  digitalWrite(13, lowSpo2);         // SpO2 button -> on-board LED on
  int bpm = map(analogRead(POT), 0, 1023, 40, 140);

  Serial.print(F("finger=")); Serial.print(finger);
  Serial.print(F("  lowSpO2=")); Serial.print(lowSpo2);
  Serial.print(F("  pot_bpm=")); Serial.println(bpm);
  delay(400);
}
