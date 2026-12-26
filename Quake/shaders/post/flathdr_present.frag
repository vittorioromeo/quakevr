// The float target into the bridge's scRGB image, its rows top-down (Map.w 1: flipped). Kept equal to scRgb() below.
// The SDR resolve's curve (its knee, the white point) with its top at the peak instead of 1 (Map.y: in Quake's gamma-
// encoded units), on the brightest channel with the hue kept; optionally whiter towards the peak (Curve.y,
// vr_flat_hdr_whiten: 0); then decoded to linear light (Curve.x) at paper white.
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform vec4 Map;   // paper white / 80, the top (sceneTop), -, 1: flip
layout(location = 1) uniform vec4 Curve; // decode gamma, whiten, knee, white point
layout(location = 0) out vec4 Out;
#include "common/tone.glsl"

void main()
{
    ivec2 size = textureSize(Src, 0);
    ivec2 p = ivec2(gl_FragCoord.xy);
    if (Map.w > 0.0)
        p.y = size.y - 1 - p.y;
    p = clamp(p, ivec2(0), size - 1);
    vec3 c = QvrTonemapTo(max(texelFetch(Src, p, 0).rgb, 0.0), Curve.zw, Map.y);
    if (Curve.y > 0.0)
    {
        float m = max(c.r, max(c.g, c.b));
        c = mix(c, vec3(m), Curve.y * clamp((m - 1.0) / max(Map.y - 1.0, 1e-3), 0.0, 1.0));
    }
    Out = vec4(pow(c, vec3(Curve.x)) * Map.x, 1.0);
}
