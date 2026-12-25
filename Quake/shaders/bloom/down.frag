// Half the size, dual-filter style (Bjorge, "Bandwidth-efficient rendering", SIGGRAPH 2015): the
// centre and four diagonal bilinear taps, half a source texel out (times the spread).
layout(binding = 0) uniform sampler2D Source;
layout(location = 0) uniform vec4 Params; // spread, 0, 1 / source width, 1 / source height (its texture's)
layout(location = 1) uniform vec4 Drawn;  // the source's drawn part's texels' centres, in its uv (lo xy, hi xy)
layout(location = 0) out vec4 Out;
vec3 Tap(vec2 uv) { return texture(Source, clamp(uv, Drawn.xy, Drawn.zw)).rgb; } // (the drawn part's edge, as clamp-to-edge)
void main()
{
    vec2 uv = (gl_FragCoord.xy * 2.0) * Params.zw;
    vec2 o = Params.zw * Params.x;
    vec3 c = Tap(uv) * 4.0;
    c += Tap(uv + vec2(-o.x, -o.y)) + Tap(uv + vec2(o.x, -o.y)) + Tap(uv + vec2(-o.x, o.y)) + Tap(uv + vec2(o.x, o.y));
    Out = vec4(clamp(c * 0.125, 0.0, 1e4), 1.0);
}
