# Building and Setup

This document describes the steps for building, flashing, and using both the Arduino and PC components of the environmental logger project.

---

## Arduino: Firmware Upload

1. **Clone/Download the Project**
   - Open the folder in the Arduino IDE.

2. **Install Dependencies**
   - Use Arduino Library Manager to install:
     - Adafruit DHT Sensor Library
     - Adafruit Unified Sensor
     - RTClib (by Adafruit)
     - LiquidCrystal_I2C

3. **Connect Your Hardware**
   - Wire up the sensors, LCD, SD, and RTC as described in [Hardware.md](Hardware.md).

4. **Edit Configuration if Needed**
   - Adjust pin numbers, sensor count, polling intervals in the `.ino` file or `SensorGlobals.h`.

5. **Select Board and Port in Arduino IDE**
   - Board: Arduino Uno/Nano/Mega/etc.
   - Port: See Arduino IDE "Tools > Port"

6. **Compile and Upload**
   - Click "Upload" in the IDE.

7. **Open Serial Monitor (optional)**
   - Baud Rate: 9600
   - Confirm "SD card ready" and see sensor logs.

## Python PC Utility: arduino_log_download.py

1. **Requirements**
   - Python 3.x
   - `pyserial` (`pip install pyserial`)

2. **Virtual Environment (optional but recommended)**
   ```sh
   python3 -m venv serial_env
   source serial_env/bin/activate  # macOS/Linux
   serial_env\Scripts\activate     # Windows
   pip install pyserial
   ```

3. **Running the Utility**
   ```sh
   python3 arduino_log_download.py --port [YOUR-PORT] --date YYYYMMDD
   ```

   See [PCUtility.md](PCUtility.md) for advanced usage and troubleshooting.

## PyInstaller and Standalone Executable

- To create a standalone executable (optional):
  1. `pip install pyinstaller`
  2. `python3 -m PyInstaller --onefile --distpath ./dist --workpath ./build --clean arduino_log_download.py`
  3. Executable will appear in `dist/`

## macOS Automator App

To create a double-clickable application to run `arduino_log_download.py` or a bundled executable on macOS:

1. Open **Automator** and select **New Document**.
2. Choose **Application** as the type of document.
3. In the search bar, type **"Run AppleScript"** and drag the action to the workflow area.
4. Paste the following AppleScript, adjusting paths if necessary:

```applescript
on run {input, parameters}
      set appPath to (POSIX path of (path to me))
      -- Remove trailing slash if present
      if appPath ends with "/" then
         set appPath to text 1 thru -2 of appPath
      end if
      if appPath ends with ".app" then
         set parentDir to do shell script "dirname " & quoted form of appPath
         set exePath to parentDir & "/arduino_log_download"
         do shell script "open -a Terminal " & quoted form of exePath
      else
         display dialog "Could not resolve app path." buttons {"OK"} default button "OK"
      end if
      return input
   end run
```

5. Save the Automator application in the same folder as `arduino_log_download` (the PyInstaller-built executable or script).
6. Double-click the app to download logs—the Python utility will open in Terminal.

*Tip: You can customize the script or path as needed for your own setup.*


## Further Reading

- [Hardware.md](Hardware.md): Detailed wiring and parts list
- [SensorConfig.md](SensorConfig.md): Customizing sensor arrays
- [DataLogging.md](DataLogging.md): How logs are formatted and managed
