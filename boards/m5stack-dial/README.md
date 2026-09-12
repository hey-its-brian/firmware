# Bruce on the M5Stack Dial

Build with `pio run -e m5stack-dial`, flash with `pio run -e m5stack-dial -t upload`.

## Hardware map

| Function | GPIO | Notes |
|---|---|---|
| Encoder A / B | 40 / 41 | Quadrature, pulled up |
| Push button (wake) | 42 | Active low, Select |
| Touch INT | 14 | FT3267 on internal I2C (0x38) |
| Internal I2C SDA / SCL | 11 / 12 | Touch, RFID (WS1850S 0x28), RTC (BM8563 0x51) |
| Port A (red) | 13 SDA / 15 SCL | Grove I2C |
| Port B (black) | 1 / 2 | Grove GPIO |
| Buzzer | 3 | Passive |
| LCD | SCK 6, MOSI 5, DC 4, CS 7, RST 8, BL 9 | GC9A01 via M5GFX |
| Power hold | 46 | Handled by M5Unified |

## Controls

- Rotate the ring for Previous / Next.
- Press the ring for Select.
- Touch uses the standard Bruce heat map: tap the top left of the screen for Esc,
  left third for Previous, right third for Next, centre for Select.
- Press Select while the ring is turning to send Esc (same as the DinMeter).

## Design notes

- Display and touch go through M5Unified / M5GFX, which auto-detects the Dial.
  No TFT_eSPI config is needed.
- The panel is round, so `ROUND_DISPLAY` tells the M5GFX HAL to draw Bruce's
  rectangular UI into a 180x150 landscape viewport centred on the glass and to
  replace the rounded-rectangle frame with a ring at the panel edge. See
  `lib/HAL/display/README.md`. Touch coordinates are shifted into that viewport
  in `interface.cpp`; taps on the curved margins snap to the nearest edge.
- The user I2C bus defaults to the internal bus so the built-in RFID reader works
  with the "M5 RFID2" module setting out of the box. Change the I2C pins in
  Config > Pins to 13 / 15 to use a Grove unit on Port A instead.
- The Dial has no battery gauge, so the status bar battery icon is hidden.
- The bit-banged SPI bus for CC1101 / NRF24 / SD modules spans both Grove ports:
  SCK 15, MOSI 1, MISO 2, CS 13. Nothing else can use those ports at the same time.
