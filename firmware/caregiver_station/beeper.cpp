// =============================================================================
// beeper.cpp - Non-blocking beep patterns (see beeper.h)
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#include "beeper.h"
#include <avr/pgmspace.h>

namespace {
  uint8_t buzzerPin = 255;
  const uint16_t* current = nullptr;   // pattern in flash
  uint8_t length = 0;
  uint8_t step = 0;                    // index of the running duration
  uint32_t stepStart = 0;

  // Even steps are "on", odd steps are "off"
  void startStep() {
    digitalWrite(buzzerPin, (step % 2 == 0) ? HIGH : LOW);
    stepStart = millis();
  }
}

namespace Beeper {
  void begin(uint8_t pin) {
    buzzerPin = pin;
    pinMode(buzzerPin, OUTPUT);
    digitalWrite(buzzerPin, LOW);
  }

  void play(const uint16_t* pattern, uint8_t len) {
    current = pattern;
    length = len;
    step = 0;
    startStep();
  }

  void stop() {
    current = nullptr;
    digitalWrite(buzzerPin, LOW);
  }

  bool busy() { return current != nullptr; }

  void update() {
    if (!current) return;
    uint16_t duration = pgm_read_word(&current[step]);
    if (millis() - stepStart < duration) return;
    step++;
    if (step >= length) { stop(); return; }
    startStep();
  }
}
