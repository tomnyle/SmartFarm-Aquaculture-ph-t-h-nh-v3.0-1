#ifndef SENSOR_CALIBRATION_H
#define SENSOR_CALIBRATION_H

#include <math.h>

inline bool calculatePHFromVoltage(float voltage,
                                   float voltage1,
                                   float ph1,
                                   float voltage2,
                                   float ph2,
                                   float& ph) {
  const float voltage_span = voltage2 - voltage1;
  if (!isfinite(voltage) || !isfinite(voltage_span) || fabsf(voltage_span) < 0.001f) {
    return false;
  }

  ph = ph1 + (voltage - voltage1) * (ph2 - ph1) / voltage_span;
  return isfinite(ph) && ph >= 0.0f && ph <= 14.0f;
}

inline float oxygenSaturationAtTemperature(float temperature_c) {
  if (!isfinite(temperature_c) || temperature_c < 0.0f || temperature_c > 40.0f) {
    return -1.0f;
  }

  return 14.652f - 0.41022f * temperature_c +
         0.0079910f * temperature_c * temperature_c -
         0.000077774f * temperature_c * temperature_c * temperature_c;
}

inline bool calculateDissolvedOxygen(float voltage,
                                    float zero_voltage,
                                    float saturation_voltage,
                                    float temperature_c,
                                    float& dissolved_oxygen) {
  const float voltage_span = saturation_voltage - zero_voltage;
  const float saturation = oxygenSaturationAtTemperature(temperature_c);
  if (!isfinite(voltage) || !isfinite(voltage_span) ||
      fabsf(voltage_span) < 0.001f || saturation <= 0.0f) {
    return false;
  }

  const float saturation_fraction = (voltage - zero_voltage) / voltage_span;
  if (!isfinite(saturation_fraction) ||
      saturation_fraction < 0.0f || saturation_fraction > 1.5f) {
    return false;
  }

  dissolved_oxygen = saturation_fraction * saturation;
  return isfinite(dissolved_oxygen) && dissolved_oxygen <= 20.0f;
}

#endif
