#pragma once

namespace VP_VIEW {

// When slides showed the picture it shows, for the screen draw, which zooms it anew from
// then: the frame's time, as Cook::seconds counts it, so a replay zooms alike.
struct Shown {
  double since = 0.0;
};

} // namespace VP_VIEW
