/*
  HeatSense - ESP32 firmware

  What it does
  - Reads THREE DHT22 sensors (sensor 1 = right, sensor 2 = up, sensor 3 = left) and shows the
    AVERAGE of the three (temperature, humidity, heat index (HI) and the risk level) on the LCD
  - The LEDs, the alarm and the web app main values follow that same AVERAGE reading
  - The web app also shows each sensor's own reading, plus the average as a 4th reading
  - Lights the green / yellow / red LEDs and sounds the buzzer alarm (emergency siren)
  - Can save the readings to a Google Sheet every minute (see "GOOGLE SHEET LOGGING" below and
    the file google-sheet-script.gs). This needs the ESP32 to join a WiFi that has internet.
  - Serves the readings over WiFi so the HeatSense web app can display them:
        http://<ESP32 address>/api       latest reading (average, plus each sensor)
        http://<ESP32 address>/history   the last hour of the average (one every 10 seconds)
        http://<ESP32 address>/history?s=2   the last hour of sensor 2 only (use s=1, 2 or 3)

  Libraries (Sketch > Include Library > Manage Libraries):
    DHT sensor library (Adafruit), Adafruit Unified Sensor, LiquidCrystal I2C (Frank de Brabander)

  Keep this file in a folder named "heatsense" (the Arduino IDE does this for you).
*/

#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <time.h>
#include "webapp.h"    // the HeatSense web app (the ESP32 serves it at its own address)

// ===== CHOOSE HOW THE ESP32 CONNECTS (turn on one or both) =====
// USE_OWN_WIFI: the ESP32 makes its OWN WiFi network. Its address is always 192.168.4.1
// JOIN_WIFI:    the ESP32 joins a WiFi that you already have (a router or a phone hotspot)
const bool USE_OWN_WIFI = true;
const bool JOIN_WIFI    = true;

// Used when USE_OWN_WIFI is true. The password needs at least 8 characters.
const char* AP_SSID = "HeatSense";
const char* AP_PASS = "heatsense123";

// Used when JOIN_WIFI is true (the ESP32 only works with 2.4 GHz WiFi)
const char* WIFI_SSID = "TP-Link_2004";
const char* WIFI_PASS = "13979928";

// ===== GOOGLE SHEET LOGGING =====
// Saves one row to a Google Sheet every LOG_MS: the time, each sensor's T / H / HI, the average and the level.
// To use it:
//   1. Set up the Google Sheet script (follow the steps at the top of google-sheet-script.gs)
//   2. Turn on JOIN_WIFI above and fill in WIFI_SSID / WIFI_PASS (the ESP32 needs internet to reach Google).
//      Keep USE_OWN_WIFI on too if you still want the HeatSense network inside the room.
//   3. Paste the script's web app link in SHEET_URL, use the same secret word in SHEET_KEY
//   4. Set LOG_TO_SHEET to true
// If the internet is down, rows wait in memory (up to 2 hours) and are sent when it comes back.
// They are lost if the ESP32 restarts before they are sent.
const bool LOG_TO_SHEET = true;
const char* SHEET_URL = "https://script.google.com/macros/s/AKfycbwB-gzA776td0bWJS0nVugIGxvKATZXVs1_OoOXelVJe5M7hxL7Z3ZwILcLV-cQU6Tzeg/exec";   // looks like https://script.google.com/macros/s/.../exec
const char* SHEET_KEY = "heatsense-password";       // must be the same as SECRET in the Google script
const unsigned long LOG_MS = 60000;                      // save one row every minute

// ===== Pins (same as your current circuit) =====
#define NUM_SENSORS 3
#define DHT1_PIN    4     // sensor 1
#define DHT2_PIN    32    // sensor 2
#define DHT3_PIN    33    // sensor 3
#define DHTTYPE     DHT22
#define GREEN_LED   18
#define YELLOW_LED  19
#define RED_LED     23
#define BUZZER_PIN  16    // labeled RX2 on the board

// Names shown in the web app. Sensor 1 is on the right, sensor 2 is up, sensor 3 is on the left.
// Change them if you move the sensors.
const char* ZONE_NAME[NUM_SENSORS] = {"Up", "Left", "Right"};

// ===== BUZZER TYPE =====
// true  = passive buzzer (green PCB visible underneath): plays a real emergency siren
// false = active buzzer  (sealed black bottom): plays fast beeps (it can only make one pitch)
const bool PASSIVE_BUZZER = true;

const bool BUZZER_ON  = HIGH;   // active buzzer only: swap with LOW if your module is "low level trigger"
const bool BUZZER_OFF = LOW;

// ===== Siren sound (passive buzzer) =====
// The pitch sweeps up and down between these two values, like an ambulance or fire truck.
// Small buzzers are loudest around 2000-3000 Hz, so the sweep passes through that spot.
const int SIREN_LOW_HZ  = 1800;
const int SIREN_HIGH_HZ = 3500;
const unsigned long WAIL_MS = 1600;   // one up-and-down sweep at Danger (slow "wail")
const unsigned long YELP_MS = 400;    // one up-and-down sweep at Extreme danger (fast "yelp")

// ===== Heat index levels (PAGASA), in Celsius =====
const float CAUTION_HI         = 27.0;
const float EXTREME_CAUTION_HI = 33.0;   // yellow LED from here
const float DANGER_HI          = 39.0;   // red LED + alarm from here
const float EXTREME_DANGER_HI  = 50.0;

// ===== Beep pattern (active buzzer only, all times in milliseconds) =====
const unsigned long BEEP_ON_MS      = 150;     // length of each beep
const unsigned long BEEP_OFF_MS     = 70;      // silence between beeps (smaller = faster)
const int           BEEPS_PER_BURST = 5;       // beeps in a row, then a short pause (Danger level)
const unsigned long BURST_PAUSE_MS  = 300;     // pause between bursts
// At Extreme danger the beeping never pauses (non-stop fast beeps).

// ===== Alarm length (both buzzer types) =====
// The buzzer does not go straight into the full alarm. It works like this:
//   - Reaching Danger: the buzzer plays a short alert for BRIEF_ALARM_MS, every time the heat
//     index reaches Danger. It is three plain beeps (not the siren), and the red LED stays on.
//   - Dropping below Danger within PROLONGED_MS: no full alarm, and the 2-minute timer starts
//     over the next time it reaches Danger.
//   - Staying in Danger for PROLONGED_MS without going down: the full siren starts (this is the
//     only time the siren sounds). It keeps
//     going while it is still dangerous, then for ALARM_HOLD_MS more after it drops.
// Notes:
//   - The timer restarts whenever the average heat index drops below Danger (42), even for one
//     reading. If it hovers around 42 it may never reach 2 minutes, and each dip gives another
//     short alert. A small margin (for example clearing only below 41) could be added later.
//   - Extreme danger follows the same rule: a short alert first, and the fast siren only after
//     2 minutes. The red LED stays solid for the whole time it is in Danger.
const unsigned long BRIEF_ALARM_MS  = 3000;    // short alert each time Danger is reached
const int           BRIEF_BEEP_HZ   = 2500;    // pitch of the short alert beep (passive buzzer)
const unsigned long BRIEF_BEEP_ON_MS     = 300;    // length of each short alert beep
const unsigned long BRIEF_BEEP_PERIOD_MS = 1000;   // one beep every second, so 3 beeps in 3 seconds
const unsigned long PROLONGED_MS    = 120000;  // 2 minutes in Danger without going down = full alarm
const unsigned long ALARM_HOLD_MS   = 30000;   // once the full alarm started, sound for at least this long

// ===== Timing =====
const unsigned long READ_MS   = 2000;    // read the sensors every 2 seconds
const unsigned long SAMPLE_MS = 10000;   // save one point to the history every 10 seconds
const int MAX_SAMPLES = 360;             // 360 points x 10 s = the last hour

DHT dht[NUM_SENSORS] = { DHT(DHT1_PIN, DHTTYPE), DHT(DHT2_PIN, DHTTYPE), DHT(DHT3_PIN, DHTTYPE) };
LiquidCrystal_I2C lcd(0x27, 16, 2);      // try 0x3F if the screen stays blank
WebServer server(80);

// Latest reading of each sensor
float sT[NUM_SENSORS], sH[NUM_SENSORS], sHI[NUM_SENSORS];
bool  sOk[NUM_SENSORS];                  // false when that sensor could not be read
int   sLevel[NUM_SENSORS];
int   worstIdx = 0;                      // the sensor with the highest heat index right now
int   sensorsOk = 0;                     // how many sensors gave a good reading in the last read

// The AVERAGE of the sensors that are working (this is what the LCD shows).
float avgT = NAN, avgH = NAN, avgHI = NAN;
int   avgLevel = 0;

// These are the average reading, so the LEDs, the alarm and the web app follow it.
float lastT = NAN, lastH = NAN, lastHI = NAN;
int lastLevel = 0;
bool dangerMode = false;            // heat index is in the Danger range or higher right now
bool alarmRunning = false;          // the buzzer is sounding (short alert or full alarm)
unsigned long alarmUntil = 0;       // the buzzer keeps sounding until this time
bool wasDanger = false;             // was it in Danger at the previous reading?
unsigned long dangerSince = 0;      // when the current stretch in Danger began
bool prolongedDanger = false;       // stayed in Danger for PROLONGED_MS: full alarm
bool fullAlarm = false;             // the siren is sounding (it also keeps going for ALARM_HOLD_MS after Danger ends)

// Slot 0 = the average at each moment, slots 1..NUM_SENSORS = each sensor on its own
const int16_t NO_DATA = -32768;          // saved when a sensor could not be read
int16_t histT[NUM_SENSORS + 1][MAX_SAMPLES];   // temperature x 10
int16_t histH[NUM_SENSORS + 1][MAX_SAMPLES];   // humidity x 10
int histCount = 0;
int histNext = 0;

const char* LEVEL_TEXT[] = {"SAFE", "NORMAL", "CAUTION", "DANGER!!", "X-DANGER!!"};
const char* SHORT_LEVEL[] = {"SAFE", "NORMAL", "CAUTION", "DANGER", "X-DANGER"};   // fits the LCD

/* ---------- buzzer ---------- */

// The siren uses the ESP32's hardware PWM (LEDC) to make a pitch, so it never blocks the code.
// This works on both the older (2.x) and the newer (3.x) ESP32 Arduino core.
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  void buzzerSetup()      { ledcAttach(BUZZER_PIN, 2000, 8); ledcWriteTone(BUZZER_PIN, 0); }
  void buzzerTone(int hz) { ledcWriteTone(BUZZER_PIN, hz); }
#else
  #define BUZZER_CHANNEL 0
  void buzzerSetup()      { ledcSetup(BUZZER_CHANNEL, 2000, 8); ledcAttachPin(BUZZER_PIN, BUZZER_CHANNEL); ledcWriteTone(BUZZER_CHANNEL, 0); }
  void buzzerTone(int hz) { ledcWriteTone(BUZZER_CHANNEL, hz); }
#endif

void buzzerInit() {
  if (PASSIVE_BUZZER) {
    buzzerSetup();
  } else {
    pinMode(BUZZER_PIN, OUTPUT);
    digitalWrite(BUZZER_PIN, BUZZER_OFF);
  }
}

void buzzerSilence() {
  if (PASSIVE_BUZZER) buzzerTone(0);
  else                digitalWrite(BUZZER_PIN, BUZZER_OFF);
}

int heatLevel(float hi) {
  if (hi >= EXTREME_DANGER_HI)  return 4;
  if (hi >= DANGER_HI)          return 3;
  if (hi >= EXTREME_CAUTION_HI) return 2;
  if (hi >= CAUTION_HI)         return 1;
  return 0;
}

void setLeds(bool g, bool y, bool r) {
  digitalWrite(GREEN_LED, g);
  digitalWrite(YELLOW_LED, y);
  digitalWrite(RED_LED, r);
}

// Prints one 16-character line and clears the rest of the row (no flicker).
void lcdLine(int row, const char* text) {
  char buf[17];
  snprintf(buf, sizeof(buf), "%-16s", text);
  lcd.setCursor(0, row);
  lcd.print(buf);
}

void addSample() {
  histT[0][histNext] = (int16_t)lroundf(lastT * 10.0f);
  histH[0][histNext] = (int16_t)lroundf(lastH * 10.0f);
  for (int i = 0; i < NUM_SENSORS; i++) {
    histT[i + 1][histNext] = sOk[i] ? (int16_t)lroundf(sT[i] * 10.0f) : NO_DATA;
    histH[i + 1][histNext] = sOk[i] ? (int16_t)lroundf(sH[i] * 10.0f) : NO_DATA;
  }
  histNext = (histNext + 1) % MAX_SAMPLES;
  if (histCount < MAX_SAMPLES) histCount++;
}

// Sets the green / yellow / red LED for the current level.
// While the alarm is running, the alarm itself flashes the red LED.
void applyLeds() {
  if (alarmRunning) {
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    return;
  }
  if (lastLevel >= 3)      setLeds(false, false, true);
  else if (lastLevel == 2) setLeds(false, true, false);
  else                     setLeds(true, false, false);
}

// Short alert: plain beeps, so it sounds different from the siren. Works with both buzzer types.
// The red LED stays on while it plays.
void playBriefBeep(unsigned long now) {
  bool beepOn = ((now - dangerSince) % BRIEF_BEEP_PERIOD_MS) < BRIEF_BEEP_ON_MS;
  if (PASSIVE_BUZZER) buzzerTone(beepOn ? BRIEF_BEEP_HZ : 0);
  else                digitalWrite(BUZZER_PIN, beepOn ? BUZZER_ON : BUZZER_OFF);
  digitalWrite(RED_LED, HIGH);
}

// Emergency siren for a passive buzzer. The pitch glides up and down between
// SIREN_LOW_HZ and SIREN_HIGH_HZ. At Danger it is a slow "wail"; at Extreme danger
// it speeds up into a fast "yelp". The red LED flashes with the sweep.
// It never blocks, so the web server keeps answering.
void updateSiren() {
  static bool sounding = false;
  static unsigned long startedAt = 0;
  static unsigned long lastStep = 0;
  unsigned long now = millis();

  if (!alarmRunning) {
    if (sounding) {                             // make sure everything is back to normal
      sounding = false;
      buzzerTone(0);
    }
    return;
  }

  // The buzzer stops when the time is over, unless the full alarm is active (prolonged Danger).
  if (!prolongedDanger && (long)(now - alarmUntil) >= 0) {
    alarmRunning = false;
    fullAlarm = false;
    sounding = false;
    buzzerTone(0);
    applyLeds();
    return;
  }

  if (!fullAlarm) {                             // short alert: plain beeps, not the siren
    sounding = true;
    playBriefBeep(now);
    return;
  }

  if (!sounding) {
    sounding = true;
    startedAt = now;
    lastStep = 0;
  }
  if (now - lastStep < 8) return;               // update the pitch about every 8 ms
  lastStep = now;

  unsigned long cycle = (lastLevel >= 4) ? YELP_MS : WAIL_MS;
  unsigned long phase = (now - startedAt) % cycle;
  unsigned long half  = cycle / 2;
  long span = SIREN_HIGH_HZ - SIREN_LOW_HZ;
  int hz = (phase < half)
             ? SIREN_LOW_HZ  + (int)(span * (long)phase / (long)half)           // sweeping up
             : SIREN_HIGH_HZ - (int)(span * (long)(phase - half) / (long)half);  // sweeping down
  buzzerTone(hz);
  digitalWrite(RED_LED, phase < half ? HIGH : LOW);
}

// Fast beeps for an active buzzer. At Danger it beeps in quick bursts; at Extreme danger it never pauses.
// The red LED flashes together with every beep.
// It never blocks, so the web server keeps answering.
void updateBeeps() {
  static bool on = false;
  static int beepCount = 0;
  static unsigned long changedAt = 0;
  unsigned long now = millis();

  if (!alarmRunning) {
    if (on) {                                   // make sure everything is back to normal
      on = false;
      buzzerSilence();
    }
    beepCount = 0;
    return;
  }

  // The buzzer stops when the time is over, unless the full alarm is active (prolonged Danger).
  if (!prolongedDanger && (long)(now - alarmUntil) >= 0) {
    alarmRunning = false;
    fullAlarm = false;
    on = false;
    beepCount = 0;
    buzzerSilence();
    applyLeds();
    return;
  }

  if (!fullAlarm) {                             // short alert: three slow beeps, not the fast burst pattern
    on = true;                                  // so the buzzer is switched off when the alert ends
    beepCount = 0;
    playBriefBeep(now);
    return;
  }

  bool extreme = (lastLevel >= 4);
  unsigned long waitMs;
  if (on)                                    waitMs = BEEP_ON_MS;
  else if (!extreme && beepCount >= BEEPS_PER_BURST) waitMs = BURST_PAUSE_MS;
  else                                       waitMs = BEEP_OFF_MS;
  if (now - changedAt < waitMs) return;
  changedAt = now;

  if (on) {                                     // end of a beep
    on = false;
    beepCount++;
    buzzerSilence();
    digitalWrite(RED_LED, LOW);
  } else {                                      // start of a beep
    if (beepCount >= BEEPS_PER_BURST) beepCount = 0;
    on = true;
    digitalWrite(BUZZER_PIN, BUZZER_ON);
    digitalWrite(RED_LED, HIGH);
  }
}

void updateAlarm() {
  if (PASSIVE_BUZZER) updateSiren();
  else                updateBeeps();
}

// Shows the AVERAGE of the working sensors on the LCD (the same numbers as the web app's "Average" card).
// If a sensor stops working it is left out, and "AVG" becomes "AV2" (average of 2) or "AV1".
void showLcd() {
  if (sensorsOk == 0) {
    lcdLine(0, "Sensor error");
    lcdLine(1, "Check wiring");
    return;
  }

  char name[5];
  if (sensorsOk == NUM_SENSORS) snprintf(name, sizeof(name), "AVG");
  else                          snprintf(name, sizeof(name), "AV%d", sensorsOk);

  char line[24];
  snprintf(line, sizeof(line), "%s T:%.1f H:%.0f%%", name, avgT, avgH);
  lcdLine(0, line);
  snprintf(line, sizeof(line), "HI:%.1f %s", avgHI, SHORT_LEVEL[avgLevel]);
  lcdLine(1, line);
}

void readSensor() {
  int okCount = 0;
  float sumT = 0, sumH = 0, sumHI = 0;
  worstIdx = -1;

  for (int i = 0; i < NUM_SENSORS; i++) {
    float h = dht[i].readHumidity();
    float t = dht[i].readTemperature();   // Celsius
    sOk[i] = !(isnan(h) || isnan(t));
    if (!sOk[i]) {
      Serial.print("DHT22 #");
      Serial.print(i + 1);
      Serial.println(" read failed");
      continue;
    }
    sT[i] = t;
    sH[i] = h;
    sHI[i] = dht[i].computeHeatIndex(t, h, false);   // heat index in Celsius
    sLevel[i] = heatLevel(sHI[i]);
    okCount++;
    sumT += t;
    sumH += h;
    sumHI += sHI[i];
    if (worstIdx < 0 || sHI[i] > sHI[worstIdx]) worstIdx = i;
  }
  sensorsOk = okCount;

  if (okCount == 0) {                         // no sensor worked
    avgT = avgH = avgHI = NAN;
    setLeds(false, false, false);
    dangerMode = false;
    wasDanger = false;
    prolongedDanger = false;
    worstIdx = 0;
    showLcd();
    return;
  }

  // Average of the sensors that worked (a failed sensor is left out, not counted as zero)
  avgT = sumT / okCount;
  avgH = sumH / okCount;
  avgHI = sumHI / okCount;
  avgLevel = heatLevel(avgHI);

  lastT = avgT;                               // the average drives everything else
  lastH = avgH;
  lastHI = avgHI;
  lastLevel = avgLevel;
  dangerMode = (lastLevel >= 3);

  static unsigned long lastSample = 0;
  static bool firstSample = true;
  unsigned long now = millis();
  if (firstSample || now - lastSample >= SAMPLE_MS) {
    addSample();
    lastSample = now;
    firstSample = false;
  }

  unsigned long t0 = millis();
  if (dangerMode) {
    if (!wasDanger) {                          // the heat index just reached Danger
      dangerSince = t0;
      if (!fullAlarm) {                        // short alert only (unless the siren is still sounding)
        alarmRunning = true;
        alarmUntil = t0 + BRIEF_ALARM_MS;
      }
    }
    if (!prolongedDanger && t0 - dangerSince >= PROLONGED_MS) {
      prolongedDanger = true;                  // still in Danger after 2 minutes: full alarm
      fullAlarm = true;
      alarmRunning = true;
    }
    if (prolongedDanger) {
      alarmUntil = t0 + ALARM_HOLD_MS;         // keep the full alarm going while it is still dangerous
    }
  } else {
    prolongedDanger = false;                   // it went down: the timer starts over next time
  }
  wasDanger = dangerMode;
  applyLeds();
  showLcd();

  for (int i = 0; i < NUM_SENSORS; i++) {
    if (!sOk[i]) continue;
    Serial.print("S"); Serial.print(i + 1);
    Serial.print("  Temp: "); Serial.print(sT[i]);
    Serial.print(" C   Humidity: "); Serial.print(sH[i]);
    Serial.print(" %   HI: "); Serial.print(sHI[i]);
    Serial.print(" C   Level: "); Serial.println(LEVEL_TEXT[sLevel[i]]);
  }
  Serial.print("Average ("); Serial.print(okCount); Serial.print(" sensors)  Temp: "); Serial.print(avgT);
  Serial.print(" C   Humidity: "); Serial.print(avgH);
  Serial.print(" %   HI: "); Serial.print(avgHI);
  Serial.print(" C   Level: "); Serial.println(LEVEL_TEXT[avgLevel]);
  Serial.print("Hottest: S"); Serial.println(worstIdx + 1);
}

/* ---------- Google Sheet logging ---------- */

// One row of the sheet. Failed sensors are saved as empty cells.
struct LogRow {
  uint32_t ts;                        // time (seconds since 1970, from the internet clock)
  float t[NUM_SENSORS], h[NUM_SENSORS], hi[NUM_SENSORS];
  bool  ok[NUM_SENSORS];
  float aT, aH, aHI;                  // the average
  uint8_t level, n;                   // level of the average, how many sensors it was made from
};

const int LOG_QUEUE = 120;            // rows that can wait while there is no internet (2 hours)
const int LOG_BATCH = 10;             // rows sent in one go
LogRow logQ[LOG_QUEUE];
LogRow logBatch[LOG_BATCH];           // the rows being sent right now
int logCount = 0;                     // rows waiting to be sent, oldest first
SemaphoreHandle_t logLock = NULL;     // the main loop and the upload task both use the queue
uint32_t logLastOk = 0;               // time of the last row that Google accepted (0 = none yet)
int logFails = 0;                     // failed tries in a row

bool logEnabled() {
  return LOG_TO_SHEET && JOIN_WIFI && strncmp(SHEET_URL, "https://", 8) == 0;
}

bool clockReady() { return time(nullptr) > 1700000000; }   // false until the internet clock has been read

void queueLogRow() {
  LogRow r;
  r.ts = (uint32_t)time(nullptr);
  for (int i = 0; i < NUM_SENSORS; i++) {
    r.ok[i] = sOk[i];
    r.t[i] = sT[i]; r.h[i] = sH[i]; r.hi[i] = sHI[i];
  }
  r.aT = avgT; r.aH = avgH; r.aHI = avgHI;
  r.level = avgLevel; r.n = sensorsOk;

  xSemaphoreTake(logLock, portMAX_DELAY);
  if (logCount == LOG_QUEUE) {                         // full: forget the oldest row
    memmove(&logQ[0], &logQ[1], sizeof(LogRow) * (LOG_QUEUE - 1));
    logCount--;
  }
  logQ[logCount++] = r;
  xSemaphoreGive(logLock);
}

void addNum(String& s, float v, bool ok) {
  if (!ok) { s += "null"; return; }
  char b[16];
  snprintf(b, sizeof(b), "%.1f", v);
  s += b;
}

// Sends the first n rows of logBatch to the Google script. Returns true only if the script answered {"ok":true}.
// (logBatch is a global on purpose: the Arduino IDE adds a prototype of every function at the top of
// the sketch, before struct LogRow exists, so no function signature may use LogRow.)
bool postRows(int n) {
  String body;
  body.reserve(n * 120 + 80);
  body += "{\"key\":\"";
  body += SHEET_KEY;
  body += "\",\"rows\":[";
  for (int k = 0; k < n; k++) {
    const LogRow& r = logBatch[k];
    if (k) body += ',';
    body += '[';
    body += (int)r.ts;
    for (int i = 0; i < NUM_SENSORS; i++) {
      body += ','; addNum(body, r.t[i], r.ok[i]);
      body += ','; addNum(body, r.h[i], r.ok[i]);
      body += ','; addNum(body, r.hi[i], r.ok[i]);
    }
    body += ','; addNum(body, r.aT, true);
    body += ','; addNum(body, r.aH, true);
    body += ','; addNum(body, r.aHI, true);
    body += ','; body += (int)r.level;
    body += ','; body += (int)r.n;
    body += ']';
  }
  body += "]}";

  WiFiClientSecure client;
  client.setInsecure();                                // prototype: the Google certificate is not checked
  HTTPClient http;
  http.setConnectTimeout(8000);
  http.setTimeout(10000);
  if (!http.begin(client, SHEET_URL)) return false;
  const char* keep[] = {"Location"};
  http.collectHeaders(keep, 1);                        // so we can read where Google redirects to
  http.addHeader("Content-Type", "application/json");
  int code = http.POST(body);

  bool ok = false;
  if (code == 200) {
    ok = http.getString().indexOf("\"ok\":true") >= 0;
  } else if (code == 301 || code == 302 || code == 303 || code == 307) {
    // Google answers a POST with a redirect that holds the script's reply. The rows are already
    // written by now. We read the reply so a wrong secret word or a script error is noticed.
    String where = http.header("Location");
    http.end();
    client.stop();
    if (where.length() > 0 && http.begin(client, where)) {
      int c2 = http.GET();
      if (c2 == 200) {
        String reply = http.getString();
        ok = reply.indexOf("\"ok\":true") >= 0;
        if (!ok) { Serial.print("Sheet: script said "); Serial.println(reply.substring(0, 120)); }
      } else {
        Serial.print("Sheet: reply failed, code "); Serial.println(c2);
      }
    }
  } else {
    Serial.print("Sheet: failed, code "); Serial.println(code);
  }
  http.end();
  return ok;
}

// Runs on its own so a slow internet connection never stops the LCD, the alarm or the web server.
void logTask(void*) {
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(5000));
    if (WiFi.status() != WL_CONNECTED) continue;

    xSemaphoreTake(logLock, portMAX_DELAY);
    int n = logCount < LOG_BATCH ? logCount : LOG_BATCH;
    memcpy(logBatch, logQ, sizeof(LogRow) * n);
    xSemaphoreGive(logLock);
    if (n == 0) continue;

    if (postRows(n)) {
      xSemaphoreTake(logLock, portMAX_DELAY);
      memmove(&logQ[0], &logQ[n], sizeof(LogRow) * (logCount - n));
      logCount -= n;
      xSemaphoreGive(logLock);
      logLastOk = (uint32_t)time(nullptr);
      logFails = 0;
      Serial.print("Sheet: saved "); Serial.print(n); Serial.println(" row(s)");
    } else {
      logFails++;
      Serial.println("Sheet: could not save, will try again");
      vTaskDelay(pdMS_TO_TICKS(15000));
    }
  }
}

void logSetup() {
  if (!logEnabled()) return;
  logLock = xSemaphoreCreateMutex();
  configTime(0, 0, "pool.ntp.org", "time.google.com");   // internet clock (the sheet shows it in your sheet's time zone)
  xTaskCreatePinnedToCore(logTask, "sheetLog", 16384, NULL, 1, NULL, 0);
  Serial.println("Sheet logging is on");
}

/* ---------- web server ---------- */

void sendJson(int code, const String& body) {
  server.sendHeader("Access-Control-Allow-Origin", "*");   // lets the web app read this from any page
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json", body);
}

void handleRoot() {
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);   // the web app itself
}

void handleApi() {
  if (isnan(lastT)) {
    sendJson(503, "{\"error\":\"no valid reading yet\"}");
    return;
  }
  // t, h, hi and level are the AVERAGE reading. "sensors" lists each sensor on its own,
  // and "avg" repeats the average with how many sensors it was made from ("n").
  // "zone" is the sensor with the highest heat index right now.
  String json;
  json.reserve(1000);
  char buf[200];
  snprintf(buf, sizeof(buf),
           "{\"t\":%.1f,\"h\":%.1f,\"hi\":%.1f,\"level\":%d,\"uptime\":%lu,\"zone\":%d,\"sensors\":[",
           lastT, lastH, lastHI, lastLevel, millis() / 1000UL, worstIdx + 1);
  json += buf;
  for (int i = 0; i < NUM_SENSORS; i++) {
    if (i) json += ',';
    if (sOk[i]) {
      snprintf(buf, sizeof(buf),
               "{\"id\":%d,\"name\":\"%s\",\"ok\":true,\"t\":%.1f,\"h\":%.1f,\"hi\":%.1f,\"level\":%d}",
               i + 1, ZONE_NAME[i], sT[i], sH[i], sHI[i], sLevel[i]);
    } else {
      snprintf(buf, sizeof(buf), "{\"id\":%d,\"name\":\"%s\",\"ok\":false}", i + 1, ZONE_NAME[i]);
    }
    json += buf;
  }
  json += "]";
  if (sensorsOk > 0) {
    snprintf(buf, sizeof(buf),
             ",\"avg\":{\"t\":%.1f,\"h\":%.1f,\"hi\":%.1f,\"level\":%d,\"n\":%d}",
             avgT, avgH, avgHI, avgLevel, sensorsOk);
    json += buf;
  } else {
    json += ",\"avg\":null";
  }
  // "danger": how many seconds the heat index has been in Danger without a break (-1 = not in Danger).
  // The web app uses it for its 2-minute rule, so the phone and the buzzer count the same time.
  long dangerSecs = dangerMode ? (long)((millis() - dangerSince) / 1000UL) : -1;
  snprintf(buf, sizeof(buf), ",\"danger\":{\"secs\":%ld}", dangerSecs);
  json += buf;
  // Google Sheet logging status: "last" = seconds since the last saved row (-1 = none yet)
  if (logEnabled()) {
    long ago = (logLastOk && clockReady()) ? (long)((uint32_t)time(nullptr) - logLastOk) : -1;
    xSemaphoreTake(logLock, portMAX_DELAY);
    int waiting = logCount;
    xSemaphoreGive(logLock);
    snprintf(buf, sizeof(buf), ",\"log\":{\"on\":true,\"last\":%ld,\"pending\":%d,\"fails\":%d}",
             ago, waiting, logFails);
    json += buf;
  } else {
    json += ",\"log\":{\"on\":false}";
  }
  json += "}";
  sendJson(200, json);
}

void addHistValue(String& json, int16_t v) {
  if (v == NO_DATA) json += "null";
  else              json += (int)v;
}

void handleHistory() {
  int which = 0;                               // 0 = the average, 1..NUM_SENSORS = that sensor only
  if (server.hasArg("s")) {
    which = server.arg("s").toInt();
    if (which < 0 || which > NUM_SENSORS) which = 0;
  }
  String json;
  json.reserve(histCount * 14 + 64);
  json += "{\"interval\":";
  json += (int)(SAMPLE_MS / 1000UL);
  json += ",\"sensor\":";
  json += which;
  json += ",\"t\":[";
  int start = (histNext - histCount + MAX_SAMPLES) % MAX_SAMPLES;   // oldest sample
  for (int i = 0; i < histCount; i++) {
    if (i) json += ',';
    addHistValue(json, histT[which][(start + i) % MAX_SAMPLES]);
  }
  json += "],\"h\":[";
  for (int i = 0; i < histCount; i++) {
    if (i) json += ',';
    addHistValue(json, histH[which][(start + i) % MAX_SAMPLES]);
  }
  json += "]}";
  sendJson(200, json);
}

void handleOptions() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "*");
  server.sendHeader("Access-Control-Allow-Private-Network", "true");
  server.send(204);
}

void handleNotFound() {
  sendJson(404, "{\"error\":\"not found\"}");
}

void startOwnWifi() {
  WiFi.softAP(AP_SSID, AP_PASS);
  delay(500);
  String ip = WiFi.softAPIP().toString();   // 192.168.4.1
  Serial.println();
  Serial.print("WiFi network made: ");
  Serial.println(AP_SSID);
  Serial.print("Join it, then open: http://");
  Serial.println(ip);
  char line[24];
  snprintf(line, sizeof(line), "WiFi:%s", AP_SSID);
  lcdLine(0, line);
  lcdLine(1, ip.c_str());
  delay(3000);
}

void joinWifi() {
  lcdLine(0, "Connecting WiFi");
  lcdLine(1, WIFI_SSID);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  unsigned long startMs = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startMs < 20000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    String ip = WiFi.localIP().toString();
    Serial.print("Joined WiFi. Address: ");
    Serial.println(ip);
    lcdLine(0, "WiFi connected");
    lcdLine(1, ip.c_str());
    if (MDNS.begin("heatsense")) {
      Serial.println("Or use: heatsense.local");
    }
  } else {
    Serial.println("WiFi failed. Check the name and password (2.4 GHz only).");
    lcdLine(0, "WiFi failed");
    lcdLine(1, "Check name/pass");
  }
  delay(3000);
}

void connectWifi() {
  bool ownNetwork = USE_OWN_WIFI || !JOIN_WIFI;   // if both are false, make our own network
  if (ownNetwork && JOIN_WIFI) WiFi.mode(WIFI_AP_STA);
  else if (ownNetwork)         WiFi.mode(WIFI_AP);
  else                         WiFi.mode(WIFI_STA);

  if (ownNetwork) startOwnWifi();
  if (JOIN_WIFI)  joinWifi();
}

void setup() {
  Serial.begin(115200);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  buzzerInit();

  for (int i = 0; i < NUM_SENSORS; i++) dht[i].begin();
  lcd.init();
  lcd.backlight();

  connectWifi();
  logSetup();

  server.on("/", HTTP_GET, handleRoot);
  server.on("/api", HTTP_GET, handleApi);
  server.on("/history", HTTP_GET, handleHistory);
  server.on("/api", HTTP_OPTIONS, handleOptions);
  server.on("/history", HTTP_OPTIONS, handleOptions);
  server.onNotFound(handleNotFound);
  server.begin();
}

void loop() {
  server.handleClient();
  updateAlarm();

  unsigned long now = millis();

  static unsigned long lastRead = 0;
  if (now - lastRead >= READ_MS) {
    lastRead = now;
    readSensor();
  }

  static unsigned long lastLog = 0;
  if (logEnabled() && now - lastLog >= LOG_MS && sensorsOk > 0 && clockReady()) {
    lastLog = now;
    queueLogRow();                             // the logTask sends it in the background
  }

  static unsigned long lastWifiTry = 0;
  if (JOIN_WIFI && WiFi.status() != WL_CONNECTED && now - lastWifiTry > 30000) {
    lastWifiTry = now;
    WiFi.reconnect();
  }

  delay(2);
}
