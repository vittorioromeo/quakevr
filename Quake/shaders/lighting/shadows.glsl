// shadows and per-pixel light (vr/vr_lighting.cpp). Needs the frame data and LIGHT_BUFFER.
// ShadowFlags: bits 0-1 filter (1, 4, 9 or 16 taps), 4 dynamic lights uncapped, 8 per-pixel
// dynamic lights on models, 16 DarkPlaces' falloff (a light's minlight is then its ambient), 32
// models lit on a par with the world (vr_model_light_parity). A light's six faces (+x -x +y -y +z -z; right and up below, forward
// the axis) sit 3 x 2 from its origin in the atlas; depth is reversed, SHADOW_NEAR / distance
// along the face's axis; each face has a border of SHADOW_BORDER texels for filtering.
// vr_gles_define's probes (C4m; QUEST_OPTIMISATIONS.md 6t): one of the lights' lite form's parts (gl_shaders.c
// GL_LightsLiteDefines) taken back out, in a session, to time each alone.
#ifdef QVR_PROBE_LLKEEP_ONEF
#undef QVR_LITE_ONEFILTER
#endif
#ifdef QVR_PROBE_LLKEEP_PORTAL
#undef QVR_LITE_NOPORTALLIGHT
#endif
#ifdef QVR_PROBE_LLKEEP_MAPSHADOW
#undef QVR_LITE_NOMAPSHADOW
#endif
#ifdef QVR_PROBE_LLKEEP_FALLOFF
#undef QVR_LITE_NODLFALLOFF
#endif
#ifdef QVR_PROBE_LLKEEP_FILT
#undef QVR_LITE_SHADOWFILT
#endif
layout(binding=4) uniform sampler2DShadow ShadowAtlas;
layout(binding=5) uniform sampler2DShadow ShadowStatic;

#include "lighting/retrolight.glsl" // retro lighting (vr_retrolight.h)
#define SHADOW_NEAR 1.0
#define SHADOW_BORDER 4.0
// The faces' right and up (vr_lighting.cpp's cube views): +x (-y, z), -x (y, z), +y (x, z), -y (-x, z), +z (y, x), -z (-y, x).

float ShadowTap(sampler2DShadow atlas, vec2 texel, vec2 inv, float ref)
{
	return texture(atlas, vec3(texel * inv, ref));
}

// The filtered compare at texel (atlas texels) against the reversed depth ref: 1, 4, 9 or 16 bilinear taps a texel
// apart (about 2x2 .. 5x5 texels). Those kernels are separable: along each axis a box of 1 .. 4 texels widened by a
// bilinear ramp at each end (weights 1 - g, 1, .., 1, g). The 9 and 16 tap ones read pairs of their texels with one
// bilinear tap each, placed by the pair's weights (Castano's PCF; the same weights): 2 x 2 and 3 x 3 taps.
float ShadowFilter(sampler2DShadow atlas, vec2 texel, float ref)
{
	vec2 inv = 1.0 / vec2(textureSize(atlas, 0));
#ifdef QVR_LITE_SHADOWFILT // the ES lite form (C4l, QUEST_OPTIMISATIONS.md 6s): the kernel vr_shadow_filter chooses as a constant, the other three's code out (retro lighting off)
	const uint filt = uint(QVR_LITE_SHADOWFILT);
#else
	uint filt = ShadowFlags & 3u;
	if (RetroLight[3].x > 0.) // QVR: retro lighting's hard shadows: one tap; 2: on the shadow map's texels (blocky)
	{
		filt = 0u;
		if (RetroLight[3].x > 1.5)
			texel = floor(texel) + 0.5;
	}
#endif
	if (filt == 0u)
		return ShadowTap(atlas, texel, inv, ref);
	if (filt == 1u)
		return 0.25 * (ShadowTap(atlas, texel + vec2(-0.5, -0.5), inv, ref) + ShadowTap(atlas, texel + vec2(0.5, -0.5), inv, ref)
			+ ShadowTap(atlas, texel + vec2(-0.5, 0.5), inv, ref) + ShadowTap(atlas, texel + vec2(0.5, 0.5), inv, ref));
	if (filt == 2u) // 3 x 3: texels i - 1 .. i + 2 weighted 1 - g, 1, 1, g (i the texel under texel - 0.5, g the rest)
	{
		vec2 s = texel - 0.5, i = floor(s), g = s - i;
		vec2 wa = 2.0 - g, wb = 1.0 + g;
		vec2 ua = (i + (1.0 / wa - 0.5)) * inv, ub = (i + (g / wb + 1.5)) * inv;
		return (wa.y * (wa.x * texture(atlas, vec3(ua, ref)) + wb.x * texture(atlas, vec3(ub.x, ua.y, ref)))
			+ wb.y * (wa.x * texture(atlas, vec3(ua.x, ub.y, ref)) + wb.x * texture(atlas, vec3(ub, ref)))) * (1.0 / 9.0);
	}
	// 4 x 4: texels j .. j + 4 weighted 1 - h, 1, 1, 1, h (j the texel under texel - 2, h the rest)
	vec2 q = texel - 2.0, j = floor(q), h = q - j;
	vec2 wa = 2.0 - h;
	vec2 ua = (j + (1.0 / wa + 0.5)) * inv, ub = (j + 3.0) * inv, uc = (j + 4.5) * inv;
	float ra = wa.x * texture(atlas, vec3(ua.x, ua.y, ref)) + 2.0 * texture(atlas, vec3(ub.x, ua.y, ref)) + h.x * texture(atlas, vec3(uc.x, ua.y, ref));
	float rb = wa.x * texture(atlas, vec3(ua.x, ub.y, ref)) + 2.0 * texture(atlas, vec3(ub.x, ub.y, ref)) + h.x * texture(atlas, vec3(uc.x, ub.y, ref));
	float rc = wa.x * texture(atlas, vec3(ua.x, uc.y, ref)) + 2.0 * texture(atlas, vec3(ub.x, uc.y, ref)) + h.x * texture(atlas, vec3(uc.x, uc.y, ref));
	return (wa.y * ra + 2.0 * rb + h.y * rc) * (1.0 / 16.0);
}

// Where the point d away from a light falls in its six faces (face size `size`): xy in texels from the block's origin,
// z the reversed depth to compare; cell the face, 0 .. 5 (+x -x +y -y +z -z). The face is d's longest axis; right and
// up as above (branchless).
vec3 ShadowFace(float size, vec3 d, out float cell)
{
	vec3 a = abs(d);
	bool bx = a.x >= a.y && a.x >= a.z, by = !bx && a.y >= a.z;
	float z = max(bx ? a.x : by ? a.y : a.z, SHADOW_NEAR);
	bool neg = (bx ? d.x : by ? d.y : d.z) <= 0.; // the odd faces
	vec2 st = bx ? vec2(d.y, d.z) : by ? vec2(d.x, d.z) : vec2(d.y, d.x);
	st.x = (bx != neg) ? -st.x : st.x; // +x and -y, -z turn right the other way
	cell = (bx ? 0. : by ? 2. : 4.) + (neg ? 1. : 0.); // laid out 3 x 2
	vec2 org = vec2(cell < 3. ? cell : cell - 3., cell < 3. ? 0. : 1.);
	float k = 1.0 - 2.0 * SHADOW_BORDER / size;
	return vec3(org * size + (st / z * (0.5 * k) + 0.5) * size, SHADOW_NEAR / z * (1.0 + 0.002 * ShadowBias));
}

// How much of a light reaches the point d away from it, 0..1, from its faces at tile (xy origin, z face size).
float ShadowLookup(sampler2DShadow atlas, vec3 tile, vec3 d)
{
	float cell;
	vec3 f = ShadowFace(tile.z, d, cell);
	return ShadowFilter(atlas, tile.xy + f.xy, f.z);
}

// The receiver moved along its normal by about a shadow texel (normal-offset bias), more where the light grazes it.
vec3 ShadowOffset(vec3 d, vec3 n, float size)
{
	float z = max(abs(d.x), max(abs(d.y), abs(d.z)));
	float texel = 2.0 * z / max(size - 2.0 * SHADOW_BORDER, 1.0);
	float grazing = 1.0 - clamp(dot(n, -d) / max(length(d), 1e-3), 0.0, 1.0);
	return d + n * texel * ShadowBias * (1.0 + grazing);
}

// A spot light's cone at a point, dir the unit direction from it to the light: 1 inside its inner cone, smoothly
// down to 0 at its outer one; 1 for a point light (spot: xyz the direction / (cos inner - cos outer), w cos inner /
// (cos inner - cos outer); zero for a point light).
float SpotCone(vec4 spot, vec3 dir)
{
	return 1.0 - smoothstep(0.0, 1.0, spot.w + dot(spot.xyz, dir));
}

// A spot light's shadow: one tile (shadow: xy origin, z size), a perspective projection about its direction,
// spread the tangent of the tile's half angle (inside its border); right and up as vr_lighting.cpp's spotFrame.
// SpotShadowAt: where it reads (xy the atlas texel, z the reference depth).
vec3 SpotShadowAt(uint lk, vec3 origin, vec4 shadow, float spread, vec3 pos, vec3 n)
{
	vec3 fwd = normalize(Lights[lk].spot.xyz);
	vec3 right = normalize(cross(fwd, abs(fwd.z) < 0.9 ? vec3(0., 0., 1.) : vec3(1., 0., 0.)));
	vec3 up = cross(right, fwd);
	float size = shadow.z;
	vec3 d = pos - origin;
	float texel = 2.0 * max(dot(d, fwd), SHADOW_NEAR) * spread / max(size - 2.0 * SHADOW_BORDER, 1.0);
	float grazing = 1.0 - clamp(dot(n, -d) / max(length(d), 1e-3), 0.0, 1.0);
	d += n * texel * ShadowBias * (1.0 + grazing);
	float z = max(dot(d, fwd), SHADOW_NEAR);
	vec2 st = clamp(vec2(dot(d, right), dot(d, up)) / (z * spread), -1.0, 1.0);
	float k = 1.0 - 2.0 * SHADOW_BORDER / size;
	return vec3(shadow.xy + (st * (0.5 * k) + 0.5) * size, SHADOW_NEAR / z * (1.0 + 0.002 * ShadowBias));
}

// A virtual light follows exactly the movement transform. Its straight ray in the destination
// represents the folded source/exit path; attenuation therefore keeps its full travelled distance.
// Gate fields are loaded lazily from Lights[lk] only when gatelo.w > 0 (avoids 7 vec4 SSBO loads on normal lights).
float PortalLightPath(uint lk, vec3 origin, vec3 pos)
{
#if defined(QVR_PROBE_NOGATE) || defined(QVR_LITE_NOPORTALLIGHT) // vr_gles_define's probe (C4l); the ES lite form (C4l): no portal lights (vr_portals 0: none made)
    return 1.0;
#endif
    vec4 gatelo = Lights[lk].gatelo;
    if (gatelo.w <= 0.0) return 1.0;
    vec4 gateplane = Lights[lk].gateplane;
    float a = dot(origin, gateplane.xyz) - gateplane.w;
    float b = dot(pos, gateplane.xyz) - gateplane.w;
    if (a >= 0.0 || b <= 0.0) return 0.0;
    vec3 entry = mix(origin, pos, -a / (b - a));
    vec4 p = vec4(entry, 1.0), light = vec4(origin, 1.0);
    vec4 gi0 = Lights[lk].gateinverse[0], gi1 = Lights[lk].gateinverse[1], gi2 = Lights[lk].gateinverse[2];
    vec3 sourceEntry = vec3(dot(gi0, p), dot(gi1, p), dot(gi2, p));
    if (any(lessThan(sourceEntry, gatelo.xyz - 0.1)) || any(greaterThan(sourceEntry, Lights[lk].gatehi.xyz + 0.1))) return 0.0;
    vec3 sourceLight = vec3(dot(gi0, light), dot(gi1, light), dot(gi2, light));
    return ShadowLookup(ShadowAtlas, Lights[lk].gateshadow.xyz, sourceEntry - sourceLight);
}

// A spot's and a point light's shadow maps read by one filter's code (unified across Desktop, PCVR, and Quest ES;
// avoids emitting two full copies of ShadowFilter in the dynamic light loop).
float DlightShadowMap(uint lk, vec3 origin, vec4 shadow, float spread, vec3 pos, vec3 n)
{
	vec3 at;
#ifdef QVR_PROBE_NOSPOTSHADOW // vr_gles_define's probe (C4l): no spot lights' shadow code
	if (false)
#else
	if (spread > 0.)
#endif
		at = SpotShadowAt(lk, origin, shadow, spread, pos, n);
	else
	{
		float cell;
		vec3 f = ShadowFace(shadow.z, ShadowOffset(pos - origin, n, shadow.z), cell);
		at = vec3(shadow.xy + f.xy, f.z);
	}
	return ShadowFilter(ShadowAtlas, at.xy, at.z);
}

// A dynamic light's shadow at pos (normal n), times its cone there (SpotCone: 1 for a point light). shadow2.y: the share
// its shadow lets through (fading in or out: vr_lighting.cpp's selectDlights; 0 a full shadow).
float LightShadow(uint lk, vec3 origin, vec4 shadow, vec3 pos, vec3 n, float cone)
{
#ifdef QVR_PROBE_NOSHADOW // vr_gles_define's probe (C4e): no shadow code
	return cone;
#endif
	cone *= PortalLightPath(lk, origin, pos);
	if (shadow.z <= 0. || cone <= 0.)
		return cone;
	vec2 sh2 = Lights[lk].shadow2.xy;
	return cone * mix(RetroShadowQuant(DlightShadowMap(lk, origin, shadow, sh2.x, pos, n)), 1.0, sh2.y);
}

// Quake's dynamic lights ignore the angle they reach a surface at: DlightAngle blends in Lambert's (ndl: the normal
// dotted with the unit direction to the light).
float LightAngle(float ndl, float ambient)
{
	return mix(1.0, ambient + (1.0 - ambient) * 2.0 * max(ndl, 0.0), DlightAngle);
}

// DarkPlaces' falloff (ShadowFlags 16): full light to about 40% of the radius, then smoothly down to none.
float DarkPlacesAtten(float dist, float radius)
{
	float d = dist / max(radius, 1.0);
	return clamp((1.0 - d) * 2.0 / (1.0 + d * d), 0.0, 1.0);
}

// DarkPlaces' angle term: Lambert's, over the light's ambient (its minlight: an explosion lights what faces away too).
float LightAngleDP(float minlight, float ndl)
{
	return mix(1.0, minlight + (1.0 - minlight) * max(ndl, 0.0), DlightAngle);
}

// QVR: specular anti-aliasing (vr_specular_aa: Parallax.w, 0 off). Bumps smaller than a pixel make the sheen sparkle
// as the head moves (the filtered normal map still gets the full exponent): the lobe is widened by how much the
// normal varies under the pixel. Blinn's exponent p is a lobe of variance about 1/p, and the variances add: Toksvig's
// from the normal map's mip (BumpedNormal sets BumpSpread: its averaged normal is shorter where the normals under it
// differ) and the screen derivatives of the normal (Kaplanyan and Tokuyoshi's geometric specular AA: bumps about a
// pixel in size, curved models, clamped). The intensity keeps the lobe's energy ((p' + 1) / (p + 1)): a patch of
// sparkles becomes a dimmer, steady sheen as bright on the whole. SpecularAA (SPECULAR_AA_FUNCTIONS, fragment
// shaders) sets the pixel's lobe.
float BumpSpread = 0.0;
vec2 SpecLobe = vec2(32.0, 1.0); // the exponent, the intensity's scale

// A dynamic light's sheen towards the eye (DarkPlaces' r_shadow_gloss 2): Blinn's, exponent 32, LightTweak.z strong;
// dir and toEye the unit directions to the light and to the eye, ndl dot(n, dir).
float LightSpecular(vec3 n, float ndl, vec3 dir, vec3 toEye)
{
	if (LightTweak.z <= 0. || ndl <= 0.)
		return 0.0;
	vec3 h = normalize(dir + toEye);
	return pow(max(dot(n, h), 0.0), SpecLobe.x) * SpecLobe.y * LightTweak.z; // QVR: SpecLobe (SpecularAA)
}

// The normal n bent by a normal map (tangent space, green up; `strength` deepens it: LightTweak.w, or a model's own), in the frame the texture
// lies in on the surface: a cotangent frame from the derivatives of the position and texture coordinates, exact on
// the world's flat faces, the same in both eyes. The derivatives come from the caller (taken before any discard).
// QVR: `axes` (models) makes t and b each of unit length, as a baker's tangent frame has them (Blender's): model
// skins are rarely square (512 x 178), and scaled together, a slope along the long side came out a third as steep.
// the functions reading a texture, twice where the world's textures are in arrays (QVR_WORLD_ARRAYS: the bound
// path's array twins, vr/vr_worldarrays.cpp): for sampler2D, then for sampler2DArray (the layer: WLayer, the call's,
// the same in all four of its arrays). `funcs` names the sampler type QVR_S and wraps each coordinate in QVR_UV().
#define QVR_S sampler2D
#define QVR_UV(x) (x)
// the bumped normal (SHADOW_FUNCTIONS, twice: QVR_SAMPLER_TWINS, vr_retro.h)
vec3 BumpedNormalFrame(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float strength, bool axes)
{
	vec3 dp2perp = cross(dpdy, n);
	vec3 dp1perp = cross(n, dpdx);
	vec3 t = dp2perp * duvdx.x + dp1perp * duvdy.x;
	vec3 b = dp2perp * duvdx.y + dp1perp * duvdy.y;
	float tt = dot(t, t), bb = dot(b, b);
	float k;
	if (axes)
	{
		t *= inversesqrt(max(tt, 1e-24));
		b *= inversesqrt(max(bb, 1e-24));
		k = 1.0;
	}
	else
		k = inversesqrt(max(max(tt, bb), 1e-24));
	vec4 s = RetroAux(tex, uv, duvdx, duvdy); // QVR: smooth, or the retro textures' blocks (vr_retro.h)
	vec2 m = s.xy * 2.0 - 1.0; // x and y (RG8): z makes it unit length
	float z = sqrt(max(1.0 - dot(m, m), 0.0025));
	if (Parallax.w > 0. && s.z > 0.25) // QVR: RGBA maps keep z: the mip's averaged normal, shorter where the normals under it differ (SpecularAA)
	{
		vec2 size = vec2(textureSize(tex, 0).xy), ex = duvdx * size, ey = duvdy * size;
		float len = length(s.xyz * 2.0 - 1.0), minified = clamp(0.5 * log2(max(max(dot(ex, ex), dot(ey, ey)), 1e-8)), 0.0, 1.0);
		BumpSpread = max(1.0 - len - 0.004, 0.0) / max(len, 0.1) * strength * strength * minified; // 0.004: 8 bits' rounding; not magnified (a blend of two texels is a slope)
	}
	m *= strength;
	return normalize((t * m.x - b * m.y) * k + n * z);
}
vec3 BumpedNormalK(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float strength)
{
	return BumpedNormalFrame(tex, uv, duvdx, duvdy, dpdx, dpdy, n, strength, true);
}
vec3 BumpedNormal(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float multiplier)
{
	return BumpedNormalFrame(tex, uv, duvdx, duvdy, dpdx, dpdy, n, LightTweak.w * multiplier, false);
}
#undef QVR_S
#undef QVR_UV
#ifdef QVR_WORLD_ARRAYS
#ifndef QVR_WLAYER_DECL
#define QVR_WLAYER_DECL
float WLayer = 0.0;
#endif
#define QVR_S sampler2DArray
#define QVR_UV(x) vec3(x, WLayer)
// the bumped normal (SHADOW_FUNCTIONS, twice: QVR_SAMPLER_TWINS, vr_retro.h)
vec3 BumpedNormalFrame(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float strength, bool axes)
{
	vec3 dp2perp = cross(dpdy, n);
	vec3 dp1perp = cross(n, dpdx);
	vec3 t = dp2perp * duvdx.x + dp1perp * duvdy.x;
	vec3 b = dp2perp * duvdx.y + dp1perp * duvdy.y;
	float tt = dot(t, t), bb = dot(b, b);
	float k;
	if (axes)
	{
		t *= inversesqrt(max(tt, 1e-24));
		b *= inversesqrt(max(bb, 1e-24));
		k = 1.0;
	}
	else
		k = inversesqrt(max(max(tt, bb), 1e-24));
	vec4 s = RetroAux(tex, uv, duvdx, duvdy); // QVR: smooth, or the retro textures' blocks (vr_retro.h)
	vec2 m = s.xy * 2.0 - 1.0; // x and y (RG8): z makes it unit length
	float z = sqrt(max(1.0 - dot(m, m), 0.0025));
	if (Parallax.w > 0. && s.z > 0.25) // QVR: RGBA maps keep z: the mip's averaged normal, shorter where the normals under it differ (SpecularAA)
	{
		vec2 size = vec2(textureSize(tex, 0).xy), ex = duvdx * size, ey = duvdy * size;
		float len = length(s.xyz * 2.0 - 1.0), minified = clamp(0.5 * log2(max(max(dot(ex, ex), dot(ey, ey)), 1e-8)), 0.0, 1.0);
		BumpSpread = max(1.0 - len - 0.004, 0.0) / max(len, 0.1) * strength * strength * minified; // 0.004: 8 bits' rounding; not magnified (a blend of two texels is a slope)
	}
	m *= strength;
	return normalize((t * m.x - b * m.y) * k + n * z);
}
vec3 BumpedNormalK(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float strength)
{
	return BumpedNormalFrame(tex, uv, duvdx, duvdy, dpdx, dpdy, n, strength, true);
}
vec3 BumpedNormal(QVR_S tex, vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float multiplier)
{
	return BumpedNormalFrame(tex, uv, duvdx, duvdy, dpdx, dpdy, n, LightTweak.w * multiplier, false);
}
#undef QVR_S
#undef QVR_UV
#endif

// The baked light on the bumps (vr_normalmap_baked: LightTweak.y): a light from a guessed direction, towards where
// the lightmap gets brighter over the surface (dlum: the screen derivatives of its brightness lum) and a little from
// above, at most 45 degrees off the normal n; as bright as before on the flat. Light straight on the surface (the
// flat light of floors and ceilings) is DarkPlaces' r_glsl_deluxemapping 2.
float BakedBump(vec3 n, vec3 bumped, vec3 dpdx, vec3 dpdy, float lum, vec2 dlum)
{
	float det = dot(n, cross(dpdx, dpdy));
	vec3 grad = (cross(dpdy, n) * dlum.x + cross(n, dpdx) * dlum.y) / (abs(det) > 1e-8 ? det : 1e-8); // per unit
	vec3 tilt = grad * (96.0 / max(lum, 0.03)) + (vec3(0.0, 0.0, 0.5) - n * (0.5 * n.z));
	float len = length(tilt);
	vec3 l = normalize(n + tilt * (min(len, 1.0) / max(len, 1e-4)));
	return max(mix(1.0, max(dot(bumped, l), 0.0) / dot(n, l), LightTweak.y), 0.0);
}

// A map light's shadow of moving things: the share of the baked light `lit` at pos (normal n) that the
// light gave and something moving now blocks, where the world itself does not (the baked light has that).
float MapLightShadow(uint lk, vec3 origin, vec4 shadow, vec3 pos, vec3 n, vec3 lit)
{
#if defined(QVR_PROBE_NOSHADOW) || defined(QVR_LITE_NOMAPSHADOW) // vr_gles_define's probe (C4e): no shadow code; the ES lite form (C4l): no map light shadows (vr_shadow_maplights 0: no light has one)
	return 1.0;
#endif
	vec3 d = pos - origin;
	float dist = length(d);
	vec4 sh2 = Lights[lk].shadow2;
	float given = (sh2.z - dist * sh2.w) * (0.5 + 0.5 * max(dot(n, -d / max(dist, 1e-3)), 0.0)) / 255.0;
	if (given <= 0.)
		return 1.0;
	float cell;
	vec3 f = ShadowFace(shadow.z, ShadowOffset(d, n, shadow.z), cell); // the same place in both maps' blocks
	if (((uint(shadow.w) - 1u) & (1u << uint(cell))) == 0u) // nothing moving drawn in this face (shadow.w: 1 + the
		return 1.0; // faces that have, vr_lighting.cpp)
	float moving = ShadowFilter(ShadowAtlas, shadow.xy + f.xy, f.z); // first: nothing moving in the way, mostly
	if (moving > 0.999) // (the filter's weights may not sum to exactly 1)
		return 1.0;
	float blocked = ShadowFilter(ShadowStatic, sh2.xy + f.xy, f.z) * (1.0 - moving);
	float lum = max(lit.r, max(lit.g, lit.b));
	return RetroShadowQuant(1.0 - clamp(given / max(lum, 1e-3), 0.0, 1.0) * blocked * Lights[lk].color.x); // QVR: in retro lighting's levels
}
