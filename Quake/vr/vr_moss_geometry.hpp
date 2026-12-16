// Deterministic hanging vegetation. A client builds a chunk, a server visits a bounded region.
#pragma once
#include "vr_moss_catalog.hpp"
#include "Zancle/Container/Vector.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <limits.h>
struct qmodel_s;
struct msurface_s;
namespace qvr::ambmoss
{
constexpr float CHUNK            = 256.f;  // units a chunk across (the grass's)
constexpr float MIN_DOWN         = -0.35f; // a face looking down at least this much (its outward normal's z at most)
constexpr float LEVEL_DENSITY[3] = {0.5f, 1.f, 1.6f};
constexpr float LEVEL_LENGTH[3]  = {0.75f, 1.f, 1.25f};
struct Face
{
    int                   surf{0};
    int                   kind{-1}; // state.kinds
    glm::vec3             n{0.f};
    float                 dist{0.f};
    float                 wind{1.f}; // (the polygon's winding about n: +1 or -1)
    za::U32               seed{0};
    float                 area{0.f};
    glm::vec2             lo{0.f}, hi{0.f};
    za::Vector<glm::vec3> poly;
    za::Vector<float>     lip; // per edge: 0 not a lip, else its weight (1 open air past it, 0.5 a wall)
};

struct ChunkKey
{
    za::I32 cx{0};
    za::I32 cy{0};
    bool    operator==(const ChunkKey&) const = default;
};
// What a build grows (read once a build).
struct Shape
{
    int   level{-1};
    float density{0.f}, length{0.f}, spacing{0.f}, edge{0.f}, inner{0.f}, roots{0.f}, width{0.f}, green{0.f};
    int   chunkMax{0};
    int   marksGen{0};
    bool  operator==(const Shape&) const = default;
};

// A part of face fi's strands in chunk `key` (jobpool2): its lip edges [eFrom, eTo), then its clumps across it
// [jFrom, jTo), appended to `out` until it holds `room`. A strand's place and look come from the face's seeds and its
// edge, step or clump index alone, never from what was grown before it: the face's parts' lists joined in order are
// the face grown whole, and a list cut at `room` is the first `room` of those.
struct FacePart
{
    za::SizeT eFrom{0}, eTo{~za::SizeT{0}};
    int       jFrom{0}, jTo{INT_MAX};
};

struct Strand
{
    glm::vec3 root;
    float     length;
    za::U32   seed;
};
struct Clump
{
    glm::vec3 centre;
    bool      isRoot;
    int       count;
    Strand    strands[8];
};
struct Growth
{
    const qmodel_s*    world;
    const Face&        face;
    const TextureKind& kind;
    const Shape&       shape;
};
using Visit = bool (*)(void*, const Clump&);
void               grow(const Growth&, ChunkKey, const FacePart&, const glm::vec3* probe, void* context, Visit);
[[nodiscard]] bool insidePoly(const Face&, const glm::vec3&, float margin);
[[nodiscard]] int  contentsAt(const glm::vec3&, const qmodel_s*);
[[nodiscard]] int  acrossCount(const Face&, float, float, float);
bool seedFace(Face&, const qmodel_s*, const msurface_s*, const texture_s*, int, glm::vec3, za::U32, za::U32&);
[[nodiscard]] inline float unit(const za::U32 h)
{
    return static_cast<float>(h & 0xffffffu) * (1.f / 16777216.f);
}

} // namespace qvr::ambmoss
