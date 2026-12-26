// Half the size, dual-filter style (Bjorge, "Bandwidth-efficient rendering", SIGGRAPH 2015): the
// centre and four diagonal bilinear taps, half a source texel out (times the spread).
QVR_BLOCK
{
	vec4 Params; // spread, 0, 1 / source width, 1 / source height (its texture's)
	vec4 Drawn;  // the source's drawn part's texels' centres, in its uv (lo xy, hi xy)
	QVR_TEX Source_;
};
#define Source QVR_ARRAY(Source_)
layout(location = 0) out vec4 Out;
vec3 Tap(vec2 uv) { return texture(Source, vec3(clamp(uv, Drawn.xy, Drawn.zw), QVR_VIEW)).rgb; } // (the drawn part's edge, as clamp-to-edge)
void main()
{
    vec2 uv = (QVR_FRAGCOORD.xy * 2.0) * Params.zw;
    vec2 o = Params.zw * Params.x;
    vec3 c = Tap(uv) * 4.0;
    c += Tap(uv + vec2(-o.x, -o.y)) + Tap(uv + vec2(o.x, -o.y)) + Tap(uv + vec2(-o.x, o.y)) + Tap(uv + vec2(o.x, o.y));
    Out = vec4(clamp(c * 0.125, 0.0, 1e4), 1.0);
}
