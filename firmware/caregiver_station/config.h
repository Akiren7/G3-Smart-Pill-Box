// =============================================================================
// config.h - Settings of the CAREGIVER STATION (pins, timings, LCD)
// G3 Smart Pill Box - COM0454 Embedded Systems
//
// Change values only here. Pins must match ROL_REHBERLERI/00_GENEL.md.
// =============================================================================
#pragma once
#include <Arduino.h>

// ---------------------------------------------------------------------------
// Plan B feature flags
// ---------------------------------------------------------------------------
#define LINK_SERIAL   1   // wired SoftwareSerial link instead of nRF24L01

// LCD: our LCDs have an I2C backpack -> 0. Set 1 only if the Proteus
// simulation must use a parallel LM016L (03_PROTEUS.md, step 5).
#define LCD_PARALLEL  0
#define LCD_I2C_ADDR     0x27   // tried first
#define LCD_I2C_ALT_ADDR 0x3F   // tried if 0x27 does not answer

// Parallel LCD pins (used only when LCD_PARALLEL = 1)
#define LCD_PIN_RS 11
#define LCD_PIN_E  12
#define LCD_PIN_D4 13
#define LCD_PIN_D5 A0
#define LCD_PIN_D6 A1
#define LCD_PIN_D7 A2

// ---------------------------------------------------------------------------
// Pins
// ---------------------------------------------------------------------------
const uint8_t BTN_ACK_PIN    = 2;   // acknowledge alarm (button to GND)
const uint8_t BTN_UNLOCK_PIN = 3;   // remote unlock of a missed dose
const uint8_t BTN_MUTE_PIN   = 4;   // mute the buzzer for MUTE_MS
const uint8_t BUZZER_PIN     = 5;   // active buzzer
const uint8_t LED_GREEN_PIN  = 6;   // everything OK
const uint8_t LED_YELLOW_PIN = 7;   // a dose is due / being taken
const uint8_t LED_RED_PIN    = 8;   // alarm (blinking = not acknowledged yet)

#define LINK_RX_PIN 9               // SoftwareSerial RX  <- patient pin 10
#define LINK_TX_PIN 10              // SoftwareSerial TX  -> patient pin 9

// ---------------------------------------------------------------------------
// Serial ports
// ---------------------------------------------------------------------------
const uint32_t PC_BAUD = 115200;    // USB to the PC dashboard (JSON lines)
#define LINK_BAUD 9600
#define LINK_ACK_TIMEOUT_MS 300
#define LINK_RETRIES 3
#define LINK_QUEUE_SIZE 6

// ---------------------------------------------------------------------------
// Timings
// ---------------------------------------------------------------------------
const uint32_t LINK_TIMEOUT_MS   = 30000UL;   // no message for 30 s (3 heartbeats) -> LINK LOST
const uint32_t STATUS_JSON_MS    = 10000UL;   // HEARTBEAT line to the PC every 10 s
const uint32_t MUTE_MS           = 300000UL;  // MUTE silences the buzzer for 5 minutes
const uint16_t BUTTON_DEBOUNCE_MS = 30;
const uint16_t DISPLAY_MS        = 250;       // LCD refresh
const uint16_t EVENT_ALTERNATE_MS = 2000;     // switch between event text and vital signs
const uint16_t MESSAGE_MS        = 2000;      // short button feedback on the LCD
const uint32_t CLOCK_TOLERANCE_S = 60;        // resend the time if the patient clock differs more
