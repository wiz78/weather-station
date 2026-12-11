#include "brightness_curve.h"

#include <algorithm>
#include <cmath>
#include <limits>

namespace weather_station {

namespace {
constexpr float MIN_BRIGHTNESS_PERCENT = 25.0f;
constexpr float EXCLUSION_MARGIN_PERCENT = 1.0f;

bool valid_percent(float value) {
  return std::isfinite(value) && value >= 0.0f && value <= 100.0f;
}

bool valid_curve(const BrightnessCurve &curve) {
  if (!valid_percent(curve.fallback_percent)) return false;
  float previous_threshold = -1.0f;
  for (const auto &[threshold, percent] : curve.levels) {
    if (!std::isfinite(threshold) || threshold < 0.0f ||
        threshold <= previous_threshold || !valid_percent(percent)) return false;
    previous_threshold = threshold;
  }
  for (const auto &[lower, upper] : curve.excluded_ranges) {
    if (!valid_percent(lower) || !valid_percent(upper) || lower > upper) return false;
  }
  return true;
}
}  // namespace

bool is_display_brightness_excluded(float percent, const BrightnessCurve &curve) {
  for (const auto &[lower, upper] : curve.excluded_ranges) {
    if (percent >= lower && percent <= upper) return true;
  }
  return false;
}

float calculate_display_brightness(float illuminance, float maximum_brightness,
                                  const BrightnessCurve &curve) {
  if (!valid_curve(curve) || !std::isfinite(maximum_brightness)) return NAN;

  float percent = curve.fallback_percent;
  for (const auto &[threshold, level] : curve.levels) {
    if (illuminance < threshold) {
      percent = level;
      break;
    }
  }
  // Keep the existing minimum and cap before applying exclusions.
  const float brightness = std::clamp(
      maximum_brightness * (percent / 100.0f), MIN_BRIGHTNESS_PERCENT / 100.0f, 1.0f);
  const float scaled_percent = brightness * 100.0f;
  if (!is_display_brightness_excluded(scaled_percent, curve)) return brightness;

  float nearest = NAN;
  float distance = std::numeric_limits<float>::infinity();
  for (const auto &[lower, upper] : curve.excluded_ranges) {
    for (float candidate : {lower - EXCLUSION_MARGIN_PERCENT,
                            upper + EXCLUSION_MARGIN_PERCENT}) {
      candidate = std::clamp(candidate, MIN_BRIGHTNESS_PERCENT, 100.0f);
      if (is_display_brightness_excluded(candidate, curve)) continue;
      const float candidate_distance = std::fabs(candidate - scaled_percent);
      if (candidate_distance < distance ||
          (candidate_distance == distance && candidate < nearest)) {
        nearest = candidate;
        distance = candidate_distance;
      }
    }
  }
  return nearest / 100.0f;
}

}  // namespace weather_station
