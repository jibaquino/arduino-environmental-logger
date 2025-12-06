# Troubleshooting

This guide helps you diagnose and resolve common issues encountered when using the Arduino environmental logging project.

---

## Hardware Issues

- **No Sensor Data / All Values NaN:**
  - Check wiring for each sensor.
  - Ensure sensors are powered and connected to the correct pins.
  - Use known-good DHT22 to rule out sensor failure.
  - Make sure `sensorPins` array in code matches your wiring.

- **LCD Shows "--.--" or "NaN":**
  - Indicates invalid sensor reading.
  - Double-check data pin for affected sensor and power supply stability.
  - Ensure delays between sensor polls aren't too short.

- **Project Resets or Freezes:**
  - Too many sensors for available RAM (Uno/Nano = 2KB).
  - Reduce `MAX_SENSORS`.
  - Disconnect components to isolate cause.

## SD Card / Logging Issues

- **"SD init failed! Check wiring and card.":**
  - Use quality SD card (tested in another device).
  - Confirm wiring (SPI: MOSI, MISO, SCK, CS pins).
  - Ensure CS pin in code matches your wiring.

- **"Log file not found." / No Data:**
  - No log exists for the selected date.
  - Ensure SD is inserted and formatted (FAT16/32).

- **CSV Not Logging New Data:**
  - SD card might be full or write-protected.
  - Check available space and card's physical lock switch.

## RTC Issues

- **Incorrect Time on Logs or LCD:**
  - RTC may need to be set with the serial command `TYYYY-MM-DD hh:mm:ss`.
  - Check coin cell battery in DS3231 module.

- **Fallback Time Used:**
  - If RTC fails to initialize, system uses elapsed time since boot (less accurate).

## Serial/PC Communication

- **No Serial Output:**
  - Confirm baud rate 9600 in Serial Monitor.
  - No other program should be using the port.

- **PC Utility Can't Open Port:**
  - Port number incorrect or in use.
  - Wait 5 seconds after reset/flash for Arduino to initialize.

## General

- **Labels Truncated:**
  - Labels >5 chars are truncated in logs/LCD.

- **Adding More Sensors Breaks Project:**
  - Review memory usage. AVR boards are limited—consider upgrading or optimizing.

- **Still Stuck?**
  - Review [Hardware.md](Hardware.md), [SensorConfig.md](SensorConfig.md), [Building.md](Building.md), and error messages from your serial monitor.

---

## No Official Support

This project is provided as-is. Troubleshooting is self-serve only—see the above guides and code comments for help.
