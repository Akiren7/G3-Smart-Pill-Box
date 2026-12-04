// Servo calibration: type "<servo 1-3, 4 = all> <angle 0-180>" e.g. "1 45"
#include <Servo.h>

Servo servos[3];
const uint8_t PINS[3] = {3, 5, 6};
char buf[16];
uint8_t len = 0;

void setAngle(uint8_t i, int a) {
  servos[i].write(a);
  Serial.print(F("Servo ")); Serial.print(i + 1);
  Serial.print(F(" -> ")); Serial.println(a);
}

void handle(const char* s) {
  int n, a;
  if (sscanf(s, "%d %d", &n, &a) != 2 || n < 1 || n > 4 || a < 0 || a > 180) {
    Serial.println(F("Format: <servo 1-3 or 4=all> <angle 0-180>, e.g. 1 45"));
    return;
  }
  if (n == 4) { for (uint8_t i = 0; i < 3; i++) setAngle(i, a); }
  else setAngle(n - 1, a);
}

void setup() {
  Serial.begin(9600);
  for (uint8_t i = 0; i < 3; i++) { servos[i].attach(PINS[i]); servos[i].write(90); }
  Serial.println(F("All servos at 90. Type e.g. '1 45' (4 = all)."));
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      if (len) { buf[len] = 0; handle(buf); len = 0; }
    } else if (len < sizeof(buf) - 1) {
      buf[len++] = c;
    }
  }
}
