# Serial Commands

This document explains the available commands users can send to the Arduino environmental logger over its serial interface.

---

## Supported Commands

Commands are case-insensitive. Responses are printed over the serial port.

### F
**List files on SD card**
- Usage: `F`
- Returns a list of all files present on the SD card's root.

### R [date]
**Read/export log for a specified date**
- Usage: `R` or `R YYYYMMDD` or `R YYYY-MM-DD`
- Returns the CSV file for the given date (or for today, if blank).

### C [date]
**Clear/delete log for a specified date**
- Usage: `C` or `C YYYYMMDD` or `C YYYY-MM-DD`
- Deletes the CSV file for the given date (or for today, if blank).

### TYYYY-MM-DD hh:mm:ss
**Set the real-time clock (RTC) date and time**
- Usage: `TYYYY-MM-DD hh:mm:ss`
- Sets the DS3231 RTC to the specified date and time.

---

## Notes

- Complete command strings must be sent (including return/newline); see your serial terminal configuration.
- Date parameters (`YYYYMMDD` or `YYYY-MM-DD`) select log files by day.
- Output for F/R will appear as text/CSV in your serial terminal.

## Error Messages

- If a date is not recognized, the Arduino replies with:  
  `Bad date. Use: R or R YYYYMMDD or R YYYY-MM-DD`

- For failed SD/file operations, look for:  
  `Log file not found.`, `Log cleared.`, `Failed to remove file.`, or similar messages.

---

See [PCUtility.md](PCUtility.md) for automating downloads from your PC.
