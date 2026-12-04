// LDR test: prints A0..A2. Bright = high value, dark = low value
void setup() { Serial.begin(9600); }

void loop() {
  Serial.print(F("LDR1=")); Serial.print(analogRead(A0));
  Serial.print(F("  LDR2=")); Serial.print(analogRead(A1));
  Serial.print(F("  LDR3=")); Serial.println(analogRead(A2));
  delay(300);
}
