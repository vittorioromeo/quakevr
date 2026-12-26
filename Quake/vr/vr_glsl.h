/*
Copyright (C) 2020-2026 Vittorio Romeo and Quake VR contributors

This program is free software; you can redistribute it and/or
modify it under the terms of the GNU General Public License
as published by the Free Software Foundation; either version 2
of the License, or (at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.

See the GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
*/

// vr_glsl.h -- Quake VR's GLSL in Ironwail's shaders, kept out of gl_shaders.h (which includes this file before its
// own snippets): each macro here is spliced into a shader there by name, at a line marked // QVR. Macros only, so
// that the upstream snippets they use (LIGHT_BUFFER, NOISE_FUNCTIONS, ...) are expanded where the shader is defined.
// Everything here is the same text the shaders had inline (docs/vr-port/IRONWAIL_DIFF.md).

#pragma once

#include "vr_blood.h"
#include "vr_carvedtext_glsl.h" // CARVEDTEXT_*, the signs' cut letters (vr_carvedtext.cpp)
#include "vr_tonemap.h"         // QVR_TONE_GLSL, the eyes' tone curve and grade (the post-process and the mirror)
#include "vr_flatfov_glsl.h"    // QVR_FLATFOV_POINT_GLSL, flatscreen play's model FOV
#include "vr_retro.h"           // QVR_RETRO_GLSL, retro textures (the world and model shaders)
#include "vr_retrolight.h"      // QVR_RETROLIGHT_GLSL, retro lighting (in SHADOW_FUNCTIONS)
#include "vr_viewuv_glsl.h" // QVR_VIEW_UV_GLSL, a uv over a view's drawn part to its targets' (the post-process, the mirror)

// the eyes' bloom (vr_bloom.cpp), under-water view (vr/vr_water.cpp), tone curve, grade and dither (vr/vr_tonemap.cpp)
#define QVR_POSTPROCESS_UNIFORMS                                                                                                                                                                                                                                                         \
    "layout(binding=2) uniform sampler2D BloomTexture; // QVR: an eye's glow (vr_bloom.cpp)\n"                                                                                                                                                                                           \
    "layout(location=1) uniform float BloomStrength; // QVR\n"                                                                                                                                                                                                                           \
    "layout(binding=6) uniform sampler2D WaterScene; // QVR: GammaTexture read smoothly, under water (vr/vr_water.cpp)\n"                                                                                                                                                                \
    "layout(location=2) uniform vec4 WaterParams; // QVR: time, wobble and blur (of the height; both 0: not under water)\n"                                                                                                                                                              \
    "layout(location=3) uniform vec4 WaterProj; // QVR: the projection: ndc x = x + y * left / forward, ndc y = z + w * up / forward\n"                                                                                                                                                  \
    "layout(location=4) uniform vec3 WaterFwd; // QVR: the eye's axes in the world\n"                                                                                                                                                                                                    \
    "layout(location=5) uniform vec3 WaterLeft; // QVR\n"                                                                                                                                                                                                                                \
    "layout(location=6) uniform vec3 WaterUp; // QVR\n"                                                                                                                                                                                                                                  \
    "layout(binding=3) uniform sampler3D GradeLUT; // QVR: the eye's colour grade (vr_grade; vr/vr_tonemap.cpp)\n"                                                                                                                                                                       \
    "layout(location=7) uniform vec4 Tone; // QVR: exposure (0: no tone curve), the curve's knee and white point, the grade's strength (0: none)\n"                                                                                                                                      \
    "layout(location=8) uniform vec4 Dither; // QVR: the eye's last dither: amplitude (0: none), the right eye's own noise (1), frame offset (0: fixed), unused\n"                                                                                                                       \
    "layout(location=9) uniform vec4 SlowLook; // QVR: bullet time's look (vr/vr_bullettime.cpp): strength (0: none), desaturation, vignette; w: the comfort vignette (vr_input.cpp)\n"                                                                                                  \
    "layout(location=10) uniform vec3 SlowTint; // QVR: ... its tint\n"                                                                                                                                                                                                                  \
    "layout(binding=7) uniform sampler2D VisorMask; // QVR: the flat-screen visor's layer (vr/vr_visor.cpp): its alpha left out of bullet time's look\n"                                                                                                                                 \
    "layout(location=11) uniform vec4 VisorRect; // QVR: ... the view's rectangle it covers (x, y, w, h; w 0: none)\n"                                                                                                                                                                   \
    "layout(location=12) uniform vec4 PostView; // QVR: the view's drawn size (xy, pixels: its targets may be larger, dynamic resolution's ceiling: vr/vr_stereo.hpp ViewSize), zw its lower left corner in the target (0 but the in-tile pass's part of an image: vr_eye_rect_place)\n" \
    "layout(location=13) uniform vec4 BloomMap; // QVR: QvrViewUV's map of the glow (vr/vr_bloom.cpp)\n"                                                                                                                                                                                 \
    "layout(location=14) uniform vec4 SceneMap; // QVR: ... of the scene's colours (WaterScene)\n"                                                                                                                                                                                       \
    "layout(location=15) uniform vec4 WaterTile; // QVR: splitscreen (uwseat): the seat's tile this draw warps in (x, y, w, h, pixels; w 0: the whole view)\n"                                                                                                                           \
    "\n" QVR_TONE_GLSL QVR_VIEW_UV_GLSL

// under water, the view wobbled and blurred; the bloom added
#define QVR_POSTPROCESS_WATER_BLOOM                                                                                                                               \
    "	vec2 pp_size = PostView.xy; // QVR: the view's size, its drawn part (QVR_POSTPROCESS_GRADE_DITHER's too: its targets may be larger)\n"                      \
    "	vec2 buv = gl_FragCoord.xy / pp_size;\n"                                                                                                                    \
    "	if (WaterParams.y + WaterParams.z > 0.0) // QVR: under water: a slow wobble of the direction looked in, in the world\n"                                     \
    "	{ // (the same in both eyes, fixed to the world as the head turns), and a little blur\n"                                                                    \
    "		vec2 buv0 = buv; // (the UI mask is read here: unwarped)\n"                                                                                                \
    "		vec4 tile = WaterTile.z > 0.0 ? WaterTile / pp_size.xyxy : vec4(0.0, 0.0, 1.0, 1.0); // QVR: the view's part warped (uv)\n"                                \
    "		vec2 lo = WaterTile.z > 0.0 ? vec2(0.0) : vec2(-1.0); // QVR: a tile's taps kept in it (the whole view's: as they were)\n"                                 \
    "		vec2 tuv = (buv - tile.xy) / tile.zw;\n"                                                                                                                   \
    "		vec2 size = pp_size * tile.zw;\n"                                                                                                                          \
    "		vec2 ndc = tuv * 2.0 - 1.0;\n"                                                                                                                             \
    "		vec3 dir = normalize(WaterFwd + WaterLeft * ((ndc.x - WaterProj.x) / WaterProj.y) + WaterUp * ((ndc.y - WaterProj.z) / WaterProj.w));\n"                   \
    "		float t = WaterParams.x;\n"                                                                                                                                \
    "		vec2 w = vec2(sin(dot(dir, vec3(6.1, 2.3, 4.7)) + t * 1.1) + 0.5 * sin(dot(dir, vec3(-3.7, 8.3, 2.9)) - t * 1.6),\n"                                       \
    "			sin(dot(dir, vec3(2.9, -5.9, 6.3)) + t * 0.9) + 0.5 * sin(dot(dir, vec3(7.7, 1.9, -4.9)) + t * 1.4));\n"                                                  \
    "		vec2 aspect = vec2(size.y / size.x, 1.0);\n"                                                                                                               \
    "		tuv = clamp(tuv + w * (WaterParams.y * aspect), vec2(0.0), vec2(1.0));\n"                                                                                  \
    "		buv = tile.xy + tuv * tile.zw;\n"                                                                                                                          \
    "		vec2 b = max(WaterParams.z, 0.5 / size.y) * aspect;\n"                                                                                                     \
    "		out_fragcolor.rgb = (texture(WaterScene, QvrViewUV(tile.xy + clamp(tuv + b, lo, 1.0 - lo) * tile.zw, SceneMap)).rgb +\n"                                   \
    "			texture(WaterScene, QvrViewUV(tile.xy + clamp(tuv - b, lo, 1.0 - lo) * tile.zw, SceneMap)).rgb +\n"                                                       \
    "			texture(WaterScene, QvrViewUV(tile.xy + clamp(tuv + vec2(b.x, -b.y), lo, 1.0 - lo) * tile.zw, SceneMap)).rgb +\n"                                         \
    "			texture(WaterScene, QvrViewUV(tile.xy + clamp(tuv + vec2(-b.x, b.y), lo, 1.0 - lo) * tile.zw, SceneMap)).rgb) * 0.25;\n"                                  \
    "		if (WaterParams.w > 0.0) // QVR: flat: the 2D layer (menu, console, HUD) over the scene: any pixel it covers (alpha, 2 bits: a fade too) stays unwarped\n" \
    "		{\n"                                                                                                                                                       \
    "			vec4 ui = texture(WaterScene, QvrViewUV(buv0, SceneMap));\n"                                                                                              \
    "			out_fragcolor.rgb = mix(out_fragcolor.rgb, ui.rgb, smoothstep(0.0, 0.34, ui.a));\n"                                                                       \
    "		}\n"                                                                                                                                                       \
    "	}\n"                                                                                                                                                        \
    "	if (BloomStrength > 0.0) // QVR: by one bilinear tap, the smoothing done at the quarter (vr_bloom.cpp)\n"                                                   \
    "		out_fragcolor.rgb += texture(BloomTexture, QvrViewUV(buv, BloomMap)).rgb * BloomStrength;\n"

// graded (vr_grade) and dithered into the 8-bit image (after QVR_POSTPROCESS_WATER_BLOOM: its pp_size)
#define QVR_POSTPROCESS_GRADE_DITHER                                                                                           \
    "	if (SlowLook.x > 0.0) // QVR: bullet time's look: the colour drained towards grey, tinted, the edges darkened\n"         \
    "	{\n"                                                                                                                     \
    "		vec2 sv = (gl_FragCoord.xy - PostView.zw) / pp_size * 2.0 - 1.0;\n"                                                     \
    "		float luma = dot(out_fragcolor.rgb, vec3(0.299, 0.587, 0.114));\n"                                                      \
    "		vec3 c = mix(out_fragcolor.rgb, vec3(luma), SlowLook.x * SlowLook.y);\n"                                                \
    "		c *= mix(vec3(1.0), SlowTint, SlowLook.x);\n"                                                                           \
    "		c *= 1.0 - SlowLook.x * SlowLook.z * smoothstep(0.35, 1.7, dot(sv, sv));\n"                                             \
    "		if (VisorRect.z > 0.0) // QVR: the flat-screen visor's panels keep their colours (vr_flat_visor_no_bt_tint)\n"          \
    "		{\n"                                                                                                                    \
    "			vec2 vu = (gl_FragCoord.xy - VisorRect.xy) / VisorRect.zw;\n"                                                          \
    "			if (all(greaterThanEqual(vu, vec2(0.0))) && all(lessThan(vu, vec2(1.0))))\n"                                           \
    "				c = mix(c, out_fragcolor.rgb, texture(VisorMask, vu).a);\n"                                                           \
    "		}\n"                                                                                                                    \
    "		out_fragcolor.rgb = c;\n"                                                                                               \
    "	}\n"                                                                                                                     \
    "	if (SlowLook.w > 0.0) // QVR: the comfort vignette (vr_comfort_vignette): the edges darkened while the sticks move or\n" \
    "	{ // turn you, the clear middle narrower the stronger it is\n"                                                           \
    "		vec2 cv = (gl_FragCoord.xy - PostView.zw) / pp_size * 2.0 - 1.0;\n"                                                     \
    "		float r0 = mix(2.0, 0.1, SlowLook.w);\n"                                                                                \
    "		out_fragcolor.rgb *= 1.0 - smoothstep(r0, r0 + 0.6, dot(cv, cv));\n"                                                    \
    "	}\n"                                                                                                                     \
    "	if (Tone.w > 0.0) // QVR: graded (vr_grade)\n"                                                                           \
    "		out_fragcolor.rgb = QvrGrade(GradeLUT, out_fragcolor.rgb, Tone.w);\n"                                                   \
    "	if (Dither.x > 0.0) // QVR: dithered last, into the 8-bit image: triangular noise, 1/255 either way, from two hashes\n"  \
    "	{ // (no pattern; the eyes' own, unrelated, so they don't fuse into a layer seen \"in the lens\"); less on black\n"      \
    "		vec2 p = floor(gl_FragCoord.xy) + Dither.y * vec2(1733.0, 911.0) + Dither.z * vec2(193.0, 97.0);\n"                     \
    "		float n = whitenoise01(p) + whitenoise01(p + vec2(57.0, 113.0)) - 1.0;\n"                                               \
    "		float m = max(out_fragcolor.r, max(out_fragcolor.g, out_fragcolor.b));\n"                                               \
    "		out_fragcolor.rgb += n * Dither.x * clamp(m * 255.0, 0.0, 1.0);\n"                                                      \
    "	}\n"

// The colour the world, the liquids and the models write (after the frame data, which holds SceneTone): clamped at
// SceneTone.x (1, or the float scene's top), or, negative, drawn straight into the eye's 8-bit image (with
// the Quest's fixed foveation): times the exposure (-SceneTone.x), rolled off with the post-process's tone curve
// (QvrTonemap, vr_tonemap.h, with vr_tonemap.hpp's knee 0.8 and white point 4: w = 16) instead of clipping at 1.
#define QVR_SCENE_TONE_GLSL                                                   \
    "vec3 QvrSceneTone(vec3 c)\n"                                             \
    "{\n"                                                                     \
    "	if (SceneTone.x >= 0.0)\n"                                              \
    "		return clamp(c, 0.0, SceneTone.x);\n"                                  \
    "	c = max(c, 0.0) * -SceneTone.x;\n"                                      \
    "	float m = max(c.r, max(c.g, c.b));\n"                                   \
    "	if (m <= 0.8)\n"                                                        \
    "		return c;\n"                                                           \
    "	float t = (m - 0.8) / 0.2;\n"                                           \
    "	float top = 0.8 + 0.2 * min(t * (1.0 + t / 256.0) / (1.0 + t), 1.0);\n" \
    "	float over = clamp((m - 1.0) / 3.0, 0.0, 1.0);\n"                       \
    "	return mix(c * (top / m), vec3(top), over * 0.8);\n"                    \
    "}\n"

// the frame data's Quake VR fields (lights, liquids, detail, tone)
#define QVR_FRAMEDATA_FIELDS                                                                                                                                                                                                                                                                                                                  \
    "	uint	ShadowFlags; // QVR\n"                                                                                                                                                                                                                                                                                                             \
    "	vec4	LightTweak; // QVR: lightmap contrast, the normal maps' share of the baked light, specular intensity, normal map strength\n"                                                                                                                                                                                                       \
    "	vec4	Parallax; // QVR: parallax mapping: depth in units (0 off), the distance it ends at, the most steps; w specular anti-aliasing (vr_specular_aa, 0 off)\n"                                                                                                                                                                           \
    "	vec4	Parallax2; // QVR: ... x the steps refining the hit (vr_parallax_refine), y z the cosines its grazing fade starts and ends at (vr_parallax_grazing; 0 0: none), w 1: the hits' depth written (vr_parallax_depth_write)\n"                                                                                                          \
    "	vec4	Water; // QVR: liquids (vr/vr_water.cpp): waves, fresnel, refraction (0: no scene to read), glints\n"                                                                                                                                                                                                                              \
    "	vec4	Water2; // QVR: lava glow, caustics (0 off), the eye in a liquid (1), unused\n"                                                                                                                                                                                                                                                    \
    "	vec4	CausticsOrigin; // QVR: xyz where the liquid volume (LiquidVolume) starts, in the world; w its cell size\n"                                                                                                                                                                                                                        \
    "	vec4	CausticsScale; // QVR: xyz one over its size in units; w 1: the scene's distances to refract by and for the foam (LiquidDepth)\n"                                                                                                                                                                                                  \
    "	vec4	Detail; // QVR: detail textures (vr/vr_detail.cpp): strength (0 off), the distance they start fading, where gone, the fine octave's scale (0 none)\n"                                                                                                                                                                              \
    "	vec4	SceneTone; // QVR: x the brightest the world and models write (1: Quake's clamp; more in the eyes' float scene with vr_tonemap: vr/vr_tonemap.cpp), yzw the force grab glow's colour (vr/vr_fgfx.cpp)\n"                                                                                                                           \
    "	vec4	Water3; // QVR: x shoreline foam (vr/vr_water.cpp: vr_water_foam, 0 off), y the ripples' slopes in the shading, times their shape's (vr_water_ripple_normal), zw unused\n"                                                                                                                                                         \
    "	vec4	RetroLight[6]; // QVR: retro lighting (vr/vr_retrolight.h; all 0: off)\n"                                                                                                                                                                                                                                                          \
    "	vec4	Ripple; // QVR: splash ripples (vr/vr_water.cpp: vr_water_ripples): x how many, y their rings' speed (units/s), z the wave number, w the share of them in the geometry\n"                                                                                                                                                          \
    "	vec4	RippleAt[32]; // QVR: ... each's centre (xy), the surface's height (z), its age in seconds (w)\n"                                                                                                                                                                                                                                  \
    "	vec4	RippleAmp[8]; // QVR: ... each's height now, in units (four a vec4)\n"                                                                                                                                                                                                                                                             \
    "	vec4	DecalClock; // QVR: the decals on the world (vr/vr_decals.cpp, QVR_DECAL_FUNCTIONS): x now on their clock, y vr_decal_life, z 1 on (0: none, or drawn as meshes), w the decals' retro textures set (vr_retro.h; 0 none)\n"                                                                                                         \
    "	vec4	WaterCube; // QVR: water reflections (vr/vr_envmap.cpp: vr_water_reflections): the water cube's centre (xyz), strength (w, 0 off)\n"                                                                                                                                                                                               \
    "	vec4	WaterCube2; // QVR: ... the height of the surface it is for, how far from its centre it fades out, its sharpest mip level read, its last\n"                                                                                                                                                                                        \
    "	vec4	PortalPlane[8]; // QVR: teleporters (vr/vr_portals.cpp: vr_portals): the side shown in this view, its plane (normal, distance)\n"                                                                                                                                                                                                  \
    "	vec4	PortalMin[8]; // QVR: ... its box (xyz), how much of the view through it is shown (w, 0 none)\n"                                                                                                                                                                                                                                   \
    "	vec4	PortalMax[8]; // QVR: ... its box (xyz)\n"                                                                                                                                                                                                                                                                                         \
    "	vec4	PortalUV; // QVR: scene viewport to portal composite pixels\n"                                                                                                                                                                                                                                                                     \
    "	vec4	TeleportLook; // QVR: starry surface size and opacity\n"                                                                                                                                                                                                                                                                           \
    "	vec4	AmbientLight; // QVR: the baked light's own fill light (vr/vr_lighting.cpp: vr_ambient_light): x is the share of Quake's full light added to the lightmap before its contrast (0 none); y the ceiling of the baked light (vr_light_cap, in Quake's full light; 0 none), z how softly it is reached (0 hard .. 1 soft), w unused\n" \
    "	vec4	PermDecals; // QVR: the permanent decals' layer (vr/vr_permdecals.cpp, QVR_PERMDECAL_FUNCTIONS): x 1 on (0 none; 2 Quake's own textures drawn nearest, 3 every texture: TexMgr_NearestKind), y its atlas's slots a row, z one over its side in texels\n"                                                                           \
    "	vec4	Parallax3; // QVR: parallax mapping, more: x where the surface's polygon sits in the relief (0 its top, 1 its bottom: the world's); y the depth write's split\n"                                                                                                                                                                   \
    "	vec4	DecalCarve; // QVR: the carved decals (vr/vr_decals.cpp, QVR_DECAL_FUNCTIONS' CarveAt): x the depth's multiplier (0 off), y the rim's, z the most steps a ray takes, w the distance past which they are flat\n"                                                                                                                    \
    "	vec4	Foam[3]; // QVR: the shoreline foam's look, each liquid's (vr/vr_water.cpp foamLook, LiquidFoam; 0 water, 1 lava, 2 slime): x its opacity (0 off), y how finely it is broken up, z how far it reaches (times), w its wavy edge (units, 0 off)\n"                                                                                   \
    "	vec4	FoamColor[3]; // QVR: ... its colour (rgb); the three w's: where the moon is, the water's glints' light (vr_water.cpp moonGlint, z 0: none)\n"                                                                                                                                                                                     \
    "	vec4	FoamBreath[3]; // QVR: ... its breathing: x how much the band grows and shrinks (a share of its width, 0 none), y how fast, z how unevenly along the shore, w unused\n"                                                                                                                                                            \
    "	vec4	BloodInfo; // QVR: blood in the liquids (vr/vr_water.cpp: vr_water_blood; LiquidBlood): x how many clouds (0 none); y how much the marks' blood follows the textures' relief (BloodRelief, 0 off); zw unused\n"                                                                                                                    \
    "	vec4	BloodAt[16]; // QVR: ... each's centre (xy), the surface's height (z), its radius now (w)\n"                                                                                                                                                                                                                                       \
    "	vec4	BloodAmp[4]; // QVR: ... each's strength now (four a vec4)\n"                                                                                                                                                                                                                                                                      \
    "	vec4	SceneViewport; // QVR: the scene's viewport in its targets' pixels (x, y, width, height: R_SceneViewport; under dynamic resolution a part of larger targets, vr/vr_stereo.hpp ViewSize)\n"                                                                                                                                         \
    "	vec4	LightmapScale; // QVR (brushgrow): the world vertices' lightmap coordinates times xy: the texture's size now (a growth in place makes it taller), zw unused\n"                                                                                                                                                                     \
    "	vec4	CarveLook[8]; // QVR: carvetex (8: QVR_GEOMOD_LOOKS), the carved insides' tuned looks (vr/vr_geomod_rock.cpp): x saturation, y colour scale, z colour offset, w uv scale; a call's QVR_CF_LOOK names its row\n"                                                                                                                    \
    "	vec4	GatePicture[3]; // QVR: the hub gate's picture (vr/vr_gatepicture.cpp; LiquidGatePicture): its eye (xyz), how much of it shows (w, 0 none); the gate's box\n"                                                                                                                                                                      \
    "	vec4	Wind[6]; // QVR: the map's gusts of wind (vr/vr_wind.cpp VR_WindFrame says each number; QVR_WIND_GLSL)\n"                                                                                                                                                                                                                          \
    "	vec4	Flash[3]; // QVR: lightning (vr/vr_lightning.cpp VR_LightningFrame says each number; vr_glsl_flash.h)\n"                                                                                                                                                                                                                           \
    "	vec4	Bolt[31]; // QVR: ... its bolt's pieces, on the plane a unit away its way: from, to (QVR_BOLT_SEGMENTS)\n"                                                                                                                                                                                                                         \
    "	vec4	BloodSheen; // QVR: wet/glossy blood decal sheen (vr/vr_decals.cpp VR_BloodSheenFrame): x min, y max, z dry seconds, w enabled\n"

// The map's gusts (vr_wind.hpp) at a place, for the vertex shaders of what sways (after FRAMEDATA_BUFFER): the way it
// blows, as long as it is strong; `back` seconds ago. vr_wind.cpp's at() and shape() are the same on the CPU.
#define QVR_WIND_GLSL                                                                                \
    "float QvrGustShape(float u)\n"                                                                  \
    "{\n"                                                                                            \
    "	return smoothstep(0.0, 0.35, u) * (1.0 - smoothstep(0.45, 1.0, u));\n"                         \
    "}\n"                                                                                            \
    "vec2 QvrGust(vec2 p, float back)\n"                                                             \
    "{\n"                                                                                            \
    "	if (Wind[0].z == 0.0)\n"                                                                       \
    "		return vec2(0.0);\n"                                                                          \
    "	vec2 off = p - Wind[0].xy;\n"                                                                  \
    "	float a = Wind[1].z - back - clamp(dot(off, Wind[2].xy), -Wind[0].z, Wind[0].z);\n"            \
    "	float b = Wind[3].z - back - clamp(dot(off, Wind[4].xy), -Wind[0].z, Wind[0].z);\n"            \
    "	return Wind[1].xy * QvrGustShape(a * Wind[1].w) + Wind[3].xy * QvrGustShape(b * Wind[3].w);\n" \
    "}\n"

// A bough in the wind (vr_treesway.hpp): its vertex at `p`, its root, how freely it swings. It turns about its root,
// its length kept; a slow nod in a calm, a gust bends it over and shakes it.
#define QVR_BOUGH_GLSL                                                                                              \
    "vec3 QvrBough(vec3 p, vec3 root, float swing, float back)\n"                                                   \
    "{\n"                                                                                                           \
    "	vec3 arm = p - root;\n"                                                                                       \
    "	float len = length(arm);\n"                                                                                   \
    "	if (len < 0.5)\n"                                                                                             \
    "		return p;\n"                                                                                                 \
    "	float t = Wind[5].z - back;\n"                                                                                \
    "	float ph = dot(root, vec3(0.031, 0.023, 0.047));\n"                                                           \
    "	vec2 g = QvrGust(root.xy, back) * Wind[4].w;\n"                                                               \
    "	float s = length(g);\n"                                                                                       \
    "	vec3 push = vec3(sin(t * 1.1 + ph), sin(t * 0.83 + ph * 1.7), 0.7 * sin(t * 1.37 + ph * 2.3)) * Wind[4].z;\n" \
    "	push.xy += g * (1.0 + 0.16 * sin(t * 6.1 + ph * 5.0));\n"                                                     \
    "	push.z += s * (0.18 * sin(t * 4.7 + ph * 3.0) - 0.12);\n"                                                     \
    "	arm += push * (len * swing);\n"                                                                               \
    "	return root + arm * (len / max(length(arm), 0.001));\n"                                                       \
    "}\n"

// Single-pass stereo (vr/vr_stereo_single.cpp, docs/vr-port/STEREO.md): a multiview twin (QVR_MULTIVIEW) reads each
// view's view-projection and eye position from this block; the blocks that declare ViewProj, EyePos, FrameViewProj and
// FrameEyePos name their own members otherwise there (QVR_MONO), and these macros stand for them. Without
// QVR_MULTIVIEW, nothing.
#define QVR_STEREO_VIEWS                                         \
    "#if defined(QVR_MULTIVIEW) && !defined(QVR_STEREO_VIEWS)\n" \
    "#define QVR_STEREO_VIEWS\n"                                 \
    "layout(std140, binding=5) uniform QvrStereoUBO\n"           \
    "{\n"                                                        \
    "	mat4	QvrViewProj[2];\n"                                    \
    "	vec4	QvrEyePos[2];\n"                                      \
    "};\n"                                                       \
    "#define ViewProj QvrViewProj[QVR_VIEW]\n"                   \
    "#define EyePos QvrEyePos[QVR_VIEW].xyz\n"                   \
    "#define FrameViewProj QvrViewProj[QVR_VIEW]\n"              \
    "#define FrameEyePos QvrEyePos[QVR_VIEW].xyz\n"              \
    "#endif\n"

// the frame data the alias shaders read (vr/vr_lighting.cpp); its own names, since the alias
// instance buffer has a ViewProj, Fog, EyePos and ScreenDither of its own.
#define ALIAS_FRAMEDATA_BUFFER                                                                                                                   \
    QVR_STEREO_VIEWS                                                                                                                             \
    "layout(std140, binding=0) uniform FrameDataUBO\n"                                                                                           \
    "{\n"                                                                                                                                        \
    "#ifdef QVR_MULTIVIEW\n"                                                                                                                     \
    "	mat4	FrameViewProjMono;\n"                                                                                                                 \
    "#else\n"                                                                                                                                    \
    "	mat4	FrameViewProj;\n"                                                                                                                     \
    "#endif\n"                                                                                                                                   \
    "	vec4	FrameFog;\n"                                                                                                                          \
    "	vec4	FrameSkyFog;\n"                                                                                                                       \
    "	vec3	FrameWindDir;\n"                                                                                                                      \
    "	float	FrameWindPhase;\n"                                                                                                                   \
    "	float	FrameScreenDither;\n"                                                                                                                \
    "	float	FrameTextureDither;\n"                                                                                                               \
    "	float	ShadowBias;\n"                                                                                                                       \
    "	float	DlightAngle;\n"                                                                                                                      \
    "#ifdef QVR_MULTIVIEW\n"                                                                                                                     \
    "	vec3	FrameEyePosMono;\n"                                                                                                                   \
    "#else\n"                                                                                                                                    \
    "	vec3	FrameEyePos;\n"                                                                                                                       \
    "#endif\n"                                                                                                                                   \
    "	float	FrameTime;\n"                                                                                                                        \
    "	float	ZLogScale;\n"                                                                                                                        \
    "	float	ZLogBias;\n"                                                                                                                         \
    "	uint	NumLights;\n"                                                                                                                         \
    "	uint	ShadowFlags;\n"                                                                                                                       \
    "	vec4	LightTweak;\n"                                                                                                                        \
    "	vec4	Parallax;\n"                                                                                                                          \
    "	vec4	Parallax2;\n"                                                                                                                         \
    "	vec4	FrameWater; // QVR: the rest as FRAMEDATA_BUFFER's, up to SceneTone\n"                                                                \
    "	vec4	FrameWater2;\n"                                                                                                                       \
    "	vec4	FrameCausticsOrigin;\n"                                                                                                               \
    "	vec4	FrameCausticsScale;\n"                                                                                                                \
    "	vec4	FrameDetail;\n"                                                                                                                       \
    "	vec4	SceneTone; // QVR: x the brightest models write (vr/vr_tonemap.cpp), yzw the force grab glow's colour\n"                              \
    "	vec4	FrameWater3; // QVR: zw your own wounds' relief, burns' and blood's (vr/vr_wounds.cpp: vr_wounds_bump_burns, vr_wounds_bump_blood)\n" \
    "	vec4	RetroLight[6]; // QVR: retro lighting (vr/vr_retrolight.h), as FRAMEDATA_BUFFER's\n"                                                  \
    "	vec4	FrameRipple; // QVR: as FRAMEDATA_BUFFER's, up to the teleporters shown (QVR_BEHIND_SHOWN_GATE)\n"                                    \
    "	vec4	FrameRippleAt[32];\n"                                                                                                                 \
    "	vec4	FrameRippleAmp[8];\n"                                                                                                                 \
    "	vec4	FrameDecalClock;\n"                                                                                                                   \
    "	vec4	FrameWaterCube;\n"                                                                                                                    \
    "	vec4	FrameWaterCube2;\n"                                                                                                                   \
    "	vec4	FramePortalPlane[8];\n"                                                                                                               \
    "	vec4	FramePortalMin[8];\n"                                                                                                                 \
    "	vec4	FramePortalMax[8];\n"                                                                                                                 \
    "};\n"                                                                                                                                       \
    "\n" QVR_SCENE_TONE_GLSL

// The shaders' pieces by family, in their old order (the head above and the tail below stay here).
#include "vr_glsl_lighting.h"
#include "vr_glsl_surface.h"
// The 4x4 Bayer matrix's entry (0 .. 15, as a float) at it (0 .. 3 each): 4 B2(it & 1) + B2(it >> 1), B2(x, y) =
// ((x ^ y) << 1) | y; the same as the table {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5} by rows, without an
// array indexed per pixel (on some mobile compilers in scratch memory). A GLSL macro, defined once whichever shader
// splices it first (the world's BoxWounds, the alias' WoundsAt).
#define QVR_BAYER4_GLSL                                                                                                                                   \
    "#ifndef QVR_BAYER4\n"                                                                                                                                \
    "#define QVR_BAYER4(it) float(4 * (((((it).x ^ (it).y) & 1) << 1) | ((it).y & 1)) + ((((((it).x ^ (it).y) >> 1) & 1) << 1) | (((it).y >> 1) & 1)))\n" \
    "#endif\n"

// The grass's and the hanging moss's light at their light styles' levels now (vr_grass.cpp, vr_amb_moss.cpp):
// `name`(base) from the instance's packed styles `styles` (each style * 256 + its share of the light, 0-255) and the
// uniform block's levels `table` (4 a vec4), clamped to [`lo`, 2.2]. No styles: the light as it is; a style left out
// (past the table) at its level 1.
#define QVR_STYLED_LIGHT_GLSL(name, styles, table, lo)                  \
    "vec3 " #name                                                       \
    "(vec3 base)\n"                                                     \
    "{\n"                                                               \
    "	vec4 idx = floor(" #styles                                      \
    " * (1.0 / 256.0));\n"                                              \
    "	vec4 w = (" #styles                                             \
    " - idx * 256.0) * (1.0 / 255.0);\n"                                \
    "	float total = w.x + w.y + w.z + w.w;\n"                           \
    "	if (total <= 0.0)\n"                                              \
    "		return base;\n"                                                  \
    "	ivec4 i = ivec4(idx);\n"                                          \
    "	vec4 lv = vec4(" #table "[i.x >> 2][i.x & 3], " #table          \
    "[i.y >> 2][i.y & 3],\n"                                            \
    "	               " #table "[i.z >> 2][i.z & 3], " #table          \
    "[i.w >> 2][i.w & 3]);\n"                                           \
    "	return clamp(base * (dot(w, lv) + max(1.0 - total, 0.0)), " #lo \
    ", 2.2);\n"                                                         \
    "}\n"

// A hash of a 2D point to [0, 1) (Dave Hoskins' hash12): the grass's and the moss's texel noise, as `name`(p).
#define QVR_HASH12_GLSL(name)                   \
    "float " #name                              \
    "(vec2 p)\n"                                \
    "{\n"                                       \
    "	vec3 p3 = fract(vec3(p.xyx) * 0.1031);\n" \
    "	p3 += dot(p3, p3.yzx + 33.33);\n"         \
    "	return fract((p3.x + p3.y) * p3.z);\n"    \
    "}\n"

// burnall: the one fire of the grass's blades, the hanging moss's strands and the cobwebs' threads (his words
// 2026-12-13: "The new grass burning effects are awesome, can you make the moss and cobweb also use that same
// effect?"). Its timing on the CPU: vr_burnfx.hpp (fireSpeed, fireTime, frontWait).
//
// QvrFireClock: a piece's own moment within its fire's time. `phase`: the time since the fire's front reached it over
// the fire's time, 0..1; `seed`: its own, 0..1. x: its burn 0..1 (the fire's line crossing it), y: its embers 1..0
// (dying out after that).
#define QVR_FIRE_CLOCK_GLSL                                                                     \
    "vec2 QvrFireClock(float phase, float seed)\n"                                              \
    "{\n"                                                                                       \
    "	float starts = 0.2 * fract(seed * 13.17);\n"                                              \
    "	float takes = 0.34 + 0.16 * fract(seed * 29.41);\n"                                       \
    "	return vec2(clamp((phase - starts) / takes, 0.0, 1.0),\n"                                 \
    "	            1.0 - clamp((phase - starts - takes) / (1.0 - starts - takes), 0.0, 1.0));\n" \
    "}\n"

// QvrFireLight: the light a burning piece's texel adds (the same in the dark and by day). `above`: how far the fire's
// line has passed the texel, in the piece's lengths (under 0: still to come); `rim`: 1 on the piece's edges and its
// end, 0 in its middle (the char glows there longest); `fire`: QvrFireClock's; `f1`, `f2`: the texel's two hashes;
// `flick`: its flicker now, 0.4..1; `glow`: the Burning Glow setting times how alight the piece is. The line bright and
// uneven by texel (yellow at its hottest, orange, deep red as it cools); behind it the edges glow, cooling with the
// distance; then about a fifth of the texels stay as embers, each out at its own moment.
// QvrFireRim: a ribbon's `rim` from where the texel is across it (-1..1) and along it (0 root..1 tip).
#define QVR_FIRE_LIGHT_GLSL                                                                                     \
    "vec3 QvrFireLight(float above, float rim, vec2 fire, float f1, float f2, float flick, float glow)\n"       \
    "{\n"                                                                                                       \
    "	float passed = step(0.0, above);\n"                                                                       \
    "	float line = exp(-abs(above) * (above > 0.0 ? 7.0 : 14.0)) * (0.5 + 1.1 * f1);\n"                         \
    "	float glowing = passed * exp(-above * 2.2) * (0.12 + 0.7 * rim) * fire.y * fire.y;\n"                     \
    "	float ember = passed * step(0.8, f2) * smoothstep(0.0, 0.2, fire.y - 0.8 * f1) * (0.35 + 0.3 * flick);\n" \
    "	float heat = ((line + glowing) * flick + ember) * smoothstep(0.0, 0.06, fire.x);\n"                       \
    "	vec3 hot = mix(vec3(0.85, 0.11, 0.015), vec3(1.0, 0.42, 0.06), smoothstep(0.15, 0.6, heat));\n"           \
    "	hot = mix(hot, vec3(1.0, 0.8, 0.34), smoothstep(0.75, 1.4, heat));\n"                                     \
    "	return hot * (heat * glow * 1.5);\n"                                                                      \
    "}\n"                                                                                                       \
    "float QvrFireRim(float across, float along)\n"                                                             \
    "{\n"                                                                                                       \
    "	return max(smoothstep(0.3, 0.75, abs(across)), smoothstep(0.62, 0.95, along));\n"                         \
    "}\n"

// The trees' boughs pushed, cut and burnt (vr_treeboughs.cpp; QVR_BOUGHS_LIVE: GL_WorldBoughsProgram alone). BoughParams:
// x the fire's glow, y the time (its flicker). BoughBend: a bough's push, w 1 when it has anything cut or burnt;
// BoughRect: its picture's corner and one over its size. BoughMap: its tile of 16 x 16 cells: r burnt or burning,
// g cut, b what is left of the fire's time (1..0), a alight.
// The cut-out texels are the needles: each is gone, charred or glowing by its own moment, the grass's one fire
// (QvrFireClock, QvrFireLight); the stem down the picture's middle and the lines of its side twigs stay, black.
// QvrBoughLook: that done to the texture's texel before the alpha test; the light to add after the lighting.
// clang-format off
#define QVR_BOUGHS_VS \
    "#ifdef QVR_BOUGHS_LIVE\n" \
    "layout(std140, binding=4) uniform BoughBlock { vec4 BoughParams; vec4 BoughBend[1024]; vec4 BoughRect[1024]; };\n" \
    "layout(location=24) flat out float out_bough;\n" \
    "layout(location=25) out vec2 out_boughuv;\n" \
    "vec3 QvrBoughBent(vec3 p, vec3 root, vec3 bend)\n" \
    "{\n" \
    "	vec3 arm = p - root;\n" \
    "	float len = length(arm);\n" \
    "	arm += bend * len;\n" \
    "	return root + arm * (len / max(length(arm), 0.001));\n" \
    "}\n" \
    "#endif\n"
#define QVR_BOUGHS_FS \
    "#ifdef QVR_BOUGHS_LIVE\n" \
    "layout(std140, binding=4) uniform BoughBlock { vec4 BoughParams; vec4 BoughBend[1024]; vec4 BoughRect[1024]; };\n" \
    "layout(location=24) flat in float in_bough;\n" \
    "layout(location=25) in vec2 in_boughuv;\n" \
    "layout(binding=20) uniform sampler2D BoughMap;\n" \
    QVR_HASH12_GLSL(BoughHash) QVR_FIRE_CLOCK_GLSL QVR_FIRE_LIGHT_GLSL \
    "vec3 QvrBoughLook(inout vec4 result, vec2 uv, vec2 size)\n" \
    "{\n" \
    "	vec2 at = clamp(in_boughuv * 16.0, 0.5, 15.5) + 16.0 * vec2(mod(in_bough, 32.0), floor(in_bough / 32.0));\n" \
    "	vec4 m = texture(BoughMap, at / 512.0);\n" \
    "	if (m.r + m.g < 0.01)\n" \
    "		return vec3(0.0);\n" \
    "	vec2 texel = floor(uv * size) + in_bough * 7.0;\n" \
    "	float f1 = BoughHash(texel), f2 = BoughHash(texel + 91.7);\n" \
    "	float off = abs(in_boughuv.x - 0.4935);\n" \
    "	bool stem = off < 0.026 && in_boughuv.y > 0.28;\n" \
    "	float row = (in_boughuv.y + off * 0.46) * 8.0, along = clamp((fract(row) - 0.13) / 0.87, 0.0, 1.0);\n" \
    "	bool twig = stem || along <= 0.0;\n" \
    "	if (m.g > (stem ? 0.5 : 0.25 + 0.5 * f1))\n" \
    "	{\n" \
    "		result.a = 0.0;\n" \
    "		return vec3(0.0);\n" \
    "	}\n" \
    "	if (m.r < 0.2 + 0.6 * f2)\n" \
    "		return vec3(0.0);\n" \
    "	float alight = clamp(m.a / m.r, 0.0, 1.0);\n" \
    "	float phase = m.a > 0.02 ? 1.0 - clamp(m.b / m.a, 0.0, 1.0) : 1.0;\n" \
    "	// each column of needles over a twig is a blade of the grass's: its own clock, its fire from the tips to the twig\n" \
    "	vec2 needle = vec2(floor(uv.x * size.x), floor(row)) + in_bough * 7.0;\n" \
    "	float n1 = BoughHash(needle + 13.1);\n" \
    "	vec2 fire = QvrFireClock(phase, n1);\n" \
    "	float above = fire.x * 1.45 - (1.0 - along) - 0.25 * f1;\n" \
    "	result.rgb *= mix(1.0, 0.07, smoothstep(-0.12, 0.05, above));\n" \
    "	if (!twig && above > 0.16 + 0.2 * f2 && fract(f2 * 57.31) > 0.1)\n" \
    "		result.a = 0.0;\n" \
    "	float flick = 0.7 + 0.3 * sin(BoughParams.y * 23.0 + n1 * 41.0 + texel.y * 2.3);\n" \
    "	return QvrFireLight(above, twig ? 1.0 : 0.6, fire, f1, f2, flick, BoughParams.x * alight);\n" \
    "}\n" \
    "#endif\n"
#define QVR_BOUGHS_FS_LIGHT \
    "#ifdef QVR_BOUGHS_LIVE\n" \
    "	result.rgb += boughfire;\n" \
    "#endif\n"
// clang-format on

#include "vr_glsl_world.h"
#include "vr_glsl_alias.h"

// What lies behind a teleporter shown in this view (vr/vr_portals.cpp VR_PortalFrameData: PortalPlane, PortalMin,
// PortalMax), seen through its aperture from the eye: the view through the gate covers it, but a see-through gate
// surface (vr_teleporter_surface_opacity under 1) writes no depth, and what is drawn after it (Quake's particles, sprites,
// see-through models) showed over it. `pos`: in the world.
// (The alias shaders' frame data has its own names: QVR_BEHIND_SHOWN_GATE_ALIAS.)
#define QVR_BEHIND_SHOWN_GATE                                                                                  \
    "bool BehindShownGate(vec3 pos)\n"                                                                         \
    "{\n"                                                                                                      \
    "	vec3 eye = EyePos;\n"                                                                                    \
    "	for (int i = 0; i < 8; ++i)\n"                                                                           \
    "	{\n"                                                                                                     \
    "		if (PortalMin[i].w <= 0.)\n"                                                                            \
    "			continue;\n"                                                                                           \
    "		float a = dot(eye, PortalPlane[i].xyz) - PortalPlane[i].w;\n"                                           \
    "		float b = dot(pos, PortalPlane[i].xyz) - PortalPlane[i].w;\n"                                           \
    "		if (a <= 0. || b >= 0.)\n"                                                                              \
    "			continue;\n"                                                                                           \
    "		vec3 c = eye + (pos - eye) * (a / (a - b));\n"                                                          \
    "		if (all(greaterThanEqual(c, PortalMin[i].xyz - 1.)) && all(lessThanEqual(c, PortalMax[i].xyz + 1.)))\n" \
    "			return true;\n"                                                                                        \
    "	}\n"                                                                                                     \
    "	return false;\n"                                                                                         \
    "}\n"

#define QVR_BEHIND_SHOWN_GATE_ALIAS                                                                     \
    "#define PortalPlane FramePortalPlane\n"                                                            \
    "#define PortalMin FramePortalMin\n"                                                                \
    "#define PortalMax FramePortalMax\n"                                                                \
    "#ifndef QVR_MULTIVIEW\n" /* (a multiview twin's EyePos is the view's already: QVR_STEREO_VIEWS) */ \
    "#define EyePos FrameEyePos\n"                                                                      \
    "#endif\n" QVR_BEHIND_SHOWN_GATE                                                                    \
    "#ifndef QVR_MULTIVIEW\n"                                                                           \
    "#undef EyePos\n"                                                                                   \
    "#endif\n"

// soft sprites, fading out close in front of the scene
#define QVR_SPRITES_FS_SOFT                                                                                                                \
    "	if (Soft.y > 0.0) // QVR: soft: fading out as the opaque scene comes close behind (its distances: half size, the nearest of four)\n" \
    "	{\n"                                                                                                                                 \
    "		float f = 1.0;\n"                                                                                                                   \
    "		if (Soft.x > 0.0)\n"                                                                                                                \
    "		{\n"                                                                                                                                \
    "			ivec2 p = min(ivec2(gl_FragCoord.xy) >> 1, textureSize(SceneDistances, 0) - 1);\n"                                                 \
    "			f = clamp((texelFetch(SceneDistances, p, 0).r - in_depth) / Soft.x, 0.0, 1.0);\n"                                                  \
    "			f = f * f * (3.0 - 2.0 * f);\n"                                                                                                    \
    "			if (f < 0.004)\n"                                                                                                                  \
    "				discard; // nor its depth\n"                                                                                                      \
    "		}\n"                                                                                                                                \
    "		f *= Soft.z; // its entity's alpha (r_sprite.c: AD's see-through flames)\n"                                                         \
    "		out_fragcolor = vec4(out_fragcolor.rgb * f, f);\n"                                                                                  \
    "	}\n"

// a spot light's bounding sphere
#define QVR_CLUSTER_SPOT_BOUNDS                                                                     \
    "			vec3 center = l.origin;\n"                                                                  \
    "			float radius = l.radius;\n"                                                                 \
    "			float s = length(l.spot.xyz);\n"                                                            \
    "			if (s > 0.) // QVR: a spot light: the smallest sphere round its cone (out to its radius)\n" \
    "			{\n"                                                                                        \
    "				vec3 dir = l.spot.xyz / s;\n"                                                              \
    "				float c = clamp((l.spot.w - 1.0) / s, 0.0, 1.0); // the cosine of the outer cone\n"        \
    "				float along = c >= 0.7071 ? l.radius / (2.0 * c) : l.radius * c;\n"                        \
    "				radius = c >= 0.7071 ? along : l.radius * sqrt(1.0 - c * c);\n"                            \
    "				center += dir * along;\n"                                                                  \
    "				radius = min(radius * 1.01 + 1.0, l.radius);\n"                                            \
    "			}\n"

// Temporal anti-aliasing's motion vectors (vr_temporal.cpp, docs/vr-port/TEMPORAL.md 5): the eye's view-projection a
// frame ago (unjittered) and this frame's jitter; all zero outside the eyes' scenes (TemporalJitter.w 0: none written).
#define QVR_TEMPORAL_BLOCK                                                                                         \
    "layout(std140, binding=7) uniform TemporalBlock\n"                                                            \
    "{\n"                                                                                                          \
    "	mat4	PrevViewProj;\n"                                                                                        \
    "	vec4	TemporalJitter; // xy the jitter in uv, z the eye's stamp, w 1 while the eye collects motion vectors\n" \
    "	vec4	TemporalSize; // xy 1 / the eye's size\n"                                                               \
    "};\n"

// The vertex's clip position a frame ago (0: it does not move by itself; the camera's motion comes from the depth).
// QVR_NOMOTION (OpenGL ES while no setting collects them, VR_GL_LITE_NOMOTION_BIT): neither passed on nor written.
#define QVR_TEMPORAL_VS_OUTPUT                     \
    "#ifdef QVR_NOMOTION\n"                        \
    "vec4 out_prevclip;\n"                         \
    "#else\n"                                      \
    "layout(location=29) out vec4 out_prevclip;\n" \
    "#endif\n"

// The motion target (colour attachment 1, written while VR_TemporalMotionWrites has it on): xy uv a frame ago minus uv
// now (unjittered), z the depth, w the eye's stamp (-1: the camera's motion; + 0.5: a liquid, its warp animated).
// Written first in main (before any early return: an output left unwritten is undefined).
#define QVR_TEMPORAL_FS_OUTPUT                                                                                                                                                                                                                                     \
    "#if !OIT && !defined(QVR_MULTIVIEW) && !defined(QVR_NOMOTION)\n"                                                                                                                                                                                              \
    "layout(location=1) out vec4 out_motion;\n"                                                                                                                                                                                                                    \
    "layout(location=29) in vec4 in_prevclip;\n"                                                                                                                                                                                                                   \
    "#define QVR_TEMPORAL_WRITE(liquid) out_motion = in_prevclip.w == 0.0 ? vec4(0.0, 0.0, 0.0, -1.0) : vec4(in_prevclip.xy / in_prevclip.w * 0.5 + 0.5 - (gl_FragCoord.xy * TemporalSize.xy - TemporalJitter.xy), gl_FragCoord.z, TemporalJitter.z + (liquid))\n" \
    "#else\n"                                                                                                                                                                                                                                                      \
    "#define QVR_TEMPORAL_WRITE(liquid)\n"                                                                                                                                                                                                                         \
    "#endif\n"
