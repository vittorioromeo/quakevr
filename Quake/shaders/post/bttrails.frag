layout(binding = 6) uniform sampler2D Scene;     // the copy (vr_haze.cpp copyScene)
layout(binding = 8) uniform sampler2D Distances; // how far the opaque scene is along the view (half size)
layout(location = 0) uniform mat4 ViewProj;
layout(location = 1) uniform vec4 Eye;       // xyz, w the trails' clock (real seconds)
layout(location = 2) uniform vec4 Params;    // x strength, y the scene's distances (1) or none (0)
layout(location = 5) uniform vec4 Viewport;  // the scene's, in the framebuffer's pixels
layout(location = 6) uniform vec4 CopyRect;  // the part copied, in the viewport's pixels (x0, y0, x1, y1)
layout(location = 7) uniform vec2 CopySize;  // the copy's size, in the viewport's pixels (vr_haze.cpp copyScene)
layout(location = 0) in vec4 WorldPos;
layout(location = 1) in vec4 Side;
layout(location = 2) in vec4 Data;
layout(location = 0) out vec4 Out;

float SceneDistance(vec2 p) // along the view
{
    ivec2 last = min(textureSize(Distances, 0), ivec2((Viewport.xy + Viewport.zw + 1.0) * 0.5)) - 1; // (the scene's part)
    return texelFetch(Distances, clamp(ivec2(p * 0.5), ivec2(0), last), 0).r;
}

void main()
{
    float a = clamp(WorldPos.w, -1.0, 1.0);
    float edge = 1.0 - a * a;
    float f = Data.x * edge * edge;
    if (f < 0.003)
        discard;
    // A glass rod: what is behind it seen drawn in towards its core; ripples run along it (anchored in the world).
    float o = Data.y, t = Eye.w, s = Data.z;
    float ripple = 0.6 * sin(o * 0.19 + s - t * 6.5) + 0.35 * sin(o * 0.43 - 1.7 * s + t * 3.9 + a * 2.5);
    float across = -1.1 * a + ripple * edge;
    vec3 q = WorldPos.xyz;
    vec3 w = Side.xyz * (across * Side.w * Params.x * Data.x);
    vec4 c0 = ViewProj * vec4(q, 1.0), c1 = ViewProj * vec4(q + w, 1.0);
    vec2 shift = (c1.xy / c1.w - c0.xy / c0.w) * 0.5 * Viewport.zw;
    if (Params.y > 0.0 && SceneDistance(gl_FragCoord.xy + shift) < 1.0 / gl_FragCoord.w - 4.0)
        shift = vec2(0.0); // not what is in front of the trail (a hand, a gun, a monster): its colours would smear
    vec2 p = clamp(gl_FragCoord.xy - Viewport.xy + shift, CopyRect.xy + 0.5, CopyRect.zw - 0.5);
    Out = vec4(textureLod(Scene, p / CopySize, 0.0).rgb, clamp(f * 4.0, 0.0, 1.0)); // (the copy: one level)
}
