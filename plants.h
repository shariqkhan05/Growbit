#pragma once
/*
  Growbit plant library.
  These are general starting values for rooftop growing in Pakistan.
  Tune them after you have watched a real plant for a week.
  To add a plant: copy one line, give it a new unique id, and raise nothing else.
*/
#include <Arduino.h>
#include <string.h>

struct PlantProfile {
  const char* id;      // short unique id used by the app
  const char* name;    // name shown to the user
  uint8_t moistMin;    // needs water when soil moisture (%) falls below this
  uint8_t moistMax;    // soil is too wet above this (%)
  int8_t  tempMin;     // comfortable air temperature range (C)
  int8_t  tempMax;
  uint8_t humMin;      // air humidity (%) below this is too dry
  uint8_t lightMin;    // light sensor (% of its range) below this is too dark
  uint8_t lightMax;    // above this is too bright (100 = no limit)
  const char* tip;     // one line of care advice
};

static const PlantProfile PLANTS[] = {
  { "tomato",     "Tomato",           40, 80, 18, 32, 40, 55, 100,
    "Needs 6 to 8 hours of sun. Water deeply at the base and give shade cloth on very hot afternoons." },
  { "mint",       "Mint (pudina)",    50, 80, 15, 28, 40, 30,  85,
    "Likes moist soil and partial shade in summer. Keep it in its own pot because it spreads." },
  { "chilli",     "Green chilli",     40, 65, 20, 33, 35, 55, 100,
    "Needs full sun. Let the top soil dry slightly between waterings." },
  { "aloe",       "Aloe vera",        15, 35, 15, 35, 20, 40, 100,
    "Water very little and make sure the pot drains, especially in monsoon." },
  { "moneyplant", "Money plant",      30, 70, 15, 30, 40, 15,  70,
    "Tolerates shade. Keep it out of direct midday sun and do not overwater." },
  { "basil",      "Basil (tulsi)",    40, 70, 18, 32, 40, 50, 100,
    "Needs warmth and sun. Pinch off flower buds to keep the leaves coming." },
};

static const uint8_t PLANT_COUNT = sizeof(PLANTS) / sizeof(PLANTS[0]);

// Returns the index of the plant with this id, or -1 if there is none.
static int findPlant(const char* id) {
  if (!id) return -1;
  for (uint8_t i = 0; i < PLANT_COUNT; i++) {
    if (strcmp(PLANTS[i].id, id) == 0) return i;
  }
  return -1;
}
