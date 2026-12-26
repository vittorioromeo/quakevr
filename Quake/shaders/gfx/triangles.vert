#ifndef RETRO
#define RETRO 0
#endif
layout(location = 0) uniform mat4 MVP;
#include "gfx/flatfov.glsl"

layout(location = 0) in vec3 Pos;
layout(location = 1) in vec2 UV;
layout(location = 2) in vec4 Color;
layout(location = 3) in float Soft;
out vec2 uv;
out vec4 color;
out float soft;
out float viewDepth;
out vec3 worldPos; // (RETRO: in the scene, MVP the scene's)
void main()
{
    uv = UV;
    color = Color;
    soft = Soft;
    worldPos = Pos;
    gl_Position = MVP * vec4(FlatFovDrawn(Pos), 1.0);
    viewDepth = gl_Position.w; // the distance along the view (a perspective projection's w)
}
