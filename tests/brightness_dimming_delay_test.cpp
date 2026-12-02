#include "brightness_dimming_delay.h"

#include <cassert>
#include <cstdint>
#include <iostream>

int main() {
  using weather_station::BrightnessDimmingDelay;
  BrightnessDimmingDelay delay;
  assert(!delay.allow_update(0, 1.0f, 0.5f));
  assert(!delay.allow_update(59999, 1.0f, 0.5f));
  assert(delay.allow_update(60000, 1.0f, 0.5f));

  // A brief shadow must not contribute to a later dimming decision.
  delay.reset();
  assert(!delay.allow_update(1000, 1.0f, 0.5f));
  assert(!delay.allow_update(30000, 1.0f, 0.95f));
  assert(!delay.allow_update(31000, 1.0f, 0.5f));
  assert(!delay.allow_update(90000, 1.0f, 0.5f));
  assert(delay.allow_update(91000, 1.0f, 0.5f));

  // Brightening remains immediate and cancels pending dimming.
  delay.reset();
  assert(!delay.allow_update(1000, 0.7f, 0.3f));
  assert(delay.allow_update(2000, 0.7f, 1.0f));
  assert(!delay.allow_update(61000, 0.7f, 0.3f));

  // Different darker bands still count as continuously darker conditions.
  delay.reset();
  assert(!delay.allow_update(1000, 1.0f, 0.3f));
  assert(!delay.allow_update(31000, 1.0f, 0.7f));
  assert(delay.allow_update(61000, 1.0f, 0.5f));

  // Resetting for sleep/wake starts a fresh observation period.
  delay.reset();
  assert(!delay.allow_update(1000, 1.0f, 0.5f));
  delay.reset();
  assert(!delay.allow_update(70000, 1.0f, 0.5f));

  // millis() wraps after roughly 49 days.
  delay.reset();
  constexpr uint32_t start = UINT32_MAX - 30000;
  assert(!delay.allow_update(start, 1.0f, 0.5f));
  assert(!delay.allow_update(start + 59999U, 1.0f, 0.5f));
  assert(delay.allow_update(start + 60000U, 1.0f, 0.5f));
  std::cout << "Brightness dimming delay tests passed\n";
}
