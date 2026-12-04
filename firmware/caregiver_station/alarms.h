// =============================================================================
// alarms.h - Station LEDs and buzzer
//
//   green  LED : link OK, no dose waiting, no alarm
//   yellow LED : a dose is due or being taken
//   red    LED : blinking = alarm not acknowledged yet
//                steady   = link lost or a missed dose (already acknowledged)
//   buzzer     : sounds while an alarm is not acknowledged (unless muted)
//                fast triple beep = vital alert / tamper, double beep = missed / link lost
// =============================================================================
#pragma once
#include <Arduino.h>

enum AlarmBit : uint8_t {
  ALARM_MISSED = 1,
  ALARM_VITAL  = 2,
  ALARM_TAMPER = 4,
  ALARM_LINK   = 8
};

namespace Alarms {
  void begin();
  void raise(uint8_t bit);       // new alarm (not acknowledged)
  void clear(uint8_t bit);       // condition solved (e.g. link is back)
  bool acknowledgeAll();         // ACK button; returns true if there was an alarm
  uint8_t active();              // bits of alarms not acknowledged yet
  void setMuted(bool on);
  bool muted();
  uint32_t mutedMinutesLeft();
  void infoBeep();               // one short beep (dose due)
  // Call every loop with the current situation of the patient unit
  void update(bool linkOk, bool linkLost, bool anyDue, bool anyMissed);
}
