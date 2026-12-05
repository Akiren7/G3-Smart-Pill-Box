// =============================================================================
// dose_fsm.h - Dose state machine, one per compartment
//
//            dose time / CMD DEMO
//   LOCKED ----------------------> DUE (unlocked, LED on, reminder beeps)
//     ^                             |   .
//     |                  lid opened |    . window expired (1 min demo / 30 min)
//     |                             v    v
//     |                         OPENED   MISSED (locked, station alarm)
//     |                 finger on   |      | caregiver REMOTE UNLOCK
//     |                             v      v
//     |                       MEASURING   LATE_WINDOW (unlocked) --> OPENED ...
//     |             (5 s, then HR+SpO2)
//     |                 lid closed  |
//     |                             v
//     +-------- (next day) -- TAKEN / TAKEN_LATE (locked again)
//
// - Lid closed in OPENED without a finger: TAKEN with "not measured" vitals.
// - A locked lid that stays bright for 1 s (opened by force) -> TAMPER event.
// - A lid that already looks open when the dose starts must be closed first
//   (too much light in the compartment must not start the intake by itself).
// - States are saved in EEPROM. After a restart DUE/LATE_WINDOW become
//   MISSED and OPENED/MEASURING become TAKEN, so a dose is never given twice.
// =============================================================================
#pragma once
#include <Arduino.h>

namespace Doses {
  void begin();                     // restore saved states
  void update();                    // run the state machines (every loop)
  void everySecond();               // dose time and new day check
  void onTimeSet(bool bigJump);     // clock was set (bigJump = first time or large change)
  bool demoTrigger(uint8_t i);      // CMD DEMO: compartment due now
  bool remoteUnlock(uint8_t i);     // caregiver unlock of a missed dose
  void resetDay();                  // all compartments back to LOCKED

  // information for the display and the heartbeat
  uint8_t state(uint8_t i);
  uint16_t secondsLeft(uint8_t i);  // DUE / LATE_WINDOW: seconds until MISSED
  uint8_t measureSecondsLeft(uint8_t i);
  bool measured(uint8_t i);
  uint8_t heartRate(uint8_t i);
  uint8_t spo2(uint8_t i);
}
