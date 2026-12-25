// per-pixel lights, normal maps, ambient, wounds, morphs
// QVR: dynamic lights per pixel (vr/vr_lighting.cpp), shaded by the angle (the normal bent by the normal map) and
// shadowed, as a multiplier of the texture (Quake adds radius - distance to the model's light, which is divided by
// 200, doubled for overbright models; by 128 on a par with the world); `spec` gets their sheen. n: the smooth normal.
// `ownShade`: what the map lights' shadows of moving things leave of the model's own light `baked` (its vertex light).
#include "common/constants.glsl"
vec3 ModelDynamicLights(vec3 n, vec3 bumped, vec3 baked, out float ownShade, out vec3 spec)
{
	spec = vec3(0.);
	ownShade = 1.0;
	if ((ShadowFlags & 8u) == 0u || NumLights == 0u || BatchDlightsFlat > 0.5) /* C5h: or added flat on the CPU (r_alias.c) */
		return vec3(0.);
	ivec3 cluster_coord;
	cluster_coord.x = int(floor(in_coord.x));
	cluster_coord.y = int(floor(in_coord.y));
	cluster_coord.z = max(int(floor(log2(in_depth) * ZLogScale + ZLogBias)), 0); /* nearer than the first slice (a held gun): in it */
	/* off the light tiles (flatscreen play's model FOV: a part drawn on the screen whose true place, which is lit, is off */
	/* it; an out-of-range load reads no lights: the part went dark below a line): every light, each tested by its reach */
	bool offtiles = any(lessThan(cluster_coord.xy, ivec2(0))) || any(greaterThanEqual(cluster_coord.xy, ivec2(LIGHT_TILES_X, LIGHT_TILES_Y)));
	uvec2 clusterdata = offtiles ? uvec2(NumLights >= 32u ? ~0u : (1u << NumLights) - 1u, NumLights >= 64u ? ~0u : NumLights > 32u ? (1u << (NumLights - 32u)) - 1u : 0u) : QVR_LOAD_CLUSTER(cluster_coord).xy;
	if ((clusterdata.x | clusterdata.y) == 0u)
		return vec3(0.);
	vec3 pos = RetroLightAt(in_pos + EyePos, RetroLight[5].y); /* QVR: or its retro lighting block's (vr_retrolight.h) */
	vec3 spos = RetroShadowAt(in_pos + EyePos, pos); /* ... where the shadows are looked up */
#ifdef QVR_LITE_NODLFALLOFF // the ES lite form (C4l): no DarkPlaces falloff (vr_dlight_falloff 0)
	const bool darkplaces = false;
#else
	bool darkplaces = (ShadowFlags & 16u) != 0u;
#endif
	float unit = (ShadowFlags & 32u) != 0u ? 1.0 / 128.0 : Fog.w < 0. ? 2.0 / 200.0 : 1.0 / 200.0; // the sign of Fog.w: overbright models
	float angleScale = darkplaces ? 1.0 : 2.0; // LightAngle doubles the lit part (over its ambient 0.3)
	vec3 toEye = normalize(EyePos - pos);
	vec3 total = vec3(0.);
	// LightShadow, LightAngle(DP) and LightSpecular (SHADOW_FUNCTIONS) inlined, the light's distance and direction
	// worked out once for all three (and the direction to the eye once for all lights)
	for (uint i = 0u, ofs = 0u; i < 2u; i++, ofs += 32u)
	{
		uint mask = clusterdata[i];
		while (mask != 0u)
		{
			int j = findLSB(mask);
			mask ^= 1u << j;
#if defined(QVR_LITE_PLAINLIGHT) && !defined(QVR_PROBE_NOAPLAIN) // the ES lite form (C4q, QUEST_OPTIMISATIONS.md 6x): plain lights alone
			{ // (no shadow maps: their code out of the loop, the light's members read one by one; a spot's cone, DarkPlaces' falloff kept)
				uint pk = ofs + uint(j);
				if (Lights[pk].shadow.w != 0.)
					continue;
				vec4 po = vec4(Lights[pk].origin, Lights[pk].radius);
				vec3 ptl = po.xyz - pos;
				float pd2 = dot(ptl, ptl);
				if (pd2 >= po.w * po.w)
					continue;
				float pinv = inversesqrt(max(pd2, 1e-12));
				vec3 pdir = ptl * pinv;
				vec4 psp = Lights[pk].spot;
				float pd = pd2 * pinv;
				float plit = (darkplaces ? DarkPlacesAtten(pd, po.w) : (po.w - pd) * unit) * (1.0 - smoothstep(0.0, 1.0, psp.w + dot(psp.xyz, pdir))); // SpotCone
				if (plit <= 0.)
					continue;
				float pndl = dot(bumped, pdir);
				vec3 pcol = Lights[pk].color;
				float pamb = darkplaces ? Lights[pk].minlight : 0.3;
				total += plit * mix(1.0, pamb + (1.0 - pamb) * angleScale * max(pndl, 0.0), DlightAngle) * pcol;
				if (LightTweak.z > 0. && pndl > 0.)
					spec += plit * (pow(max(dot(bumped, normalize(pdir + toEye)), 0.0), SpecLobe.x) * SpecLobe.y * LightTweak.z) * pcol;
			}
#else
			uint lk = ofs + uint(j);
			vec4 l_shadow = Lights[lk].shadow;
			vec3 l_origin = Lights[lk].origin;
			if (l_shadow.w != 0.)
			{ // a map light's shadow of moving things (propshadow; ShadowFlags 256: vr_shadow_maplight_models), on the
				if ((ShadowFlags & 256u) != 0u) // model's own light as on the world's baked light: in its units (Quake's light
				{ // times `unit`), faded out towards where the light grazes it (no acne along a curved mesh's terminator); at
					float mndl = dot(n, normalize(l_origin - spos)); // most as dark as a full shadow on the floor (the model's
					if (mndl > 0.) // one light can't tell this light's share from the fill and other lights' that the lightmap keeps)
						ownShade *= mix(1.0, max(MapLightShadow(lk, l_origin, l_shadow, spos, n, baked / (255.0 * unit)), 1.0 - 0.9 * Lights[lk].color.x), smoothstep(0.0, 0.25, mndl));
				}
				continue;
			}
			float l_radius = Lights[lk].radius;
			vec3 tl = l_origin - pos;
			float d2 = dot(tl, tl);
			if (d2 >= l_radius * l_radius)
				continue;
			float inv = inversesqrt(max(d2, 1e-12));
			float d = d2 * inv;
			vec3 dir = tl * inv;
			vec4 l_spot = Lights[lk].spot;
			float lit = (darkplaces ? DarkPlacesAtten(d, l_radius) : (l_radius - d) * unit) * (1.0 - smoothstep(0.0, 1.0, l_spot.w + dot(l_spot.xyz, dir))); // SpotCone
			if (lit > 0. && l_shadow.z > 0.)
			{
				vec2 sh2 = Lights[lk].shadow2.xy;
				lit *= mix(RetroShadowQuant(DlightShadowMap(lk, l_origin, l_shadow, sh2.x, spos, n)), 1.0, sh2.y);
			}
			if (lit <= 0.)
				continue;
			float ndl = dot(bumped, dir);
			vec3 l_color = Lights[lk].color;
			float ambient = darkplaces ? Lights[lk].minlight : 0.3;
			total += lit * mix(1.0, ambient + (1.0 - ambient) * angleScale * max(ndl, 0.0), DlightAngle) * l_color;
			if (LightTweak.z > 0. && ndl > 0.)
				spec += lit * (pow(max(dot(bumped, normalize(dir + toEye)), 0.0), SpecLobe.x) * SpecLobe.y * LightTweak.z) * l_color;
#endif // (the plain form)
		}
	}
	return total;
}

// QVR: the bumps on the model's own light (in_bumplight.w: vr_normalmap_models), from its direction (vr_modellight's
// or the fixed one): brighter where a bump leans towards the light, darker where it leans away. The lean is the bent
// normal's part along the surface, which averages out over the skin: as bright as before on the whole (like the
// world's bumps in the baked light). Weaker on the side facing away, which the light's direction hardly reaches.
float ModelBumpShade(vec3 n, vec3 bumped)
{
	if (in_bumplight.w <= 0.)
		return 1.0;
	vec3 l = in_bumplight.xyz;
	float lean = dot(bumped - n * dot(bumped, n), l);
	return max(1.0 + lean * in_bumplight.w * (0.3 + 0.7 * smoothstep(-0.5, 0.5, dot(n, l))), 0.0);
}

// QVR: directional ambient (vr/vr_ambient.cpp, vr_model_ambient_dir): the light around the model from six sides
// (+X -X +Y -Y +Z -Z, each over the model's own light: 1 on average), shaded by the normal squared (an ambient
// cube, as Half-Life 2's).
// AmbientCube(n): the light around the model reaching a unit world-space normal n, relative to the model's own
// light (in_color): 1 on average over the sphere, > 1 towards lit surroundings, < 1 towards shade; vec3(1.0) when
// off (vr_model_ambient_dir 0). Stable name: other effects (rim light) may tint with it.
vec3 AmbientCube(vec3 n)
{
	vec4 a0 = instances[in_instance].Ambient[0];
	if (a0.w <= 0.)
		return vec3(1.0);
	vec3 n2 = n * n;
	vec3 c = n2.x * instances[in_instance].Ambient[n.x >= 0. ? 0 : 1].xyz
		+ n2.y * instances[in_instance].Ambient[n.y >= 0. ? 2 : 3].xyz
		+ n2.z * instances[in_instance].Ambient[n.z >= 0. ? 4 : 5].xyz;
	return mix(vec3(1.0), c, a0.w);
}

// QVR: the ambient cube at the normal leaning towards the bumped one by the model's bump strength (held weapons half).
vec3 ModelAmbient(vec3 n, vec3 bumped)
{
	float bumps = clamp(abs(instances[in_instance].Glow.y) - 1.0, 0.0, 1.0);
	return AmbientCube(normalize(mix(n, bumped, bumps)));
}

// QVR: rim light and reflections (vr/vr_envmap.cpp; the instance's Surface). EnvCube: the world round the hands.
layout(binding=14) uniform samplerCube EnvCube;

// QVR: how much a skin's texel looks like metal: greys and blue-greys (Quake's palette rows 0-15, 32-47, the
// green-greys), not warm colours (skin, wood, leather, rust) nor saturated ones, nor black.
float MetalMask(vec3 c)
{
	float mx = max(c.r, max(c.g, c.b));
	float sat = (mx - min(c.r, min(c.g, c.b))) / max(mx, 1e-3);
	float grey = c.r > c.b + 0.02 ? 1.0 - smoothstep(0.06, 0.14, sat) : 1.0 - smoothstep(0.22, 0.4, sat);
	return grey * smoothstep(0.03, 0.12, mx);
}

// QVR: added to the lit colour. The rim light: a fresnel falloff round the edges facing away from this eye, in the
// model's light from behind it (its ambient cube away from the eye). The reflections: the world's cube in the
// mirrored eye direction (the normal half bent by the bumps), by fresnel (metal: the skin's colour straight on, white
// at grazing angles) and the metal mask, darker where the model is dark. lit: the texel's lit share (not fullbright).
vec3 ModelRimReflect(vec3 n, vec3 bumped, vec3 skin, float lit)
{
	vec4 s = instances[in_instance].Surface;
	vec3 add = vec3(0.);
	vec3 v = normalize(-in_pos);
	vec4 el = instances[in_instance].Elite; // the elite marker (vr/vr_humlook.cpp eliteGlow): unlit, its outline's fresnel and a fill
	vec3 mark = vec3(0.);
	if (el.w > 0.) // (w: its rim's power in halves, whole; half its fill, the fraction)
	{
		float ef = max(1.0 - abs(dot(n, v)), 1e-4);
		float halves = floor(el.w);
		float fill = (el.w - halves) * 2.0;
		mark = el.rgb * (fill + pow(ef, halves * 0.5) * (1.0 - fill));
	}
#if ALPHATEST
	lit = 1.0;
#endif
	if ((s.x <= 0. && s.y <= 0.) || lit <= 0.)
		return mark;
	if (s.x > 0.)
	{
		float f = 1.0 - clamp(dot(n, v), 0.0, 1.0);
		float f2 = f * f;
		vec3 back = n - v;
		back *= inversesqrt(max(dot(back, back), 1e-6));
		add += min(in_color.rgb, vec3(1.0)) * min(AmbientCube(back), vec3(1.5)) * (f2 * f2 * s.x * 0.6) * skin; // capped: in bright light (outdoors, the sky behind) models glowed
	}
	float metal = s.y > 0. ? MetalMask(skin) * s.y : 0.;
	if (s.w > 0.) // vr_weapon_reflections 2: the cube as a sharp mirror (a test)
		return textureLod(EnvCube, reflect(-v, n), 0.).rgb * 2.0 - skin * in_color.rgb;
	if (metal > 0.)
	{
		vec3 nb = normalize(mix(n, bumped, 0.5));
		float ndv = clamp(dot(nb, v), 0.0, 1.0);
		vec3 env = textureLod(EnvCube, reflect(-v, nb), s.z).rgb;
		vec3 f0 = clamp(mix(vec3(0.5), skin * 1.5, 0.5), 0.0, 1.0);
		float om = 1.0 - ndv;
		float om2 = om * om;
		vec3 fres = f0 + (1.0 - f0) * (om2 * om2 * om);
		float dark = smoothstep(0.02, 0.35, dot(in_color.rgb, vec3(0.3333)));
		add += env * fres * (metal * dark * 1.5);
	}
	return add * lit + mark; // (the marker whole: a fullbright texel's too)
}

// QVR: a gun morphing into its other ammo's model (vr/vr_render.cpp: in_morph + coming in, - going out, 2 * kind +
// progress): the two models' surfaces split by a noise in the models' shared units, the one coming in where it is
// under the progress, the other where it is over; a glowing seam between them, in the kind's colour (the lava's
// orange, the multi-rockets' yellow, the plasma's blue). False where this model is not drawn (yet or any more).
float MorphHash(vec3 p)
{
	p = fract(p * 0.3183099 + 0.1) * 17.0;
	return fract(p.x * p.y * p.z * (p.x + p.y + p.z));
}
float MorphNoise(vec3 x)
{
	vec3 i = floor(x), f = fract(x);
	f = f * f * (3.0 - 2.0 * f);
	vec2 o = vec2(0.0, 1.0);
	return mix(mix(mix(MorphHash(i + o.xxx), MorphHash(i + o.yxx), f.x), mix(MorphHash(i + o.xyx), MorphHash(i + o.yyx), f.x), f.y),
		mix(mix(MorphHash(i + o.xxy), MorphHash(i + o.yxy), f.x), mix(MorphHash(i + o.xyy), MorphHash(i + o.yyy), f.x), f.y), f.z);
}
// QVR: wounds painted on the model (vr/vr_wounds.cpp: vr_wounds, vr_wounds_burns, vr_wounds_wet): its mask, in the
// skin's layout (r blood, g char, b wetness, a heat: a fresh burn's embers), read at the skin's texel (the mask's on a
// skin finer than twice it) and shown with a 4x4 ordered dither over the values' edges: sharp-edged, chunky marks on
// the skin's own grid, in Quake's palette colours, as the skins' painted ones. Your own body's and hands' (the fine
// masks, vr_wounds_own_res; the instance's Wound.x negative) are finer than their skin and read smoothly: soft edges,
// the same colours, and a relief (char crusted and cracked, blood sunk into the skin).
layout(binding=13) uniform sampler2DArray WoundMasks;
layout(binding=15) uniform sampler2DArray WoundMasksFine;
layout(binding=10) uniform sampler2DArray WoundBloodFine; // the blood on yours that isn't yours (spatter, gibs): healing leaves it (fine or chunky)

struct Wounds
{
	float blood;   // covered by blood (0 or 1)
	float burn;	// charred
	float wet;	 // the wet coat's strength (0 dry .. 2)
	vec3 look;	 // the texel's colour with them
	float gloss;   // a wet sheen's strength
	float flatten; // how much of the normal map's bumps they hide
	vec3 glow;	 // embers (unlit)
	vec2 slope;	// the relief's slope along the skin's u and v (units a whole skin across; the fine masks')
};

// QVR: a cut-off limb's stump on its body (vr/vr_ragdoll.cpp: the cut bone's vertices shrunk to its joint, the
// triangles across the cut a cone closing it): Quake's gibs' flesh, the same recipe as a cut limb's cap
// (vr/vr_limbmodel.cpp fleshColour: keep them alike): dark reds of the palette's blood ramp, blotches of brown meat and
// pale sinew, dark pits, wet glints, chunky cells (2.5 a unit) of the rest pose (they stay put on the body); the bone
// in the cone's middle (r: 0 there, 1 at its rim). Palette colours.
uint StumpHash(ivec3 c)
{
	uint h = uint(c.x) * 73856093u ^ uint(c.y) * 19349663u ^ uint(c.z) * 83492791u;
	h = (h ^ (h >> 13u)) * 0x5bd1e995u;
	return h ^ (h >> 15u);
}
float StumpRand(ivec3 c)
{
	return float(StumpHash(c) & 0xFFFFFFu) / 16777216.0;
}
float StumpNoise(vec3 p)
{
	ivec3 i = ivec3(floor(p));
	vec3 f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	float a = mix(mix(StumpRand(i), StumpRand(i + ivec3(1, 0, 0)), f.x), mix(StumpRand(i + ivec3(0, 1, 0)), StumpRand(i + ivec3(1, 1, 0)), f.x), f.y);
	float b = mix(mix(StumpRand(i + ivec3(0, 0, 1)), StumpRand(i + ivec3(1, 0, 1)), f.x), mix(StumpRand(i + ivec3(0, 1, 1)), StumpRand(i + ivec3(1, 1, 1)), f.x), f.y);
	return mix(a, b, f.z);
}
vec3 StumpFlesh(vec3 c, float r)
{
	ivec3 cell = ivec3(floor(c));
	float w = StumpRand(cell);
	float lv = 0.6 * StumpNoise(c * 0.2) + 0.4 * StumpNoise(c * 0.43 + 31.0);
	float meat = StumpNoise(c * 0.27 + 71.0);
	float bone = 0.14 + 0.06 * (StumpNoise(c * 0.5 + 5.0) - 0.5);
	vec3 o;
	float l = lv + (w - 0.5) * 0.2;
	if (r < bone * 0.4)
		o = w < 0.5 ? vec3(55., 43., 31.) : vec3(39., 31., 23.);
	else if (r < bone)
		o = w < 0.4 ? vec3(107., 87., 71.) : w < 0.75 ? vec3(95., 75., 59.) : vec3(83., 63., 51.);
	else if (r < bone * 1.3)
		o = w < 0.5 ? vec3(31., 0., 0.) : vec3(23., 0., 0.);
	else if (l < 0.3)
		o = w < 0.5 ? vec3(15., 11., 7.) : vec3(23., 0., 0.);
	else if (w > 0.97 && lv > 0.45)
		o = w > 0.985 ? vec3(119., 0., 0.) : vec3(103., 0., 0.);
	else if (meat > 0.8 && w > 0.5)
	{
		int k = min(int((w - 0.5) * 6.0), 2);
		o = k == 0 ? vec3(83., 55., 35.) : k == 1 ? vec3(99., 63., 43.) : vec3(111., 71., 51.);
	}
	else if (meat > 0.64)
	{
		int k = clamp(int((lv * 1.4 - 0.2 + (w - 0.5) * 0.3) * 5.0), 0, 4);
		o = k == 0 ? vec3(35., 19., 7.) : k == 1 ? vec3(47., 23., 11.) : k == 2 ? vec3(59., 31., 15.) : k == 3 ? vec3(75., 35., 19.) : vec3(87., 43., 23.);
	}
	else
		o = vec3(float(7 + 8 * clamp(int(1.0 + lv * lv * 12.0 + (w - 0.5) * 3.0), 1, 13)), 0.0, 0.0);
	return o / 255.0;
}

float WoundHash(vec2 p)
{
	return fract(sin(dot(p, vec2(12.9898, 78.233))) * 43758.5453);
}

// Smooth value noise on a grid of unit cells (the fine masks' char and embers).
float WoundNoise(vec2 p)
{
	vec2 i = floor(p), f = fract(p);
	f = f * f * (3.0 - 2.0 * f);
	return mix(mix(WoundHash(i), WoundHash(i + vec2(1.0, 0.0)), f.x), mix(WoundHash(i + vec2(0.0, 1.0)), WoundHash(i + vec2(1.0)), f.x), f.y);
}

// A fine mask (wi.x: -(its layer + 1)) read bilinearly, kept inside its region (wi.yz texels from the corner). Your
// body's right side reads its other layer, the last (vr/vr_wounds.cpp: its arms and legs share their skin's texels).
vec4 WoundFine(vec2 uv, vec4 wi)
{
	ivec3 size = textureSize(WoundMasksFine, 0);
	vec2 p = clamp(clamp(uv, 0.0, 1.0) * wi.yz, vec2(0.5), wi.yz - 0.5) / vec2(size.xy);
	return textureLod(WoundMasksFine, vec3(p, in_woundside > 0.5 ? float(size.z - 1) : -wi.x - 1.0), 0.0); // (one level: in a per-pixel branch)
}

// The blood on a fine mask that isn't its own (WoundBloodFine: the same layers).
float WoundOther(vec2 uv, vec4 wi)
{
	ivec3 size = textureSize(WoundBloodFine, 0);
	vec2 p = clamp(clamp(uv, 0.0, 1.0) * wi.yz, vec2(0.5), wi.yz - 0.5) / vec2(size.xy);
	return textureLod(WoundBloodFine, vec3(p, in_woundside > 0.5 ? float(size.z - 1) : -wi.x - 1.0), 0.0).r; // (one level)
}

// A fine mask's relief in units: blood sunk into the skin (a little at its edge, most at a wound's core), char
// crusted and cracked (FrameWater3.zw: their strengths).
float WoundHeight(vec2 uv, vec4 wi, ivec3 fineSize)
{
	vec2 p = clamp(clamp(uv, 0.0, 1.0) * wi.yz, vec2(0.5), wi.yz - 0.5) / vec2(fineSize.xy);
	vec4 m = textureLod(WoundMasksFine, vec3(p, in_woundside > 0.5 ? float(fineSize.z - 1) : -wi.x - 1.0), 0.0);
	float burn = smoothstep(0.16, 0.44, m.g);
	float crust = burn > 0.0 ? WoundNoise(uv * 150.0) * 0.6 + WoundNoise(uv * 380.0 + 3.1) * 0.4 : 0.0;
	float blood = smoothstep(0.2, 0.44, m.r) * 0.35 + smoothstep(0.5, 0.95, m.r) * 0.65;
	return FrameWater3.z * burn * (1.0 - 0.6 * smoothstep(0.2, 0.44, m.r)) * (0.3 * crust - 0.1) - FrameWater3.w * 0.2 * blood; // (blood over char smooths it)
}

Wounds WoundsAt(vec2 uv, vec3 skin)
{
	Wounds w;
	// the wet coat (vr/vr_wounds.cpp wetCoat): GloveShell.z its strength, all of it (w 1: a weapon) or where the mask is wet
	float coat = instances[in_instance].GloveShell.z;
	w.blood = 0.0; w.burn = 0.0; w.wet = instances[in_instance].GloveShell.w > 0.5 ? coat : 0.0; w.look = skin; w.gloss = 0.0; w.flatten = 0.0; w.glow = vec3(0.0); w.slope = vec2(0.0);
	vec4 wi = instances[in_instance].Wound; // x its layer + 1 (0 none; negative: -(its layer + 1) in the fine masks), yz its size in texels, w the time
#ifdef QVR_ALIAS_LEAN // questspikes3: the lean form draws no rig of yours: the coarse masks only (one fetch, no relief)
	if (wi.x < 0.5)
		return w;
	const bool fine = false;
#else
	if (abs(wi.x) < 0.5)
		return w;
	bool fine = wi.x < 0.0;
#endif
	vec4 m;
	float h, spot, flick, soft;
	if (fine) // smooth: the values' own ramps over their edges, noise for the char's colour and the embers
	{
		m = WoundFine(uv, wi);
		m.r = max(m.r, WoundOther(uv, wi)); // (its relief its own wounds' alone: the rest lies on the skin)
		if (m == vec4(0.0))
			return w;
		w.burn = smoothstep(0.16, 0.44, m.g);
		w.blood = smoothstep(0.2, 0.44, m.r);
		w.wet = max(w.wet, coat * smoothstep(0.004, 0.03, m.b)); // (wet at all: the coat's even, drying as a whole)
		h = WoundNoise(uv * 128.0);
		spot = smoothstep(0.7, 0.78, WoundNoise(uv * 420.0 + 7.7));
		flick = WoundNoise(uv * 160.0 + floor(wi.w * 7.0) * 1.37);
		soft = 1.0;
		if (FrameWater3.z + FrameWater3.w > 0.0 && m.r + m.g > 0.0)
		{
			ivec3 fineSize = textureSize(WoundMasksFine, 0);
			vec2 e = 1.5 / wi.yz; // central differences, a texel and a half each way (soft rims)
			w.slope = vec2(WoundHeight(uv + vec2(e.x, 0.0), wi, fineSize) - WoundHeight(uv - vec2(e.x, 0.0), wi, fineSize),
				WoundHeight(uv + vec2(0.0, e.y), wi, fineSize) - WoundHeight(uv - vec2(0.0, e.y), wi, fineSize)) / (2.0 * e);
		}
	}
	else
	{
		vec2 size = vec2(textureSize(Tex, 0));
		vec2 grid = all(lessThanEqual(size, wi.yz * 2.0)) ? size : wi.yz;
		vec2 t = floor(clamp(uv, 0.0, 0.99999) * grid);
		int layer = in_woundside > 0.5 ? textureSize(WoundMasks, 0).z - 1 : int(wi.x) - 1; // your body's right side: the pool's last layer
		ivec2 at = ivec2((t + 0.5) / grid * wi.yz);
		m = texelFetch(WoundMasks, ivec3(at, layer), 0);
		float other = instances[in_instance].WoundSide.z; // yours: -(the layer + 1) of the blood on it not yours (healing leaves it)
		if (other < -0.5)
			m.r = max(m.r, texelFetch(WoundBloodFine, ivec3(at, in_woundside > 0.5 ? textureSize(WoundBloodFine, 0).z - 1 : int(-other) - 1), 0).r);
		if (m == vec4(0.0))
			return w;
		ivec2 it = ivec2(t) & 3;
#include "common/bayer4.glsl"
		float d = (QVR_BAYER4(it) + 0.5) / 16.0;
		h = WoundHash(t);
		w.burn = step(0.16 + 0.28 * d, m.g);
		w.blood = step(0.2 + 0.24 * d, m.r);
		w.wet = max(w.wet, coat * step(0.008, m.b)); // (wet at all, no dither: the coat's even)
		spot = step(0.85, h);
		flick = WoundHash(t + floor(wi.w * 7.0) * 1.37);
		soft = 0.0;
	}
	float lum = dot(skin, vec3(0.3, 0.59, 0.11));
	// char: the skin's shading darkened and browned; the deepest near black (Quake's palette 16..17)
	vec3 charred = mix(vec3(0.26, 0.2, 0.15) * (0.35 + 0.9 * lum) * (0.8 + 0.4 * h), mix(vec3(15., 11., 7.), vec3(31., 23., 15.), h) / 255.0,
		soft > 0.0 ? smoothstep(0.66, 0.78, m.g) : step(0.7201, m.g));
	// blood: as dark as the pools on the floor (0.62 of Quake's reds 69, 71, 74, which it was): the darkest in the middle, the lightest at the tips and runs
	vec3 red = vec3(soft > 0.0 ? mix(mix(54., 39., smoothstep(0.58, 0.66, m.r)), 29., smoothstep(0.78, 0.86, m.r))
		: m.r > 0.82 ? 29. : m.r > 0.62 ? 39. : 54., 0., 0.) / 255.0;
	vec3 c = mix(skin, charred, w.burn);
	c = mix(c, red * (0.75 + 0.5 * lum), w.blood * instances[in_instance].WoundSide.w); // a little of the skin's shading through it; the skin itself as much as vr_wounds_blood_alpha leaves
	w.look = c; // (wet: darkened over the whole look after, QVR_ALIAS_FS_LIGHT)
	w.gloss = w.blood * 0.55 * instances[in_instance].WoundSide.w;
	w.flatten = w.blood * 0.75 * instances[in_instance].WoundSide.w;
	// embers: a fresh burn glows in its cracks, flickering (Quake's fullbright oranges, 232..236)
	if (m.a > 0.0 && w.burn > 0.0)
		w.glow = spot * step(0.6, m.g) * step(flick, m.a) * mix(vec3(183., 51., 15.), vec3(219., 127., 59.), flick) / 255.0 * (0.8 * m.a);
	return w;
}

// QVR: a wound's wet sheen (blood, water) in the model's own light, from its direction (no dynamic light): a tight
// highlight, and a little at grazing angles; the wet coat's a thin film's, glossier and wider.
vec3 WoundSheen(Wounds w, vec3 n)
{
	if (w.gloss <= 0.0 && w.wet <= 0.0)
		return vec3(0.0);
	vec3 v = normalize(-in_pos);
	vec3 l = normalize(in_bumplight.xyz);
	float ndh = max(dot(n, normalize(l + v)), 0.0);
	float s12 = pow(ndh, 12.0);
	float s24 = s12 * s12;
	float s = s24 * s24;
	float nv = 1.0 - clamp(dot(n, v), 0.0, 1.0);
	float nv2 = nv * nv;
	float f = nv2 * nv2;
	vec3 sheen = min(in_color.rgb, vec3(1.0)) * (w.gloss * s * 0.35 + w.wet * (s * 0.35 + s12 * 0.08 + f * 0.12));
	if (instances[in_instance].GloveShell.w > 1.5) // a brain chunk (VR_AliasWetCoat): its rim warm and red, the light come through the soft tissue
		sheen += min(in_color.rgb, vec3(1.0)) * vec3(0.13, 0.03, 0.026) * (nv2 * min(w.wet, 1.0));
	return sheen;
}

// QVR: the normal n tilted by a relief's slope along the skin (WoundsAt's slope: units a uv unit), from the derivatives
// of the position and the skin's coordinates: the relief's screen slopes, onto the surface (Mikkelsen's surface gradient).
vec3 WoundBump(vec3 n, vec2 slope, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy)
{
	vec3 r1 = cross(dpdy, n), r2 = cross(n, dpdx);
	float det = dot(dpdx, r1);
	if (abs(det) < 1e-12)
		return n;
	vec3 grad = (r1 * dot(slope, duvdx) + r2 * dot(slope, duvdy)) * sign(det);
	return normalize(abs(det) * n - grad);
}

// QVR: a glove's leather grain (vr_gloves): pebbles between thin crevices, a cellular pattern at g (cells): x the
// distance to the nearest crevice (F2 - F1), yz its slope (in cells), w the nearest pebble's own random 0..1 (its tone)
vec4 LeatherGrain(vec2 g)
{
	vec2 i = floor(g), f = g - i;
	float d1 = 8.0, d2 = 8.0, tone = 0.0;
	vec2 v1 = vec2(1.0), v2 = vec2(1.0);
	for (int y = -1; y <= 1; y++)
		for (int x = -1; x <= 1; x++)
		{
			uvec2 q = uvec2(ivec2(i) + ivec2(x, y) + 4096);
			uint h = (q.x * 1597334677u) ^ (q.y * 3812015801u);
			h *= 1597334677u;
			vec2 r = vec2(x, y) + 0.1 + 0.8 * vec2(uvec2(h, h * 747796405u) >> 8) * (1.0 / 16777216.0) - f;
			float d = dot(r, r);
			if (d < d1) { d2 = d1; v2 = v1; d1 = d; v1 = r; tone = float(h >> 24) / 255.0; }
			else if (d < d2) { d2 = d; v2 = r; }
		}
	d1 = sqrt(d1); d2 = sqrt(d2);
	return vec4(d2 - d1, v1 / max(d1, 1e-4) - v2 / max(d2, 1e-4), tone);
}

// QVR: a glove's leather where it covers (vr_gloves): its colour times its own relief, none of the skin's painted
// detail (nails, creases): the skin mask's A (make_skin_masks.py: its seams and stitches, 0.5 flat; read at ax/ay a
// texel along u/v for their slope), the hem's rolled edge (hem 0..1 over the edge band, dhem its slope a texel), and
// a pebbled grain of its own, faded out where a pebble would be under ~2 pixels. Out: the colour's shade, the relief's
// slope (in uv units, for WoundBump), its sheen's share. painted: a painted layer gives the grain (vr_glove_paint):
// this one's finer and fainter, a texture under it.
// retro (vr_glove_retro): no grain finer than a texel; each texel (texel: its index) a tone of its own instead.
float GloveLeather(vec2 uv, vec2 duvdx, vec2 duvdy, vec2 ts, float a, float ax, float ay, float hem, vec2 dhem, bool painted, bool retro, vec2 texel, out vec2 slope, out float gloss)
{
	float cells = painted ? 1.1 : 0.55; // grain cells a texel: the hand's 1.5 texels a mm, a pebble ~1.2 mm
	float grainK = painted ? 0.35 : 1.0;
	float px = cells * max(length(duvdx * ts), length(duvdy * ts)); // cells a pixel
	float fine = retro ? 0.0 : 1.0 - smoothstep(0.25, 0.6, px);
	vec2 s = 1.6 * vec2(ax - a, ay - a); // the seams (A 0.5 flat; 1.6 texels its full range)
	float roll = 0.6 * sin(3.14159 * hem);
	s += 0.6 * 3.14159 * cos(3.14159 * hem) * dhem; // the hem rolled over
	float pebble = 1.0, tone = 0.5;
	if (fine > 0.0)
	{
		vec4 gr = LeatherGrain(uv * ts * cells);
		float e = clamp(gr.x / 0.2, 0.0, 1.0);
		pebble = e * (2.0 - e); // 0 in a crevice, 1 on a pebble's top
		s += grainK * fine * 0.14 * 2.0 * (1.0 - e) * step(gr.x, 0.2) / 0.2 * gr.yz * cells;
		pebble = mix(0.85, pebble, fine * grainK);
		tone = mix(0.5, gr.w, fine * grainK);
	}
	if (retro && !painted) // the plain leather's texels mottled (the painted layer has its own blotches)
		tone = StumpRand(ivec3(ivec2(texel), 41));
	slope = s * vec2(1.0, ts.y / ts.x);
	float seam = clamp(1.0 + 1.8 * (a - 0.5), 0.3, 1.5); // grooves dark, stitches light
	gloss = clamp(seam, 0.0, 1.0) * mix(0.35, 1.0, pebble) * (0.5 + 0.5 * hem);
	return seam * (0.88 + 0.14 * pebble) * (0.96 + 0.08 * tone) * (1.0 - 0.3 * (1.0 - hem)) * (1.0 + 0.15 * roll);
}

// QVR: a glove's leather's sheen, soft and broad, in the model's own light (k: GloveLeather's gloss times its cover)
vec3 GloveSheen(vec3 n, float k)
{
	if (k <= 0.0 || dot(in_bumplight.xyz, in_bumplight.xyz) <= 0.0)
		return vec3(0.0);
	vec3 v = normalize(-in_pos);
	vec3 l = normalize(in_bumplight.xyz);
	float s = pow(max(dot(n, normalize(l + v)), 0.0), 18.0);
	float nv = 1.0 - clamp(dot(n, v), 0.0, 1.0);
	float nv2 = nv * nv;
	float f = nv2 * nv2;
	return min(in_color.rgb, vec3(1.0)) * k * (s * 0.12 + f * 0.05);
}

// QVR: a glove's leather in Quake's colour steps (vr_glove_retro): its brightness (the brightest channel) on one of a
// palette ramp's 16 levels (the darkest kept off black), its hue kept (the colour you chose), the level picked per
// texel (texel: its index) with a random dither near a step, as make_vrbody.py's pick() paints the body's skins; k
// 0..1 how much (0 where texels get smaller than a pixel: plain mipmapping there, no shimmer).
vec3 LeatherSteps(vec3 c, vec2 texel, float k)
{
	float top = max(max(c.r, c.g), c.b);
	if (k <= 0.0 || top <= 0.0)
		return c;
	float d = 0.5 + 0.5 * (StumpRand(ivec3(ivec2(texel), 23)) - 0.5); // (half a step: flat leather one level, its blotches in steps, not speckled)
	float q = max(floor(top * 16.0 + d), 1.0) / 16.0; // (never black: a dark glove's texels without black specks)
	return mix(c, c * (q / top), k);
}

// QVR: painted nails' gloss (vr_nail_gloss g 0..1; k the polish's cover): a clear coat's highlight in the model's own
// light, sharper and brighter the glossier, and the light round the model mirrored in it (Fresnel: most at grazing angles)
vec3 NailGloss(vec3 n, float k, float g)
{
	if (k <= 0.0 || g <= 0.0)
		return vec3(0.0);
	vec3 v = normalize(-in_pos);
	float nv = 1.0 - clamp(dot(n, v), 0.0, 1.0);
	float nv2 = nv * nv;
	float fres = 0.04 + 0.96 * (nv2 * nv2 * nv);
	vec3 lit = min(in_color.rgb, vec3(1.0));
	vec3 add = lit * min(AmbientCube(reflect(-v, n)), vec3(1.5)) * (fres * g);
	if (dot(in_bumplight.xyz, in_bumplight.xyz) > 0.0)
	{
		float p = mix(16.0, 160.0, g);
		float s = pow(max(dot(n, normalize(normalize(in_bumplight.xyz) + v)), 0.0), p) * (p + 8.0) / 25.0;
		add += lit * (s * 0.1 * (0.3 + g));
	}
	return add * k;
}

// QVR: a glove's painted relief (vr_glove_relief): its normal map (vr_render.cpp gloveHeightToNormals; green up, z kept:
// a mip's averaged normal) on n, in the frame BumpedNormalK uses, but read smooth as its paint is (no retro blocks)
vec3 GloveBump(vec2 uv, vec2 duvdx, vec2 duvdy, vec3 dpdx, vec3 dpdy, vec3 n, float strength)
{
	vec3 r1 = cross(dpdy, n), r2 = cross(n, dpdx);
	vec3 t = r1 * duvdx.x + r2 * duvdy.x, b = r1 * duvdx.y + r2 * duvdy.y;
	t *= inversesqrt(max(dot(t, t), 1e-24));
	b *= inversesqrt(max(dot(b, b), 1e-24));
	vec3 s = textureGrad(GloveHeightTex, uv, duvdx, duvdy).xyz * 2.0 - 1.0;
	return normalize((t * s.x - b * s.y) * strength + n * max(s.z, 0.05));
}

bool Morph(out vec3 seam)
{
	seam = vec3(0.0);
	if (in_morph == 0.0)
		return true;
	float a = abs(in_morph);
	float kind = floor(a * 0.5);
	float cut = (a - 2.0 * kind) * 1.1 - 0.05;
	vec3 mpos = in_morphpos.xyz * vec3(instances[in_instance].Ambient[3].w, instances[in_instance].Ambient[4].w, instances[in_instance].Ambient[5].w); // the model's units
	float n = 0.6 * MorphNoise(mpos * 0.45) + 0.4 * MorphNoise(mpos * 1.3 + 7.3);
	float d = n - cut;
	vec3 hot = kind > 1.5 ? vec3(0.5, 0.8, 2.4) : kind > 0.5 ? vec3(2.2, 1.4, 0.35) : vec3(2.4, 0.8, 0.15);
	seam = hot * 0.8 * (1.0 - smoothstep(0.0, 0.03, abs(d)));
	return in_morph > 0.0 ? d < 0.0 : d >= 0.0;
}

#include "alias/dents.glsl"
// QVR: flesh dents at this pixel (vr/vr_dents.cpp), measured in the rest pose: the crater's raw flesh (cover), the
// bloody rim round it, its depth and the depth's gradient (rest space), the nearest crater's distance in its radii.
struct Dented
{
	float cover, rim, depth, t;
	vec3 grad;
};
Dented DentsAt()
{
	Dented o = Dented(0.0, 0.0, 0.0, 1e9, vec3(0.0));
	vec4 di = instances[in_instance].Dent;
	float flesh = smoothstep(0.15, 0.85, in_restnor.w); // (none on a weapon, and where flesh meets it, faded)
	if (di.y < 0.5 || flesh <= 0.0)
		return o;
	o.depth = flesh * DentDepth(in_restpos, normalize(in_restnor.xyz), uint(di.x), uint(di.y), 1.5, o.t, o.grad);
	o.grad *= flesh;
	float tear = WoundNoise(in_restpos.xy * 1.3 + in_restpos.z * 0.71) * 0.65 + WoundNoise(in_restpos.yz * 3.7 + in_restpos.x * 0.53) * 0.35;
	float edge = o.t + (tear - 0.5) * 0.45; // torn, not round
	o.cover = (1.0 - smoothstep(0.62, 0.7, edge)) * flesh;
	o.rim = (1.0 - smoothstep(0.75, 1.35, edge)) * (flesh - o.cover);
	return o;
}
// Raw flesh: muscle in two reds, a little fat and sinew, darker and bloodier towards the crater's core.
vec3 DentFlesh(vec3 p, float t)
{
	float a = WoundNoise(p.xy * 2.3 + p.z * 0.73), b = WoundNoise(p.yz * 4.1 + p.x * 0.41 + 5.1);
	vec3 meat = mix(vec3(0.17, 0.024, 0.02), vec3(0.3, 0.075, 0.06), a);
	meat = mix(meat, vec3(0.44, 0.28, 0.21), smoothstep(0.8, 0.95, b) * 0.5);
	meat = mix(meat, vec3(0.36, 0.16, 0.125), smoothstep(0.5, 0.66, t) * 0.7); // the torn skin's pale lip
	return mix(meat, vec3(0.06, 0.004, 0.004), (1.0 - smoothstep(0.0, 0.55, t)) * 0.85); // the hole's dark, bloody depth
}
// The normal n bent by a dent's bowl: its height (minus the depth) on screen through the rest pose's derivatives, onto
// the surface (Mikkelsen's surface gradient, as WoundBump).
vec3 DentBump(vec3 n, vec3 grad, vec3 drdx, vec3 drdy, vec3 dpdx, vec3 dpdy)
{
	vec3 r1 = cross(dpdy, n), r2 = cross(n, dpdx);
	float det = dot(dpdx, r1);
	if (abs(det) < 1e-12)
		return n;
	float hx = -dot(grad, drdx), hy = -dot(grad, drdy);
	return normalize(abs(det) * n - sign(det) * (r1 * hx + r2 * hy));
}
