// vr_geomodtex.hpp -- each texture's destruction marks (texmarksmat): a texture set to break as a material other than
// its name reads (vr_blastkinds.hpp materialOf: its crater's size, its inside's look, a door's weight), and multipliers
// on top of its material's: crater size, resistance (the damage a crater of a size takes), rubble, a blown-off door's
// weight. Kept in quakevr/data/geomod_textures.txt (vr_geomod_tex_file), one line a texture, sorted, only what is set:
//   <texture> [material <unknown|metal|stone|brick|rock|wood|dirt>] [size <x>] [resist <x>] [debris <x>] [weight <x>]
// Read at each map's load (geomod::prepareRock) and by vr_geomod_tex_reload; written by Debug > Grass > Texture Marks
// (the texture you aim at: its Destruction rows) and vr_geomod_tex. A change takes at the next carve.
//
// Multiplayer: the file ships with the game, so host and clients read the same marks. A crater's size is the host's
// (its record carries it); a client's own rubble and insides read its own copy: a host's live edit reaches a client at
// its next map (or vr_geomod_tex_reload), meanwhile a carve whose insides differ is taken as the host made it
// (geomodnet's checksum fallback).
#pragma once

namespace qvr::geomodtex
{

// A texture's marks (a texture without a line: all default).
struct Marks
{
    int   material{-1}; // a blastcarve::Material, -1 none (its name's)
    float size{1.f};    // its craters' radius, times (Materials Matter on)
    float resist{1.f}; // the damage its craters take, times: a blast carves as one of damage / resist (Materials Matter on)
    float debris{1.f}; // its craters' rubble, times
    float weight{1.f}; // a blown-off door of it: its density, times
};

// `texture`'s marks (an animation's "+0"/"-0" prefix skipped; any case). Any thread: the table is fixed-size, a mark
// changed in place.
[[nodiscard]] Marks marksOf(const char* texture);

// `texture` marked `m` (all default: its line dropped) and the file written; false: not written.
bool set(const char* texture, const Marks& m);

void load(); // the file read again (each map's load)

[[nodiscard]] int         count();    // textures with marks
[[nodiscard]] const char* fileName(); // relative to quakevr/
[[nodiscard]] bool        saved();    // the last change was written

// Debug > Grass > Texture Marks' Destruction rows (vr_geomod_tex_*): once a frame (the view's effects), after the
// grass's aim: the aimed texture's marks load into them, a row changed marks it.
void rowsFrame();
// ... their status lines (0 the material, 1 the crater, 2 the inside, rubble and door weight, 3 the file). Showing them
// starts the aim's picking.
[[nodiscard]] const char* pageLine(int line);

void registerCommands(); // vr_geomod_tex, vr_geomod_tex_reload, vr_geomod_tex_reset

} // namespace qvr::geomodtex
