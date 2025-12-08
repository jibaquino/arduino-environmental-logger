# Environmental Logger – Arduino Project

This project is a self-contained environmental datalogger for Arduino boards with minimal memory usage. It records temperature and humidity using up to 6 DHT22 sensors, a DS3231 RTC, SD card, and I2C LCD.

**Provided as-is — not maintained or supported. Fork and use freely. See [CONTRIBUTING.md](CONTRIBUTING.md).**

---

## Quick Start

1. **Wire up your Arduino** per [docs/Hardware.md](docs/Hardware.md).
2. **Flash the firmware** [src/src.ino](src/src.ino).
3. **Install required libraries** (see [docs/Building.md](docs/Building.md)).
4. **Configure sensors if needed** ([docs/SensorConfig.md](docs/SensorConfig.md)).
5. **Check live data** on the LCD or log files on SD.

---

## Documentation

- [docs/Hardware.md](docs/Hardware.md) — Parts, wiring, and board support
- [docs/SoftwareArchitecture.md](docs/SoftwareArchitecture.md) — Program structure and module mapping
- [docs/SensorConfig.md](docs/SensorConfig.md) — Pins, adding/removing sensors, arrays
- [docs/DataLogging.md](docs/DataLogging.md) — CSV log format, SD failover
- [docs/SerialCommands.md](docs/SerialCommands.md) — Full serial protocol, request or clear logs, set RTC
- [docs/Display.md](docs/Display.md) — LCD user interface
- [docs/PCUtility.md](docs/PCUtility.md) — Retrieve logs via Python script
- [docs/Building.md](docs/Building.md) — Firmware/Python setup, build and upload steps
- [docs/Troubleshooting.md](docs/Troubleshooting.md) — Error messages, hardware/software faults, FAQ
- [docs/FileReference.md](docs/FileReference.md) — Project file and code overview

See each individual doc for details. All support is strictly self-serve; no questions will be answered.

---

## License

MIT (see LICENSE.md).
