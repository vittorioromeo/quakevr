#include "common/constants.glsl"
#include "alias/instances.glsl"
// the frame data, lights and functions the alias fragment shader uses
#include "common/framedata.glsl"
#define QVR_MIXED_TEXTURES 1
#define ALIAS_TEXTURE(n) instances[in_instance].Textures[n]
#define Tex_ ALIAS_TEXTURE(ALIAS_TEX_SKIN)
#define FullbrightTex_ ALIAS_TEXTURE(ALIAS_TEX_FULLBRIGHT)
#define NormalTex_ ALIAS_TEXTURE(ALIAS_TEX_NORMAL)
#define Tex QVR_2D_MIXED(Tex_)
#define FullbrightTex QVR_2D_MIXED(FullbrightTex_)
#define SkinMaskTex QVR_2D_MIXED(ALIAS_TEXTURE(ALIAS_TEX_SKINMASK))
#define GloveTex QVR_2D_MIXED(ALIAS_TEXTURE(ALIAS_TEX_GLOVE))
#define GloveHeightTex QVR_2D_MIXED(ALIAS_TEXTURE(ALIAS_TEX_GLOVEHEIGHT))
#define NailTex QVR_2D_MIXED(ALIAS_TEXTURE(ALIAS_TEX_NAIL))
#include "lighting/lights.glsl"
#include "lighting/cluster_image.glsl"
#include "common/retro.glsl"
#include "lighting/shadows.glsl"
#include "lighting/ao.glsl"
#include "common/parallax.glsl"
#include "common/specular_aa.glsl" // the frame data, lights and functions the alias fragment shader uses
#include "common/noise.glsl"

#if MODE == ALIASSHADER_NOPERSP
	layout(location=0) noperspective in vec2 in_texcoord;
#else
	layout(location=0) in vec2 in_texcoord;
#endif
layout(location=1) in QVR_MP vec4 in_color;
layout(location=2) in vec3 in_pos;
// the alias fragment shader's Quake VR inputs
layout(location=3) in vec3 in_nor; // QVR
layout(location=2, component=3) in float in_depth; // QVR
layout(location=4) noperspective in vec2 in_coord; // QVR
layout(location=7) flat in float in_glow; // QVR
layout(location=7, component=1) flat in float in_fbboost; // QVR
layout(location=7, component=2) flat in float in_pdepth; // QVR: parallax mapping's depth in units (vr_parallax_models; 0 off; negative: an authored map's, vr_parallax_authored)
layout(location=8) flat in vec4 in_bumplight; // QVR: xyz towards the model's light, w how much the bumps shade it
layout(location=5) flat in int in_instance; // QVR: for its Ambient
layout(location=10) in vec4 in_morphpos; // QVR: the pose's space: a gun's morph (vr/vr_render.cpp), an incandescent blade's mask; w a hot barrel's glow ramp
layout(location=7, component=3) flat in float in_morph; // QVR
layout(location=3, component=3) in float in_vao; // QVR: the model's own occlusion (vr/vr_ao.cpp)
layout(location=9) flat in float in_woundside; // QVR: 1 on its right side (vr/vr_wounds.cpp: your body's mask, one a side)
layout(location=9, component=1) flat in float in_retroset; // QVR: its retro textures' set (common/retro.glsl)
layout(location=11) in vec3 in_restpos; // QVR: flesh dents (vr/vr_dents.cpp): where in the model's rest pose
layout(location=12) in vec4 in_restnor; // QVR: ... its normal there, and its flesh (w: 0 a weapon)
layout(location=13) in vec4 in_stump; // QVR: a stump's flesh (StumpFlesh): xyz the rest pose's place, w how near a cut joint (1 its reach)
layout(location=14) in vec3 in_vlight; // QVR: the own light worked out at the vertices (QVR_ALIAS_VS_VLIGHT)
layout(location=15) in vec3 in_vdyn; // QVR: ... and the dynamic lights
QVR_BUFFER(15) readonly buffer BarrelMaskBuffer { uint BarrelMasks[]; }; // QVR: hot barrels' triangles, a bit each (vr/vr_barrelmask.cpp; ssbo16: was 16)
#define QVR_BARRELMASK(i) BarrelMasks[i]

#define OIT_OUTPUT_OUTPUT_NAME out_fragcolor
#include "common/oit_output.glsl"
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp)
#include "common/temporal_out.glsl"

#include "alias/functions.glsl" // per-pixel lights, normal maps, ambient, wounds, morphs
// an armed humanoid's recolour by the weapon it spawned with (vr/vr_humlook.cpp, quakevr/humlook.txt): its skin's mask
// (2 bits a Quake texel: 0 left, 1 clothes, 2 pack; built from the skin's palette rows and our painted texels) and the
// dye that keeps the texel's shading: its luminance in the row's colour (pure: a red stays red, never pink), or its own
// colour times the row's (tint), by the row's strength
QVR_BUFFER(4) readonly buffer HumMaskBuffer { uint HumMasks[]; }; // QVR: the recolours' masks (vr/vr_humlook.cpp; ssbo16: was 17)
#define QVR_HUMMASK(i) HumMasks[i]
vec3 HumDye(vec3 c, vec4 col, vec2 lt) // col: the colour, its strength; lt: x the lightness's factor, y the tint's share
{
	float l = dot(c, vec3(0.299, 0.587, 0.114)) * lt.x;
	vec3 dyed = min(col.rgb * (l / max(dot(col.rgb, vec3(0.299, 0.587, 0.114)), 0.02)), vec3(1.0));
	vec3 tinted = min(c * lt.x * col.rgb / max(max(col.r, max(col.g, col.b)), 0.02), vec3(1.0));
	return mix(c, mix(dyed, tinted, lt.y), col.a);
}
vec3 HumHue(vec3 c, vec4 p, vec2 q) // clothhue2: a player's clothes, a hue shift: p x his hue (0..1), y his saturation's
{ // factor (1 as made), z his lightness (0.5 as made), w the saturation's floor; q x the strength, y the lightness's factor
	float mx = max(c.r, max(c.g, c.b)), mn = min(c.r, min(c.g, c.b)), l = (mx + mn) * 0.5;
	float s = (mx - mn) / max(1.0 - abs(2.0 * l - 1.0), 1e-4);
	s = clamp(mix(p.w, 1.0, clamp(s, 0.0, 1.0)) * p.y, 0.0, 1.0);
	float k = clamp(p.z * 2.0 - 1.0, -1.0, 1.0) * 0.85;
	l = clamp((k >= 0.0 ? l + (1.0 - l) * k : l * (1.0 + k)) * q.y, 0.0, 1.0); // (vr/vr_humlook.cpp humHue)
	vec3 h = clamp(abs(mod(p.x * 6.0 + vec3(0.0, 4.0, 2.0), 6.0) - 3.0) - 1.0, 0.0, 1.0);
	return mix(c, l + (1.0 - abs(2.0 * l - 1.0)) * s * (h - 0.5), q.x);
} // HSL for the armed humanoids' recolours (vr/vr_humlook.cpp)
#include "common/behind_gate.glsl"
// The models' plain form (glprogs.alias_plain, C4k; QUEST_OPTIMISATIONS.md 6r): a batch whose every instance leaves a
// feature off (vr_render.cpp VR_AliasPlainNeeds: its instance data's switch 0) is drawn without that
// feature's code (QVR_SETTINGS); Adreno pays for an untaken branch's registers. Each
// MODEL_* one feature: NOSKIN skin tone, gloves, nails, glove shells, forearm tint; NOGLOW hot blades and barrels,
// power-up and force grab glows; NOWOUNDS painted wounds and the wet coat; NODENTS flesh dents; NOSTUMP stumps; NOBUMP
// the normal map; NOMORPH morphs; NORIM rim light and reflections. Probes only (vr_gl_alias_plain_mask): NOAO the
// dynamic occlusion, NODLIGHTS the dynamic lights.
// Skin texels, shared by the .mdl and its posed copies. Width, height, centre of the eyes.
vec4 FaceGrid(int kind)
{
	const vec4 grid[] = vec4[](
		vec4(256, 256, 66, 220),    // grunt
		vec4(576, 384, 138, 36.5),  // enforcer
		vec4(256, 256, 127.5, 244.5), // knight
		vec4(512, 196, 80.5, 40),   // death knight
		vec4(320, 160, 67.5, 19.5),  // AD death guard and crossbow knight
		vec4(512, 256, 150.5, 36));  // ogre
	return grid[kind];
}

// The grunt and ogre have exposed jaws. Keep their teeth and lips on the original texel grid.
vec3 VoiceMouth(vec3 skin, vec2 uv, float voice)
{
	int kind = int(voice) - 1;
	if (kind != 0 && kind != 5)
		return skin;
	float open = fract(voice) * 2.0;
	// Centre at the top lip, half width, maximum depth.
	vec4 j = kind == 0 ? vec4(66, 228, 7, 6) : vec4(150, 46, 14, 9);
	vec2 p = floor(uv * FaceGrid(kind).xy) + vec2(0.5, 0) - j.xy;
	float x = p.x / j.z;
	float depth = floor(1.5 + open * (j.w - 1.0));
	float y = p.y - floor(2.0 * x * x);
	if (abs(x) >= 1.0 || y < 0.0 || y >= depth - floor(x*x*depth*0.75))
		return skin;
	vec3 inside = vec3(0.047, 0.016, 0.012);
	float tooth = mod(floor(p.x), kind == 5 ? 4.0 : 3.0);
	if (y < 1.0 + float(kind == 5 && tooth == 1.0) && abs(x) < 0.8 && depth >= 3.0)
		inside = vec3(0.53, 0.39, 0.27) * (tooth == 0.0 ? 0.45 : 1.0);
	else if (y >= depth - 1.0 && abs(x) < 0.55)
		inside = vec3(0.30, 0.072, 0.050);
	return mix(skin, inside, 0.90);
}

// A trail of six short-lived particles per eye. Draw them in skin coordinates so they stay
// on the moving lids and share the eyes' emission, pulse, depth test and stereo placement.
float EyeFlame(vec2 p, float phase)
{
	if (abs(p.x) > 1.6 || p.y < -6.5 || p.y > 1.0)
		return 0.0;
	float flame = 0.0;
	for (int i = 0; i < 6; ++i)
	{
		float age = fract(phase + float(i) / 6.0);
		float drift = sin(6.283185 * (age + float(i) * 0.38197));
		vec2 centre = vec2(drift * (0.08 + age * 0.52), -age * (5.0 + 0.8 * drift));
		vec2 d = (p - centre) / (vec2(0.61, 1.85) * (1.0 - 0.58 * age));
		flame += max(0.0, 1.0 - dot(d, d)) * (1.0 - age) * 0.68;
	}
	return flame;
}

// Shape is half the separation, radii and brow slope. The enforcer has one lens.
float EliteEyes(float layoutId, vec2 uv, vec2 dx, vec2 dy)
{
	int kind = clamp(int(layoutId) - 1, 0, 5);
	const vec4 shape[] = vec4[](
		vec4(6, 2.8, 1.4, 0.1),
		vec4(0, 3.2, 2.3, 0),
		vec4(7, 2.6, 1.45, 1.05),
		vec4(7, 3.8, 1.8, 0.3),
		vec4(4, 1.8, 1.0, 0.25),
		vec4(10, 4.1, 1.65, 0.22));
	// Creatures reuse their unused dye rows. The mask selector stays zero.
	bool creature = layoutId >= 7.0;
	vec4 g = creature ? instances[in_instance].Recolor[0] : FaceGrid(kind);
	vec4 s = creature ? instances[in_instance].Recolor[1] : shape[kind];
	vec2 p = uv * g.xy;
	// Crisp individual texels up close. Filter the slit when it gets smaller than a pixel.
	vec2 footprint = (abs(dx) + abs(dy)) * g.xy;
	vec2 offset = p - g.zw;
	float side = s.x == 0.0 ? 0.0 : (offset.x < 0.0 ? -1.0 : 1.0);
	float phase = fract(layoutId);
	float flame = 0.0;
	if (phase > 0.0)
	{
		// The enforcer's visor ends at row 30 and the lip of the helmet starts at 24.
		if (kind == 1)
			offset.y += clamp(-offset.y - 6.5, 0.0, 6.0);
		flame = EyeFlame((offset - vec2(side * s.x, 0)) / s.yz, Time * 2.4 + phase + side * 0.317);
	}
	p = mix(floor(p) + 0.5, p, smoothstep(vec2(0.35), vec2(1.0), footprint)) - g.zw;
	p.x = abs(p.x) - s.x;
	p.y += p.x * s.w;
	vec2 radius = s.yz + min(footprint * 0.35, s.yz);
	p /= radius;
	float d = dot(p, p);
	return (1.0 - smoothstep(0.1, 1.1, d) + 0.18 * max(0.0, 1.0 - d * 0.2) + flame) *
		(s.y * s.z) / (radius.x * radius.y);
}

vec3 EliteMarker(vec3 n, vec2 uv, vec2 dx, vec2 dy)
{
	vec4 el = instances[in_instance].Elite;
	if (el.w < 0.)
		return el.rgb * EliteEyes(-el.w, uv, dx, dy);
	if (el.w == 0.)
		return vec3(0.);
	float ef = max(1.0 - abs(dot(n, normalize(-in_pos))), 1e-4);
	float halves = floor(el.w);
	float fill = (el.w - halves) * 2.0;
	return el.rgb * (fill + pow(ef, halves * 0.5) * (1.0 - fill));
}
void main()
{
// the Quake VR outputs written first (before any early return)
	QVR_TEMPORAL_WRITE(0.0); // QVR: first (before any early return)
	vec2 uv = in_texcoord;
	bool gloveShell = (QVR_SETTINGS & QVR_MODEL_NO_SKIN) == 0u && uv.x >= 1.5 && instances[in_instance].GloveShell.x > 0.0; // QVR: a glove's shell (its u 2 along)
	if (gloveShell)
		uv.x -= 2.0;
	vec3 dpdx = dFdx(in_pos), dpdy = QVR_DFDY(in_pos); // QVR: for the normal map (before any discard)
	vec3 drdx = dFdx(in_restpos), drdy = QVR_DFDY(in_restpos); // QVR: the rest pose's, for the flesh dents' bowls (DentBump)
	vec2 duvdx = dFdx(uv), duvdy = QVR_DFDY(uv);
	if (RetroLight[5].z > 0.) // QVR: retro lighting (lighting/retrolight.glsl): the skin's grid, in its Quake texels (Retro.w: their share of the texture's)
	{
		vec4 rl_r = instances[in_instance].Retro;
		vec2 rl_size = vec2(textureSize(Tex, 0)) * (rl_r.w > 0.0 ? rl_r.w : 1.0);
		RetroLightBegin(uv * rl_size, duvdx * rl_size, duvdy * rl_size, dpdx, dpdy, RetroLight[4]);
	}
	vec3 morphSeam = vec3(0.0); // QVR
	bool morphShown = true;
	if ((QVR_SETTINGS & QVR_MODEL_NO_MORPH) == 0u)
		morphShown = Morph(morphSeam); // QVR: discarded at the end (after the derivatives)
#if MODE == ALIASSHADER_NOPERSP
// no half-texel shift back to the software renderer's texel corners (upstream's `uv -= 0.5 / size`): the skin is
// read at the texel centres the mesh's ST put the vertices on (gl_mesh.c's + 0.5), as the standard path reads it. Quake VR's
// guns map most faces to a line or a point of the skin (1021 of the shotgun's 1576 triangles), so with the shift every
// sample sat exactly on a texel boundary and rounding read the texels either side of it: the glow strips next to
// them showed as red, orange and white specks over the shotgun and the super shotgun (r_softemu_mdl_warp 1;
// archive/ROUND22.md, "Glowing specks, part 3"). A linear gl_texturemode blended them in half.
	QVR_MP vec4 result = textureLod(Tex, uv, 0.);
#else
// parallax occlusion mapping on the skin's heights (none in the ES lite form without parallax: every in_pdepth 0)
#if !QVR_ALIAS_LEAN
	// QVR: parallax occlusion mapping (vr_parallax_models) on the skin's heights, in the triangle's own frame, with
	// fewer steps than the world's; read with the surface's mip level (the moved coordinates jump at occlusions)
	if ((QVR_SETTINGS & QVR_NO_PARALLAX) == 0u && in_pdepth != 0.) // < 0: an authored map's heights (real steep relief: all the world's steps)
	{
		vec3 n = normalize(cross(dpdx, dpdy));
		n = dot(n, in_pos) > 0. ? -n : n; // facing the eye (in_pos is from it)
		// sooner out towards the outlines than on the world (from 50 to 70 degrees off the triangle; an authored map's real,
		// steep relief from 37 to 60): a model's
		// curved sides are seen at grazing angles all round, where the skin would slide the most
		float pdepth = abs(in_pdepth) * (in_pdepth < 0. ? smoothstep(0.5, 0.8, -dot(normalize(in_pos), n)) : smoothstep(0.34, 0.64, -dot(normalize(in_pos), n)));
		if (pdepth > 0.)
			uv = ParallaxUV(NormalTex_, uv, duvdx, duvdy, dpdx, dpdy, n, in_pos, pdepth, in_pdepth < 0. ? max(Parallax.z, 8.0) : max(Parallax.z * 0.5, 4.0), vec4(0.));
	}
#endif // parallax occlusion mapping on the skin's heights
	if ((QVR_SETTINGS & QVR_NO_RETRO) == 0u && RetroInfo.x > 0.0 && in_retroset >= 0.5) // QVR: retro textures (common/retro.glsl)
	{
		vec4 retro = instances[in_instance].Retro;
		RetroBegin(in_retroset, retro.y > 0.0 ? retro.yz : vec2(textureSize(Tex, 0)), duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));
	}
	QVR_MP vec4 result; // (no ?: with RetroSample, which is of full precision: the other read would be too)
	if (Retro > 0)
		result = RetroSample(Tex_, uv, duvdx, duvdy, true);
	else
		result = textureGrad(Tex, uv, duvdx, duvdy);
#endif
// the wrist's shared look (armseams; vr/vr_view.cpp skinTint): a bare forearm's skin block's rows towards the wrist
// (SkinTint.w > 0: SkinTintRange x below this u, from v y to v z, below v w) turn into SkinTint's colour, the hand's
// clean skin round its wrist, all of it over the lip on the base of the hand; its jointed hand (SkinTint.w < 0) fades
// out of the same colour by its rest pose's x (in_stump.xyz: QVR_ALIAS_VS_WOUNDSIDE sets it; from SkinTintRange.w, all of it, to
// -w - 1 further, none: every island alike, the thumb's base too), so that the two are alike wherever either shows
// (the hand pokes out through the lip here and there as the wrist bends) and no edge shows where the lip ends.
// seamFlat: how much of it (the skin's relief fades with it: QVR_ALIAS_FS_LIGHT; a glove's leather does not: its
// painted layer on the cuff is the hand's own leather carried on, armseams2)
	float seamFlat = 0.0;
	if ((QVR_SETTINGS & QVR_MODEL_NO_SKIN) == 0u)
	{
		vec4 st = instances[in_instance].SkinTint, sr = instances[in_instance].SkinTintRange;
		if (st.w > 0.0 && in_texcoord.x < sr.x && in_texcoord.y < sr.w)
			seamFlat = st.w * smoothstep(sr.y, sr.z, in_texcoord.y);
		else if (st.w < 0.0)
			seamFlat = 1.0 - smoothstep(sr.w, sr.w - st.w - 1.0, in_stump.x);
		result.rgb = mix(result.rgb, st.rgb, seamFlat);
	}
// [3].x selects the skin mask. [3].w > 0 shows the Texture Studio overlay (clothes green,
// pack blue, the rest dark red). A negative value carries -(face layout + 1 + jaw opening / 2).
	{
		vec4 rm = instances[in_instance].Recolor[3];
		if (rm.w < 0.0)
			result.rgb = VoiceMouth(result.rgb, uv, -rm.w);
		if (rm.x > 0.0)
		{
			ivec2 rs = ivec2(rm.yz);
			ivec2 rt = clamp(ivec2(fract(uv) * rm.yz), ivec2(0), rs - 1);
			uint ri = uint(rt.y * rs.x + rt.x);
			uint rk = (QVR_HUMMASK(uint(rm.x) - 1u + (ri >> 4u)) >> ((ri & 15u) * 2u)) & 3u;
			vec4 rl = instances[in_instance].Recolor[2];
			if (rk == 1u && rl.y < 0.0) // (a player's clothes: a hue shift, [1] its parameters)
				result.rgb = HumHue(result.rgb, instances[in_instance].Recolor[1], vec2(instances[in_instance].Recolor[0].a, rl.x));
			else if (rk == 1u)
				result.rgb = HumDye(result.rgb, instances[in_instance].Recolor[0], rl.xy);
			else if (rk == 2u && rl.y >= 0.0)
				result.rgb = HumDye(result.rgb, instances[in_instance].Recolor[1], rl.zw);
			if (rm.w > 0.0 && rk != 3u)
				result.rgb = mix(result.rgb, rk == 1u ? vec3(0.1, 0.9, 0.2) : rk == 2u ? vec3(0.2, 0.4, 1.0) : vec3(0.4, 0.0, 0.0), rk == 0u ? 0.3 : 0.55);
			if (rk == 3u)
				result.rgb = mix(result.rgb, vec3(1.0, 0.85, 0.1), 0.75);
		}
	} // an armed humanoid's recolour by its weapon (vr/vr_humlook.cpp)
#if ALPHATEST
	// QVR: alpha to coverage (vr_alpha_coverage with MSAA; opaque draws): the alpha sharpened to about a pixel's
	// width round the cutoff gives the samples covered; without it, Quake's test
	float coverage = (result.a - 0.666) / max(fwidth(result.a), 1e-4) + 0.5;
	bool a2c = (ShadowFlags & 64u) != 0u && in_color.a >= 1.0;
	if (coverage < (a2c ? 0.0 : 0.5))
		discard;
#endif
#include "alias/light.glsl" // wounds, normal maps, occlusion, the model's light
#if ALPHATEST
	result.rgb *= light;
#else
	result.rgb = mix(result.rgb, result.rgb * light, result.a); // light: the model's own (QVR_ALIAS_FS_LIGHT)
#endif
#if !QVR_ALIAS_LEAN
	result.rgb += spec; // QVR
	if ((QVR_SETTINGS & QVR_MODEL_NO_WOUNDS) == 0u)
		result.rgb += WoundSheen(wounds, bumped); // QVR: wet blood and water shine
#endif
	if ((QVR_SETTINGS & QVR_MODEL_NO_SKIN) == 0u)
	{
		result.rgb += GloveSheen(bumped, leatherGloss * leatherCover); // QVR: a glove's leather's soft sheen
		result.rgb += NailGloss(bumped, nailCover, nails.w - 1.0); // QVR: painted nails' gloss (vr_nail_gloss)
	}
	// Emissive on both shading paths, before fog and scene tonemapping.
#if QVR_ALIAS_LEAN
	result.rgb += EliteMarker(n, uv, duvdx, duvdy);
#else
	if ((QVR_SETTINGS & QVR_MODEL_NO_RIM) == 0u)
	{
		result.rgb += ModelRimReflect(n, bumped, skin, result.a); // QVR: rim light and reflections (vr/vr_envmap.cpp)
		result.rgb += EliteMarker(n, uv, duvdx, duvdy);
	}
#endif
#if POSEVERTTYPE == 2
	result.a *= in_color.a;
#else
	result.a = in_color.a;
#endif
#if ALPHATEST
	if (a2c)
		result.a = clamp(coverage, 0.0, 1.0); // QVR: the samples it covers (GL_SAMPLE_ALPHA_TO_ONE writes 1)
#endif
#if MODE == ALIASSHADER_NOPERSP
	QVR_MP vec3 fullbright = textureLod(FullbrightTex, uv, 0.).rgb; // fullbright: dimmed or boosted (QVR_ALIAS_FS_GLOW)
#else
	QVR_MP vec3 fullbright = vec3(0.0);
	if ((QVR_SETTINGS & QVR_MODEL_NO_FULLBRIGHT) == 0u) // (a batch whose skins have none: no fetch)
	{
		if (Retro > 0) // retro textures
			fullbright = RetroSample(FullbrightTex_, uv, duvdx, duvdy, false).rgb;
		else
			fullbright = textureGrad(FullbrightTex, uv, duvdx, duvdy).rgb; // QVR: uv moved by parallax mapping
	}
#endif
// fullbrights, wounds' glow, force grab's glow, morphs
	// QVR: the held weapons' dim fullbrights (sights) shine brighter, bright ones stay (vr/vr_emissive.cpp)
	fullbright *= 1.0 - max(wounds.blood, wounds.burn); // QVR: covered by a wound
	vec3 glowing = fullbright + emissive;
	result.rgb += fullbright + glowing * (in_fbboost * (1.0 - max(glowing.r, max(glowing.g, glowing.b))));
	result.rgb += wounds.glow; // QVR: a fresh burn's embers
	if ((QVR_SETTINGS & QVR_MODEL_NO_GLOW) != 0u)
	{
	}
	else if (in_glow > 3.5) // QVR: an incandescent blade (vr/vr_meleehud.cpp hotGlow): 4 + 2 x its colour (16 levels a channel: r + 16g + 256b) + its strength (0..2); the metal glows from within, its bright parts most and yellower
	{
		vec4 hb = instances[in_instance].HotBlade; // QVR: only the blade glows: a plane across it in the pose's space (vr/vr_hotblade.cpp bladePlane; zero: all of it)
		vec4 hbar = instances[in_instance].Barrel; // QVR: a hot gun barrel (vr/vr_hotblade.cpp barrelInstance): its ramp along its rest pose, past 1.5 its marked triangles only (BarrelMasks from x - 2: vr/vr_barrelmask.cpp); w the mask shown flat (painted)
		float hmask = hb == vec4(0.0) ? 1.0 : clamp(dot(in_morphpos.xyz, hb.xyz) + hb.w, 0.0, 1.0);
		if (hbar.x > 0.5)
		{
			hmask = hbar.w > 0.5 ? 1.0 : clamp(in_morphpos.w, 0.0, 1.0);
			uint htri = uint(gl_PrimitiveID);
			if (hbar.x > 1.5 && ((QVR_BARRELMASK(uint(hbar.x) - 2u + (htri >> 5u)) >> (htri & 31u)) & 1u) == 0u)
				hmask = 0.0;
		}
		float hv = in_glow - 4.0;
		float hcode = floor(hv * 0.5);
		float hs = (hv - 2.0 * hcode) * hmask * hmask * (3.0 - 2.0 * hmask);
		vec3 hcolor = vec3(mod(hcode, 16.0), mod(floor(hcode / 16.0), 16.0), floor(hcode / 256.0)) / 15.0;
		float hlum = dot(skin, vec3(0.3, 0.59, 0.11));
		float hrim = 1.0 - abs(dot(normalize(in_nor), normalize(-in_pos)));
		hcolor = mix(hcolor, vec3(1.0, 0.85, 0.55), clamp(hlum * hs - 0.2, 0.0, 0.45));
		result.rgb = result.rgb * (1.0 - 0.3 * min(hs, 1.0)) + hcolor * hs * (0.1 + 0.9 * hlum + 0.45 * hrim * hrim);
	}
	else if (in_glow < -1.5) // QVR: a power-up's glow on your hands and body (vr/vr_view.cpp powerupGlow: Quad's blue, the pentagram's red, the biosuit's green): -2 - 2 x its colour (16 levels a channel: r + 16g + 256b) - its strength (0..1); a soft rim over a faint wash, none right at the eyes
	{
		float qv = -in_glow - 2.0;
		float qcode = floor(qv * 0.5);
		float qs = qv - 2.0 * qcode;
		vec3 qcolor = vec3(mod(qcode, 16.0), mod(floor(qcode / 16.0), 16.0), floor(qcode / 256.0)) / 15.0;
		float qrim = 1.0 - abs(dot(normalize(in_nor), normalize(-in_pos)));
		float qnear = smoothstep(6.0, 16.0, length(in_pos));
		result.rgb += qcolor * (qs * qnear * (pow(qrim, 2.5) * 1.4 + 0.08));
	}
	else if (in_glow != 0.) // QVR: force grab's glow round the edges (vr/vr_fgfx.cpp); negative, the counter's (vr/vr_meleehud.cpp)
	{
		float rim = 1.0 - abs(dot(normalize(in_nor), normalize(-in_pos)));
		vec3 glowColor = in_glow > 1.5 ? vec3(1.0, 0.12, 0.06) : in_glow > 0. ? SceneTone.yzw : vec3(1.0, 0.66, 0.2); // QVR: the player's hue; the counter's gold; the toolgun remover's red (2..3: vr/vr_toolgun.cpp)
		float glowStrength = in_glow > 1.5 ? in_glow - 2.0 : abs(in_glow);
		result.rgb += glowColor * glowStrength * (pow(rim, 2.0) * 1.1 + (in_glow > 0. ? 0.08 : 0.12));
	}
	result.rgb += morphSeam; // QVR: a morph's glowing seam
// the opaque form (glprogs.alias_opaque, vr_gl_alias_opaque): no discard, so a
// tiler rejects hidden pixels before shading them (C4i)
#if !QVR_ALIAS_OPAQUE
	if (!morphShown) // QVR: this model is not there yet (or any more) in a morph
		discard;
	if (in_color.a < 1.0 && BehindShownGate(in_pos + EyePos)) // QVR: see-through, behind a teleporter shown in this view
		discard;
#endif // fullbrights, wounds' glow, force grab's glow, morphs
	result.rgb = QvrSceneTone(result.rgb); // QVR: above 1 in the eyes' float scene (vr_tonemap); rolled off straight into an eye's image
	float fog = exp2(abs(BatchFog.w) * -dot(in_pos, in_pos));
	fog = clamp(fog, 0.0, 1.0);
	result.rgb = mix(BatchFog.rgb, result.rgb, fog);
	out_fragcolor = result;
#if MODE == ALIASSHADER_DITHER || MODE == ALIASSHADER_NOPERSP
	// Note: sign bit is used as overbright flag
	if (abs(BatchFog.w) > 0.)
	{
		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
		if (BatchScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * BatchScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0
		out_fragcolor.rgb *= out_fragcolor.rgb;
	}
#else
	if (BatchScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, BatchScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
}
