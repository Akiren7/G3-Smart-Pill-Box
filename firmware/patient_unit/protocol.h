// =============================================================================
// protocol.h - Message format shared by the Patient Unit and the Caregiver Station
// G3 Smart Pill Box - COM0454 Embedded Systems
//
// IMPORTANT: this file is used by BOTH units. The copies in
// firmware/patient_unit/ and firmware/caregiver_station/ must stay identical.
// =============================================================================
#pragma once
#include <Arduino.h>

// The box has three compartments: 0 = morning, 1 = noon, 2 = evening.
// Inside the code they are numbered 0..2, for people and PC commands 1..3.
const uint8_t NUM_COMPARTMENTS = 3;
const uint8_t NO_COMPARTMENT = 0xFF;

// Every message that travels between the two units has one of these types.
enum MsgType : uint8_t {
  MSG_HEARTBEAT = 1,   // patient -> station, every 10 s: patient clock + all dose states
  MSG_DOSE_DUE,        // patient -> station: a compartment was unlocked at its dose time
  MSG_DOSE_TAKEN,      // patient -> station: dose taken (state, heart rate, SpO2)
  MSG_DOSE_MISSED,     // patient -> station: dose window expired, compartment locked again
  MSG_VITAL_ALERT,     // patient -> station: heart rate or SpO2 outside the safe limits
  MSG_TAMPER,          // patient -> station: a locked lid was forced open
  MSG_ACK,             // both directions: "I received message number ackSeq"
  CMD_REMOTE_UNLOCK,   // station -> patient: open a late window for a missed dose
  CMD_SET_SCHEDULE,    // station -> patient: new dose time (compartment, hour, minute)
  CMD_SET_TIME,        // station -> patient: timestamp = local time as unix seconds
  CMD_DEMO_TRIGGER,    // station -> patient: make a compartment due right now
  CMD_STATUS_REQUEST,  // station -> patient: send heartbeat and schedule now
  MSG_STATE,           // patient -> station: other state changes (OPENED, MEASURING, LATE_WINDOW, LOCKED)
  MSG_VITALS,          // patient -> station: vital sign measurement finished
  MSG_SCHEDULE,        // patient -> station: dose time of one compartment
  CMD_RESET_DAY        // station -> patient: all compartments back to LOCKED (rehearsal helper)
};

// States of the dose state machine (one state machine per compartment).
enum DoseState : uint8_t {
  ST_LOCKED = 0,    // locked, waiting for today's dose time
  ST_DUE,           // unlocked, waiting for the patient to open the lid
  ST_OPENED,        // lid is open, waiting for the finger on the sensor
  ST_MEASURING,     // measuring vital signs, then waiting for the lid to close
  ST_TAKEN,         // dose taken on time, locked again
  ST_MISSED,        // dose window expired without opening, locked
  ST_LATE_WINDOW,   // caregiver unlocked a missed dose (late window)
  ST_TAKEN_LATE     // dose taken in the late window, locked again
};

// One message = 14 bytes. "packed" removes padding so both units see the same layout.
struct __attribute__((packed)) Message {
  uint8_t  type;         // MsgType
  uint8_t  seq;          // sequence number (used for ACK and duplicate detection)
  uint8_t  compartment;  // 0..2, NO_COMPARTMENT if not used
  uint8_t  state;        // DoseState
  uint8_t  hour;         // dose time (schedule messages)
  uint8_t  minute;
  uint16_t heartRate;    // bpm, 0 = not measured. HEARTBEAT: packed states (see below)
  uint8_t  spo2;         // %, 0 = not measured
  uint8_t  ackSeq;       // MSG_ACK: sequence number being acknowledged
  uint32_t timestamp;    // local unix time, 0 = clock not set
};
static_assert(sizeof(Message) == 14, "Message must be exactly 14 bytes");

// A heartbeat carries the states of all three compartments in heartRate (4 bits each).
inline uint16_t packStates(const uint8_t s[NUM_COMPARTMENTS]) {
  return (uint16_t)s[0] | ((uint16_t)s[1] << 4) | ((uint16_t)s[2] << 8);
}
inline uint8_t unpackState(uint16_t packed, uint8_t i) {
  return (packed >> (4 * i)) & 0x0F;
}

// Returns an empty message with all fields cleared.
inline Message makeMessage(uint8_t type, uint8_t compartment = NO_COMPARTMENT) {
  Message m;
  memset(&m, 0, sizeof(m));
  m.type = type;
  m.compartment = compartment;
  return m;
}

// Human readable names (stored in flash with F() to save RAM).
inline const __FlashStringHelper* compartmentName(uint8_t i) {
  switch (i) {
    case 0:  return F("Morning");
    case 1:  return F("Noon");
    case 2:  return F("Evening");
    default: return F("?");
  }
}

inline const __FlashStringHelper* stateName(uint8_t s) {
  switch (s) {
    case ST_LOCKED:      return F("LOCKED");
    case ST_DUE:         return F("DUE");
    case ST_OPENED:      return F("OPENED");
    case ST_MEASURING:   return F("MEASURING");
    case ST_TAKEN:       return F("TAKEN");
    case ST_MISSED:      return F("MISSED");
    case ST_LATE_WINDOW: return F("LATE_WINDOW");
    case ST_TAKEN_LATE:  return F("TAKEN_LATE");
    default:             return F("?");
  }
}
