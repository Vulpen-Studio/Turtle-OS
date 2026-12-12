#include "Screen.glsl"

layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 color;

// The picture keeps its own shape and covers the window: the side it has to spare past
// the window's shape is cut evenly at both ends, so it neither stretches, as Turtle-OS
// drew it, nor leaves a border. image_size reads a size where textures[] holds it, so it
// reads the picture's too; before the first it is zero, and the picture samples as
// nothing.
void main() {
  const vec2 window = vec2(frame.resolution);
  const vec2 picture = vec2(image_size(Image(pass.picture.index)));
  const vec2 shown = min(window * picture.yx / (window.yx * picture), vec2(1.0));
  color = sample_linear(pass.picture, 0.5 + (uv - 0.5) * shown);
}
