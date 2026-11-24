#include "Screen.glsl"

layout(location = 0) out vec2 uv;

// The picture stretched over the window, whatever its shape, as Turtle-OS drew it, then
// zoomed about the window's middle: past 1 its edges lie beyond the window's.
void main() {
  const vec2 corner = quad_corner(gl_VertexIndex);
  uv = corner;
  gl_Position = vec4((corner * 2.0 - 1.0) * pass.zoom, 0.0, 1.0);
}
