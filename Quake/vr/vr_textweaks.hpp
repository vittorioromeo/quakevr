// vr_textweaks.hpp -- any map texture's look changed by hand (textweaks): its brightness, contrast, saturation and
// relief strength, kept in quakevr/data/texture_tweaks.txt (vr_textweaks_file) and edited in the Texture Tweaks window
// (vr_texstudio, vr_texstudio_window.cpp) or with vr_textweak. One line a texture, sorted, only what is set:
//   <texture> [brightness <x>] [contrast <x>] [saturation <x>] [relief <x>] [puddles <x>]
//
// (puddles is no look of the texture's own: how much of it the rain's puddles flood, vr_puddles.hpp; not baked)
//
// Baked, not drawn: the numbers go into the texture's texels as they are uploaded (gl_texmgr.c: the colours before the
// mipmaps are made, the normal map's slopes and heights before its own), so no shader, call or frame knows of them; a
// texture without a line takes the upload it always took. Every way a texture is uploaded passes there (a map's load, a
// replacement image, vid_restart, gamma's reloads, the Quest's OpenGL ES), so nothing is cached under a wrong look: the
// disk caches hold what is made from the texels as they come from the map or the file, before the bake.
//
// A texture is known by its name, its animation prefix (+0, +1, +a) left out: an animation's frames are one look.
// The carved walls' insides are not map textures: their look stays the Carve Look tunables' (Debug > Tunables).
#pragma once

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

#include <glm/glm.hpp>

struct texture_s;

namespace qvr::textweaks
{

struct Look
{
    float bright{1.f};   // its colours, times
    float contrast{1.f}; // ... spread about its mean, times (0 flat)
    float sat{1.f};      // ... their saturation, times (0 grey)
    float relief{1.f};   // its normal map's slopes and its heights' depth, times (0 flat)
    float puddles{1.f};  // a map's Puddles on it, times (1 automatic: vr_puddles.hpp)
};
[[nodiscard]] bool isDefault(const Look& l);
[[nodiscard]] bool same(const Look& a, const Look& b);
[[nodiscard]] Look clamped(const Look& l); // in their ranges, two decimals (as the file keeps them)

constexpr float maxColour  = 4.f; // each colour number's and the relief's most
constexpr float maxRelief  = 4.f;
constexpr float maxPuddles = 2.f;

// The longest texture name kept (a miptex's 16 letters) and its end.
constexpr int nameSize = 17;

// `texture`'s name as the file keys it: its "+0" / "-0" animation prefix skipped.
[[nodiscard]] const char* keyOf(const char* texture);

[[nodiscard]] Look lookOf(const char* texture);
// `texture` given `look` (default: its line dropped): its textures are baked again at the next frames (frame()). The
// file is written by save(), not here: a slider dragged changes it every frame.
void                      set(const char* texture, const Look& look);
bool                      save();
void                      load(); // the file read again: the looks that changed are baked again
[[nodiscard]] bool        unsaved();
[[nodiscard]] int         count(); // textures with a look of their own
[[nodiscard]] const char* fileName();
// Bumped once changed looks are saved (or the file is read) and baked, not while a slider is dragged: what is made from
// the texels is made again then (the grass asks this; the rubble's, the door pieces' and the debris's copies: frame()).
[[nodiscard]] za::U32 settledGeneration();

// Every texture name met this session or in the file (the window's list): its i-th ("" past the end).
[[nodiscard]] const char* knownName(int i);

// The bake, once a frame: the changed textures' uploads made again in place, for a few milliseconds at most (a family
// dragged spreads over frames, each texture at its newest look).
void               frame();
[[nodiscard]] bool baking(); // some are still to be baked

// ---- What the game makes from a texture's own texels -----------------------------------------------------------------

// A look as one colour transform: each colour mixed from its grey by `sat`, times `scale`, plus `offset` (0..1 colours).
struct Transform
{
    float sat{1.f}, scale{1.f}, offset{0.f};
};
[[nodiscard]] glm::vec3 apply(const Transform& t, const glm::vec3& colour);
// `tx`'s; false: as made (nothing to apply). Any thread.
[[nodiscard]] bool transformOf(const texture_s* tx, Transform& out);
// `tx`'s look as a palette map for 8-bit copies of its texels (rubble's and door pieces' skins): the nearest lit colour
// for a lit one, the nearest fullbright for a fullbright. False: as made.
[[nodiscard]] bool paletteOf(const texture_s* tx, za::U8 out[256]);

// ---- Families --------------------------------------------------------------------------------------------------------

enum class Related
{
    Set,  // the same set: city2_1 with city2_2 and city2_5 (what follows the last '_' or the last number left out)
    Word, // the same word: city2_1 with city4_7 (everything from the first digit left out)
};
// What `texture`'s relatives' names begin with (lower case): the prefixes +0, *, { and any animation's left out.
void               stemOf(const char* texture, Related how, char out[nameSize]);
[[nodiscard]] bool related(const char* a, const char* b, Related how);

// ---- The bake itself (the tests') --------------------------------------------------------------------------------------

// RGBA texels, `n` of them, given `look`: `mean` the grey its contrast turns about (meanOf). `lightMask`: alpha 0 marks a
// fullbright texel; `glow`: every texel is one (a glow image); `keepBlack`: black texels stay so (where a separate glow
// image draws). A fullbright texel takes the brightness and the saturation, not the contrast (its offset would glow).
struct BakeKind
{
    bool lightMask{false}, glow{false}, keepBlack{false};
};
void                bakeColours(za::U8* rgba, int n, const Look& look, float mean, const BakeKind& kind);
[[nodiscard]] float meanOf(const za::U8* rgba, int n); // the opaque texels' mean grey (0..1)
// A normal map's texels: its slopes times `relief`; `heights`: its alpha's depth under the surface too (255 the
// surface; past 1 it deepens without reaching the bottom's flat end: 1 - (1 - depth)^relief).
void bakeRelief(za::U8* rgba, int n, float relief, bool heights);

void registerCommands(); // vr_textweak, vr_textweaks_reload, vr_textweaks_test

} // namespace qvr::textweaks
