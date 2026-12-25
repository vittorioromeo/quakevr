// The settings of a set (3 vec4s), as RetroSets holds them:
// P0: x block size (> 0), y edge softness (pixels; 0 hard), z the blocks a pixel spans where it is plain mipmapping
// again (it starts fading at half that), w 1 snapping (0: the texture as it was, only the palette and dither)
// P1: x palette strength (0..1), y dither strength, z dither cell (blocks), w bumps (0 smooth, 1 the blocks')
// P2: x 1 block colour = the average under it (its mip level; 0 the texel at its centre), y 1 block size in world
// units (0: in the texture's own texels), z how much of the detail textures' grain stays (vr_detail), w 1: off (a
// part of your body whose category is off: one draw, a set a part)
// RetroBegin picks the pixel's set (Retro, 0 none) and its grid; RetroSample reads a texture through it (colour,
// palette with quant), RetroAux a bump or specular map (blended by P1.w). Derivatives come from the caller (taken
// before any discard): only textureLod and textureGrad here.
layout(std140, binding=3) uniform RetroUBO
{
	vec4	RetroInfo; // x 1: on (vr_retro); y 1: the palette's table is there
	uvec4	RetroPal[64]; // Quake's palette, RGB8 packed, four to a uvec4
	vec4	RetroSets[192]; // QVR_RETRO_MAX_SETS sets of 3 (vr_retro.h)
};
layout(binding=QVR_RETRO_LUT) uniform usampler3D RetroLUT;
int Retro = 0; // the pixel's set (0: none)
vec4 RetroP0 = vec4(0.0), RetroP1 = vec4(0.0), RetroP2 = vec4(0.0);
vec2 RetroGrid = vec2(1.0); // blocks across the texture (s, t)
float RetroFar = 1.0; // 0: blocks; 1: plain mipmapping (blocks under a pixel)
bool RetroLodReads = false; // plain mipmapping by textureLod, its level from the derivatives (the decals' loop: a
// textureGrad there, in llvmpipe, put faint lines along rows of pixel quads)

float RetroBayer2(vec2 a) { a = floor(a); return fract(dot(a, vec2(0.5, a.y * 0.75))); }
float RetroBayer4(vec2 a) { return RetroBayer2(0.5 * a) * 0.25 + RetroBayer2(a); } // 0 to 15/16, a 4 x 4 cell's

// set: the set's number; lq: the texture's own size in Quake texels; n: the surface's unit normal (world units only)
void RetroBegin(float set, vec2 lq, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n)
{
	int s = int(set + 0.5);
	if (s <= 0 || s >= 64 || RetroInfo.x <= 0.0 || lq.x <= 0.0 || lq.y <= 0.0)
		return;
	if (RetroSets[s * 3 + 2].w > 0.5) // off (a body part's set: vr_retro.cpp setRun)
		return;
	RetroP0 = RetroSets[s * 3];
	RetroP1 = RetroSets[s * 3 + 1];
	RetroP2 = RetroSets[s * 3 + 2];
	float block = max(RetroP0.x, 0.01);
	RetroGrid = lq / block;
	if (RetroP2.y > 0.0) // world units: the texels a unit here (the texture's scale on the face), in eighths of an
	{ // octave so that the grid is the same at every pixel of a face
		float det = dot(n, cross(dpdx, dpdy));
		if (abs(det) > 1e-12)
		{
			vec3 dp2perp = cross(dpdy, n), dp1perp = cross(n, dpdx);
			float invDet = 1.0 / det;
			vec3 gs = (dp2perp * duvdx.x + dp1perp * duvdy.x) * invDet;
			vec3 gt = (dp2perp * duvdx.y + dp1perp * duvdy.y) * invDet;
			vec2 tpu = max(vec2(length(gs), length(gt)) * lq, vec2(1e-4));
			tpu = exp2(floor(log2(tpu) * 8.0 + 0.5) * 0.125);
			RetroGrid = lq / (block * tpu);
		}
	}
	vec2 w = (abs(duvdx) + abs(duvdy)) * RetroGrid; // the blocks a pixel spans
	float fade = RetroP0.z; // below 0: never (Smooth Beyond: Never: the blocks at every distance)
	RetroFar = fade > 0.0 ? smoothstep(0.5 * fade, fade, sqrt(w.x * w.y)) : 0.0;
	Retro = s;
}

// c pulled to the palette (by P1.x), dithered first by the 4 x 4 pattern of the blocks (cell: a block's index)
vec3 RetroQuant(vec3 c, vec2 cell)
{
	if (RetroP1.x <= 0.0 || RetroInfo.y <= 0.0)
		return c;
	vec3 q = c;
	float d = RetroP1.y * (1.0 - RetroFar); // none where the blocks are under a pixel (it would shimmer)
	if (d > 0.0)
		q += (RetroBayer4(floor(cell / max(RetroP1.z, 1.0))) - 0.46875) * (d * 0.0625);
	uint i = texelFetch(RetroLUT, ivec3(clamp(q, 0.0, 1.0) * 127.0 + 0.5), 0).x;
	uint p = RetroPal[i >> 2u][i & 3u];
	return mix(c, vec3(uvec3(p, p >> 8u, p >> 16u) & 255u) * (1.0 / 255.0), RetroP1.x);
}
// A premultiplied colour (decals, particles, glows) pulled to the palette: its colour over its strength (its alpha,
// or its brightest channel where it adds more than it covers), the strength kept
vec4 RetroQuantPremul(vec4 c, vec2 cell)
{
	float k = max(c.a, max(c.r, max(c.g, c.b)));
	if (k > 1e-4)
		c.rgb = RetroQuant(c.rgb / k, cell) * k;
	return c;
}
// the functions reading a texture, twice where the world's textures are in arrays (QVR_WORLD_ARRAYS: the bound
// path's array twins, vr/vr_worldarrays.cpp): for sampler2D, then for sampler2DArray (the layer: WLayer, the call's,
// the same in all four of its arrays). `funcs` names the sampler type QVR_S and wraps each coordinate in QVR_UV().
#define QVR_S sampler2D
#define QVR_UV(x) (x)
#include "common/retro_samplers.glsl"
#undef QVR_S
#undef QVR_UV
#ifdef QVR_WORLD_ARRAYS
#ifndef QVR_WLAYER_DECL
#define QVR_WLAYER_DECL
float WLayer = 0.0;
#endif
#define QVR_S sampler2DArray
#define QVR_UV(x) vec3(x, WLayer)
#include "common/retro_samplers.glsl"
#undef QVR_S
#undef QVR_UV
#endif
