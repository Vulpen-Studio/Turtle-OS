#include "runtime/Operator.h"

#include <algorithm>
#include <array>
#include <cstddef>
#include <format>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

enum class Action { next, previous, quit, fullscreen };

struct Key {
  std::string_view name; // as the input port names it
  Action action;
};

constexpr std::array keys{Key{"right", Action::next},
                          Key{"left", Action::previous},
                          Key{"escape", Action::quit},
                          Key{"f11", Action::fullscreen}};

// The slideshow's controls, Turtle-OS' keys: right and left turn the pictures, each
// press a line, as a person could type it, so the log keeps it and a replay turns alike
// (V06, V08). In a run of its own, escape quits, as Turtle-OS did, and f11 fills the
// screen and hides the pointer, or gives the window back, as its fullscreen param starts
// it. Hosted, as in the ide, those two are the host's: escape leaves its perform mode,
// and the window is the host's. A key held down comes again as pressed, which it passes
// by, as Turtle-OS turned once a press.
class Controls final : public VP::Operator {
  void bind(VP::Bind &node) override {
    const std::string view = node.view_name();
    _alone = view.empty();
    _address = _alone ? std::string() : view + ": ";
    const std::string fullscreen = node.param<std::string>("fullscreen");
    if (fullscreen != "yes" && fullscreen != "no")
      throw std::runtime_error(
          std::format("fullscreen = {} is neither yes nor no", fullscreen));
    _starts_filled = fullscreen == "yes";
  }

  void cook(VP::Cook &frame) override {
    if (std::exchange(_starting, false) && _alone && _starts_filled)
      fill(frame, true);
    for (const VP::Event &event : frame.input().events()) {
      if (event.kind != VP::Event::Kind::key)
        continue;
      const auto key = std::ranges::find(keys, event.name, &Key::name);
      if (key == keys.end())
        continue;
      bool &down = _down[static_cast<std::size_t>(key - keys.begin())];
      const bool pressed = event.down && !down;
      down = event.down;
      if (pressed)
        act(frame, key->action);
    }
  }

  void act(VP::Cook &frame, Action action) {
    if (action == Action::next)
      frame.commands().send(_address + "slides next");
    else if (action == Action::previous)
      frame.commands().send(_address + "slides previous");
    else if (_alone && action == Action::quit)
      frame.commands().send("quit");
    else if (_alone && action == Action::fullscreen)
      fill(frame, !_filled);
  }

  void fill(VP::Cook &frame, bool on) {
    _filled = on;
    frame.commands().send(on ? "window fullscreen on" : "window fullscreen off");
    frame.commands().send(on ? "window pointer lock" : "window pointer free");
  }

  std::string _address; // the view a line addresses, as `<name>: `; none alone
  bool _alone = false;  // the view vulpen started with, in a window of its own
  bool _starts_filled = false;
  bool _starting = true;
  bool _filled = false;
  std::array<bool, keys.size()> _down{}; // each key, as its last event left it
};

} // namespace

VP_OPERATOR(Controls);
