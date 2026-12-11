#ifndef SPECIES_RULES_H
#define SPECIES_RULES_H

#include <string.h>
#include "sensors/turbidity.h"

static const TurbidityThresholds TURBIDITY_SHRIMP_THRESHOLDS = {
  20.0f, 50.0f, 100.0f, 200.0f
};

static const TurbidityThresholds TURBIDITY_FRESHWATER_THRESHOLDS = {
  20.0f, 50.0f, 100.0f, 200.0f
};

struct SpeciesRule {
  const char* name;

  float temp_min;
  float temp_max;
  float temp_critical_low;
  float temp_critical_high;

  float ph_min;
  float ph_max;

  float do_min;
  float do_critical;
};

static const SpeciesRule SPECIES_CARP = {
  "Cá Chép",
  20.0, 28.0, 15.0, 30.0,
  7.0, 8.5,
  5.5, 4.0
};

static const SpeciesRule SPECIES_TILAPIA = {
  "Rô Phi",
  22.0, 30.0, 18.0, 33.0,
  6.5, 8.5,
  4.5, 3.5
};

static const SpeciesRule SPECIES_CATFISH = {
  "Cá Tra",
  24.0, 30.0, 20.0, 32.0,
  6.5, 8.0,
  5.0, 4.0
};

static const SpeciesRule SPECIES_SHRIMP = {
  "Tôm Thẻ",
  26.0, 32.0, 24.0, 33.0,
  7.5, 8.8,
  5.5, 4.5
};

inline const SpeciesRule* getSpeciesRule(const char* species) {
  if (strcmp(species, "Cá Chép") == 0) return &SPECIES_CARP;
  if (strcmp(species, "Rô Phi") == 0) return &SPECIES_TILAPIA;
  if (strcmp(species, "Cá Tra") == 0) return &SPECIES_CATFISH;
  if (strcmp(species, "Tôm Thẻ") == 0) return &SPECIES_SHRIMP;
  return &SPECIES_TILAPIA;
}

inline const TurbidityThresholds* getTurbidityThresholds(const char* species) {
  if (strcmp(species, "Tôm Thẻ") == 0 || strcmp(species, "Tôm Sú") == 0) {
    return &TURBIDITY_SHRIMP_THRESHOLDS;
  }
  return &TURBIDITY_FRESHWATER_THRESHOLDS;
}

#endif