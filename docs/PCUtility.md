# PC Utility: arduino_log_download.py

This document covers the use and features of the Python script for downloading logs from your Arduino logger to your computer.

---

## Overview

`arduino_log_download.py` allows you to request environmental logger CSV files directly from your Arduino over USB serial, saving them on your PC for later analysis.

## Features

- Works on Windows, macOS, and Linux with the `pyserial` library installed.
- Pulls a daily log (`YYYYMMDD.csv`) from the Arduino SD card via serial port.
- Interactive or command-line operation.
- Automatically saves logs to user-selected folders, with conflict-free filenames.

## Requirements

- Python 3.x
- `pyserial` package (`pip install pyserial`)
- Correct serial port (see serial monitor or Arduino IDE to identify your device)

## Usage

Basic examples (from a terminal):

```sh
# For today's log (default port as coded)
python3 arduino_log_download.py

# Request a specific date
python3 arduino_log_download.py --date 20251206

# Use a specific port and date
python3 arduino_log_download.py --port /dev/cu.usbmodem21102 --date 2025-12-05
```

If a date is not provided by flag or at prompt, today's date (RTC time on logger) is used.

## Interactive Prompts

- You may be prompted to enter a save directory (default is the script/executable's folder).
- The script will not overwrite your CSV files—each download gets a unique filename (like `YYYYMMDD-1.csv`, `YYYYMMDD-2.csv`).

## How It Works

1. Connects to the Arduino logger over the specified serial port (9600 baud).
2. Sends the "R [date]" serial command.
3. Reads all returned CSV lines over serial.
4. Saves them to a `.csv` file on your PC.

## Troubleshooting

- Ensure no other program (including Arduino IDE Serial Monitor) is using the port.
- On first run after flashing firmware, Arduino may reboot—wait a few seconds.
- If the script cannot open serial or finds no data, check correct port and wiring.

## Related Docs

- See [SerialCommands.md](SerialCommands.md) for the protocol sent to the Arduino.
- See [DataLogging.md](DataLogging.md) for CSV format and log details.
