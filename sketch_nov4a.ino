// DHT + RTC (resilient) + SD daily logging + I2C LCD (CS = D10), low SRAM
// - Resilient RTC: never blocks on RTC failure; falls back to millis-based time and can recover I2C
// - CSV includes a line number and timestamp; logs directly to SD (no large line buffer)
// - LCD cycles through sensors every lcdCycleMs while waiting for the next log
// - Commands:
//   R [YYYYMMDD|YYYY-MM-DD]   read today's or specific date’s file
//   C [YYYYMMDD|YYYY-MM-DD]   clear today's or specific date’s file
//   L                         log once immediately
//   TYYYY-MM-DD hh:mm:ss      set RTC time
//   I <seconds>               set LCD cycle interval (e.g., I 2)

// Libraries
#include "DHT.h"
#include <Adafruit_Sensor.h>
#include <RTClib.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <LiquidCrystal_I2C.h>
#include <string.h>

// ----- Configuration -----
#define DHTTYPE DHT22
const uint8_t DHT_PINS[] = { 6 }; // keep off SPI pins D10–D13 on Uno/Nano
const uint8_t NUM_SENSORS = sizeof(DHT_PINS) / sizeof(DHT_PINS[0]);
const int SD_CS_PIN = 10;                        // adjust if your SD module uses a different CS
const unsigned long LOG_INTERVAL_MS = 300000;      // 5min between readings

// LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);              // change to 0x3F if your LCD uses that address

// ----- Globals -----
RTC_DS3231 rtc;
// Keeping dynamic allocations for DHT per your preference
DHT* dhts[NUM_SENSORS];
unsigned long lastLogMs = 0;
char currentFileName[16] = "";                  // "YYYYMMDD.csv"
bool sdReady = false;

// Cached readings for LCD cycling
float lastTemps[NUM_SENSORS];
float lastHums[NUM_SENSORS];
bool lastHasT[NUM_SENSORS];
bool lastHasH[NUM_SENSORS];

// LCD cycle state
uint8_t lcdSensorIndex = 0;
unsigned long lastLcdMs = 0;
// Adjustable LCD cycle interval (milliseconds). Default 1 second.
unsigned long lcdCycleMs = 3000;

// Line number (continues from existing file on boot)
unsigned long lineCounter = 0;
// Small scratch buffers
char tsBuf[20];   // "YYYY-MM-DD HH:MM:SS"
char tBuf[10];
char hBuf[10];

// Resilient RTC state
bool rtcOk = false;
unsigned long fallbackStartMs = 0;
uint32_t fallbackEpoch = 0; // seconds since epoch baseline

// ----- Utils -----
int freeRam() {
  extern int __heap_start, *__brkval;
  int v;
  return (int)&v - (int)(__brkval == 0 ? &__heap_start : __brkval);
}

static void formatTimestamp(const DateTime& t, char* out, size_t outSize) {
  // YYYY-MM-DD HH:MM:SS
  snprintf(out, outSize, "%04u-%02u-%02u %02u:%02u:%02u",
           t.year(), t.month(), t.day(), t.hour(), t.minute(), t.second());
}

static void setDailyFilename(const DateTime& t) {
  // YYYYMMDD.csv
  snprintf(currentFileName, sizeof(currentFileName),
           "%04u%02u%02u.csv", t.year(), t.month(), t.day());
}

static unsigned long countDataLinesInFile(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) return 0;
  unsigned long lines = 0;
  while (f.available()) {
    if (f.read() == '\n') lines++;
  }
  f.close();
  if (lines > 0) lines -= 1; // subtract header
  return lines;
}

static void writeHeaderIfEmpty(File& f) {
  if (f && f.size() == 0) {
    f.print(F("line,timestamp"));
    for (uint8_t i = 0; i < NUM_SENSORS; i++) {
      f.print(F(",t")); f.print(i + 1);
      f.print(F(",rh")); f.print(i + 1);
    }
    f.println();
  }
}

static bool writeCsvRecord(File& f,
                           unsigned long lineNo,
                           const char* timestamp,
                           float temps[], bool hasT[],
                           float hums[],  bool hasH[],
                           uint8_t count) {
  f.print(lineNo);
  f.print(',');
  f.print(timestamp);
  for (uint8_t i = 0; i < count; i++) {
    // temperature
    f.print(',');
    if (hasT[i]) {
      dtostrf(temps[i], 0, 2, tBuf);
      f.print(tBuf);
    }
    // humidity
    f.print(',');
    if (hasH[i]) {
      dtostrf(hums[i], 0, 2, hBuf);
      f.print(hBuf);
    }
  }
  f.println();
  return true;
}

// ----- Resilient RTC/I2C helpers -----
// For UNO/Nano: SDA=A4, SCL=A5
#if defined(__AVR_ATmega328P__) || defined(__AVR_ATmega168__)
  #define PIN_SDA A4
  #define PIN_SCL A5
#endif

void recoverI2CBus() {
  Wire.end();
#if defined(PIN_SDA) && defined(PIN_SCL)
  pinMode(PIN_SDA, INPUT_PULLUP);
  pinMode(PIN_SCL, OUTPUT);
  // If SDA stuck low, toggle SCL ~9 pulses to free the slave
  if (digitalRead(PIN_SDA) == LOW) {
    for (uint8_t i = 0; i < 9; i++) {
      digitalWrite(PIN_SCL, HIGH); delayMicroseconds(5);
      digitalWrite(PIN_SCL, LOW);  delayMicroseconds(5);
      if (digitalRead(PIN_SDA) == HIGH) break;
    }
  }
  // Send a STOP condition (SCL high)
  digitalWrite(PIN_SCL, HIGH);
  delayMicroseconds(5);
#endif
  Wire.begin();
  Wire.setClock(100000); // standard I2C
}

void safeRtcInit() {
  Wire.begin();
  Wire.setClock(100000);
  rtcOk = rtc.begin();
  if (!rtcOk) {
    // Try to recover stuck I2C then retry
    recoverI2CBus();
    rtcOk = rtc.begin();
  }
  // Initialize fallback baseline
  fallbackStartMs = millis();
  if (rtcOk) {
    DateTime now = rtc.now();
    fallbackEpoch = now.unixtime();
  } else {
    fallbackEpoch = DateTime(2000, 1, 1, 0, 0, 0).unixtime();
  }
}

DateTime getNowSafe() {
  if (rtcOk) {
    return rtc.now();
  }
  uint32_t elapsed = (millis() - fallbackStartMs) / 1000;
  return DateTime(fallbackEpoch + elapsed);
}

// Optional: allow setting RTC via serial "TYYYY-MM-DD hh:mm:ss"
bool setRtcFromString(const char* s) {
  int Y,M,D,h,m,s2;
  if (sscanf(s, "%d-%d-%d %d:%d:%d", &Y,&M,&D,&h,&m,&s2) == 6) {
    rtc.adjust(DateTime(Y,M,D,h,m,s2));
    rtcOk = rtc.begin();
    fallbackStartMs = millis();
    fallbackEpoch = DateTime(Y,M,D,h,m,s2).unixtime();
    return true;
  }
  return false;
}

// ----- LCD output -----
// Show a specific sensor index (0..NUM_SENSORS-1)
static void printLcdFor(uint8_t idx) {
  if (idx >= NUM_SENSORS) idx = 0;
  DateTime now = getNowSafe();

  // Line 1: "S%02u HH:MM:SS RRR" (pin, time, free RAM 0..999)
  char line1[17];
  uint8_t pinNum = DHT_PINS[idx];
  int ram = freeRam();
  if (ram < 0)   ram = 0;
  if (ram > 999) ram = 999;
  snprintf(line1, sizeof(line1), "S%02u %02u:%02u:%02u %03u",
           pinNum, now.hour(), now.minute(), now.second(), ram);

  // Line 2: "Txx.xxC RHyy.yy%" with placeholders if invalid
  char line2[17];
  char tb[10], hb[10];
  if (lastHasT[idx]) dtostrf(lastTemps[idx], 0, 2, tb); else strcpy(tb, "--.--");
  if (lastHasH[idx]) dtostrf(lastHums[idx], 0, 2, hb); else strcpy(hb, "--.--");
  snprintf(line2, sizeof(line2), "T%sC RH%s%%", tb, hb);
  int len2 = strnlen(line2, sizeof(line2));
  for (int i = len2; i < 16; i++) line2[i] = ' ';
  line2[16] = '\0';

  // Print
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(line1);
  delay(5);
  lcd.setCursor(0, 1);
  lcd.print(line2);
  delay(5);
}

// ----- Core logging -----
// Log one record: read sensors, write to SD (streamed). No blocking delay here.
void logOnce() {
  DateTime now = getNowSafe();
  setDailyFilename(now);
  formatTimestamp(now, tsBuf, sizeof(tsBuf));

  // Read sensors
  float temps[NUM_SENSORS];
  float hums[NUM_SENSORS];
  bool hasT[NUM_SENSORS];
  bool hasH[NUM_SENSORS];

  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    float h = dhts[i]->readHumidity();
    float t = dhts[i]->readTemperature();
    bool ht = !isnan(t);
    bool hh = !isnan(h);
    temps[i] = ht ? t : 0.0f;
    hums[i]  = hh ? h : 0.0f;
    hasT[i]  = ht;
    hasH[i]  = hh;
  }

  // Cache latest readings for LCD cycling
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    lastTemps[i] = temps[i];
    lastHums[i]  = hums[i];
    lastHasT[i]  = hasT[i];
    lastHasH[i]  = hasH[i];
  }

  // Open file and stream write
  File f = SD.open(currentFileName, FILE_WRITE);
  if (!f) {
    Serial.println(F("[sd] open failed"));
  } else {
    writeHeaderIfEmpty(f);
    lineCounter++;
    writeCsvRecord(f, lineCounter, tsBuf, temps, hasT, hums, hasH, NUM_SENSORS);
    f.close();
  }
}

// ----- Serial helpers for dated files -----
static bool parseDateToFilename(const char* s, char* out, size_t outSize) {
  // Accepts "" (empty), "YYYYMMDD", or "YYYY-MM-DD"
  // Produces "YYYYMMDD.csv" in out. Returns true on success.
  if (!s) return false;
  // Skip leading spaces
  while (*s == ' ' || *s == '\t') s++;
  // Empty -> today
  if (*s == '\0') {
    DateTime now = getNowSafe();
    snprintf(out, outSize, "%04u%02u%02u.csv", now.year(), now.month(), now.day());
    return true;
  }
  // Copy digits only
  char d[9]; // YYYYMMDD + NUL
  uint8_t j = 0;
  for (uint8_t i = 0; s[i] && j < 8; i++) {
    if (s[i] >= '0' && s[i] <= '9') d[j++] = s[i];
  }
  d[j] = 0;
  if (j != 8) return false; // need 8 digits
  // Basic digit check (no full date validation)
  for (uint8_t i = 0; i < 8; i++) if (d[i] < '0' || d[i] > '9') return false;
  snprintf(out, outSize, "%c%c%c%c%c%c%c%c.csv",
           d[0],d[1],d[2],d[3], d[4],d[5], d[6],d[7]);
  return true;
}

static void readFromSDByName(const char* fname) {
  File f = SD.open(fname, FILE_READ);
  if (!f) { Serial.println(F("Log file not found.")); return; }
  while (f.available()) Serial.write(f.read());
  f.close();
}

static void clearFromSDByName(const char* fname) {
  if (SD.exists(fname)) {
    if (SD.remove(fname)) {
      Serial.println(F("Log cleared."));
      // If clearing today's file, reset lineCounter
      DateTime now = getNowSafe();
      char today[16];
      snprintf(today, sizeof(today), "%04u%02u%02u.csv", now.year(), now.month(), now.day());
      if (strcmp(fname, today) == 0) lineCounter = 0;
    } else {
      Serial.println(F("Failed to remove file."));
    }
  } else {
    Serial.println(F("No log file to clear."));
  }
}

// Optional wrappers for "today"
void readTodayFromSD() {
  DateTime now = getNowSafe();
  setDailyFilename(now);
  readFromSDByName(currentFileName);
}
void clearTodayFromSD() {
  DateTime now = getNowSafe();
  setDailyFilename(now);
  clearFromSDByName(currentFileName);
}

// ----- Serial command handling -----
void checkSerialInput() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') continue;
    c = toupper(c);
    switch (c) {
      case 'R': {
        // Read optional date after 'R'
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        char fname[16];
        if (parseDateToFilename(buf, fname, sizeof(fname))) {
          readFromSDByName(fname);
        } else {
          Serial.println(F("Bad date. Use: R or R YYYYMMDD or R YYYY-MM-DD"));
        }
        break;
      }
      case 'C': {
        // Clear optional date after 'C'
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        char fname[16];
        if (buf[0] == 0) {
          // No date -> today
          DateTime now = getNowSafe();
          setDailyFilename(now);
          strncpy(fname, currentFileName, sizeof(fname));
          fname[sizeof(fname)-1] = 0;
          clearFromSDByName(fname);
        } else if (parseDateToFilename(buf, fname, sizeof(fname))) {
          clearFromSDByName(fname);
        } else {
          Serial.println(F("Bad date. Use: C or C YYYYMMDD or C YYYY-MM-DD"));
        }
        break;
      }
      case 'L': {
        logOnce();
        break;
      }
      case 'T': {
        // read the rest of the line as time string
        char buf[32]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        if (setRtcFromString(buf)) {
          Serial.println(F("RTC set."));
          rtcOk = true;
        } else {
          Serial.println(F("Bad time. Use: TYYYY-MM-DD hh:mm:ss"));
        }
        break;
      }
      case 'I': {
        // Set LCD cycle interval in seconds (min 1s)
        char buf[16]; uint8_t idx = 0;
        unsigned long start = millis();
        while (idx < sizeof(buf)-1 && millis() - start < 500) {
          if (Serial.available()) {
            char ch = Serial.read();
            if (ch == '\n' || ch == '\r') break;
            buf[idx++] = ch;
          }
        }
        buf[idx] = 0;
        // Skip leading spaces
        char* p = buf;
        while (*p == ' ' || *p == '\t') p++;
        int secs = atoi(p);
        if (secs < 1) secs = 1;
        lcdCycleMs = (unsigned long)secs * 1000UL;
        Serial.print(F("LCD cycle set to "));
        Serial.print(secs);
        Serial.println(F("s"));
        break;
      }
      default:
        Serial.println(F("Commands: R[ date], C[ date], L, TYYYY-MM-DD hh:mm:ss, I <seconds>"));
        Serial.println(F("date formats: YYYYMMDD or YYYY-MM-DD"));
        break;
    }
  }
}

// ----- Arduino setup/loop -----
void setup() {
  Serial.begin(9600);
  delay(200);
  Serial.println(F("[boot] start"));

  // Initialize cached flags to "no data" until first log
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    lastTemps[i] = 0.0f;
    lastHums[i]  = 0.0f;
    lastHasT[i]  = false;
    lastHasH[i]  = false;
  }

  // Resilient RTC init (does not block on failure)
  safeRtcInit();

  // SD (slow SPI a bit for stability)
  pinMode(SD_CS_PIN, OUTPUT);
  SPI.begin();
#if defined(__AVR__)
  SPI.setClockDivider(SPI_CLOCK_DIV8); // ~2 MHz on Uno
#endif
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println(F("SD init failed! Check wiring and card."));
    sdReady = false;
  } else {
    Serial.println(F("SD card ready."));
    sdReady = true;
  }

  // DHTs (keeping dynamic allocations)
  for (uint8_t i = 0; i < NUM_SENSORS; i++) {
    dhts[i] = new DHT(DHT_PINS[i], DHTTYPE);
    dhts[i]->begin();
  }

  // LCD
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.print(F("Env Logger"));
  lcd.setCursor(0, 1);
  lcd.print(sdReady ? F("SD:OK") : F("SD:FAIL"));
  delay(300);
  lcd.clear();

  // Daily file and line counter
  DateTime now = getNowSafe();
  setDailyFilename(now);
  if (sdReady && SD.exists(currentFileName)) {
    lineCounter = countDataLinesInFile(currentFileName);
  } else {
    lineCounter = 0;
  }

  // DHT settle then first log
  delay(2000);
  logOnce();
  lastLogMs = millis() - LOG_INTERVAL_MS + 100;

  // Show first sensor immediately
  lcdSensorIndex = 0;
  printLcdFor(lcdSensorIndex);

  Serial.println(F("[boot] setup done"));
}

void loop() {
  checkSerialInput();

  unsigned long nowMs = millis();

  // Periodic logging
  if (nowMs - lastLogMs >= LOG_INTERVAL_MS) {
    lastLogMs = nowMs;
    logOnce();
  }

  // LCD: cycle through sensors every lcdCycleMs (non-blocking)
  if (nowMs - lastLcdMs >= lcdCycleMs) {
    lastLcdMs = nowMs;
    lcdSensorIndex = (lcdSensorIndex + 1) % NUM_SENSORS;
    printLcdFor(lcdSensorIndex);
  }
}