// The pass block both of the screen's shaders include, so the loader finds the same block
// in each.
#include "baseclasses/GpuLayout.glsl"

layout(set = 1, binding = 0) uniform Pass {
  Texture picture; // a connection: the picture slides shows; nothing before the first
  float zoom;      // from its C++: the picture's size, 1 the window's
} pass;
