#include "TouchDrvAXS15231B.h"
#include "Arduino_DriveBus_Library.h"
#include "pin_config.h"
#include "Arduino.h"
#include <Wire.h>

#define LCD_WIDTH 180
#define LCD_HEIGHT 640

#define LCD_CS TFT_QSPI_CS
#define LCD_SCLK TFT_QSPI_SCK
#define LCD_SDIO0 TFT_QSPI_D0
#define LCD_SDIO1 TFT_QSPI_D1
#define LCD_SDIO2 TFT_QSPI_D2
#define LCD_SDIO3 TFT_QSPI_D3
#define LCD_RST TFT_QSPI_RST

static const uint8_t read_touchpad_cmd[] = {0xB5, 0xAB, 0xA5, 0x5A, 0x00, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00};

static constexpr unsigned long TOUCH_POLL_INTERVAL_MS = 20;

std::shared_ptr<Arduino_IIC_DriveBus> IIC_Bus =
    std::make_shared<Arduino_HWIIC>(TOUCH_IICSDA, TOUCH_IICSCL, &Wire);

volatile bool Touch_INT = false;

void AXS15231_Touch(void)
{
    Touch_INT = true;
}

bool TouchDrvAXS15231B::begin() {
    pinMode(TOUCH_RES, OUTPUT);
    pinMode(TOUCH_INT, INPUT_PULLUP);

    attachInterrupt(TOUCH_INT, AXS15231_Touch, FALLING);
    IIC_Bus->begin();
    
    return true;
}

bool TouchDrvAXS15231B::isPressed() {
    return Touch_INT || contactActive;
}

uint8_t TouchDrvAXS15231B::getPoint(int16_t *x_array, int16_t *y_array, uint8_t get_point) {
    const unsigned long now = millis();
    if (!contactActive || now - lastReadAt >= TOUCH_POLL_INTERVAL_MS) {
        // A touch interrupt starts polling. Keep reading until contact ends.
        Touch_INT = false;
        lastReadAt = now;
        uint8_t report[8] = {};
        const bool readOk = IIC_Bus->IIC_ReadCData_Data(0x3B, read_touchpad_cmd, sizeof(read_touchpad_cmd),
                                                      report, sizeof(report));
        contactActive = readOk && report[1] == 1 && (report[2] >> 4) == 0x08;
        if (!contactActive)
            return 0;

        lastX = ((report[4] & 0x0F) << 8) | report[5];
        lastY = LCD_HEIGHT - (((report[2] & 0x0F) << 8) | report[3]);
    }

    *x_array = lastX;
    *y_array = lastY;
    return 1;
}


void TouchDrvAXS15231B::sleep() {
    // No sleep mode known for this chip
}

const char *TouchDrvAXS15231B::getModelName() {
    return "AXS15231B";
}
