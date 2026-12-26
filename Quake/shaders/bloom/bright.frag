// Down to a quarter: 16 texels by four bilinear taps, keeping what is over the threshold. The scene
// is low dynamic range (a lamp is 1, not 10; with vr_tonemap up to 8, taken as at most 2 here), so
// the response rises steeply towards white: lamps and glowing panels glow, merely bright walls
// hardly. White and pale light glows by vr_bloom_white, coloured light (red buttons, blue panels) by
// vr_bloom_color, blended by how saturated it is.
QVR_BLOCK
{
	vec4 Params; // threshold, 0, 1 / scene width, 1 / scene height
	vec2 Weights; // white, coloured
	QVR_TEX Scene_;
};
#define Scene QVR_ARRAY(Scene_)
layout(location = 0) out vec4 Out;
void main()
{
    vec2 uv = (QVR_FRAGCOORD.xy * 4.0) * Params.zw;
    vec2 t = Params.zw;
    vec3 c = max(max(texture(Scene, vec3(uv + vec2(-t.x, -t.y), QVR_VIEW)).rgb, texture(Scene, vec3(uv + vec2(t.x, -t.y), QVR_VIEW)).rgb),
                 max(texture(Scene, vec3(uv + vec2(-t.x, t.y), QVR_VIEW)).rgb, texture(Scene, vec3(uv + vec2(t.x, t.y), QVR_VIEW)).rgb));
    // An Inf texel (the float scene overflowed: RGBA16F or R11F_G11F_B10F, many additive lights on one spot) made finite
    // first: below, Inf * (2 / Inf) and Inf / Inf are NaN, which no clamp is defined to remove (GLSL). 65504: half's largest.
    c = min(c, vec3(65504.0));
    float bright = max(c.r, max(c.g, c.b));
    c *= min(bright, 2.0) / max(bright, 1e-3); // the float scene (vr_tonemap) glows by at most 2: no flicker from specks
    bright = min(bright, 2.0);
    float x = clamp((bright - Params.x) / max(1.0 - Params.x, 1e-3), 0.0, 1.0);
    float saturation = (bright - min(c.r, min(c.g, c.b))) / max(bright, 1e-3);
    float weight = mix(Weights.x, Weights.y, smoothstep(0.15, 0.6, saturation));
    Out = vec4(clamp(c * (x * x * 4.0 * weight), 0.0, 1e4), 1.0); // no Inf spreads down the chain
}
