#include "contracts/Shown.h"
#include "runtime/Operator.h"

#include <cmath>
#include <format>
#include <stdexcept>
#include <string_view>

namespace {

// A zoom param, which must be above 0 to show the picture or to ease toward it.
double positive(VP::Bind &node, std::string_view name) {
  const float value = node.param<float>(name);
  if (!(value > 0.0f))
    throw std::runtime_error(std::format("{} = {} is no number above 0", name, value));
  return value;
}

// Draws the picture slides shows over the window, from zoom_from times the window's size
// toward zoom_to each time another comes, as Turtle-OS' zoom eased it: by the same share
// of what is left each frame, so it comes half the way left every zoom_half_life seconds.
// Timed here on a double, as the shaders' float of the frame's time steps coarser than a
// frame after days of running.
class Screen final : public VP::Operator {
  void bind(VP::Bind &node) override {
    _shown = &node.input<VP_VIEW::Shown>("shown");
    _zoom = node.value<float>("zoom");
    _from = positive(node, "zoom_from");
    _to = positive(node, "zoom_to");
    _half_life = positive(node, "zoom_half_life");
  }

  void cook(VP::Cook &frame) override {
    const double left = std::exp2(-(frame.seconds() - _shown->since) / _half_life);
    frame.set(_zoom, static_cast<float>(_to + (_from - _to) * left));
  }

  const VP_VIEW::Shown *_shown = nullptr;
  VP::Value<float> _zoom;
  double _from = 0.0;
  double _to = 0.0;
  double _half_life = 0.0; // seconds
};

} // namespace

VP_OPERATOR(Screen);
