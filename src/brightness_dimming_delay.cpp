#include "brightness_dimming_delay.h"

#include <cmath>

namespace weather_station {

void BrightnessDimmingDelay::reset() {
  pending_ = false;
  darker_since_ = 0;
}

bool BrightnessDimmingDelay::allow_update(uint32_t now, float current, float target) {
  if (std::fabs(current - target) < 0.1f) {
    reset();
    return false;
  }
  if (target > current) {
    reset();
    return true;
  }
  if (!pending_) {
    pending_ = true;
    darker_since_ = now;
  }
  if (static_cast<uint32_t>(now - darker_since_) < 60000UL) return false;
  reset();
  return true;
}

}  // namespace weather_station
