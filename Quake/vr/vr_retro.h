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

// Retro texture settings shared by C and C++. See shaders/common/retro.glsl.

#ifndef QVR_VR_RETRO_H
#define QVR_VR_RETRO_H

#define QVR_RETRO_MAX_SETS 64 // sets in the block (0: none; the categories', then the overrides')

// The settings of a set (3 vec4s), as RetroSets holds them:
//   P0: x block size (> 0), y edge softness (pixels; 0 hard), z the blocks a pixel spans where it is plain mipmapping
//       again (it starts fading at half that), w 1 snapping (0: the texture as it was, only the palette and dither)
//   P1: x palette strength (0..1), y dither strength, z dither cell (blocks), w bumps (0 smooth, 1 the blocks')
//   P2: x 1 block colour = the average under it (its mip level; 0 the texel at its centre), y 1 block size in world
//       units (0: in the texture's own texels), z how much of the detail textures' grain stays (vr_detail), w 1: off (a
//       part of your body whose category is off: one draw, a set a part)
//

#endif // QVR_VR_RETRO_H
