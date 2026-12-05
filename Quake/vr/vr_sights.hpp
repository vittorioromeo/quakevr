// vr_sights.hpp -- the weapons' glowing iron sights in a colour of the player's choosing
// (vr_sight_hue, vr_sight_saturation). The sights are painted into the skins of the shotgun and the
// double shotgun (and the shotgun's pickup) in the fullbright "fire" palette indices, 224..239, 252
// and 253 (a gradient from deep red through orange to pale yellow; nothing else those skins show
// uses them: Misc/quakevr/recolor_shotgun_sight.py). Those skins are uploaded with a palette whose
// fire entries are turned to the chosen hue, keeping each entry's brightness and relative saturation
// (so the gradient keeps its shape), and uploaded again when the cvars change. The glow
// (vr_weapon_glow, the bloom) comes from those texels, so it takes the same colour.
//

#pragma once

// VR_SightPalette (gl_texmgr.c calls it) is declared in vr_api_render.h, TexMgr_ReloadImagesNamed in vr_engine.hpp.
//
// The front post (vr_sight_front_hue_shift, by default on): its sight texels (each skin's patch the front post's
// triangles map, found from the models' geometry: Misc/quakevr/sight_front_posts.py) take a palette turned that much
// further round the hue circle, set by VR_SightFront after the skin's conversion, so the front post reads apart from
// the rear notches. Shotgun (and its pump parts), double shotgun (and its break-open parts), lightning gun and plasma
// gun, nail pistol.

namespace qvr::sights
{

void init(); // vr_sight_front_test: the front post table against the models' skins and the colours they upload with
void colourChanged(); // the player's colour as drawn changed without a setting (clothhue: his team's): the skins again

// The sight indices of the skin of `name` (a model's path, or a skin texture's name "progs/x.mdl:frame0"): the fire
// palette (224..239, 252, 253), or on a lava-sighted skin (the nail pistol's lava look: its lava glows in the fire
// palette, as the lava nailguns' does) only its sight inserts' own indices, 234..236 (nplava2). vr_sightalign.cpp finds
// the sight line by the same texels.
[[nodiscard]] bool lavaSighted(const char* name);
[[nodiscard]] bool isSightIndex(int i, bool lava);

// (sightmixed: vr_seat_mixed_test) a probe of the sighted skins' images each seat's views bind (r_alias.c's draws):
// armed by probeStart, stopped by probeStop; probeCompare reads back the images two seats' views bound of the same
// skins and measures the hue of the texels where they differ, in each.
struct ProbeResult
{
    int   skins  = 0;    // the sighted skins (and glows) both seats' views bound
    int   same   = 0;    // ... of them, bound as the same image (one colour in both)
    int   unread = 0;    // ... whose images couldn't be read back
    int   texels = 0;    // the texels that differ between the two seats' images
    float hue[2]{};      // their mean hue (degrees, weighted by saturation and value) in seat A's image, seat B's
    bool  steady = true; // every seat's views bound one image of each skin while armed
};
void                      probeStart();
void                      probeStop();
[[nodiscard]] ProbeResult probeCompare(int seatA, int seatB);

} // namespace qvr::sights
