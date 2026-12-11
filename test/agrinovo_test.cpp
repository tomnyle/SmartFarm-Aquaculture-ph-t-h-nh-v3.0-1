#include <cassert>
#include <cmath>
#include <cstring>
#include "sensors/agrinovo.h"
#include "sensors/turbidity.h"
#include "species_rules.h"

int main() {
  assert(std::fabs(agrinovoTurbidity(6666) - 666.6f) < 0.01f);
  assert(agrinovoTurbidity(0) == 0.0f);
  assert(agrinovoCo2(0x0000, 0x4120) == 10.0f);
  assert(agrinovoCo2(0x0000, 0x3f80) == 1.0f);
  assert(agrinovoCo2Valid(10.0f));
  assert(!agrinovoCo2Valid(0.0f));
  assert(!agrinovoCo2Valid(2200.1f));
  assert(!agrinovoCo2Valid(agrinovoCo2(0x0000, 0x7fc0)));

  const TurbidityThresholds thresholds = {20.0f, 50.0f, 100.0f, 200.0f};
  assert(areTurbidityThresholdsValid(thresholds, 400.0f));
  assert(!areTurbidityThresholdsValid(thresholds, 100.0f));
  assert(std::strcmp(turbidityStatus(20.0f, thresholds), "Bình thường") == 0);
  assert(std::strcmp(turbidityStatus(20.1f, thresholds), "Theo dõi") == 0);
  assert(std::strcmp(turbidityStatus(50.1f, thresholds), "Cảnh báo") == 0);
  assert(std::strcmp(turbidityStatus(100.1f, thresholds), "Cảnh báo cao") == 0);
  assert(std::strcmp(turbidityStatus(200.1f, thresholds), "Nguy hiểm") == 0);
  assert(getTurbidityThresholds("Tôm Thẻ") == &TURBIDITY_SHRIMP_THRESHOLDS);
  assert(getTurbidityThresholds("Tôm Sú") == &TURBIDITY_SHRIMP_THRESHOLDS);
  assert(getTurbidityThresholds("Cá Tra") == &TURBIDITY_FRESHWATER_THRESHOLDS);
  return 0;
}
