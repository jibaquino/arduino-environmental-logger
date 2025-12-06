# Example usage:
# python3 arduino_log_download.py
#   (uses default port and requests today's log)
# python3 arduino_log_download.py --date 20251206
# python3 arduino_log_download.py --port /dev/cu.usbmodem21102 --date 2025-12-05
#
# --date is an input argument, defaulting to empty (so today's log is used unless specified).
#
# Requires the 'pyserial' library.
import serial
import time
import sys
import argparse

# Requires the 'pyserial' library.
# Install with: pip install pyserial

DEFAULT_PORT = "/dev/cu.usbmodem21101"

def main():
    parser = argparse.ArgumentParser(description="Download Arduino log via serial and save to CSV file.")
    parser.add_argument("--port", default=DEFAULT_PORT, help="Serial port (default: %(default)s)")
    parser.add_argument("--date", default=None, help="Log date (YYYYMMDD or YYYY-MM-DD); blank for today")

    args = parser.parse_args()
    port = args.port
    if args.date is not None:
        date = args.date.strip()
    else:
        date = input("Enter log date (YYYYMMDD or YYYY-MM-DD), or press Enter for today: ").strip()

    try:
        ser = serial.Serial(port, 9600, timeout=2)
    except serial.SerialException as e:
        print(f"Error opening serial port: {e}")
        sys.exit(1)

    # Give Arduino time to reset/reboot
    print(f"Using serial port: {port}")
    print("Waiting for Arduino to initialize...")
    time.sleep(3)

    cmd = "R"
    if date:
        cmd += f" {date}"
    cmd += "\r\n"  # Typical Arduino expects CRLF

    # Flush initial output and send command
    ser.reset_input_buffer()
    print(f"Sending command: {cmd.strip()}")
    ser.write(cmd.encode('utf-8'))

    print("Reading log data...")
    import re
    lines = []
    capture = False

    start_time = time.time()
    while True:
        line = ser.readline()
        if line:
            decoded = line.decode('utf-8', errors='ignore').strip()
            if not capture:
                capture = True
            if capture and decoded:
                lines.append(decoded)
                print(decoded)
        # Stop after 5 seconds of inactivity or if user interrupts
        if time.time() - start_time > 5 and not line:
            break

    ser.close()

    import os
    import re
    from datetime import datetime

    def extract_date(lines, provided_date):
        # Priority: provided_date (can be YYYYMMDD or YYYY-MM-DD), else first data line, else today
        if provided_date:
            # Normalize YYYY-MM-DD to YYYYMMDD
            d = provided_date.replace("-", "")
            if len(d) == 8 and d.isdigit():
                return d
        # Try extract from CSV: 1,2025-12-06 13:30:00,... second column
        for line in lines:
            columns = line.split(",", 2)
            if len(columns) >= 2:
                match = re.match(r"(\d{4})-(\d{2})-(\d{2})", columns[1])
                if match:
                    return f"{match.group(1)}{match.group(2)}{match.group(3)}"
        # Fallback to today
        return datetime.now().strftime("%Y%m%d")
    
    if lines:
        # Default to directory of executable, whether running as a script or bundled with PyInstaller
        import sys
        if getattr(sys, 'frozen', False):
            default_dir = os.path.dirname(sys.executable)
        else:
            default_dir = os.path.dirname(os.path.abspath(__file__))
        save_dir = input(f"Enter directory to save CSV file (or press Enter for program folder [{default_dir}]): ").strip()
        if not save_dir:
            save_dir = default_dir
        os.makedirs(save_dir, exist_ok=True)

        # Determine date string for filename
        date_used = extract_date(lines, date)
        # Find next available number for this date in the chosen directory
        n = 1
        while True:
            out_filename = os.path.join(save_dir, f"{date_used}-{n}.csv")
            if not os.path.exists(out_filename):
                break
            n += 1
        with open(out_filename, "w", encoding="utf-8") as f:
            f.write('\n'.join(lines) + '\n')
        print(f"Saved log data to {out_filename}")
    else:
        print("No log data received.")

if __name__ == "__main__":
    main()
