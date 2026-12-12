#include "runtime/Operator.h"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <format>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>

namespace {

enum class Action { next, previous, reveal, quit, fullscreen };

struct Key {
  std::string_view name; // as the input port names it
  Action action;
};

constexpr std::array keys{Key{"right", Action::next},
                          Key{"left", Action::previous},
                          Key{"space", Action::reveal},
                          Key{"enter", Action::reveal},
                          Key{"escape", Action::quit},
                          Key{"f11", Action::fullscreen}};

// The letter a text event types, lowered, or 0 for any other text, as a space's.
char letter_of(std::string_view text) {
  if (text.size() != 1)
    return '\0';
  const char typed = text[0];
  if (typed >= 'A' && typed <= 'Z')
    return static_cast<char>(typed - 'A' + 'a');
  return typed >= 'a' && typed <= 'z' ? typed : '\0';
}

// The slideshow's controls, each press a line, as a person could type it, so the log
// keeps it and a replay does alike (V06, V08). Right and left turn the pictures, and so
// does a press of any button on the window's right or left half, as a small child clicks
// or taps; space and enter write the name caption keeps back. A letter typed is the one
// to practise, which caption colors; the same again, none. In a run of its own, escape
// held hold_to_quit seconds quits, so a child at the keys ends no run, and f11 fills the
// screen, or gives the window back, as its fullscreen param starts it. The pointer stays
// free there, as a locked one moves without end and a press would turn by where its
// moves left it, not where it lands. Hosted, as in the ide, those two are the host's:
// escape leaves its perform mode, and the window is the host's. A key held down comes
// again as pressed, which it passes by, as Turtle-OS turned once a press.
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
    _hold_to_quit = node.param<float>("hold_to_quit");
    if (!(_hold_to_quit >= 0.0f) || std::isinf(_hold_to_quit))
      throw std::runtime_error(
          std::format("hold_to_quit = {} is no number of seconds from 0", _hold_to_quit));
  }

  void cook(VP::Cook &frame) override {
    if (std::exchange(_starting, false) && _alone && _starts_filled)
      fill(frame, true);
    for (const VP::Event &event : frame.input().events()) {
      if (event.kind == VP::Event::Kind::key)
        press(frame, event);
      else if (event.kind == VP::Event::Kind::text)
        type(frame, event.name);
      else if (event.kind == VP::Event::Kind::pointer)
        _pointer = event.at;
      else if (event.kind == VP::Event::Kind::button && event.down)
        act(frame,
            _pointer.x * 2.0f < static_cast<float>(frame.resolution().x)
                ? Action::previous
                : Action::next);
    }
    quit_when_held(frame);
  }

  void press(VP::Cook &frame, const VP::Event &event) {
    const auto key = std::ranges::find(keys, event.name, &Key::name);
    if (key == keys.end())
      return;
    bool &down = _down[static_cast<std::size_t>(key - keys.begin())];
    const bool pressed = event.down && !down;
    down = event.down;
    if (pressed)
      act(frame, key->action);
    else if (!event.down && key->action == Action::quit)
      _quit_from.reset();
  }

  void type(VP::Cook &frame, std::string_view text) {
    const char letter = letter_of(text);
    if (letter == '\0')
      return;
    _letter = _letter == letter ? '\0' : letter;
    frame.commands().send(
        std::format("{}param set caption letter {}",
                    _address,
                    _letter == '\0' ? std::string("none") : std::string(1, _letter)));
  }

  void act(VP::Cook &frame, Action action) {
    if (action == Action::next)
      frame.commands().send(_address + "slides next");
    else if (action == Action::previous)
      frame.commands().send(_address + "slides previous");
    else if (action == Action::reveal)
      frame.commands().send(_address + "caption reveal");
    else if (_alone && action == Action::quit) {
      _quit_from = frame.seconds();
      quit_when_held(frame);
    } else if (_alone && action == Action::fullscreen)
      fill(frame, !_filled);
  }

  // Checked as escape comes down too, so with 0 a press and its letting go in one frame,
  // as a script's lines may come, still quit.
  void quit_when_held(VP::Cook &frame) {
    if (_quit_from && frame.seconds() - *_quit_from >= _hold_to_quit) {
      _quit_from.reset();
      frame.commands().send("quit");
    }
  }

  void fill(VP::Cook &frame, bool on) {
    _filled = on;
    frame.commands().send(on ? "window fullscreen on" : "window fullscreen off");
  }

  std::string _address; // the view a line addresses, as `<name>: `; none alone
  bool _alone = false;  // the view vulpen started with, in a window of its own
  bool _starts_filled = false;
  bool _starting = true;
  bool _filled = false;
  float _hold_to_quit = 0.0f;            // seconds escape is held to quit
  std::optional<double> _quit_from;      // when escape, held still, came down
  glm::vec2 _pointer{};                  // where the last move left the pointer
  char _letter = '\0';                   // the letter it last set to practise; 0 for none
  std::array<bool, keys.size()> _down{}; // each key, as its last event left it
};

} // namespace

VP_OPERATOR(Controls);
