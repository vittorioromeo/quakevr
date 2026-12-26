#include "gfx/shade_block.glsl"
#include "gfx/flatfov.glsl"

layout(location = 0) in vec3 Pos;
layout(location = 1) in vec2 UV;
layout(location = 2) in vec4 Color;
layout(location = 3) in float Soft;
layout(location = 0) out vec2 uv;
layout(location = 1) out vec4 color;
layout(location = 2) out float soft;
layout(location = 3) out float viewDepth;
layout(location = 4) out vec3 worldPos; // (RETRO: in the scene, MVP the scene's)
void main()
{
    uv = UV;
    color = Color;
    soft = Soft;
    worldPos = Pos;
    gl_Position = MVP * vec4(FlatFovDrawn(Pos), 1.0);
    viewDepth = gl_Position.w; // the distance along the view (a perspective projection's w)
}
