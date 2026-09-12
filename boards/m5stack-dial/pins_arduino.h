#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include "soc/soc_caps.h"
#include <stdint.h>

// M5Stack Dial (StampS3 core, ESP32-S3FN8, 8MB flash, no PSRAM)
// Round 1.28" GC9A01 240x240 LCD with FT3267 capacitive touch,
// rotary encoder, WS1850S RFID (I2C 0x28), BM8563 RTC (I2C 0x51), buzzer.

#define USB_VID 0x303a
#define USB_PID 0x1001

static const uint8_t TX = 43;
static const uint8_t RX = 44;

static const uint8_t TXD2 = 17;
static const uint8_t RXD2 = 18;

// Internal I2C bus (touch, RFID, RTC)
static const uint8_t SDA = 11;
static const uint8_t SCL = 12;

// Default SPI pins: the grove-port bus Bruce uses for CC1101 / NRF24 / SD modules.
// The LCD has its own SPI (SCK 6, MOSI 5, DC 4, CS 7, RST 8, BL 9) managed by M5GFX.
static const uint8_t SS = 13;
static const uint8_t MOSI = 1;
static const uint8_t MISO = 2;
static const uint8_t SCK = 15;

// Port A (red, I2C grove): G13 SDA, G15 SCL
// Port B (black, GPIO grove): G1, G2
static const uint8_t G1 = 1;
static const uint8_t G2 = 2;
static const uint8_t G13 = 13;
static const uint8_t G15 = 15;

// Front panel
static const uint8_t ENC_A = 40;
static const uint8_t ENC_B = 41;
static const uint8_t BTN_WAKE = 42;
static const uint8_t TOUCH_INT = 14;
static const uint8_t BUZZER = 3;
static const uint8_t PWR_HOLD = 46;

#endif /* Pins_Arduino_h */
