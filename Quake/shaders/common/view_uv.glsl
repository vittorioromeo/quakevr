// `map` (stereo::viewUvMap): the drawn part over the texture (xy) and half a texel (zw), in its uv. A whole texture's
// is exactly 1 1 (made on the CPU): its uv is then left as it is, the texture's clamp-to-edge doing the rest as before
// (a coordinate clamped to the edge texel's centre is the same texel, but the filter's rounding may differ by a bit).
vec2 QvrViewUV(vec2 uv, vec4 map)
{
	return all(equal(map.xy, vec2(1.0))) ? uv : clamp(uv * map.xy, map.zw, map.xy - map.zw);
}
