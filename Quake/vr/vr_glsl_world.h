// vr_glsl_world.h -- Quake VR's GLSL, the world shaders' pieces: wounds on boxes, decals, permanent decals, light: part
// of vr_glsl.h (included there, in this order; macros only, spliced into gl_shaders.h's shaders by name).

#pragma once

// The bound path's array twins (QVR_WORLD_ARRAYS, vr/vr_worldarrays.cpp): a draw of many calls (the uniform DrawID
// -1) finds each vertex's call from its command (VertCmd: a brush model's texture, static) through the draw's table
// (CmdCall: the call that command is in); DrawID >= 0: a draw of that call alone, as the bound path's.
#include "vr_glsl_flash.h"
#include "vr_glsl_wet.h"

#define QVR_WORLD_ARRAYS_VS "" // in the files of the texts that name it

// the world vertex shader's Quake VR outputs
#define QVR_WORLD_VS_OUTPUTS "" // in the files of the texts that name it

// the world fragment shader's Quake VR inputs
#define QVR_WORLD_FS_INPUTS "" // in the files of the texts that name it

// QVR: blood on a brush model you held (vr/vr_wounds.cpp, "Blood on your props": an ammo or health box, an explosive
// box): its mask has no skin to follow, so it is laid out on its box, six cells (3 x 2: +x -x +y -y +z -z), each the
// side of the box facing that way, its two other axes across it over the box's largest side (q: where in the box from
// its centre, a unit that side). A surface reads the cell of the way it faces most (its normal's largest axis, in the
// model's own frame) and of the side of the centre it is on. Read and dithered as the monsters' masks (WoundsAt):
// sharp, chunky, Quake's reds. x blood, y char, z wet (0 or 1), w the blood's red.
#define QVR_BOX_WOUNDS "" // in the files of the texts that name it

// QVR: a held prop's blood (BoxWounds) on its texture, before its light: char, blood (as much as vr_wounds_blood_alpha
// leaves of the texture), wet darker; its fullbrights covered
#define QVR_WORLD_FS_WOUNDS "" // in the files of the texts that name it

// QVR: a brush model drawn into its box mask (BoxWounds; vr/vr_wounds.cpp): no vertices, 36 (two triangles a side of its
// box, gl_VertexID), each side over its cell, with where it is in the world and its normal for the wound paint's
// fragment shader (QVR_WOUND_PAINT_FS). The box's sides stand for its surfaces (an item's box is its box).
#define QVR_BOX_WOUND_PAINT_VS "" // in the files of the texts that name it

// QVR: the decals on the world's own surfaces (vr/vr_decals.cpp), applied in its shader as DOOM (2016)
// and its clustered forward decals do: each pixel finds the decals over it and puts them on its texture, before its
// light, where the parallax mapping moved it (so they follow the relief as the texture does, and take the light, the
// sheen and the fog as it does). The decals are found in a grid over the world, 32 units a cell, hashed into buckets
// (DecalGrid: [0] the buckets' mask, then each bucket's list's start << 8 | its length (255 at most: the marks whose
// cells there reach their rectangle, each listed in all its buckets or none: vr_decals.cpp worldBuckets), then the
// lists). A decal is on a face turned towards its normal (60 degrees at most) whose plane passes within n.w of its
// middle, over its rectangle (projected along its normal), as clipToWorld laid the meshes. Spreading (a pool, a run),
// darkening (drying), showing and fading are worked out from its age, as appendDecal's; with retro textures on decals,
// read through their set: m = its texel (premultiplied, times its colour) + 1 - its alpha, on the texture as the
// meshes' modulating blend put it on the lit scene (multiplications: in any order).
#define QVR_DECAL_FUNCTIONS "" // Quake/shaders/world/decals.glsl

// QVR: the permanent decals' layer (vr/vr_permdecals.cpp): a face's texels in its own plane, in pages of 30 x 30, each
// page's slot in the atlas (32 x 32: a texel of its neighbours' round it; 4 mip levels) found in the page table
// (PermDecalTable: each page's slot + 1, 0 none; a face's pages from in_grimepages.x, in_grimepages.y of them across +
// 4096 down). The texel is half the factor the marks baked there multiply the texture by (10 bits: 512 / 1023 is 1).
// Read at the pixel's footprint's mip level (the narrower way: its larger side), kept inside the slot at that level.
#define QVR_PERMDECAL_FUNCTIONS "" // Quake/shaders/world/permdecals.glsl

// the marks' blood in the textures' relief (after QVR_PERMDECAL_FUNCTIONS; twice: QVR_SAMPLER_TWINS)
#define QVR_BLOODRELIEF_FUNCS "" // in the files of the texts that name it

// the world vertex shader's permanent decals (QVR_PERMDECAL_FUNCTIONS): their attribute and outputs
#define QVR_WORLD_VS_PERMDECALS "" // in the files of the texts that name it

// questopt5-15: the live marks' walk (QVR_WORLD_FS_CARVE's CarveAt, QVR_WORLD_FS_DECALS' DecalsAt) only on the world's
// faces a live mark can reach. DecalReach: a bit a vertex of the brush models' buffer (gl_VertexID: the cull's indices
// and the array twins' are the buffer's own), 1 where a mark listed in the grid may show (vr_decals.cpp worldReach: the
// shader's own tests, wider), or on anything not the world's own faces; 0: in_retro.w 0, the walk skipped there (it
// would find nothing: the same picture). Past its end (a buffer made before the vertices grew): walked.
// (questopt5-16 tried a mark box per reached face, tested before the walk: exact, but nothing saved on the Quest: the
// reached faces' cost is their pixels near the marks, the buckets' lists; QUEST_OPTIMISATIONS.md, "mark box")
#define QVR_WORLD_VS_DECALREACH_BUFFER "" // in the files of the texts that name it
#define QVR_WORLD_VS_DECALREACH        "" // in the files of the texts that name it

// the world fragment shader's
#define QVR_WORLD_FS_PERMDECAL_INPUTS "" // in the files of the texts that name it

// QVR: the carved decals (QVR_DECAL_FUNCTIONS' CarveAt; the solid world's, before its textures are read): where a
// crater's floor or wall is seen through the pixel the textures are read from instead (puv moved on, as the parallax
// mapping moves it: the decals and the permanent layer then follow it as they follow that), its normal bent for the
// lights (QVR_WORLD_FS_LIGHT), its colour darkened (QVR_WORLD_FS_DECALS).
// The world's faces no mark reaches (QVR_NOMARKS: glprogs.world_unlit_nomarks, r_world_marksplit.c): the
// marks' code left out of the program (the crater's walk, the live marks, the permanent layer, the blood's relief and
// sheen). On those faces it finds nothing, and its mere presence cost the Quest 2.15 ms of 14.0 in the hub.
#define QVR_WORLD_FS_CARVE "" // in the files of the texts that name it

// QVR: the decals on the world's own surfaces (QVR_DECAL_FUNCTIONS) on its texture, before its light: the world's
// instance only (Instance.retro.w, R_InitBModelInstance), not brush models (the meshes were laid on the world alone);
// its fullbrights and sheen covered as much. Then the permanent decals' layer (QVR_PERMDECAL_FUNCTIONS), the world's
// faces and its brush models' (the faces laid out: 4096 + 1 at least, both counts; where the parallax mapping moved the
// texture to)
#define QVR_WORLD_FS_DECALS "" // in the files of the texts that name it

// detail, parallax, specular anti-aliasing, the baked light's bumps, the decals
#define QVR_WORLD_FS_FUNCTIONS "" // in the files of the texts that name it

// detail textures close by; a liquid's unlit texture
#define QVR_WORLD_FS_DETAIL "" // in the files of the texts that name it

// The ES lite world (VR_GLESWorldLite, C4i; QUEST_OPTIMISATIONS.md 6p): the features the settings turn off taken out of
// the world's main() as constants, so that Adreno compiles none of their code (it pays for an untaken branch's
// registers). Each is a uniform's switch that is then always off: retro textures (vr_retro 0: Retro stays 0), retro
// lighting (vr_retrolight 0), normal maps (vr_normalmaps 0: LightTweak.w 0), the dynamic ambient occlusion
// (vr_ao_dynamic and vr_ao_brush 0: no occluders), caustics (vr_water_caustics 0), detail textures (vr_detail 0). After
// every function, so that only main()'s calls are replaced.
#define QVR_WORLD_FS_LITE "" // in the files of the texts that name it

// light contrast, normal maps in the baked light, specular
#define QVR_WORLD_FS_LIGHT "" // in the files of the texts that name it

// a light's shadow and spot cone (rl_pos, rl_spos, rl_mpos: in_pos, or retro lighting's blocks: vr_retrolight.h;
// rl_spos_same: rl_spos is rl_pos; to_eye: the unit direction from rl_pos to the eye)
#define QVR_WORLD_FS_LIGHT_SHADOW "" // in the files of the texts that name it

// QVR: true wet/reflective blood sheen (mirrors vr_glsl_wet.h's WetLights reflections + Fresnel grazing + meniscus glints)
#define QVR_WORLD_FS_BLOOD_SHEEN "" // in the files of the texts that name it

// force grab's glow; the liquid's look
#define QVR_WORLD_FS_GLOW_LIQUID "" // in the files of the texts that name it

// alpha to coverage; the liquid's alpha and refraction
#define QVR_WORLD_FS_ALPHA "" // in the files of the texts that name it
