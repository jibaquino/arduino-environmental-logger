# Data Logging

This document covers how environmental data is recorded, the CSV file format, storage, and log management on the SD card.

---

## SD Card Initialization

- The project uses an SD card module connected via SPI.
- SD card is initialized at startup; logs will not be recorded if SD init fails, but real-time display and serial commands still work.

## Log File Naming

- Logs are stored as daily CSVs, named: `YYYYMMDD.csv` (e.g., `20251206.csv`).
- The active log file is selected using the current RTC date each time a record is made.

## Writing Log Entries

- Each time a sensor is read, its number, timestamp, label, pin, temperature, and humidity are recorded.
- The system ensures correct line numbering across power cycles by counting log lines on startup.
- If the file is new/empty, a header is written:
  ```
  No.,Timestamp,Sensor Label,Sensor Pin,Temperature,Humidity
  ```

## CSV Record Example

```
1,2025-12-06 13:30:00,MERC,6,24.30,41.20
2,2025-12-06 13:30:06,VENS,7,23.10,42.70
```

- `No.`: Line number within the CSV (also resets each new day).
- `Timestamp`: Sourced from RTC, or elapsed time since boot if RTC is unavailable.
- `Sensor Label`: 5-character ID.
- `Sensor Pin`: Physical Arduino I/O pin for the DHT22.
- `Temperature`: Degrees Celsius, or blank or 'NaN' if not valid.
- `Humidity`: %RH, or blank or 'NaN' if not valid.

## Log Management

### Supported File Operations (via serial commands):

- **List files**: View all CSVs on SD (`F`)
- **Read log**: Output a CSV for a specific date over serial (`R [date]`)
- **Clear log**: Delete a CSV for a specific date (`C [date]`)

See [SerialCommands.md](SerialCommands.md) for command syntax.

## Error Handling

- Failed SD writes are reported over serial.
- Logging proceeds regardless of individual sensor validity (invalid readings are blank/NaN).
- SD write failures do not halt sensor acquisition or display.

## Related Files

- `Logger.h` – log, list, and clear operations
- `SerialCommands.h` – command input
- Arduino main sketch – invokes logging in the main loop
