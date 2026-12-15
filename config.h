#pragma once
/*
  Growbit Basic - settings you may need to change.
  Edit this file only. Everything else works without changes.
*/
#include <Arduino.h>

// ---------------------------------------------------------------------
// 0. Private settings (optional, recommended)
// ---------------------------------------------------------------------
// To keep your real passwords out of GitHub, copy secrets.example.h to
// secrets.h and put your real values there. secrets.h is listed in
// .gitignore, so it is never uploaded. If secrets.h exists it overrides
// the placeholder values below. If you prefer, you can also just edit the
// values below directly (but then do not commit them).
#if __has_include("secrets.h")
  #include "secrets.h"
#else
  #define GROWBIT_USING_DEFAULT_SECRETS 1
#endif

// ---------------------------------------------------------------------
// 1. Wi-Fi  (the ESP32 only supports 2.4 GHz networks)
// ---------------------------------------------------------------------
#ifndef WIFI_SSID
#define WIFI_SSID   "YOUR_WIFI_NAME"
#endif
#ifndef WIFI_PASS
#define WIFI_PASS   "YOUR_WIFI_PASSWORD"
#endif

#define DEVICE_ID   "growbit-1"   // unique name; also used as the cloud path
#define HOSTNAME    "growbit"     // the device is reachable at http://growbit.local

// If the router cannot be reached for a while, the device opens its own
// Wi-Fi network so you can still read it (browse to http://192.168.4.1).
// The password must be at least 8 characters. Change it.
#define AP_SSID     "Growbit-Setup"
#ifndef AP_PASS
#define AP_PASS     "change-me-ap-pass"
#endif

#define WIFI_CONNECT_TIMEOUT_S  15    // wait at start-up before carrying on offline
#define AP_FALLBACK_AFTER_S     60    // open the fallback network after this long offline

// ---------------------------------------------------------------------
// 2. Security
// ---------------------------------------------------------------------
// Commands that change the device (choose plant, calibrate, settings, reboot)
// need this key. Reading data does not. Use "" to turn the check off (not advised).
#ifndef API_KEY
#define API_KEY        "change-me-api-key"
#endif

// Wireless updates from the Arduino IDE (Tools > Port > network port).
#define OTA_ENABLED    1
#ifndef OTA_PASSWORD
#define OTA_PASSWORD   "change-me-ota-pass"
#endif

#ifdef GROWBIT_USING_DEFAULT_SECRETS
  #warning "Growbit: using the public placeholder passwords. Create secrets.h (see secrets.example.h) before using this on a real network."
#endif

// ---------------------------------------------------------------------
// 3. Pins (match the wiring guide)
// ---------------------------------------------------------------------
constexpr uint8_t PIN_SOIL_AOUT = 34;   // soil sensor signal (analog, input only)
constexpr uint8_t PIN_SOIL_PWR  = 25;   // soil sensor power (switched on only while measuring)
constexpr uint8_t PIN_DHT       = 4;    // DHT11 / DHT22 data
constexpr uint8_t PIN_LDR       = 35;   // light sensor divider (analog, input only)
constexpr uint8_t PIN_LED       = 2;    // status LED through a 220 ohm resistor
#define LED_ACTIVE_HIGH 1               // 1: pin HIGH lights the LED

// Air sensor model. Design document DD-GB-001: Basic uses DHT11, Plus and Auto use DHT22.
// Set this to match the part on your board (a wrong setting gives nonsense readings).
#define DHT_TYPE        DHT11           // DHT11 (Basic) or DHT22 (Plus, Auto)

// ---------------------------------------------------------------------
// 4. Timing
// ---------------------------------------------------------------------
constexpr uint16_t DEFAULT_INTERVAL_S = 30;    // how often to measure (can be changed from the app)
constexpr uint16_t MIN_INTERVAL_S     = 10;
constexpr uint16_t MAX_INTERVAL_S     = 3600;

// ---------------------------------------------------------------------
// 5. Cloud (optional). Leave FIREBASE_URL empty to run local-only.
// ---------------------------------------------------------------------
// Firebase Realtime Database address, no trailing slash, for example
// "https://my-project-default-rtdb.firebaseio.com"
#define FIREBASE_URL   ""
#define FIREBASE_AUTH  ""        // database secret or token, or "" if your rules allow it

constexpr uint16_t CLOUD_PUSH_S    = 60;    // send the latest reading this often
constexpr uint16_t CLOUD_HISTORY_S = 600;   // add a history record this often
constexpr uint16_t CLOUD_POLL_S    = 20;    // check for commands from the app this often

// Time zone offset from UTC in seconds. Example below is Pakistan Standard
// Time (UTC+5, no daylight saving). Change it for your country.
constexpr long TZ_OFFSET_S = 5L * 3600L;

// ---------------------------------------------------------------------
// 6. Sensor tuning
// ---------------------------------------------------------------------
constexpr uint8_t  SOIL_SAMPLES       = 16;     // readings averaged per measurement
constexpr uint16_t SOIL_SETTLE_MS     = 150;    // wait after powering the soil probe
constexpr uint16_t DEFAULT_DRY        = 3000;   // raw value in dry air, until you calibrate
constexpr uint16_t DEFAULT_WET        = 1300;   // raw value in water, until you calibrate
constexpr uint16_t SOIL_RAW_MIN_VALID = 80;     // below this the probe is probably unplugged or shorted
constexpr uint16_t SOIL_RAW_MAX_VALID = 4085;
constexpr uint16_t CAL_MIN_SPAN       = 300;    // dry and wet readings must differ by at least this
constexpr uint8_t  WATER_HYSTERESIS   = 5;      // % above the limit before "needs water" clears

constexpr uint8_t LIGHT_DARK_BELOW   = 10;      // light % below this is "Dark"
constexpr uint8_t LIGHT_LOW_BELOW    = 35;
constexpr uint8_t LIGHT_MEDIUM_BELOW = 65;      // above this is "Bright"
