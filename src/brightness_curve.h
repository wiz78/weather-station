#pragma once

#include <initializer_list>
#include <utility>

namespace weather_station {

struct BrightnessCurve {
  std::initializer_list<std::pair<float, float>> levels;
  float fallback_percent;
  std::initializer_list<std::pair<float, float>> excluded_ranges;
};

bool is_display_brightness_excluded(float percent, const BrightnessCurve &curve);

// Returns normalized ESPHome brightness, or NaN for invalid/unusable settings.
float calculate_display_brightness(float illuminance, float maximum_brightness,
                                  const BrightnessCurve &curve);

}  // namespace weather_station
