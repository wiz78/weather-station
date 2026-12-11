#include "brightness_curve.h"

#include <cassert>
#include <cmath>
#include <iostream>

using weather_station::BrightnessCurve;
using weather_station::calculate_display_brightness;

static void expect(float actual, float expected) {
  assert(std::fabs(actual - expected) < 0.00001f);
}

int main() {
  const BrightnessCurve defaults{
      {{3, 30}, {10, 40}, {30, 50}, {45, 60}, {60, 70}, {90, 80}, {120, 90}},
      100, {}};
  expect(calculate_display_brightness(2.9f, 1, defaults), 0.3f);
  expect(calculate_display_brightness(3, 1, defaults), 0.4f);
  expect(calculate_display_brightness(10, 1, defaults), 0.5f);
  expect(calculate_display_brightness(30, 1, defaults), 0.6f);
  expect(calculate_display_brightness(45, 1, defaults), 0.7f);
  expect(calculate_display_brightness(60, 1, defaults), 0.8f);
  expect(calculate_display_brightness(90, 1, defaults), 0.9f);
  expect(calculate_display_brightness(120, 1, defaults), 1.0f);
  expect(calculate_display_brightness(NAN, 1, defaults), 1.0f);
  expect(calculate_display_brightness(3.2f, 1.5f, defaults), 0.6f);
  expect(calculate_display_brightness(56, 1.5f, defaults), 1.0f);
  expect(calculate_display_brightness(0, 0.1f, defaults), 0.25f);

  // Whole-table replacement can remove or add levels, including fractional ones.
  const BrightnessCurve custom{{{3, 30}, {30, 50}, {60, 70}}, 80, {}};
  expect(calculate_display_brightness(3, 1, custom), 0.5f);
  expect(calculate_display_brightness(60, 0.5f, custom), 0.4f);
  const BrightnessCurve extra{{{1.5f, 27.5f}, {3, 35}, {10, 42}, {30, 55}}, 90, {}};
  expect(calculate_display_brightness(1, 1, extra), 0.275f);
  expect(calculate_display_brightness(1.5f, 1, extra), 0.35f);
  const BrightnessCurve empty{{}, 60, {}};
  expect(calculate_display_brightness(200, 1.5f, empty), 0.9f);

  const BrightnessCurve excluded{{}, 100, {{73, 97}}};
  expect(calculate_display_brightness(0, 0.72f, excluded), 0.72f);
  expect(calculate_display_brightness(0, 0.73f, excluded), 0.72f);
  expect(calculate_display_brightness(0, 0.8f, excluded), 0.72f);
  expect(calculate_display_brightness(0, 0.85f, excluded), 0.72f);
  expect(calculate_display_brightness(0, 0.9f, excluded), 0.98f);
  expect(calculate_display_brightness(0, 0.97f, excluded), 0.98f);
  expect(calculate_display_brightness(0, 0.98f, excluded), 0.98f);
  expect(calculate_display_brightness(0, 1.5f, excluded), 1.0f);
  assert(weather_station::is_display_brightness_excluded(90, excluded));
  assert(!weather_station::is_display_brightness_excluded(98, excluded));

  // Check all ranges before accepting a candidate, even with overlaps.
  const BrightnessCurve overlapping{{}, 80, {{73, 90}, {85, 97}}};
  expect(calculate_display_brightness(0, 1, overlapping), 0.72f);
  const BrightnessCurve ends{{}, 100, {{0, 30}, {99, 100}}};
  expect(calculate_display_brightness(0, 0.1f, ends), 0.31f);
  expect(calculate_display_brightness(0, 1, ends), 0.98f);
  const BrightnessCurve blocked{{}, 100, {{25, 100}}};
  assert(std::isnan(calculate_display_brightness(0, 1, blocked)));
  const BrightnessCurve unsorted{{{30, 50}, {3, 30}}, 100, {}};
  assert(std::isnan(calculate_display_brightness(0, 1, unsorted)));
  const BrightnessCurve invalid_range{{}, 100, {{97, 73}}};
  assert(std::isnan(calculate_display_brightness(0, 1, invalid_range)));
  const BrightnessCurve invalid_percent{{{3, 110}}, 100, {}};
  assert(std::isnan(calculate_display_brightness(0, 1, invalid_percent)));
  std::cout << "Brightness curve tests passed\n";
}
