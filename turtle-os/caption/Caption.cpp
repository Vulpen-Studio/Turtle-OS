#include "contracts/Font.h"
#include "contracts/Label.h"
#include "contracts/Palette.h"
#include "contracts/Rect.h"
#include "contracts/Shown.h"
#include "runtime/Operator.h"

#include <algorithm>
#include <cctype>
#include <charconv>
#include <cmath>
#include <cstdint>
#include <format>
#include <limits>
#include <set>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

// A name's letters past this many are not written.
constexpr std::uint32_t letter_room = 64;
// The band's height, in the letters' cell's. Under 1, as Andika's cell keeps room above
// its letters for accents, which the band need not hold.
constexpr float band_per_cell = 0.875f;
// Where the middle of Andika's letters lies in its cell, from the top, as a share of its
// height: halfway from the top of l and h to the foot of p and g, read from the font's
// outlines. The band centers it, not the cell, whose room for accents would set the
// letters low.
constexpr float ink_middle = 0.586f;
// The letter param's word for no letter to practise.
constexpr std::string_view no_letter = "none";

// Whether the font draws every letter of a name: printable ASCII only, until Vulpen's
// font bakes more (docs/vulpen-gpu-pull-request/20261128-accented-letters.md).
bool drawable(std::string_view name) {
  return std::ranges::all_of(name, [](char letter) {
    return letter >= VP_VIEW::first_printable && letter <= VP_VIEW::last_printable;
  });
}

// How long after a picture comes its name shows, as the reveal param's word says it: now
// is 0, press is never until caption reveal asks, and a number is that many seconds.
double seconds_of(const std::string &reveal) {
  if (reveal == "now")
    return 0.0;
  if (reveal == "press")
    return std::numeric_limits<double>::infinity();
  double seconds = 0.0;
  const char *end = reveal.data() + reveal.size();
  const auto [stop, failed] = std::from_chars(reveal.data(), end, seconds);
  if (failed != std::errc() || stop != end || !(seconds > 0.0) || std::isinf(seconds))
    throw std::runtime_error(std::format(
        "reveal = {} is neither now, press nor a number of seconds above 0", reveal));
  return seconds;
}

// The letter param's letter, lowered, as names are compared lowered; 0 for none.
char letter_of(const std::string &letter) {
  if (letter == no_letter)
    return '\0';
  if (letter.size() != 1 || !std::isalpha(static_cast<unsigned char>(letter[0])))
    throw std::runtime_error(std::format(
        "letter = {} is neither one letter, a to z, nor {}", letter, no_letter));
  return static_cast<char>(std::tolower(static_cast<unsigned char>(letter[0])));
}

// The name of the shown picture's topic, written across the window's bottom for a child
// to learn the word under the picture: on a band in the palette's panel color, which the
// theme makes see-through, and centered in its text color, measured with the font's
// advances, as Andika is no monospace face. A name the font cannot draw writes nothing,
// and the log names it once. Its reveal param keeps the letters back a while, or until
// caption reveal, with the band shown empty, so a child names the picture before reading
// it; the letter param's letter is colored highlight wherever the name holds it.
// capitals = yes writes every letter as a capital; no, or no capitals param, writes the
// name as its name.txt spells it.
class Caption final : public VP::Operator {
  void bind(VP::Bind &node) override {
    _shown = &node.input<VP_VIEW::Shown>("shown");
    _font = &node.input<VP_VIEW::Metrics>("font");
    _rects = node.upload<VP_VIEW::Rect>("rects", 1);
    _labels = node.upload<VP_VIEW::Label>("labels", 2);
    _characters = node.upload<VP_VIEW::Character>("characters", letter_room);
    _height = node.param<float>("text_height");
    if (!(_height > 0.0f && _height <= 1.0f))
      throw std::runtime_error(
          std::format("text_height = {} is no share of the window above 0", _height));
    _reveal_after = seconds_of(node.param<std::string>("reveal"));
    _letter = letter_of(node.param<std::string>("letter"));
    const std::string capitals =
        node.sets("capitals") ? node.param<std::string>("capitals") : "no";
    if (capitals != "yes" && capitals != "no")
      throw std::runtime_error(
          std::format("capitals = {} is neither yes nor no", capitals));
    _capitals = capitals == "yes";
    const std::string name = node.name();
    _reveal = node.command(std::format("{} reveal", name.substr(name.rfind('.') + 1)),
                           "writes the name under the picture shown, which the reveal "
                           "param keeps back, as space and enter do");
  }

  // Asked before slides turns in the same frame, as a script's lines may come, it still
  // reveals the picture that frame shows.
  void command(VP::Call &call) override {
    _asked = true;
    call.reply(_shown->name);
  }

  // Until the font is baked, its cell is zero and nothing is written.
  void cook(VP::Cook &frame) override {
    if (std::exchange(_asked, false))
      _revealed = _shown->since;
    const std::string &name = _shown->name;
    if (!name.empty() && _font->font.cell.y != 0) {
      if (drawable(name)) {
        const bool shows = _revealed == _shown->since ||
                           frame.seconds() - _shown->since >= _reveal_after;
        write(frame, std::string_view(name).substr(0, letter_room), shows);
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

  void write(VP::Cook &frame, std::string_view letters, bool shows) {
    const glm::vec2 window(frame.resolution());
    const glm::vec2 cell(_font->font.cell);
    const float scale = _height * window.y / cell.y;
    const float band = std::round(cell.y * scale * band_per_cell);
    const float top = window.y - band;
    frame.write(_rects, 1)[0] = {.offset = glm::ivec2(0, static_cast<int>(top)),
                                 .extent = glm::uvec2(window.x, band),
                                 .role = VP_VIEW::role("panel")};
    if (!shows) {
      frame.write(_labels, 0);
      frame.write(_characters, 0);
      return;
    }
    // The practised letters go after the others, the second label's, in the highlight
    // color: each keeps its x along the name, so the list's order moves none of them.
    const auto practised = [this](char letter) {
      return _letter != '\0' &&
             std::tolower(static_cast<unsigned char>(letter)) == _letter;
    };
    const auto plain = static_cast<std::uint32_t>(
        std::ranges::count_if(letters, [&](char letter) { return !practised(letter); }));
    const auto characters = frame.write(_characters, letters.size());
    std::uint32_t at[2] = {0, plain}; // where the next of each label's goes
    float x = 0.0f;                   // along the name, in the atlas's pixels
    for (const char letter : letters) {
      const std::uint32_t label = practised(letter) ? 1 : 0;
      const auto code = static_cast<std::uint32_t>(
          _capitals ? std::toupper(static_cast<unsigned char>(letter)) : letter);
      characters[at[label]++] = {.code = code, .label = label, .x = x};
      x += static_cast<float>(_font->advance[code - VP_VIEW::first_printable]);
    }
    const glm::vec2 offset(std::round((window.x - x * scale) / 2.0f),
                           std::round(top + band / 2.0f - cell.y * scale * ink_middle));
    const VP_VIEW::Label name{.offset = glm::ivec2(offset),
                              .extent = glm::uvec2(window.x - offset.x, cell.y * scale),
                              .role = VP_VIEW::role("text"),
                              .first = 0,
                              .count = plain,
                              .scale = scale};
    const auto labels = frame.write(_labels, 2);
    labels[0] = name;
    labels[1] = name;
    labels[1].role = VP_VIEW::role("highlight");
    labels[1].first = plain;
    labels[1].count = static_cast<std::uint32_t>(letters.size()) - plain;
  }

  const VP_VIEW::Shown *_shown = nullptr;
  const VP_VIEW::Metrics *_font = nullptr;
  VP::Upload<VP_VIEW::Rect> _rects;
  VP::Upload<VP_VIEW::Label> _labels;
  VP::Upload<VP_VIEW::Character> _characters;
  VP::Command _reveal;
  float _height = 0.0f;       // the letters' cell, as a share of the window's height
  double _reveal_after = 0.0; // seconds after a picture comes until its name shows
  char _letter = '\0';        // the one to practise, lowered; 0 for none
  bool _capitals = false;     // every letter written as a capital
  bool _asked = false;        // caption reveal ran since the last cook
  // When the picture caption reveal showed came; NaN, equal to none, until it runs.
  double _revealed = std::numeric_limits<double>::quiet_NaN();
  std::set<std::string> _refused; // names the log has said the font cannot draw
};

} // namespace

VP_OPERATOR(Caption);
