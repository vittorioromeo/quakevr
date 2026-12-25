#include "common/constants.glsl"
#ifdef QVR_PROBE_MPNOALIAS // qworld, vr_gles_define's probe: vr_gl_mediump left out of the models' shader
#undef QVR_MP
#define QVR_MP
#endif
#include "alias/instances.glsl"
// the frame data, lights and functions the alias fragment shader uses
#include "alias/framedata.glsl"
#include "lighting/lights.glsl"
#define LIGHT_CLUSTER_IMAGE_MODE readonly
#include "lighting/cluster_image.glsl"
#define QVR_RETRO_LUT QVR_RETRO_LUT_UNIT_ALIAS
#include "common/retro.glsl"
#include "lighting/shadows.glsl"
#include "lighting/ao.glsl"
#include "common/parallax.glsl"
#include "common/specular_aa.glsl" // the frame data, lights and functions the alias fragment shader uses
#include "common/noise.glsl"

layout(binding=0) uniform QVR_MP sampler2D Tex;
layout(binding=1) uniform QVR_MP sampler2D FullbrightTex;
layout(binding=2) uniform sampler2D NormalTex; // QVR
layout(binding=6) uniform sampler2D SkinMaskTex; // QVR: authored skin only
layout(binding=7) uniform sampler2D GloveTex; // QVR: a glove's painted leather (vr_glove_paint): RGB its detail, A its wear
layout(binding=8) uniform sampler2D GloveHeightTex; // QVR: ... its relief, made a normal map as it loaded (vr_render.cpp gloveHeightToNormals)
layout(binding=9) uniform sampler2D NailTex; // QVR: painted nails' mask (vr_nails; make_nail_mask.py): R the polish's cover

#if MODE == ALIASSHADER_NOPERSP && defined(QVR_NOPERSP_W) // QVR: ES without the extension: w-multiplied
	layout(location=0) in vec2 in_texcoord_w;
	#define in_texcoord (in_texcoord_w * gl_FragCoord.w)
#elif MODE == ALIASSHADER_NOPERSP
	layout(location=0) noperspective in vec2 in_texcoord;
#else
	layout(location=0) in vec2 in_texcoord;
#endif
layout(location=1) in QVR_MP vec4 in_color;
layout(location=2) in vec3 in_pos;
// the alias fragment shader's Quake VR inputs
layout(location=3) in vec3 in_nor; // QVR
layout(location=4) in float in_depth; // QVR
#ifdef QVR_NOPERSP_W // ES without NV_shader_noperspective_interpolation: w-multiplied (vr_glsafe.cpp esHeader)
layout(location=5) in vec2 in_coord_w; // QVR
#define in_coord (in_coord_w * gl_FragCoord.w)
#else
layout(location=5) noperspective in vec2 in_coord; // QVR
#endif
layout(location=6) flat in float in_glow; // QVR
layout(location=7) flat in float in_fbboost; // QVR
layout(location=8) flat in float in_pdepth; // QVR: parallax mapping's depth in units (vr_parallax_models; 0 off; negative: an authored map's, vr_parallax_authored)
layout(location=9) flat in vec4 in_bumplight; // QVR: xyz towards the model's light, w how much the bumps shade it
layout(location=10) flat in int in_instance; // QVR: for its Ambient
layout(location=11) in vec4 in_morphpos; // QVR: the pose's space: a gun's morph (vr/vr_render.cpp), an incandescent blade's mask; w a hot barrel's glow ramp
layout(location=12) flat in float in_morph; // QVR
layout(location=13) in float in_vao; // QVR: the model's own occlusion (vr/vr_ao.cpp)
layout(location=14) flat in float in_woundside; // QVR: 1 on its right side (vr/vr_wounds.cpp: your body's mask, one a side)
layout(location=15) flat in float in_retroset; // QVR: its retro textures' set (vr/vr_retro.h)
layout(location=16) in vec3 in_restpos; // QVR: flesh dents (vr/vr_dents.cpp): where in the model's rest pose
layout(location=17) in vec4 in_restnor; // QVR: ... its normal there, and its flesh (w: 0 a weapon)
layout(location=18) in vec4 in_stump; // QVR: a stump's flesh (StumpFlesh): xyz the rest pose's place, w how near a cut joint (1 its reach)
#ifdef QVR_APLAIN_VLIGHT
layout(location=19) in vec3 in_vlight; // QVR: the own light worked out at the vertices (QVR_ALIAS_VS_VLIGHT)
layout(location=20) in vec3 in_vdyn; // QVR: ... and the dynamic lights
#endif
#ifdef QVR_NO_SSBO_BARRELMASK // the driver's storage limits leave it out (vr/vr_gllimits.cpp): every triangle hot
#define QVR_BARRELMASK(i) 0xFFFFFFFFu
#else
layout(std430, binding=15) restrict readonly buffer BarrelMaskBuffer { uint BarrelMasks[]; }; // QVR: hot barrels' triangles, a bit each (vr/vr_barrelmask.cpp; ssbo16: was 16)
#define QVR_BARRELMASK(i) BarrelMasks[i]
#endif // the alias fragment shader's Quake VR inputs

#define OIT_OUTPUT_OUTPUT_NAME out_fragcolor
#include "common/oit_output.glsl"
#include "common/temporal.glsl" // temporal AA's motion vectors (vr/vr_temporal.cpp)
#include "common/temporal_out.glsl"

#include "alias/functions.glsl" // per-pixel lights, normal maps, ambient, wounds, morphs
// an armed humanoid's recolour by the weapon it spawned with (vr/vr_humlook.cpp, quakevr/humlook.txt): its skin's mask
// (2 bits a Quake texel: 0 left, 1 clothes, 2 pack; built from the skin's palette rows and our painted texels) and the
// dye that keeps the texel's shading: its luminance in the row's colour (pure: a red stays red, never pink), or its own
// colour times the row's (tint), by the row's strength
#ifdef QVR_NO_SSBO_HUMMASK // the driver's storage limits leave it out (vr/vr_gllimits.cpp): no recolour
#define QVR_HUMMASK(i) 0u
#else
layout(std430, binding=4) restrict readonly buffer HumMaskBuffer { uint HumMasks[]; }; // QVR: the recolours' masks (vr/vr_humlook.cpp; ssbo16: was 17)
#define QVR_HUMMASK(i) HumMasks[i]
#endif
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
#define PortalPlane FramePortalPlane
#define PortalMin FramePortalMin
#define PortalMax FramePortalMax
#ifndef QVR_MULTIVIEW // (a multiview twin's EyePos is the view's already: QVR_STEREO_VIEWS)
#define EyePos FrameEyePos
#endif
#include "common/behind_gate.glsl"
#ifndef QVR_MULTIVIEW
#undef EyePos
#endif // see-through models behind a teleporter shown in this view (QVR_ALIAS_FS_GLOW)
// The ES lite form (GL_AliasLiteDefines, C4j; QUEST_OPTIMISATIONS.md 6q): retro lighting (vr_retrolight 0: its frame data all
// 0, so RetroLight[5].z 0) taken out of main() as constants, as the world's QVR_WORLD_FS_LITE; after every function.
// vr_gles_define's probe (C4l): the models' retro textures' code out (vr_retro 0;
// C4m: no safe cut, QUEST_OPTIMISATIONS.md 6t)
#ifdef QVR_ALITE_NORETRO
#define RetroBegin(a, b, c, d, e, f, g) Retro = 0
#endif
#ifdef QVR_LITE_NORETROLIGHT
#define RetroLightBegin(a, b, c, d, e, f)
#define RetroLightModel(a, b, c)
#endif
// The models' plain form (glprogs.alias_plain, C4k; QUEST_OPTIMISATIONS.md 6r): a batch whose every instance leaves a
// feature off (vr_render.cpp VR_AliasPlainNeeds: its instance data's switch 0) is drawn by a program without that
// feature's code, as the lite form does for the settings; Adreno pays for an untaken branch's registers. Each
// QVR_APLAIN_* one feature: NOSKIN skin tone, gloves, nails, glove shells, forearm tint; NOGLOW hot blades and barrels,
// power-up and force grab glows; NOWOUNDS painted wounds and the wet coat; NODENTS flesh dents; NOSTUMP stumps; NOBUMP
// the normal map; NOMORPH morphs; NORIM rim light and reflections. Probes only (vr_gl_alias_plain_mask): NOAO the
// dynamic occlusion, NODLIGHTS the dynamic lights.
#ifdef QVR_APLAIN_NOSKIN
#define GloveSheen(b, c) vec3(0.0)
#define NailGloss(b, c, g) vec3(0.0)
#endif
#ifdef QVR_APLAIN_NOWOUNDS
#define WoundSheen(w, b) vec3(0.0)
#endif
#ifdef QVR_APLAIN_NORIM
#define ModelRimReflect(n, b, s, l) vec3(0.0)
#endif
#ifdef QVR_ALIAS_LEAN // questspikes3: the lean form (gl_shaders.c GL_AliasLeanDefines): no sheen; of the rim, the elite marker alone
#define WoundSheen(w, b) vec3(0.0)
#define ModelRimReflect(n, b, s, l) LeanElite(n)
vec3 LeanElite(vec3 n)
{
	vec4 el = instances[in_instance].Elite;
	if (el.w <= 0.)
		return vec3(0.);
	float ef = max(1.0 - abs(dot(n, normalize(-in_pos))), 1e-4);
	float halves = floor(el.w);
	float fill = (el.w - halves) * 2.0;
	return el.rgb * (fill + pow(ef, halves * 0.5) * (1.0 - fill));
}
#endif
#if defined(QVR_APLAIN_NOAO) || defined(QVR_ALITE_NOAO) // (C4x: the lite form's when the settings leave no occluder)
#define DynamicAO(p, n, s, c, d) 1.0
#endif
#ifdef QVR_APLAIN_NODLIGHTS
#define ModelDynamicLights(n, b, o, h, s) ((h) = 1.0, (s) = vec3(0.0), vec3(0.0))
#endif // the ES lite form's switches compiled out of main (GL_AliasLiteDefines; QUEST_OPTIMISATIONS.md 6q)
#ifdef QVR_PROBE_AMEDIUMP // vr_gles_define's probe (C5f): main's own floats at medium precision (the functions above keep highp)
precision mediump float;
#endif
void main()
{
// the Quake VR outputs written first (before any early return)
	QVR_TEMPORAL_WRITE(0.0); // QVR: first (before any early return)
#if defined(QVR_PROBE_FSCONST) || defined(QVR_PROBE_ALIASCONST) // vr_gles_define's probe (vr/vr_glsafe.cpp): a constant magenta (ALIASCONST: the models' alone, C4h)
	out_fragcolor = vec4(1.0, 0.0, 1.0, 1.0);
	return;
#endif
	vec2 uv = in_texcoord;
#ifdef QVR_APLAIN_NOSKIN // the models' plain form (QVR_ALIAS_FS_PLAIN)
	const bool gloveShell = false;
#else
	bool gloveShell = uv.x >= 1.5 && instances[in_instance].GloveShell.x > 0.0; // QVR: a glove's shell (its u 2 along)
#endif
	if (gloveShell)
		uv.x -= 2.0;
	vec3 dpdx = dFdx(in_pos), dpdy = dFdy(in_pos); // QVR: for the normal map (before any discard)
	vec3 drdx = dFdx(in_restpos), drdy = dFdy(in_restpos); // QVR: the rest pose's, for the flesh dents' bowls (DentBump)
	vec2 duvdx = dFdx(uv), duvdy = dFdy(uv);
	if (RetroLight[5].z > 0.) // QVR: retro lighting (vr_retrolight.h): the skin's grid, in its Quake texels (Retro.w: their share of the texture's)
	{
		vec4 rl_r = instances[in_instance].Retro;
		vec2 rl_size = vec2(textureSize(Tex, 0)) * (rl_r.w > 0.0 ? rl_r.w : 1.0);
		RetroLightBegin(uv * rl_size, duvdx * rl_size, duvdy * rl_size, dpdx, dpdy, RetroLight[4]);
	}
#ifdef QVR_APLAIN_NOMORPH // the models' plain form (QVR_ALIAS_FS_PLAIN)
	const vec3 morphSeam = vec3(0.0);
	const bool morphShown = true;
#else
	vec3 morphSeam; // QVR
	bool morphShown = Morph(morphSeam); // QVR: discarded at the end (after the derivatives)
#endif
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
#if !defined(QVR_LITE_NOPARALLAX) && !defined(QVR_ALIAS_LEAN)
	// QVR: parallax occlusion mapping (vr_parallax_models) on the skin's heights, in the triangle's own frame, with
	// fewer steps than the world's; read with the surface's mip level (the moved coordinates jump at occlusions)
	if (in_pdepth != 0.) // < 0: an authored map's heights (real steep relief: all the world's steps)
	{
		vec3 n = normalize(cross(dpdx, dpdy));
		n = dot(n, in_pos) > 0. ? -n : n; // facing the eye (in_pos is from it)
		// sooner out towards the outlines than on the world (from 50 to 70 degrees off the triangle; an authored map's real,
		// steep relief from 37 to 60): a model's
		// curved sides are seen at grazing angles all round, where the skin would slide the most
		float pdepth = abs(in_pdepth) * (in_pdepth < 0. ? smoothstep(0.5, 0.8, -dot(normalize(in_pos), n)) : smoothstep(0.34, 0.64, -dot(normalize(in_pos), n)));
		if (pdepth > 0.)
			uv = ParallaxUV(NormalTex, uv, duvdx, duvdy, dpdx, dpdy, n, in_pos, pdepth, in_pdepth < 0. ? max(Parallax.z, 8.0) : max(Parallax.z * 0.5, 4.0), vec4(0.));
	}
#endif // parallax occlusion mapping on the skin's heights
	if (RetroInfo.x > 0.0 && in_retroset >= 0.5) // QVR: retro textures (vr_retro.h)
	{
		vec4 retro = instances[in_instance].Retro;
		RetroBegin(in_retroset, retro.y > 0.0 ? retro.yz : vec2(textureSize(Tex, 0)), duvdx, duvdy, dpdx, dpdy, normalize(cross(dpdx, dpdy)));
	}
	QVR_MP vec4 result = Retro > 0 ? RetroSample(Tex, uv, duvdx, duvdy, true) : textureGrad(Tex, uv, duvdx, duvdy);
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
#ifndef QVR_APLAIN_NOSKIN
	{
		vec4 st = instances[in_instance].SkinTint, sr = instances[in_instance].SkinTintRange;
		if (st.w > 0.0 && in_texcoord.x < sr.x && in_texcoord.y < sr.w)
			seamFlat = st.w * smoothstep(sr.y, sr.z, in_texcoord.y);
		else if (st.w < 0.0)
			seamFlat = 1.0 - smoothstep(sr.w, sr.w - st.w - 1.0, in_stump.x);
		result.rgb = mix(result.rgb, st.rgb, seamFlat);
	}
#endif // bare forearms' ends tinted to the hand's skin
// the skin's masked texels dyed (Recolor: vr/vr_humlook.cpp instanceRows; [3].x 0: none); [3].w the mask shown (the
// Texture Studio's overlay: clothes green, pack blue, the rest dark red)
	{
		vec4 rm = instances[in_instance].Recolor[3];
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
#ifdef QVR_PROBE_AMIN // vr_gles_define's probe (C4m): the models' floor, the skin times the vertex light
	out_fragcolor = vec4(result.rgb * in_color.rgb, 1.0);
	return;
#endif
#if ALPHATEST
	// QVR: alpha to coverage (vr_alpha_coverage with MSAA; opaque draws): the alpha sharpened to about a pixel's
	// width round the cutoff gives the samples covered; without it, Quake's test
	float coverage = (result.a - 0.666) / max(fwidth(result.a), 1e-4) + 0.5;
	bool a2c = (ShadowFlags & 64u) != 0u && in_color.a >= 1.0;
	if (coverage < (a2c ? 0.0 : 0.5))
		discard;
#endif
#include "alias/light.glsl" // wounds, normal maps, occlusion, the model's light
#ifdef QVR_PROBE_ALIGHTEND // vr_gles_define's probe (C4m): the models' shader ended after their light
	out_fragcolor = vec4(result.rgb * light + spec, 1.0);
	return;
#endif
#if ALPHATEST
	result.rgb *= light;
#else
	result.rgb = mix(result.rgb, result.rgb * light, result.a); // light: the model's own (QVR_ALIAS_FS_LIGHT)
#endif
	result.rgb += spec; // QVR
	result.rgb += WoundSheen(wounds, bumped); // QVR: wet blood and water shine
	result.rgb += GloveSheen(bumped, leatherGloss * leatherCover); // QVR: a glove's leather's soft sheen
	result.rgb += NailGloss(bumped, nailCover, nails.w - 1.0); // QVR: painted nails' gloss (vr_nail_gloss)
	result.rgb += ModelRimReflect(n, bumped, skin, result.a); // QVR: rim light and reflections (vr/vr_envmap.cpp)
#ifdef QVR_PROBE_ARIMEND // vr_gles_define's probe (C4m): the models' shader ended before its glows, fog and output
	out_fragcolor = vec4(result.rgb, 1.0);
	return;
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
#elif defined(QVR_PROBE_ANOFB) || defined(QVR_APLAIN_NOFB) // vr_gles_define's probe (C5f); qtune: a batch whose skins have no fullbrights (gl_shaders.c ALIASVAR_NOFB): no fullbright fetch
	QVR_MP vec3 fullbright = vec3(0.0);
#else
	QVR_MP vec3 fullbright = Retro > 0 ? RetroSample(FullbrightTex, uv, duvdx, duvdy, false).rgb : textureGrad(FullbrightTex, uv, duvdx, duvdy).rgb; // QVR: uv moved by parallax mapping; retro textures
#endif
// fullbrights, wounds' glow, force grab's glow, morphs
	// QVR: the held weapons' dim fullbrights (sights) shine brighter, bright ones stay (vr/vr_emissive.cpp)
	fullbright *= 1.0 - max(wounds.blood, wounds.burn); // QVR: covered by a wound
	vec3 glowing = fullbright + emissive;
	result.rgb += fullbright + glowing * (in_fbboost * (1.0 - max(glowing.r, max(glowing.g, glowing.b))));
	result.rgb += wounds.glow; // QVR: a fresh burn's embers
#ifndef QVR_APLAIN_NOGLOW
	if (in_glow > 3.5) // QVR: an incandescent blade (vr/vr_meleehud.cpp hotGlow): 4 + 2 x its colour (16 levels a channel: r + 16g + 256b) + its strength (0..2); the metal glows from within, its bright parts most and yellower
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
#endif
	result.rgb += morphSeam; // QVR: a morph's glowing seam
// the opaque form (glprogs.alias_opaque, vr_gl_alias_opaque): no discard, so a
// tiler rejects hidden pixels before shading them (C4i)
#ifndef QVR_ALIAS_OPAQUE
	if (!morphShown) // QVR: this model is not there yet (or any more) in a morph
		discard;
	if (in_color.a < 1.0 && BehindShownGate(in_pos + EyePos)) // QVR: see-through, behind a teleporter shown in this view
		discard;
#endif // fullbrights, wounds' glow, force grab's glow, morphs
	result.rgb = QvrSceneTone(result.rgb); // QVR: above 1 in the eyes' float scene (vr_tonemap); rolled off straight into an eye's image
#ifndef QVR_PROBE_ANOFOG // vr_gles_define's probe (C5f): no fog
	float fog = exp2(abs(Fog.w) * -dot(in_pos, in_pos));
	fog = clamp(fog, 0.0, 1.0);
	result.rgb = mix(Fog.rgb, result.rgb, fog);
#endif
	out_fragcolor = result;
#if MODE == ALIASSHADER_DITHER || MODE == ALIASSHADER_NOPERSP
	// Note: sign bit is used as overbright flag
	if (abs(Fog.w) > 0.)
	{
		out_fragcolor.rgb = sqrt(out_fragcolor.rgb);
		if (ScreenDither != 0.) out_fragcolor.rgb += SCREEN_SPACE_NOISE() * ScreenDither; // QVR: 0 in the eyes (vr_dither: VR_SceneDither): no noise made to be multiplied by 0
		out_fragcolor.rgb *= out_fragcolor.rgb;
	}
#else
	if (ScreenDither != 0.) out_fragcolor.rgb += QvrScreenDither(out_fragcolor.rgb, ScreenDither); // QVR: 0 in the eyes (vr_dither: VR_SceneDither), but drawn straight into an image (negative: the eyes' own dither); no noise made to be multiplied by 0
#endif
}
