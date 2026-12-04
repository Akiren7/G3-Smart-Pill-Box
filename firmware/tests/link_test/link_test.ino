// Link test: both units send PING every second and print what they receive
#include <SoftwareSerial.h>

#define NAME "PATIENT"   // on the station board change this to "STATION"

SoftwareSerial link(9, 10);   // RX = D9, TX = D10

void setup() {
  Serial.begin(9600);
  link.begin(9600);
  Serial.println(F("Link test " NAME));
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last > 1000) {
    last = millis();
    link.println(F("PING from " NAME));
  }
  while (link.available()) Serial.write(link.read());
}
