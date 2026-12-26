// vr_detail.hpp -- detail textures (vr_detail; ROUND17.md (removed 2026-10-06; git history), "Detail textures"). In VR walls are always
// close, and Quake's textures (QRP's too) turn into big blurry texels there. As in DarkPlaces and Quake 3, a fine
// tiled grain (stone, brushed metal, wood, grime, organic cells, plaster) is multiplied over the world's and brush
// models' textures around mid-grey (the average brightness is unchanged), faded in within a metre or two of the eye.
//
// The grains are images, quakevr/textures/vr/detail_<kind>.png (Misc/quakevr/make_detail.py), in one texture array
// in the view. Which one a texture gets, at what size and strength, comes from quakevr/textures/vr/detail.cfg (texture
// name patterns, documented there), then from the texture's colours; wood's and brushed metal's grain is turned to
// run along the texture's own. The world shader (DetailFactor in gl_shaders.h) reads the array at the texture's own
// coordinates (after parallax), scaled to world units, with a finer second octave very close; nothing past
// vr_detail_distance.

#pragma once

#include "vk/qvk.h"

namespace qvr::detail
{

// VR_ClientInit: the vr_detail_reload command.
void init();

// A map's load (VR_NewMap): detail.cfg read for it and the images' array made, as VR_DetailView would in the first frame.
void                  prepare();
[[nodiscard]] qvk_tex texture();

// The game directory changed (VR_OnGameDirChanged): Mod_ResetAll reuses the models' slots for other models, and the
// files are another game's; detail.cfg, its images and the textures' details read again on the next map.
void onGameDirChanged();

} // namespace qvr::detail
