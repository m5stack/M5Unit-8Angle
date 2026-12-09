# M5Unit-8Angle

Arduino library for the M5Stack **Unit-8Angle**: 8 potentiometers (12 bit ADC),
8 switch inputs and 9 RGB LEDs, all behind one I2C interface.

## Features

- 8 analog channels, 8 bit (0 ~ 255) or 12 bit (0 ~ 4095) resolution
- 8 switch inputs, readable one by one or as a bit mask
- 9 RGB LEDs, per LED color and brightness (0 ~ 100)
- Firmware version read back
- I2C address changeable at runtime
- Works with `Wire` / `Wire1` and with custom SDA / SCL pins

## Installation

**Arduino IDE** — *Sketch → Include Library → Add .ZIP Library…* after
downloading this repository, or clone it into your sketchbook `libraries`
folder:

```bash
git clone https://github.com/m5stack/M5Unit-8Angle.git
```

**PlatformIO**

```ini
lib_deps = https://github.com/m5stack/M5Unit-8Angle.git
```

The library is not yet listed in the Arduino Library Manager index, so for now
it has to be installed manually as described above.

## Wiring

| Unit-8Angle | Controller |
| ----------- | ---------- |
| GND         | GND        |
| 5V          | 5V         |
| SDA         | SDA        |
| SCL         | SCL        |

Default I2C address is `0x43`. Use `setDeviceAddr()` to change it, the value is
stored in the unit and survives a power cycle.

## Usage

```cpp
#include <M5Unified.h>
#include "M5_ANGLE8.h"

M5_ANGLE8 angle8;

void setup() {
    M5.begin();
    if (!angle8.begin()) {          // optional: angle8.begin(0x43, 32, 33)
        Serial.println("Unit-8Angle not found");
    }
    angle8.setLEDColor(0, 0xFF0000, 100);   // LED0 red, full brightness
}

void loop() {
    uint16_t value = angle8.getAnalogInput(0, _12bit);  // 0 ~ 4095
    if (angle8.getSwitch(0)) Serial.println(value);
    delay(20);
}
```

`#include "M5UNIT_8Angle.h"` is equivalent to `#include "M5_ANGLE8.h"`.

## API

| Method | Description |
| ------ | ----------- |
| `bool begin(uint8_t addr = 0x43, int sda = -1, int scl = -1)` | Init the bus and probe the device |
| `bool isConnected()` | Probe the device |
| `bool setDeviceAddr(uint8_t addr)` | Write a new I2C address, 0x08 ~ 0x7F |
| `uint8_t getDeviceAddr()` | Address currently used by the driver |
| `uint8_t getVersion()` | Firmware version, `0` on error |
| `uint16_t getAnalogInput(uint8_t ch, angle8_analog_read_mode_t bit = _8bit)` | Channel 0 ~ 7, `_8bit` or `_12bit` |
| `uint8_t getDigitalInput()` | Switch register as a bit mask, one bit per channel |
| `bool getSwitch(uint8_t ch)` | Single switch, channel 0 ~ 7 |
| `bool setLEDColor(uint8_t ch, uint32_t color, uint8_t bright = 100)` | LED 0 ~ 8, 24 bit RGB |
| `bool setLEDColor(uint8_t ch, uint8_t r, uint8_t g, uint8_t b, uint8_t bright = 100)` | LED 0 ~ 8, separate components |
| `bool setAllLEDColor(uint32_t color, uint8_t bright = 100)` | Same color on all 9 LEDs |

Read functions return `0` / `false` when the I2C transfer fails; use
`isConnected()` if you need to tell a failure apart from a real `0` reading.

## Register map

| Register | Content |
| -------- | ------- |
| `0x00` ~ `0x0F` | Analog input, 8 channels × 2 bytes, 0 ~ 4095, LSB first |
| `0x10` ~ `0x17` | Analog input, 8 channels × 1 byte, 0 ~ 255 |
| `0x20` | Switch input, one bit per channel |
| `0x30` ~ `0x53` | 9 LEDs × 4 bytes (R, G, B, brightness), brightness 0 ~ 100 |
| `0xFE` | Firmware version (read only) |
| `0xFF` | I2C address setting, default `0x43` |

## Example

`examples/unit_angle8_testing` shows the potentiometer values while a switch is
pressed and runs an LED animation otherwise. It needs
[M5Unified](https://github.com/m5stack/M5Unified), which the Arduino Library
Manager installs automatically as a dependency.

## Related Link

- [Document & Datasheet - M5Unit-8Angle](https://docs.m5stack.com/en/unit/UNIT%208Angle)
- [I2C Protocol](https://github.com/m5stack/M5Unit-8Angle/blob/main/docs/8Angle_I2C_Protocol.pdf)

## License

- [M5Unit-8Angle - MIT](LICENSE)
