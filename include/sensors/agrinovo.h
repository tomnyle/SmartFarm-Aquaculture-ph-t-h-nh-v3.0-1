#ifndef AGRINOVO_H
#define AGRINOVO_H

#include <math.h>
#include <stdint.h>
#include <string.h>

inline float agrinovoTurbidity(uint16_t raw) {
  return raw / 10.0f;
}

inline float agrinovoCo2(uint16_t low_word, uint16_t high_word) {
  const uint32_t bits = (static_cast<uint32_t>(high_word) << 16) | low_word;
  float value;
  static_assert(sizeof(value) == sizeof(bits), "CO2 requires a 32-bit float");
  memcpy(&value, &bits, sizeof(value));
  return value;
}

inline bool agrinovoCo2Valid(float value) {
  return isfinite(value) && value >= 0.2f && value <= 2200.0f;
}

#endif
