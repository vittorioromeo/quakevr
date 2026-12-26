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
#define QVR_POSTPROCESS_UNIFORMS "" // Quake/shaders/post/postprocess.glsl

// under water, the view wobbled and blurred; the bloom added
#define QVR_POSTPROCESS_WATER_BLOOM "" // in the files of the texts that name it

// graded (vr_grade) and dithered into the 8-bit image (after QVR_POSTPROCESS_WATER_BLOOM: its pp_size)
#define QVR_POSTPROCESS_GRADE_DITHER "" // Quake/shaders/post/grade_dither.glsl

// The colour the world, the liquids and the models write (after the frame data, which holds SceneTone): clamped at
// SceneTone.x (1, or the float scene's top), or, negative, drawn straight into the eye's 8-bit image (with
// the Quest's fixed foveation): times the exposure (-SceneTone.x), rolled off with the post-process's tone curve
// (QvrTonemap, vr_tonemap.h, with vr_tonemap.hpp's knee 0.8 and white point 4: w = 16) instead of clipping at 1.
#define QVR_SCENE_TONE_GLSL "" // Quake/shaders/common/scene_tone.glsl

// the frame data's Quake VR fields (lights, liquids, detail, tone)
#define QVR_FRAMEDATA_FIELDS "" // in the files of the texts that name it

// The map's gusts (vr_wind.hpp) at a place, for the vertex shaders of what sways (after FRAMEDATA_BUFFER): the way it
// blows, as long as it is strong; `back` seconds ago. vr_wind.cpp's at() and shape() are the same on the CPU.
#define QVR_WIND_GLSL "" // Quake/shaders/ambient/wind.glsl

// A bough in the wind (vr_treesway.hpp): its vertex at `p`, its root, how freely it swings. It turns about its root,
// its length kept; a slow nod in a calm, a gust bends it over and shakes it.
#define QVR_BOUGH_GLSL "" // in the files of the texts that name it

// Single-pass stereo (vr/vr_stereo_single.cpp, docs/vr-port/STEREO.md): a multiview twin (QVR_MULTIVIEW) reads each
// view's view-projection and eye position from this block; the blocks that declare ViewProj, EyePos, FrameViewProj and
// FrameEyePos name their own members otherwise there (QVR_MONO), and these macros stand for them. Without
// QVR_MULTIVIEW, nothing.
#define QVR_STEREO_VIEWS "" // Quake/shaders/common/stereo_views.glsl

// the frame data the alias shaders read (vr/vr_lighting.cpp); its own names, since the alias
// instance buffer has a ViewProj, Fog, EyePos and ScreenDither of its own.
#define ALIAS_FRAMEDATA_BUFFER "" // Quake/shaders/alias/framedata.glsl

// The shaders' pieces by family, in their old order (the head above and the tail below stay here).
#include "vr_glsl_lighting.h"
#include "vr_glsl_surface.h"
// The 4x4 Bayer matrix's entry (0 .. 15, as a float) at it (0 .. 3 each): 4 B2(it & 1) + B2(it >> 1), B2(x, y) =
// ((x ^ y) << 1) | y; the same as the table {0, 8, 2, 10, 12, 4, 14, 6, 3, 11, 1, 9, 15, 7, 13, 5} by rows, without an
// array indexed per pixel (on some mobile compilers in scratch memory). A GLSL macro, defined once whichever shader
// splices it first (the world's BoxWounds, the alias' WoundsAt).
#define QVR_BAYER4_GLSL "" // Quake/shaders/common/bayer4.glsl

// The grass's and the hanging moss's light at their light styles' levels now (vr_grass.cpp, vr_amb_moss.cpp):
// `name`(base) from the instance's packed styles `styles` (each style * 256 + its share of the light, 0-255) and the
// uniform block's levels `table` (4 a vec4), clamped to [`lo`, 2.2]. No styles: the light as it is; a style left out
// (past the table) at its level 1.
#define QVR_STYLED_LIGHT_GLSL(name, styles, table, lo) "" // Quake/shaders/ambient/styled_light.glsl

// A hash of a 2D point to [0, 1) (Dave Hoskins' hash12): the grass's and the moss's texel noise, as `name`(p).
#define QVR_HASH12_GLSL(name) "" // Quake/shaders/common/hash12.glsl

// burnall: the one fire of the grass's blades, the hanging moss's strands and the cobwebs' threads (his words
// 2026-12-13: "The new grass burning effects are awesome, can you make the moss and cobweb also use that same
// effect?"). Its timing on the CPU: vr_burnfx.hpp (fireSpeed, fireTime, frontWait).
//
// QvrFireClock: a piece's own moment within its fire's time. `phase`: the time since the fire's front reached it over
// the fire's time, 0..1; `seed`: its own, 0..1. x: its burn 0..1 (the fire's line crossing it), y: its embers 1..0
// (dying out after that).
#define QVR_FIRE_CLOCK_GLSL "" // Quake/shaders/ambient/fire_clock.glsl

// QvrFireLight: the light a burning piece's texel adds (the same in the dark and by day). `above`: how far the fire's
// line has passed the texel, in the piece's lengths (under 0: still to come); `rim`: 1 on the piece's edges and its
// end, 0 in its middle (the char glows there longest); `fire`: QvrFireClock's; `f1`, `f2`: the texel's two hashes;
// `flick`: its flicker now, 0.4..1; `glow`: the Burning Glow setting times how alight the piece is. The line bright and
// uneven by texel (yellow at its hottest, orange, deep red as it cools); behind it the edges glow, cooling with the
// distance; then about a fifth of the texels stay as embers, each out at its own moment.
// QvrFireRim: a ribbon's `rim` from where the texel is across it (-1..1) and along it (0 root..1 tip).
#define QVR_FIRE_LIGHT_GLSL "" // Quake/shaders/ambient/fire_light.glsl

// The trees' boughs pushed, cut and burnt (vr_treeboughs.cpp; QVR_BOUGHS_LIVE: GL_WorldBoughsProgram alone). BoughParams:
// x the fire's glow, y the time (its flicker). BoughBend: a bough's push, w 1 when it has anything cut or burnt;
// BoughRect: its picture's corner and one over its size. BoughMap: its tile of 16 x 16 cells: r burnt or burning,
// g cut, b what is left of the fire's time (1..0), a alight.
// The cut-out texels are the needles: each is gone, charred or glowing by its own moment, the grass's one fire
// (QvrFireClock, QvrFireLight); the stem down the picture's middle and the lines of its side twigs stay, black.
// QvrBoughLook: that done to the texture's texel before the alpha test; the light to add after the lighting.
// clang-format off
#define QVR_BOUGHS_VS "" // in the files of the texts that name it
#define QVR_BOUGHS_FS "" // in the files of the texts that name it
#define QVR_BOUGHS_FS_LIGHT "" // in the files of the texts that name it
// clang-format on

#include "vr_glsl_world.h"
#include "vr_glsl_alias.h"

// What lies behind a teleporter shown in this view (vr/vr_portals.cpp VR_PortalFrameData: PortalPlane, PortalMin,
// PortalMax), seen through its aperture from the eye: the view through the gate covers it, but a see-through gate
// surface (vr_teleporter_surface_opacity under 1) writes no depth, and what is drawn after it (Quake's particles, sprites,
// see-through models) showed over it. `pos`: in the world.
// (The alias shaders' frame data has its own names: QVR_BEHIND_SHOWN_GATE_ALIAS.)
#define QVR_BEHIND_SHOWN_GATE "" // Quake/shaders/common/behind_gate.glsl

#define QVR_BEHIND_SHOWN_GATE_ALIAS "" // in the files of the texts that name it

// soft sprites, fading out close in front of the scene
#define QVR_SPRITES_FS_SOFT "" // in the files of the texts that name it

// a spot light's bounding sphere
#define QVR_CLUSTER_SPOT_BOUNDS "" // in the files of the texts that name it

// Temporal anti-aliasing's motion vectors (vr_temporal.cpp, docs/vr-port/TEMPORAL.md 5): the eye's view-projection a
// frame ago (unjittered) and this frame's jitter; all zero outside the eyes' scenes (TemporalJitter.w 0: none written).
#define QVR_TEMPORAL_BLOCK "" // Quake/shaders/common/temporal.glsl

// The vertex's clip position a frame ago (0: it does not move by itself; the camera's motion comes from the depth).
#define QVR_TEMPORAL_VS_OUTPUT "" // in the files of the texts that name it

// The motion target (colour attachment 1, written while VR_TemporalMotionWrites has it on): xy uv a frame ago minus uv
// now (unjittered), z the depth, w the eye's stamp (-1: the camera's motion; + 0.5: a liquid, its warp animated).
// Written first in main (before any early return: an output left unwritten is undefined).
#define QVR_TEMPORAL_FS_OUTPUT "" // Quake/shaders/common/temporal_out.glsl
