// vr_glsl_surface.h -- Quake VR's GLSL, relief (parallax), specular anti-aliasing, detail textures, liquids: part of
// vr_glsl.h (included there, in this order; macros only, spliced into gl_shaders.h's shaders by name).

#pragma once

#include "vr_glsl_gatepicture.h"

// ParallaxUV (PARALLAX_FUNCTIONS, twice: QVR_SAMPLER_TWINS, vr_retro.h)
#define QVR_PARALLAX_UV_FUNC "" // Quake/shaders/common/parallax_uv.glsl

// parallax occlusion mapping (vr_parallax): the texture coordinates where the ray from the eye through this
// pixel (ray: from the eye to it; n: the surface's normal, facing the eye) meets the height field under the surface
// (tex's alpha: 1 the surface, 0 `depth` units deep; the instance's: the world's, an item box's or a model's).
// The ray is walked in steps (`steps` at most looking straight on times a half, at grazing angles times 2, where its
// run along the surface is long; no more than 1.5 for each texel of the height field it crosses at the mip level the
// reads use, 1 when refined; 4 at least: small boxes and models cross few), then the step it crossed the height field
// in is refined (Parallax2.x times: regula falsi, Illinois: relief mapping's binary search's sureness, the secant's
// speed), so the hit slides smoothly as the eye moves instead of jumping a layer at a time. The texture's axes on the
// surface are the gradients of its coordinates, from the derivatives the bumps' frame is made from: exact on flat faces
// and a model's triangles; each eye walks its own ray. It fades out over the last quarter of Parallax.y units away, and
// at grazing angles (vr_parallax_grazing: from Parallax2.y to Parallax2.z, cosines; none when both are 0); the shift
// along the surface is at most PARALLAX_STRETCH times the depth (the ray steeper beyond: the relief stays, the smear
// doesn't grow without bound). None where the whole shift is under a third of a pixel. `uvclamp` (an item box's
// texture_t): the rays stay in the part of the texture the face shows, the shift shrinking towards its edges, instead
// of reading past them (the texture's unused rest, or its other side).
#define PARALLAX_FUNCTIONS "" // Quake/shaders/common/parallax.glsl

// pixel depth offset (vr_parallax_depth_write, Parallax2.w): in the programs made with PDO 1 (the opaque world's
// glprogs.world_pdo and its pre-pass glprogs.world_depth_pdo, used only while it is on: a shader that writes
// gl_FragDepth writes it for every pixel, and under foveated rendering's coarse shading one value for each block of
// pixels, so the others keep the fixed-function depth), QVR_PDO is 1 and the shader writes gl_FragDepth on every
// path: the surface's own (gl_FragCoord.z), or a parallax hit's (ParallaxFragDepth): further, or nearer where
// the world's ParallaxPlane raises the relief over the surface, so depth_any (it was depth_less with reversed depth,
// depth_greater without, before the plane, round 22). The driver measured here (NVIDIA, 2026-10) shades every fragment
// of such a shader either way (depth_any, less and greater timed alike): the cost of vr_parallax_depth_write (archive/ROUND21.md).
// Declaring the depth never nearer (depth_less/depth_greater) where nothing is raised was tried in round 22 and removed:
// this NVIDIA driver shaded the same fragments either way (vr_world_fragments; archive/ROUND22.md, "Conservative depth for the
// parallax depth write", and "Removed perf attempts"). What it costs now: only the textures with relief, nearer than
// the parallax's reach, are drawn by these programs (r_world.c R_DrawSolidSplit; "Parallax depth write's cost").
#define QVR_PARALLAX_DEPTH_OUT "" // Quake/shaders/common/parallax_depth_out.glsl

// The carved world's promoted boxes (Path 3, vr/vr_geomod.cpp; the buffer: vr/vr_geomod_draw.cpp), where the world's
// own faces give way to the runtime brushes promoted from them. The buffer (binding 11 -- the alias shaders'
// PoseFracBuffer is the slot's other reader, bound for the models' draws after the world's, the same sharing as the
// recolour masks' 4 and the decals'; the world's path never binds 11, while 7 is the gather's remap, the array items
// and the casters' FaceBuffer): the boxes' count, the grid's buckets (a power of two), its cells' inverse size (a
// float's bits) and where its lists start (a vec4's index) -- so the vec4s start 16-aligned (std430) -- then each box's
// lo and hi (two vec4s), then a vec4 a bucket (x: its list's first entry, y: how many), then the lists (box indices,
// four a vec4). geomodcap: a fragment tests only the boxes its grid cell's bucket lists (a hash of the cell: a bucket
// may list another cell's boxes too, tested all the same), not every box. Bound per world draw (VR_GeomodBoxesBind,
// r_world.c); the count is 0 while nothing is carved (vr_geomod 0's case), and nothing runs. (geomodflag: the
// blast-carved spheres that came first in it, Path 2, are removed; the branch parked/worldholes keeps them.)
#define QVR_WORLD_HOLES_BUFFER "" // Quake/shaders/world/holes.glsl

// The discard itself: one of the world's own faces (QVR_CF_WORLD_STATIC: not a brush model's, so not the promoted
// brushes') whose world position (in_pos, the world vertex shader's) is inside a carved box (one its cell's bucket
// lists: vr_geomod_draw.cpp makes the same hash). The shaders take their derivatives before any discard
// (world_fragment_shader's dpdx/dpdy's comment); this is the discard's place: after them, before any texture read.
#define QVR_WORLD_HOLES_DISCARD "" // Quake/shaders/world/holes_discard.glsl

// the opaque world's depth pre-pass with pixel depth offset (glprogs.world_depth_pdo, r_world.c): the shading pass
// then passes only where its depth is as far as the pre-pass's or nearer, so the pre-pass writes how far the
// parallax mapping's hits can be at most (ParallaxReach, a little more; the shading pass's hit is never further), not
// the walk itself; the surface's own depth where there is no parallax. Pixels whose hit is nearer than that bound
// shade again under nearer surfaces there (a few units), and the shading pass writes the hits' real depth.
#define QVR_WORLD_DEPTH_FS_MAIN "" // in the files of the texts that name it

////////////////////////////////////////////////////////////////

// specular anti-aliasing (vr_specular_aa; see SpecLobe in LIGHT_BUFFER), fragment shaders only. NormalSpread: the
// variance of the normal n over the pixel from its screen derivatives (Kaplanyan and Tokuyoshi: a pixel's filter of
// variance 0.25 over its change per pixel, at most 0.09). SpecularAA: the pixel's lobe from it (0 where there are no
// derivatives: after a discard) and the normal map's (BumpSpread).
#define SPECULAR_AA_FUNCTIONS "" // Quake/shaders/common/specular_aa.glsl

////////////////////////////////////////////////////////////////

// detail textures (vr/vr_detail.cpp, vr_detail): a fine grain (stone, metal, wood, grime...) from a texture array,
// multiplied over the world's textures close to the eye. Needs the frame data (Detail).
#define DETAIL_FUNCTIONS "" // in the files of the texts that name it

////////////////////////////////////////////////////////////////

// liquids (vr/vr_water.cpp): waves, fresnel, glints, refraction, lava's glow, and caustics on what is under water.
// Everything is a function of the world position and the time (the same in both eyes) and of the view vector. Needs
// the frame data. The kind is in a call's flags (bits 3-5): 1 lava, 2 slime, 3 teleport, 4 water.
// LIQUID_SWELL, in the vertex shaders too: the geometric waves (vr_water_geo_waves).
#define LIQUID_SWELL "" // Quake/shaders/world/liquid_swell.glsl

#define LIQUID_FUNCTIONS "" // Quake/shaders/world/liquid.glsl
