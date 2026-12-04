// =============================================================================
// link.cpp - Wired serial link with checksum, ACK and retries (see link.h)
// IMPORTANT: shared file, identical in both unit folders.
// =============================================================================
#include "link.h"
#include "config.h"
#include <SoftwareSerial.h>

namespace {
  const uint8_t FRAME_START = 0xAA;
  const uint8_t MSG_SIZE = sizeof(Message);   // 14 bytes

  SoftwareSerial port(LINK_RX_PIN, LINK_TX_PIN);
  MessageHandler handler = nullptr;

  // ---- receiving ----
  uint8_t rxBuf[MSG_SIZE + 1];   // 14 message bytes + checksum
  uint8_t rxIndex = 0;           // how many bytes of the current frame we have
  bool inFrame = false;          // true after the start byte was seen
  uint32_t lastByteMs = 0;       // to throw away half-received frames
  uint32_t lastRxMs = 0;
  uint8_t lastHandledSeq = 0;
  bool anyHandled = false;

  // ---- sending (small queue of reliable messages) ----
  Message queue[LINK_QUEUE_SIZE];
  uint8_t queueCount = 0;        // queue[0] is the message waiting for its ACK
  uint8_t tries = 0;             // how many times queue[0] was sent
  uint32_t lastSendMs = 0;
  uint8_t nextSeq = 1;
  uint16_t dropped = 0;

  // XOR of all bytes: a simple checksum that detects most transmission errors
  uint8_t checksum(const uint8_t* data, uint8_t len) {
    uint8_t x = 0;
    for (uint8_t i = 0; i < len; i++) x ^= data[i];
    return x;
  }

  void writeFrame(const Message& m) {
    const uint8_t* bytes = (const uint8_t*)&m;
    port.write(FRAME_START);
    port.write(bytes, MSG_SIZE);
    port.write(checksum(bytes, MSG_SIZE));
  }

  uint8_t takeSeq() {
    uint8_t s = nextSeq++;
    if (nextSeq == 0) nextSeq = 1;   // seq 0 is reserved for ACK frames
    return s;
  }

  void removeFirstFromQueue() {
    for (uint8_t i = 1; i < queueCount; i++) queue[i - 1] = queue[i];
    if (queueCount > 0) queueCount--;
    tries = 0;
  }

  // A complete frame with a correct checksum has arrived
  void onFrame(const Message& m) {
    lastRxMs = millis();

    if (m.type == MSG_ACK) {
      // The other unit confirms our message -> remove it from the queue
      if (queueCount > 0 && tries > 0 && m.ackSeq == queue[0].seq) removeFirstFromQueue();
      return;
    }

    // Answer every message with an ACK
    Message ack = makeMessage(MSG_ACK);
    ack.ackSeq = m.seq;
    writeFrame(ack);

    // Same seq as the last handled message = repeated frame, do not handle twice
    if (anyHandled && m.seq == lastHandledSeq) return;
    anyHandled = true;
    lastHandledSeq = m.seq;
    if (handler) handler(m);
  }

  void receiveBytes() {
    // Throw away a frame that stopped in the middle (e.g. cable unplugged)
    if (inFrame && millis() - lastByteMs > 50) inFrame = false;

    while (port.available()) {
      uint8_t b = port.read();
      lastByteMs = millis();
      if (!inFrame) {
        if (b == FRAME_START) { inFrame = true; rxIndex = 0; }
        continue;
      }
      rxBuf[rxIndex++] = b;
      if (rxIndex == MSG_SIZE + 1) {
        inFrame = false;
        if (checksum(rxBuf, MSG_SIZE) == rxBuf[MSG_SIZE]) {
          Message m;
          memcpy(&m, rxBuf, MSG_SIZE);
          onFrame(m);
        }
        // wrong checksum: frame is dropped, the sender will repeat it
      }
    }
  }

  void sendPending() {
    if (queueCount == 0) return;
    bool firstTry = (tries == 0);
    if (!firstTry && millis() - lastSendMs < LINK_ACK_TIMEOUT_MS) return;   // still waiting

    if (tries > LINK_RETRIES) {   // 1 try + LINK_RETRIES repeats without ACK -> give up
      dropped++;
      removeFirstFromQueue();
      return;
    }
    writeFrame(queue[0]);
    tries++;
    lastSendMs = millis();
  }
}

namespace Link {
  void begin(MessageHandler h) {
    handler = h;
    port.begin(LINK_BAUD);
    // Start with a random sequence number so that a restarted unit is not
    // mistaken for a repeated frame by the other unit.
    nextSeq = (uint8_t)random(1, 255);
    lastRxMs = millis();
  }

  void update() {
    receiveBytes();
    sendPending();
  }

  bool sendReliable(Message msg) {
    if (queueCount >= LINK_QUEUE_SIZE) { dropped++; return false; }
    msg.seq = takeSeq();
    queue[queueCount++] = msg;
    return true;
  }

  void sendOnce(Message msg) {
    msg.seq = takeSeq();
    writeFrame(msg);
  }

  uint32_t lastRxMillis() { return lastRxMs; }
  uint16_t droppedCount() { return dropped; }
}
