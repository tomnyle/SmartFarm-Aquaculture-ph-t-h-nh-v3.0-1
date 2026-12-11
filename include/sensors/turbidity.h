#ifndef TURBIDITY_H
#define TURBIDITY_H

struct TurbidityThresholds {
  float watch;
  float warning;
  float high;
  float critical;
};

inline bool areTurbidityThresholdsValid(const TurbidityThresholds& thresholds, float range_max) {
  return range_max > 0.0f &&
         thresholds.watch > 0.0f &&
         thresholds.watch < thresholds.warning &&
         thresholds.warning < thresholds.high &&
         thresholds.high < thresholds.critical &&
         thresholds.critical <= range_max;
}

inline const char* turbidityStatus(float ntu, const TurbidityThresholds& thresholds) {
  if (ntu > thresholds.critical) return "Nguy hiểm";
  if (ntu > thresholds.high) return "Cảnh báo cao";
  if (ntu > thresholds.warning) return "Cảnh báo";
  if (ntu > thresholds.watch) return "Theo dõi";
  return "Bình thường";
}

#endif
