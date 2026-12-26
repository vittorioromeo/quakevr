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

// vr_retrolight.h -- retro lighting (vr_retrolight.cpp; docs/vr-port/archive/ROUND21.md, "Retro lighting"): the GLSL
// the world and model shaders share (spliced into SHADOW_FUNCTIONS, vr_glsl.h). C and C++.
//
// Light in Quake's coarse look, to go with the retro textures: the baked light in a few levels (bands), optionally
// dithered between them; the lightmap read on its blocky grid; dynamic lights in levels and evaluated on a grid of
// blocks on the surface; shadows hard, blocky, in levels. Everything is fixed to the surface (the face's texel grid,
// the model's skin), never to the screen, so nothing swims as the head moves; grids turn smooth where their blocks get
// smaller than a pixel.
//
// The frame data's RetroLight[6] (all 0: off; vr_retrolight.cpp fills it):
//   [0] the world's baked light: levels a unit (0 none), their edges' softness (share of a level), dither, dither cell
//   (texels) [1] the lightmap's grid: on, its block (texels: 1 .. 16, 16 a luxel), grids' edge softness (pixels),
//   dynamic lights' block on the world (texels, 0 none) [2] the world's dynamic lights: levels a unit (0 none), the
//   levels' spacing (a power: 1 even in light, 0.5 in brightness), -, 1: any of the world's on (the world shader's
//   switch) [3] shadows: filter (0 as set, 1 one tap, 2 the shadow map's texels), levels (0 smooth, 1 on/off), block
//   (texels,
//       0 none, 1/4 .. 16: a quarter or a half of a texel is allowed, the grids still line up), edges' softness
//   [4] the models' own light: levels a unit, softness, dither, dither cell (skin texels)
//   [5] the models' dynamic lights: levels a unit, block (skin texels, 0 none), 1: any of the models' on (their
//   switch), -

#ifndef QVR_VR_RETROLIGHT_H
#define QVR_VR_RETROLIGHT_H

#define QVR_RETROLIGHT_GLSL "" // Quake/shaders/lighting/retrolight.glsl

#endif // QVR_VR_RETROLIGHT_H
