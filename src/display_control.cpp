#include "display_control.h"
#include "brightness_dimming_delay.h"

#include <cmath>

namespace weather_station {

void send_st7796_command(DisplaySpiDevice *display,
                         esphome::output::BinaryOutput *dc_pin,
                         uint8_t command) {
  display->enable();
  dc_pin->turn_off();  // D/C low marks the byte as a command.
  display->write_byte(command);
  dc_pin->turn_on();
  display->disable();
}

void update_display_control(
    bool presence, float illuminance, float maximum_brightness,
    int timeout_steps, uint32_t &last_activity_ms, bool &is_asleep,
    bool transitioning, esphome::light::LightState *backlight,
    esphome::script::SingleScript<> *sleep_script,
    esphome::script::SingleScript<> *wake_script,
    const BrightnessCurve &brightness_curve) {
  static BrightnessDimmingDelay dimming_delay;
  const uint32_t now = esphome::millis();
  if (presence) last_activity_ms = now;
  if (last_activity_ms == 0) last_activity_ms = now;
  if (transitioning) {
    dimming_delay.reset();
    return;
  }

  const bool should_be_awake = timeout_steps == 0 || presence ||
      static_cast<uint32_t>(now - last_activity_ms) <
          static_cast<uint32_t>(timeout_steps) * 30000UL;
  if (should_be_awake) {
    if (is_asleep) {
      dimming_delay.reset();
      wake_script->execute();
      return;
    }

    const float brightness = calculate_display_brightness(
        illuminance, maximum_brightness, brightness_curve);
    if (!std::isfinite(brightness)) {
      ESP_LOGW("display_control", "Invalid brightness curve or no allowed brightness level");
      return;
    }
    const bool backlight_is_off = !backlight->current_values.is_on();
    const float current_brightness = backlight->current_values.get_brightness();
    const bool current_excluded = is_display_brightness_excluded(
        current_brightness * 100.0f, brightness_curve);
    if (backlight_is_off || current_excluded) dimming_delay.reset();
    if (backlight_is_off || current_excluded ||
        dimming_delay.allow_update(now, current_brightness, brightness)) {
      auto call = backlight->turn_on();
      call.set_brightness(brightness);
      // Do not fade through excluded levels on the way to a safe target.
      if (brightness_curve.excluded_ranges.size() != 0) call.set_transition_length(0);
      call.perform();
    }
  } else {
    dimming_delay.reset();
    if (!is_asleep) sleep_script->execute();
  }
}

}  // namespace weather_station
