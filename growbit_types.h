#pragma once
/*
  Growbit shared types. Kept in a header so the Arduino IDE's automatic
  function declarations can always see them.
*/
#include <Arduino.h>
#include <math.h>
#include <stdio.h>
#include <stdint.h>

struct Reading {
  bool     valid    = false;
  int      soilRaw  = 0;
  int      soilPct  = -1;       // -1 = no valid value
  float    tempC    = NAN;
  float    hum      = NAN;
  int      lightRaw = 0;
  int      lightPct = -1;
  bool     soilFault = false;
  bool     dhtFault  = false;
  uint32_t at        = 0;       // millis() of the last measurement
};

struct Hist { uint32_t up; uint32_t epoch; int16_t soil; int16_t temp10; int8_t hum; int8_t light; };

// Minimal JSON writer (no external library, one allocation up front)
class Json {
 public:
  String s;
  explicit Json(size_t cap = 1536) { s.reserve(cap); first_[0] = true; }
  void beginObj(const char* k = nullptr) { pre(k); s += '{'; push(); }
  void endObj()                          { s += '}'; pop(); }
  void beginArr(const char* k = nullptr) { pre(k); s += '['; push(); }
  void endArr()                          { s += ']'; pop(); }
  void addStr(const char* k, const char* v) { pre(k); quote(v); }
  void addInt(const char* k, long v) { pre(k); char b[16]; snprintf(b, sizeof b, "%ld", v); s += b; }
  void addBool(const char* k, bool v) { pre(k); s += v ? "true" : "false"; }
  void addFloat(const char* k, float v, uint8_t dec) {
    pre(k);
    if (isnan(v)) { s += "null"; return; }
    char b[24]; snprintf(b, sizeof b, "%.*f", (int)dec, (double)v); s += b;
  }
  void addNull(const char* k) { pre(k); s += "null"; }
  void addRaw(const char* k, const char* raw) { pre(k); s += raw; }
 private:
  bool first_[8];
  uint8_t d_ = 0;
  void pre(const char* k) {
    if (!first_[d_]) s += ',';
    first_[d_] = false;
    if (k) { s += '"'; s += k; s += "\":"; }
  }
  void push() { if (d_ < 7) d_++; first_[d_] = true; }
  void pop()  { if (d_ > 0) d_--; }
  void quote(const char* v) {
    s += '"';
    for (; *v; ++v) {
      unsigned char c = (unsigned char)*v;
      if (c == '"' || c == '\\') { s += '\\'; s += (char)c; }
      else if (c < 0x20)         { s += ' '; }
      else                       { s += (char)c; }
    }
    s += '"';
  }
};

enum Level : uint8_t { LV_WAIT, LV_OK, LV_WARN, LV_WATER, LV_FAULT };

enum AdvCode : uint8_t {
  A_SOIL_FAULT, A_DHT_FAULT, A_WATER, A_TOO_WET, A_HOT, A_COLD,
  A_DRY_AIR, A_DARK, A_BRIGHT, A_CALIBRATE, A_OK, A_COUNT
};

struct Advice { uint8_t code; char text[120]; };
