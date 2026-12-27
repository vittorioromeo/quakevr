// the retro textures' reads (sampler form from common/texture_form.glsl)
vec4 RetroTap(QVR_S tex, vec2 cell, float lod, bool quant)
{
	vec4 c = textureLod(QVR_T(tex), QVR_UV((cell + 0.5) / RetroGrid), lod);
	if (quant)
		c.rgb = RetroQuant(c.rgb, cell);
	return c;
}
// The blocks: each its colour (the mip level of its size at its centre), the edges blended over P0.y pixels
// (anti-aliased nearest: one read inside a block, two or four on its edges)
vec4 RetroBlocks(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, bool quant)
{
	vec2 p = uv * RetroGrid - 0.5; // in blocks, from the first's centre
	vec2 i = floor(p), f = p - i;
	vec2 w = (abs(duvdx) + abs(duvdy)) * RetroGrid * RetroP0.y;
	f = clamp((f - 0.5) / max(w, vec2(1e-4)) + 0.5, 0.0, 1.0);
	vec2 size = vec2(textureSize(QVR_T(tex), 0).xy);
	vec2 tb = size / RetroGrid, ex = duvdx * size, ey = duvdy * size;
	float lod = max(RetroP2.x > 0.0 ? log2(max(max(tb.x, tb.y), 1.0)) : 0.0, 0.5 * log2(max(max(dot(ex, ex), dot(ey, ey)), 1.0)));
	bvec2 edge = bvec2(f.x > 0.0 && f.x < 1.0, f.y > 0.0 && f.y < 1.0);
	vec2 c = i + vec2(edge.x ? 0.0 : f.x, edge.y ? 0.0 : f.y);
	vec4 r = RetroTap(tex, c, lod, quant);
	if (edge.x)
		r = mix(r, RetroTap(tex, c + vec2(1.0, 0.0), lod, quant), f.x);
	if (edge.y)
	{
		vec4 r2 = RetroTap(tex, c + vec2(0.0, 1.0), lod, quant);
		if (edge.x)
			r2 = mix(r2, RetroTap(tex, c + vec2(1.0, 1.0), lod, quant), f.x);
		r = mix(r, r2, f.y);
	}
	return r;
}
vec4 RetroSmooth(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, bool quant)
{
	vec2 size = vec2(textureSize(QVR_T(tex), 0).xy), ex = duvdx * size, ey = duvdy * size;
	vec4 c = RetroLodReads ? textureLod(QVR_T(tex), QVR_UV(uv), 0.5 * log2(max(max(dot(ex, ex), dot(ey, ey)), 1e-8))) : textureGrad(QVR_T(tex), QVR_UV(uv), duvdx, duvdy);
	if (quant)
		c.rgb = RetroQuant(c.rgb, floor(uv * RetroGrid));
	return c;
}
// A colour texture through the pixel's set (Retro > 0): blocks, faded to plain mipmapping far off
vec4 RetroSample(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, bool quant)
{
	if (RetroP0.w <= 0.0 || RetroFar >= 1.0)
		return RetroSmooth(tex, uv, duvdx, duvdy, quant);
	vec4 c = RetroBlocks(tex, uv, duvdx, duvdy, quant);
	return RetroFar > 0.0 ? mix(c, RetroSmooth(tex, uv, duvdx, duvdy, quant), RetroFar) : c;
}
// A bump or specular map: smooth, or blended towards the blocks by P1.w (textureGrad as before with no set). k is
// 0..1 (P1.w and RetroFar are): only the smooth read at 0, only the blocks at 1 (no read whose weight is 0)
vec4 RetroAux(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy)
{
	float k = Retro > 0 && RetroP0.w > 0.0 ? RetroP1.w * (1.0 - RetroFar) : 0.0;
	if (k <= 0.0)
		return textureGrad(QVR_T(tex), QVR_UV(uv), duvdx, duvdy);
	vec4 b = RetroBlocks(tex, uv, duvdx, duvdy, false);
	return k >= 1.0 ? b : mix(textureGrad(QVR_T(tex), QVR_UV(uv), duvdx, duvdy), b, k);
}
