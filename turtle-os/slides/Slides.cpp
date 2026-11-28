#include "contracts/Shown.h"
#include "runtime/Operator.h"
#include "shared/Picture.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <charconv>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <format>
#include <map>
#include <random>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <utility>
#include <vector>

namespace {

// Where a topic keeps its pictures, as Turtle-OS has always looked for them.
constexpr std::string_view images_folder = "images";
// The endings of the files shared/Picture.h decodes, as Vulpen builds stb_image.
constexpr std::array<std::string_view, 6> endings{
    ".png", ".jpg", ".jpeg", ".bmp", ".tga", ".gif"};
constexpr std::string_view random_seed = "random";
// Folders deeper than this are passed by, so a link that loops back ends the walk.
constexpr int deepest = 32;
// Beside a topic's images/ folder, its name: a line a language, its code, a tab, the name.
constexpr std::string_view names_file = "name.txt";

bool is_picture(std::string_view name) {
  const auto lower = [](char one, char other) {
    return std::tolower(static_cast<unsigned char>(one)) == other;
  };
  return std::ranges::any_of(endings, [&](std::string_view ending) {
    return name.size() > ending.size() &&
           std::ranges::equal(name.substr(name.size() - ending.size()), ending, lower);
  });
}

// Every picture in a folder named images under folder, at any depth, and in folder when
// it is one, so a single topic's images/ shows too. The file port lists names sorted, so
// a seed shuffles them alike on every system. A folder it cannot list, as one its owner
// keeps closed, it passes by, as it does a hidden one, as an editor's swap file.
void find(VP::FilePort &files,
          const std::filesystem::path &folder,
          int depth,
          std::vector<std::string> &found) {
  std::vector<std::string> names;
  try {
    names = files.list(folder.string());
  } catch (const std::runtime_error &) {
    return;
  }
  const bool holds = folder.filename().string() == images_folder;
  for (const std::string &name : names) {
    if (name.starts_with('.'))
      continue;
    if (name.ends_with('/')) {
      if (depth < deepest)
        find(files, folder / name.substr(0, name.size() - 1), depth + 1, found);
    } else if (holds && is_picture(name)) {
      found.push_back((folder / name).string());
    }
  }
}

// Fisher and Yates' shuffle on mt19937, whose numbers the standard fixes, where
// std::shuffle's draws differ from library to library, so a seed orders alike on every
// system (C01).
void shuffle(std::vector<std::string> &pictures, std::uint32_t seed) {
  std::mt19937 draws(seed);
  for (std::size_t left = pictures.size(); left > 1; --left)
    std::swap(pictures[left - 1], pictures[draws() % left]);
}

// The seed param's: a whole number, or for random a new one each run, as Turtle-OS
// shuffled its pictures anew each time it started.
std::uint32_t seed_of(std::string_view text) {
  if (text == random_seed)
    return std::random_device{}();
  std::uint32_t seed = 0;
  const auto [end, error] = std::from_chars(text.data(), text.data() + text.size(), seed);
  if (error != std::errc{} || end != text.data() + text.size())
    throw std::runtime_error(
        std::format("seed = {} is neither {} nor a whole number", text, random_seed));
  return seed;
}

// A topic's name in a language, from its name.txt; empty when it has no such line or no
// file, as a topic shows its pictures without a name.
std::string name_in(VP::FilePort &files,
                    const std::filesystem::path &topic,
                    std::string_view language) {
  std::string text;
  try {
    text = files.read((topic / names_file).string());
  } catch (const std::runtime_error &) {
    return {};
  }
  for (std::string_view rest = text; !rest.empty();) {
    const std::size_t end = std::min(rest.find('\n'), rest.size());
    std::string_view line = rest.substr(0, end);
    rest.remove_prefix(std::min(end + 1, rest.size()));
    if (line.ends_with('\r'))
      line.remove_suffix(1);
    const std::size_t tab = line.find('\t');
    if (tab != std::string_view::npos && line.substr(0, tab) == language)
      return std::string(line.substr(tab + 1));
  }
  return {};
}

// The slideshow's model: the pictures under its folder param's folder, which counts from
// the view's folder (RP02), in the order its seed shuffles them, and the one shown, which
// its next and previous commands turn, as the right and left keys send them. It decodes
// the picture shown into its picture itself, and hands the screen draw the frame it came,
// which zooms it from then, with its topic's name in the language param's. So no line
// carries a picture's path, as a picture part's file param would: a `slides next` a person
// types rewrites no manifest, and a path with blanks, which no line's word holds, shows
// too.
class Slides final : public VP::Operator {
  void bind(VP::Bind &node) override {
    _picture = node.texture<glm::u8vec4>("picture");
    _shown = &node.output<VP_VIEW::Shown>("shown");
    // The node sits at the view's top, so its folder's parent is the view's.
    std::filesystem::path folder = (std::filesystem::path(node.folder()).parent_path() /
                                    node.param<std::string>("folder"))
                                       .lexically_normal();
    if (!folder.has_filename())
      folder = folder.parent_path();
    const std::string seed = node.param<std::string>("seed");
    // A line setting any node's param binds every node again: only another folder or
    // seed lists anew, so the order and the picture shown stay.
    if (folder != _folder || seed != _seed_param) {
      _seed = seed_of(seed);
      _folder = std::move(folder);
      _seed_param = seed;
      _listed = false;
    }
    // Another language names the pictures anew, and shows the one shown still.
    if (std::string language = node.param<std::string>("language"); language != _language) {
      _language = std::move(language);
      _named = false;
    }
    const std::string name = node.name();
    const std::string own = name.substr(name.rfind('.') + 1);
    _next = node.command(std::format("{} next", own),
                         "shows the next picture, after the last the first, as the "
                         "right key does");
    _previous = node.command(std::format("{} previous", own),
                             "shows the picture before, before the first the last, as "
                             "the left key does");
  }

  void cook(VP::Cook &frame) override {
    if (!_listed)
      list(frame.files());
    if (!_named)
      read_names(frame);
    if (std::exchange(_unsaid, false))
      say(frame);
    if (std::exchange(_turned, false) && !_pictures.empty())
      show(frame);
  }

  // A line setting the folder or the seed and one turning may come in the same frame,
  // as a script's or a replay's do, so a turn lists the pictures first when no cook has
  // since, and turns as it would have after one (V08).
  void command(VP::Call &call) override {
    if (!_listed)
      list(call.files());
    const std::size_t count = _pictures.size();
    if (count == 0)
      throw std::runtime_error(
          std::format("no pictures to turn: none in {}", _folder.string()));
    _at = call.is(_next) ? (_at + 1) % count : (_at + count - 1) % count;
    _turned = true;
    call.reply(std::format("shows {} of {}: {}", _at + 1, count, _pictures[_at]));
  }

  // The first of them shows at the next cook, which says what it found.
  void list(VP::FilePort &files) {
    _listed = true;
    _unsaid = true;
    _turned = true;
    _at = 0;
    _named = false;
    _pictures.clear();
    find(files, _folder, 0, _pictures);
    shuffle(_pictures, _seed);
  }

  // Each picture's topic's name, from the name.txt beside its images/ folder, read once a
  // topic; the log counts the topics with none in the language, which show no name.
  void read_names(VP::Cook &frame) {
    _named = true;
    std::map<std::filesystem::path, std::string> topics;
    std::size_t nameless = 0;
    _names.clear();
    for (const std::string &picture : _pictures) {
      const auto [at, first] =
          topics.try_emplace(std::filesystem::path(picture).parent_path().parent_path());
      if (first) {
        at->second = name_in(frame.files(), at->first, _language);
        nameless += at->second.empty() ? 1 : 0;
      }
      _names.push_back(at->second);
    }
    if (nameless != 0)
      frame.log(VP::Level::warn,
                std::format("{} of {} topics have no {} name in their {}",
                            nameless,
                            topics.size(),
                            _language,
                            names_file));
    if (!_pictures.empty())
      _shown->name = _names[_at];
  }

  void say(VP::Cook &frame) const {
    if (_pictures.empty())
      frame.log(VP::Level::warn,
                std::format("no pictures in {}: they go in folders named {}/ in it; "
                            "its folder param names another",
                            _folder.string(),
                            images_folder));
    else
      frame.log(VP::Level::info,
                std::format("{} picture{} in {}, shuffled by seed {}",
                            _pictures.size(),
                            _pictures.size() == 1 ? "" : "s",
                            _folder.string(),
                            _seed));
  }

  // A file it cannot read or decode is named in the log, and the picture keeps what it
  // held, as Turtle-OS kept showing the one before.
  void show(VP::Cook &frame) {
    const std::string &file = _pictures[_at];
    try {
      const Pixels pixels = decoded(frame.files().read(file), file);
      frame.upload(_picture, pixels.rgba, pixels.size);
      _shown->since = frame.seconds();
      _shown->name = _names[_at];
    } catch (const std::runtime_error &failure) {
      frame.log(VP::Level::error, failure.what());
    }
  }

  VP::Texture<glm::u8vec4> _picture;
  VP_VIEW::Shown *_shown = nullptr;
  VP::Command _next;
  VP::Command _previous;
  std::filesystem::path _folder;      // the folder param's, absolute
  std::string _seed_param;            // as the seed param gives it
  std::uint32_t _seed = 0;            // what shuffles them: the number, or random's draw
  std::string _language;              // the code of the names' language, as EN
  std::vector<std::string> _pictures; // absolute, in the order shown
  std::vector<std::string> _names;    // each picture's topic's, in the same order
  std::size_t _at = 0;                // the one shown
  bool _listed = false;               // since the folder or the seed last changed
  bool _named = false;                // since listed, or the language last changed
  bool _unsaid = false;               // listed, and the log not yet told what it found
  bool _turned = false;               // listed or turned since the last cook
};

} // namespace

VP_OPERATOR(Slides);
