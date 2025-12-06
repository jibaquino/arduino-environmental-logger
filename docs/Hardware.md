# Hardware

This project is designed for memory-efficient environmental logging using Arduino-compatible boards and the following hardware:

## Required Components

- **DHT22 (AM2302) Humidity/Temperature Sensors**  
  Connect up to 6 (adjustable); each sensor uses one I/O pin for data.

- **DS3231 Real-Time Clock (RTC)**  
  I2C device; provides accurate timekeeping with battery backup.

- **I2C LCD Display**  
  16x2, compatible with LiquidCrystal_I2C; display project status, live readings.

- **SD Card Module**  
  Standard SPI SD module for log storage; requires dedicated chip select pin.

- **Arduino Board**  
  Typical targets: Uno, Nano, Mega, or any compatible device.

## Typical Connections

- **DHT22 Sensors**
  - Data lines to digital I/O pins (see `sensorPins[]` in code).
  - Power: 5V, GND.

- **DS3231 RTC**
  - I2C bus:  
    - SDA: A4 (Uno/Nano),  
    - SCL: A5 (Uno/Nano)
  - Power: 5V, GND.

- **I2C LCD**
  - Connects to same I2C bus as RTC.

- **SD Card Module**
  - SPI bus:  
    - MOSI: 11  
    - MISO: 12  
    - SCK: 13  
    - CS: pin 10 (by default, see `SD_CS_PIN`)
  - Power: 5V, GND

## Notes

- All devices designed for standard 5V levels.
- Pull-up resistors may be required on DHT and I2C lines (often included on breakout modules).
- Wires/pins for each DHT sensor are configurable in firmware.
- The project is optimized for minimal SRAM usage: everything is statically allocated, and sensor labels are stored in program flash.

See [SensorConfig.md](SensorConfig.md) for precise details on changing pins, numbers, and labels in code.
