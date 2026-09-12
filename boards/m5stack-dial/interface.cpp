#include "core/bus_HAL.h"
#include "core/powerSave.h"
#include "core/display.h"
#include "core/utils.h"
#include <M5Unified.h>
#include <interface.h>

// Rotary encoder
#include <rotary_decoder.h>
RotaryDecoder *encoder = nullptr;
void pollEncoder(void) { encoder->poll(); }

/***************************************************************************************
** Function name: _setup_gpio()
** Location: main.cpp
** Description:   initial setup for the device
***************************************************************************************/
void _setup_gpio() {
    M5.begin();
    setSysI2CBus(M5.In_I2C.getPort() == I2C_NUM_1 ? &Wire1 : &Wire);
#if defined(HAS_RTC)
    _rtc.setWire(getSysI2CBus());
#endif
    bruceConfig.colorInverted = 0;

    // The Dial ships with a WS1850S (MFRC522 compatible) RFID reader on the internal I2C
    // bus, so default the user I2C bus to it. This runs before bruceConfigPins.fromFile(),
    // so a saved pin config (e.g. Port A for external units) still wins.
    bruceConfigPins.i2c_bus = bruceConfigPins.sys_i2c;

    pinMode(ENCODER_KEY, INPUT);
    pinMode(ENCODER_INA, INPUT_PULLUP);
    pinMode(ENCODER_INB, INPUT_PULLUP);
    encoder = new RotaryDecoder();
    encoder->begin(ENCODER_INA, ENCODER_INB, 2);
}

/*********************************************************************
** Function: setBrightness
** location: settings.cpp
** set brightness value
**********************************************************************/
void _setBrightness(uint8_t brightval) { M5.Display.setBrightness(brightval); }

/***************************************************************************************
** Function name: getBattery()
** location: display.cpp
** Description:   Delivers the battery value from 1-100
** The Dial has no user battery (USB or 6-36V DC input), so report 0 to hide the icon.
***************************************************************************************/
int getBattery() { return 0; }

/*********************************************************************
** Function: InputHandler
** Handles the variables PrevPress, NextPress, SelPress, AnyKeyPress and EscPress
** Encoder rotation = Prev/Next, encoder button = Select, touch = heat map
** (tap top-left corner for Esc, see touchHeatMap in core/utils.cpp).
**********************************************************************/
void InputHandler(void) {
    static unsigned long tm = millis(); // debounce for buttons
    static unsigned long lastEncoderMoveMs = 0;
    static int posDifference = 0;
    static int lastPos = 0;
    bool sel = !LOW;

    int newPos = encoder->getPosition();
    if (newPos != lastPos) {
        posDifference += (newPos - lastPos);
        RotaryNetSteps += (newPos - lastPos);
        lastPos = newPos;
        lastEncoderMoveMs = millis();
    } else if (posDifference != 0 && millis() - lastEncoderMoveMs > 30) {
        // Drop any stale queued steps once the encoder has stopped moving.
        posDifference = 0;
    }

    if (millis() - tm < 200 && !LongPress) return;

    sel = digitalRead(ENCODER_KEY);

    // Touch: M5.update() polls the FT3267 over the internal I2C bus, which the RFID
    // driver may be using, so skip this tick rather than collide with it.
    bool touched = false;
    m5::touch_detail_t t;
    if (trylockSysI2CBus()) {
        M5.update();
        unlockSysI2CBus();
        t = M5.Touch.getDetail();
        touched = t.isPressed() || t.isHolding();
    }

    if (posDifference != 0 || sel == LOW || touched) {
        if (!wakeUpScreen()) AnyKeyPress = true;
        else return;
    }
    if (posDifference > 0) {
        PrevPress = true;
        posDifference--;
    }
    if (posDifference < 0) {
        NextPress = true;
        posDifference++;
    }

    if (sel == LOW) {
        posDifference = 0;
        SelPress = true;
        tm = millis();
    }

    if (touched) {
        tm = millis();
        // M5GFX already applies the display rotation to touch coordinates. Bruce draws into
        // a rectangular viewport centred on the round panel (ROUND_DISPLAY), so shift the
        // touch into viewport space and clamp taps on the curved margins to the nearest edge.
        int x = t.x - tft.offsetX();
        int y = t.y - tft.offsetY();
        int maxX = tft.width() - 1;
        int maxY = tft.height() - 1;
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x > maxX) x = maxX;
        if (y > maxY) y = maxY;
        touchPoint.x = x;
        touchPoint.y = y;
        touchPoint.pressed = true;
        touchHeatMap(touchPoint);
    }

    if (PrevPress && SelPress) {
        EscPress = true;
        SelPress = false;
        PrevPress = false;
    }
}

/*********************************************************************
** Function: powerOff
** location: mykeyboard.cpp
** Turns off the device (or try to)
**********************************************************************/
void powerOff() { M5.Power.powerOff(); }
void goToDeepSleep() { M5.Power.deepSleep(); }

/*********************************************************************
** Function: checkReboot
** location: mykeyboard.cpp
** Btn logic to turn off the device (name is odd btw)
**********************************************************************/
void checkReboot() {}
