// QVR: retro lighting (vr/vr_retrolight.h). The pixel on its surface's grid, set by RetroLightBegin before any discard.
vec2 RLTexel = vec2(0.0); // in Quake texels (the world: its lightmap's grid, as the texture's; models: the skin's)
vec2 RLTexelDx = vec2(0.0), RLTexelDy = vec2(0.0); // its screen derivatives
vec3 RLDs = vec3(0.0), RLDt = vec3(0.0); // world units a texel along the grid's s and t, on the surface
float RLDither = 0.0; // the pixel's ordered dither offset (levels), faded where its cells get small on screen

// (far into a lightmap's page a.y * a.y has no fraction left in a float: rounded once, as OpenGL's compiler had it, it is the grain the game has always had)
float RLBayer2(vec2 a) { a = floor(a); precise float r = fma(a.y, a.y * 0.75, a.x * 0.5); return fract(r); }
float RLBayer4(vec2 a) { return RLBayer2(0.5 * a) * 0.25 + RLBayer2(a); } // 0 .. 15/16 over a 4 x 4 cell

// texel: the pixel in Quake texels on the surface's grid, dtx and dty its screen derivatives; dpdx, dpdy the
// position's. group: its kind's levels, softness, dither, dither cell (RetroLight[0] or [4]).
void RetroLightBegin(vec2 texel, vec2 dtx, vec2 dty, vec3 dpdx, vec3 dpdy, vec4 group)
{
	if ((QVR_SETTINGS & QVR_NO_RETROLIGHT) != 0u)
		return;
	RLTexel = texel;
	RLTexelDx = dtx;
	RLTexelDy = dty;
	float det = dtx.x * dty.y - dtx.y * dty.x; // the position along the grid's axes: dp = Ds ds + Dt dt
	if (abs(det) > 1e-12)
	{
		RLDs = (dpdx * dty.y - dpdy * dtx.y) / det;
		RLDt = (dpdy * dtx.x - dpdx * dty.x) / det;
	}
	if (group.z > 0.)
	{
		float size = max(group.w, 1.0);
		float cells = max(length(dtx), length(dty)) / size; // cells a pixel
		RLDither = (RLBayer4(texel / size) + (1.0 / 32.0 - 0.5)) * group.z * (1.0 - smoothstep(0.35, 0.7, cells));
	}
}

// t (texels) moved towards the nearest centre of a grid of `block` texels (centres at (i + 0.5) * block): flat
// blocks with a ramp `soft` pixels wide between neighbouring centres (0: nearest; never past the pixel's own place,
// so a lightmap's read stays on its face); back to t where the blocks get smaller than about a pixel.
vec2 RetroLightGrid(vec2 t, float block, float soft)
{
	vec2 c = t / block - 0.5, i = floor(c), f = c - i;
	vec2 fp = vec2(length(vec2(RLTexelDx.x, RLTexelDy.x)), length(vec2(RLTexelDx.y, RLTexelDy.y))) / block; // blocks a pixel
	vec2 w = clamp(max(soft * fp, (fp - 0.25) * 2.0), 1e-5, 1.0);
	f = clamp((f - 0.5) / w + 0.5, 0.0, 1.0);
	return (i + f + 0.5) * block;
}

// pos (the pixel's, on the surface) moved to its block's centre on the grid (block texels, whole or a fraction; 0: pos).
vec3 RetroLightAt(vec3 pos, float block)
{
	if ((QVR_SETTINGS & QVR_NO_RETROLIGHT) != 0u || block <= 0.)
		return pos;
	vec2 d = RetroLightGrid(RLTexel, block, RetroLight[1].z) - RLTexel;
	return pos + RLDs * d.x + RLDt * d.y;
}

// Where a dynamic light's shadow is looked up: on the shadows' own grid (RetroLight[3].z), else at lit (the light's).
vec3 RetroShadowAt(vec3 pos, vec3 lit)
{
	return (QVR_SETTINGS & QVR_NO_RETROLIGHT) == 0u && RetroLight[3].z > 0. ? RetroLightAt(pos, RetroLight[3].z) : lit;
}

// The lightmap's coordinates on its blocky grid (RetroLight[1]): lmsize the atlas in Quake texels (luxels x 16).
// RLTexel is the lightmap's grid less 8 (a texel's edges at whole numbers, as the texture's); a block of 16 is a
// luxel, centred on it (nearest), smaller ones are texels' (Quake's software renderer lit each texel: 1).
vec2 RetroLightmapUV(vec2 lmuv, vec2 lmsize)
{
	if ((QVR_SETTINGS & QVR_NO_RETROLIGHT) != 0u || RetroLight[1].x <= 0.)
		return lmuv;
	float b = exp2(clamp(floor(log2(max(RetroLight[1].y, 1.0)) + 0.5), 0.0, 4.0)); // 1, 2, 4, 8 or 16
	return RetroLightGrid(RLTexel + 8.0, b, RetroLight[1].z) / lmsize;
}

// The levels' spacing (RetroLight[2].y): 1 even in light (Quake's colormap), 0.5 even in brightness (more in the shade).
float RetroLightSpacing() { return RetroLight[2].y > 0. ? RetroLight[2].y : 1.0; }

// Light c in `steps` levels a unit of its brightness (its largest channel; the hue kept), with the pixel's dither;
// soft: the levels' edges blurred over that share of a level; aa: a level's change across a pixel (fwidth; 0 none),
// the least blur (no crawling edges).
vec3 RetroLightQuant(vec3 c, float steps, float soft, float aa)
{
	float m = max(c.r, max(c.g, c.b));
	if (steps <= 0. || m <= 1e-5)
		return c;
	float g = RetroLightSpacing();
	float x = pow(m, g) * steps, y = x + RLDither, i = floor(y), f = y - i;
	float w = min(max(soft, aa), 1.0);
	float q = i + (w > 1e-4 ? smoothstep(0.5 - 0.5 * w, 0.5 + 0.5 * w, f) : step(0.5, f));
	return c * (pow(max(q, 0.0) / steps, 1.0 / g) / m);
}
float RetroLightAA(vec3 c, float steps) // RetroLightQuant's aa (uniform control flow only)
{
	return steps > 0. ? fwidth(pow(max(max(c.r, max(c.g, c.b)), 1e-5), RetroLightSpacing()) * steps) : 0.0;
}

// A shadow's share of light (0 .. 1) in RetroLight[3].y levels (1: lit or not), with the pixel's dither.
float RetroShadowQuant(float s)
{
	float n = RetroLight[3].y;
	if (n <= 0. || s >= 1. || s <= 0.) // (fully lit or not: as it is, whatever the dither)
		return s;
	float y = s * n + RLDither, i = floor(y), f = y - i, w = min(RetroLight[3].w, 1.0);
	return clamp((i + (w > 1e-4 ? smoothstep(0.5 - 0.5 * w, 0.5 + 0.5 * w, f) : step(0.5, f))) / n, 0.0, 1.0);
}

// The world's baked light and its dynamic lights (both before Quake's doubling) in their levels; lightmapped: the
// face has a lightmap (not a liquid's or a sky's); aa: derivatives may be taken here.
void RetroLightWorld(inout vec3 baked, inout vec3 dyn, bool lightmapped, bool aa)
{
	if ((QVR_SETTINGS & QVR_NO_RETROLIGHT) != 0u)
		return;
	float aab = aa ? RetroLightAA(baked, RetroLight[0].x) : 0.0, aad = aa ? RetroLightAA(dyn, RetroLight[2].x) : 0.0;
	if (lightmapped)
		baked = RetroLightQuant(baked, RetroLight[0].x, RetroLight[0].y, aab);
	dyn = RetroLightQuant(dyn, RetroLight[2].x, RetroLight[0].y, aad);
}

// A model's own light and its dynamic lights (1: the skin as it is, as the world's light doubled) in their levels.
void RetroLightModel(inout vec3 own, inout vec3 dyn, bool aa)
{
	if ((QVR_SETTINGS & QVR_NO_RETROLIGHT) != 0u)
		return;
	float so = RetroLight[4].x * 0.5, sd = RetroLight[5].x * 0.5;
	float aao = aa ? RetroLightAA(own, so) : 0.0, aad = aa ? RetroLightAA(dyn, sd) : 0.0;
	own = RetroLightQuant(own, so, RetroLight[4].y, aao);
	dyn = RetroLightQuant(dyn, sd, RetroLight[4].y, aad);
}
