// vr_geomodtex.hpp -- each texture's destruction marks (texmarksmat): a texture set to break as a material other than
// its name reads (vr_blastkinds.hpp materialOf: its crater's size, its inside's look, a door's weight), and multipliers
// on top of its material's: crater size, resistance (the damage a crater of a size takes), rubble, a blown-off door's
// weight. Kept in quakevr/data/geomod_textures.txt (vr_geomod_tex_file), one line a texture, sorted, only what is set:
//   <texture> [material <unknown|metal|stone|brick|rock|wood|dirt|glass>] [size <x>] [resist <x>] [debris <x>] [weight <x>]
//             [lightshoot <0|1>] [lighthealth <x>] [lightcut <0-255>] [lightgrow <0-2>] [lightstrength <x>]
// shootlights (vr_shootlights.hpp): whether its lamps are shot out (unmarked: a glowing texture, not animated, is)
// and their health, times.
// Read at each map's load (geomod::loadMaterials) and by vr_geomod_tex_reload; written by the Texture Tweaks window
// (vr_texstudio) and vr_geomod_tex. A change takes at the next carve.
//
// Multiplayer: the file ships with the game, so host and clients read the same marks. A crater's size is the host's
// (its record carries it); a client's own rubble and insides read its own copy: a host's live edit reaches a client at
// its next map (or vr_geomod_tex_reload), meanwhile a carve whose insides differ is taken as the host made it
// (geomodnet's checksum fallback).
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::geomodtex
{

// A texture's marks (a texture without a line: all default).
struct Marks
{
    int   material{-1}; // a blastcarve::Material, -1 none (its name's)
    float size{1.f};    // its craters' radius, times (Materials Matter on)
    float resist{1.f}; // the damage its craters take, times: a blast carves as one of damage / resist (Materials Matter on)
    float debris{1.f};  // its craters' rubble, times
    float weight{1.f};  // a blown-off door of it: its density, times
    int lightShoot{-1}; // shootlights: its lamps shot out: -1 auto (a glowing texture; animated: a light's), 0 no, 1 yes
    float lightHealth{1.f}; // ... their health, times
    // shootlights2: what counts as lamp: -1 auto (its fullbright texels; a light texture without them, its texels at
    // least 200 bright), 0 fullbright only, 1-255 also every texel at least this bright (its brightest channel);
    // lightGrow: each lamp grown this many texels (0-2; -1 auto: 2), so its rim goes dark with it.
    int lightCut{-1};
    int lightGrow{-1};
    // shootlights5: the light its lamps give, times (0-4): the map's lights whose lamps are its, as the relight
    // brightens or dims them (lightfixtures; their share by its lamps' area), and vr_relight's glow lights of it.
    float lightStrength{1.f};
};

// shootlights5: a texture's lamps painted by hand (Texture Tweaks > Destruction > Paint Lamps), over what is found
// from its texels: w x h texels (1: a lamp's). Kept in quakevr/data/lamp_paint.txt, a line a texture:
//   <texture> <w> <h> <runs>   (runs: the texels row by row as counts, unlit first: "200,6,58,6,...")
// Main thread. paintOf: false none. setPaint: an empty mask removes it; the file written, generation bumped.
[[nodiscard]] bool        paintOf(const char* texture, int& w, int& h, za::Vector<za::U8>& out);
bool                      setPaint(const char* texture, int w, int h, const za::Vector<za::U8>& mask);
[[nodiscard]] const char* paintFileName(); // relative to quakevr/
// A test's own file read (at the next load) and written from now on (a literal: kept by its pointer); null: the game's.
void usePaintFile(const char* file);

// screens: the computer screens shot out, each whole (shootlights): areas of a texture from bezel to bezel, by hand.
// Kept in quakevr/data/screens.txt, a line a picture:
//   <texture> <w> <h> <*|picture> <x0,y0,x1,y1[,corner]>... | none | guess
// texture: an animation's +0/-0 prefix left out, every frame of that size; picture: the 64-bit FNV-1a of its w x h
// texels, where maps have different pictures of that name and size (*: any that has no line of its own). An area: x1, y1
// not included, its corners cut diagonally by that many texels. none: that picture has no screen, whatever the * line
// says. guess: where vr_screenguess.hpp finds them, until somebody has looked.
// The file is the one source. Written by the Texture Tweaks window (Destruction > Paint Lamps and Screens: setScreenLine)
// and by hand; Misc/quakevr/apply_screen_verdicts.py adds a review's answers to it and leaves the lines it has.
struct ScreenArea
{
    int x0{0}, y0{0}, x1{0}, y1{0}, corner{0};

    [[nodiscard]] bool operator==(const ScreenArea&) const = default;

    [[nodiscard]] bool covers(int x, int y) const // texel x, y is the screen's (not a cut corner)
    {
        const int u = x - x0, v = y - y0, w = x1 - x0, h = y1 - y0;
        return u >= 0 && v >= 0 && u < w && v < h &&
               (u < w - 1 - u ? u : w - 1 - u) + (v < h - 1 - v ? v : h - 1 - v) >= corner;
    }
};
// The areas of `texture` (its w x h texels at `px`): its picture's own line, else the * line; false none. Main thread.
[[nodiscard]] bool screensOf(const char* texture, int w, int h, const za::U8* px, za::Vector<ScreenArea>& out);

// One line of the list, as an editor sets it (picture 0: the * line). Main thread.
struct ScreenLine
{
    bool                   has{false};   // there is one
    bool                   guess{false}; // its areas are the first guess's (`areas` empty)
    za::Vector<ScreenArea> areas;        // (none, and no guess: `none`)
};
[[nodiscard]] unsigned long long pictureOf(int w, int h, const za::U8* px); // a picture's number, never 0
[[nodiscard]] ScreenLine         screenLine(const char* texture, int w, int h, unsigned long long picture);
// ... some line of that texture and size names a picture.
[[nodiscard]] bool screenPictures(const char* texture, int w, int h);
// The line set (or, without `has`, taken out), the file written, generation bumped; false: not written.
bool setScreenLine(const char* texture, int w, int h, unsigned long long picture, const ScreenLine& line);
// Relative to quakevr/: data/screens.txt; with a test's marks (vr_geomod_tex_file, ..._test.txt) data/screens_test.txt.
[[nodiscard]] const char* screensFileName();

// `texture`'s marks (an animation's "+0"/"-0" prefix skipped; any case). Any thread: the table is fixed-size, a mark
// changed in place.
[[nodiscard]] Marks marksOf(const char* texture);

// `texture` marked `m` (all default: its line dropped) and the file written; false: not written.
bool set(const char* texture, const Marks& m);

void load(); // the file read again (each map's load)

// Bumped at each change of any mark (set, load): shootlights' lamps found again (main thread).
[[nodiscard]] unsigned generation();

[[nodiscard]] int         count();    // textures with marks
[[nodiscard]] const char* fileName(); // relative to quakevr/

// How `texture` breaks, in words (the Texture Tweaks window's): 0 the material, 1 the crater, 2 the inside, rubble and
// door weight.
[[nodiscard]] const char* statusLine(const char* texture, int line);

void registerCommands(); // vr_geomod_tex, vr_geomod_tex_reload, vr_geomod_tex_reset

} // namespace qvr::geomodtex
