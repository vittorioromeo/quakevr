// vr_geomoddoors_frac.hpp -- a door's pieces when it breaks (geomoddoors2; his words 2026-12-10: "on first destruction,
// the doors break in 6-8 evenly fractured pieces with real collision and weight. Those pieces can be further broken
// down 1-2 times, and when the debris are small enough, they will act like 'cosmetic debris' without collision and
// fade away after a bit." -- "Would be cool if we could do that dynamically so that we don't have to hardcode the
// fracturing").
//
// A piece is the door's own solid (its submodel's hull 0 solid leaves, as its Box3D body had them) cut by Voronoi
// cells: at each break the region (the door, or the piece breaking) gets N sites spread evenly through it (seeded
// samples inside it, the sites a farthest-point pick of them, then two Lloyd steps, then a small jitter), and each
// piece is what lies nearer its site than any other (the sites' bisector planes). Each piece is an alias model made in
// memory from its name, "progs/vr_doorbit.mdl#<sub>_<seed>_<i>o<n>-<i>o<n>...": the door's submodel, the seed (the
// map's name and the submodel hashed), and per break its index among its n siblings. Everything follows from the name
// (the counts are in it, not in the settings), so a server, every remote client and a loaded game make the same piece
// (MP and saves: the entity's model name is all they need). Its faces: the door's own surfaces where they lie (their
// texture, their alignment), the cuts in the door's main texture at the world's alignment; its skin an atlas of those
// patches (the textures' own texels, wrapped). Its origin is its centroid (door model space), so Box3D turns it about
// its middle and its prop hull (the convex hull of its vertices) is its shape.
#pragma once

#include <glm/vec3.hpp>
#include "q_types.h"
#include "q_defs.h"
#include "Zancle/Base/IntTypes.hpp"

struct texture_s;

namespace qvr::geomoddoors::frac
{

inline constexpr const char* prefix   = "progs/vr_doorbit.mdl#";
inline constexpr int         maxDepth = 4;  // breaks a piece's name can hold
inline constexpr int         maxCount = 12; // pieces one break makes at most

// What a piece's name says: the door's submodel (*sub), the seed, and per break (depth of them) its index and count.
struct Recipe
{
    int     sub{0};
    za::U32 seed{0};
    int     depth{0}; // 0: the whole door
    int     index[maxDepth]{};
    int     count[maxDepth]{};
};

// The seed of submodel `sub` in map `map` (its name hashed with the number).
[[nodiscard]] za::U32 seedFor(const char* map, int sub);
// The name of piece `r` (MAX_QPATH); false if it does not fit.
bool name(const Recipe& r, char (&out)[MAX_QPATH]);
// A piece's name read back; false: not one.
bool parse(const char* name, Recipe& out);
// Recipe `r` with one more break: piece `i` of `n`.
[[nodiscard]] Recipe child(const Recipe& r, int i, int n);

// A piece's measures, door model space: its centroid (its model's origin), its volume (cubic units), its bounds, and
// its size (the cube root of its volume). False: the door model is not loaded or the piece is empty.
struct Info
{
    glm::vec3 centroid{0.f};
    float     volume{0.f};
    glm::vec3 lo{0.f}, hi{0.f};
    float     size{0.f};
    char      texture[16]{}; // its main texture (the door's biggest face's)
};
bool info(const Recipe& r, Info& out);

// The pieces of `parent` broken in `n` (2..maxCount) at once: each one's measures (out[i], ok[i]: made), the parent's
// region and sites worked out once; their regions kept for their models, made next (derivedFile: the same frame's
// breaks cost one region each). How many were made.
int children(const Recipe& parent, int n, Info* out, bool* ok);
// The main texture of door *sub (its biggest face's); false: none.
bool mainTextureOf(int sub, char (&out)[16]);

// The n count a break makes, from the seed and the path so far (between lo and hi, both clamped to 2..maxCount).
[[nodiscard]] int countFor(const Recipe& parent, int lo, int hi);

// Mod_LoadModel (VR_DerivedModelFile): a piece's model file made from its name; null if it is not one or is empty.
using Palette = bool(const texture_s*, za::U8*);
[[nodiscard]] byte* derivedFile(const char* name, unsigned int* path_id, Palette& palette);
// Whether `name` is a piece's model (made in memory: no file of it or of its skin anywhere).
[[nodiscard]] bool isModel(const char* name);

} // namespace qvr::geomoddoors::frac
