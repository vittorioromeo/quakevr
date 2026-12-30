#include "gfx/shade_block.glsl"
#include "gfx/flatfov.glsl"
#if BEZEL
#include "gfx/placed.glsl"
#endif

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
#if BEZEL
    // The paint is lit in world space. Only the back has no highlight cap.
    vec3 p = Placed(Model, Pos);
    vec3 n = normalize(mat3(Model) * vec3(UV, Soft));
    const vec3 key = vec3(0.2873, 0.1916, 0.9385);
    vec3 lit = Light * (0.74 + 0.22 * max(0.0, dot(n, key)) + 0.08 * max(0.0, n.z));
    vec3 paint = Color.rgb * lit;
    color = vec4(Color.a > 0.0 ? min(paint, vec3(1.0)) : paint, 1.0);
    worldPos = p;
    uv = vec2(0.0);
    soft = 0.0;
#else
    uv = UV;
    color = Color;
    soft = Soft;
    worldPos = Pos;
#endif
    gl_Position = MVP * vec4(FlatFovDrawn(worldPos), 1.0);
    viewDepth = gl_Position.w; // the distance along the view (a perspective projection's w)
}
