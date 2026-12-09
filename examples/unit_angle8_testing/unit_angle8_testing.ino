/*
 * Unit-8Angle demo: read the 8 potentiometers / switch inputs and drive the
 * 9 RGB LEDs. Runs on any board supported by M5Unified.
 */
#include <M5Unified.h>

#include "M5_ANGLE8.h"

M5_ANGLE8 angle8;

static const uint32_t kPalette[] = {
    0xFF0000, 0xFF7F00, 0xFFD700, 0x00FF00, 0x00FFFF, 0x0000FF, 0x8B00FF,
};
static const uint8_t kPaletteSize = sizeof(kPalette) / sizeof(kPalette[0]);

void showStatus() {
    M5.Display.fillScreen(TFT_BLACK);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setCursor(8, 8);
    M5.Display.printf("Unit-8Angle\nFW: %u\nADDR: 0x%02X",
                      (unsigned)angle8.getVersion(),
                      (unsigned)angle8.getDeviceAddr());
}

void drawADC() {
    M5.Display.fillRect(0, 30, M5.Display.width(), ANGLE8_TOTAL_ADC * 18,
                        TFT_BLACK);
    for (uint8_t ch = 0; ch < ANGLE8_TOTAL_ADC; ch++) {
        uint16_t value = angle8.getAnalogInput(ch, _12bit);
        int length     = value * 110 / 4095;
        int y          = 34 + ch * 18;
        M5.Display.drawRect(4, y, 112, 12, TFT_WHITE);
        if (length > 0) {
            M5.Display.fillRect(5, y + 1, length, 10, TFT_GREENYELLOW);
        }
        M5.Display.setCursor(124, y);
        M5.Display.printf("CH%u %4u", (unsigned)ch, (unsigned)value);
    }
}

void ledSweep(uint8_t bright, uint32_t step_ms) {
    for (uint8_t offset = 0; offset < ANGLE8_TOTAL_LED; offset++) {
        for (uint8_t ch = 0; ch < ANGLE8_TOTAL_LED; ch++) {
            angle8.setLEDColor(ch, kPalette[(ch + offset) % kPaletteSize],
                               bright);
        }
        delay(step_ms);
        if (angle8.getDigitalInput() != 0) break;
    }
}

void setup() {
    M5.begin();
    Serial.begin(115200);
    M5.Display.setTextColor(TFT_WHITE);
    M5.Display.setTextSize(1);

    while (!angle8.begin()) {
        Serial.println("Unit-8Angle not found, check the I2C connection");
        M5.Display.fillScreen(TFT_BLACK);
        M5.Display.setCursor(8, 8);
        M5.Display.setTextColor(TFT_RED);
        M5.Display.println("Unit-8Angle not found!");
        delay(500);
    }

    Serial.printf("Unit-8Angle found, FW version %u\n",
                  (unsigned)angle8.getVersion());
    showStatus();
    angle8.setAllLEDColor(0xFFFFFF, 20);
}

void loop() {
    M5.update();

    // Press the switch of any channel to show the potentiometer values.
    if (angle8.getDigitalInput() != 0) {
        drawADC();
        delay(30);
        return;
    }

    // No switch pressed: run the LED animation.
    ledSweep(30, 50);
    if (M5.BtnA.wasClicked()) showStatus();
}
