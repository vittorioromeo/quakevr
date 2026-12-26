// vr_glsl_lighting.h -- Quake VR's GLSL, shadows and per-pixel light, ambient occlusion, gl_zfix's push back: part of
// vr_glsl.h (included there, in this order; macros only, spliced into gl_shaders.h's shaders by name).

#pragma once

// the bumped normal (SHADOW_FUNCTIONS, twice: QVR_SAMPLER_TWINS, vr_retro.h)
#define QVR_BUMPED_NORMAL_FUNCS "" // in the files of the texts that name it

// shadows and per-pixel light (vr/vr_lighting.cpp). Needs the frame data and LIGHT_BUFFER.
// ShadowFlags: bits 0-1 filter (1, 4, 9 or 16 taps), 4 dynamic lights uncapped, 8 per-pixel
// dynamic lights on models, 16 DarkPlaces' falloff (a light's minlight is then its ambient), 32
// models lit on a par with the world (vr_model_light_parity). A light's six faces (+x -x +y -y +z -z; right and up below, forward
// the axis) sit 3 x 2 from its origin in the atlas; depth is reversed, SHADOW_NEAR / distance
// along the face's axis; each face has a border of SHADOW_BORDER texels for filtering.
// QVR: vr_gles_define's probes (C4m; QUEST_OPTIMISATIONS.md 6t): one of the lights' lite form's parts (gl_shaders.c
// GL_LightsLiteDefines) taken back out, in a session, to time each alone.
#define QVR_LIGHTS_LITE_PROBES "" // in the files of the texts that name it
#define SHADOW_FUNCTIONS       "" // Quake/shaders/lighting/shadows.glsl

////////////////////////////////////////////////////////////////

// dynamic ambient occlusion (vr/vr_ao.cpp): ellipsoids round monsters, items, gibs and your body, boxes round
// brush models (doors, lifts, the item boxes), darkening the baked light near them; in world space, the same in both
// eyes. Uniform block 2 (vr_ao.cpp's GpuBlock): up to 64 occluders of 6 vec4s (the centre and the reach round it; 3
// rows into its own space: an ellipsoid's unit sphere, a box's frame; its radii squared or half sizes, w 1 a box;
// strength, reach (an ellipsoid's in radii, a box's in units), -, its model's group), and each eye's screen tiles (the
// light clusters' 32 x 16, two per uvec4) and depth slices (their 32): which occluders can reach the tile, and the
// slice. Needs LIGHT_BUFFER's tile counts and the frame data's ZLogScale and ZLogBias.
#define AO_FUNCTIONS "" // Quake/shaders/lighting/ao.glsl

////////////////////////////////////////////////////////////////

// gl_zfix (CF_USE_POLYGON_OFFSET: brush entities, so that one flush with a wall loses to it): the clip-space depth
// (z, w) of a point pushed back 1/4096 of its distance, whatever the near plane. Ironwail added a constant 1/1024 to
// clip z, which pushes a point back (that / the near plane) of its distance with reversed Z, half that without:
// 1/4096 at the desktop's near plane of 4 units, but 1% at the headset's 0.1 (vr_nearclip), so that a button 8 units
// proud of its panel went behind it from 800 units away (NOTES.md vrfiringrange_2026-10-06_13-11-00). Moving clip z
// towards the far plane's (0 reversed, w otherwise) by a fraction moves the point back by that fraction (to first
// order) with any near plane, and keeps the depths' order (portals' oblique near planes too).
#define QVR_ZFIX_FRACTION "" // in the files of the texts that name it
#define QVR_ZFIX_FUNCTION "" // Quake/shaders/common/zfix.glsl
