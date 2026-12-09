#ifndef _M5_ANGLE8_H_
#define _M5_ANGLE8_H_

#include <Arduino.h>
#include <Wire.h>

/*! Factory default I2C address of the Unit-8Angle. */
#define ANGLE8_I2C_ADDR 0x43

/* Register map, see docs/8Angle_I2C_Protocol.pdf */
#define ANGLE8_ANALOG_INPUT_12B_REG 0x00  // 8 ch * 2 bytes, 0 ~ 4095, LSB first
#define ANGLE8_ANALOG_INPUT_8B_REG  0x10  // 8 ch * 1 byte,  0 ~ 255
#define ANGLE8_DIGITAL_INPUT_REG    0x20  // switch input, 1 bit per channel
#define ANGLE8_RGB_24B_REG          0x30  // 9 LED * 4 bytes (R, G, B, bright)
#define ANGLE8_FW_VERSION_REG       0xFE  // firmware version, read only
#define ANGLE8_ADDRESS_REG          0xFF  // I2C address setting

#define ANGLE8_TOTAL_LED    9
#define ANGLE8_TOTAL_ADC    8
#define ANGLE8_TOTAL_SWITCH 8

typedef enum { _8bit = 0, _12bit } angle8_analog_read_mode_t;

class M5_ANGLE8 {
   private:
    uint8_t _addr;
    TwoWire *_wire;
    bool writeBytes(uint8_t addr, uint8_t reg, const uint8_t *buffer,
                    uint8_t length);
    bool readBytes(uint8_t addr, uint8_t reg, uint8_t *buffer, uint8_t length);

   public:
    M5_ANGLE8(uint8_t addr = ANGLE8_I2C_ADDR, TwoWire *wire = &Wire);

    /*! @brief Initialize the I2C bus and probe the device.
        @param addr I2C address of the unit, 0x08 ~ 0x7F.
        @param sda  SDA pin, pass -1 to keep the default pins of the board.
        @param scl  SCL pin, pass -1 to keep the default pins of the board.
        @return True if the device acknowledged, otherwise false. */
    bool begin(uint8_t addr = ANGLE8_I2C_ADDR, int sda = -1, int scl = -1);

    /*! @brief Probe the device on the current address.
        @return True if the device acknowledged, otherwise false. */
    bool isConnected();

    /*! @brief Get the address the driver currently uses. */
    uint8_t getDeviceAddr();

    /*! @brief Write a new address to the device and use it from now on.
        @param addr New I2C address, 0x08 ~ 0x7F.
        @return True if the device acknowledged on the new address. */
    bool setDeviceAddr(uint8_t addr);

    /*! @brief Read the firmware version.
        @return Firmware version, 0 when the read failed. */
    uint8_t getVersion();

    /*! @brief Set the color and brightness of one LED.
        @param ch     LED index, 0 ~ 8 (LED0 ~ LED8 in the silkscreen).
        @param color  24 bit RGB value, e.g. 0xFF0000 for red.
        @param bright Brightness, 0 ~ 100.
        @return True on success, otherwise false. */
    bool setLEDColor(uint8_t ch, uint32_t color, uint8_t bright = 100);

    /*! @brief Set the color and brightness of one LED.
        @param ch LED index, 0 ~ 8.
        @param red, green, blue Color components, 0 ~ 255.
        @param bright Brightness, 0 ~ 100.
        @return True on success, otherwise false. */
    bool setLEDColor(uint8_t ch, uint8_t red, uint8_t green, uint8_t blue,
                     uint8_t bright = 100);

    /*! @brief Set the same color on all LEDs.
        @param color  24 bit RGB value.
        @param bright Brightness, 0 ~ 100.
        @return True on success, otherwise false. */
    bool setAllLEDColor(uint32_t color, uint8_t bright = 100);

    /*! @brief Read the raw switch register, one bit per channel.
        @return Bit mask of the switch inputs, 0 when the read failed. */
    uint8_t getDigitalInput();

    /*! @brief Read one switch input.
        @param ch Switch channel, 0 ~ 7.
        @return True when the switch is pressed. */
    bool getSwitch(uint8_t ch);

    /*! @brief Read one analog channel.
        @param ch  Channel index, 0 ~ 7.
        @param bit _8bit for 0 ~ 255, _12bit for 0 ~ 4095.
        @return Conversion result, 0 when the read failed. */
    uint16_t getAnalogInput(uint8_t ch, angle8_analog_read_mode_t bit = _8bit);
};

#endif
