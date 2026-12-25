// Twice the size, progressively (Jimenez, "Next generation post processing in Call of Duty: Advanced
// Warfare", SIGGRAPH 2014): the smaller level spread by a 3 x 3 tent of bilinear taps, plus this
// level's own down level by its weight. The last one (to a quarter) also takes the strength, less
// the more of the view glows (vr_bloom_adapt: the mean texel), so a brightly lit map is not washed
// out while lamps in dark rooms keep their glow.
layout(binding = 0) uniform sampler2D Smaller;
layout(binding = 1) uniform sampler2D Own;
layout(binding = 2) uniform sampler2D Mean;
layout(location = 0) uniform vec4 Params; // spread, own weight, 1 / smaller width, 1 / smaller height
layout(location = 1) uniform vec3 Extra;  // the smaller level's weight, strength (0: not the last), adapt
layout(location = 2) uniform float Soft;  // the last level: the side weight of a [Soft, 1 - 2 Soft, Soft] blur
layout(location = 3) uniform vec2 SmallerScale; // Own's uv to Smaller's (their drawn parts over their textures: 1 1 when whole)
layout(location = 4) uniform vec4 SmallerDrawn; // Smaller's drawn part's texels' centres, in its uv (lo xy, hi xy)
layout(location = 5) uniform vec4 OwnDrawn;     // ... Own's
layout(location = 0) out vec4 Out;
vec3 TapSmaller(vec2 uv) { return texture(Smaller, clamp(uv, SmallerDrawn.xy, SmallerDrawn.zw)).rgb; }
vec3 TapOwn(vec2 uv) { return texture(Own, clamp(uv, OwnDrawn.xy, OwnDrawn.zw)).rgb; }
void main()
{
    vec2 invOwn = 1.0 / vec2(textureSize(Own, 0));
    vec2 uv = gl_FragCoord.xy * invOwn;
    vec2 su = uv * SmallerScale;
    vec2 o = Params.zw * Params.x;
    if(Soft > 0.0) // the tent wider by the blur's variance (2 Soft own texels squared; the tent's: 2 spread squared)
        o *= sqrt(1.0 + Soft / (Params.x * Params.x));
    vec3 c = TapSmaller(su) * 4.0;
    c += (TapSmaller(su + vec2(-o.x, 0.0)) + TapSmaller(su + vec2(o.x, 0.0)) + TapSmaller(su + vec2(0.0, -o.y)) +
          TapSmaller(su + vec2(0.0, o.y))) * 2.0;
    c += TapSmaller(su + vec2(-o.x, -o.y)) + TapSmaller(su + vec2(o.x, -o.y)) + TapSmaller(su + vec2(-o.x, o.y)) +
         TapSmaller(su + vec2(o.x, o.y));
    vec3 own;
    if(Soft > 0.0) // four bilinear taps 2 Soft texels out: the blur, in both directions
    {
        vec2 t = (2.0 * Soft) * invOwn;
        own = (TapOwn(uv + vec2(-t.x, -t.y)) + TapOwn(uv + vec2(t.x, -t.y)) + TapOwn(uv + vec2(-t.x, t.y)) +
               TapOwn(uv + vec2(t.x, t.y))) * 0.25;
    }
    else
    {
        own = texelFetch(Own, ivec2(gl_FragCoord.xy), 0).rgb;
    }
    c = c * (Extra.x / 16.0) + own * Params.y;
    if(Extra.y > 0.0)
    {
        c *= Extra.y / (1.0 + Extra.z * texelFetch(Mean, ivec2(0), 0).r);
    }
    Out = vec4(clamp(c, 0.0, 1e4), 1.0);
}
