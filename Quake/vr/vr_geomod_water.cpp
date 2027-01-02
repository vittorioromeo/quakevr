#include "vr_replicated_map.hpp"
#include <glm/vec2.hpp>
// vr_geomod_water.cpp -- the carved world's floods; see vr_geomod_water.hpp.

#include "vr_map_authority.h"
#include "vr_geomod_water_internal.hpp"
#include "q_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vector_relational.hpp>
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "edict.h"
#include "world.h"

#include "gl_model.h"
#include "host.h"
#include "strl_fn.h"
#include "sys.h"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_brushes.hpp"
#include "vr_brushes_internal.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_ladders.hpp"
#include "vr_mem.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_common.hpp"
#include "vr_worldcells.hpp"
#include "vr_geomod_water.hpp"

namespace qvr::geomodwater
{
namespace
{

using brushes::detail::Winding;

constexpr double cell    = 8.0; // the grid's cell (units)
constexpr double quarter = 2.0; // a cell's eight quarters' middles: this far from its own, each way (slivers)

constexpr int    maxCells     = 96000; // the most cells flooded (carved + air rooms)
constexpr int    maxAirCells  = 48000; // per-breach cap when flooding into compiled air (CONTENTS_EMPTY)
constexpr int    maxPoolCells = 32768; // max compiled BSP liquid cells promoted to finite-volume draining
constexpr double minFilm    = 0.25; // (fluidprop) a finite flood's thinnest film (of a cell): less water makes a puddle
constexpr double below      = 0.05; // the surface's outline taken this far under it
constexpr double jobWaitMax = 0.25; // a working out no worker took this long (seconds) is run on the main thread

struct Cell
{
    za::U16 source = 0;
    za::U16 rise   = 0;
    // (geomodwater3) A lid: a carved cell over the liquid's top that is its surface (a floor whose underside was the
    // liquid's top, opened from above): nothing in it the liquid's (over the surface), only the surface drawn there.
    bool lid = false;
    // Flooded cell in compiled air (CONTENTS_EMPTY) rather than a carved solid box: meshed via 2D greedy quads.
    bool  air       = false;
    bool  fromPool  = false;
    float origLevel = 0.0f;
    int   was       = -1; // (astrawater) this cell's place in the flood before (apply's only; -1: not in it)
};

// A world piece (a promoted brush's part, vr_geomod.cpp) as the cells' test meets it.
struct Piece
{
    glm::dvec3             lo{0.0}, hi{0.0};
    za::Vector<glm::dvec4> planes;         // outward normal, distance
    bool                   bounded = true; // (a world piece's: lo, hi worked out on the pool, bucketAll)
};
struct PieceBounds
{
    za::U32              rev = 0;
    bool                 ok  = false;
    za::UniquePtr<Piece> piece; // (its address kept: a job's lists point at it)
};

// Convex volumes bucketed on a 64-unit grid for the cells' tests (world pieces, promoted brushes, boxes).
struct Pieces
{
    za::Vector<Piece*>                                     all; // (the state's, kept while a job runs; or `own`)
    za::Vector<Piece>                                      own;
    ankerl::unordered_dense::map<za::U64, za::Vector<int>> grid;
    za::Vector<int>                                        big; // (too big to bucket: met everywhere)
    // At a face: join neighbouring brushes or pieces (seamSlack), exclude the boundary of a box (-boxFace).
    double slack = 0.0;
};

// (geomodwaterfix) A cell's middle exactly on a seam between two world pieces (a protected wall's core and its
// surface layer meet on a 45-degree face through the cells' middles) was in neither -- open, flooded -- or in one,
// as the planes' last bits fell (a saved game's pieces, read back from their text, flooded another way). Within this
// of a face a point is on it: on two pieces' faces closed, on one's alone open, either way whatever the last bits.
constexpr double seamSlack = 0.01;
constexpr double boxFace   = 0.01; // (geoflood) a point this near a box's face or beyond is outside it (listsOf)

constexpr double bucket = 64.0;

// A flood's lip: where its carved space met the map's own air below the liquid's surface (the level held there).
struct Spill
{
    za::U16    source = 0;
    glm::dvec3 at{0.0}, dir{0.0};
    glm::ivec3 breach{0};   // the carved cell its liquid was met at
    double     level = 0.0; // (floodsync) where that liquid stands once it has run out (the end of solve)
};

// A working out on the job pool: the carved world's state it reads, taken on the main thread (gather), and what it
// found from those alone (solve), applied on the main thread when done: the same lists, the same floods, whenever it
// runs. The compiled world's BSP (its leaves, textures) is read there too: a map's, unchanged until it goes (and a map
// change waits for the job: reset).
struct Injection
{
    glm::ivec3 seed{0};
    int        contents = CONTENTS_WATER;
    int        volume   = 0;
    int        poured = 0; // (pourfalls) of it, what came since the floods last applied: its stream shows for that only
};

struct Job
{
    const qmodel_t*        world        = nullptr;
    unsigned               version      = 0;
    za::U32                serial       = 0;
    za::U32                injectSerial = 0;
    int                    boxCount     = 0;
    za::Vector<glm::dvec3> boxes;
    za::Vector<glm::dvec3> wetBounds; // found: the boxes a liquid of the map meets, a cell's reach round them (lo, hi)
    za::Vector<Injection>  injections;
    Pieces                 boxp, pieces, promo; // the boxes; the world pieces; the promoted brushes (their faces)
    za::Vector<Source>     sources;             // state's at the gather, and those found (state's indices kept)
    // (astrawater) The flood before (the state's own: only apply and reset change it, and both wait for the job), null:
    // another world's. Looked up here: with 37,000 cells those lookups were most of the main thread's time a carve.
    const ankerl::unordered_dense::map<za::U64, Cell>* oldCells    = nullptr;
    const ankerl::unordered_dense::set<za::U64>*       oldPromoted = nullptr;
    // Found:
    ankerl::unordered_dense::map<za::U64, Cell> cells; // (their rise: assigned when applied)
    ankerl::unordered_dense::set<za::U64>       promotedPool;
    glm::dvec3                                  promoLo{1e30}, promoHi{-1e30};
    za::Vector<ObsidianBox>                     obsidianBoxes;
    za::Vector<Cascade>                         cascades;
    za::Vector<glm::ivec3> newlyDry; // (fluidprop) the promoted pools' cells dry now, liquid before (for the cascades)
    za::Vector<Flow>       flows;    // (fluidflow) the openings' flows (their rises: applied)
    za::Vector<DrainSheet> drainSheets;
    za::Vector<int>        consumedInject; // cells solidified into obsidian per j.injections index
    za::Vector<za::U64>    breach;
    za::Vector<Spill>      spills;
    za::Vector<Surface>    surfaces;
    glm::dvec3             lo{1e30}, hi{-1e30};
    int                    floods = 0;
    za::U32                hash   = 0;
    double                 ms     = 0.0;
    // (questbugs) What it met, for `vr_geomod_water why`: the boxes a liquid meets, their compiled solid cells next to
    // a liquid, those of them carved open, those over the liquid's level, the breaches; the promoted brushes and those
    // whose planes were found.
    int        wetBoxes = 0, nextTo = 0, open = 0, over = 0, breaches = 0, promoted = 0, promoFound = 0;
    bool       trace = false; // (fluidprop, `vr_geomod_water trace`) the basins' working out said when applied
    za::String notes;
    int        react[9]{}; // (fluidreact) Stats::react
    char       reactWhy[512]{};
};

struct State : Scene
{
    const qmodel_t*        world              = nullptr;
    unsigned               version            = 0;
    za::U32                serial             = 0;
    za::U32                injectSerial       = 0;
    za::U32                solvedInjectSerial = 0;
    int                    boxes              = 0;
    za::Vector<glm::dvec3> solvedBoxes;        // boxes accounted for by the current flood state
    za::Vector<glm::dvec3> wetBounds;          // ... those a liquid of the map meets (Job::wetBounds)
    za::U64                floodBrushHash = 0; // floodBrushHash() as the floods were applied
    // (floodsync) Whether the brushes changed while the floods were worked out: the hash, taken as they are applied,
    // has brushes in it those floods never met (worked out again then, whatever it says).
    bool                                           brushesMoved = false;
    za::Vector<Injection>                          injections;
    za::Vector<SavedInjection>                     pendingSavedInjections;
    bool                                           hasPendingSavedInjections = false;
    ankerl::unordered_dense::map<za::U64, Cell>    cells;
    ankerl::unordered_dense::set<za::U64>          promotedPool;
    glm::dvec3                                     promoLo{1e30}, promoHi{-1e30};
    glm::dvec3                                     lo{0.0}, hi{0.0}; // the flooded cells' bounds
    ankerl::unordered_dense::map<int, PieceBounds> pieceBounds; // a world piece's bounds by its id (its revision's)
    bool                                           settle = false;
    Stats                                          st;
    ankerl::unordered_dense::map<int, za::UniquePtr<Piece>> promo; // a promoted brush's planes and bounds (by its index)
    za::UniquePtr<Job> job;                                        // the working out on the pool (null: none)
    jobs::Future<void> done;
    double             gatherMs = 0.0;
    double             postedAt = 0.0; // when the job was posted (Sys_DoubleTime)
    // (geomodwater2) the wave mesh's view of the surfaces (meshFaces): changed with them; the rises numbered anew
    za::U32 meshGen = 0, meshEpoch = 0;
    bool    trace = false; // (fluidprop) `vr_geomod_water trace`: each working out's basins said
};
void                             reset();
mem::ReplicatedMap<State, reset> state{"geomodwater", "geomodwater replica"};

void reset()
{
    if (state.done.valid())
    {
        state.done.get(); // (its world going: waited for, dropped)
    }
    state.job.reset();
    state.promo.clear();
    state.spills.clear();
    if (state.releaseModels)
        state.releaseModels();
    state.releaseModels = nullptr;
    state.modelCount    = 0;
    state.cells.clear();
    state.promotedPool.clear();
    state.promoLo = glm::dvec3{1e30};
    state.promoHi = glm::dvec3{-1e30};
    state.injections.clear();
    state.pendingObsidian.clear();
    state.cascades.clear();
    state.flows.clear();
    state.fxMade = state.fxThisSecond = state.fxMostSecond = state.flowsShown = 0;
    state.drainSheets.clear();
    state.injectSerial       = 0;
    state.solvedInjectSerial = 0;
    state.solvedBoxes.clear();
    state.wetBounds.clear();
    state.floodBrushHash = 0;
    state.brushesMoved   = false;
    state.sources.clear();
    state.rises.clear();
    state.surfaces.clear();
    state.pieceBounds.clear();
    state.world        = nullptr;
    state.version      = 0;
    state.serial       = 0;
    state.boxes        = 0;
    state.st           = Stats{};
    state.obsidianMade = state.reactions = state.steamBursts = state.steamParticles = state.steamMaxFrame = 0;
    state.splashes                                                                                        = 0;
    state.meshGen++;
    state.meshEpoch++;
}


// ---------------------------------------------------------------------------------------------------------------------
// The world as compiled and as carved.

// (telecarve) A teleporter's volume to the floods: closed, as the sky is. Its brush is water in the BSP: a crater
// beside one drained it as a pool. Neither liquid nor air, so nothing flows out of it, into it or through it.
constexpr int teleporterClosed = CONTENTS_SKY;

[[nodiscard]] int compiledAt(const qmodel_t* world, const glm::dvec3& p)
{
    vec3_t         q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const mleaf_t* leaf = Mod_PointInLeaf(q, const_cast<qmodel_t*>(world));
    const int      kind = worldtrace::liquidKind(leaf->contents);
    return !kind ? leaf->contents : VR_TeleporterInLeaf(world, leaf, q) ? teleporterClosed : kind;
}

// (fluidreact) Whether two liquids react (water or slime with lava: obsidian sets where they meet).
[[nodiscard]] bool reacts(int a, int b)
{
    const auto cool = [](int k) { return k == CONTENTS_WATER || k == CONTENTS_SLIME; };
    return (a == CONTENTS_LAVA && cool(b)) || (b == CONTENTS_LAVA && cool(a));
}

// Whether a liquid leaf of the world meets lo..hi (its BSP walked over the box).
[[nodiscard]] bool liquidIn(const mnode_t* node, const glm::dvec3& lo, const glm::dvec3& hi)
{
    while (node->contents >= 0)
    {
        const mplane_t* p    = node->plane;
        double          dmin = 0.0, dmax = 0.0;
        for (int i = 0; i < 3; ++i)
        {
            const double n = p->normal[i];
            dmin += n * (n > 0.0 ? lo[i] : hi[i]);
            dmax += n * (n > 0.0 ? hi[i] : lo[i]);
        }
        if (dmin >= p->dist)
        {
            node = node->children[0];
        }
        else if (dmax < p->dist)
        {
            node = node->children[1];
        }
        else
        {
            if (liquidIn(node->children[0], lo, hi))
            {
                return true;
            }
            node = node->children[1];
        }
    }
    return worldtrace::isLiquid(node->contents) &&
           reinterpret_cast<const mleaf_t*>(node)->tele_liquid != QVR_LEAF_TELEPORTER;
}

[[nodiscard]] za::U64 keyOf(int x, int y, int z)
{
    return (static_cast<za::U64>(static_cast<za::U16>(x + 32768)) << 32) |
           (static_cast<za::U64>(static_cast<za::U16>(y + 32768)) << 16) |
           static_cast<za::U64>(static_cast<za::U16>(z + 32768));
}

[[nodiscard]] glm::ivec3 cellOf(const glm::dvec3& p)
{
    return glm::ivec3{static_cast<int>(za::floor(p.x / cell)),
                      static_cast<int>(za::floor(p.y / cell)),
                      static_cast<int>(za::floor(p.z / cell))};
}

[[nodiscard]] glm::dvec3 middleOf(const glm::ivec3& c)
{
    return (glm::dvec3{c} + 0.5) * cell;
}

void addPiece(Pieces& out, Piece* p)
{
    out.all.pushBack(p); // (bucketed later: bucketAll, on the pool for a job's)
}

// A piece's bounds from its planes (each face's polygon, as brushes::bounds's): none, met nowhere.
void boundPiece(Piece& p)
{
    glm::dvec3 a{1e30}, c{-1e30};
    for (za::SizeT i = 0; i < p.planes.size(); ++i)
    {
        Winding w = brushes::detail::baseWinding(glm::dvec3{p.planes[i]}, p.planes[i].w);
        for (za::SizeT k = 0; k < p.planes.size() && w.size() >= 3; ++k)
        {
            if (k != i)
            {
                brushes::detail::clipWinding(w, glm::dvec3{p.planes[k]}, p.planes[k].w);
            }
        }
        for (const glm::dvec3& q : w)
        {
            a = glm::min(a, q);
            c = glm::max(c, q);
        }
    }
    const bool ok = a.x <= c.x && c.x - a.x >= 1.0 && c.y - a.y >= 1.0 && c.z - a.z >= 1.0;
    p.lo          = ok ? a : glm::dvec3{1e30};
    p.hi          = ok ? c : glm::dvec3{-1e30};
    p.bounded     = true;
}

// Their grid made (once all are added; the world pieces' bounds first).
void bucketAll(Pieces& out)
{
    out.grid.clear();
    out.big.clear();
    for (Piece* const p : out.all)
    {
        if (!p->bounded)
        {
            boundPiece(*p);
        }
    }
    for (za::SizeT i = 0; i < out.all.size(); ++i)
    {
        const Piece&     p     = *out.all[i];
        const int        index = static_cast<int>(i);
        const glm::ivec3 a     = glm::ivec3{glm::floor((p.lo - out.slack) / bucket)};
        const glm::ivec3 z     = glm::ivec3{glm::floor((p.hi + out.slack) / bucket)};
        const glm::ivec3 n     = z - a + 1;
        if (static_cast<double>(n.x) * n.y * n.z > 4096.0)
        {
            out.big.pushBack(index);
            continue;
        }
        for (int x = a.x; x <= z.x; ++x)
        {
            for (int y = a.y; y <= z.y; ++y)
            {
                for (int w = a.z; w <= z.z; ++w)
                {
                    out.grid[keyOf(x, y, w)].pushBack(index);
                }
            }
        }
    }
}

// Whether a runtime brush stops a liquid: the world's pieces and the standalone solid ones (the Toolgun's Brush tool's,
// obsidian). Not a ghost (a func_illusionary's piece, never solid: a flood goes through it, as everything else does),
// nor a ladder's rails and rungs (floodsync: a bracket 2 units thick over a cell's middle kept that whole cell dry in
// vrtesthall's pool, on the host alone: a remote client has no ladder brushes, so its flood had a cell more).
[[nodiscard]] bool stopsLiquid(const brushes::Brush& b)
{
    return b.kind == brushes::Kind::Solid && !geomod::isGhostPiece(b.group) && !ladders::isLadderPiece(b.group);
}

void gatherPieces(Pieces& out)
{
    ankerl::unordered_dense::map<int, PieceBounds> keep;
    out.slack = seamSlack;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (!stopsLiquid(b))
        {
            return;
        }
        // (geoflood) The kept one is this brush's only with the same faces: a brush's id is the first free one, so a
        // piece a later carve made takes the id of one it removed, with the same first revision. Taken by id and
        // revision alone, the new piece was tested with the gone one's faces: the earlier crater's cells "in a piece"
        // (dry again, most of its flood gone) and rock where the new crater was (never flooded).
        PieceBounds pb;
        const auto  it   = state.pieceBounds.find(b.id);
        bool        same = it != state.pieceBounds.end() && it->second.rev == b.rev &&
                           it->second.piece->planes.size() == b.faces.size();
        for (za::SizeT f = 0; same && f < b.faces.size(); ++f)
        {
            same = it->second.piece->planes[f] == glm::dvec4{b.faces[f].normal, b.faces[f].dist};
        }
        if (same)
        {
            pb = ZA_MOVE(it->second);
        }
        else
        {
            pb.rev            = b.rev;
            pb.piece          = za::makeUnique<Piece>();
            pb.piece->bounded = false; // (on the pool)
            for (const brushes::Face& f : b.faces)
            {
                pb.piece->planes.pushBack(glm::dvec4{f.normal, f.dist});
            }
        }
        addPiece(out, pb.piece.get());
        keep[b.id] = ZA_MOVE(pb);
    });
    state.pieceBounds = ZA_MOVE(keep);
}

// Whether p is inside one of `list` (deeper than the slack); `touching` counts those it is in or on (within it).
[[nodiscard]] bool inOne(const Pieces& pieces, const za::Vector<int>& list, const glm::dvec3& p, int& touching)
{
    const double s = pieces.slack;
    for (const int i : list)
    {
        const Piece& pc = *pieces.all[static_cast<za::SizeT>(i)];
        if (p.x < pc.lo.x - s || p.y < pc.lo.y - s || p.z < pc.lo.z - s || p.x > pc.hi.x + s || p.y > pc.hi.y + s ||
            p.z > pc.hi.z + s)
        {
            continue;
        }
        double most = -1e30; // (the farthest out of its planes p is)
        for (const glm::dvec4& pl : pc.planes)
        {
            most = za::max(most, glm::dot(p, glm::dvec3{pl}) - pl.w);
            if (most >= s)
            {
                break;
            }
        }
        if (most < -s)
        {
            return true;
        }
        touching += most < s ? 1 : 0;
    }
    return false;
}

// Whether p is in one of them (a box: in its bounds). With a slack (the world pieces): inside one, or on the faces of
// two (their seam: closed), not on one's face alone (its face toward the open: open, as without the slack).
[[nodiscard]] bool inPiece(const Pieces& pieces, const glm::dvec3& p)
{
    int touching = 0;
    if (!pieces.big.empty() && inOne(pieces, pieces.big, p, touching))
    {
        return true;
    }
    const glm::ivec3 b  = glm::ivec3{glm::floor(p / bucket)};
    const auto       it = pieces.grid.find(keyOf(b.x, b.y, b.z));
    return (it != pieces.grid.end() && inOne(pieces, it->second, p, touching)) || (pieces.slack > 0.0 && touching >= 2);
}

// Carved space: solid as the map was compiled, opened by the carve (the hull's carve: in a box, of a promoted brush,
// outside its pieces past the boxes) and in no world piece.
[[nodiscard]] bool carvedOpen(const qmodel_t* world, const Pieces& pieces, const glm::dvec3& p)
{
    if (compiledAt(world, p) != CONTENTS_SOLID)
    {
        return false;
    }
    int c = 0;
    return hull::carvedContents(glm::vec3{p}, c) && c == CONTENTS_EMPTY && !inPiece(pieces, p);
}

// The same from a job's lists (the hull's carve as geomod made it: a promoted brush, less the boxes, is its pieces
// outside them): a compiled solid point in a box and a promoted brush, in no world piece. `compiled`: the compiled
// contents (when asked: worked out here); known: given.
[[nodiscard]] bool openIn(const Job& j, const glm::dvec3& p, int compiled)
{
    return compiled == CONTENTS_SOLID && inPiece(j.boxp, p) && inPiece(j.promo, p) && !inPiece(j.pieces, p);
}

// ---------------------------------------------------------------------------------------------------------------------
// The liquids met: their surface's height (the compiled contents up from the breach) and look.

[[nodiscard]] double levelAbove(const qmodel_t* world, const glm::dvec3& p, int kind)
{
    double lo = p.z, hi = p.z;
    for (int k = 0; k < 2048; ++k)
    {
        hi = lo + 4.0;
        if (compiledAt(world, glm::dvec3{p.x, p.y, hi}) != kind)
        {
            break;
        }
        lo = hi;
    }
    for (int k = 0; k < 14; ++k)
    {
        const double mid                                                 = (lo + hi) * 0.5;
        (compiledAt(world, glm::dvec3{p.x, p.y, mid}) == kind ? lo : hi) = mid;
    }
    const double l = (lo + hi) * 0.5;
    return za::fabs(l - za::round(l)) < 0.05 ? za::round(l) : l;
}

// (geomodwater3) A roofed liquid's surface: the level its compiled contents reach straight up from p -- or, where that
// top is solid (a floor sunk into a pool, e2m1's walkways: the water under it ends at the floor's underside, 8 under
// the pool's surface), the level of the same liquid's nearest open surface: its contents walked on the cells' grid
// from p (not below p's cell's floor: the surface is up), the first column whose top is open air. A crater through
// that floor fills to the pool's own surface, drawn as the pool's. `at`: where the level was found (the look's: the
// surface's own faces are there). Nothing open within maxRoofProbe cells (a sealed tunnel): the roof's height, as before.
constexpr int maxRoofProbe = 24000;

[[nodiscard]] double liquidLevel(const qmodel_t* world, const glm::dvec3& p, int kind, glm::dvec3& at)
{
    at                    = p;
    const double straight = levelAbove(world, p, kind);
    if (compiledAt(world, glm::dvec3{p.x, p.y, straight + 1.0}) != CONTENTS_SOLID)
    {
        return straight; // (open over p, or sky, or another liquid: as it is)
    }
    const glm::ivec3 c0 = cellOf(p);
    // A cell met: 1 not the liquid, 2 the liquid, 3 the liquid and walked (queued).
    ankerl::unordered_dense::map<za::U64, za::U8> seen;
    const auto                                    test = [&](const glm::ivec3& c) -> za::U8&
    {
        za::U8& s = seen[keyOf(c.x, c.y, c.z)];
        if (s == 0)
        {
            s = compiledAt(world, middleOf(c)) == kind ? 2 : 1;
        }
        return s;
    };
    za::Vector<glm::ivec3> todo;
    todo.pushBack(c0);
    seen[keyOf(c0.x, c0.y, c0.z)] = 3;
    for (za::SizeT qi = 0; qi < todo.size() && qi < static_cast<za::SizeT>(maxRoofProbe); ++qi)
    {
        const glm::ivec3 c = todo[qi];
        if (test(c + glm::ivec3{0, 0, 1}) == 1)
        {
            const glm::dvec3 m = middleOf(c);
            const double     l = levelAbove(world, m, kind);
            if (compiledAt(world, glm::dvec3{m.x, m.y, l + 1.0}) == CONTENTS_EMPTY)
            {
                if (l > straight)
                {
                    at = glm::dvec3{m.x, m.y, l};
                    return l;
                }
                return straight;
            }
        }
        for (int n = 0; n < 6; ++n)
        {
            glm::ivec3 d = c;
            d[n >> 1] += (n & 1) ? -1 : 1;
            if (d.z < c0.z)
            {
                continue;
            }
            za::U8& s = test(d);
            if (s == 2)
            {
                s = 3;
                todo.pushBack(d);
            }
        }
    }
    return straight;
}

[[nodiscard]] int textypeOf(int contents)
{
    return contents == CONTENTS_SLIME ? TEXTYPE_SLIME : contents == CONTENTS_LAVA ? TEXTYPE_LAVA : TEXTYPE_WATER;
}

// The liquid's texture and alignment: a liquid face of the leaf just under its surface over p (the surface itself,
// mostly), else the map's first texture of its kind (Quake's default axes).
void lookOf(const qmodel_t* world, const glm::dvec3& p, Source& s)
{
    vec3_t            q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(s.level - 1.0)};
    const mleaf_t*    leaf = Mod_PointInLeaf(q, const_cast<qmodel_t*>(world));
    const int         type = textypeOf(s.contents);
    const mtexinfo_t* best = nullptr;
    for (int i = 0; leaf && i < leaf->nummarksurfaces; ++i)
    {
        const int index = leaf->firstmarksurface[i];
        if (index < 0 || index >= world->numsurfaces)
        {
            continue;
        }
        const msurface_t& sf = world->surfaces[index];
        const int         t  = sf.texinfo ? sf.texinfo->texnum : -1;
        if (!(sf.flags & SURF_DRAWTURB) || (sf.flags & SURF_DRAWTELE) || t < 0 || t >= world->numtextures ||
            !world->textures[t] || world->textures[t]->type != type)
        {
            continue;
        }
        if (!best || za::fabs(sf.plane->normal[2]) > 0.9f)
        {
            best = sf.texinfo;
        }
    }
    if (best)
    {
        s.tex = world->textures[best->texnum];
        for (int a = 0; a < 2; ++a)
        {
            for (int i = 0; i < 4; ++i)
            {
                s.vecs[a][i] = best->vecs[a][i];
            }
        }
        return;
    }
    for (int i = 0; i < world->numtextures; ++i)
    {
        if (world->textures[i] && world->textures[i]->type == type)
        {
            s.tex        = world->textures[i];
            s.vecs[0][0] = 1.f;
            s.vecs[1][1] = -1.f;
            return;
        }
    }
}

// Texture lookup for injected toolgun liquids: first matching liquid texture on the map, else null (client uses procedural fallback).
void lookOfKind(const qmodel_t* world, int contents, Source& out)
{
    const textype_t want = contents == CONTENTS_LAVA    ? TEXTYPE_LAVA
                           : contents == CONTENTS_SLIME ? TEXTYPE_SLIME
                                                        : TEXTYPE_WATER;
    for (int i = 0; i < world->numtextures; ++i)
    {
        texture_t* const t = world->textures[i];
        if (t && t->type == want)
        {
            out.tex = t;
            break;
        }
    }
    ZA_MEMSET(out.vecs, 0, sizeof(out.vecs));
    out.vecs[0][0] = 1.f;
    out.vecs[1][1] = 1.f;
}

// The job's source of that kind and level (`look`'s look for a new one; null: the liquid's own, found at p).
[[nodiscard]] int sourceAt(Job& j, const glm::dvec3& p, int kind, double level, const Source* look)
{
    for (za::SizeT i = 0; i < j.sources.size(); ++i)
    {
        if (j.sources[i].contents == kind && za::fabs(j.sources[i].level - level) < 0.01)
        {
            return static_cast<int>(i);
        }
    }
    Source s;
    if (look)
    {
        s = *look;
    }
    s.contents = kind;
    s.level    = level;
    if (!look)
    {
        lookOf(j.world, p, s);
    }
    j.sources.pushBack(s);
    return static_cast<int>(j.sources.size()) - 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// The surface: at each flooded height, the promoted brushes' sections less the world pieces', the parts over flooded
// cells kept.

[[nodiscard]] double area(const Winding& w)
{
    glm::dvec3 a{0.0};
    for (za::SizeT i = 2; i < w.size(); ++i)
    {
        a += glm::cross(w[i - 1] - w[0], w[i] - w[0]);
    }
    return glm::length(a) * 0.5;
}

[[nodiscard]] Winding rect(double x0, double y0, double x1, double y1, double z)
{
    Winding w; // (clockwise seen from above)
    w.pushBack(glm::dvec3{x0, y0, z});
    w.pushBack(glm::dvec3{x0, y1, z});
    w.pushBack(glm::dvec3{x1, y1, z});
    w.pushBack(glm::dvec3{x1, y0, z});
    return w;
}

// `frags` less the convex `planes` (a piece) where it meets them.
void subtract(za::Vector<Winding>& frags, const za::Vector<glm::dvec4>& planes)
{
    za::Vector<Winding> out;
    for (Winding& f : frags)
    {
        Winding inter = f;
        for (const glm::dvec4& p : planes)
        {
            brushes::detail::clipWinding(inter, glm::dvec3{p}, p.w);
            if (inter.size() < 3)
            {
                break;
            }
        }
        if (inter.size() < 3 || area(inter) < 0.01)
        {
            out.pushBack(ZA_MOVE(f));
            continue;
        }
        Winding rest = ZA_MOVE(f);
        for (const glm::dvec4& p : planes)
        {
            Winding front = rest;
            brushes::detail::clipWinding(front, -glm::dvec3{p}, -p.w);
            if (front.size() >= 3 && area(front) > 0.01)
            {
                out.pushBack(ZA_MOVE(front));
            }
            brushes::detail::clipWinding(rest, glm::dvec3{p}, p.w);
            if (rest.size() < 3)
            {
                break;
            }
        }
    }
    frags = ZA_MOVE(out);
}

// (geomodwater2) A flooded cell for a surface at `level` that the fragment `w` (at z, just under it) lies over: one of
// the cells its outline crosses, at its height or the one below -- the carved outline filled, not the cells' middles
// (a sliver along a crater's slanted wall, a fragment whose middle is over solid, was left out). The first found (the
// cells in order), else none. (geomodwater3) `lid`: a lid cell's instead (z just over the surface: the cell's height).
[[nodiscard]] bool floodedUnder(const Job& j, const Winding& w, double z, double level, za::U64& key, bool lid = false)
{
    glm::dvec3 lo{1e30}, hi{-1e30};
    for (const glm::dvec3& q : w)
    {
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
    const glm::ivec3 a = cellOf(glm::dvec3{lo.x, lo.y, z}), b = cellOf(glm::dvec3{hi.x, hi.y, z});
    for (int dz = 0; dz >= (lid ? 0 : -1); --dz)
    {
        for (int x = a.x; x <= b.x; ++x)
        {
            for (int y = a.y; y <= b.y; ++y)
            {
                const auto it = j.cells.find(keyOf(x, y, a.z + dz));
                if (it == j.cells.end() || it->second.lid != lid ||
                    za::fabs(j.sources[it->second.source].level - level) >= 0.01)
                {
                    continue;
                }
                Winding in = w; // (its part over the cell's square)
                brushes::detail::clipWinding(in, glm::dvec3{-1.0, 0.0, 0.0}, -x * cell);
                brushes::detail::clipWinding(in, glm::dvec3{1.0, 0.0, 0.0}, (x + 1) * cell);
                brushes::detail::clipWinding(in, glm::dvec3{0.0, -1.0, 0.0}, -y * cell);
                brushes::detail::clipWinding(in, glm::dvec3{0.0, 1.0, 0.0}, (y + 1) * cell);
                if (in.size() >= 3 && area(in) > 0.01)
                {
                    key = it->first;
                    return true;
                }
            }
        }
    }
    return false;
}

// Whether two fragments at one height share a piece of an edge (0.1 long or more): one sheet across them.
[[nodiscard]] bool shareEdge(const Winding& a, const Winding& b)
{
    for (za::SizeT i = 0; i < a.size(); ++i)
    {
        const glm::dvec2 p{a[i]}, q{a[(i + 1) % a.size()]};
        const double     len = glm::length(q - p);
        if (len < 0.1)
        {
            continue;
        }
        const glm::dvec2 d = (q - p) / len, nrm{-d.y, d.x};
        for (za::SizeT k = 0; k < b.size(); ++k)
        {
            const glm::dvec2 r{b[k]}, s{b[(k + 1) % b.size()]};
            if (za::fabs(glm::dot(r - p, nrm)) > 0.02 || za::fabs(glm::dot(s - p, nrm)) > 0.02)
            {
                continue;
            }
            const double t0 = glm::dot(r - p, d), t1 = glm::dot(s - p, d);
            if (za::min(len, za::max(t0, t1)) - za::max(0.0, za::min(t0, t1)) >= 0.1)
            {
                return true;
            }
        }
    }
    return false;
}

[[nodiscard]] glm::ivec3 cellAt(za::U64 key)
{
    return glm::ivec3{static_cast<int>((key >> 32) & 0xffff) - 32768,
                      static_cast<int>((key >> 16) & 0xffff) - 32768,
                      static_cast<int>(key & 0xffff) - 32768};
}

void makeSurfaces(Job& j)
{
    j.surfaces.clear();
    const za::Vector<glm::dvec3>& boxes = j.boxes;
    for (za::SizeT si = 0; si < j.sources.size(); ++si)
    {
        bool used[2]{};
        for (const auto& kv : j.cells)
        {
            if (!kv.second.air)
            {
                used[kv.second.lid ? 1 : 0] |= kv.second.source == si;
            }
        }
        // The flooded cells' surface (the carved section just under it), then (geomodwater3) the lids' (the carved
        // section just over it: a floor's crater down to the liquid's top).
        for (int pass = 0; pass < 2; ++pass)
        {
            if (!used[pass])
            {
                continue;
            }
            const bool   lid   = pass == 1;
            const double level = j.sources[si].level, z = lid ? level + below : level - below;
            // The boxes at that height as disjoint rectangles (an earlier box's part taken out of a later one).
            za::Vector<glm::dvec4> rects; // x0 y0 x1 y1
            for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
            {
                const glm::dvec3 &lo = boxes[k], &hi = boxes[k + 1];
                if (z <= lo.z || z >= hi.z || hi.x < j.lo.x || hi.y < j.lo.y || lo.x > j.hi.x || lo.y > j.hi.y)
                {
                    continue;
                }
                za::Vector<glm::dvec4> parts;
                parts.pushBack(glm::dvec4{lo.x, lo.y, hi.x, hi.y});
                for (const glm::dvec4& e : rects)
                {
                    za::Vector<glm::dvec4> next;
                    for (const glm::dvec4& r : parts)
                    {
                        if (r.x >= e.z || r.z <= e.x || r.y >= e.w || r.w <= e.y)
                        {
                            next.pushBack(r);
                            continue;
                        }
                        if (r.x < e.x)
                        {
                            next.pushBack(glm::dvec4{r.x, r.y, e.x, r.w});
                        }
                        if (r.z > e.z)
                        {
                            next.pushBack(glm::dvec4{e.z, r.y, r.z, r.w});
                        }
                        const double x0 = za::max(r.x, e.x), x1 = za::min(r.z, e.z);
                        if (r.y < e.y)
                        {
                            next.pushBack(glm::dvec4{x0, r.y, x1, e.y});
                        }
                        if (r.w > e.w)
                        {
                            next.pushBack(glm::dvec4{x0, e.w, x1, r.w});
                        }
                    }
                    parts = ZA_MOVE(next);
                }
                for (const glm::dvec4& r : parts)
                {
                    rects.pushBack(r);
                }
            }
            if (rects.empty())
            {
                continue;
            }
            za::Vector<Winding> cands; // the carved section's fragments at that height
            for (const Piece* const pbp : j.promo.all)
            {
                const Piece&      pb  = *pbp;
                const glm::dvec3 &blo = pb.lo, &bhi = pb.hi;
                if (z <= blo.z || z >= bhi.z)
                {
                    continue;
                }
                for (const glm::dvec4& r : rects)
                {
                    if (r.x >= bhi.x || r.z <= blo.x || r.y >= bhi.y || r.w <= blo.y)
                    {
                        continue;
                    }
                    za::Vector<Winding> frags;
                    frags.pushBack(rect(r.x, r.y, r.z, r.w, z));
                    for (const glm::dvec4& f : pb.planes)
                    {
                        brushes::detail::clipWinding(frags[0], glm::dvec3{f}, f.w);
                        if (frags[0].size() < 3)
                        {
                            break;
                        }
                    }
                    if (frags[0].size() < 3 || area(frags[0]) < 0.01)
                    {
                        continue;
                    }
                    glm::dvec3 flo{1e30}, fhi{-1e30};
                    for (const glm::dvec3& q : frags[0])
                    {
                        flo = glm::min(flo, q);
                        fhi = glm::max(fhi, q);
                    }
                    // The pieces it meets (each once: a piece in several buckets).
                    za::Vector<int> near;
                    const auto      meet = [&](int i)
                    {
                        const Piece& pc = *j.pieces.all[static_cast<za::SizeT>(i)];
                        if (pc.lo.z < z && pc.hi.z > z && pc.lo.x < fhi.x && pc.hi.x > flo.x && pc.lo.y < fhi.y &&
                            pc.hi.y > flo.y)
                        {
                            bool seen = false;
                            for (const int k : near)
                            {
                                seen |= k == i;
                            }
                            if (!seen)
                            {
                                near.pushBack(i);
                            }
                        }
                    };
                    for (const int i : j.pieces.big)
                    {
                        meet(i);
                    }
                    const glm::ivec3 a = glm::ivec3{glm::floor(flo / bucket)}, b = glm::ivec3{glm::floor(fhi / bucket)};
                    for (int x = a.x; x <= b.x; ++x)
                    {
                        for (int y = a.y; y <= b.y; ++y)
                        {
                            const auto it = j.pieces.grid.find(keyOf(x, y, a.z));
                            if (it == j.pieces.grid.end())
                            {
                                continue;
                            }
                            for (const int i : it->second)
                            {
                                meet(i);
                            }
                        }
                    }
                    for (const int i : near)
                    {
                        subtract(frags, j.pieces.all[static_cast<za::SizeT>(i)]->planes);
                        if (frags.empty())
                        {
                            break;
                        }
                    }
                    for (Winding& w : frags)
                    {
                        if (w.size() >= 3 && w.size() <= 64 && area(w) >= 0.05)
                        {
                            cands.pushBack(ZA_MOVE(w));
                        }
                    }
                }
            }
            // (geomodwater2) Kept: the fragments over a flooded cell, and those sharing an edge with a kept one (the
            // carved section at that height joined to the flood: one sheet, no gap where a crater's wall slants).
            za::Vector<za::U64> keys(cands.size(), 0);
            za::Vector<char>    kept(cands.size(), 0);
            for (za::SizeT c = 0; c < cands.size(); ++c)
            {
                kept[c]       = floodedUnder(j, cands[c], z, level, keys[c], lid) ? 1 : 0;
                za::U64 under = 0;
                if (lid && !kept[c] && floodedUnder(j, cands[c], z, level, under))
                {
                    kept[c] = 2; // (over a flood's own surface: the first pass's; never the lids' sheet)
                }
            }
            for (bool grew = true; grew;)
            {
                grew = false;
                for (za::SizeT c = 0; c < cands.size(); ++c)
                {
                    for (za::SizeT o = 0; o < cands.size() && !kept[c]; ++o)
                    {
                        if (kept[o] == 1 && shareEdge(cands[c], cands[o]))
                        {
                            kept[c] = 1;
                            keys[c] = keys[o];
                            grew    = true;
                        }
                    }
                }
            }
            for (za::SizeT c = 0; c < cands.size(); ++c)
            {
                if (kept[c] != 1)
                {
                    continue;
                }
                Surface s;
                s.w = ZA_MOVE(cands[c]);
                for (glm::dvec3& q : s.w)
                {
                    q.z = level; // (drawn at the surface itself)
                }
                s.key = keys[c];
                j.surfaces.pushBack(ZA_MOVE(s));
            }
        }
    }
    // Greedy 2D rectangle meshing for flooded cells in compiled air (CONTENTS_EMPTY):
    // single pass over j.cells grouped by (source, z), reusing one occupancy buffer.
    za::Vector<ankerl::unordered_dense::map<int, za::Vector<glm::ivec2>>> slicesBySource(j.sources.size());
    for (const auto& kv : j.cells)
    {
        if (!kv.second.air)
        {
            continue;
        }
        const za::SizeT  si = static_cast<za::SizeT>(kv.second.source);
        const glm::ivec3 c  = cellAt(kv.first);
        const auto       up = j.cells.find(keyOf(c.x, c.y, c.z + 1));
        if (up != j.cells.end() && j.sources[up->second.source].contents == j.sources[si].contents)
        {
            continue;
        }
        slicesBySource[si][c.z].pushBack(glm::ivec2{c.x, c.y});
    }
    za::Vector<za::U8> occ;
    for (za::SizeT si = 0; si < j.sources.size(); ++si)
    {
        const double level = j.sources[si].level;
        for (auto& skv : slicesBySource[si])
        {
            const int               cz   = skv.first;
            const double            surf = za::min((cz + 1) * cell, level);
            za::Vector<glm::ivec2>& pts  = skv.second;
            int                     x0 = pts[0].x, x1 = pts[0].x, y0 = pts[0].y, y1 = pts[0].y;
            for (const glm::ivec2& p : pts)
            {
                x0 = za::min(x0, p.x);
                x1 = za::max(x1, p.x);
                y0 = za::min(y0, p.y);
                y1 = za::max(y1, p.y);
            }
            const int w = x1 - x0 + 1, h = y1 - y0 + 1;
            if (w <= 0 || h <= 0 || static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h) > 262144)
            {
                continue;
            }
            occ.assign(static_cast<za::SizeT>(w) * static_cast<za::SizeT>(h), 0);
            for (const glm::ivec2& p : pts)
            {
                occ[static_cast<za::SizeT>(p.y - y0) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(p.x - x0)] = 1;
            }
            for (int ry = 0; ry < h; ++ry)
            {
                for (int rx = 0; rx < w; ++rx)
                {
                    if (!occ[static_cast<za::SizeT>(ry) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(rx)])
                    {
                        continue;
                    }
                    int rw = 1;
                    while (rx + rw < w &&
                           occ[static_cast<za::SizeT>(ry) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(rx + rw)])
                    {
                        ++rw;
                    }
                    int rh = 1;
                    while (ry + rh < h)
                    {
                        bool rowOk = true;
                        for (int k = 0; k < rw; ++k)
                        {
                            if (!occ[static_cast<za::SizeT>(ry + rh) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(rx + k)])
                            {
                                rowOk = false;
                                break;
                            }
                        }
                        if (!rowOk)
                        {
                            break;
                        }
                        ++rh;
                    }
                    for (int dy = 0; dy < rh; ++dy)
                    {
                        for (int dx = 0; dx < rw; ++dx)
                        {
                            occ[static_cast<za::SizeT>(ry + dy) * static_cast<za::SizeT>(w) + static_cast<za::SizeT>(rx + dx)] = 0;
                        }
                    }
                    Surface s;
                    s.w = rect((x0 + rx) * cell, (y0 + ry) * cell, (x0 + rx + rw) * cell, (y0 + ry + rh) * cell, surf);
                    s.key = keyOf(x0 + rx, y0 + ry, cz);
                    j.surfaces.pushBack(ZA_MOVE(s));
                }
            }
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// Working out the floods.

[[nodiscard]] za::U32 mix(za::U64 x)
{
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdull;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ull;
    x ^= x >> 33;
    return static_cast<za::U32>(x);
}

// (fluidflow) An opening's ways out on one side: carved cells (in the opening) beside the map's own air.
struct FlowExit
{
    int        count = 0;
    glm::dvec3 sum{0.0}; // the faces' middles between the cell and the air
    glm::ivec3 lo{1 << 20}, hi{-(1 << 20)};
    glm::ivec3 air{0}; // the lowest air cell beside it
    void       add(const glm::ivec3& c, const glm::ivec3& d)
    {
        sum += (middleOf(c) + middleOf(d)) * 0.5;
        if (count == 0 || d.z < air.z)
        {
            air = d;
        }
        lo = glm::min(lo, c);
        hi = glm::max(hi, c);
        ++count;
    }
};

// (fluidflow) A flood's flow out of its pool through an opening on one side (its ways out on the side most of them
// face): where it leaves the wall, the way it goes, its height, how wide, the floor it falls to; the cells its two
// ends' rises are found from when applied. At most maxFlows a working out.
constexpr int maxFlows = 8;
void          addFlow(Job& j, const qmodel_t* world, const FlowExit (&exits)[4], const glm::ivec3& breach, int src)
{
    int best = -1;
    for (int n = 0; n < 4; ++n)
    {
        best = exits[n].count > 0 && (best < 0 || exits[n].count > exits[best].count) ? n : best;
    }
    if (best < 0 || static_cast<int>(j.flows.size()) >= maxFlows)
    {
        return;
    }
    const FlowExit& e = exits[best];
    Flow            f;
    f.dir[best >> 1]   = (best & 1) ? -1.0 : 1.0;
    f.mouth            = e.sum / static_cast<double>(e.count);
    f.mouth.z          = e.lo.z * cell;
    f.top              = (e.hi.z + 1) * cell;
    const int across   = best < 2 ? 1 : 0; // (the axis across the way out)
    f.width            = (e.hi[across] - e.lo[across] + 1) * cell;
    f.source           = src;
    const int contents = j.sources[static_cast<za::SizeT>(src)].contents;
    // The pool's own cell beside the breach (its rise: the pool's level as it drains).
    f.poolRef = breach;
    for (int n = 0; n < 6; ++n)
    {
        glm::ivec3 d = breach;
        d[n >> 1] += (n & 1) ? -1 : 1;
        if (compiledAt(world, middleOf(d)) == contents)
        {
            f.poolRef = d;
            break;
        }
    }
    // The floor it falls to: down from the air beside its lowest way out, a cell further on if open there.
    glm::ivec3 land = e.air;
    glm::ivec3 on   = land;
    on[best >> 1] += (best & 1) ? -1 : 1;
    const auto open = [&](const glm::ivec3& c)
    {
        const glm::dvec3 m  = middleOf(c);
        const int        cc = compiledAt(world, m);
        return (cc == CONTENTS_EMPTY && !inPiece(j.pieces, m)) || openIn(j, m, cc);
    };
    if (open(on))
    {
        land = on;
    }
    for (int steps = 0; steps < 64 && open(glm::ivec3{land.x, land.y, land.z - 1}); ++steps)
    {
        --land.z;
    }
    f.landRef = land;
    f.floorZ  = land.z * cell;
    j.flows.pushBack(f);
}

// The floods from the job's lists alone (on the pool). A breach: a carved cell next to a liquid below its surface;
// its flood: the carved cells joined to it below that surface -- unless they meet the map's own air (not liquid)
// below it, a lip: then the flood's surface is the lowest lip's height (the liquid spills there and stops), the cells
// below it joined to the breach under it.
// (astrawater) Where each cell was in the flood before, and the promoted pools' cells dry now that were liquid before
// (the map's, or flooded).
void matchOld(Job& j)
{
    if (!j.oldCells)
    {
        return;
    }
    for (auto& kv : j.cells)
    {
        const auto it = j.oldCells->find(kv.first);
        kv.second.was = it != j.oldCells->end() ? static_cast<int>(it - j.oldCells->begin()) : -1;
    }
    if (j.cascades.empty())
    {
        return;
    }
    for (const za::U64 k : j.promotedPool)
    {
        if (j.cells.find(k) == j.cells.end() &&
            (j.oldCells->find(k) != j.oldCells->end() || j.oldPromoted->find(k) == j.oldPromoted->end()))
        {
            j.newlyDry.pushBack(cellAt(k));
        }
    }
}

void solve(Job& j)
{
    const double    t0    = Sys_DoubleTime();
    const qmodel_t* world = j.world;
    bucketAll(j.boxp);
    bucketAll(j.pieces);
    bucketAll(j.promo);
    const za::Vector<glm::dvec3>& boxes = j.boxes;
    // The boxes a liquid meets (a cell's reach round them): nothing more done without one.
    za::Vector<int> wet;
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        if (liquidIn(world->nodes, boxes[k] - cell, boxes[k + 1] + cell))
        {
            wet.pushBack(static_cast<int>(k));
            j.wetBounds.pushBack(boxes[k] - cell);
            j.wetBounds.pushBack(boxes[k + 1] + cell);
        }
    }
    j.wetBoxes = static_cast<int>(wet.size());
    struct Seed
    {
        za::U64    key = 0;
        glm::ivec3 c{0};
        int        source = 0;
        za::U64    beside = 0; // (drypockets) a sliver's or a lid's: the liquid's cell it was met at
    };
    za::Vector<Seed> seeds, lids; // (lids: carved cells on a liquid's top, its surface their floor: geomodwater3)
    za::Vector<Seed> slivers; // (geoflood: cells along a liquid under its surface, carved in part, their middle rock)
    // 1: closed (solid, liquid, sky); 2: flooded (or a flood's, past its lip); 3: the map's own air; 4: a breach
    ankerl::unordered_dense::map<za::U64, za::U8> tested;
    if (!wet.empty())
    {
        // The carved cells in a wet box that meet a liquid below its surface.
        ankerl::unordered_dense::map<const mleaf_t*, int> leafSource; // (a liquid leaf's source: its height probed once)
        za::Vector<int> grid; // the box's cells and a cell round it, as compiled
        for (const int k : wet)
        {
            const glm::ivec3 a = cellOf(boxes[static_cast<za::SizeT>(k)]), b = cellOf(boxes[static_cast<za::SizeT>(k) + 1]);
            const glm::ivec3 dim = b - a + 3;
            grid.clear();
            grid.resize(static_cast<za::SizeT>(dim.x) * static_cast<za::SizeT>(dim.y) * static_cast<za::SizeT>(dim.z), 0);
            const auto at = [&](int x, int y, int z) -> int&
            {
                return grid[(static_cast<za::SizeT>(x - a.x + 1) * static_cast<za::SizeT>(dim.y) +
                             static_cast<za::SizeT>(y - a.y + 1)) *
                                static_cast<za::SizeT>(dim.z) +
                            static_cast<za::SizeT>(z - a.z + 1)];
            };
            for (int x = a.x - 1; x <= b.x + 1; ++x)
            {
                for (int y = a.y - 1; y <= b.y + 1; ++y)
                {
                    for (int z = a.z - 1; z <= b.z + 1; ++z)
                    {
                        at(x, y, z) = compiledAt(world, middleOf(glm::ivec3{x, y, z}));
                    }
                }
            }
            for (int x = a.x; x <= b.x; ++x)
            {
                for (int y = a.y; y <= b.y; ++y)
                {
                    for (int z = a.z; z <= b.z; ++z)
                    {
                        if (at(x, y, z) != CONTENTS_SOLID)
                        {
                            continue;
                        }
                        bool nextTo = false;
                        for (int n = 0; n < 6 && !nextTo; ++n)
                        {
                            glm::ivec3 d{x, y, z};
                            d[n >> 1] += (n & 1) ? -1 : 1;
                            nextTo = worldtrace::isLiquid(at(d.x, d.y, d.z));
                        }
                        const za::U64 key = keyOf(x, y, z);
                        if (!nextTo || tested.find(key) != tested.end())
                        {
                            continue;
                        }
                        ++j.nextTo;
                        const glm::dvec3 m = middleOf(glm::ivec3{x, y, z});
                        // (geoflood) Its middle in the rock, a part of it carved (one of its eight quarters' middles
                        // open): a sliver along the liquid, no flooded cell beside it to take it in (contents) -- a dry
                        // notch at the pool's side, a hole in the surface there. Flooded as the liquid beside it, and
                        // no way on for the flood (its middle closed: the cells' joins stay the middles').
                        bool sliver = false;
                        if (!openIn(j, m, CONTENTS_SOLID))
                        {
                            tested[key] = 1;
                            for (int q = 0; q < 8 && !sliver; ++q)
                            {
                                const glm::dvec3 sub = m + glm::dvec3{(q & 1) ? quarter : -quarter,
                                                                      (q & 2) ? quarter : -quarter,
                                                                      (q & 4) ? quarter : -quarter};
                                sliver               = openIn(j, sub, compiledAt(world, sub));
                            }
                            if (!sliver)
                            {
                                continue;
                            }
                        }
                        j.open += sliver ? 0 : 1;
                        for (int n = 0; n < 6; ++n)
                        {
                            glm::ivec3 d{x, y, z};
                            d[n >> 1] += (n & 1) ? -1 : 1;
                            const int kind = at(d.x, d.y, d.z);
                            if (!worldtrace::isLiquid(kind))
                            {
                                continue;
                            }
                            const glm::dvec3 q = middleOf(d);
                            vec3_t qf{static_cast<float>(q.x), static_cast<float>(q.y), static_cast<float>(q.z)};
                            const mleaf_t* leaf = Mod_PointInLeaf(qf, const_cast<qmodel_t*>(world));
                            const auto     li   = leafSource.find(leaf);
                            int            src  = 0;
                            if (li != leafSource.end())
                            {
                                src = li->second;
                            }
                            else
                            {
                                glm::dvec3   at{0.0};
                                const double level = liquidLevel(world, q, kind, at);
                                src                = sourceAt(j, at, kind, level, nullptr);
                            }
                            leafSource[leaf]   = src;
                            const double level = j.sources[static_cast<za::SizeT>(src)].level;
                            if (m.z >= level)
                            {
                                ++j.over;
                                if (!sliver && n == 5 && z * cell <= level + below)
                                {
                                    // (the liquid under it, its top)
                                    lids.pushBack(Seed{key, glm::ivec3{x, y, z}, src, keyOf(d.x, d.y, d.z)});
                                }
                                continue;
                            }
                            if (sliver)
                            {
                                slivers.pushBack(Seed{key, glm::ivec3{x, y, z}, src, keyOf(d.x, d.y, d.z)});
                                break;
                            }
                            tested[key] = 4;
                            ++j.breaches;
                            seeds.pushBack(Seed{key, glm::ivec3{x, y, z}, src});
                            break;
                        }
                    }
                }
            }
        }
    }
    // Each breach's flood (a breach another's flood reached: its).
    struct AirSeed
    {
        glm::ivec3 c{0};
        int        capZ = 0;
        int        src  = 0;
        glm::ivec3 breach{0};
    };
    struct CarvedGroup
    {
        int                    src = 0;
        glm::ivec3             breach{0};
        za::Vector<glm::ivec3> cells;
    };
    za::Vector<AirSeed>     allAirSeeds;
    za::Vector<CarvedGroup> carvedGroups;
    za::Vector<glm::ivec3>  comp;
    za::Vector<za::U64>     compSeeds;
    for (const Seed& s : seeds)
    {
        if (tested[s.key] != 4)
        {
            continue;
        }
        const Source source = j.sources[static_cast<za::SizeT>(s.source)];
        const double level  = source.level;
        tested[s.key]       = 2;
        comp.clear();
        compSeeds.clear();
        comp.pushBack(s.c);
        compSeeds.pushBack(s.key);
        double     lip = level;
        glm::dvec3 lipAt{0.0}, lipDir{0.0};
        const int  levelCell = static_cast<int>(za::floor((level - 0.01) / cell));
        // (fluidflow) the opening's level ways out into the map's air (a carved cell and the air beside it), by side
        FlowExit exits[4]{};
        for (za::SizeT qi = 0; qi < comp.size() && j.cells.size() + comp.size() < static_cast<za::SizeT>(maxCells); ++qi)
        {
            const glm::ivec3 c = comp[qi];
            for (int n = 0; n < 6; ++n)
            {
                glm::ivec3 d = c;
                d[n >> 1] += (n & 1) ? -1 : 1;
                const glm::dvec3 m = middleOf(d);
                if (m.z >= level)
                {
                    continue;
                }
                const za::U64 key = keyOf(d.x, d.y, d.z);
                const auto    it  = tested.find(key);
                za::U8        t   = it != tested.end() ? it->second : 0;
                if (t == 0)
                {
                    const int cc = compiledAt(world, m);
                    t            = openIn(j, m, cc) ? 2 : (cc == CONTENTS_EMPTY && !inPiece(j.pieces, m)) ? 3 : 1;
                    tested[key]  = t;
                    if (t == 2)
                    {
                        comp.pushBack(d);
                        continue;
                    }
                }
                else if (t == 4)
                {
                    tested[key] = 2;
                    comp.pushBack(d);
                    compSeeds.pushBack(key);
                    continue;
                }
                if (t != 3)
                {
                    continue;
                }
                // The map's own air: record spill entry and track lip for spill FX.
                const int cap = za::min(levelCell, n == 5 ? d.z : c.z);
                allAirSeeds.pushBack(AirSeed{d, cap, s.source, s.c});
                if (n < 4)
                {
                    exits[n].add(c, d);
                }
                const double z = (n == 4 ? c.z + 1 : c.z) * cell;
                if (z < lip - 0.01)
                {
                    lip     = z;
                    lipDir  = glm::dvec3{d - c};
                    lipAt   = (middleOf(c) + middleOf(d)) * 0.5;
                    lipAt.z = z;
                }
            }
        }
        const int src = s.source;
        if (lip < level - 0.01)
        {
            j.spills.pushBack(Spill{static_cast<za::U16>(src), lipAt, lipDir, s.c, level});
        }
        addFlow(j, world, exits, s.c, src);
        CarvedGroup cg;
        cg.src    = src;
        cg.breach = s.c;
        for (const glm::ivec3& c : comp)
        {
            Cell fc;
            fc.source                     = static_cast<za::U16>(src);
            j.cells[keyOf(c.x, c.y, c.z)] = fc;
            j.lo                          = glm::min(j.lo, glm::dvec3{c} * cell);
            j.hi                          = glm::max(j.hi, (glm::dvec3{c} + 1.0) * cell);
            cg.cells.pushBack(c);
        }
        carvedGroups.pushBack(ZA_MOVE(cg));
        for (const za::U64 k : compSeeds)
        {
            j.breach.pushBack(k);
        }
    }
    // Step 1 & 2: Gravity-constrained propagation into compiled air (CONTENTS_EMPTY).
    // Step 2 promotes finite BSP liquid pools (<= maxPoolCells) into exact finite-volume draining & equalization;
    // huge pools (oceans/rivers > maxPoolCells) fall back to Step 1 infinite-source FIFO flooding.
    if ((!allAirSeeds.empty() || !j.cells.empty() || !j.injections.empty()) &&
        j.cells.size() < static_cast<za::SizeT>(maxCells))
    {
        // Promote each distinct connected BSP liquid pool independently (even if multiple pools share the same height).
        struct PoolInfo
        {
            int                    baseSrc = 0;
            bool                   finite  = false;
            int                    maxCapZ = -(1 << 20);
            za::Vector<glm::ivec3> cells;
            za::Vector<glm::ivec3> carvedCells;
        };
        za::Vector<PoolInfo>                       pools;
        ankerl::unordered_dense::map<za::U64, int> cellToPool;
        const auto                                 poolForBreach = [&](const glm::ivec3& breach, int baseSrc) -> int
        {
            const int want = j.sources[static_cast<za::SizeT>(baseSrc)].contents;
            for (int n = 0; n < 6; ++n)
            {
                glm::ivec3 d = breach;
                d[n >> 1] += (n & 1) ? -1 : 1;
                if (compiledAt(world, middleOf(d)) != want)
                {
                    continue;
                }
                const za::U64 dk  = keyOf(d.x, d.y, d.z);
                const auto    pit = cellToPool.find(dk);
                if (pit != cellToPool.end())
                {
                    return pit->second;
                }
                ankerl::unordered_dense::set<za::U64> seen;
                za::Vector<glm::ivec3>                q;
                seen.insert(dk);
                q.pushBack(d);
                bool overflow = false;
                for (za::SizeT qi = 0; qi < q.size(); ++qi)
                {
                    if (static_cast<int>(q.size()) > (j.trace ? 4 * 1024 * 1024 : maxPoolCells))
                    {
                        overflow = true;
                        break;
                    }
                    const glm::ivec3 c = q[qi];
                    for (int m = 0; m < 6; ++m)
                    {
                        glm::ivec3 nb = c;
                        nb[m >> 1] += (m & 1) ? -1 : 1;
                        const za::U64 nbk = keyOf(nb.x, nb.y, nb.z);
                        if (seen.find(nbk) != seen.end())
                        {
                            continue;
                        }
                        if (compiledAt(world, middleOf(nb)) == want)
                        {
                            seen.insert(nbk);
                            q.pushBack(nb);
                        }
                    }
                }
                if (j.trace)
                {
                    // (fluidprop, `trace`) a pool's whole size (too big: worked out to the end to say how big)
                    char line[160];
                    q_snprintf(line,
                               sizeof(line),
                               "geomodwater: pool kind %d at (%d %d %d): %d cells%s\n",
                               want,
                               d.x,
                               d.y,
                               d.z,
                               static_cast<int>(q.size()),
                               static_cast<int>(q.size()) > maxPoolCells ? " (too big: a source)" : "");
                    j.notes += line;
                    overflow |= static_cast<int>(q.size()) > maxPoolCells;
                }
                if (overflow || q.empty())
                {
                    for (const glm::ivec3& c : q)
                    {
                        cellToPool.emplace(keyOf(c.x, c.y, c.z), -1);
                    }
                    return -1;
                }
                const int idx = static_cast<int>(pools.size());
                PoolInfo  pi;
                pi.baseSrc = baseSrc;
                pi.finite  = true;
                pi.cells   = ZA_MOVE(q);
                for (const glm::ivec3& c : pi.cells)
                {
                    const za::U64 ck = keyOf(c.x, c.y, c.z);
                    cellToPool.emplace(ck, idx);
                    j.promotedPool.insert(ck);
                    j.promoLo = glm::min(j.promoLo, glm::dvec3{c} * cell);
                    j.promoHi = glm::max(j.promoHi, (glm::dvec3{c} + 1.0) * cell);
                }
                pools.pushBack(ZA_MOVE(pi));
                return idx;
            }
            return -1;
        };

        za::Vector<AirSeed> infiniteSeeds;
        for (const AirSeed& as : allAirSeeds)
        {
            const int pid = poolForBreach(as.breach, as.src);
            if (pid < 0)
            {
                infiniteSeeds.pushBack(as);
            }
            else
            {
                PoolInfo& pi = pools[static_cast<za::SizeT>(pid)];
                pi.maxCapZ   = za::max(pi.maxCapZ, as.capZ);
            }
        }
        for (const CarvedGroup& cg : carvedGroups)
        {
            const int pid = poolForBreach(cg.breach, cg.src);
            if (pid < 0)
            {
                continue;
            }
            PoolInfo& pi = pools[static_cast<za::SizeT>(pid)];
            const int capZ = static_cast<int>(za::floor((j.sources[static_cast<za::SizeT>(cg.src)].level - below) / cell));
            pi.maxCapZ = za::max(pi.maxCapZ, capZ);
            for (const glm::ivec3& c : cg.cells)
            {
                pi.carvedCells.pushBack(c);
            }
        }
        if (j.trace)
        {
            char line[160];
            q_snprintf(line,
                       sizeof(line),
                       "geomodwater: airSeeds %d infinite %d carvedGroups %d pools %d\n",
                       static_cast<int>(allAirSeeds.size()),
                       static_cast<int>(infiniteSeeds.size()),
                       static_cast<int>(carvedGroups.size()),
                       static_cast<int>(pools.size()));
            j.notes += line;
        }
        // Build unified finite-volume basins from promoted BSP pools + Toolgun liquid injections.
        struct Drop
        {
            glm::ivec3 start{0};
            int        endZ = 0;
            glm::dvec2 dir{0.0};
            int        pour = -1;    // (pourfalls) the pour whose water it is (its index), -1: a pool's
            bool       own  = false; // ... its fall from where it is poured (else over an edge on its way)
        };
        // (pourfalls) A cell the water comes to, and the pour it came from (-1: a pool's): a fall is told from the
        // others of its basin by it, two pours' puddles run together being one basin.
        struct Wet : glm::ivec3
        {
            int pour = -1;
        };
        struct Basin
        {
            int                    contents    = CONTENTS_WATER;
            int                    baseSrc     = 0;
            int                    volume      = 0;
            int                    maxCapZ     = -(1 << 20);
            double                 origLevel   = 0.0;  // no higher than this (a pour in it: no such height)
            double                 poolLevel   = -1e9; // the map's surface of its pools, the highest (none: a pour's)
            double                 eqLevel     = 0.0;
            bool                   isInjection = false;
            bool                   merged      = false;
            int                    injectIdx   = -1;
            int                    poolMinZ    = 1 << 20;
            glm::ivec2             poolLoXY{1 << 20}, poolHiXY{-(1 << 20)};
            za::Vector<glm::ivec3> carvedCells;
            za::Vector<Wet>        seeds;
            za::Vector<glm::ivec3> filledCells;
            za::Vector<double>     levels; // (fluidprop) each filled cell's surface (its body's: fillBasin)
            za::Vector<Drop>       drops;
        };
        za::Vector<Basin> basins;
        for (PoolInfo& pi : pools)
        {
            if (!pi.finite)
            {
                continue;
            }
            // (fluidprop) A finite pool's whole volume poured back in from its own floor, filling the pool and what its
            // breaches open to layer by layer from the bottom up: a layer that meets a way down (a breach's lip, a hole
            // in the floor, a crater, the map's air beside it) sends the water down there first, so the pool keeps
            // what lies under its lowest way out, finds every way out at its height (the second breach as the first,
            // in either order) and gives the rest away. Before: the cells under the lowest breach were kept as they
            // were and the rest poured in at every breach at once, so a pool's water under one breach's lip ran out
            // of another's while a way out lower down (a hole into the map's air beside it) was never met.
            const Source& base = j.sources[static_cast<za::SizeT>(pi.baseSrc)];
            Basin         b;
            b.contents    = base.contents;
            b.baseSrc     = pi.baseSrc;
            b.origLevel   = base.level;
            b.poolLevel   = base.level;
            b.carvedCells = ZA_MOVE(pi.carvedCells);
            for (const glm::ivec3& c : pi.cells)
            {
                b.poolMinZ = za::min(b.poolMinZ, c.z);
                b.poolLoXY = glm::min(b.poolLoXY, glm::ivec2{c.x, c.y});
                b.poolHiXY = glm::max(b.poolHiXY, glm::ivec2{c.x, c.y});
            }
            b.maxCapZ = za::max(pi.maxCapZ, static_cast<int>(za::floor((base.level - 0.01) / cell)));
            b.volume  = static_cast<int>(pi.cells.size());
            for (const glm::ivec3& c : pi.cells)
            {
                if (c.z == b.poolMinZ)
                {
                    b.seeds.pushBack(Wet{c, -1});
                }
            }
            basins.pushBack(ZA_MOVE(b));
        }
        for (za::SizeT ii = 0; ii < j.injections.size(); ++ii)
        {
            const Injection& inj = j.injections[ii];
            if (inj.volume <= 0)
            {
                continue;
            }
            Source look;
            look.contents = inj.contents;
            lookOfKind(world, inj.contents, look);
            const double initLevel = (inj.seed.z + 1) * cell;
            const int    srcIdx    = sourceAt(j, middleOf(inj.seed), inj.contents, initLevel, &look);
            Basin        b;
            b.contents    = inj.contents;
            b.baseSrc     = srcIdx;
            b.volume      = inj.volume;
            b.maxCapZ     = 4096;
            b.origLevel   = 1e9;
            b.isInjection = true;
            b.injectIdx   = static_cast<int>(ii);
            b.seeds.pushBack(Wet{inj.seed, static_cast<int>(ii)});
            basins.pushBack(ZA_MOVE(b));
        }

        // Gravity-first finite-volume water-fill helper (shared across all basins).
        ankerl::unordered_dense::map<za::U64, za::U8> basePassCache;
        // (fluidreact) cells set solid by a reaction this working out (the obsidian to come): no basin fills them
        ankerl::unordered_dense::set<za::U64> reactBlocked;
        const auto                            fillBasin = [&](Basin& b)
        {
            b.filledCells.clear();
            b.drops.clear();
            if (b.volume <= 0 || b.seeds.empty())
            {
                return;
            }
            const int budget    = za::min(maxAirCells, maxCells - static_cast<int>(j.cells.size()));
            const int maxReachZ = b.maxCapZ;
            ankerl::unordered_dense::set<za::U64>              filled;
            ankerl::unordered_dense::map<int, za::Vector<Wet>> buckets;
            int                                                minZ = 1 << 20, maxZ = -(1 << 20);
            const auto                                         passable = [&](const glm::ivec3& c) -> bool
            {
                if (c.z > maxReachZ)
                {
                    return false;
                }
                const za::U64 k = keyOf(c.x, c.y, c.z);
                if (!reactBlocked.empty() && reactBlocked.find(k) != reactBlocked.end())
                {
                    return false;
                }
                if (j.promotedPool.find(k) != j.promotedPool.end())
                {
                    // (fluidreact) never into a pool of the liquid it reacts with (lava's for water or slime, theirs
                    // for lava): they meet at its edge, where obsidian sets
                    const auto pit = cellToPool.find(k);
                    if (pit != cellToPool.end() && pit->second >= 0 &&
                        reacts(b.contents,
                               j.sources[static_cast<za::SizeT>(pools[static_cast<za::SizeT>(pit->second)].baseSrc)].contents))
                    {
                        return false;
                    }
                    // (reviewrest) else as any open cell, a pool's under this one too: emptied, water from over
                    // it falls through it; full, the two basins touch and merge below. Before, no basin went
                    // under its own pool's floor there: the water hung at the emptied pool's old surface.
                    return !inPiece(j.pieces, middleOf(c));
                }
                const auto cit = basePassCache.find(k);
                if (cit != basePassCache.end())
                {
                    return cit->second != 0;
                }
                const glm::dvec3 m  = middleOf(c);
                const int        cc = compiledAt(world, m);
                const bool       ok = (cc == CONTENTS_EMPTY && !inPiece(j.pieces, m)) || openIn(j, m, cc);
                basePassCache.emplace(k, static_cast<za::U8>(ok ? 1 : 0));
                return ok;
            };
            const auto blockedBetween = [&](const glm::ivec3& a, const glm::ivec3& b) -> bool
            {
                const glm::dvec3 mid = (middleOf(a) + middleOf(b)) * 0.5;
                return inPiece(j.pieces, mid);
            };
            const auto dropToFloor = [&](Wet c, const glm::dvec2& flowDir = glm::dvec2{0.0}, bool own = false) -> Wet
            {
                const glm::ivec3 start = c;
                for (int steps = 0; steps < 512; ++steps)
                {
                    const glm::ivec3 below{c.x, c.y, c.z - 1};
                    const za::U64    bk = keyOf(below.x, below.y, below.z);
                    if (filled.find(bk) != filled.end() || blockedBetween(c, below) || !passable(below))
                    {
                        break;
                    }
                    c.z = below.z;
                }
                if (start.z - c.z >= 1 && b.drops.size() < 96)
                {
                    b.drops.pushBack(Drop{start, c.z, flowDir, c.pour, own});
                }
                return c;
            };
            const auto pushSeed = [&](const Wet& c)
            {
                if (c.z > maxReachZ || filled.find(keyOf(c.x, c.y, c.z)) != filled.end())
                {
                    return;
                }
                buckets[c.z].pushBack(c);
                minZ = za::min(minZ, c.z);
                maxZ = za::max(maxZ, c.z);
            };
            for (const Wet& s : b.seeds)
            {
                if (passable(s))
                {
                    pushSeed(dropToFloor(s, glm::dvec2{0.0}, true));
                }
                else if (b.isInjection)
                {
                    for (int n = 0; n < 6; ++n)
                    {
                        Wet d = s;
                        d[n >> 1] += (n & 1) ? -1 : 1;
                        if (passable(d))
                        {
                            pushSeed(dropToFloor(d, glm::dvec2{0.0}, true));
                            break;
                        }
                    }
                }
            }
            int                                   rem       = b.volume;
            za::SizeT                             lastStart = 0; // (fluidprop) the last layer's first filled cell
            double                                eqLevel   = minZ * cell;
            int                                   curZ      = minZ;
            za::Vector<Wet>                       seedsQ, supportedSeeds, layer;
            ankerl::unordered_dense::set<za::U64> inLayer;
            while (rem > 0 && static_cast<int>(b.filledCells.size()) < budget)
            {
                while (curZ <= maxZ)
                {
                    const auto bit = buckets.find(curZ);
                    if (bit != buckets.end() && !bit->second.empty())
                    {
                        break;
                    }
                    ++curZ;
                }
                if (curZ > maxZ)
                {
                    break;
                }
                seedsQ = ZA_MOVE(buckets[curZ]);
                buckets[curZ].clear();
                supportedSeeds.clear();
                layer.clear();
                inLayer.clear();
                bool droppedLower = false;
                // (fluidprop) The water walks this layer only as far as it can still wet as a film minFilm deep (the
                // cells nearest where it came in first): a hole farther than that is out of its reach, so a small
                // pour stays a puddle and does not run across the whole floor into any hole on it (fluidbug2).
                const za::SizeT reachCap = static_cast<za::SizeT>(static_cast<double>(rem) / minFilm) + 1;
                for (const Wet& s : seedsQ)
                {
                    const za::U64 sk = keyOf(s.x, s.y, s.z);
                    if (filled.find(sk) != filled.end() || inLayer.find(sk) != inLayer.end())
                    {
                        continue;
                    }
                    Wet below = s;
                    --below.z;
                    const za::U64 bk = keyOf(below.x, below.y, below.z);
                    if (filled.find(bk) == filled.end() && !blockedBetween(s, below) && passable(below))
                    {
                        pushSeed(dropToFloor(below));
                        droppedLower = true;
                        continue;
                    }
                    supportedSeeds.pushBack(s);
                    inLayer.insert(sk);
                    layer.pushBack(s);
                }
                for (za::SizeT head = 0;
                     head < layer.size() && static_cast<int>(b.filledCells.size() + layer.size()) < budget;
                     ++head)
                {
                    const Wet c = layer[head];
                    for (int n = 0; n < 4; ++n)
                    {
                        Wet d = c;
                        d[n >> 1] += (n & 1) ? -1 : 1;
                        const za::U64 dk = keyOf(d.x, d.y, d.z);
                        if (filled.find(dk) != filled.end() || inLayer.find(dk) != inLayer.end() ||
                            blockedBetween(c, d) || !passable(d))
                        {
                            continue;
                        }
                        Wet below = d;
                        --below.z;
                        const za::U64 bk = keyOf(below.x, below.y, below.z);
                        if (filled.find(bk) == filled.end() && !blockedBetween(d, below) && passable(below))
                        {
                            const glm::dvec2 fdir{static_cast<double>(d.x - c.x), static_cast<double>(d.y - c.y)};
                            pushSeed(dropToFloor(below, fdir));
                            droppedLower = true;
                            continue;
                        }
                        if (layer.size() >= reachCap)
                        {
                            continue;
                        }
                        inLayer.insert(dk);
                        layer.pushBack(d);
                    }
                }
                if (droppedLower)
                {
                    for (const Wet& s : supportedSeeds)
                    {
                        buckets[curZ].pushBack(s);
                    }
                    curZ = minZ;
                    continue;
                }
                if (layer.empty())
                {
                    continue;
                }
                const int cnt = static_cast<int>(layer.size());
                if (cnt <= rem)
                {
                    rem -= cnt;
                    eqLevel   = (curZ + 1) * cell;
                    lastStart = b.filledCells.size();
                    for (const glm::ivec3& c : layer)
                    {
                        filled.insert(keyOf(c.x, c.y, c.z));
                        b.filledCells.pushBack(c);
                    }
                    if (curZ + 1 <= maxReachZ)
                    {
                        for (const Wet& c : layer)
                        {
                            Wet above = c;
                            ++above.z;
                            const za::U64 ak = keyOf(above.x, above.y, above.z);
                            if (filled.find(ak) == filled.end() && !blockedBetween(c, above) && passable(above))
                            {
                                pushSeed(above);
                            }
                        }
                    }
                }
                else
                {
                    // (fluidprop) The last layer part full: spread over all of it while that leaves a film at least
                    // minFilm deep; less water than that makes a puddle round where it came in (the layer's cells in
                    // the order the water reached them), not a film over the whole floor (a little water on a big
                    // floor covered all of it: his fluidbug2).
                    const double frac = static_cast<double>(rem) / static_cast<double>(cnt);
                    const int take = frac >= minFilm
                                         ? cnt
                                         : za::clamp(static_cast<int>(static_cast<double>(rem) / minFilm + 0.5), 1, cnt);
                    eqLevel   = curZ * cell + za::max(frac, minFilm) * cell;
                    lastStart = b.filledCells.size();
                    for (int i = 0; i < take; ++i)
                    {
                        const glm::ivec3& c = layer[static_cast<za::SizeT>(i)];
                        filled.insert(keyOf(c.x, c.y, c.z));
                        b.filledCells.pushBack(c);
                    }
                    rem = 0;
                }
            }
            b.eqLevel = b.isInjection ? eqLevel : za::min(eqLevel, b.origLevel);
            // (fluidprop) Each body of the water its own surface: the one the last layer reached stands at eqLevel;
            // one the water left for a way down at its top (a pool under its breach's lip, a crater filled on the
            // way) stays full to its top layer. Before, every cell took eqLevel: a pool held under a lip by a lower
            // room's flood showed that room's level, under its own cells (empty, its water gone).
            // (lastStart on: the last layer's cells)
            b.levels.clear();
            b.levels.resize(b.filledCells.size(), b.eqLevel);
            ankerl::unordered_dense::map<za::U64, int> index;
            for (za::SizeT i = 0; i < b.filledCells.size(); ++i)
            {
                const glm::ivec3& c = b.filledCells[i];
                index.emplace(keyOf(c.x, c.y, c.z), static_cast<int>(i));
            }
            za::Vector<za::U8> seen;
            seen.resize(b.filledCells.size(), 0);
            za::Vector<int> comp;
            for (za::SizeT i = 0; i < b.filledCells.size(); ++i)
            {
                if (seen[i])
                {
                    continue;
                }
                comp.clear();
                comp.pushBack(static_cast<int>(i));
                seen[i]      = 1;
                int  topZ    = b.filledCells[i].z;
                bool hasLast = false;
                for (za::SizeT h = 0; h < comp.size(); ++h)
                {
                    const glm::ivec3 c = b.filledCells[static_cast<za::SizeT>(comp[h])];
                    topZ               = za::max(topZ, c.z);
                    hasLast |= static_cast<za::SizeT>(comp[h]) >= lastStart;
                    for (int n = 0; n < 6; ++n)
                    {
                        glm::ivec3 d = c;
                        d[n >> 1] += (n & 1) ? -1 : 1;
                        const auto it = index.find(keyOf(d.x, d.y, d.z));
                        if (it != index.end() && !seen[static_cast<za::SizeT>(it->second)] && !blockedBetween(c, d))
                        {
                            seen[static_cast<za::SizeT>(it->second)] = 1;
                            comp.pushBack(it->second);
                        }
                    }
                }
                if (!hasLast)
                {
                    const double full = b.isInjection ? (topZ + 1) * cell : za::min((topZ + 1) * cell, b.origLevel);
                    for (const int k : comp)
                    {
                        b.levels[static_cast<za::SizeT>(k)] = full;
                    }
                }
            }
        };

        for (Basin& b : basins)
        {
            fillBasin(b);
        }
        if (j.trace)
        {
            for (const Basin& b : basins)
            {
                glm::ivec3 slo{1 << 20}, shi{-(1 << 20)};
                for (const glm::ivec3& s : b.seeds)
                {
                    slo = glm::min(slo, s);
                    shi = glm::max(shi, s);
                }
                char line[320];
                q_snprintf(line,
                           sizeof(line),
                           "geomodwater: basin kind %d inj %d vol %d floor %d maxCapZ %d orig %.1f eq %.1f "
                           "filled %d seeds %d (%d %d %d)..(%d %d %d) carved %d drops %d\n",
                           b.contents,
                           b.isInjection ? 1 : 0,
                           b.volume,
                           b.isInjection ? 0 : b.poolMinZ,
                           b.maxCapZ,
                           b.origLevel,
                           b.eqLevel,
                           static_cast<int>(b.filledCells.size()),
                           static_cast<int>(b.seeds.size()),
                           slo.x,
                           slo.y,
                           slo.z,
                           shi.x,
                           shi.y,
                           shi.z,
                           static_cast<int>(b.carvedCells.size()),
                           static_cast<int>(b.drops.size()));
                j.notes += line;
            }
        }

        // Resolve same-liquid merges and Water+Slime -> Slime reactions across touching basins.
        // (one merge a pass, until none touch: at most all the basins into one)
        for (za::SizeT pass = 0; pass < basins.size(); ++pass)
        {
            ankerl::unordered_dense::map<za::U64, int> owner;
            for (int bi = 0; bi < static_cast<int>(basins.size()); ++bi)
            {
                if (basins[static_cast<za::SizeT>(bi)].merged)
                {
                    continue;
                }
                for (const glm::ivec3& c : basins[static_cast<za::SizeT>(bi)].filledCells)
                {
                    owner.emplace(keyOf(c.x, c.y, c.z), bi);
                }
            }
            bool anyMerged = false;
            for (int bi = 0; bi < static_cast<int>(basins.size()) && !anyMerged; ++bi)
            {
                Basin& ba = basins[static_cast<za::SizeT>(bi)];
                if (ba.merged)
                {
                    continue;
                }
                for (const glm::ivec3& c : ba.filledCells)
                {
                    int hit = -1;
                    for (int n = -1; n < 6 && hit < 0; ++n)
                    {
                        glm::ivec3 d = c;
                        if (n >= 0)
                        {
                            d[n >> 1] += (n & 1) ? -1 : 1;
                        }
                        const auto oit = owner.find(keyOf(d.x, d.y, d.z));
                        // (fluidprop) not through a thin wall between the two cells (fillBasin's blockedBetween)
                        if (oit != owner.end() && oit->second != bi && !basins[static_cast<za::SizeT>(oit->second)].merged &&
                            (n < 0 || !inPiece(j.pieces, (middleOf(c) + middleOf(d)) * 0.5)))
                        {
                            const int ko = basins[static_cast<za::SizeT>(oit->second)].contents;
                            if (ko == ba.contents || (ba.contents == CONTENTS_WATER && ko == CONTENTS_SLIME) ||
                                (ba.contents == CONTENTS_SLIME && ko == CONTENTS_WATER))
                            {
                                hit = oit->second;
                            }
                        }
                    }
                    if (hit >= 0)
                    {
                        // Slime always wins over Water; otherwise merge `hit` into `bi`.
                        int dst = bi, src = hit;
                        if (basins[static_cast<za::SizeT>(src)].contents == CONTENTS_SLIME &&
                            basins[static_cast<za::SizeT>(dst)].contents == CONTENTS_WATER)
                        {
                            za::genericSwap(dst, src);
                        }
                        Basin& bd = basins[static_cast<za::SizeT>(dst)];
                        Basin& bs = basins[static_cast<za::SizeT>(src)];
                        bd.volume += bs.volume;
                        bd.maxCapZ   = za::max(bd.maxCapZ, bs.maxCapZ);
                        bd.origLevel = za::max(bd.origLevel, bs.origLevel);
                        bd.poolLevel = za::max(bd.poolLevel, bs.poolLevel);
                        bd.isInjection &= bs.isInjection;
                        for (const glm::ivec3& cc : bs.carvedCells)
                        {
                            bd.carvedCells.pushBack(cc);
                        }
                        for (const Wet& s : bs.seeds)
                        {
                            bd.seeds.pushBack(s);
                        }
                        bs.merged = true;
                        fillBasin(bd);
                        anyMerged = true;
                        break;
                    }
                }
            }
            if (!anyMerged)
            {
                break;
            }
        }

        // (fluidreact) Where water or slime meets lava, obsidian seals them: neither flows into the other's basin. The
        // touching cells (the reacting basins' filled cells, and the map's own unpromoted liquid beside
        // them) are each labelled by the liquid reaching it first from its own pool. Where the two met through a carved
        // opening (a blasted wall or floor between them: carved cells joining the lava's side to the cool one's, with
        // no air of the one meeting the other's), the opening's cells up to the liquids' surface become obsidian: a
        // plug in the hole, each pool keeping its own cells, volume and level. Met in the open (a poured liquid, both
        // in one air space), the contact cells do (the lava's, else the cool one's; never a pool's own). The basins
        // then fill again around it until no contact is left; a later blast through the plug is sealed the same way.
        ankerl::unordered_dense::set<za::U64> obsidianSet;
        za::Vector<glm::ivec3>                obsidianCells;
        za::Vector<int>                       consumed;
        consumed.assign(j.injections.size(), 0);
        const auto sideOf = [](int k) -> za::U8
        {
            return k == CONTENTS_LAVA ? 1 : k == CONTENTS_WATER || k == CONTENTS_SLIME ? 2 : 0;
        };
        const auto cutBetween = [&](const glm::ivec3& a, const glm::ivec3& b)
        { return inPiece(j.pieces, (middleOf(a) + middleOf(b)) * 0.5); };
        // (reviewrest) Nothing reacts without both sides: the basins' liquids, then the map's own beside them.
        za::U8 sides = 0;
        for (const Basin& b : basins)
        {
            sides |= b.merged || b.filledCells.empty() ? 0 : sideOf(b.contents);
        }
        for (int i = 1; i <= world->numleafs && (sides == 1 || sides == 2); ++i)
        {
            sides |= sideOf(worldtrace::liquidKind(world->leafs[i].contents));
        }
        const int rpasses = sides == 3 ? 3 : 0;
        if (j.trace)
        {
            for (const Basin& b : basins)
            {
                j.react[0] += !b.merged && sideOf(b.contents) == 1 ? 1 : 0;
                j.react[1] += !b.merged && sideOf(b.contents) == 2 ? 1 : 0;
                if (b.merged || sideOf(b.contents) == 0 || b.filledCells.empty())
                {
                    continue;
                }
                glm::ivec3 lo{1 << 20}, hi{-(1 << 20)};
                for (const glm::ivec3& c : b.filledCells)
                {
                    lo = glm::min(lo, c);
                    hi = glm::max(hi, c);
                }
                char line[192];
                q_snprintf(line,
                           sizeof(line),
                           "[%s%s vol %d filled %d (%d %d %d)-(%d %d %d) level %.0f->%.0f] ",
                           b.contents == CONTENTS_LAVA ? "lava" : "cool",
                           b.isInjection ? " poured" : "",
                           b.volume,
                           static_cast<int>(b.filledCells.size()),
                           lo.x * 8,
                           lo.y * 8,
                           lo.z * 8,
                           hi.x * 8 + 8,
                           hi.y * 8 + 8,
                           hi.z * 8 + 8,
                           b.origLevel,
                           b.eqLevel);
                q_strlcat(j.reactWhy, line, sizeof(j.reactWhy));
            }
        }
        for (int rpass = 0; rpass < rpasses; ++rpass)
        {
            const bool said = j.trace && rpass == 0;
            struct RCell
            {
                za::U8 sides  = 0;     // the basins' sides filling it (1 lava, 2 cool)
                za::U8 label  = 0;     // the side reaching it first from its pool
                za::U8 reach  = 0;     // the sides reaching it through no carved cell
                bool   stock  = false; // the map's own liquid (no basin's)
                bool   pool   = false; // a pool's own cell (a liquid as compiled)
                bool   carved = false; // solid as compiled: a carved opening's
            };
            ankerl::unordered_dense::map<za::U64, RCell> region;
            za::Vector<glm::ivec3>                       rcells;
            za::Vector<glm::ivec3>                       srcs[2];
            double                                       topLevel = -1e30;
            const auto                                   add      = [&](const glm::ivec3& c, za::U8 side, bool stock)
            {
                const auto [it, fresh] = region.try_emplace(keyOf(c.x, c.y, c.z));
                if (fresh)
                {
                    const int was     = compiledAt(world, middleOf(c));
                    it->second.stock  = stock;
                    it->second.pool   = sideOf(was) != 0;
                    it->second.carved = was == CONTENTS_SOLID;
                    rcells.pushBack(c);
                }
                it->second.sides |= side;
            };
            for (const Basin& b : basins)
            {
                const za::U8 side = sideOf(b.contents);
                if (b.merged || side == 0 || b.filledCells.empty())
                {
                    continue;
                }
                if (!b.isInjection)
                {
                    topLevel = za::max(topLevel, za::max(b.poolLevel, b.eqLevel));
                }
                else
                {
                    srcs[side - 1].pushBack(b.filledCells[0]);
                }
                const auto addAll = [&](const za::Vector<glm::ivec3>& list)
                {
                    for (const glm::ivec3& c : list)
                    {
                        add(c, side, false);
                        if (!b.isInjection && j.promotedPool.find(keyOf(c.x, c.y, c.z)) != j.promotedPool.end() &&
                            compiledAt(world, middleOf(c)) == b.contents)
                        {
                            srcs[side - 1].pushBack(c);
                        }
                    }
                };
                addAll(b.filledCells);
            }
            // The map's own liquid of the other kind beside them (a stock pool: no basin of its own).
            for (za::SizeT i = 0, n = rcells.size(); i < n; ++i)
            {
                const glm::ivec3 c     = rcells[i];
                const za::U8     sides = region[keyOf(c.x, c.y, c.z)].sides;
                for (int m = 0; m < 6; ++m)
                {
                    glm::ivec3 d = c;
                    d[m >> 1] += (m & 1) ? -1 : 1;
                    const za::U64 dk = keyOf(d.x, d.y, d.z);
                    if (region.find(dk) != region.end() || j.promotedPool.find(dk) != j.promotedPool.end())
                    {
                        continue;
                    }
                    const za::U8 ds = sideOf(compiledAt(world, middleOf(d)));
                    if (ds != 0 && (sides & (3 - ds)) != 0 && !cutBetween(c, d))
                    {
                        add(d, ds, true);
                        srcs[ds - 1].pushBack(d);
                    }
                }
            }
            if (said)
            {
                j.react[2] = static_cast<int>(rcells.size());
                j.react[3] = static_cast<int>(srcs[0].size() * 100000 + srcs[1].size());
            }
            if (srcs[0].empty() || srcs[1].empty())
            {
                break;
            }
            // Each cell's first liquid (both from their pools at once), then each side's reach through no carved cell.
            // (`bit` 0: the labels, through any cell; else that side's reach, through no carved one)
            za::Vector<glm::ivec3> q;
            const auto             spread = [&](za::U8 bit)
            {
                for (za::SizeT qi = 0; qi < q.size(); ++qi)
                {
                    const glm::ivec3 c = q[qi];
                    const za::U8     l = bit != 0 ? bit : region[keyOf(c.x, c.y, c.z)].label;
                    for (int m = 0; m < 6; ++m)
                    {
                        glm::ivec3 d = c;
                        d[m >> 1] += (m & 1) ? -1 : 1;
                        const auto it = region.find(keyOf(d.x, d.y, d.z));
                        if (it == region.end() || (bit != 0 ? (it->second.reach & bit) : it->second.label) != 0 ||
                            (bit != 0 && it->second.carved) || cutBetween(c, d))
                        {
                            continue;
                        }
                        if (bit != 0)
                        {
                            it->second.reach |= bit;
                        }
                        else
                        {
                            it->second.label = l;
                        }
                        q.pushBack(d);
                    }
                }
            };
            for (int s = 0; s < 2; ++s)
            {
                for (const glm::ivec3& c : srcs[s])
                {
                    RCell& rc = region[keyOf(c.x, c.y, c.z)];
                    if (rc.label == 0)
                    {
                        rc.label = static_cast<za::U8>(s + 1);
                        q.pushBack(c);
                    }
                }
            }
            spread(0);
            for (int s = 0; s < 2; ++s)
            {
                const za::U8 bit = static_cast<za::U8>(s + 1);
                q.clear();
                for (const glm::ivec3& c : srcs[s])
                {
                    RCell& rc = region[keyOf(c.x, c.y, c.z)];
                    if (!rc.carved && (rc.reach & bit) == 0)
                    {
                        rc.reach |= bit;
                        q.pushBack(c);
                    }
                }
                spread(bit);
            }
            // The contacts: a lava cell beside a cool one.
            za::Vector<glm::ivec3> made;
            const auto             solidify = [&](const glm::ivec3& c)
            {
                const za::U64 k = keyOf(c.x, c.y, c.z);
                if (obsidianSet.insert(k).second)
                {
                    obsidianCells.pushBack(c);
                    reactBlocked.insert(k);
                    made.pushBack(c);
                }
            };
            za::Vector<glm::ivec3> contactA, contactB;
            bool                   open = false;
            for (const glm::ivec3& a : rcells)
            {
                const RCell& ra = region[keyOf(a.x, a.y, a.z)];
                if (ra.label != 1)
                {
                    continue;
                }
                for (int m = 0; m < 6; ++m)
                {
                    glm::ivec3 d = a;
                    d[m >> 1] += (m & 1) ? -1 : 1;
                    const auto it = region.find(keyOf(d.x, d.y, d.z));
                    if (it == region.end() || it->second.label != 2 || cutBetween(a, d))
                    {
                        continue;
                    }
                    contactA.pushBack(a);
                    contactB.pushBack(d);
                    open = open || ((ra.reach & 1) != 0 && (it->second.reach & 2) != 0);
                }
            }
            if (said)
            {
                j.react[4] = static_cast<int>(contactA.size()) * (open ? -1 : 1);
                for (const auto& [rk, r] : region)
                {
                    if (r.label == 1)
                    {
                        const glm::ivec3 rc{static_cast<int>((rk >> 32) & 0xffffu) - 32768,
                                            static_cast<int>((rk >> 16) & 0xffffu) - 32768,
                                            static_cast<int>(rk & 0xffffu) - 32768};
                        for (int m = 0; m < 6; ++m)
                        {
                            glm::ivec3 d = rc;
                            d[m >> 1] += (m & 1) ? -1 : 1;
                            const auto it = region.find(keyOf(d.x, d.y, d.z));
                            j.react[6] += it != region.end() && it->second.label == 2 ? 1 : 0;
                        }
                    }
                    j.react[7] += r.label == 1 ? 1 : 0;
                    j.react[8] += r.label == 2 ? 1 : 0;
                }
            }
            if (contactA.empty())
            {
                break;
            }
            // A carved opening between them: plugged (its cells joined through carved ones, next to both sides' reach).
            const int topZ = topLevel > -1e29 ? static_cast<int>(za::floor((topLevel - 0.01) / cell)) : -(1 << 20);
            ankerl::unordered_dense::set<za::U64> seen;
            for (const glm::ivec3& start : rcells)
            {
                const za::U64 sk = keyOf(start.x, start.y, start.z);
                if (!region[sk].carved || seen.find(sk) != seen.end())
                {
                    continue;
                }
                za::Vector<glm::ivec3> comp;
                comp.pushBack(start);
                seen.insert(sk);
                za::U8 touches = 0;
                for (za::SizeT ci = 0; ci < comp.size(); ++ci)
                {
                    const glm::ivec3 c = comp[ci];
                    for (int m = 0; m < 6; ++m)
                    {
                        glm::ivec3 d = c;
                        d[m >> 1] += (m & 1) ? -1 : 1;
                        const za::U64 dk = keyOf(d.x, d.y, d.z);
                        const auto    it = region.find(dk);
                        if (it == region.end() || cutBetween(c, d))
                        {
                            continue;
                        }
                        if (!it->second.carved)
                        {
                            touches |= it->second.reach;
                        }
                        else if (seen.insert(dk).second)
                        {
                            comp.pushBack(d);
                        }
                    }
                }
                if (touches != 3)
                {
                    continue;
                }
                // ... with the rest of the opening up to the liquids' surface (to be flooded once the pool is back up).
                for (za::SizeT ci = 0; ci < comp.size() && comp.size() < 4096; ++ci)
                {
                    const glm::ivec3 c = comp[ci];
                    for (int m = 0; m < 6; ++m)
                    {
                        glm::ivec3 d = c;
                        d[m >> 1] += (m & 1) ? -1 : 1;
                        const za::U64 dk = keyOf(d.x, d.y, d.z);
                        if (d.z > topZ || region.find(dk) != region.end() || seen.find(dk) != seen.end() ||
                            cutBetween(c, d))
                        {
                            continue;
                        }
                        const glm::dvec3 dm = middleOf(d);
                        if (compiledAt(world, dm) == CONTENTS_SOLID && openIn(j, dm, CONTENTS_SOLID))
                        {
                            seen.insert(dk);
                            comp.pushBack(d);
                        }
                    }
                }
                for (const glm::ivec3& c : comp)
                {
                    solidify(c);
                }
            }
            // Met in the open (or through no opening found): the contact cells, the lava's unless a pool's own.
            if (open || made.empty())
            {
                for (za::SizeT i = 0; i < contactA.size(); ++i)
                {
                    const RCell& ra = region[keyOf(contactA[i].x, contactA[i].y, contactA[i].z)];
                    const RCell& rb = region[keyOf(contactB[i].x, contactB[i].y, contactB[i].z)];
                    if (open && !((ra.reach & 1) != 0 && (rb.reach & 2) != 0) && !made.empty())
                    {
                        continue;
                    }
                    if (!ra.stock && !ra.pool)
                    {
                        solidify(contactA[i]);
                    }
                    else if (!rb.stock && !rb.pool)
                    {
                        solidify(contactB[i]);
                    }
                    else
                    {
                        solidify(!ra.stock ? contactA[i] : contactB[i]);
                    }
                }
            }
            if (said)
            {
                j.react[5] = static_cast<int>(made.size());
            }
            if (made.empty())
            {
                break;
            }
            // The basins filled again around the obsidian (a poured liquid's volume less its cells that set).
            ankerl::unordered_dense::set<za::U64> madeSet;
            for (const glm::ivec3& c : made)
            {
                madeSet.insert(keyOf(c.x, c.y, c.z));
            }
            for (Basin& b : basins)
            {
                if (b.merged || sideOf(b.contents) == 0 || b.filledCells.empty())
                {
                    continue;
                }
                if (b.isInjection && b.injectIdx >= 0 && static_cast<za::SizeT>(b.injectIdx) < consumed.size())
                {
                    int lost = 0;
                    for (const glm::ivec3& c : b.filledCells)
                    {
                        lost += madeSet.find(keyOf(c.x, c.y, c.z)) != madeSet.end() ? 1 : 0;
                    }
                    lost = za::min(lost, b.volume);
                    consumed[static_cast<za::SizeT>(b.injectIdx)] += lost;
                    b.volume -= lost;
                }
                fillBasin(b);
            }
        }
        // Greedily merge obsidian cells into compact 3D boxes (at most obsidianBoxesMax a working out; any left set in
        // the next, the boxes made solid by then).
        constexpr za::SizeT obsidianBoxesMax = 32;
        constexpr int       obsidianSpan     = 64;
        if (!obsidianCells.empty())
        {
            ankerl::unordered_dense::set<za::U64> remObs = obsidianSet;
            for (const glm::ivec3& start : obsidianCells)
            {
                if (j.obsidianBoxes.size() >= obsidianBoxesMax)
                {
                    break;
                }
                const za::U64 sk = keyOf(start.x, start.y, start.z);
                if (remObs.find(sk) == remObs.end())
                {
                    continue;
                }
                int dx = 1, dy = 1, dz = 1;
                while (dx < obsidianSpan && remObs.find(keyOf(start.x + dx, start.y, start.z)) != remObs.end())
                {
                    ++dx;
                }
                while (dy < obsidianSpan)
                {
                    bool ok = true;
                    for (int ix = 0; ix < dx && ok; ++ix)
                    {
                        ok = remObs.find(keyOf(start.x + ix, start.y + dy, start.z)) != remObs.end();
                    }
                    if (!ok)
                    {
                        break;
                    }
                    ++dy;
                }
                while (dz < obsidianSpan)
                {
                    bool ok = true;
                    for (int iy = 0; iy < dy && ok; ++iy)
                    {
                        for (int ix = 0; ix < dx && ok; ++ix)
                        {
                            ok = remObs.find(keyOf(start.x + ix, start.y + iy, start.z + dz)) != remObs.end();
                        }
                    }
                    if (!ok)
                    {
                        break;
                    }
                    ++dz;
                }
                for (int iz = 0; iz < dz; ++iz)
                {
                    for (int iy = 0; iy < dy; ++iy)
                    {
                        for (int ix = 0; ix < dx; ++ix)
                        {
                            remObs.erase(keyOf(start.x + ix, start.y + iy, start.z + iz));
                        }
                    }
                }
                ObsidianBox ob;
                ob.lo = glm::dvec3{start} * cell;
                ob.hi = glm::dvec3{start.x + dx, start.y + dy, start.z + dz} * cell;
                j.obsidianBoxes.pushBack(ob);
            }
        }

        // Commit all active basins to j.cells (skipping cells that solidified into obsidian).
        j.consumedInject = ZA_MOVE(consumed);
        for (const Basin& b : basins)
        {
            if (b.merged || b.filledCells.empty())
            {
                continue;
            }
            const Source base  = j.sources[static_cast<za::SizeT>(b.baseSrc)];
            const int    eqSrc = za::fabs(b.eqLevel - base.level) < 0.01
                                     ? b.baseSrc
                                     : sourceAt(j, middleOf(b.filledCells[0]), b.contents, b.eqLevel, &base);
            // Cluster significant vertical drops into cohesive visual waterfall/pouring cascades.
            for (const Drop& dr : b.drops)
            {
                const glm::dvec3 topPos{middleOf(dr.start).x, middleOf(dr.start).y, (dr.start.z + 0.5) * cell};
                const double     botZ = dr.endZ * cell;
                if (topPos.z - botZ < 10.0)
                {
                    continue;
                }
                // (pourfalls) a pour's fall by its own pour, whatever its puddle has run into (a pool, another pour's)
                const bool pour       = dr.pour >= 0;
                const bool poured     = pour && j.injections[static_cast<za::SizeT>(dr.pour)].poured > 0;
                bool       mergedDrop = false;
                for (Cascade& c : j.cascades)
                {
                    if (c.source == eqSrc && c.injection == pour && c.poured == poured &&
                        za::fabs(c.top.z - topPos.z) <= 20.0 &&
                        glm::length(glm::dvec2{c.top.x - topPos.x, c.top.y - topPos.y}) <= 32.0)
                    {
                        c.top.x    = (c.top.x + topPos.x) * 0.5;
                        c.top.y    = (c.top.y + topPos.y) * 0.5;
                        c.top.z    = za::max(c.top.z, topPos.z);
                        c.zBot     = za::min(c.zBot, botZ);
                        c.width    = za::min(44.0, c.width + 4.0);
                        c.spill    = c.spill && !dr.own;
                        mergedDrop = true;
                        break;
                    }
                }
                constexpr za::SizeT cascadesMost = 12;
                if (!mergedDrop && poured && j.cascades.size() >= cascadesMost)
                {
                    // (the stream being poured is shown: one of a pour that has ended makes room)
                    for (za::SizeT i = 0; i < j.cascades.size(); ++i)
                    {
                        if (j.cascades[i].injection && !j.cascades[i].poured)
                        {
                            j.cascades[i] = j.cascades.back();
                            j.cascades.popBack();
                            break;
                        }
                    }
                }
                if (!mergedDrop && j.cascades.size() < cascadesMost)
                {
                    Cascade c;
                    c.top        = topPos;
                    c.zBot       = botZ;
                    c.width      = 14.0;
                    c.dir        = dr.dir;
                    c.source     = eqSrc;
                    c.duration   = pour ? 1.4 : riseSeconds + 1.4;
                    c.persistent = false;
                    c.injection  = pour;
                    c.spill      = !dr.own;
                    c.poured     = poured;
                    j.cascades.pushBack(c);
                }
            }
            const bool                            perCell = b.levels.size() == b.filledCells.size();
            ankerl::unordered_dense::set<za::U64> committed; // (the breaches' carved cells filled)
            int                                   lastSrc = eqSrc;
            double                                lastLvl = b.eqLevel;
            for (za::SizeT ci = 0; ci < b.filledCells.size(); ++ci)
            {
                const glm::ivec3& c = b.filledCells[ci];
                const za::U64     k = keyOf(c.x, c.y, c.z);
                // (fluidprop) the cell's body's surface (fillBasin's levels), its source found once a height
                const double lvl = perCell ? b.levels[ci] : b.eqLevel;
                if (za::fabs(lvl - lastLvl) >= 0.01)
                {
                    lastLvl = lvl;
                    lastSrc = za::fabs(lvl - b.eqLevel) < 0.01    ? eqSrc
                              : za::fabs(lvl - base.level) < 0.01 ? b.baseSrc
                                                                  : sourceAt(j, middleOf(c), b.contents, lvl, &base);
                }
                const int  src      = lastSrc;
                const auto existing = j.cells.find(k);
                const bool wasPool  = j.promotedPool.find(k) != j.promotedPool.end();
                if (existing != j.cells.end() && !existing->second.air)
                {
                    existing->second.source = static_cast<za::U16>(src);
                    committed.insert(k);
                    continue;
                }
                Cell fc;
                fc.source    = static_cast<za::U16>(src);
                fc.air       = true;
                fc.fromPool  = wasPool;
                fc.origLevel = 0.0f;
                if (wasPool)
                {
                    // (its own pool's surface: another pool, or a pour, may have joined the basin)
                    const auto pit = cellToPool.find(k);
                    fc.origLevel   = static_cast<float>(
                        pit != cellToPool.end() && pit->second >= 0
                            ? j.sources[static_cast<za::SizeT>(pools[static_cast<za::SizeT>(pit->second)].baseSrc)].level
                            : b.poolLevel);
                }
                j.cells[k] = fc;
                j.lo       = glm::min(j.lo, glm::dvec3{c} * cell);
                j.hi       = glm::max(j.hi, (glm::dvec3{c} + 1.0) * cell);
            }
            // (fluidprop) The breaches' carved cells the water did not fill are dry (the filled took their body's
            // level above; before, every carved cell under eqLevel took eqSrc, the rest went).
            for (const glm::ivec3& cc : b.carvedCells)
            {
                const za::U64 ck = keyOf(cc.x, cc.y, cc.z);
                const auto    it = j.cells.find(ck);
                if (it == j.cells.end() || it->second.air || it->second.lid || committed.find(ck) != committed.end())
                {
                    continue;
                }
                j.cells.erase(it);
            }
            // If an upper promoted pool emptied completely into a lower basin (e.g. floor breach), emit a visual
            // DrainSheet so the upper water surface smoothly lowers to its floor instead of vanishing in 1 frame.
            if (!b.isInjection && b.poolMinZ < (1 << 19) && b.eqLevel < b.poolMinZ * cell + 0.5 &&
                base.level > b.poolMinZ * cell + 2.0 && b.poolLoXY.x <= b.poolHiXY.x)
            {
                DrainSheet ds;
                ds.w      = rect(b.poolLoXY.x * cell,
                                 b.poolLoXY.y * cell,
                                 (b.poolHiXY.x + 1) * cell,
                                 (b.poolHiXY.y + 1) * cell,
                                 base.level);
                ds.zStart = base.level;
                ds.zEnd   = b.poolMinZ * cell;
                ds.source = eqSrc;
                j.drainSheets.pushBack(ZA_MOVE(ds));
            }
        }

        // Fallback for non-finite pools (oceans/rivers > maxPoolCells): Step 1 infinite-source FIFO flood.
        if (!infiniteSeeds.empty() && j.cells.size() < static_cast<za::SizeT>(maxCells))
        {
            struct Bucket
            {
                za::Vector<glm::ivec3> q;
                za::SizeT              head = 0;
            };
            struct AirState
            {
                int cap = 0;
                int src = 0;
            };
            const int budget = za::min(maxAirCells, maxCells - static_cast<int>(j.cells.size()));
            ankerl::unordered_dense::map<za::U64, AirState> airState;
            ankerl::unordered_dense::map<int, Bucket>       buckets;
            int                                             minZ = 1 << 20, maxZ = -(1 << 20);
            const auto                                      pushAir = [&](const glm::ivec3& c, int cap, int baseSrc)
            {
                if (c.z > cap)
                {
                    return;
                }
                const za::U64 k   = keyOf(c.x, c.y, c.z);
                const auto    cit = j.cells.find(k);
                if (cit != j.cells.end() && !cit->second.air)
                {
                    return;
                }
                const auto it = airState.find(k);
                if (it != airState.end() && it->second.cap >= cap)
                {
                    return;
                }
                airState[k] = AirState{cap, baseSrc};
                buckets[c.z].q.pushBack(c);
                minZ = za::min(minZ, c.z);
                maxZ = za::max(maxZ, c.z);
            };
            for (const AirSeed& as : infiniteSeeds)
            {
                pushAir(as.c, as.capZ, as.src);
            }
            int airCount = 0;
            int curZ     = minZ;
            while (airCount < budget)
            {
                while (curZ <= maxZ)
                {
                    const auto bit = buckets.find(curZ);
                    if (bit != buckets.end() && bit->second.head < bit->second.q.size())
                    {
                        break;
                    }
                    ++curZ;
                }
                if (curZ > maxZ)
                {
                    break;
                }
                Bucket&          b   = buckets[curZ];
                const glm::ivec3 c   = b.q[b.head++];
                const za::U64    k   = keyOf(c.x, c.y, c.z);
                const auto       sit = airState.find(k);
                if (sit == airState.end())
                {
                    continue;
                }
                const int     cap      = sit->second.cap;
                const int     baseSrc  = sit->second.src;
                const Source& base     = j.sources[static_cast<za::SizeT>(baseSrc)];
                const double  airLevel = za::min((cap + 1) * cell, base.level);
                const int     airSrc   = za::fabs(airLevel - base.level) < 0.01
                                             ? baseSrc
                                             : sourceAt(j, middleOf(c), base.contents, airLevel, &base);
                const auto    existing = j.cells.find(k);
                if (existing == j.cells.end())
                {
                    Cell fc;
                    fc.source  = static_cast<za::U16>(airSrc);
                    fc.air     = true;
                    j.cells[k] = fc;
                    ++airCount;
                    j.lo = glm::min(j.lo, glm::dvec3{c} * cell);
                    j.hi = glm::max(j.hi, (glm::dvec3{c} + 1.0) * cell);
                }
                else if (existing->second.air)
                {
                    existing->second.source = static_cast<za::U16>(airSrc);
                }
                for (int n = 0; n < 6; ++n)
                {
                    glm::ivec3 d = c;
                    d[n >> 1] += (n & 1) ? -1 : 1;
                    if (d.z > cap)
                    {
                        continue;
                    }
                    const za::U64 dk  = keyOf(d.x, d.y, d.z);
                    const auto    cit = j.cells.find(dk);
                    if (cit != j.cells.end() && !cit->second.air)
                    {
                        continue;
                    }
                    const auto dit = airState.find(dk);
                    if (dit != airState.end() && dit->second.cap >= cap)
                    {
                        continue;
                    }
                    const glm::dvec3 dm = middleOf(d);
                    const int        cc = compiledAt(world, dm);
                    const bool       ok = (cc == CONTENTS_EMPTY && !inPiece(j.pieces, dm)) || openIn(j, dm, cc);
                    if (!ok)
                    {
                        continue;
                    }
                    pushAir(d, cap, baseSrc);
                    if (d.z < curZ)
                    {
                        curZ = d.z;
                    }
                }
            }
        }
    }
    // (drypockets) The source of the liquid a seed was met at as it stands now: a finite pool that poured some of its
    // water out has a lower level, a source of its own (-1: the pool's cell there has drained).
    const auto sourceNow = [&](const Seed& s) -> int
    {
        if (j.promotedPool.find(s.beside) == j.promotedPool.end())
        {
            return s.source;
        }
        const auto it = j.cells.find(s.beside);
        return it != j.cells.end() ? static_cast<int>(it->second.source) : -1;
    };
    // (geoflood) The slivers along a liquid: flooded as it, unless a carved cell beside one is not (dry, or held lower
    // at a lip: the liquid stops at the breach there, its slivers with it).
    for (const Seed& s : slivers)
    {
        // (drypockets) Its level now, not the map's: a pool a crater's worth lower left every sliver along it dry.
        const int src = sourceNow(s);
        if (src < 0 || j.sources[static_cast<za::SizeT>(src)].level <= s.c.z * cell)
        {
            continue;
        }
        bool held = false;
        for (int n = 0; n < 6 && !held; ++n)
        {
            glm::ivec3 d = s.c;
            d[n >> 1] += (n & 1) ? -1 : 1;
            const za::U64 key = keyOf(d.x, d.y, d.z);
            const auto    it  = tested.find(key);
            if (it == tested.end() || (it->second != 2 && it->second != 4) ||
                middleOf(d).z >= j.sources[static_cast<za::SizeT>(src)].level)
            {
                continue;
            }
            const auto fc = j.cells.find(key);
            held          = fc == j.cells.end() || fc->second.source != src;
        }
        if (held)
        {
            continue;
        }
        Cell fc;
        fc.source      = static_cast<za::U16>(src);
        j.cells[s.key] = fc;
        j.lo           = glm::min(j.lo, glm::dvec3{s.c} * cell);
        j.hi           = glm::max(j.hi, (glm::dvec3{s.c} + 1.0) * cell);
    }
    // (geomodwater3) The lids no flood took: the liquid's surface drawn in them, at its top (makeSurfaces).
    for (const Seed& s : lids)
    {
        // (drypockets) none over a pool that went down: its own cells draw its surface, lower (a second sheet otherwise)
        if (j.cells.find(s.key) != j.cells.end() || sourceNow(s) != s.source)
        {
            continue;
        }
        Cell fc;
        fc.source      = static_cast<za::U16>(s.source);
        fc.lid         = true;
        j.cells[s.key] = fc;
        j.lo           = glm::min(j.lo, glm::dvec3{s.c} * cell);
        j.hi           = glm::max(j.hi, (glm::dvec3{s.c} + 1.0) * cell);
        j.breach.pushBack(s.key);
    }
    // (floodsync) Where each spill's liquid stands now: a finite pool's surface beside the breach, straight down from where
    // it was met (it ran out to its lowest way out; before, the map's own level was said); emptied there, the lip's height.
    for (Spill& sp : j.spills)
    {
        for (int n = 0; n < 6; ++n)
        {
            glm::ivec3 d = sp.breach;
            d[n >> 1] += (n & 1) ? -1 : 1;
            if (j.promotedPool.find(keyOf(d.x, d.y, d.z)) == j.promotedPool.end())
            {
                continue;
            }
            auto it = j.cells.find(keyOf(d.x, d.y, d.z));
            while (it == j.cells.end() && j.promotedPool.find(keyOf(d.x, d.y, d.z - 1)) != j.promotedPool.end())
            {
                --d.z;
                it = j.cells.find(keyOf(d.x, d.y, d.z));
            }
            sp.level = it != j.cells.end() ? j.sources[it->second.source].level : sp.at.z;
            break;
        }
    }
    za::U32 h = 0;
    for (const auto& kv : j.cells)
    {
        const Source& s = j.sources[kv.second.source];
        h += mix(kv.first ^ (kv.second.lid ? 1ull << 62 : 0ull) ^
                 (static_cast<za::U64>(static_cast<za::U32>(s.contents) & 0xff) << 56) ^
                 (static_cast<za::U64>(static_cast<za::U32>(static_cast<int>(za::round(s.level * 8.0)))) << 24));
    }
    j.hash = h;
    if (!j.cells.empty())
    {
        makeSurfaces(j);
    }
    za::Vector<za::U8> usedSource(j.sources.size(), 0);
    for (const auto& kv : j.cells)
    {
        if (kv.second.source < usedSource.size() && !usedSource[kv.second.source])
        {
            usedSource[kv.second.source] = 1;
            ++j.floods;
        }
    }
    matchOld(j);
    j.ms = (Sys_DoubleTime() - t0) * 1000.0;
}

[[nodiscard]] bool boxesOverlap(const glm::dvec3& aLo, const glm::dvec3& aHi, const glm::dvec3& bLo, const glm::dvec3& bHi)
{
    return aLo.x <= bHi.x && aHi.x >= bLo.x && aLo.y <= bHi.y && aHi.y >= bLo.y && aLo.z <= bHi.z && aHi.z >= bLo.z;
}

// Order-independent hash of the solid runtime brushes a flood could be changed by: those that meet the floods, or a
// carved box the map's liquid meets (dry behind a brush that plugs it: flooded once the brush goes). Includes the face
// count + first plane dist so reused brush IDs with the same rev still invalidate. 0: neither.
[[nodiscard]] za::U64 floodBrushHash()
{
    za::Vector<glm::dvec3> where; // (lo, hi)
    glm::dvec3             lo{1e30}, hi{-1e30};
    const auto             add = [&](const glm::dvec3& a, const glm::dvec3& b)
    {
        where.pushBack(a);
        where.pushBack(b);
        lo = glm::min(lo, a);
        hi = glm::max(hi, b);
    };
    if (!state.cells.empty())
    {
        add(state.lo - 2.0 * cell, state.hi + 2.0 * cell);
    }
    for (za::SizeT i = 0; i + 1 < state.wetBounds.size(); i += 2)
    {
        const glm::dvec3& a = state.wetBounds[i];
        const glm::dvec3& b = state.wetBounds[i + 1];
        if (state.cells.empty() || glm::any(glm::lessThan(a, where[0])) || glm::any(glm::greaterThan(b, where[1])))
        {
            add(a, b); // (else within the floods' bounds)
        }
    }
    if (where.empty())
    {
        return 0;
    }
    za::U64 h = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (!stopsLiquid(b))
        {
            return;
        }
        glm::dvec3 blo{0.0}, bhi{0.0};
        qmodel_t*  m = nullptr;
        glm::vec3  o{0.f};
        if (brushes::modelOf(b.id, m, o) && m)
        {
            blo = glm::dvec3{o.x + m->mins[0], o.y + m->mins[1], o.z + m->mins[2]};
            bhi = glm::dvec3{o.x + m->maxs[0], o.y + m->maxs[1], o.z + m->maxs[2]};
        }
        else if (!brushes::bounds(b, blo, bhi))
        {
            return;
        }
        bool meets = false;
        if (boxesOverlap(blo, bhi, lo, hi))
        {
            for (za::SizeT i = 0; i < where.size() && !meets; i += 2)
            {
                meets = boxesOverlap(blo, bhi, where[i], where[i + 1]);
            }
        }
        if (!meets)
        {
            return;
        }
        za::U64 k = (static_cast<za::U64>(static_cast<za::U32>(b.id)) << 32) ^ (static_cast<za::U64>(b.rev) << 16) ^
                    static_cast<za::U64>(b.faces.size());
        if (!b.faces.empty())
        {
            const auto d = static_cast<za::U64>(static_cast<za::I64>(za::round(b.faces[0].dist * 16.0)));
            k ^= d * 0x9e3779b97f4a7c15ull;
        }
        h += mix(k);
    });
    return h;
}

// The job's lists taken from the carved world (main thread) and the job posted.
[[nodiscard]] za::UniquePtr<Job> listsOf(const qmodel_t* world, int boxCount)
{
    za::UniquePtr<Job> j = za::makeUnique<Job>();
    j->world             = world;
    j->version           = geomod::version();
    j->serial            = brushes::editSerial();
    j->injectSerial      = state.injectSerial;
    j->boxCount          = boxCount;
    j->boxes             = geomod::boxList();
    j->injections        = state.injections;
    j->trace             = state.trace;
    for (za::SizeT k = 0; k + 1 < j->boxes.size(); k += 2)
    {
        Piece b;
        b.lo = j->boxes[k];
        b.hi = j->boxes[k + 1];
        j->boxp.own.pushBack(b);
    }
    for (Piece& b : j->boxp.own)
    {
        addPiece(j->boxp, &b);
    }
    // (geoflood) A point on a box's face is not in it: a crater's box is cut on whole units (a blast on the map's
    // grid: on 4s), where the cells' middles are. On the face a point was in the box and on the face of the one piece
    // inside it (open: the brush's rest outside the box is no piece), so every box had a shell of "open" cells one
    // thick round it, in the rock: flooded under the surface (ten times the crater's cells), joining what no carve
    // joins, a lip wherever it met the map's air.
    j->boxp.slack = -boxFace;
    // A solid wall can be split into brushes right through the centres of the breach cells (e1m2).
    // The shared face is inside the original solid, so a carve through it must connect both sides.
    j->promo.slack = seamSlack;
    // (no box a liquid meets: no flood, nothing more taken; the job finds none)
    bool wet = !j->injections.empty();
    for (za::SizeT k = 0; k + 1 < j->boxes.size() && !wet; k += 2)
    {
        wet = liquidIn(world->nodes, j->boxes[k] - cell, j->boxes[k + 1] + cell);
    }
    if (wet)
    {
        gatherPieces(j->pieces);
        if (state.world != world)
        {
            state.promo.clear();
        }
        for (const int bi : geomod::promotedList())
        {
            ++j->promoted;
            auto it = state.promo.find(bi);
            if (it == state.promo.end())
            {
                za::UniquePtr<Piece> p = za::makeUnique<Piece>();
                if (!hull::worldSolidPlanes(bi, p->lo, p->hi, p->planes))
                {
                    p->planes.clear(); // (no such brush: met nowhere)
                }
                it = state.promo.emplace(bi, ZA_MOVE(p)).first;
            }
            if (!it->second->planes.empty())
            {
                ++j->promoFound;
                addPiece(j->promo, it->second.get());
            }
        }
    }
    if (state.world == world)
    {
        j->sources     = state.sources;
        j->oldCells    = &state.cells;
        j->oldPromoted = &state.promotedPool;
    }
    return j;
}

void gather(const qmodel_t* world, int boxCount)
{
    const double       t0  = Sys_DoubleTime();
    za::UniquePtr<Job> j   = listsOf(world, boxCount);
    Job* const         raw = j.get();
    state.job              = ZA_MOVE(j);
    state.done             = jobs::async([raw] { solve(*raw); });
    state.postedAt         = Sys_DoubleTime();
    state.gatherMs         = (Sys_DoubleTime() - t0) * 1000.0;
    costAdd(CostStep::Gather, state.gatherMs);
}

void dumpPools(); // (`vr_geomod_water pools`; each working out's under `trace`)

// The job's floods made the world's (main thread): its new cells rise (their rise: their source's lowest cell to its
// surface), the old keep theirs.
// (fluidflow) The top liquid cell of kind `kind` in the column over `c` from `up` cells above it to `down` below: its
// rise (-1: none).
[[nodiscard]] int riseInColumn(const glm::ivec3& c, int up, int down, int kind)
{
    for (int dz = up; dz >= -down; --dz)
    {
        const auto it = state.cells.find(keyOf(c.x, c.y, c.z + dz));
        if (it != state.cells.end() && !it->second.lid && it->second.source < state.sources.size() &&
            state.sources[it->second.source].contents == kind && it->second.rise < state.rises.size())
        {
            return it->second.rise;
        }
    }
    return -1;
}

[[nodiscard]] double drainHeight(const DrainSheet& ds, double now)
{
    const double f = za::clamp((now - ds.t0) / za::max(ds.duration, 0.1), 0.0, 1.0);
    return ds.zStart + (ds.zEnd - ds.zStart) * f * f * (3.0 - 2.0 * f);
}

// (fluidflow) The openings' flows made the world's (after the cells' rises and the drain sheets): each one's pool rise
// (its level going down; else its drain sheet; else the pool's own level: an endless one), the rise of the liquid it
// pours into, and how long it shows (while either moves; none from a loaded game's, nor from a pool emptied before).
// A pool's waterfall where a flow leaves its opening is the flow's (its arc), not shown as well.
void applyFlows(Job& j, const za::Vector<Source>& oldSources, double now, bool settle)
{
    const za::Vector<Flow> old = ZA_MOVE(state.flows);
    state.flows                = ZA_MOVE(j.flows);
    for (Flow& f : state.flows)
    {
        const int kind = state.sources[static_cast<za::SizeT>(f.source)].contents;
        f.srcLevel     = state.sources[static_cast<za::SizeT>(f.source)].level;
        f.fromRise     = riseInColumn(f.poolRef, 0, 64, kind);
        f.fromDrain    = -1;
        for (za::SizeT di = 0; f.fromRise < 0 && di < state.drainSheets.size(); ++di)
        {
            const DrainSheet& ds = state.drainSheets[di];
            glm::dvec2        lo{1e30}, hi{-1e30};
            for (const glm::dvec3& q : ds.w)
            {
                lo = glm::min(lo, glm::dvec2{q});
                hi = glm::max(hi, glm::dvec2{q});
            }
            const glm::dvec3 m = middleOf(f.poolRef);
            if (ds.source >= 0 && static_cast<za::SizeT>(ds.source) < state.sources.size() &&
                state.sources[static_cast<za::SizeT>(ds.source)].contents == kind && m.x >= lo.x - cell &&
                m.x <= hi.x + cell && m.y >= lo.y - cell && m.y <= hi.y + cell)
            {
                f.fromDrain = static_cast<int>(di);
            }
        }
        const int topCell = static_cast<int>(za::floor(f.top / cell));
        f.toRise          = riseInColumn(f.landRef, za::max(0, topCell - f.landRef.z), 0, kind);
        double until      = now;
        bool   moving     = false;
        if (f.fromRise >= 0)
        {
            const Rise& r = state.rises[static_cast<za::SizeT>(f.fromRise)];
            if (!riseDone(r, now) && r.zStart > r.level + 0.5)
            {
                moving = true;
                until  = za::max(until, r.t0 + r.duration);
            }
        }
        else if (f.fromDrain >= 0)
        {
            const DrainSheet& ds = state.drainSheets[static_cast<za::SizeT>(f.fromDrain)];
            moving               = true;
            until                = za::max(until, ds.t0 + ds.duration);
        }
        if (f.toRise >= 0)
        {
            const Rise& r = state.rises[static_cast<za::SizeT>(f.toRise)];
            if (!riseDone(r, now) && r.level > r.zStart + 0.5)
            {
                moving = true;
                until  = za::max(until, r.t0 + r.duration);
            }
        }
        const bool pooled = state.promotedPool.find(keyOf(f.poolRef.x, f.poolRef.y, f.poolRef.z)) !=
                            state.promotedPool.end();
        if (pooled && f.fromRise < 0 && f.fromDrain < 0)
        {
            moving = false; // (its pool emptied before: nothing left to pour)
        }
        f.until = settle || !moving ? 0.0 : until;
        f.t0    = now;
        for (const Flow& o : old)
        {
            if (glm::length(o.mouth - f.mouth) < 8.0 && o.source < static_cast<int>(oldSources.size()) &&
                oldSources[static_cast<za::SizeT>(o.source)].contents == kind && o.until > now)
            {
                f.t0   = o.t0; // (the same flow: its arc kept, not grown anew)
                f.owed = o.owed;
            }
        }
        if (f.until <= now)
        {
            continue;
        }
        for (Cascade& c : state.cascades)
        {
            const glm::dvec2 off{c.top.x - f.mouth.x, c.top.y - f.mouth.y};
            if (!c.injection && glm::length(off) <= f.width * 0.5 + 2.0 * cell && c.top.z >= f.mouth.z - cell &&
                c.top.z <= f.top + cell)
            {
                c.persistent = false;
                c.t0         = now - c.duration - 1.0;
            }
        }
    }
}

} // namespace

FlowNow flowNow(const Scene& s, const Flow& f, double now)
{
    FlowNow o;
    if (now >= f.until)
    {
        return o;
    }
    o.head  = f.fromRise >= 0 && static_cast<za::SizeT>(f.fromRise) < s.rises.size()
                  ? riseHeight(s.rises[static_cast<za::SizeT>(f.fromRise)], now)
              : f.fromDrain >= 0 && static_cast<za::SizeT>(f.fromDrain) < s.drainSheets.size()
                  ? drainHeight(s.drainSheets[static_cast<za::SizeT>(f.fromDrain)], now)
                  : f.srcLevel;
    o.below = f.toRise >= 0 && static_cast<za::SizeT>(f.toRise) < s.rises.size()
                  ? za::max(riseHeight(s.rises[static_cast<za::SizeT>(f.toRise)], now), f.floorZ)
                  : f.floorZ;
    o.zLo   = za::max(f.mouth.z, o.below); // (under the liquid it pours into: no stream seen)
    o.zHi   = za::min(o.head, f.top);
    if (o.zHi - o.zLo < 1.0)
    {
        return o;
    }
    // Strongest while the pool stands high over the opening's open part, easing as the levels meet; its speed out the
    // head's over the stream's middle (a fall's speed from that height, damped).
    o.strength     = za::clamp((o.head - o.zLo) / 32.0, 0.0, 1.0) * za::clamp((f.until - now) / 0.5, 0.0, 1.0);
    const double h = za::max(1.0, o.head - (o.zLo + o.zHi) * 0.5);
    o.speed        = za::clamp(za::sqrt(2.0 * flowGravity * h) * 0.7, 30.0, 300.0);
    o.land         = o.below;
    return o;
}

FlowReport flowReport()
{
    FlowReport   r;
    const double now = realtime;
    for (const Flow& f : state.flows)
    {
        const FlowNow fn = flowNow(state, f, now);
        if (fn.strength <= 0.0)
        {
            continue;
        }
        if (r.flows++ == 0)
        {
            const double fall = (fn.zLo + fn.zHi) * 0.5 - fn.land;
            const double x    = fn.speed * za::sqrt(2.0 * za::max(0.0, fall) / flowGravity);
            r.mouth           = f.mouth;
            r.dir             = f.dir;
            r.landing         = glm::dvec3{f.mouth.x + f.dir.x * x, f.mouth.y + f.dir.y * x, fn.land};
            r.strength        = fn.strength;
            r.kind            = state.sources[static_cast<za::SizeT>(f.source)].contents;
        }
    }
    for (const Cascade& c : state.cascades)
    {
        if (c.persistent || now - c.t0 < c.duration)
        {
            if (r.falls++ == 0)
            {
                r.fallTop = c.top;
                r.fallBot = c.zBot;
            }
        }
    }
    r.made        = state.fxMade;
    r.mostASecond = state.fxMostSecond;
    r.sheetsDrawn = state.flowsShown;
    return r;
}

void fallsNow(za::Vector<glm::dvec3>& out)
{
    out.clear();
    for (const Cascade& c : state.cascades)
    {
        if (c.persistent || realtime - c.t0 < c.duration)
        {
            out.pushBack(c.top);
        }
    }
}

namespace
{

void apply(Job& j)
{
    const double                                t0     = Sys_DoubleTime();
    const double                                now    = realtime;
    const bool                                  settle = state.settle || state.world != j.world;
    ankerl::unordered_dense::map<za::U64, Cell> old    = ZA_MOVE(state.cells);
    state.settle                                       = false;
    if (!j.notes.empty())
    {
        Con_Printf("%s", j.notes.cStr());
    }
    if (state.world != j.world)
    {
        state.rises.clear();
        old.clear();
        state.meshEpoch++;
    }
    const za::Vector<Source> oldSources = state.sources;
    state.sources                       = ZA_MOVE(j.sources);
    state.cells                         = ZA_MOVE(j.cells);
    state.promotedPool                  = ZA_MOVE(j.promotedPool);
    state.promoLo                       = j.promoLo;
    state.promoHi                       = j.promoHi;
    state.lo                            = j.lo;
    state.hi                            = j.hi;
    za::Vector<int> riseOf, drainRiseOf, settledOf, breachCount;
    riseOf.resize(state.sources.size(), -1);
    drainRiseOf.resize(state.sources.size(), -1);
    settledOf.resize(state.sources.size(), -1);
    ankerl::unordered_dense::map<za::U64, int> movedRise; // (fluidprop) a source's and an old height's rise
    breachCount.resize(state.sources.size(), 0);
    bool         anyNewRise = false;
    const double tCells     = Sys_DoubleTime();
    for (auto& kv : state.cells)
    {
        const Cell*   was = kv.second.was >= 0 ? &old.values()[static_cast<za::SizeT>(kv.second.was)].second : nullptr;
        const Source& ns  = state.sources[kv.second.source];
        double        prevZ    = 0.0;
        bool          hasPrevZ = false;
        if (was && was->source < oldSources.size())
        {
            const Source& os = oldSources[was->source];
            if (os.contents == ns.contents && za::fabs(os.level - ns.level) < 0.05)
            {
                kv.second.rise = was->rise;
                continue;
            }
            if (was->rise < state.rises.size())
            {
                prevZ    = riseHeight(state.rises[was->rise], now);
                hasPrevZ = true;
            }
        }
        else if (kv.second.fromPool)
        {
            prevZ    = static_cast<double>(kv.second.origLevel);
            hasPrevZ = true;
        }
        if (hasPrevZ && za::fabs(prevZ - ns.level) > 0.05)
        {
            // (fluidprop) A cell already liquid whose level moved: it eases from the height shown now to its new
            // level, with the cells of its source that were at that same height (one rise each such height). Before,
            // one rise a source: a rising cell shared the new cells' rise, which starts at the lowest new cell's floor
            // (a crater flooded beside a pool sank the whole pool's surface to the crater's floor and raised it back:
            // his fluidbug3; a puddle vanished and came back: fluidbug2), a draining one the highest old surface's.
            const za::U64 mk = (static_cast<za::U64>(kv.second.source) << 32) |
                               static_cast<za::U32>(static_cast<za::I32>(za::round(prevZ * 4.0)));
            const auto    mi = movedRise.find(mk);
            if (mi != movedRise.end())
            {
                kv.second.rise = static_cast<za::U16>(mi->second);
                continue;
            }
            const glm::ivec3 ci = cellAt(kv.first);
            Rise             nr;
            nr.t0       = now;
            nr.zStart   = prevZ;
            nr.level    = ns.level;
            nr.breach   = glm::dvec3{middleOf(ci).x, middleOf(ci).y, ns.level};
            nr.source   = kv.second.source;
            nr.settled  = settle;
            nr.fxNext   = now;
            nr.duration = za::clamp(za::fabs(ns.level - prevZ) / 28.0, 1.0, 4.0);
            state.rises.pushBack(nr);
            const int ri = static_cast<int>(state.rises.size()) - 1;
            movedRise.emplace(mk, ri);
            if (prevZ > ns.level && drainRiseOf[kv.second.source] < 0)
            {
                drainRiseOf[kv.second.source] = ri;
            }
            anyNewRise     = true;
            kv.second.rise = static_cast<za::U16>(ri);
            continue;
        }
        if (hasPrevZ)
        {
            int& dr = settledOf[kv.second.source];
            if (dr < 0)
            {
                Rise nr;
                nr.t0      = now;
                nr.zStart  = ns.level;
                nr.level   = ns.level;
                nr.source  = kv.second.source;
                nr.settled = true;
                nr.fxNext  = now;
                state.rises.pushBack(nr);
                dr = static_cast<int>(state.rises.size()) - 1;
            }
            kv.second.rise = static_cast<za::U16>(dr);
            continue;
        }
        int& r = riseOf[kv.second.source];
        if (r < 0)
        {
            Rise nr;
            nr.t0      = now;
            nr.zStart  = 1e30;
            nr.level   = ns.level;
            nr.source  = kv.second.source;
            nr.settled = settle;
            nr.fxNext  = now;
            state.rises.pushBack(nr);
            r          = static_cast<int>(state.rises.size()) - 1;
            anyNewRise = true;
        }
        Rise& rise     = state.rises[static_cast<za::SizeT>(r)];
        rise.zStart    = za::min(rise.zStart, static_cast<double>(cellAt(kv.first).z) * cell);
        kv.second.rise = static_cast<za::U16>(r);
    }
    costAdd(CostStep::ApplyCells, (Sys_DoubleTime() - tCells) * 1000.0);
    for (const za::U64 key : j.breach)
    {
        const auto it = state.cells.find(key);
        if (it == state.cells.end())
        {
            continue;
        }
        const Cell& c = it->second;
        if (riseOf[c.source] < 0 || c.rise != riseOf[c.source])
        {
            continue;
        }
        state.rises[c.rise].breach += middleOf(cellAt(key));
        ++breachCount[c.source];
    }
    for (za::SizeT s = 0; s < riseOf.size(); ++s)
    {
        if (riseOf[s] >= 0)
        {
            Rise& r = state.rises[static_cast<za::SizeT>(riseOf[s])];
            r.breach = breachCount[s] > 0 ? r.breach / static_cast<double>(breachCount[s]) : (state.lo + state.hi) * 0.5;
            r.breach.z = r.level;
            r.duration = za::clamp(za::fabs(r.level - r.zStart) / 28.0, 1.0, 4.0);
        }
    }
    if (state.world != j.world)
    {
        state.spills.clear();
    }
    for (const Spill& sp : j.spills)
    {
        bool known = false;
        for (SpillFx& f : state.spills)
        {
            if (glm::length(f.at - sp.at) < 1.0)
            {
                known   = true;
                f.level = sp.level;
            }
        }
        if (!known)
        {
            SpillFx f;
            f.at    = sp.at;
            f.dir   = sp.dir;
            f.level = sp.level;
            f.next  = now + riseSeconds * 0.5;
            f.until = settle ? 0.0 : now + riseSeconds + 3.0;
            state.spills.pushBack(f);
        }
    }
    bool anyPoured = false;
    for (const Injection& done : j.injections)
    {
        anyPoured |= done.poured > 0;
        for (Injection& inj : state.injections)
        {
            if (inj.seed == done.seed && inj.contents == done.contents)
            {
                inj.poured = za::max(0, inj.poured - done.poured); // (what was poured while this was worked out: the next's)
                break;
            }
        }
    }
    const za::Vector<Cascade> oldCascades = ZA_MOVE(state.cascades);
    state.cascades                        = ZA_MOVE(j.cascades);
    for (Cascade& c : state.cascades)
    {
        const int cKind = c.source >= 0 && static_cast<za::SizeT>(c.source) < state.sources.size()
                              ? state.sources[static_cast<za::SizeT>(c.source)].contents
                              : CONTENTS_WATER;
        const int rIdx  = c.source >= 0 && static_cast<za::SizeT>(c.source) < riseOf.size()
                              ? riseOf[static_cast<za::SizeT>(c.source)]
                              : -1;
        const int dIdx  = c.source >= 0 && static_cast<za::SizeT>(c.source) < drainRiseOf.size()
                              ? drainRiseOf[static_cast<za::SizeT>(c.source)]
                              : -1;
        // (fluidprop) A pool's waterfall plays while the pool loses water there (its cells round the fall's top newly
        // dry); a working out that only moved water elsewhere in its flood (a crater blasted in the floor it landed
        // on) no longer replays it from an emptied pool (his fluidbug1).
        bool drainsHere = c.injection;
        if (!drainsHere && !settle)
        {
            const glm::ivec3 top = cellOf(c.top);
            for (const glm::ivec3& d : j.newlyDry)
            {
                if (d.z >= top.z - 2 && za::abs(d.x - top.x) <= 6 && za::abs(d.y - top.y) <= 6)
                {
                    drainsHere = true;
                    break;
                }
            }
        }
        const Cascade* was     = nullptr; // (the nearest: two pours' streams may be a few units apart)
        double         wasDist = 28.0;
        for (const Cascade& oc : oldCascades)
        {
            const int oKind = oc.source >= 0 && static_cast<za::SizeT>(oc.source) < oldSources.size()
                                  ? oldSources[static_cast<za::SizeT>(oc.source)].contents
                                  : CONTENTS_WATER;
            if (const double d = glm::length(oc.top - c.top); oKind == cKind && d < wasDist)
            {
                was     = &oc;
                wasDist = d;
            }
        }
        // (pourfalls) A pour's fall plays while it is poured, not whenever the water it lies in moves: a pour into the
        // same puddle from another spot, or a blast under it, showed every earlier pour's stream again. Its water going
        // over a new edge (a crater blasted beside its puddle) shows there.
        const bool active = c.injection ? c.poured || (c.spill && !anyPoured && !was && (rIdx >= 0 || dIdx >= 0)) : drainsHere;
        if (active)
        {
            double riseDur = riseSeconds;
            if (rIdx >= 0)
            {
                riseDur = za::max(riseDur, state.rises[static_cast<za::SizeT>(rIdx)].duration);
            }
            if (dIdx >= 0)
            {
                riseDur = za::max(riseDur, state.rises[static_cast<za::SizeT>(dIdx)].duration);
            }
            c.duration = riseDur + 0.5;
        }
        if (was)
        {
            c.t0     = active ? now : was->t0;
            c.fxNext = active ? now : was->fxNext;
            if (!active)
            {
                c.duration = was->duration;
            }
        }
        else
        {
            // Only spawn a new waterfall when liquid actually moved in this basin (prevents phantom waterfalls
            // when blasting new holes in already-depleted pools or dry wall sections).
            c.t0     = (settle || !active) && !c.persistent ? now - c.duration - 1.0 : now;
            c.fxNext = now;
        }
    }
    const za::Vector<DrainSheet> oldDrains = ZA_MOVE(state.drainSheets);
    state.drainSheets                      = ZA_MOVE(j.drainSheets);
    for (DrainSheet& ds : state.drainSheets)
    {
        ds.duration      = za::clamp((ds.zStart - ds.zEnd) / 28.0, 1.5, 4.0);
        const int  dKind = ds.source >= 0 && static_cast<za::SizeT>(ds.source) < state.sources.size()
                               ? state.sources[static_cast<za::SizeT>(ds.source)].contents
                               : CONTENTS_WATER;
        glm::dvec3 mid{0.0};
        for (const glm::dvec3& q : ds.w)
        {
            mid += q / static_cast<double>(ds.w.size());
        }
        bool matched = false;
        for (const DrainSheet& od : oldDrains)
        {
            const int  oKind = od.source >= 0 && static_cast<za::SizeT>(od.source) < oldSources.size()
                                   ? oldSources[static_cast<za::SizeT>(od.source)].contents
                                   : CONTENTS_WATER;
            glm::dvec3 omid{0.0};
            for (const glm::dvec3& q : od.w)
            {
                omid += q / static_cast<double>(od.w.size());
            }
            if (oKind == dKind && glm::length(omid - mid) < 32.0)
            {
                ds.t0       = od.t0;
                ds.duration = od.duration;
                matched     = true;
                break;
            }
        }
        if (!matched)
        {
            ds.t0 = settle ? now - ds.duration - 1.0 : now;
        }
    }
    applyFlows(j, oldSources, now, settle);
    state.surfaces = ZA_MOVE(j.surfaces);
    for (Surface& s : state.surfaces)
    {
        const auto it = state.cells.find(s.key);
        s.rise        = it != state.cells.end() ? it->second.rise : 0;
    }
    state.modelsStale = true;
    if (!state.cells.empty() && anyNewRise)
    {
        state.wakePending = true;
        state.wakeLo      = state.lo;
        state.wakeHi      = state.hi;
    }
    if (VR_HostsWorld())
    {
        for (const ObsidianBox& ob : j.obsidianBoxes)
        {
            state.pendingObsidian.pushBack(ob);
        }
    }
    // (a remote client's pours are the host's list: less what set once the host sends it, never taken off twice)
    if (VR_HostsWorld() && !j.consumedInject.empty() && j.injectSerial == state.injectSerial)
    {
        bool trimmed = false;
        for (za::SizeT ii = 0; ii < j.consumedInject.size() && ii < state.injections.size(); ++ii)
        {
            if (j.consumedInject[ii] > 0)
            {
                state.injections[ii].volume = za::max(0, state.injections[ii].volume - j.consumedInject[ii]);
                trimmed                     = true;
            }
        }
        if (trimmed)
        {
            za::Vector<Injection> kept;
            for (const Injection& inj : state.injections)
            {
                if (inj.volume > 0)
                {
                    kept.pushBack(inj);
                }
            }
            state.injections = ZA_MOVE(kept);
            state.injectSerial++;
        }
    }
    state.world              = j.world;
    state.version            = j.version;
    state.serial             = j.serial;
    state.solvedInjectSerial = j.injectSerial;
    state.boxes              = j.boxCount;
    state.solvedBoxes        = ZA_MOVE(j.boxes);
    state.wetBounds          = ZA_MOVE(j.wetBounds);
    const double tBrushes    = Sys_DoubleTime();
    state.floodBrushHash     = floodBrushHash();
    costAdd(CostStep::ApplyBrushes, (Sys_DoubleTime() - tBrushes) * 1000.0);
    state.brushesMoved = j.serial != brushes::editSerial();
    state.st.floods    = j.floods;
    state.st.cells     = static_cast<int>(state.cells.size());
    state.st.polys     = static_cast<int>(state.surfaces.size());
    state.st.hash      = j.hash;
    state.st.builds++;
    state.st.jobMs = j.ms;
    q_strlcpy(state.st.reactWhy, j.reactWhy, sizeof(state.st.reactWhy));
    for (int i = 0; i < 9; ++i)
    {
        state.st.react[i] = j.react[i];
    }
    state.st.ms       = state.gatherMs + (Sys_DoubleTime() - t0) * 1000.0;
    state.st.gatherMs = state.gatherMs;
    state.meshGen++;
    costAdd(CostStep::Apply, state.st.ms - state.gatherMs, state.st.cells, state.st.polys);
    costAdd(CostStep::Job, j.ms);
    if (state.trace)
    {
        Con_Printf("geomodwater: applied build %d at %.2f (job %.2f ms)\n", state.st.builds, now, j.ms);
        dumpPools();
    }
}

} // namespace

// The floods worked out again when the carved world changed (not while a promote is under way: its pieces hidden), on
// the job pool: applied a frame or more later (at once for a loaded game's: `settle`).
void updateFloods(bool carving)
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (state.job)
    {
        // (questbugs) A job no worker took for jobWaitMax is run here (Future::get runs it when none has started it):
        // on the Quest, ad_tears' pool was busy past 20 s after a blast and its flood never came.
        if (!state.done.ready() && !state.settle && state.job->world == world &&
            Sys_DoubleTime() - state.postedAt < jobWaitMax)
        {
            return; // (still working)
        }
        state.done.get();
        za::UniquePtr<Job> j = ZA_MOVE(state.job);
        if (j->world == world)
        {
            apply(*j);
        }
    }
    if (!world)
    {
        return;
    }
    if (!state.pendingObsidian.empty())
    {
        return; // (the obsidian of the last reaction made first, serverFrame: worked out without it, it set twice)
    }
    const int boxes = floodsDisabled() ? 0 : geomod::boxCount();
    if (boxes == 0 && state.injections.empty())
    {
        if (state.world != world || !state.cells.empty() || state.modelCount != 0)
        {
            reset();
            state.world = world;
        }
        return;
    }
    if (state.world == world && state.version == geomod::version() && state.serial == brushes::editSerial() &&
        state.boxes == boxes && state.solvedInjectSerial == state.injectSerial)
    {
        return;
    }
    if (geomod::staging() || carving)
    {
        return; // (a crater's steps under way: worked out once, when its last is made)
    }
    // Skip full-map gather + async flood solve when the carve only added dry boxes disjoint from all existing floods
    // and no solid runtime brush inside existing floods changed.
    if (state.world == world && state.solvedInjectSerial == state.injectSerial && !state.settle && state.injections.empty())
    {
        const za::Vector<glm::dvec3>& boxList = geomod::boxList();
        bool                          prefix  = state.solvedBoxes.size() <= boxList.size();
        for (za::SizeT i = 0; prefix && i < state.solvedBoxes.size(); ++i)
        {
            prefix = state.solvedBoxes[i] == boxList[i];
        }
        if (prefix)
        {
            bool affects = false;
            for (za::SizeT i = state.solvedBoxes.size(); i + 1 < boxList.size() && !affects; i += 2)
            {
                const glm::dvec3 lo = boxList[i], hi = boxList[i + 1];
                if (liquidIn(world->nodes, lo - cell, hi + cell))
                {
                    affects = true;
                }
                else if (!state.cells.empty() && boxesOverlap(lo - 2.0 * cell, hi + 2.0 * cell, state.lo, state.hi))
                {
                    affects = true;
                }
                else if (!state.promotedPool.empty() &&
                         boxesOverlap(lo - 2.0 * cell, hi + 2.0 * cell, state.promoLo, state.promoHi))
                {
                    affects = true;
                }
            }
            if (!affects && (!state.cells.empty() || !state.wetBounds.empty()))
            {
                affects = state.brushesMoved || floodBrushHash() != state.floodBrushHash;
            }
            if (!affects)
            {
                state.version     = geomod::version();
                state.serial      = brushes::editSerial();
                state.boxes       = boxes;
                state.solvedBoxes = boxList;
                state.st.builds++;
                return;
            }
        }
    }
    gather(world, boxes);
    if (state.settle)
    {
        state.done.get();
        za::UniquePtr<Job> j = ZA_MOVE(state.job);
        apply(*j);
    }
}

Scene& scene()
{
    return state;
}
bool suppressedPoint(const glm::vec3& p)
{
    if (state.promotedPool.empty() || p.x < state.promoLo.x || p.y < state.promoLo.y || p.z < state.promoLo.z ||
        p.x > state.promoHi.x || p.y > state.promoHi.y || p.z > state.promoHi.z)
    {
        return false;
    }
    const glm::ivec3 ci = cellOf(glm::dvec3{p});
    return state.promotedPool.find(keyOf(ci.x, ci.y, ci.z)) != state.promotedPool.end();
}

namespace
{
[[nodiscard]] int contentsImpl(const float* p, int c, bool settled)
{
    if (state.cells.empty() && state.promotedPool.empty())
    {
        return c;
    }
    const bool isLiq = worldtrace::isLiquid(c);
    if (!isLiq && c != CONTENTS_EMPTY && c != CONTENTS_SOLID)
    {
        return c;
    }
    const glm::dvec3 q{p[0], p[1], p[2]};
    if (isLiq)
    {
        if (state.promotedPool.empty() || q.x < state.promoLo.x || q.y < state.promoLo.y || q.z < state.promoLo.z ||
            q.x > state.promoHi.x || q.y > state.promoHi.y || q.z > state.promoHi.z)
        {
            return c; // untouched stock BSP liquid
        }
        const glm::ivec3 ci = cellOf(q);
        const za::U64    k  = keyOf(ci.x, ci.y, ci.z);
        if (state.promotedPool.find(k) == state.promotedPool.end())
        {
            return c; // untouched stock BSP liquid
        }
        const auto own = state.cells.find(k);
        if (own == state.cells.end())
        {
            return CONTENTS_EMPTY; // promoted pool cell drained!
        }
        const double h = settled ? state.sources[own->second.source].level
                                 : riseHeight(state.rises[own->second.rise], realtime);
        return q.z < h ? state.sources[own->second.source].contents : CONTENTS_EMPTY;
    }
    if (state.cells.empty())
    {
        return c;
    }
    if (q.x < state.lo.x - cell || q.y < state.lo.y - cell || q.z < state.lo.z - cell || q.x > state.hi.x + cell ||
        q.y > state.hi.y + cell || q.z > state.hi.z + cell)
    {
        return c;
    }
    const glm::ivec3 ci            = cellOf(q);
    const Cell*      hit           = nullptr;
    bool             fromNeighbour = false;
    auto             own           = state.cells.find(keyOf(ci.x, ci.y, ci.z));
    if (own != state.cells.end())
    {
        hit = &own->second;
    }
    else
    {
        // A neighbour's (the part of a cell at the crater's wall whose middle is in the rock): solid as compiled.
        // (drypockets) Asked of an empty point as well: a carved one comes here as empty from VR_GeomodPointContents.
        // For solid ones only, every crater's wall had dry pockets, up to half a cell deep, under the water.
        for (int n = 0; n < 6 && !hit; ++n)
        {
            glm::ivec3 d = ci;
            d[n >> 1] += (n & 1) ? -1 : 1;
            const auto it = state.cells.find(keyOf(d.x, d.y, d.z));
            if (it != state.cells.end())
            {
                hit           = &it->second;
                fromNeighbour = true;
            }
        }
    }
    if (!hit)
    {
        // A sloping facet can open only the corner of a cell. Its nearest flooded centre
        // is then diagonal, with all six face neighbours still solid. Try just that corner
        // and require open space between them, never borrowing across a surviving wall.
        const glm::ivec3 d  = ci + glm::ivec3{glm::sign(q - middleOf(ci))};
        const auto       it = state.cells.find(keyOf(d.x, d.y, d.z));
        if (it == state.cells.end() || it->second.lid || it->second.air || !state.world ||
            compiledAt(state.world, q) != CONTENTS_SOLID)
            return c;
        const glm::vec3 from{q}, to{middleOf(d)}, zero{0.f};
        trace_t         path{};
        if (!geomodnet::worldTrace(&from.x, &zero.x, &zero.x, &to.x, path) || path.startsolid || path.allsolid ||
            path.fraction < 1.f)
            return c;
        hit = &it->second;
    }
    const double h = settled ? state.sources[hit->source].level : riseHeight(state.rises[hit->rise], realtime);
    if (q.z >= h)
    {
        return c;
    }
    if (c == CONTENTS_SOLID)
    {
        int carved = 0;
        if (!hull::carvedContents(glm::vec3{q}, carved) || carved != CONTENTS_EMPTY)
        {
            return c; // (solid as compiled and not carved open: the rock round the crater)
        }
    }
    if (fromNeighbour && state.world && compiledAt(state.world, q) != CONTENTS_SOLID)
    {
        return c; // (the map's own air beside a flood)
    }
    return state.sources[hit->source].contents;
}
} // namespace

int contents(const float* p, int c)
{
    return contentsImpl(p, c, false);
}

bool mayAffectColumn(float x, float y, float zlo, float zhi)
{
    if (!state.cells.empty())
    {
        if (x >= state.lo.x - cell && x <= state.hi.x + cell && y >= state.lo.y - cell && y <= state.hi.y + cell &&
            zhi >= state.lo.z - cell && zlo <= state.hi.z + cell)
        {
            return true;
        }
    }
    if (!state.promotedPool.empty())
    {
        if (x >= state.promoLo.x && x <= state.promoHi.x && y >= state.promoLo.y && y <= state.promoHi.y &&
            zhi >= state.promoLo.z && zlo <= state.promoHi.z)
        {
            return true;
        }
    }
    return false;
}

bool mayAffectBox(const glm::vec3& lo, const glm::vec3& hi)
{
    if (!state.cells.empty() && hi.x >= state.lo.x - cell && lo.x <= state.hi.x + cell && hi.y >= state.lo.y - cell &&
        lo.y <= state.hi.y + cell && hi.z >= state.lo.z - cell && lo.z <= state.hi.z + cell)
    {
        return true;
    }
    return !state.promotedPool.empty() && hi.x >= state.promoLo.x && lo.x <= state.promoHi.x &&
           hi.y >= state.promoLo.y && lo.y <= state.promoHi.y && hi.z >= state.promoLo.z && lo.z <= state.promoHi.z;
}

int settledContents(const float* p, int c)
{
    return contentsImpl(p, c, true);
}

bool crossing(const qmodel_t*   world,
              const glm::dvec3& from,
              const glm::dvec3& delta,
              double&           fraction,
              int (*contentsAt)(const glm::vec3&))
{
    if (state.cells.empty() || delta.z == 0.0 || state.world != world)
    {
        return false;
    }
    // Reject a shot clear of every flooded cell (including the neighbours contents() can reach).
    const glm::dvec3 end = from + delta * fraction;
    for (int i = 0; i < 3; ++i)
    {
        if (za::max(from[i], end[i]) < state.lo[i] - cell || za::min(from[i], end[i]) > state.hi[i] + cell)
        {
            return false;
        }
    }

    bool       found = false;
    const auto test  = [&](double level)
    {
        // On the plane is dry, as in contents(). A long trace can end in air or rock past the water.
        if ((from.z >= level) == (from.z + delta.z >= level))
        {
            return;
        }
        const double t = (level - from.z) / delta.z;
        if (t > fraction)
        {
            return;
        }
        const glm::dvec3 p = from + delta * t;
        if (p.x < state.lo.x - cell || p.x > state.hi.x + cell || p.y < state.lo.y - cell || p.y > state.hi.y + cell)
        {
            return;
        }
        // Only a carved crossing: a flooded crater, or the lid opened over an existing pool. Validate
        // both sides against the live world so neither a roof nor the wall beside it makes a splash.
        const glm::dvec3 dz{0.0, 0.0, below};
        if ((!worldtrace::isLiquid(compiledAt(state.world, p - dz)) || suppressedPoint(glm::vec3{p - dz})) &&
            worldtrace::isLiquid(contentsAt(glm::vec3{p - dz})) && contentsAt(glm::vec3{p + dz}) == CONTENTS_EMPTY)
        {
            fraction = t;
            found    = true;
        }
    };

    // Sources are shared by all craters at the same level. Rises are appended in time order and
    // settle after the same interval. Never visit the accumulated cells, polygons or settled rises.
    for (const Source& source : state.sources)
    {
        test(source.level);
    }
    for (za::SizeT i = state.rises.size(); i > 0; --i)
    {
        const Rise& r = state.rises[i - 1];
        if (!riseDone(r, realtime))
        {
            test(riseHeight(r, realtime));
        }
    }
    return found;
}

void finishLoads()
{
    if (state.done.valid())
        state.done.wait();
}

void settleNext()
{
    state.settle = true;
}

float riseOffset(int rise, bool* visible)
{
    if (visible)
    {
        *visible = true;
    }
    const double now = realtime;
    if (rise >= 0)
    {
        if (static_cast<za::SizeT>(rise) >= state.rises.size())
        {
            return 0.f;
        }
        const Rise& r = state.rises[static_cast<za::SizeT>(rise)];
        return riseDone(r, now) ? 0.f : static_cast<float>(riseHeight(r, now) - r.level);
    }
    if (rise <= -2)
    {
        const za::SizeT di = static_cast<za::SizeT>(-(rise + 2));
        if (di >= state.drainSheets.size())
        {
            if (visible)
            {
                *visible = false;
            }
            return 0.f;
        }
        const DrainSheet& ds = state.drainSheets[di];
        if (now >= ds.t0 + ds.duration)
        {
            if (visible)
            {
                *visible = false;
            }
            return 0.f;
        }
        const double f = za::clamp((now - ds.t0) / za::max(ds.duration, 0.1), 0.0, 1.0);
        const double s = f * f * (3.0 - 2.0 * f);
        return static_cast<float>((ds.zEnd - ds.zStart) * s);
    }
    return 0.f;
}

void meshFaces(za::Vector<MeshFace>& out)
{
    out.clear();
    const double now = realtime;
    for (const Surface& s : state.surfaces)
    {
        if (s.rise < 0 || static_cast<za::SizeT>(s.rise) >= state.rises.size())
        {
            continue;
        }
        const Rise& r = state.rises[static_cast<za::SizeT>(s.rise)];
        if (static_cast<za::SizeT>(r.source) >= state.sources.size() || !state.sources[static_cast<za::SizeT>(r.source)].tex)
        {
            continue;
        }
        MeshFace f;
        for (const glm::dvec3& q : s.w)
        {
            f.poly.pushBack(glm::vec3{q});
        }
        f.tex      = state.sources[static_cast<za::SizeT>(r.source)].tex;
        f.contents = state.sources[static_cast<za::SizeT>(r.source)].contents;
        f.rise     = s.rise;
        f.zMin     = static_cast<float>(za::min(r.zStart, r.level));
        f.zMax     = static_cast<float>(za::max(r.zStart, r.level));
        // Each surface was clipped to a single carve box. Snapshot its opening before the mesh job runs.
        f.openingLeaf = geomod::openingLeafAt(f.poly[0]);
        out.pushBack(ZA_MOVE(f));
    }
    for (za::SizeT di = 0; di < state.drainSheets.size(); ++di)
    {
        const DrainSheet& ds = state.drainSheets[di];
        if (now >= ds.t0 + ds.duration || ds.w.size() < 3 || ds.source < 0 ||
            static_cast<za::SizeT>(ds.source) >= state.sources.size() ||
            !state.sources[static_cast<za::SizeT>(ds.source)].tex)
        {
            continue;
        }
        MeshFace f;
        for (const glm::dvec3& q : ds.w)
        {
            f.poly.pushBack(glm::vec3{q});
        }
        f.tex         = state.sources[static_cast<za::SizeT>(ds.source)].tex;
        f.contents    = state.sources[static_cast<za::SizeT>(ds.source)].contents;
        f.rise        = -(static_cast<int>(di) + 2);
        f.zMin        = static_cast<float>(za::min(ds.zStart, ds.zEnd));
        f.zMax        = static_cast<float>(za::max(ds.zStart, ds.zEnd));
        f.openingLeaf = geomod::openingLeafAt(f.poly[0]);
        out.pushBack(ZA_MOVE(f));
    }
}

za::U64 meshKey(const za::Vector<MeshFace>& faces)
{
    if (!state.promotedPool.empty())
    {
        return 0;
    }
    za::U64    h    = 1;
    const auto take = [&h](za::U64 v) { h = (h ^ v) * 0x9e3779b97f4a7c15ull + (h >> 29); };
    const auto bits = [&take](float v)
    {
        za::U32 u;
        ZA_MEMCPY(&u, &v, sizeof(u));
        take(u);
    };
    for (const MeshFace& f : faces)
    {
        take(state.meshEpoch); // (the rises' numbers are of this epoch)
        take(f.poly.size());
        for (const glm::vec3& p : f.poly)
        {
            bits(p.x);
            bits(p.y);
            bits(p.z);
        }
        take(reinterpret_cast<za::U64>(f.tex));
        take(static_cast<za::U32>(f.contents));
        take(static_cast<za::U32>(f.rise));
        take(static_cast<za::U32>(f.openingLeaf));
        bits(f.zMin);
        bits(f.zMax);
    }
    return h != 0 ? h : 1;
}

za::U32 meshGeneration()
{
    return state.meshGen;
}

za::U32 volumeGeneration()
{
    const za::U32 gen       = meshGeneration();
    bool          animating = false;
    const double  now       = realtime;
    for (const Rise& r : state.rises)
    {
        if (!riseDone(r, now))
        {
            animating = true;
            break;
        }
    }
    if (!animating)
    {
        return gen;
    }
    const za::U32 tick = static_cast<za::U32>(za::floor(now / 0.12)) & 0xfffu;
    return gen ^ ((tick + 1u) << 20);
}

void passedSince(double from, double to, za::Vector<PassedBox>& out)
{
    out.clear();
    if (state.cells.empty())
    {
        return;
    }
    for (const Rise& r : state.rises)
    {
        const double a = riseHeightTimed(r, from), b = riseHeightTimed(r, to);
        if (a == b)
        {
            continue;
        }
        PassedBox& box = out.emplaceBack();
        box.lo         = glm::vec3{state.lo - cell};
        box.hi         = glm::vec3{state.hi + cell};
        box.lo.z       = static_cast<float>(za::min(a, b));
        box.hi.z       = static_cast<float>(za::max(a, b));
    }
}

za::U32 meshEpoch()
{
    return state.meshEpoch;
}

bool bounds(glm::vec3& lo, glm::vec3& hi)
{
    if (state.cells.empty() && state.promotedPool.empty())
    {
        return false;
    }
    if (!state.cells.empty())
    {
        lo = glm::vec3{state.lo};
        hi = glm::vec3{state.hi};
    }
    else
    {
        lo = glm::vec3{1e9f};
        hi = glm::vec3{-1e9f};
    }
    return true;
}

namespace
{
// Whether nothing that stops a liquid lies on the line a..b: the map's solid not carved open, a solid runtime brush.
[[nodiscard]] bool openBetween(const glm::dvec3& a, const glm::dvec3& b)
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (!world)
    {
        return true;
    }
    const int steps = za::max(1, static_cast<int>(za::ceil(glm::length(b - a))));
    for (int i = 0; i <= steps; ++i)
    {
        const glm::dvec3 p = a + (b - a) * (static_cast<double>(i) / steps);
        int              c = 0;
        if (compiledAt(world, p) == CONTENTS_SOLID && !(hull::carvedContents(glm::vec3{p}, c) && c == CONTENTS_EMPTY))
        {
            return false;
        }
    }
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), glm::vec3{glm::min(a, b)}, glm::vec3{glm::max(a, b)}, ids);
    for (const int id : ids)
    {
        const brushes::Brush* brush = brushes::find(id);
        if (!brush || brush->faces.empty() || !stopsLiquid(*brush))
        {
            continue;
        }
        double in = 0.0, out = 1.0; // (the line's part inside every face)
        for (const brushes::Face& f : brush->faces)
        {
            const double da = glm::dot(f.normal, a) - f.dist, db = glm::dot(f.normal, b) - f.dist;
            if (da >= 0.0 && db >= 0.0)
            {
                in = 2.0;
                break;
            }
            if (da > 0.0)
            {
                in = za::max(in, da / (da - db));
            }
            else if (db > 0.0)
            {
                out = za::min(out, da / (da - db));
            }
        }
        if (in < out)
        {
            return false;
        }
    }
    return true;
}
} // namespace

void inject(const glm::vec3& at, int contents, int volumeCells)
{
    if (volumeCells <= 0)
    {
        return;
    }
    // (pourfalls) Added to an earlier pour at the same spot only: its stream falls from there. Within poolCells of it
    // (64 units: before), a pour beside an earlier one showed that one's stream, and none of its own.
    constexpr int       spotCells = 2, poolCells = 8, volumeMost = 24000;
    constexpr za::SizeT poursMost = 32, poursApart = 16;
    const glm::ivec3    c    = cellOf(glm::dvec3{at});
    const auto          near = [&](const Injection& inj, const glm::ivec3& seed, const glm::dvec3& from, int reach)
    {
        const glm::ivec3 d = glm::abs(inj.seed - seed);
        return inj.contents == contents && d.x <= reach && d.y <= reach && d.z <= reach &&
               (inj.seed == seed || openBetween(middleOf(inj.seed), from));
    };
    const auto addTo = [&](int reach)
    {
        for (Injection& inj : state.injections)
        {
            if (near(inj, c, glm::dvec3{at}, reach))
            {
                inj.volume = za::min(inj.volume + volumeCells, volumeMost);
                inj.poured += volumeCells;
                state.injectSerial++;
                return true;
            }
        }
        return false;
    };
    if (addTo(spotCells))
    {
        return;
    }
    if (state.injections.size() >= poursApart)
    {
        // Many of them: two earlier ones of this liquid within poolCells made one (its water is the same either way),
        // so that a long pour along a wall never runs out of them.
        for (za::SizeT a = 0; a < state.injections.size(); ++a)
        {
            Injection& into = state.injections[a];
            za::SizeT  b    = a + 1;
            while (b < state.injections.size() &&
                   !(state.injections[b].contents == contents &&
                     near(into, state.injections[b].seed, middleOf(state.injections[b].seed), poolCells)))
            {
                ++b;
            }
            if (b < state.injections.size())
            {
                into.volume = za::min(into.volume + state.injections[b].volume, volumeMost);
                state.injections.erase(state.injections.begin() + b);
                state.injectSerial++;
                break;
            }
        }
    }
    if (state.injections.size() >= poursMost)
    {
        (void)addTo(poolCells);
        return;
    }
    const int volume = za::min(volumeCells, volumeMost);
    state.injections.pushBack(Injection{c, contents, volume, volume});
    state.injectSerial++;
}

void clearInjections()
{
    if (!state.injections.empty())
    {
        state.injections.clear();
        state.injectSerial++;
    }
}

void appendSaveLines(za::String& out)
{
    for (const Injection& inj : state.injections)
    {
        if (inj.volume > 0)
        {
            out += va("// qvrliq %d %d %d %d %d\n", inj.seed.x, inj.seed.y, inj.seed.z, inj.contents, inj.volume);
        }
    }
}

void readSaveLines(const char* text)
{
    state.pendingSavedInjections.clear();
    state.hasPendingSavedInjections = true;
    for (const char* p = text ? strstr(text, "// qvrliq ") : nullptr; p; p = strstr(p + 1, "// qvrliq "))
    {
        int x = 0, y = 0, z = 0, contents = CONTENTS_WATER, vol = 0;
        if (sscanf(p, "// qvrliq %d %d %d %d %d", &x, &y, &z, &contents, &vol) == 5 && vol > 0 &&
            (contents == CONTENTS_WATER || contents == CONTENTS_SLIME || contents == CONTENTS_LAVA))
        {
            state.pendingSavedInjections.pushBack(SavedInjection{glm::ivec3{x, y, z}, contents, za::min(vol, 24000)});
        }
    }
}

void restoreAfterLoad()
{
    if (!state.hasPendingSavedInjections)
    {
        return;
    }
    state.hasPendingSavedInjections = false;
    state.injections.clear();
    for (const SavedInjection& s : state.pendingSavedInjections)
    {
        if (state.injections.size() < 32 && s.volume > 0)
        {
            state.injections.pushBack(Injection{s.seed, s.contents, s.volume});
        }
    }
    state.pendingSavedInjections.clear();
    if (!state.injections.empty())
    {
        state.injectSerial++;
        state.settle = true;
    }
}

za::U32 injectionSerial()
{
    return state.injectSerial;
}

void snapshotInjections(za::Vector<SavedInjection>& out)
{
    out.clear();
    for (const Injection& inj : state.injections)
    {
        if (inj.volume > 0)
        {
            out.pushBack(SavedInjection{inj.seed, inj.contents, inj.volume});
        }
    }
}

void setInjections(const za::Vector<SavedInjection>& in)
{
    const za::Vector<Injection> old = ZA_MOVE(state.injections);
    state.injections.clear();
    for (const SavedInjection& s : in)
    {
        if (state.injections.size() < 32 && s.volume > 0 &&
            (s.contents == CONTENTS_WATER || s.contents == CONTENTS_SLIME || s.contents == CONTENTS_LAVA))
        {
            Injection inj{s.seed, s.contents, za::min(s.volume, 24000)};
            inj.poured = inj.volume;
            for (const Injection& o : old)
            {
                if (o.seed == inj.seed && o.contents == inj.contents)
                {
                    inj.poured = o.poured + za::max(0, inj.volume - o.volume); // (what is new of it)
                    break;
                }
            }
            state.injections.pushBack(inj);
        }
    }
    state.injectSerial++;
}

Stats stats()
{
    Stats s  = state.st;
    s.models = state.modelCount;
    s.spills = static_cast<int>(state.spills.size());
    s.lip    = state.spills.empty() ? 0.0 : state.spills.back().level;
    s.rising = 0;
    for (const Rise& r : state.rises)
    {
        s.rising += !riseDone(r, realtime) ? 1 : 0;
        s.riseTop = r.zStart < 1e29 ? za::max(s.riseTop, r.zStart) : s.riseTop;
    }
    s.obsidian       = state.obsidianMade;
    s.reactions      = state.reactions;
    s.steamBursts    = state.steamBursts;
    s.steamParticles = state.steamParticles;
    s.steamMaxFrame  = state.steamMaxFrame;
    s.splashes       = state.splashes;
    return s;
}

PoolStats poolStats()
{
    PoolStats out;
    for (const auto& kv : state.cells)
    {
        const Cell& c = kv.second;
        if (c.lid || c.source >= state.sources.size())
        {
            continue;
        }
        const Source& s  = state.sources[c.source];
        PoolStat*     ps = nullptr;
        for (PoolStat& p : out.pools)
        {
            if (p.contents == s.contents && za::fabs(p.level - s.level) < 0.05)
            {
                ps = &p;
                break;
            }
        }
        if (!ps)
        {
            PoolStat p;
            p.contents = s.contents;
            p.level    = s.level;
            p.zLo      = 1e30;
            p.zHi      = -1e30;
            out.pools.pushBack(p);
            ps = &out.pools.back();
        }
        const double z0 = cellAt(kv.first).z * cell;
        const double v  = za::clamp((s.level - z0) / cell, 0.0, 1.0);
        ++ps->cells;
        ps->fromPool += c.fromPool ? 1 : 0;
        ps->volume += v;
        ps->zLo = za::min(ps->zLo, z0);
        ps->zHi = za::max(ps->zHi, z0 + cell);
        out.volume += v;
    }
    for (const za::U64 k : state.promotedPool)
    {
        ++out.promoted;
        out.drained += state.cells.find(k) == state.cells.end() ? 1 : 0;
    }
    for (const Cascade& c : state.cascades)
    {
        out.cascades += c.persistent || realtime - c.t0 < c.duration ? 1 : 0;
    }
    return out;
}

KindCounts kindCounts()
{
    KindCounts k;
    if (!state.world)
    {
        return k;
    }
    for (const auto& [key, c] : state.cells)
    {
        if (c.lid || c.source >= state.sources.size())
        {
            continue;
        }
        const int kind = state.sources[c.source].contents;
        k.water += kind == CONTENTS_WATER ? 1 : 0;
        k.slime += kind == CONTENTS_SLIME ? 1 : 0;
        k.lava += kind == CONTENTS_LAVA ? 1 : 0;
        const glm::ivec3 cc{static_cast<int>((key >> 32) & 0xffffu) - 32768,
                            static_cast<int>((key >> 16) & 0xffffu) - 32768,
                            static_cast<int>(key & 0xffffu) - 32768};
        const int        was = compiledAt(state.world, middleOf(cc));
        if ((kind == CONTENTS_LAVA && (was == CONTENTS_WATER || was == CONTENTS_SLIME)) ||
            (was == CONTENTS_LAVA && (kind == CONTENTS_WATER || kind == CONTENTS_SLIME)))
        {
            if (k.overrun++ == 0)
            {
                k.at   = glm::vec3{middleOf(cc)};
                k.from = c.fromPool;
                k.air  = c.air;
            }
        }
    }
    return k;
}

namespace
{

// `vr_geomod_water pools`: the flooded cells by liquid and height (poolStats).
void dumpPools()
{
    const PoolStats ps = poolStats();
    Con_Printf("geomodwater: pools %d volume %.1f promoted %d drained %d cascades %d\n",
               static_cast<int>(ps.pools.size()),
               ps.volume,
               ps.promoted,
               ps.drained,
               ps.cascades);
    for (const PoolStat& p : ps.pools)
    {
        Con_Printf("geomodwater: pool kind %d level %.2f cells %d fromPool %d volume %.1f z %.0f..%.0f\n",
                   p.contents,
                   p.level,
                   p.cells,
                   p.fromPool,
                   p.volume,
                   p.zLo,
                   p.zHi);
    }
}

// `vr_geomod_water boxes`: each box, whether a liquid meets it, its carved cells and those next to a liquid.
void dumpBoxes()
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (!world)
    {
        return;
    }
    Pieces pieces;
    state.done.wait(); // (the pieces' bounds: a job's)
    gatherPieces(pieces);
    bucketAll(pieces);
    const za::Vector<glm::dvec3>& boxes = geomod::boxList();
    for (za::SizeT k = 0; k + 1 < boxes.size(); k += 2)
    {
        const bool       wet  = liquidIn(world->nodes, boxes[k] - cell, boxes[k + 1] + cell);
        int              open = 0, nextTo = 0;
        const glm::ivec3 a = cellOf(boxes[k]), b = cellOf(boxes[k + 1]);
        for (int x = a.x; wet && x <= b.x; ++x)
        {
            for (int y = a.y; y <= b.y; ++y)
            {
                for (int z = a.z; z <= b.z; ++z)
                {
                    const glm::dvec3 m = middleOf(glm::ivec3{x, y, z});
                    if (!carvedOpen(world, pieces, m))
                    {
                        continue;
                    }
                    ++open;
                    for (int n = 0; n < 6; ++n)
                    {
                        glm::dvec3 q = m;
                        q[n >> 1] += (n & 1) ? -cell : cell;
                        nextTo += worldtrace::isLiquid(compiledAt(world, q)) ? 1 : 0;
                    }
                }
            }
        }
        Con_Printf("geomodwater_box: %d (%.0f %.0f %.0f)-(%.0f %.0f %.0f) wet=%d open=%d nextto=%d\n",
                   static_cast<int>(k / 2),
                   boxes[k].x,
                   boxes[k].y,
                   boxes[k].z,
                   boxes[k + 1].x,
                   boxes[k + 1].y,
                   boxes[k + 1].z,
                   wet ? 1 : 0,
                   open,
                   nextTo);
    }
}

// (questbugs) `vr_geomod_water why`: what keeps the floods from being worked out (update's gates), then a working
// out done at once and what it met (Job's counts), applied as update would.
void why(int pending, int step)
{
    const qmodel_t* world = hull::carvedWorldModel();
    Con_Printf(
        "geomodwater_why: world=%d same=%d version=%u/%u serial=%u/%u boxes=%d/%d staging=%d pending=%d step=%d "
        "job=%d ready=%d sv=%d builds=%d\n",
        world ? 1 : 0,
        world && state.world == world ? 1 : 0,
        state.version,
        geomod::version(),
        state.serial,
        brushes::editSerial(),
        state.boxes,
        geomod::boxCount(),
        geomod::staging() ? 1 : 0,
        pending,
        step,
        state.job ? 1 : 0,
        state.job && state.done.ready() ? 1 : 0,
        VR_HostsWorld() ? 1 : 0,
        state.st.builds);
    if (!world || geomod::boxCount() == 0)
    {
        return;
    }
    if (state.job)
    {
        state.done.get();
        za::UniquePtr<Job> old = ZA_MOVE(state.job);
        if (old->world == world)
        {
            apply(*old);
        }
    }
    gather(world, geomod::boxCount());
    state.done.get();
    za::UniquePtr<Job> j = ZA_MOVE(state.job);
    Con_Printf(
        "geomodwater_why: job wetboxes=%d nextto=%d open=%d over=%d breaches=%d promoted=%d found=%d pieces=%d "
        "sources=%d cells=%d spills=%d floods=%d\n",
        j->wetBoxes,
        j->nextTo,
        j->open,
        j->over,
        j->breaches,
        j->promoted,
        j->promoFound,
        static_cast<int>(j->pieces.all.size()),
        static_cast<int>(j->sources.size()),
        static_cast<int>(j->cells.size()),
        static_cast<int>(j->spills.size()),
        j->floods);
    for (const Source& s : j->sources)
    {
        Con_Printf("geomodwater_why: source contents=%d level=%.3f\n", s.contents, s.level);
    }
    apply(*j);
}

// (geoflood) `vr_geomod_water slice <z> <x0> <y0> <x1> <y1>`: the cells of one layer (the one holding z) as the floods'
// working out sees them, a row a y (north first), a letter a cell:
//   ~ the map's liquid   _ the map's air   W flooded   L a lid   # rock (solid, not carved)
//   O carved open and dry   b carved in the hull but in no box   p ... in no promoted brush   x in a world piece
//   ? open by the lists, solid in the hull
void slice()
{
    const qmodel_t* world = hull::carvedWorldModel();
    // (fluidprop) `slice xz <y> <x0> <z0> <x1> <z1>`: a section along x (a row a z, the top first) at y.
    const bool xz = Cmd_Argc() > 1 + 6 && !q_strcasecmp(Cmd_Argv(2), "xz");
    const int  a0 = xz ? 3 : 2;
    if (!world || geomod::boxCount() == 0 || Cmd_Argc() < a0 + 5)
    {
        Con_Printf("geomodwater_slice: [xz] <z or y> <x0> <y0 or z0> <x1> <y1 or z1> (a carved world)\n");
        return;
    }
    state.done.wait();
    za::UniquePtr<Job> j = listsOf(world, geomod::boxCount());
    bucketAll(j->boxp);
    bucketAll(j->pieces);
    bucketAll(j->promo);
    const double     fix = atof(Cmd_Argv(a0));
    const double     x0 = atof(Cmd_Argv(a0 + 1)), v0 = atof(Cmd_Argv(a0 + 2));
    const double     x1 = atof(Cmd_Argv(a0 + 3)), v1 = atof(Cmd_Argv(a0 + 4));
    const glm::ivec3 a  = cellOf(xz ? glm::dvec3{x0, fix, v0} : glm::dvec3{x0, v0, fix});
    const glm::ivec3 b  = cellOf(xz ? glm::dvec3{x1, fix, v1} : glm::dvec3{x1, v1, fix});
    const int        r0 = xz ? a.z : a.y, r1 = xz ? b.z : b.y;
    Con_Printf("geomodwater_slice: %s %.0f x %.0f..%.0f, rows %.0f down to %.0f\n",
               xz ? "y" : "z",
               fix,
               a.x * cell,
               (b.x + 1) * cell,
               (r1 + 1) * cell,
               r0 * cell);
    char line[256];
    for (int r = r1; r >= r0; --r)
    {
        int n = 0;
        for (int x = a.x; x <= b.x && n < 250; ++x)
        {
            const glm::ivec3 c        = xz ? glm::ivec3{x, a.y, r} : glm::ivec3{x, r, a.z};
            const glm::dvec3 m        = middleOf(c);
            const int        cc       = compiledAt(world, m);
            const za::U64    k        = keyOf(c.x, c.y, c.z);
            const auto       it       = state.cells.find(k);
            int              hc       = 0;
            const bool       hullOpen = hull::carvedContents(glm::vec3{m}, hc) && hc == CONTENTS_EMPTY;
            char             ch       = '#';
            if (it != state.cells.end())
            {
                const Source& s = state.sources[it->second.source];
                ch              = it->second.lid   ? 'L'
                                  : m.z >= s.level ? 'v' // (v: a flooded cell whose middle is over its level)
                                  : hullOpen       ? (s.contents == CONTENTS_LAVA ? 'A' : 'W')
                                                   : 'w'; // (w: flooded, its middle solid in the hull)
            }
            else if (worldtrace::isLiquid(cc))
            {
                ch = state.promotedPool.find(k) != state.promotedPool.end() ? 'd' : '~'; // (d: a pool's, drained)
            }
            else if (cc != CONTENTS_SOLID)
            {
                ch = '_';
            }
            else if (openIn(*j, m, cc))
            {
                ch = hullOpen ? 'O' : '?';
            }
            else if (hullOpen)
            {
                ch = !inPiece(j->boxp, m) ? 'b' : !inPiece(j->promo, m) ? 'p' : 'x';
            }
            line[n++] = ch;
        }
        line[n] = 0;
        Con_Printf("geomodwater_slice: %5.0f %s\n", (r + 0.5) * cell, line);
    }
}

// (floodsync) `vr_geomod_water cells`: the sources, then every flooded cell, a line a run along x of one kind and level
// (the multiplayer tests compare a client's with the host's: the hash only says that they differ).
void dumpCells()
{
    for (za::SizeT i = 0; i < state.sources.size(); ++i)
    {
        Con_Printf("geomodwater_source: %d kind %d level %.5f\n",
                   static_cast<int>(i),
                   state.sources[i].contents,
                   state.sources[i].level);
    }
    const auto what = [](const Cell& c) { return (c.lid ? 1 : 0) | (c.air ? 2 : 0) | (c.fromPool ? 4 : 0); };
    for (const auto& kv : state.cells)
    {
        const glm::ivec3 c    = cellAt(kv.first);
        const auto       same = [&](int x)
        {
            const auto it = state.cells.find(keyOf(x, c.y, c.z));
            return it != state.cells.end() && it->second.source == kv.second.source && what(it->second) == what(kv.second);
        };
        if (same(c.x - 1))
        {
            continue; // (a run's later cell: said with its first)
        }
        int last = c.x;
        while (same(last + 1))
        {
            ++last;
        }
        const Source& s = state.sources[kv.second.source];
        Con_Printf("geomodwater_cells: %d %d %d..%d kind %d level %.3f what %d\n",
                   c.z,
                   c.y,
                   c.x,
                   last,
                   s.contents,
                   s.level,
                   what(kv.second));
    }
    Con_Printf("geomodwater_cells: end\n");
}

// (geoflood) `vr_geomod_water at <x> <y> <z>`: what the floods' working out makes of a point, each of its tests.
void at(int (*hostedContents)(float*))
{
    const qmodel_t* world = hull::carvedWorldModel();
    if (!world || geomod::boxCount() == 0 || Cmd_Argc() < 5)
    {
        Con_Printf("geomodwater_at: <x> <y> <z> (a carved world)\n");
        return;
    }
    state.done.wait();
    za::UniquePtr<Job> j = listsOf(world, geomod::boxCount());
    bucketAll(j->boxp);
    bucketAll(j->pieces);
    bucketAll(j->promo);
    const glm::dvec3 p{atof(Cmd_Argv(2)), atof(Cmd_Argv(3)), atof(Cmd_Argv(4))};
    const glm::ivec3 c  = cellOf(p);
    int              hc = 0;
    const bool       hk = hull::carvedContents(glm::vec3{p}, hc);
    vec3_t           pf{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    Con_Printf(
        "geomodwater_at: (%.1f %.1f %.1f) cell (%d %d %d) compiled=%d hull=%d/%d now=%d box=%d promo=%d piece=%d "
        "flooded=%d\n",
        p.x,
        p.y,
        p.z,
        c.x,
        c.y,
        c.z,
        compiledAt(world, p),
        hk ? 1 : 0,
        hc,
        hostedContents(pf),
        inPiece(j->boxp, p) ? 1 : 0,
        inPiece(j->promo, p) ? 1 : 0,
        inPiece(j->pieces, p) ? 1 : 0,
        state.cells.find(keyOf(c.x, c.y, c.z)) != state.cells.end() ? 1 : 0);
}

} // namespace

QVR_DEBUG_CMD void waterReport(int pending, int step, int (*hostedContents)(float*))
{
    if (handleCostCommand())
        return;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "slice"))
    {
        slice();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "at"))
    {
        at(hostedContents);
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "cells"))
    {
        dumpCells();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "boxes"))
    {
        dumpBoxes();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "pools"))
    {
        dumpPools();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "trace"))
    {
        state.trace = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) != 0 : !state.trace;
        Con_Printf("geomodwater: trace %s\n", state.trace ? "on" : "off");
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "why"))
    {
        why(pending, step);
        return;
    }
    updateFloods(VR_HostsWorld() && pending > 0);
    const Stats s = stats();
    Con_Printf(
        "geomodwater: side=%s floods=%d cells=%d polys=%d models=%d rising=%d builds=%d ms=%.2f job=%.2f "
        "spills=%d hash=%08x\n",
        VR_HostsWorld() ? "server" : "replica",
        s.floods,
        s.cells,
        s.polys,
        s.models,
        s.rising,
        s.builds,
        s.ms,
        s.jobMs,
        s.spills,
        s.hash);
}

} // namespace qvr::geomodwater
