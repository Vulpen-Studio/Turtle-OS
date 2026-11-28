#pragma once

#include <string>

namespace VP_VIEW {

// The picture slides shows, for the screen draw and the caption. since: when slides showed
// it, the frame's time as Cook::seconds counts it, so a replay zooms alike. name: its
// topic's name in the language slides is set to, empty when the topic has none.
struct Shown {
  double since = 0.0;
  std::string name;
};

} // namespace VP_VIEW
