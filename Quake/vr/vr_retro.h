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

// vr_retro.h -- retro textures (vr_retro.cpp; docs/vr-port/archive/ROUND21.md, "Retro textures"): the GLSL the world
// and model shaders share (gl_shaders.h, vr_glsl.h) and the sizes the C++ side fills. C and C++.
//
// High-resolution textures (QRP, external packs) are drawn in Quake's chunky look, in the shader that reads them (not
// a post-effect over the image): the texture is read on a coarser grid of blocks (a block: Block Size of the texture's
// own Quake texels, or of world units), each block the average of the texels under it (the mip level of its size, read
// at its centre), its edges sharp but anti-aliased over a pixel or so (no crawl as the head moves), back to plain
// mipmapping where blocks get smaller than a pixel; optionally pulled to Quake's 256 colours (with an ordered dither
// fixed to the blocks, not the screen), the bump and specular maps smooth, blocky or in between.
//
// Each kind of thing drawn (World; later the others) has its own set of settings: a set in the RetroUBO (binding 3),
// chosen per draw call (Call.retro) or instance (Instance.retro), 0 none.

#ifndef QVR_VR_RETRO_H
#define QVR_VR_RETRO_H

#define QVR_RETRO_MAX_SETS    64 // sets in the block (0: none; the categories', then the overrides')
#define QVR_RETRO_UBO_BINDING 3  // the uniform block's binding (0 frame data, 1 the light clusters' input, 2 AO)
#define QVR_RETRO_LUT_UNIT_WORLD \
    10 // the palette's table (gl_palette_lut, Ironwail's 128^3 nearest-colour index) in the world shader
#define QVR_RETRO_LUT_UNIT_ALIAS  3 // ... in the model shader (free there)
#define QVR_RETRO_LUT_UNIT_GFX    2 // ... in vr_gfx's (decals, Quake VR's particles: vr_gfx_gl.cpp)
#define QVR_RETRO_LUT_UNIT_SPRITE 3 // ... in the sprites' and Quake's particles' (r_sprite.c, r_part.c)

// QVR: the functions reading a texture, twice where the world's textures are in arrays (QVR_WORLD_ARRAYS: the bound
// path's array twins, vr/vr_worldarrays.cpp): for sampler2D, then for sampler2DArray (the layer: WLayer, the call's,
// the same in all four of its arrays). `funcs` names the sampler type QVR_S and wraps each coordinate in QVR_UV().
#define QVR_SAMPLER_TWINS(funcs) "" // in the files of the texts that name it

// the retro textures' reads (QVR_RETRO_GLSL, twice: QVR_SAMPLER_TWINS)
#define QVR_RETRO_SAMPLER_FUNCS "" // Quake/shaders/common/retro_samplers.glsl

// The settings of a set (3 vec4s), as RetroSets holds them:
//   P0: x block size (> 0), y edge softness (pixels; 0 hard), z the blocks a pixel spans where it is plain mipmapping
//       again (it starts fading at half that), w 1 snapping (0: the texture as it was, only the palette and dither)
//   P1: x palette strength (0..1), y dither strength, z dither cell (blocks), w bumps (0 smooth, 1 the blocks')
//   P2: x 1 block colour = the average under it (its mip level; 0 the texel at its centre), y 1 block size in world
//       units (0: in the texture's own texels), z how much of the detail textures' grain stays (vr_detail), w 1: off (a
//       part of your body whose category is off: one draw, a set a part)
//
// RetroBegin picks the pixel's set (Retro, 0 none) and its grid; RetroSample reads a texture through it (colour,
// palette with quant), RetroAux a bump or specular map (blended by P1.w). Derivatives come from the caller (taken
// before any discard): only textureLod and textureGrad here.
#define QVR_RETRO_GLSL(lut) "" // Quake/shaders/common/retro.glsl

// The engine's calls (VR_RetroUpload, VR_RetroBind, VR_RetroCall, VR_RetroInstance) are declared in vr_api_render.h.

#endif // QVR_VR_RETRO_H
