#pragma once

// vr_hitmodel.hpp -- what vr_hitmodel.cpp (see vr_hitmodel.hpp) shares with its diagnostics, vr_hitmodel_diag.cpp.
// Internal: included by those two alone. What was the file's anonymous namespace and both use is namespace
// hitmodel::detail: its types and variables here (each variable one object: inline), its functions declared here
// and defined in the file that owns them.

#include "q_types.h"
#include "vr_geom.hpp"
#include "vr_hitmodel.hpp"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "progs.h"
#include "server.h"
#include "modelgen.h"
#include "gl_model.h"
#include "glquake.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

namespace qvr::hitmodel::detail
{

using geom::vec;

struct Stats
{
    long long clips{0};  // broad phase tests (the engine's)
    long long narrow{0}; // model tests
    long long hits{0};
    long long throughs{0}; // met the box, missed the model
    long long insides{0};  // started inside
    long long nodes{0};
    long long tris{0};
    long long refits{0}; // skinned bodies' hierarchies refit (an armed humanoid's: once a making of its mesh)
    double    ns{0.};    // the model tests' time
    long long builds{0};
    double    buildMs{0.};
    long long shapes{0}; // drawn shapes made (vr_hitmodel_drawn: shapeOf), drawn ones, and their time
    long long shapesDrawn{0};
    double    shapeNs{0.};
    long long boxSkips{0};    // (deepquest2) model tests a drawn shape's box answered (segment: shapeBoxMissed)
    long long boxChecked{0};  // ... tested the whole way too (vr_hitmodel_boxcheck 1)
    long long boxDiffered{0}; // ... whose whole test met the model (never, if the box is sound)
    // (hitbox9) drawn shapes' sure boxes (animsmooth::serverBox) made in their place, and their time; model tests they
    // answered with no vertices made; of those made anyway to check (vr_hitmodel_boxcheck 1): the vertices outside the
    // sure box and the tests whose whole test met the model (both never, if the box is sound)
    long long bounds{0};
    double    boundNs{0.};
    long long boundSkips{0};
    long long boundChecked{0};
    long long boundOutside{0};
    long long boundDiffered{0};
};
inline Stats stats;

struct Zone
{
    int       num{0};
    int       zone{0};
    glm::vec3 lo{0.f}, hi{0.f};
    float     radius{0.f};
};
inline za::Vector<Zone> zones;           // this server frame's (QC's VR_Decap_DebugFrame)
inline double           zonesTime{-1.0}; // its sv.qcvm.time

struct ZoneVertex
{
    glm::vec3 rest, drawn;
};
using ZonePolygon = za::Vector<ZoneVertex>;
struct ZoneSample
{
    int       num, region;
    glm::vec3 rest;
    int       part;
};
inline za::Vector<ZoneSample> zoneSamples;
inline bool zoneSampling = false; // painting positional damage's regions (animatedZones): their pieces are vr_hitzones_check's samples
inline int zonePart   = -1; // ... the triangle being painted's body part (cornersRegion; -1 none): its samples'
inline int zoneModels = 0, zoneFallbacks = 0;
inline za::Array<int, 5> zonePieces{};        // (body, head, extremities, legs; melee beheading's)
inline int               zoneDecapModels = 0; // models whose melee beheading zone is painted on as drawn
inline za::U32           zonePoseHash    = 0;

struct Node
{
    za::U32 first{0}; // a leaf's first triangle; an inner node's right child
    za::U32 count{0}; // a leaf's triangles; 0: an inner node (its left child is the next node)
    za::U32 skip{0};  // the node after its subtree
};

struct Bounds
{
    za::U8 lo[3], hi[3];
};

struct Mesh
{
    const void* hdr{nullptr}; // the model's data it was made from (a reloaded model is made again)
    bool        valid{false};
    int         numverts{0}, numposes{0};
    int         restPose{0};  // the standing frame's first pose (a frame named stand*, else frame 0)
    float       winding{1.f}; // -1: the triangles wind the other way round (their cross products point in)
    za::Vector<za::Array<za::U16, 3>> tris;
    za::Vector<Node>                  nodes;
    za::Vector<Bounds>                bounds; // numposes * nodes.size()
    double                            buildMs{0.};
};

inline ankerl::unordered_dense::map<za::String, za::UniquePtr<Mesh>> meshes; // by model name, kept from map to map (pointers kept)
inline za::Array<Mesh*, MAX_MODELS>           byIndex{};                     // this map's, by model index
inline za::Array<const qmodel_t*, MAX_MODELS> byIndexModel{};                // (what byIndex was found for)

[[nodiscard]] inline const trivertx_t* posesOf(const aliashdr_t* hdr)
{
    return reinterpret_cast<const trivertx_t*>(reinterpret_cast<const byte*>(hdr) + hdr->vertexes);
}

[[nodiscard]] inline glm::vec3 raw(const trivertx_t& v)
{
    return {v.v[0], v.v[1], v.v[2]};
}

[[nodiscard]] inline glm::vec3 anorm(const trivertx_t& v)
{
    const int i = v.lightnormalindex < NUMVERTEXNORMALS ? v.lightnormalindex : 0;
    return {r_avertexnormals[i][0], r_avertexnormals[i][1], r_avertexnormals[i][2]};
}

[[nodiscard]] inline const qmodel_t* modelOf(edict_t* ent)
{
    const int index = static_cast<int>(ent->v.modelindex);
    return index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
}

struct Drawn
{
    const Mesh*       mesh{nullptr};
    const aliashdr_t* hdr{nullptr};
    int               pose1{0}, pose2{0};
    float             blend{0.f};
    // The track's lerp before (its first pose, -1 none; its time) and this lerp's time: the spline's keys (shapeOf)
    int       pose0{-1};
    float     span0{0.f}, span1{0.1f};
    glm::vec3 origin{0.f}, angles{0.f};
    // Its vertices as stored (bytes) to the world: A * v + b; normals: R * (n / netScale).
    glm::mat3 A{1.f}, Ainv{1.f}, R{1.f};
    glm::vec3 b{0.f}, invNetScale{1.f};
    // Its model's own space (units, about its origin, unturned): local = L * v + l.
    glm::vec3 L{1.f}, l{0.f};
    // A ragdoll (vr_ragdoll.cpp), or an armed humanoid alive (drawnpose::armedMesh): its vertices and normals as drawn,
    // in the world (ragdollScratch); null otherwise.
    const glm::vec3* skinned{nullptr};
    const glm::vec3* skinnedN{nullptr};
    // Whose and which making of them (drawnpose::armedMesh's build; 0: a ragdoll's, made for this test): the triangle
    // hierarchy refit to them is kept by it (vr_hitmodel.cpp's skinBoundsOf).
    int     num{0};
    za::U32 build{0};
    // `skinned` is its lerp as the renderer draws it (vr_hitmodel_drawn: animsmooth::serverPoints, the spline and the
    // skeleton rebuild), not a ragdoll or an armed body: relerp lays another lerp on in its place.
    bool shaped{false};
    // (deepquest2) Set by the caller before drawnOf: a shape's normals (and so its hierarchy's refit) made only once
    // the segment meets its vertices' box (segment: shapeNormals); `skinnedN` null until then. The box: `shapeLo/Hi`.
    bool      deferNormals{false};
    glm::vec3 shapeLo{0.f}, shapeHi{0.f};
    // (hitbox9) Set by the caller before drawnOf (segment): a drawn shape not made yet may be left unmade, its sure box
    // (animsmooth::serverBox, in the world) in `shapeLo/Hi` and `shapePending` set; shapeMade makes it once needed.
    bool lazyShape{false};
    bool shapePending{false};
};

inline bool checkNoLerp = false; // (vr_hitmodel_check: the model at its frame and origin, for comparison)
// (deepquest2) vr_hitmodel_boxcheck: 0 a drawn shape's box missed skips its test, 1 tests it too and counts a
// differing answer, 2 never skips (the timing before); (hitbox9) the sure box missed skips making the shape at all (0),
// 1 makes it anyway and counts vertices outside the sure box, 3 only the shape's own box skips (the timing before P9)
inline int boxCheckMode = 0; // seat-shared: a debug switch for the server's hit tests

struct Verts
{
    const trivertx_t* v1;
    const trivertx_t* v2;
    float             blend;

    [[nodiscard]] glm::vec3 at(const Drawn& d, int vi, float grow) const
    {
        if (d.skinned)
        {
            return d.skinned[vi] + d.skinnedN[vi] * grow;
        }
        const trivertx_t& x = v1[vi];
        const trivertx_t& y = v2[vi];
        const glm::vec3   r = raw(x) + (raw(y) - raw(x)) * blend;
        glm::vec3         p = d.A * r + d.b;
        if (grow > 0.f)
        {
            const glm::vec3 n   = anorm(x) + (anorm(y) - anorm(x)) * blend;
            const glm::vec3 w   = d.R * (n * d.invNetScale);
            const float     len = glm::length(w);
            if (len > 1e-6f)
            {
                p += w * (grow / len);
            }
        }
        return p;
    }
};

[[nodiscard]] inline Verts vertsOf(const Drawn& d)
{
    const trivertx_t* poses = posesOf(d.hdr);
    return {poses + static_cast<za::SizeT>(d.pose1) * d.mesh->numverts,
            poses + static_cast<za::SizeT>(d.pose2) * d.mesh->numverts,
            d.blend};
}

const Mesh* meshOf(int index, const qmodel_t* model, const aliashdr_t*& hdr);
// `asDrawn` false: an armed humanoid's animation frame, not its body as drawn (drawnpose::armedMesh; vertexPoint's), nor
// the drawn shape. `shape` false: the frames' lerp of the stored bytes, not the drawn shape (shapeOf; a lerp laid on next).
bool drawnOf(edict_t* ent, Drawn& d, bool asDrawn = true, bool shape = true);
// d (drawnOf's) with the client's drawn lerp laid on in place of its own (poses, blend, place, turn; a skinned body
// kept, the drawn shape dropped: the frames' lerp of the bytes): false for poses past its model's.
bool relerp(Drawn& d, const DrawnLerp& lerp);
// The body part (a VR_REGION_*) of the triangle with `model`'s .mdl vertices a, b, c: its rig's bones'
// (ragdoll::triangleRegion); VR_REGION_NONE with no rig that fits (`numverts`) or no part it holds most of.
[[nodiscard]] int cornersRegion(const qmodel_t* model, int numverts, int a, int b, int c);

struct Track
{
    const qmodel_t* model{nullptr};
    double          seen{-1.};
    int             pose{0}, prevPose{0};
    double          poseStart{0.};
    float           poseDur{0.1f};
    int       pose0{-1}; // the lerp before this one's first pose and its time (R_AnimHistoryPush's rule; -1 / 0 none)
    float     span0{0.f};
    bool      step{false};
    glm::vec3 origin{0.f}, prevOrigin{0.f}, angles{0.f}, prevAngles{0.f};
    double    moveStart{0.};
    float     moveDur{0.1f};
};
inline za::Vector<Track> tracks;
// The time the models are posed at: the game's, or (>= 0) a lag-compensated shot's (vr_lagcomp.cpp: his client's).
inline double               poseTimeOverride{-1.0};
[[nodiscard]] inline double poseNow()
{
    return poseTimeOverride >= 0.0 ? poseTimeOverride : qcvm->time;
}
// serverFrame's edicts: those with a track's model left on (ascending; every other's is nullptr), and the ones it
// visits (those and the monsters now: the edict index's; edictindex::flaggedOrKept).
inline za::Vector<int> trackNums, trackScan;

} // namespace qvr::hitmodel::detail
