/*
  Growbit Basic firmware  v1.0.0
  ------------------------------------------------------------------
  Board    : ESP32 DevKit (30 pin)     Arduino IDE board: "ESP32 Dev Module"
  Sensors  : capacitive soil moisture v1.2, DHT11 (Basic) or DHT22 (Plus/Auto), LDR, status LED
  Library  : "DHT sensor library" + "Adafruit Unified Sensor" (Adafruit)
             Everything else is built into the ESP32 Arduino core.

  What it does
   - Measures soil moisture, air temperature, humidity and light.
   - Compares them with the profile of the selected plant and writes
     plain-English advice ("Needs water", "Too hot, give shade", ...).
   - Serves a dashboard at http://growbit.local/ and a REST API that your
     own web app can call.
   - Optionally mirrors data to Firebase so an online web app can show it
     and send commands from anywhere.
   - Keeps running by itself: Wi-Fi reconnect with back-off, its own setup
     network if the router is gone, watchdog restart, sensor fault
     detection, settings saved in flash.

  Edit config.h for Wi-Fi, keys and cloud. Nothing else needs changing.
*/

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoOTA.h>
#include <DHT.h>
#include <esp_task_wdt.h>
#include <esp_system.h>
#include <time.h>
#include <math.h>
#include <stdarg.h>
#include <string.h>
#include <stdlib.h>

#include "config.h"
#include "plants.h"
#include "dashboard.h"
#include "growbit_types.h"

#define FW_VERSION "1.0.0"

// ---------------------------------------------------------------------
// Constants that are not meant to be edited
// ---------------------------------------------------------------------
constexpr uint32_t WDT_TIMEOUT_S      = 30;     // restart if the main loop freezes this long
constexpr uint8_t  FAULT_AFTER        = 3;      // bad measurements in a row before a sensor is "faulty"
constexpr uint32_t FIRST_MEASURE_MS   = 2500;   // DHT22 needs about 2 s after power-up
constexpr uint32_t MIN_GAP_MS         = 2000;   // DHT22 can be read at most every 2 s
constexpr uint16_t LOCAL_HISTORY_S    = CLOUD_HISTORY_S;
constexpr uint8_t  HIST_MAX           = 144;    // 24 hours at 10 minutes
constexpr uint8_t  LIGHT_ADVICE_FROM_H = 8;     // light advice only during the day
constexpr uint8_t  LIGHT_ADVICE_TO_H   = 17;
constexpr uint32_t RETRY_FIRST_MS     = 15000;
constexpr uint32_t RETRY_MAX_MS       = 120000;
static const bool  CLOUD_ON = (sizeof(FIREBASE_URL) > 1);

// ---------------------------------------------------------------------
// Globals
// ---------------------------------------------------------------------
static Preferences prefs;
static WebServer   server(80);
static DHT         dht(PIN_DHT, DHT_TYPE);
static WiFiClientSecure secureClient;

static Reading cur;

static int      plantIdx  = 0;
static uint16_t calDry    = 0;      // 0 = not calibrated
static uint16_t calWet    = 0;
static uint16_t intervalS = DEFAULT_INTERVAL_S;
static bool     ledEnabled = true;

static uint8_t  soilBad = 0, dhtBad = 0;
static bool     measureNow = false;
static uint32_t lastMeasureAt = 0;
static uint32_t nextMeasureAt = FIRST_MEASURE_MS;


static Hist     hist[HIST_MAX];
static uint8_t  histHead = 0, histCount = 0;
static uint32_t nextHistAt = 0;

// ---------------------------------------------------------------------
// Small helpers
// ---------------------------------------------------------------------
static inline bool due(uint32_t now, uint32_t t) { return (int32_t)(now - t) >= 0; }

static bool timeValid() { return time(nullptr) > 1700000000L; }

static bool isDaytime() {
  if (!timeValid()) return false;
  time_t t = time(nullptr) + TZ_OFFSET_S;
  struct tm tmv;
  gmtime_r(&t, &tmv);
  return tmv.tm_hour >= LIGHT_ADVICE_FROM_H && tmv.tm_hour < LIGHT_ADVICE_TO_H;
}

static const char* resetReasonName() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON:  return "power-on";
    case ESP_RST_SW:       return "software";
    case ESP_RST_PANIC:    return "crash";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:      return "watchdog";
    case ESP_RST_BROWNOUT: return "brownout";
    default:               return "other";
  }
}

// Tiny extractors for the flat JSON objects we receive from the cloud
static const char* jsonFindKey(const char* src, const char* key) {
  char pat[40];
  snprintf(pat, sizeof pat, "\"%s\"", key);
  const char* p = src;
  while ((p = strstr(p, pat)) != nullptr) {
    const char* q = p + strlen(pat);
    while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
    if (*q == ':') {
      q++;
      while (*q == ' ' || *q == '\t' || *q == '\r' || *q == '\n') q++;
      return q;
    }
    p++;
  }
  return nullptr;
}
static bool jsonGetStr(const char* src, const char* key, char* out, size_t n) {
  const char* q = jsonFindKey(src, key);
  if (!q || *q != '"' || n == 0) return false;
  q++;
  size_t i = 0;
  while (*q && *q != '"' && i < n - 1) out[i++] = *q++;
  out[i] = 0;
  return true;
}
static bool jsonGetInt(const char* src, const char* key, long* out) {
  const char* q = jsonFindKey(src, key);
  if (!q) return false;
  char* end = nullptr;
  long v = strtol(q, &end, 10);
  if (end == q) return false;
  *out = v;
  return true;
}
static bool jsonGetBool(const char* src, const char* key, bool* out) {
  const char* q = jsonFindKey(src, key);
  if (!q) return false;
  if (strncmp(q, "true", 4) == 0)  { *out = true;  return true; }
  if (strncmp(q, "false", 5) == 0) { *out = false; return true; }
  long v;
  if (jsonGetInt(src, key, &v)) { *out = (v != 0); return true; }
  return false;
}

// ---------------------------------------------------------------------
// Sensors
// ---------------------------------------------------------------------
// Average of n ADC readings after throwing away the highest and lowest eighth.
static int readAdcTrimmed(uint8_t pin, uint8_t n) {
  uint16_t v[32];
  if (n > 32) n = 32;
  if (n < 4)  n = 4;
  for (uint8_t i = 0; i < n; i++) { v[i] = analogRead(pin); delayMicroseconds(200); }
  for (uint8_t i = 1; i < n; i++) {               // insertion sort
    uint16_t x = v[i];
    int j = i - 1;
    while (j >= 0 && v[j] > x) { v[j + 1] = v[j]; j--; }
    v[j + 1] = x;
  }
  uint8_t trim = n / 8;
  uint32_t sum = 0;
  for (uint8_t i = trim; i < n - trim; i++) sum += v[i];
  return (int)(sum / (n - 2 * trim));
}

// The probe is powered only while measuring: far less corrosion and heat.
static int readSoilRaw() {
  digitalWrite(PIN_SOIL_PWR, HIGH);
  delay(SOIL_SETTLE_MS);
  int r = readAdcTrimmed(PIN_SOIL_AOUT, SOIL_SAMPLES);
  digitalWrite(PIN_SOIL_PWR, LOW);
  return r;
}

static void effectiveCal(int* dry, int* wet) {
  int d = calDry ? calDry : DEFAULT_DRY;
  int w = calWet ? calWet : DEFAULT_WET;
  if (d - w < (int)CAL_MIN_SPAN) { d = DEFAULT_DRY; w = DEFAULT_WET; }
  *dry = d; *wet = w;
}

static int rawToPct(int raw) {
  int d, w;
  effectiveCal(&d, &w);
  long pct = ((long)(d - raw) * 100L) / (d - w);
  if (pct < 0) pct = 0;
  if (pct > 100) pct = 100;
  return (int)pct;
}

static const char* lightLevelName(int pct) {
  if (pct < 0)                        return "--";
  if (pct < LIGHT_DARK_BELOW)         return "Dark";
  if (pct < LIGHT_LOW_BELOW)          return "Low";
  if (pct < LIGHT_MEDIUM_BELOW)       return "Medium";
  return "Bright";
}

// ---------------------------------------------------------------------
// Advice engine
// ---------------------------------------------------------------------
static const char* const LEVEL_NAME[] = { "wait", "ok", "warn", "water", "fault" };

static const char* const ADV_NAME[] = {
  "soil_fault", "dht_fault", "water", "too_wet", "hot", "cold",
  "dry_air", "dark", "bright", "calibrate", "ok"
};
static const char* const ADV_SUMMARY[] = {
  "Soil sensor problem", "Air sensor problem", "Needs water", "Soil too wet", "Too hot", "Too cold",
  "Air too dry", "Too dark", "Too bright", "", ""
};

static Advice   adv[A_COUNT];
static uint8_t  advN = 0;
static char     summary[64] = "Measuring...";
static Level    level = LV_WAIT;
static bool     lWater, lWet, lHot, lCold, lDry, lDark, lBright;

static void resetLatches() { lWater = lWet = lHot = lCold = lDry = lDark = lBright = false; }

// Condition that switches on at one limit and off only after a margin,
// so a reading sitting on the limit does not flip the advice back and forth.
static bool latch(bool& st, bool setCond, bool clearCond) {
  if (!st && setCond) st = true;
  else if (st && clearCond) st = false;
  return st;
}

static void addAdvice(uint8_t code, const char* fmt, ...) __attribute__((format(printf, 2, 3)));
static void addAdvice(uint8_t code, const char* fmt, ...) {
  if (advN >= A_COUNT) return;
  adv[advN].code = code;
  va_list ap;
  va_start(ap, fmt);
  vsnprintf(adv[advN].text, sizeof adv[advN].text, fmt, ap);
  va_end(ap);
  advN++;
}

static void raiseLevel(Level l, uint8_t code) {
  if (l > level) {
    level = l;
    snprintf(summary, sizeof summary, "%s", ADV_SUMMARY[code]);
  }
}

static void evaluate() {
  advN = 0;
  level = LV_OK;
  summary[0] = 0;
  if (!cur.valid) { level = LV_WAIT; snprintf(summary, sizeof summary, "Measuring..."); return; }

  const PlantProfile& p = PLANTS[plantIdx];

  if (cur.soilFault) {
    addAdvice(A_SOIL_FAULT, "The soil sensor gives an invalid reading. Check its three wires and the GPIO25 power wire.");
    raiseLevel(LV_FAULT, A_SOIL_FAULT);
  }
  if (cur.dhtFault) {
    addAdvice(A_DHT_FAULT, "The temperature and humidity sensor is not responding. Check the DATA wire (and the 10k pull-up if your module has none).");
    raiseLevel(LV_FAULT, A_DHT_FAULT);
  }

  if (!cur.soilFault && cur.soilPct >= 0) {
    int m = cur.soilPct;
    if (latch(lWater, m < p.moistMin, m >= p.moistMin + WATER_HYSTERESIS)) {
      addAdvice(A_WATER, "Soil is dry (%d%%, %s wants at least %d%%). Water it now, slowly, until water drains out.",
                m, p.name, p.moistMin);
      raiseLevel(LV_WATER, A_WATER);
    }
    if (latch(lWet, m > p.moistMax, m <= p.moistMax - WATER_HYSTERESIS)) {
      addAdvice(A_TOO_WET, "Soil is too wet (%d%%, above %d%%). Do not water. Check that the pot drains.",
                m, p.moistMax);
      raiseLevel(LV_WARN, A_TOO_WET);
    }
  }

  if (!cur.dhtFault && !isnan(cur.tempC)) {
    float t = cur.tempC;
    if (latch(lHot, t > p.tempMax, t <= p.tempMax - 1)) {
      addAdvice(A_HOT, "It is hot (%.1f C, limit %d C). Give shade in the afternoon and water in the evening.",
                (double)t, p.tempMax);
      raiseLevel(LV_WARN, A_HOT);
    }
    if (latch(lCold, t < p.tempMin, t >= p.tempMin + 1)) {
      addAdvice(A_COLD, "It is cold (%.1f C, below %d C). Move the plant to a sheltered place at night.",
                (double)t, p.tempMin);
      raiseLevel(LV_WARN, A_COLD);
    }
  }
  if (!cur.dhtFault && !isnan(cur.hum)) {
    float h = cur.hum;
    if (latch(lDry, h < p.humMin, h >= p.humMin + 3)) {
      addAdvice(A_DRY_AIR, "The air is dry (%.0f%%, below %d%%). Group plants together or mist near them in the morning.",
                (double)h, p.humMin);
      raiseLevel(LV_WARN, A_DRY_AIR);
    }
  }

  if (cur.lightPct >= 0) {
    int l = cur.lightPct;
    bool day = isDaytime();
    if (!day) lDark = false;       // night is naturally dark, so do not nag
    else if (latch(lDark, l < p.lightMin, l >= p.lightMin + 5)) {
      addAdvice(A_DARK, "Not enough light for %s (%d%%, wants %d%% or more). Move it to a sunnier spot.",
                p.name, l, p.lightMin);
      raiseLevel(LV_WARN, A_DARK);
    }
    if (p.lightMax < 100 && latch(lBright, l > p.lightMax, l <= p.lightMax - 5)) {
      addAdvice(A_BRIGHT, "Too much direct light for %s (%d%%). Give partial shade at midday.", p.name, l);
      raiseLevel(LV_WARN, A_BRIGHT);
    }
  }

  if (level == LV_OK) {
    addAdvice(A_OK, "Conditions are good for %s. Keep it up.", p.name);
    snprintf(summary, sizeof summary, "Healthy: conditions suit %s", p.name);
  }
  if (!(calDry && calWet)) {
    addAdvice(A_CALIBRATE, "Calibrate the soil sensor (dry air, then water) so the moisture percentage is accurate.");
  }
}

// ---------------------------------------------------------------------
// Measuring
// ---------------------------------------------------------------------
static void doMeasure(uint32_t now) {
  esp_task_wdt_reset();

  int raw = readSoilRaw();
  bool bad = (raw < (int)SOIL_RAW_MIN_VALID || raw > (int)SOIL_RAW_MAX_VALID);
  if (bad) { if (soilBad < 255) soilBad++; } else soilBad = 0;
  cur.soilRaw   = raw;
  cur.soilFault = soilBad >= FAULT_AFTER;
  if (soilBad == 0)       cur.soilPct = rawToPct(raw);
  else if (cur.soilFault) cur.soilPct = -1;

  float t = dht.readTemperature();
  float h = dht.readHumidity();
  bool dhtGood = !isnan(t) && !isnan(h) && t > -40.0f && t < 80.0f && h >= 0.0f && h <= 100.0f;
  if (dhtGood) { dhtBad = 0; cur.tempC = t; cur.hum = h; }
  else if (dhtBad < 255) dhtBad++;
  cur.dhtFault = dhtBad >= FAULT_AFTER;
  if (cur.dhtFault) { cur.tempC = NAN; cur.hum = NAN; }

  cur.lightRaw = readAdcTrimmed(PIN_LDR, 8);
  cur.lightPct = (int)(((long)cur.lightRaw * 100L) / 4095L);
  if (cur.lightPct > 100) cur.lightPct = 100;

  cur.valid = true;
  cur.at = now;
  lastMeasureAt = now;
  nextMeasureAt = now + (uint32_t)intervalS * 1000UL;
  measureNow = false;

  evaluate();
  Serial.printf("[%lu s] soil raw %d = %d%% | %.1f C | %.0f%% RH | light %d%% | %s\n",
                (unsigned long)(now / 1000), raw, cur.soilPct, (double)cur.tempC, (double)cur.hum,
                cur.lightPct, summary);
}

static void recordHistory(uint32_t now) {
  Hist& e = hist[histHead];
  e.up    = now / 1000;
  e.epoch = timeValid() ? (uint32_t)time(nullptr) : 0;
  e.soil  = (int16_t)cur.soilPct;
  e.temp10 = isnan(cur.tempC) ? (int16_t)-9999 : (int16_t)lroundf(cur.tempC * 10.0f);
  e.hum   = isnan(cur.hum) ? (int8_t)-1 : (int8_t)lroundf(cur.hum);
  e.light = (int8_t)cur.lightPct;
  histHead = (histHead + 1) % HIST_MAX;
  if (histCount < HIST_MAX) histCount++;
}

// ---------------------------------------------------------------------
// Settings (saved to flash only when they actually change)
// ---------------------------------------------------------------------
static void loadSettings() {
  prefs.begin("growbit", false);
  char id[24];
  size_t n = prefs.getString("plant", id, sizeof id);
  int i = (n > 0) ? findPlant(id) : -1;
  if (i < 0) i = findPlant("basil");     // first plant in the web app
  plantIdx = (i >= 0) ? i : 0;
  calDry = prefs.getUShort("dry", 0);
  calWet = prefs.getUShort("wet", 0);
  uint16_t iv = prefs.getUShort("intv", DEFAULT_INTERVAL_S);
  intervalS = (iv >= MIN_INTERVAL_S && iv <= MAX_INTERVAL_S) ? iv : DEFAULT_INTERVAL_S;
  ledEnabled = prefs.getBool("led", true);
  if (calDry && calWet && (int)calDry - (int)calWet < (int)CAL_MIN_SPAN) { calDry = 0; calWet = 0; }
}

static const char* applyPlant(const char* id) {
  int i = findPlant(id);
  if (i < 0) return "Unknown plant id";
  if (i != plantIdx) {
    plantIdx = i;
    prefs.putString("plant", PLANTS[i].id);
    resetLatches();
    evaluate();
  }
  return nullptr;
}

static const char* applyInterval(long v) {
  if (v < MIN_INTERVAL_S || v > MAX_INTERVAL_S) return "Interval must be 10 to 3600 seconds";
  if ((uint16_t)v != intervalS) {
    intervalS = (uint16_t)v;
    prefs.putUShort("intv", intervalS);
    nextMeasureAt = lastMeasureAt + (uint32_t)intervalS * 1000UL;
  }
  return nullptr;
}

static void applyLedEnabled(bool on) {
  if (on != ledEnabled) { ledEnabled = on; prefs.putBool("led", on); }
}

// point: "dry", "wet" or "reset". Returns an error text, or nullptr.
static const char* applyCalibrate(const char* point, int* rawOut) {
  *rawOut = -1;
  if (strcmp(point, "reset") == 0) {
    calDry = 0; calWet = 0;
    prefs.putUShort("dry", 0); prefs.putUShort("wet", 0);
    evaluate();
    return nullptr;
  }
  bool isDry = strcmp(point, "dry") == 0;
  if (!isDry && strcmp(point, "wet") != 0) return "point must be dry, wet or reset";
  int raw = readSoilRaw();
  *rawOut = raw;
  if (raw < (int)SOIL_RAW_MIN_VALID || raw > (int)SOIL_RAW_MAX_VALID)
    return "Soil sensor reading is invalid. Check the wiring first";
  if (isDry) {
    if (calWet && raw < (int)calWet + (int)CAL_MIN_SPAN) return "Dry reading must be clearly higher than the wet reading. Is the probe really in air?";
    calDry = (uint16_t)raw; prefs.putUShort("dry", calDry);
  } else {
    if (calDry && raw > (int)calDry - (int)CAL_MIN_SPAN) return "Wet reading must be clearly lower than the dry reading. Is the probe really in water?";
    calWet = (uint16_t)raw; prefs.putUShort("wet", calWet);
  }
  if (cur.valid && !cur.soilFault) cur.soilPct = rawToPct(cur.soilRaw);
  resetLatches();
  evaluate();
  return nullptr;
}

// ---------------------------------------------------------------------
// Status LED (non-blocking patterns)
// ---------------------------------------------------------------------
static const uint16_t P_OK[]      = { 80, 2920 };              // short flash every 3 s: all good
static const uint16_t P_WATER[]   = { 120, 150, 120, 1600 };   // double flash: needs water
static const uint16_t P_WARN[]    = { 700, 1300 };             // slow blink: other warning
static const uint16_t P_FAULT[]   = { 150, 150 };              // fast blink: sensor fault
static const uint16_t P_OFFLINE[] = { 400, 400 };              // medium blink: no Wi-Fi

static const uint16_t* ledPat = nullptr;
static uint8_t  ledN = 0, ledIdx = 0;
static uint32_t ledNext = 0;

static void ledWrite(bool on) {
  digitalWrite(PIN_LED, (on == (bool)LED_ACTIVE_HIGH) ? HIGH : LOW);
}

static void updateLed(uint32_t now) {
  if (!ledEnabled) { ledPat = nullptr; ledWrite(false); return; }
  const uint16_t* pat; uint8_t n;
  bool offline = (WiFi.status() != WL_CONNECTED);
  if (level == LV_FAULT)      { pat = P_FAULT;   n = 2; }
  else if (level == LV_WATER) { pat = P_WATER;   n = 4; }
  else if (level == LV_WARN)  { pat = P_WARN;    n = 2; }
  else if (offline)           { pat = P_OFFLINE; n = 2; }
  else                        { pat = P_OK;      n = 2; }
  if (pat != ledPat) { ledPat = pat; ledN = n; ledIdx = 0; ledNext = now; }
  if (due(now, ledNext)) {
    ledWrite((ledIdx % 2) == 0);
    ledNext = now + pat[ledIdx];
    ledIdx = (ledIdx + 1) % ledN;
  }
}

// ---------------------------------------------------------------------
// Wi-Fi
// ---------------------------------------------------------------------
static bool     wasUp = false, apOn = false, mdnsOn = false;
static uint32_t offlineSince = 0, onlineSince = 0, nextRetryAt = 0, retryMs = RETRY_FIRST_MS;

static void startAp() {
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(AP_SSID, AP_PASS);
  apOn = true;
  Serial.printf("Setup network \"%s\" started. Open http://192.168.4.1\n", AP_SSID);
}

static void stopAp() {
  WiFi.softAPdisconnect(true);
  WiFi.mode(WIFI_STA);
  apOn = false;
  Serial.println("Back on the router, setup network closed.");
}

static void onStaUp() {
  Serial.printf("Wi-Fi connected, IP %s\n", WiFi.localIP().toString().c_str());
  if (!mdnsOn) {
    if (MDNS.begin(HOSTNAME)) { MDNS.addService("http", "tcp", 80); mdnsOn = true; }
  }
  configTime(TZ_OFFSET_S, 0, "pool.ntp.org", "time.google.com");
}

static void wifiTick(uint32_t now) {
  if (WiFi.status() == WL_CONNECTED) {
    if (!wasUp) {
      wasUp = true; onlineSince = now; offlineSince = 0; retryMs = RETRY_FIRST_MS;
      onStaUp();
    }
    if (apOn && (now - onlineSince) > 15000UL) stopAp();
    return;
  }
  if (wasUp) {
    wasUp = false;
    offlineSince = now;
    nextRetryAt = now + RETRY_FIRST_MS;
    Serial.println("Wi-Fi lost.");
  }
  if (offlineSince == 0) { offlineSince = now ? now : 1; nextRetryAt = now + RETRY_FIRST_MS; }
  if (due(now, nextRetryAt)) {
    WiFi.disconnect(false);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    retryMs = (retryMs * 2 > RETRY_MAX_MS) ? RETRY_MAX_MS : retryMs * 2;
    nextRetryAt = now + retryMs;
  }
  if (!apOn && (now - offlineSince) >= (uint32_t)AP_FALLBACK_AFTER_S * 1000UL) startAp();
}

// ---------------------------------------------------------------------
// Status JSON (shared by the REST API and the cloud)
// ---------------------------------------------------------------------
static bool     cloudOk = false;
static uint32_t cloudLastOkAt = 0;

static void buildStatus(Json& j, bool forCloud) {
  const PlantProfile& p = PLANTS[plantIdx];
  uint32_t now = millis();
  int d, w;
  effectiveCal(&d, &w);

  j.beginObj();
  j.addStr("device", DEVICE_ID);
  j.addStr("fw", FW_VERSION);
  j.addInt("uptime_s", (long)(now / 1000));
  if (timeValid()) j.addInt("epoch", (long)time(nullptr)); else j.addNull("epoch");
  j.addStr("reset_reason", resetReasonName());
  j.addInt("heap_free", (long)ESP.getFreeHeap());
  if (forCloud) j.addRaw("ts", "{\".sv\":\"timestamp\"}");

  j.beginObj("readings");
  j.addBool("valid", cur.valid);
  if (cur.valid) {
    j.addInt("soil_raw", cur.soilRaw);
    if (cur.soilPct >= 0) j.addInt("soil_pct", cur.soilPct); else j.addNull("soil_pct");
    j.addFloat("temp_c", cur.tempC, 1);
    j.addFloat("hum_pct", cur.hum, 0);
    j.addInt("light_raw", cur.lightRaw);
    j.addInt("light_pct", cur.lightPct);
    j.addStr("light_level", lightLevelName(cur.lightPct));
    j.addInt("age_s", (long)((now - cur.at) / 1000));
  } else {
    j.addNull("soil_raw"); j.addNull("soil_pct"); j.addNull("temp_c"); j.addNull("hum_pct");
    j.addNull("light_raw"); j.addNull("light_pct"); j.addStr("light_level", "--"); j.addNull("age_s");
  }
  j.endObj();

  j.beginObj("plant");
  j.addStr("id", p.id);
  j.addStr("name", p.name);
  j.addInt("moist_min", p.moistMin);
  j.addInt("moist_max", p.moistMax);
  j.addInt("temp_min", p.tempMin);
  j.addInt("temp_max", p.tempMax);
  j.addInt("hum_min", p.humMin);
  j.addInt("light_min", p.lightMin);
  j.addInt("light_max", p.lightMax);
  j.addStr("tip", p.tip);
  j.endObj();

  j.beginObj("status");
  j.addStr("level", LEVEL_NAME[level]);
  j.addStr("summary", summary);
  j.beginArr("codes");
  for (uint8_t i = 0; i < advN; i++) j.addStr(nullptr, ADV_NAME[adv[i].code]);
  j.endArr();
  j.beginArr("advice");
  for (uint8_t i = 0; i < advN; i++) j.addStr(nullptr, adv[i].text);
  j.endArr();
  j.endObj();

  j.beginObj("settings");
  j.addInt("interval_s", intervalS);
  j.addBool("led", ledEnabled);
  j.endObj();

  j.beginObj("calibration");
  j.addBool("calibrated", calDry && calWet);
  j.addInt("dry", d);
  j.addInt("wet", w);
  j.endObj();

  j.beginObj("faults");
  j.addBool("soil", cur.soilFault);
  j.addBool("dht", cur.dhtFault);
  j.endObj();

  j.beginObj("wifi");
  bool up = WiFi.status() == WL_CONNECTED;
  j.addBool("connected", up);
  j.addStr("ip", up ? WiFi.localIP().toString().c_str() : "");
  j.addInt("rssi", up ? WiFi.RSSI() : 0);
  j.addBool("setup_network", apOn);
  j.addBool("cloud_enabled", CLOUD_ON);
  j.addBool("cloud_ok", cloudOk);
  j.endObj();

  j.endObj();
}

// ---------------------------------------------------------------------
// Web server
// ---------------------------------------------------------------------
static uint8_t  authFails = 0;
static uint32_t lockUntil = 0;

static void sendCors() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "GET, POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.sendHeader("Access-Control-Allow-Private-Network", "true");
  server.sendHeader("Cache-Control", "no-store");
}

static void sendJson(int code, Json& j) {
  sendCors();
  server.send(code, "application/json", j.s);
}

static void sendResultRaw(int code, bool ok, const char* err, int raw) {
  Json j(160);
  j.beginObj();
  j.addBool("ok", ok);
  if (err) j.addStr("error", err);
  if (raw >= 0) j.addInt("raw", raw);
  j.endObj();
  sendJson(code, j);
}

static void sendResult(int code, bool ok, const char* err) {
  sendResultRaw(code, ok, err, -1);
}

static bool constEq(const char* a, const char* b) {
  size_t la = strlen(a), lb = strlen(b);
  uint8_t diff = (la != lb);
  size_t n = la < lb ? la : lb;
  for (size_t i = 0; i < n; i++) diff |= (uint8_t)(a[i] ^ b[i]);
  return diff == 0;
}

// Returns true when the request may change something.
static bool authorised() {
  if (API_KEY[0] == 0) return true;
  uint32_t now = millis();
  if (authFails >= 5 && !due(now, lockUntil)) {
    sendResult(429, false, "Too many wrong keys. Try again in 30 seconds");
    return false;
  }
  String k = server.arg("key");
  if (constEq(k.c_str(), API_KEY)) { authFails = 0; return true; }
  if (authFails < 255) authFails++;
  if (authFails >= 5) lockUntil = now + 30000UL;
  sendResult(401, false, "Wrong control key");
  return false;
}

static void handleRoot() {
  sendCors();
  server.send_P(200, "text/html", DASHBOARD_HTML);
}

static void handleStatus() {
  Json j(1800);
  buildStatus(j, false);
  sendJson(200, j);
}

static void handlePlants() {
  Json j(1400);
  j.beginObj();
  j.addStr("selected", PLANTS[plantIdx].id);
  j.beginArr("plants");
  for (uint8_t i = 0; i < PLANT_COUNT; i++) {
    const PlantProfile& p = PLANTS[i];
    j.beginObj();
    j.addStr("id", p.id);
    j.addStr("name", p.name);
    j.addInt("moist_min", p.moistMin);
    j.addInt("moist_max", p.moistMax);
    j.addInt("temp_min", p.tempMin);
    j.addInt("temp_max", p.tempMax);
    j.addInt("hum_min", p.humMin);
    j.addInt("light_min", p.lightMin);
    j.addInt("light_max", p.lightMax);
    j.addStr("tip", p.tip);
    j.endObj();
  }
  j.endArr();
  j.endObj();
  sendJson(200, j);
}

static void handleHistory() {
  long want = server.hasArg("n") ? server.arg("n").toInt() : 48;
  if (want < 1) want = 1;
  if (want > histCount) want = histCount;
  Json j(64 + (size_t)want * 72);
  j.beginObj();
  j.addInt("interval_s", LOCAL_HISTORY_S);
  j.beginArr("points");
  for (long k = histCount - want; k < histCount; k++) {      // oldest first
    uint8_t idx = (uint8_t)((histHead + HIST_MAX - histCount + k) % HIST_MAX);
    const Hist& e = hist[idx];
    j.beginObj();
    j.addInt("up_s", (long)e.up);
    if (e.epoch) j.addInt("epoch", (long)e.epoch); else j.addNull("epoch");
    if (e.soil >= 0) j.addInt("soil_pct", e.soil); else j.addNull("soil_pct");
    if (e.temp10 > -9000) j.addFloat("temp_c", e.temp10 / 10.0f, 1); else j.addNull("temp_c");
    if (e.hum >= 0) j.addInt("hum_pct", e.hum); else j.addNull("hum_pct");
    j.addInt("light_pct", e.light);
    j.endObj();
  }
  j.endArr();
  j.endObj();
  sendJson(200, j);
}

static void handlePlantSet() {
  if (!authorised()) return;
  if (!server.hasArg("id")) { sendResult(400, false, "Missing id"); return; }
  const char* err = applyPlant(server.arg("id").c_str());
  sendResult(err ? 400 : 200, err == nullptr, err);
}

static void handleSettings() {
  if (!authorised()) return;
  bool any = false;
  if (server.hasArg("interval")) {
    any = true;
    const char* err = applyInterval(server.arg("interval").toInt());
    if (err) { sendResult(400, false, err); return; }
  }
  if (server.hasArg("led")) {
    any = true;
    applyLedEnabled(server.arg("led").toInt() != 0);
  }
  if (!any) { sendResult(400, false, "Nothing to change"); return; }
  sendResult(200, true, nullptr);
}

static void handleCalibrate() {
  if (!authorised()) return;
  if (!server.hasArg("point")) { sendResult(400, false, "Missing point"); return; }
  int raw;
  const char* err = applyCalibrate(server.arg("point").c_str(), &raw);
  sendResultRaw(err ? 400 : 200, err == nullptr, err, raw);
}

static void handleMeasure() {
  if (!authorised()) return;
  measureNow = true;
  sendResult(200, true, nullptr);
}

static void handleReboot() {
  if (!authorised()) return;
  sendResult(200, true, nullptr);
  delay(300);
  ESP.restart();
}

static void handleNotFound() {
  if (server.method() == HTTP_OPTIONS) {
    sendCors();
    server.send(204);
    return;
  }
  sendResult(404, false, "Not found");
}

static void setupServer() {
  server.on("/", HTTP_GET, handleRoot);
  server.on("/api/status", HTTP_GET, handleStatus);
  server.on("/api/plants", HTTP_GET, handlePlants);
  server.on("/api/history", HTTP_GET, handleHistory);
  server.on("/api/plant", HTTP_POST, handlePlantSet);
  server.on("/api/settings", HTTP_POST, handleSettings);
  server.on("/api/calibrate", HTTP_POST, handleCalibrate);
  server.on("/api/measure", HTTP_POST, handleMeasure);
  server.on("/api/reboot", HTTP_POST, handleReboot);
  server.onNotFound(handleNotFound);
  server.begin();
}

// ---------------------------------------------------------------------
// Cloud (Firebase Realtime Database over REST). Off when FIREBASE_URL is "".
//   /growbit/<id>/latest    full status, replaced every CLOUD_PUSH_S
//   /growbit/<id>/history   one small record every CLOUD_HISTORY_S
//   /growbit/<id>/command   written by the web app, read and deleted here
// ---------------------------------------------------------------------
static uint32_t nextPollAt = 8000, nextPushAt = 3000, nextCloudHistAt = 5000;
static uint32_t cloudBackoffUntil = 0;
static uint8_t  cloudFails = 0;

static void cloudUrl(char* out, size_t n, const char* node) {
  snprintf(out, n, "%s/growbit/%s/%s.json%s%s", FIREBASE_URL, DEVICE_ID, node,
           FIREBASE_AUTH[0] ? "?auth=" : "", FIREBASE_AUTH);
}

static int cloudRequest(const char* method, const char* url, const char* body, String* resp) {
  HTTPClient http;
  http.setConnectTimeout(5000);
  http.setTimeout(5000);
  http.setReuse(false);
  if (!http.begin(secureClient, url)) return -1;
  http.addHeader("Content-Type", "application/json");
  int code = http.sendRequest(method, String(body ? body : ""));
  if (code > 0 && resp) *resp = http.getString();
  http.end();
  secureClient.stop();
  return code;
}

static void noteCloud(bool ok, uint32_t now) {
  cloudOk = ok;
  if (ok) { cloudFails = 0; cloudLastOkAt = now; cloudBackoffUntil = now; return; }
  if (cloudFails < 6) cloudFails++;
  uint32_t wait = 10000UL << (cloudFails > 5 ? 5 : cloudFails);   // 20 s ... 320 s
  if (wait > 300000UL) wait = 300000UL;
  cloudBackoffUntil = now + wait;
}

static bool cloudPush() {
  Json j(1900);
  buildStatus(j, true);
  char url[256];
  cloudUrl(url, sizeof url, "latest");
  int code = cloudRequest("PUT", url, j.s.c_str(), nullptr);
  return code >= 200 && code < 300;
}

static bool cloudHistory() {
  Json j(200);
  j.beginObj();
  j.addRaw("ts", "{\".sv\":\"timestamp\"}");
  j.addInt("soil", cur.soilPct);
  j.addFloat("temp", cur.tempC, 1);
  j.addFloat("hum", cur.hum, 0);
  j.addInt("light", cur.lightPct);
  j.endObj();
  char url[256];
  cloudUrl(url, sizeof url, "history");
  int code = cloudRequest("POST", url, j.s.c_str(), nullptr);
  return code >= 200 && code < 300;
}

static void applyCommand(const char* body, uint32_t now) {
  char buf[40];
  long v;
  bool b;
  if (jsonGetStr(body, "plant", buf, sizeof buf))   applyPlant(buf);
  if (jsonGetInt(body, "interval", &v))             applyInterval(v);
  if (jsonGetBool(body, "led", &b))                 applyLedEnabled(b);
  if (jsonGetStr(body, "action", buf, sizeof buf)) {
    int raw;
    if (strcmp(buf, "measure") == 0)              measureNow = true;
    else if (strcmp(buf, "calibrate_dry") == 0)   applyCalibrate("dry", &raw);
    else if (strcmp(buf, "calibrate_wet") == 0)   applyCalibrate("wet", &raw);
    else if (strcmp(buf, "calibrate_reset") == 0) applyCalibrate("reset", &raw);
    else if (strcmp(buf, "reboot") == 0)          { delay(200); ESP.restart(); }
  }
  (void)now;
}

// Returns true when the cloud answered (whether or not there was a command).
static bool cloudPoll(uint32_t now) {
  char url[256];
  cloudUrl(url, sizeof url, "command");
  String body;
  int code = cloudRequest("GET", url, nullptr, &body);
  if (code < 200 || code >= 300) return false;
  if (body.length() < 3 || body == "null") return true;          // no command waiting
  // Delete first so a failing command can never repeat forever (or reboot in a loop).
  int del = cloudRequest("DELETE", url, nullptr, nullptr);
  if (del < 200 || del >= 300) return false;
  applyCommand(body.c_str(), now);
  return true;
}

static void cloudTick(uint32_t now) {
  if (!CLOUD_ON || WiFi.status() != WL_CONNECTED || !due(now, cloudBackoffUntil)) return;
  if (due(now, nextPollAt)) {
    nextPollAt = now + (uint32_t)CLOUD_POLL_S * 1000UL;
    noteCloud(cloudPoll(now), millis());
    return;
  }
  if (cur.valid && due(now, nextPushAt)) {
    nextPushAt = now + (uint32_t)CLOUD_PUSH_S * 1000UL;
    noteCloud(cloudPush(), millis());
    return;
  }
  if (cur.valid && due(now, nextCloudHistAt)) {
    nextCloudHistAt = now + (uint32_t)CLOUD_HISTORY_S * 1000UL;
    noteCloud(cloudHistory(), millis());
  }
}

// ---------------------------------------------------------------------
// Watchdog (works on Arduino-ESP32 core 2.x and 3.x)
// ---------------------------------------------------------------------
static void setupWatchdog() {
#if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
  esp_task_wdt_config_t cfg = {};
  cfg.timeout_ms     = WDT_TIMEOUT_S * 1000;
  cfg.idle_core_mask = 0;
  cfg.trigger_panic  = true;
  if (esp_task_wdt_reconfigure(&cfg) != ESP_OK) esp_task_wdt_init(&cfg);
#else
  esp_task_wdt_init(WDT_TIMEOUT_S, true);
#endif
  esp_task_wdt_add(NULL);
}

// ---------------------------------------------------------------------
// setup / loop
// ---------------------------------------------------------------------
void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.printf("\nGrowbit Basic %s starting (%s)\n", FW_VERSION, resetReasonName());

  pinMode(PIN_SOIL_PWR, OUTPUT);
  digitalWrite(PIN_SOIL_PWR, LOW);
  pinMode(PIN_LED, OUTPUT);
  ledWrite(false);
  analogReadResolution(12);
  analogSetPinAttenuation(PIN_SOIL_AOUT, ADC_11db);
  analogSetPinAttenuation(PIN_LDR, ADC_11db);
  dht.begin();

  loadSettings();
  resetLatches();
  evaluate();
  setupWatchdog();

  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setHostname(HOSTNAME);
  WiFi.setAutoReconnect(true);
  WiFi.setSleep(false);                 // mains powered: favour a responsive dashboard
  WiFi.begin(WIFI_SSID, WIFI_PASS);

  secureClient.setInsecure();           // see README: encrypted, but the server is not verified

  setupServer();

  uint32_t t0 = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - t0) < (uint32_t)WIFI_CONNECT_TIMEOUT_S * 1000UL) {
    esp_task_wdt_reset();
    delay(100);
  }
  uint32_t now = millis();
  nextRetryAt = now + RETRY_FIRST_MS;

#if OTA_ENABLED
  ArduinoOTA.setHostname(HOSTNAME);
  ArduinoOTA.setPassword(OTA_PASSWORD);
  ArduinoOTA.onStart([]() { Serial.println("OTA update starting"); });
  ArduinoOTA.onEnd([]() { Serial.println("OTA update done"); });
  ArduinoOTA.begin();
#endif
  Serial.println("Ready.");
}

void loop() {
  uint32_t now = millis();
  esp_task_wdt_reset();

  wifiTick(now);
  server.handleClient();
#if OTA_ENABLED
  ArduinoOTA.handle();
#endif

  if ((measureNow && due(now, lastMeasureAt + MIN_GAP_MS)) || due(now, nextMeasureAt)) {
    doMeasure(now);
  }
  if (cur.valid && due(now, nextHistAt)) {
    nextHistAt = now + (uint32_t)LOCAL_HISTORY_S * 1000UL;
    recordHistory(now);
  }

  cloudTick(now);
  updateLed(now);
  delay(2);
}
