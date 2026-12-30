#include "common/stereo_views.glsl"
#include "post/bttrails_block.glsl"
QVR_VIEW_IMAGE(QVR_VI_DISTANCES) sampler2DArray Distances; // how far the opaque scene is along the view (half size)
layout(location = 0) in vec4 ClipPos;
layout(location = 1) in vec4 SideClip;
layout(location = 2) in vec3 Data;
layout(location = 0) out vec4 Out;

float SceneDistance(vec2 p) // along the view
{
    ivec2 last = min(textureSize(Distances, 0).xy, ivec2((Viewport.xy + Viewport.zw + 1.0) * 0.5)) - 1; // (the scene's part)
    return texelFetch(Distances, ivec3(clamp(ivec2(p * 0.5), ivec2(0), last), QVR_VIEW), 0).r;
}

void main()
{
    float a = clamp(ClipPos.w, -1.0, 1.0);
    float edge = 1.0 - a * a;
    float f = Data.x * edge * edge;
    if (f < 0.003)
        discard;
    // A glass rod: what is behind it seen drawn in towards its core; ripples run along it (anchored in the world).
    float o = Data.y, t = Eye.w, s = Data.z;
    float ripple = 0.6 * sin(o * 0.19 + s - t * 6.5) + 0.35 * sin(o * 0.43 - 1.7 * s + t * 3.9 + a * 2.5);
    float across = -1.1 * a + ripple * edge;
    vec3 moved = ClipPos.xyz + SideClip.xyz * (across * SideClip.w * Params.x * Data.x);
    vec2 shift = (moved.xy / moved.z - ClipPos.xy / ClipPos.z) * 0.5 * Viewport.zw;
    if (Params.y > 0.0 && SceneDistance(QVR_FRAGCOORD.xy + shift) < 1.0 / QVR_FRAGCOORD.w - 4.0)
        shift = vec2(0.0); // not what is in front of the trail (a hand, a gun, a monster): its colours would smear
    vec2 p = clamp(QVR_FRAGCOORD.xy - Viewport.xy + shift, CopyRect.xy + 0.5, CopyRect.zw - 0.5);
    Out = vec4(textureLod(Scene, vec3(p / CopySize, QVR_VIEW), 0.0).rgb, clamp(f * 4.0, 0.0, 1.0)); // (the copy: one level)
}
