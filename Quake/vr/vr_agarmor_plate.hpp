#pragma once
#include "vr_agarmor_internal.hpp"
#include <glm/common.hpp>
#include <glm/fwd.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::agarmor::detail
{
// An entity's armour in a word (the server's, the client's): its type (bits 45-46), its worn pieces' wear (bits 30-44
// at a third of their pool or under, 15-29 at two thirds or under; P2's damage marks), its pieces (0-14: the ten slots
// and a beast's own parts, NumMaskBits).
constexpr unsigned           wearShift   = NumMaskBits;
constexpr unsigned           typeShift   = 3 * NumMaskBits;
constexpr za::U64            allWearBits = (za::U64{1} << (2 * NumMaskBits)) - 1u;
[[nodiscard]] inline za::U64 packState(int type, int pieces, int wear)
{
    pieces &= allMaskBits;
    wear &= pieces | pieces << NumMaskBits;
    return type > 0 && pieces
               ? static_cast<za::U64>(type) << typeShift |
                     static_cast<za::U64>(static_cast<za::U32>(wear)) << wearShift | static_cast<za::U64>(pieces)
               : 0u;
}
[[nodiscard]] inline int stateType(za::U64 s)
{
    return static_cast<int>(s >> typeShift);
}
[[nodiscard]] inline int statePieces(za::U64 s)
{
    return static_cast<int>(s & static_cast<za::U64>(allMaskBits));
}
[[nodiscard]] inline int stateWear(za::U64 s)
{
    return static_cast<int>((s >> wearShift) & allWearBits);
}

// ---- A piece as a model of its own (the broken plate's debris) ----
// The piece's rigid frame: three body vertices under it (the nearest its middle, the farthest from that, the farthest
// from their line), its middle; rest -> as drawn.
struct PlateFrame
{
    int       anchor[3]{-1, -1, -1}; // .mdl vertices
    int       bone{-1};              // the bone they weigh on
    glm::vec3 mid{0.f};
    glm::mat3 rest{1.f};
    bool      ok{false};
};

struct SplitInfo
{
    int runs{0}, big{0},
        biggest{0}; // its plates (runs of vertices joined), those torn along their triangles, the most vertices in one
};

[[nodiscard]] bool splitHalf(
    const Shell&     s,
    int              piece,
    int              axis,
    int              half,
    za::Vector<int>& out,
    glm::vec3&       mid,
    glm::vec3*       cutNormal = nullptr,
    SplitInfo*       stats     = nullptr);
// A limb piece's bone (its region: the triangles weighing mostly on it), by piece.
inline constexpr const char* limbBone[NumPieces] =
    {nullptr, nullptr, "upperarm_l", "upperarm_r", "forearm_l", "forearm_r", "thigh_l", "thigh_r", "shin_l", "shin_r"};
// The weight a region's vertices weigh past: half, or for a bone no vertex weighs half on (the armed knight's right
// upper arm, 0.38 at most: his rest pose's raised sword arm shared with his chest and forearm) 0.8 of its most, so its
// plate covers where it weighs most rather than nothing.
[[nodiscard]] inline float regionCut(const za::Vector<W>& w, za::U32 bones)
{
    float most = 0.f;
    for (const W& x : w)
    {
        float region = 0.f;
        for (int i = 0; i < rig2::maxBones; i++)
        {
            region += ((bones >> static_cast<unsigned>(i)) & 1u) ? x.w[i] : 0.f;
        }
        most = za::max(most, region);
    }
    return most >= 0.55f ? 0.5f : 0.8f * most;
}

int          splitRoot(za::Vector<int>& parent, int i);
glm::vec3    splitPrincipal(const glm::mat3& m, glm::vec3 x);
int          splitAxisOf(int);
glm::mat3    frameFrom(const glm::vec3&, const glm::vec3&, const glm::vec3&);
PlateFrame   plateFrameOf(const Shell&, int);
PlateFrame   frameOnBone(const Shell&, int, PlateFrame);
const Shell* serverShell(const char*);
float        wearerBackCut(const char*, int);
bool         knownWearer(const char*);
bool         giveHosted(int seat, int num, int type, int pieces);
struct StudioView
{
    int   ent{0};
    float alpha{1.f};
    int   pieces{0};
    bool  sleeve{false};
    int   part{-1};
    bool  alone{};
};

const StudioView& studioSelection();
bool              partFrameHosted(const StudioView&, glm::vec3&, glm::mat3&);
} // namespace qvr::agarmor::detail

namespace qvr::agarmor
{
[[nodiscard]] unsigned char* derivedFile(const char* name, unsigned int* path_id);
} // namespace qvr::agarmor
