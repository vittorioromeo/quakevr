#pragma once

// vr_grassmarks.hpp -- the grass's texture marks (quakevr/grass_textures.txt: a texture marked to grow grass, weeds in
// its grout lines, or nothing, with its own band, density and height) and the grout masks (which texels of a texture
// are its grout lines: from its relief companion's heights, else from its own pixels' thin dark lines), grassgrout.

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"

struct texture_s;

namespace qvr::grass
{

enum class Mark : za::U8
{
    Auto,  // the name rules, then the grout grid's score
    Grass, // turf everywhere on it (in its band, when it has one)
    Grout, // weeds in its grout lines
    Never, // nothing grows on it
};

struct TextureMark
{
    Mark kind{Mark::Auto};
    float band{-1.f}; // the height band (0 deepest .. 1 the surface) counted as grout or growing grass (< 0: the default)
    float low{0.f};   // Grass: the band's floor (turf only on texels between low and band; grassmarks)
    float density{1.f}; // times
    float height{1.f};  // times
};

// The mark for a texture's name (case ignored), nullptr if it has none. The file is read when first asked and again
// after reloadMarks.
[[nodiscard]] const TextureMark* findMark(const char* texName);
// Sets (or, Auto with every default, removes) a texture's mark and writes the file at once.
bool setMark(const char* texName, const TextureMark& mark);
void reloadMarks();
// Bumped by every change (a rebuild's key).
[[nodiscard]] za::U32 marksGeneration();
// The file read (quakevr/<vr_grass_marks_file>) and where it is written.
[[nodiscard]] const char* marksName();
[[nodiscard]] const char* marksWritePath();
[[nodiscard]] int         markCount();
[[nodiscard]] const char* markNameAt(int i); // (the i-th marked texture's name, in the file's order; "" past the end)
[[nodiscard]] const char* markKindName(Mark kind);

// A texture's grout lines at its own resolution: each texel's height (0 deepest .. 255 the surface: the relief
// companion's, else how much darker than its neighbours across a line it is) and whether it is a grout line (0 no, 1 a
// line, 2 a line near a crossing), with the grid's regularity score (0..1: long straight lines both ways explain its
// dark texels) and the share of texels on lines.
struct GroutMask
{
    int                w{0};
    int                h{0};
    za::Vector<za::U8> height;
    za::Vector<za::U8> line;
    float              score{0.f};
    float              share{0.f};
    float              band{-1.f};
    bool               relief{false}; // from its relief companion (textures/pbr/<hash>_norm.png's alpha)
    bool               valid{false};
};
// `band`: the height band counted as grout (0..1).
void makeGroutMask(const texture_s* tx, float band, GroutMask& out);

// A name the auto grout never takes (metal, tech, wood, lights, liquids...): its word, else nullptr.
[[nodiscard]] const char* groutExcludedWord(const char* texName);

} // namespace qvr::grass
