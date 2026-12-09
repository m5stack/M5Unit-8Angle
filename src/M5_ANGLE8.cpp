#include "M5_ANGLE8.h"

M5_ANGLE8::M5_ANGLE8(uint8_t addr, TwoWire *wire) : _addr(addr), _wire(wire) {
}

/*! @brief Initialize the ANGLE8.
    @return True if the init was successful, otherwise false. */
bool M5_ANGLE8::begin(uint8_t addr, int sda, int scl) {
    _addr = addr;
    if (_wire == nullptr) _wire = &Wire;
    if (sda >= 0 && scl >= 0) {
        _wire->begin(sda, scl);
    } else {
        _wire->begin();
    }
    delay(10);
    return isConnected();
}

/*! @brief Probe the device on the current address.
    @return True if the device acknowledged, otherwise false. */
bool M5_ANGLE8::isConnected() {
    if (_wire == nullptr) return false;
    _wire->beginTransmission(_addr);
    return _wire->endTransmission() == 0;
}

/*! @brief Write a certain length of data to the specified register address.
    @return True if the write was successful, otherwise false. */
bool M5_ANGLE8::writeBytes(uint8_t addr, uint8_t reg, const uint8_t *buffer,
                           uint8_t length) {
    if (_wire == nullptr) return false;
    _wire->beginTransmission(addr);
    _wire->write(reg);
    for (uint8_t i = 0; i < length; i++) {
        _wire->write(buffer[i]);
    }
    return _wire->endTransmission() == 0;
}

/*! @brief Read a certain length of data from the specified register address.
    @return True if the read was successful, otherwise false. */
bool M5_ANGLE8::readBytes(uint8_t addr, uint8_t reg, uint8_t *buffer,
                          uint8_t length) {
    if (_wire == nullptr) return false;
    _wire->beginTransmission(addr);
    _wire->write(reg);
    if (_wire->endTransmission(false) != 0) return false;
    if (_wire->requestFrom(addr, length) != length) return false;
    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = _wire->read();
    }
    return true;
}

/*! @brief Get the address the driver currently uses. */
uint8_t M5_ANGLE8::getDeviceAddr() {
    return _addr;
}

/*! @brief Set the addr of device.
    @return True if the device acknowledged on the new address. */
bool M5_ANGLE8::setDeviceAddr(uint8_t addr) {
    if (addr > 0x7F || addr < 0x08) return false;
    uint8_t new_addr = addr;
    if (!writeBytes(_addr, ANGLE8_ADDRESS_REG, &new_addr, 1)) return false;
    delay(5);
    _addr = new_addr;
    return isConnected();
}

/*! @brief Get the Version of Firmware.
    @return Firmware version, 0 when the read failed. */
uint8_t M5_ANGLE8::getVersion() {
    uint8_t data = 0;
    if (!readBytes(_addr, ANGLE8_FW_VERSION_REG, &data, 1)) return 0;
    return data;
}

/*! @brief Set the color of led lights.
    @return True if the write was successful, otherwise false. */
bool M5_ANGLE8::setLEDColor(uint8_t ch, uint32_t color, uint8_t bright) {
    uint8_t red   = (color >> 16) & 0xFF;
    uint8_t green = (color >> 8) & 0xFF;
    uint8_t blue  = color & 0xFF;
    return setLEDColor(ch, red, green, blue, bright);
}

/*! @brief Set the color of led lights.
    @return True if the write was successful, otherwise false. */
bool M5_ANGLE8::setLEDColor(uint8_t ch, uint8_t red, uint8_t green,
                            uint8_t blue, uint8_t bright) {
    if (ch >= ANGLE8_TOTAL_LED) return false;
    if (bright > 100) bright = 100;
    uint8_t data[4] = {red, green, blue, bright};
    uint8_t reg     = ch * 4 + ANGLE8_RGB_24B_REG;
    return writeBytes(_addr, reg, data, sizeof(data));
}

/*! @brief Set the same color on all LEDs.
    @return True if all writes were successful, otherwise false. */
bool M5_ANGLE8::setAllLEDColor(uint32_t color, uint8_t bright) {
    bool ok = true;
    for (uint8_t ch = 0; ch < ANGLE8_TOTAL_LED; ch++) {
        if (!setLEDColor(ch, color, bright)) ok = false;
    }
    return ok;
}

/*! @brief Get digital singal input, one bit per channel.
    @return Bit mask of the switch inputs, 0 when the read failed. */
uint8_t M5_ANGLE8::getDigitalInput() {
    uint8_t data = 0;
    if (!readBytes(_addr, ANGLE8_DIGITAL_INPUT_REG, &data, 1)) return 0;
    return data;
}

/*! @brief Read one switch input.
    @return True when the switch is pressed. */
bool M5_ANGLE8::getSwitch(uint8_t ch) {
    if (ch >= ANGLE8_TOTAL_SWITCH) return false;
    return (getDigitalInput() >> ch) & 0x01;
}

/*! @brief Get analog singal input.
    @return Conversion result, 0 when the read failed. */
uint16_t M5_ANGLE8::getAnalogInput(uint8_t ch, angle8_analog_read_mode_t bit) {
    if (ch >= ANGLE8_TOTAL_ADC) return 0;
    if (bit == _8bit) {
        uint8_t data = 0;
        uint8_t reg  = ch + ANGLE8_ANALOG_INPUT_8B_REG;
        if (!readBytes(_addr, reg, &data, 1)) return 0;
        return data;
    }
    uint8_t data[2] = {0, 0};
    uint8_t reg     = ch * 2 + ANGLE8_ANALOG_INPUT_12B_REG;
    if (!readBytes(_addr, reg, data, sizeof(data))) return 0;
    return (uint16_t)((data[1] << 8) | data[0]);
}
