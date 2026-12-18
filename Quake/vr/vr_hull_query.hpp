#pragma once
// Collision data shared by the authoritative world and its replica. The builder,
// movement rules, background jobs and cache management stay in vr_hull.cpp.
#include "vr_hull.hpp"
#include "vr_mem.hpp"
#include <glm/mat3x3.hpp>
#include "Zancle/Math/Abs.hpp"

namespace qvr::hull::detail
{
// A brush's face, outward: inside is dot(normal, p) < dist + grows * the box's reach along normal. A face of hull 0's
// brushes grows with the box (grows 1); a recovered clip brush's face (see recoverClips) is already grown by Quake's
// 32 box and shrinks back with a narrower one if it faces the open (grows 1, dist less Quake's box), else stays but for
// its height (growsZ -1, dist plus Quake's box's: a shorter box's floor under it rises toward it as much; recoverClips).
struct Plane
{
    glm::vec3 normal;
    float     dist;
    float     grows;
    float     growsZ = 0.f; // ... plus growsZ * the box's reach along normal's z alone
};

struct Brush
{
    za::U32   first;
    za::U32   count;
    glm::vec3 mins, maxs; // hull 0's: its bounds; a clip brush's: the bounds of the box centres it holds (32 box)
    bool      clip;
};

// A brush model's brushes: one of the world's submodels (its doors, lifts, func_walls), or an external .bsp's model
// (maps/b_*.bsp, vrfiringrange's panels and tables), whose hull 0 has its own nodes: its leaves' entries in leafBrush
// start at `base`.
struct SubModel
{
    const mclipnode_t* clipnodes; // its hull 0's
    int                head;      // its head node in them
    za::U32            base;      // its hull 0's leaves in leafBrush: [base + node * 2 + side]
    za::U32            firstBrush, numBrushes;
    // Its hole blockers (vr_hull_holes.cpp: gaps Quake's 32 box never fit, closed for a narrower box): brushes
    // [firstHole, firstHole + numHoles), compiled into its trees after its own; the last crossHoles of the world's are
    // gaps between the world and a brush model (a lift's travel, a func_wall) or two brush models (a door's: the last
    // crossHoles of the door's own, moving with it); the standHoles before
    // them are the world's over a fall (seen from above, the wide band: Quake's box standing can't reach them).
    za::U32 firstHole = 0, numHoles = 0, crossHoles = 0, standHoles = 0;
};

// The server map's solid space as brushes: pointers into the hunk (the world's hull 0), released at every map change.
struct Brushes
{
    const mclipnode_t* clipnodes = nullptr; // the hull 0 they were built from (the world's and its brush models')
    za::Vector<Plane>  planes;
    za::Vector<Brush>  brushes;
    za::Vector<int>    leafBrush;  // [base + node * 2 + side]: the brush of that child when it is a solid leaf, else -1
    za::Vector<SubModel> subs;     // the world's submodels (0: the world), then external models as they are met
    za::Vector<int>      modelSub; // [modelindex]: its entry in subs; -1 none (not a brush model), -2 not looked up
    za::Vector<int>      clips;    // the world's recovered clip brushes
    za::Vector<int>      leafClipStart; // [node * 2 + side]: where the clip brushes whose box centres reach into that
    za::Vector<int> leafClipList; // leaf of the world's hull 0 (empty or solid) start in leafClipList (and end: +1)
    mutable za::Vector<za::SizeT> clipStamp; // a clip brush's last test (one per sweep: it is in many leaves)
    mutable za::SizeT             stamp = 0;
    za::Vector<int> hull1Clip; // [hull 1 node * 2 + side]: a solid leaf's clip brush, -1 not one, -2 not looked at
    double          ms          = 0.0; // the build's time
    double          clipMs      = 0.0; // of which the clip brushes'
    int             bevels      = 0;   // planes added as Quake 2's bevels (axial, edge)
    int             dropped     = 0;   // solid leaves with no volume left (slivers under the build's epsilon)
    int             hull1Leaves = 0;   // the world's hull 1 solid leaves looked at for clip brushes
    int             holePairs   = 0;   // brush pairs looked at for holes (addHoles), and its time
    za::Vector<glm::vec3> holeDropped; // the world's gap boxes left out as Quake's box reaches them: lo, hi pairs
    double                holeMs   = 0.0;
    int                   numnodes = 0;
    za::U64               key = 0; // the world's content (keyOf): what they are kept under for the same map's next load
    // The world's own (build): external models' brushes, planes and leaves follow (subOf), let go when kept.
    za::SizeT worldSubs = 0, worldPlanes = 0, worldBrushes = 0, worldLeafBrush = 0;
    int       worldBevels = 0, worldDropped = 0;
    auto      members()
    {
        return qvr::mem::list(clipnodes,
                              planes,
                              brushes,
                              leafBrush,
                              subs,
                              modelSub,
                              clips,
                              leafClipStart,
                              leafClipList,
                              clipStamp,
                              stamp,
                              hull1Clip,
                              ms,
                              clipMs,
                              bevels,
                              dropped,
                              hull1Leaves,
                              holePairs,
                              holeDropped,
                              holeMs,
                              numnodes,
                              key,
                              worldSubs,
                              worldPlanes,
                              worldBrushes,
                              worldLeafBrush,
                              worldBevels,
                              worldDropped);
    }
};

extern mem::Cache<Brushes> built;

struct Result
{
    trace_t trace;
    int     brushTests;
    int     carvedVisits = 0; // the world carved: its carved brushes met (a leaf each), and their pieces clipped
    int     pieceClips   = 0;
};

inline za::SizeT heldBytes(const Brushes& b)
{
    return mem::heldBytes(b.planes) + mem::heldBytes(b.brushes) + mem::heldBytes(b.leafBrush) + mem::heldBytes(b.subs) +
           mem::heldBytes(b.modelSub) + mem::heldBytes(b.clips) + mem::heldBytes(b.leafClipStart) +
           mem::heldBytes(b.leafClipList) + mem::heldBytes(b.clipStamp) + mem::heldBytes(b.hull1Clip) +
           mem::heldBytes(b.holeDropped);
}

// ---------------------------------------------------------------------------------------------------------------
// The world carved (Path 3: vr_geomod.cpp; docs/vr-port/DEFORMATION.md, "Path 3"). The world's own solid leaves'
// brushes (sub 0's) are what a carve promotes to runtime brushes; inside the promoted boxes the world is then each
// promoted brush less the boxes: its pieces, made as the build makes a leaf's (emitBrush: Quake 2's bevels), met in
// the brush's place by the sweep (carvedTrace, its zero-length test included) and by the contents (carvedContents).
// Everything else keeps meeting the world as it was compiled.
//
// A carved brush's pieces by place (carvedidx): a tree of boxes over the pieces' bounds (a little wider:
// makePieceTrees), halved at the middle piece along its longest side down to leaves of a few pieces. A point's or a
// box's test walks the pieces of the leaves that hold it alone, a sweep those of the leaves its bounds meet in the
// pieces' own order: the answers of walking them all (CarvedAsks::walkAll), bit for bit (vr_hull_carved check). A pool
// floor blasted a hundred times is one brush of over a thousand pieces, most of them long slabs.
struct PieceNode
{
    glm::vec3 lo{0.f}, hi{0.f}; // its pieces' reach
    za::U32   first = 0;        // a leaf: its pieces in Carved::treePieces; else its two nodes in treeNodes (and + 1)
    za::U32   count = 0;        // a leaf's pieces; 0: not a leaf
};
// A test aid's flag or count (vr_hull_carved): read and written by any thread that asks; a plain value to the cache
// (let go at a map change with the rest).
template <class T>
struct AskCell
{
    T               v{};
    [[nodiscard]] T loadRelaxed() const noexcept
    {
        return __atomic_load_n(&v, __ATOMIC_RELAXED);
    }
    void storeRelaxed(const T x) noexcept
    {
        __atomic_store_n(&v, x, __ATOMIC_RELAXED);
    }
    void fetchAddRelaxed(const T x) noexcept
    {
        (void)__atomic_fetch_add(&v, x, __ATOMIC_RELAXED);
    }
};
// Test aids (vr_hull_carved): every piece of a carved brush walked, as before the trees (the self-check's and the
// timings' other side); the game's own asks of the carved world counted and timed while `on`. oldSweep: the game's
// sweeps as before carvedtrace (each leaf of a carved brush met again: its pieces in the sweep's bounds, every one;
// the timings' other side); verify: each of the game's carved sweeps asked both ways and the answers compared.
struct CarvedAsks
{
    AskCell<bool>    walkAll, on, oldSweep, verify;
    AskCell<za::U64> contents, contentsNs, traces, traceNs;
    AskCell<za::U64> visits, pieceClips;   // (with on) the sweeps' meetings with a carved brush, its pieces clipped
    AskCell<za::U64> verified, mismatches; // (with verify) sweeps asked both ways, and those whose answers differ
};
struct Carved
{
    const mclipnode_t*    clipnodes = nullptr; // the brushes' world (its hull 0): the state is another's if they differ
    za::U32               firstBrush = 0, numBrushes = 0; // the carve's brushes in Brushes::brushes: sub 0's, then the
    za::U32               worldCount = 0;                 // map's submodels' (geomodents); the world's own: the first
    za::Vector<int>       contents;                       // [world brush]: its leaf's contents (solid or sky)
    Brushes               pieces;     // the carved brushes' pieces: their planes and brushes (emitBrush's)
    za::Vector<int>       pieceFirst; // [world brush]: its first piece in pieces.brushes; -1: not carved
    za::Vector<int>       pieceCount; // ... and how many (0: wholly inside the boxes)
    za::Vector<int>       pieceTree;  // [world brush]: its tree's root in treeNodes; -1 (or past the end): few pieces
    za::Vector<PieceNode> treeNodes;
    za::Vector<za::U32>   treePieces;   // the leaves' pieces, counted from the brush's first
    double                treeMs = 0.0; // the trees' build (the carve's job)
    CarvedAsks            asks;
    za::Vector<glm::vec3> boxes;                       // lo, hi pairs, near ones together (placeBoxes)
    za::Vector<glm::vec3> blocks;                      // lo, hi round each boxBlock of them in turn (carvedReach)
    glm::vec3             allLo{1e30f}, allHi{-1e30f}; // union of all carved boxes (O(1) reject)
    auto                  members()
    {
        return qvr::mem::list(clipnodes,
                              firstBrush,
                              numBrushes,
                              worldCount,
                              contents,
                              pieces,
                              pieceFirst,
                              pieceCount,
                              pieceTree,
                              treeNodes,
                              treePieces,
                              treeMs,
                              asks,
                              boxes,
                              blocks,
                              allLo,
                              allHi);
    }
};
extern mem::Cache<Carved> carved;
// The trees of these pieces (first, count: each brush's): brushes of fewer than pieceTreeFewest pieces get none.
inline constexpr int pieceTreeFewest = 16;
void                 makePieceTrees(const Brushes&         pieces,
                                    const za::Vector<int>& first,
                                    const za::Vector<int>& count,
                                    za::Vector<int>&       pieceTree,
                                    za::Vector<PieceNode>& treeNodes,
                                    za::Vector<za::U32>&   treePieces);
// The carved boxes for carvedReach: in the order of a curve through the map's cells, so that those near each other are
// in one block, and each block's bounds (a map holds up to geomod::maxBoxes, and every world trace asks).
inline constexpr za::SizeT boxBlock    = 16;
inline constexpr double    distEpsilon = 0.03125; // Quake's DIST_EPSILON: how far a move stops short of a surface
inline double              support(const Plane& p, const glm::dvec3& ext)
{
    return p.grows * (za::abs(p.normal.x * ext.x) + za::abs(p.normal.y * ext.y) + za::abs(p.normal.z * ext.z)) +
           p.growsZ * za::abs(p.normal.z * ext.z);
}

bool boxInSolid(const Brushes&    b,
                const hull_t&     hull,
                int               head,
                const glm::dvec3& p,
                const glm::dvec3& ext,
                bool              clips = true,
                za::SizeT         base  = 0,
                const Carved*     over  = nullptr);
// A box turned about its middle (a body carried through a gate turned by an angle that isn't a right angle): its axes
// in the world (columns) and its half size along them. A sweep then takes mins..maxs as the box's bound, for finding
// what is near, and meets what is near with the box itself.
struct BoxTurn
{
    glm::dmat3 axes;
    glm::dvec3 half;
};
Result boxTrace(const Brushes&   b,
                const hull_t&    hull0,
                int              head,
                const glm::vec3& start,
                const glm::vec3& mins,
                const glm::vec3& maxs,
                const glm::vec3& end,
                za::SizeT        base      = 0,
                const float*     halfspace = nullptr,
                const BoxTurn*   turn      = nullptr,
                const Carved*    over      = nullptr, // the world carved: its carved brushes met as their pieces
                bool             clips     = true,    // false: the recovered clip brushes left out (a point's trace)
                bool             oldSweep  = false); // over's pieces met as before carvedtrace (its check's other side)
// Two traces' answers the same bit for bit: fraction, end, plane, the solid and open flags (vr_hull_carved's checks).
bool sameTrace(const trace_t& a, const trace_t& b);
bool boxInBrush(const Brushes& b, const Brush& br, const glm::dvec3& p, const glm::dvec3& ext);
void clipEntityBox(const Brush&     br,
                   const Plane*     box,
                   const glm::vec3& from,
                   const glm::vec3& to,
                   const glm::vec3& lo,
                   const glm::vec3& hi,
                   const float*     plane,
                   const BoxTurn*   turn,
                   trace_t&         tr);
int  leafAt(const Brushes& b, const glm::dvec3& p, int& contents);
} // namespace qvr::hull::detail
