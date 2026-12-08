#include <cassert>
#include <cmath>
#include "sensors/agrinovo.h"

int main() {
  assert(std::fabs(agrinovoTurbidity(6666) - 666.6f) < 0.01f);
  assert(agrinovoTurbidity(0) == 0.0f);
  assert(agrinovoCo2(0x0000, 0x4120) == 10.0f);
  assert(agrinovoCo2(0x0000, 0x3f80) == 1.0f);
  assert(agrinovoCo2Valid(10.0f));
  assert(!agrinovoCo2Valid(0.0f));
  assert(!agrinovoCo2Valid(2200.1f));
  assert(!agrinovoCo2Valid(agrinovoCo2(0x0000, 0x7fc0)));
  return 0;
}
