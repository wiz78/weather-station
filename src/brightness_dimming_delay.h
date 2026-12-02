#pragma once

#include <cstdint>

namespace weather_station {

// Require sustained darker conditions before changing the backlight downward.
class BrightnessDimmingDelay {
 public:
  bool allow_update(uint32_t now, float current, float target);
  void reset();

 private:
  bool pending_{false};
  uint32_t darker_since_{0};
};

}  // namespace weather_station
