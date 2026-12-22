// vr_extmaps.hpp -- external material maps for the world's textures (vr_extmaps; docs/vr-port/archive/ROUND21.md,
// "External material maps"). A texture pack made for Quake's textures may come with maps of its own beside its
// pictures: Quetoo's (jdolan's quetoo-data, textures/quake: CC-BY-SA 4.0) has <name>_norm (a normal map, its height in
// alpha), <name>_spec (a specular colour), <name>_luma / _glow and <name>.mat (Quetoo's material: specularity,
// hardness, and which maps). Quake VR ships a subset of them, unchanged (quakevr/textures_quetoo/: its README.md has
// the credits and licence; Misc/quakevr/select_quetoo_maps.py picks them), the default vr_extmaps_dir. Image_LoadImage
// reads a "vrext/<file>" path from that folder (VR_ExtMapsOpen), so the textures made from them reload like any other.
//
// A pack's name for a texture: lower case, a liquid's '*' dropped, an animation's frame moved to the end (+0button is
// button+0). Its maps are used only where its own picture matches the texture drawn (vr_extmaps_match: the correlation
// of their detail at 64 x 64; a repainted picture's bumps don't fit the art on the wall), on regular textures (not
// liquids, not the sky). The normal map is kept beside the one made from the shading, the specular map and the .mat's
// numbers per texture (texture_t), so vr_extmaps_normals, vr_extmaps_spec and vr_extmaps_luma change at once;
// vr_extmaps itself takes effect on the next map.

#pragma once

#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

struct texture_s;

namespace qvr::extmaps
{

// VR_ClientInit: the vr_extmaps_stats and vr_extmaps_frames commands.
void init();
// The map load's decoding ahead (vr_imgprefetch.cpp, the main thread): the pack's images VR_ExtMapsPrepare and
// VR_ExtMapsAttach may read for the regular texture `texname`, as groups of alternatives ("vrext/<file>", no extension;
// the first found is the one read): its picture, its normal map, its specular map, its glow. Nothing with vr_extmaps 0.
void prefetchNames(const char* texname, za::Vector<za::Vector<za::String>>& groups);
// The accepted pack map is complete: generated companions need not duplicate its RGB and alpha in VRAM.
bool completePending();

// The texture whose surface (normal map, parallax heights, specular map, detail) `t` is drawn with: an animation's
// frame its lead frame's (VR_AnimSurfaces, vr_anim_surface), else `t`. Its colours and glow stay its own.
const struct texture_s* surface(const struct texture_s* t);

} // namespace qvr::extmaps
