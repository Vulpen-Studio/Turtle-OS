#include "contracts/Font.h"
#include "contracts/Label.h"
#include "contracts/Palette.h"
#include "contracts/Rect.h"
#include "contracts/Shown.h"
#include "runtime/Operator.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <format>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

// A name's letters past this many are not written.
constexpr std::uint32_t letter_room = 64;
// The band's height, in the letters' cell's: room above and below them.
constexpr float band_per_cell = 1.4f;

// Whether the font draws every letter of a name: printable ASCII only, until Vulpen's
// font bakes more (docs/vulpen-gpu-pull-request/20261128-accented-letters.md).
bool drawable(std::string_view name) {
  return std::ranges::all_of(name, [](char letter) {
    return letter >= VP_VIEW::first_printable && letter <= VP_VIEW::last_printable;
  });
}

// The name of the shown picture's topic, written across the window's bottom for a child
// to learn the word under the picture: on a band in the palette's panel color, which the
// theme makes see-through, and centered in its text color, measured with the font's
// advances, as Andika is no monospace face. A name the font cannot draw writes nothing,
// and the log names it once.
class Caption final : public VP::Operator {
  void bind(VP::Bind &node) override {
    _shown = &node.input<VP_VIEW::Shown>("shown");
    _font = &node.input<VP_VIEW::Metrics>("font");
    _rects = node.upload<VP_VIEW::Rect>("rects", 1);
    _labels = node.upload<VP_VIEW::Label>("labels", 1);
    _characters = node.upload<VP_VIEW::Character>("characters", letter_room);
    _height = node.param<float>("text_height");
    if (!(_height > 0.0f && _height <= 1.0f))
      throw std::runtime_error(
          std::format("text_height = {} is no share of the window above 0", _height));
  }

  // Until the font is baked, its cell is zero and nothing is written.
  void cook(VP::Cook &frame) override {
    const std::string &name = _shown->name;
    if (!name.empty() && _font->font.cell.y != 0) {
      if (drawable(name)) {
        write(frame, std::string_view(name).substr(0, letter_room));
        return;
      }
      if (_refused.insert(name).second)
        frame.log(VP::Level::warn,
                  std::format("{} shows no caption: the font draws printable ASCII only",
                              name));
    }
    frame.write(_rects, 0);
    frame.write(_labels, 0);
    frame.write(_characters, 0);
  }

  void write(VP::Cook &frame, std::string_view letters) {
    const glm::vec2 window(frame.resolution());
    const glm::vec2 cell(_font->font.cell);
    const float scale = _height * window.y / cell.y;
    const auto characters = frame.write(_characters, letters.size());
    float x = 0.0f; // along the name, in the atlas's pixels
    for (std::size_t at = 0; at < letters.size(); ++at) {
      const auto code = static_cast<std::uint32_t>(letters[at]);
      characters[at] = {.code = code, .label = 0, .x = x};
      x += static_cast<float>(_font->advance[code - VP_VIEW::first_printable]);
    }
    const float band = std::round(cell.y * scale * band_per_cell);
    const float top = window.y - band;
    frame.write(_rects, 1)[0] = {.offset = glm::ivec2(0, static_cast<int>(top)),
                                 .extent = glm::uvec2(window.x, band),
                                 .role = VP_VIEW::role("panel")};
    const glm::vec2 offset(std::round((window.x - x * scale) / 2.0f),
                           std::round(top + (band - cell.y * scale) / 2.0f));
    frame.write(_labels, 1)[0] = {.offset = glm::ivec2(offset),
                                  .extent = glm::uvec2(window.x - offset.x, cell.y * scale),
                                  .role = VP_VIEW::role("text"),
                                  .first = 0,
                                  .count = static_cast<std::uint32_t>(letters.size()),
                                  .scale = scale};
  }

  const VP_VIEW::Shown *_shown = nullptr;
  const VP_VIEW::Metrics *_font = nullptr;
  VP::Upload<VP_VIEW::Rect> _rects;
  VP::Upload<VP_VIEW::Label> _labels;
  VP::Upload<VP_VIEW::Character> _characters;
  float _height = 0.0f;        // the letters' cell, as a share of the window's height
  std::set<std::string> _refused; // names the log has said the font cannot draw
};

} // namespace

VP_OPERATOR(Caption);
