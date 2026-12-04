// =============================================================================
// link.h - Wired serial link between the two units (Plan B: LINK_SERIAL)
//
// The original design uses nRF24L01 radios. Because of supply problems the
// prototype uses a 3-wire serial cable (TX, RX, GND) with SoftwareSerial on
// pins 9 (RX) and 10 (TX) at 9600 baud. The protocol on top is the same:
//
//   Frame on the wire:  0xAA | 14-byte Message | XOR checksum of the 14 bytes
//
// - Frames with a wrong checksum are dropped.
// - Every received message is answered with MSG_ACK (ackSeq = its seq).
// - "Reliable" messages are repeated up to LINK_RETRIES times when no ACK
//   arrives within LINK_ACK_TIMEOUT_MS.
// - A message that arrives twice (same seq, because our ACK was lost) is
//   acknowledged again but handled only once.
//
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#pragma once
#include "protocol.h"

// Function that the unit provides to handle a received message
typedef void (*MessageHandler)(const Message& msg);

namespace Link {
  void begin(MessageHandler handler);   // open the serial port
  void update();                        // call every loop: receive, ACK, retry
  bool sendReliable(Message msg);       // queue a message that needs an ACK (false = queue full)
  void sendOnce(Message msg);           // send immediately, no ACK expected (heartbeat)
  uint32_t lastRxMillis();              // millis() of the last valid frame from the other unit
  uint16_t droppedCount();              // messages given up after all retries
}
