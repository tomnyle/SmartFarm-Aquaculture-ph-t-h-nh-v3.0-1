#include <cassert>
#include "sensor_calibration.h"

int main() {
  float value = 0.0f;

  assert(calculatePHFromVoltage(2.0f, 1.0f, 4.0f, 3.0f, 10.0f, value));
  assert(value > 6.99f && value < 7.01f);
  assert(!calculatePHFromVoltage(2.0f, 1.0f, 4.0f, 1.0f, 10.0f, value));

  assert(calculateDissolvedOxygen(1.0f, 0.0f, 2.0f, 25.0f, value));
  assert(value > 4.0f && value < 4.2f);
  assert(!calculateDissolvedOxygen(4.0f, 0.0f, 2.0f, 25.0f, value));
  assert(!calculateDissolvedOxygen(1.0f, 0.0f, 2.0f, 50.0f, value));

  return 0;
}
