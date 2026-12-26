// The result into the scene, sharpened (vr_taa_sharpen): an unsharp mask of the cross, limited to its range (no halos).
layout(binding = 0) uniform sampler2D Src;
layout(location = 0) uniform float Sharpen;
layout(location = 1) uniform vec2 Last; // the view's last pixel (Src can be larger: dynamic resolution's ceiling)
out vec4 result;
void main()
{
    ivec2 p = ivec2(gl_FragCoord.xy);
    ivec2 last = ivec2(Last);
    vec4 c = texelFetch(Src, p, 0);
    result = c;
    if (Sharpen > 0.0)
    {
        vec3 n = texelFetch(Src, min(p + ivec2(0, 1), last), 0).rgb, s = texelFetch(Src, max(p - ivec2(0, 1), ivec2(0)), 0).rgb;
        vec3 e = texelFetch(Src, min(p + ivec2(1, 0), last), 0).rgb, w = texelFetch(Src, max(p - ivec2(1, 0), ivec2(0)), 0).rgb;
        vec3 lo = min(c.rgb, min(min(n, s), min(e, w))), hi = max(c.rgb, max(max(n, s), max(e, w)));
        result.rgb = clamp(c.rgb + (4.0 * c.rgb - n - s - e - w) * (0.25 * Sharpen), lo, hi);
    }
}
