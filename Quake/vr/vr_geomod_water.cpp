// vr_geomod_water.cpp -- the carved world's floods; see vr_geomod_water.hpp.

#include "q_types.h"
#include <stdio.h>
#include <stdlib.h>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "bspfile.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "client.h"
#include "render.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "strl_fn.h"
#include "sys.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_render.h"
#include "vr_blastcarve.hpp"
#include "vr_brushes.hpp"
#include "vr_brushes_internal.hpp"
#include "vr_geomod.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_physics.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "vr_water.hpp"
#include "vr_geomod_water.hpp"

namespace qvr::geomodwater
{
namespace
{

using brushes::detail::Winding;

constexpr double cell        = 8.0;   // the grid's cell (units)
constexpr double quarter     = 2.0;   // a cell's eight quarters' middles: this far from its own, each way (slivers)
constexpr double riseSeconds = 0.8;   // a new flood's rise from its lowest cell to the surface
constexpr double fxEvery     = 0.2;   // its splashes and sloshes at the breach while it rises (seconds apart)
constexpr int    maxCells    = 40000; // the most cells flooded (a flood past it stops there: 20M cubic units)
constexpr double below       = 0.05;  // the surface's outline taken this far under it
constexpr double jobWaitMax  = 0.25;  // a working out no worker took this long (seconds) is run on the main thread

// A liquid met: its kind, surface height and look (one a kind and height: two pools at one height share it).
struct Source
{
    int        contents = CONTENTS_WATER;
    double     level    = 0.0;
    texture_t* tex      = nullptr;
    float      vecs[2][4]{};
};

// The flood's part a working out added: it rises from zStart (its lowest cell's bottom) to the level.
struct Rise
{
    double     t0 = 0.0, zStart = 0.0, level = 0.0;
    glm::dvec3 breach{0.0}; // its cells' middle that met the liquid, at the surface
    int        source  = 0;
    bool       settled = false;
    double     fxNext  = 0.0;
    int        fxCount = 0;
};

// A flood's spill over its lip onto the map's own air (the level held there): splashes and sloshes for a while.
struct SpillFx
{
    glm::dvec3 at{0.0}, dir{0.0};
    double     level = 0.0, next = 0.0, until = 0.0;
    int        count = 0;
};

struct Cell
{
    za::U16 source = 0;
    za::U16 rise   = 0;
    // (geomodwater3) A lid: a carved cell over the liquid's top that is its surface (a floor whose underside was the
    // liquid's top, opened from above): nothing in it the liquid's (over the surface), only the surface drawn there.
    bool lid = false;
};

// A surface's model: the polygons of one rise, both ways up, in one runtime brush slot.
struct FloodModel
{
    brushes::detail::Built built;
    qmodel_t               mod{};
    entity_t               ent{};
    int                    slot = -1;
    int                    rise = 0;
    za::U32                epoch{0};
    bool                   uploaded{false};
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

struct Surface
{
    Winding w;
    int     rise = 0;
    za::U64 key  = 0; // the flooded cell under it (its rise's, once applied)
};

// Convex volumes bucketed on a 64-unit grid for the cells' tests (world pieces, promoted brushes, boxes).
struct Pieces
{
    za::Vector<Piece*>                                     all; // (the state's, kept while a job runs; or `own`)
    za::Vector<Piece>                                      own;
    ankerl::unordered_dense::map<za::U64, za::Vector<int>> grid;
    za::Vector<int>                                        big; // (too big to bucket: met everywhere)
    // How near a volume's face a point is on it: the world pieces' seamSlack (inPiece), else none (a box, a promoted
    // brush: as they are).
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
};

// A working out on the job pool: the carved world's state it reads, taken on the main thread (gather), and what it
// found from those alone (solve), applied on the main thread when done: the same lists, the same floods, whenever it
// runs. The compiled world's BSP (its leaves, textures) is read there too: a map's, unchanged until it goes (and a map
// change waits for the job: reset).
struct Job
{
    const qmodel_t*        world    = nullptr;
    unsigned               version  = 0;
    za::U32                serial   = 0;
    int                    boxCount = 0;
    za::Vector<glm::dvec3> boxes;
    Pieces                 boxp, pieces, promo; // the boxes; the world pieces; the promoted brushes (their faces)
    za::Vector<Source>     sources;             // state's at the gather, and those found (state's indices kept)
    // Found:
    ankerl::unordered_dense::map<za::U64, Cell> cells; // (their rise: assigned when applied)
    za::Vector<za::U64>                         breach;
    za::Vector<Spill>                           spills;
    za::Vector<Surface>                         surfaces;
    glm::dvec3                                  lo{1e30}, hi{-1e30};
    int                                         floods = 0;
    za::U32                                     hash   = 0;
    double                                      ms     = 0.0;
    // (questbugs) What it met, for `vr_geomod_water why`: the boxes a liquid meets, their compiled solid cells next to
    // a liquid, those of them carved open, those over the liquid's level, the breaches; the promoted brushes and those
    // whose planes were found.
    int wetBoxes = 0, nextTo = 0, open = 0, over = 0, breaches = 0, promoted = 0, promoFound = 0;
};

struct State
{
    const qmodel_t*                                world   = nullptr;
    unsigned                                       version = 0;
    za::U32                                        serial  = 0;
    int                                            boxes   = 0;
    ankerl::unordered_dense::map<za::U64, Cell>    cells;
    glm::dvec3                                     lo{0.0}, hi{0.0}; // the flooded cells' bounds
    za::Vector<Source>                             sources;
    za::Vector<Rise>                               rises;
    za::Vector<Surface>                            surfaces;
    za::Vector<za::UniquePtr<FloodModel>>          models;
    ankerl::unordered_dense::map<int, PieceBounds> pieceBounds; // a world piece's bounds by its id (its revision's)
    za::Vector<unsigned>                           flatLight;   // a slot's lightmap: the light straight on
    bool                                           modelsStale = false;
    bool                                           settle      = false;
    Stats                                          st;
    ankerl::unordered_dense::map<int, za::UniquePtr<Piece>> promo; // a promoted brush's planes and bounds (by its index)
    za::Vector<SpillFx> spills;
    za::UniquePtr<Job>  job; // the working out on the pool (null: none)
    jobs::Future<void>  done;
    double              gatherMs = 0.0;
    double              postedAt = 0.0; // when the job was posted (Sys_DoubleTime)
    // (geomodwater2) the wave mesh's view of the surfaces (meshFaces): changed with them; the rises numbered anew
    za::U32 meshGen = 0, meshEpoch = 0;
    int     settledRises = 0;
};
State state; // seat-shared: the carved world's floods (one world: the server's, or a remote client's replica)

// (floodtime) The floods' cost a carve (costAdd; `vr_geomod_water cost`).
struct CarveCost
{
    double ms[static_cast<int>(CostStep::Count)] = {};
    double frameWorst = 0.0, frameSum = 0.0; // the main thread's most in one frame; the frame's so far
    int    frame = -1, meshBuilds = 0, cells = 0, polys = 0;
    // Its frames in the profiler's history (their periods and our CPU), from its first main-thread step to its last,
    // folded in as they end (costFold): all of them, and those with a step of the flood's.
    unsigned long long                       first = 0, last = 0, folded = 0;
    za::InPlaceVector<unsigned long long, 8> stepFrames;
    int                                      frames = 0, late = 0, stepLate = 0;
    float                                    periodWorst = 0.f, stepPeriodWorst = 0.f, stepCpuWorst = 0.f;
};
constexpr za::SizeT   costKept = 256;
za::Vector<CarveCost> costLog; // seat-shared: a debug readout (the first costKept carves' rows since `cost clear`)
bool                  costEnabled = false; // seat-shared: opt in with cost on (legacy benchmarks use cost clear)
bool                  costFull    = false; // seat-shared: true once costLog reached costKept
bool floodsOff = false; // seat-shared: a debug switch (`vr_geomod_water off|on`: no floods, a cost run's control)

// A carve's frames that have ended since the last call folded into its row (late: over one and a half display periods,
// a missed refresh; the mock headset tells no period: 72 Hz's).
void costFold(CarveCost& c)
{
    const unsigned long long next = profile::nextFrameSerial();
    if (c.first == 0 || next == 0)
    {
        return;
    }
    const unsigned long long recorded = next - 1;
    const unsigned long long hist     = static_cast<unsigned long long>(profile::frameHistorySize);
    const unsigned long long oldest   = recorded >= hist ? recorded - hist + 1 : 0;
    const unsigned long long end      = za::min(recorded, c.last);
    const double             display  = profile::displayPeriodMs();
    const float              lateMs   = static_cast<float>((display > 0.0 ? display : 1000.0 / 72.0) * 1.5);
    for (unsigned long long s = za::max(za::max(c.folded + 1, c.first), oldest); s <= end; ++s)
    {
        c.folded = s;
        profile::FrameSample fs;
        if (recorded - s >= hist || !profile::frameSample(static_cast<int>(recorded - s), fs))
        {
            continue;
        }
        ++c.frames;
        c.periodWorst = za::max(c.periodWorst, fs.periodMs);
        c.late += fs.periodMs > lateMs ? 1 : 0;
        bool step = false;
        for (const unsigned long long f : c.stepFrames)
        {
            step |= f == s;
        }
        if (step)
        {
            c.stepPeriodWorst = za::max(c.stepPeriodWorst, fs.periodMs);
            c.stepCpuWorst    = za::max(c.stepCpuWorst, fs.cpuMs);
            c.stepLate += fs.periodMs > lateMs ? 1 : 0;
        }
    }
    if (c.folded < end)
    {
        c.folded = end;
    }
}

[[nodiscard]] constexpr bool costOnMain(const CostStep s)
{
    return s != CostStep::Job && s != CostStep::MeshBuild;
}

void dropModels()
{
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        if (m->slot >= 0 && m->epoch == brushes::slotEpoch())
        {
            R_RuntimeBrushUpload(m->slot, nullptr, 0, nullptr, 0, nullptr, 0);
            brushes::freeRenderSlot(m->slot);
        }
    }
    state.models.clear();
}

void reset()
{
    if (state.done.valid())
    {
        state.done.get(); // (its world going: waited for, dropped)
    }
    state.job.reset();
    state.promo.clear();
    state.spills.clear();
    dropModels();
    state.cells.clear();
    state.sources.clear();
    state.rises.clear();
    state.surfaces.clear();
    state.pieceBounds.clear();
    state.world   = nullptr;
    state.version = 0;
    state.serial  = 0;
    state.boxes   = 0;
    state.st      = Stats{};
    state.meshGen++;
    state.meshEpoch++;
    state.settledRises = 0;
}
mem::Reset serverWorldReset{"geomodwater", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: a registration
mem::Reset clientStateReset{"geomodwater replica",
                            mem::ResetEvent::ClientState,
                            mem::ResetPhase::State,
                            &reset}; // seat-shared: a registration

// ---------------------------------------------------------------------------------------------------------------------
// The world as compiled and as carved.

[[nodiscard]] int compiledAt(const qmodel_t* world, const glm::dvec3& p)
{
    vec3_t    q{static_cast<float>(p.x), static_cast<float>(p.y), static_cast<float>(p.z)};
    const int c = Mod_PointInLeaf(q, const_cast<qmodel_t*>(world))->contents;
    return worldtrace::liquidKind(c) ? worldtrace::liquidKind(c) : c;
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
    return worldtrace::isLiquid(node->contents);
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

void gatherPieces(Pieces& out)
{
    ankerl::unordered_dense::map<int, PieceBounds> keep;
    out.slack = seamSlack;
    brushes::forEach([&](const brushes::Brush& b)
    {
        // (a ghost: a func_illusionary's piece, never solid -- a flood goes through it, as everything else does)
        if (!geomod::isWorldPiece(b.group) || geomod::isGhostPiece(b.group))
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

[[nodiscard]] bool riseDone(const Rise& r, double now)
{
    return r.settled || now - r.t0 >= riseSeconds;
}

[[nodiscard]] double riseHeight(const Rise& r, double now)
{
    if (r.settled)
    {
        return r.level;
    }
    const double f = za::clamp((now - r.t0) / riseSeconds, 0.0, 1.0);
    return r.zStart + (r.level - r.zStart) * f * f * (3.0 - 2.0 * f);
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

void makeSurfaces(Job& j)
{
    j.surfaces.clear();
    const za::Vector<glm::dvec3>& boxes = j.boxes;
    for (za::SizeT si = 0; si < j.sources.size(); ++si)
    {
        bool used[2]{};
        for (const auto& kv : j.cells)
        {
            used[kv.second.lid ? 1 : 0] |= kv.second.source == si;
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

[[nodiscard]] glm::ivec3 cellAt(za::U64 key)
{
    return glm::ivec3{static_cast<int>((key >> 32) & 0xffff) - 32768,
                      static_cast<int>((key >> 16) & 0xffff) - 32768,
                      static_cast<int>(key & 0xffff) - 32768};
}

// The floods from the job's lists alone (on the pool). A breach: a carved cell next to a liquid below its surface;
// its flood: the carved cells joined to it below that surface -- unless they meet the map's own air (not liquid)
// below it, a lip: then the flood's surface is the lowest lip's height (the liquid spills there and stops), the cells
// below it joined to the breach under it.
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
        }
    }
    j.wetBoxes = static_cast<int>(wet.size());
    struct Seed
    {
        za::U64    key = 0;
        glm::ivec3 c{0};
        int        source = 0;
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
                                    lids.pushBack(Seed{key, glm::ivec3{x, y, z}, src}); // (the liquid under it, its top)
                                }
                                continue;
                            }
                            if (sliver)
                            {
                                slivers.pushBack(Seed{key, glm::ivec3{x, y, z}, src});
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
    za::Vector<glm::ivec3>                        comp, kept;
    za::Vector<za::U64>                           compSeeds;
    ankerl::unordered_dense::map<za::U64, za::U8> member;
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
                    t            = openIn(j, m, cc) ? 2 : cc == CONTENTS_EMPTY ? 3 : 1;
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
                // The map's own air: the opening's bottom (this cell's floor; its top, for air above it).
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
        int src = s.source;
        if (lip < level - 0.01)
        {
            // Past the lip nothing fills: the cells under it joined to a breach under it.
            src = sourceAt(j, middleOf(s.c), source.contents, lip, &source);
            member.clear();
            for (const glm::ivec3& c : comp)
            {
                member[keyOf(c.x, c.y, c.z)] = 1;
            }
            kept.clear();
            za::Vector<za::U64> under;
            for (const za::U64 k : compSeeds)
            {
                const glm::ivec3 c = cellAt(k);
                if (middleOf(c).z < lip)
                {
                    member[k] = 2;
                    kept.pushBack(c);
                    under.pushBack(k);
                }
            }
            for (za::SizeT qi = 0; qi < kept.size(); ++qi)
            {
                const glm::ivec3 c = kept[qi];
                for (int n = 0; n < 6; ++n)
                {
                    glm::ivec3 d = c;
                    d[n >> 1] += (n & 1) ? -1 : 1;
                    const auto it = member.find(keyOf(d.x, d.y, d.z));
                    if (it != member.end() && it->second == 1 && middleOf(d).z < lip)
                    {
                        it->second = 2;
                        kept.pushBack(d);
                    }
                }
            }
            comp      = ZA_MOVE(kept);
            compSeeds = ZA_MOVE(under);
            j.spills.pushBack(Spill{static_cast<za::U16>(src), lipAt, lipDir}); // (spilling with nothing under it too)
        }
        for (const glm::ivec3& c : comp)
        {
            Cell fc;
            fc.source                     = static_cast<za::U16>(src);
            j.cells[keyOf(c.x, c.y, c.z)] = fc;
            j.lo                          = glm::min(j.lo, glm::dvec3{c} * cell);
            j.hi                          = glm::max(j.hi, (glm::dvec3{c} + 1.0) * cell);
        }
        for (const za::U64 k : compSeeds)
        {
            j.breach.pushBack(k);
        }
    }
    // (geoflood) The slivers along a liquid: flooded as it, unless a carved cell beside one is not (dry, or held lower
    // at a lip: the liquid stops at the breach there, its slivers with it).
    for (const Seed& s : slivers)
    {
        bool held = false;
        for (int n = 0; n < 6 && !held; ++n)
        {
            glm::ivec3 d = s.c;
            d[n >> 1] += (n & 1) ? -1 : 1;
            const za::U64 key = keyOf(d.x, d.y, d.z);
            const auto    it  = tested.find(key);
            if (it == tested.end() || (it->second != 2 && it->second != 4) || middleOf(d).z >= j.sources[s.source].level)
            {
                continue;
            }
            const auto fc = j.cells.find(key);
            held          = fc == j.cells.end() || fc->second.source != s.source;
        }
        if (held)
        {
            continue;
        }
        Cell fc;
        fc.source      = static_cast<za::U16>(s.source);
        j.cells[s.key] = fc;
        j.lo           = glm::min(j.lo, glm::dvec3{s.c} * cell);
        j.hi           = glm::max(j.hi, (glm::dvec3{s.c} + 1.0) * cell);
    }
    // (geomodwater3) The lids no flood took: the liquid's surface drawn in them, at its top (makeSurfaces).
    for (const Seed& s : lids)
    {
        if (j.cells.find(s.key) != j.cells.end())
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
    for (za::SizeT s = 0; s < j.sources.size(); ++s)
    {
        bool used = false;
        for (const auto& kv : j.cells)
        {
            used |= kv.second.source == s;
        }
        j.floods += used ? 1 : 0;
    }
    j.ms = (Sys_DoubleTime() - t0) * 1000.0;
}

// The job's lists taken from the carved world (main thread) and the job posted.
[[nodiscard]] za::UniquePtr<Job> listsOf(const qmodel_t* world, int boxCount)
{
    za::UniquePtr<Job> j = za::makeUnique<Job>();
    j->world             = world;
    j->version           = geomod::version();
    j->serial            = brushes::editSerial();
    j->boxCount          = boxCount;
    j->boxes             = geomod::boxList();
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
    // (no box a liquid meets: no flood, nothing more taken; the job finds none)
    bool wet = false;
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
        j->sources = state.sources;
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

// The job's floods made the world's (main thread): its new cells rise (their rise: their source's lowest cell to its
// surface), the old keep theirs.
void apply(Job& j)
{
    const double                                t0     = Sys_DoubleTime();
    const double                                now    = realtime;
    const bool                                  settle = state.settle || state.world != j.world;
    ankerl::unordered_dense::map<za::U64, Cell> old    = ZA_MOVE(state.cells);
    state.settle                                       = false;
    if (state.world != j.world)
    {
        state.rises.clear();
        old.clear();
        state.meshEpoch++;
        state.settledRises = 0;
    }
    state.sources = ZA_MOVE(j.sources);
    state.cells   = ZA_MOVE(j.cells);
    state.lo      = j.lo;
    state.hi      = j.hi;
    za::Vector<int> riseOf, breachCount;
    riseOf.resize(state.sources.size(), -1);
    breachCount.resize(state.sources.size(), 0);
    for (auto& kv : state.cells)
    {
        const glm::ivec3 ci = cellAt(kv.first);
        const auto       it = old.find(kv.first);
        if (it != old.end() && it->second.source == kv.second.source)
        {
            kv.second.rise = it->second.rise;
            continue;
        }
        int& r = riseOf[kv.second.source];
        if (r < 0)
        {
            Rise nr;
            nr.t0      = now;
            nr.zStart  = 1e30;
            nr.level   = state.sources[kv.second.source].level;
            nr.source  = kv.second.source;
            nr.settled = settle;
            nr.fxNext  = now;
            state.rises.pushBack(nr);
            r = static_cast<int>(state.rises.size()) - 1;
        }
        Rise& rise     = state.rises[static_cast<za::SizeT>(r)];
        rise.zStart    = za::min(rise.zStart, static_cast<double>(ci.z) * cell);
        kv.second.rise = static_cast<za::U16>(r);
    }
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
        }
    }
    if (state.world != j.world)
    {
        state.spills.clear();
    }
    for (const Spill& sp : j.spills)
    {
        bool known = false;
        for (const SpillFx& f : state.spills)
        {
            known |= glm::length(f.at - sp.at) < 1.0;
        }
        if (!known)
        {
            SpillFx f;
            f.at    = sp.at;
            f.dir   = sp.dir;
            f.level = state.sources[sp.source].level;
            f.next  = now + riseSeconds * 0.5;
            f.until = settle ? 0.0 : now + riseSeconds + 3.0;
            state.spills.pushBack(f);
        }
    }
    state.surfaces = ZA_MOVE(j.surfaces);
    for (Surface& s : state.surfaces)
    {
        const auto it = state.cells.find(s.key);
        s.rise        = it != state.cells.end() ? it->second.rise : 0;
    }
    state.modelsStale = true;
    state.world       = j.world;
    state.version     = j.version;
    state.serial      = j.serial;
    state.boxes       = j.boxCount;
    state.st.floods   = j.floods;
    state.st.cells    = static_cast<int>(state.cells.size());
    state.st.polys    = static_cast<int>(state.surfaces.size());
    state.st.hash     = j.hash;
    state.st.builds++;
    state.st.jobMs    = j.ms;
    state.st.ms       = state.gatherMs + (Sys_DoubleTime() - t0) * 1000.0;
    state.st.gatherMs = state.gatherMs;
    state.meshGen++;
    costAdd(CostStep::Apply, state.st.ms - state.gatherMs);
    costAdd(CostStep::Job, j.ms);
}

// The floods worked out again when the carved world changed (not while a promote is under way: its pieces hidden), on
// the job pool: applied a frame or more later (at once for a loaded game's: `settle`).
void update()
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
    const int boxes = floodsOff ? 0 : geomod::boxCount();
    if (boxes == 0)
    {
        if (state.world != world || !state.cells.empty() || !state.models.empty())
        {
            reset();
            state.world = world;
        }
        return;
    }
    if (state.world == world && state.version == geomod::version() && state.serial == brushes::editSerial() &&
        state.boxes == boxes)
    {
        return;
    }
    if (geomod::staging() || (sv.active && blastcarve::pending() > 0))
    {
        return; // (a crater's steps under way: worked out once, when its last is made)
    }
    gather(world, boxes);
    if (state.settle)
    {
        state.done.get();
        za::UniquePtr<Job> j = ZA_MOVE(state.job);
        apply(*j);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// The surfaces' models.

void fillModel(FloodModel& fm, const za::Vector<const Surface*>& polys, const Source& src, int index)
{
    using brushes::detail::Built;
    Built& b            = fm.built;
    b                   = Built{};
    b.leafs[0].contents = CONTENTS_EMPTY;
    b.leafs[1].contents = CONTENTS_EMPTY;
    const double level  = src.level;
    mplane_t     plane{};
    plane.normal[2] = 1.f;
    plane.dist      = static_cast<float>(level);
    plane.type      = PLANE_Z;
    b.planes.pushBack(plane);
    mtexinfo_t ti{};
    for (int a = 0; a < 2; ++a)
    {
        for (int i = 0; i < 4; ++i)
        {
            ti.vecs[a][i] = src.vecs[a][i];
        }
    }
    ti.texnum = 0;
    ti.flags  = TEX_SPECIAL;
    b.texinfo.pushBack(ti);
    b.textures.pushBack(src.tex);
    b.used.pushBack(0);
    const int type = src.tex ? src.tex->type : TEXTYPE_WATER;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        b.texofs[i] = i > type ? 1 : 0;
    }
    const int liquidFlag = src.contents == CONTENTS_SLIME  ? SURF_DRAWSLIME
                           : src.contents == CONTENTS_LAVA ? SURF_DRAWLAVA
                                                           : SURF_DRAWWATER;
    glm::vec3 lo{1e30f}, hi{-1e30f};
    b.edges.pushBack(medge_t{}); // (edge 0 unused: Quake's signed surfedges)
    for (const Surface* s : polys)
    {
        for (int side = 0; side < 2; ++side)
        {
            const int n     = static_cast<int>(s->w.size());
            const int first = static_cast<int>(b.surfedges.size());
            const int vbase = static_cast<int>(b.vertexes.size());
            for (int i = 0; i < n; ++i)
            {
                const glm::dvec3& p = s->w[static_cast<za::SizeT>(side == 0 ? i : n - 1 - i)];
                mvertex_t         v{};
                v.position[0] = static_cast<float>(p.x);
                v.position[1] = static_cast<float>(p.y);
                v.position[2] = static_cast<float>(p.z);
                b.vertexes.pushBack(v);
                lo = glm::min(lo, glm::vec3{p});
                hi = glm::max(hi, glm::vec3{p});
            }
            for (int i = 0; i < n; ++i)
            {
                medge_t e{};
                e.v[0] = static_cast<unsigned>(vbase + i);
                e.v[1] = static_cast<unsigned>(vbase + (i + 1) % n);
                b.surfedges.pushBack(static_cast<int>(b.edges.size()));
                b.edges.pushBack(e);
            }
            msurface_t sf{};
            sf.plane              = nullptr; // (set below: the planes' storage settled)
            sf.flags              = SURF_DRAWTURB | liquidFlag | (side ? SURF_PLANEBACK : 0);
            sf.firstedge          = first;
            sf.numedges           = static_cast<short>(n);
            sf.vbo_firstvert      = -1;
            sf.lightmaptexturenum = -1;
            sf.styles[0]          = 0;
            for (int i = 1; i < MAXLIGHTMAPS; ++i)
            {
                sf.styles[i] = 255;
            }
            b.surfaces.pushBack(sf);
        }
    }
    b.nodes.resize(b.surfaces.size());
    for (za::SizeT k = 0; k < b.surfaces.size(); ++k)
    {
        msurface_t& sf = b.surfaces[k];
        sf.plane       = &b.planes[0];
        sf.texinfo     = &b.texinfo[0];
        for (int i = 0; i < 3; ++i)
        {
            sf.mins[i] = lo[i];
            sf.maxs[i] = hi[i];
        }
        mnode_t& nd     = b.nodes[k];
        nd              = mnode_t{};
        nd.plane        = &b.planes[0];
        nd.firstsurface = static_cast<unsigned>(k);
        nd.numsurfaces  = 1;
        for (int i = 0; i < 3; ++i)
        {
            nd.minmaxs[i]     = lo[i];
            nd.minmaxs[3 + i] = hi[i];
        }
    }
    for (za::SizeT k = 0; k < b.nodes.size(); ++k)
    {
        mnode_t& nd    = b.nodes[k];
        nd.children[0] = k + 1 < b.nodes.size() ? &b.nodes[k + 1] : reinterpret_cast<mnode_t*>(&b.leafs[1]);
        nd.children[1] = reinterpret_cast<mnode_t*>(&b.leafs[1]);
        if (k + 1 < b.nodes.size())
        {
            b.nodes[k + 1].parent = &nd;
        }
    }
    for (mleaf_t& l : b.leafs)
    {
        for (int i = 0; i < 3; ++i)
        {
            l.minmaxs[i]     = lo[i];
            l.minmaxs[3 + i] = hi[i];
        }
    }
    b.mins = lo - 1.f;
    b.maxs = hi + 1.f;
    q_snprintf(fm.mod.name, sizeof(fm.mod.name), "*qvrflood/%d", index);
    brushes::detail::apply(&fm.mod, &b, 0x4000 + index);
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = 0; // (drawn once its slot is written)
    }
}

void upload(FloodModel& fm)
{
    const qvr_brush_reserve_t* r = R_RuntimeBrushReserve();
    if (fm.slot < 0 || fm.slot >= r->slots || !r->lmxy)
    {
        return;
    }
    brushes::detail::Built&                             b          = fm.built;
    const int                                           firstVert  = r->firstvert + fm.slot * QVR_BRUSH_SLOT_VERTS;
    const int                                           firstIndex = r->firstindex + fm.slot * QVR_BRUSH_SLOT_INDEXES;
    za::InPlaceVector<glvert_t, QVR_BRUSH_SLOT_VERTS>   verts;
    za::InPlaceVector<unsigned, QVR_BRUSH_SLOT_INDEXES> indexes;
    za::InPlaceVector<bmodel_draw_indirect_t, QVR_BRUSH_SLOT_CMDS> cmds;
    const float lu = (static_cast<float>(r->lmxy[fm.slot * 2]) + 0.5f * QVR_BRUSH_SLOT_LMW) / static_cast<float>(r->lmwidth);
    const float            lv = (static_cast<float>(r->lmxy[fm.slot * 2 + 1]) + 0.5f * QVR_BRUSH_SLOT_LMH) /
                                static_cast<float>(r->lmheight);
    bmodel_draw_indirect_t cmd{};
    cmd.firstIndex    = static_cast<GLuint>(firstIndex);
    cmd.instanceCount = 1;
    for (msurface_t& s : b.surfaces)
    {
        s.vbo_firstvert = firstVert + static_cast<int>(verts.size());
        for (int i = 0; i < s.numedges; ++i)
        {
            const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = b.vertexes[b.edges[static_cast<za::SizeT>(se)].v[0]].position;
            glvert_t     gv{};
            VectorCopy(v, gv.pos);
            // (geomodwater2) a liquid's as the map's own (r_brush.c: a warped face's coordinates repeat every 128
            // units, without the texinfo's offset): the same scale and alignment as the pool's
            gv.st[0]  = DotProduct(v, s.texinfo->vecs[0]) / 128.f;
            gv.st[1]  = DotProduct(v, s.texinfo->vecs[1]) / 128.f;
            gv.st[2]  = lu;
            gv.st[3]  = lv;
            gv.lmofs  = 0.f;
            gv.styles = 0xffffff00u;
            VectorCopy(v, gv.centre);
            verts.pushBack(gv);
        }
        for (int i = 2; i < s.numedges; ++i)
        {
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i - 1));
            indexes.pushBack(static_cast<unsigned>(s.vbo_firstvert + i));
        }
    }
    cmd.count = static_cast<GLuint>(indexes.size());
    cmds.pushBack(cmd);
    R_RuntimeBrushUpload(fm.slot,
                         verts.data(),
                         static_cast<int>(verts.size()),
                         indexes.data(),
                         static_cast<int>(indexes.size()),
                         cmds.data(),
                         static_cast<int>(cmds.size()));
    if (state.flatLight.size() != static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH))
    {
        state.flatLight.clear();
        state.flatLight.resize(static_cast<za::SizeT>(QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH), 0xff808080u);
    }
    R_RuntimeBrushLightmap(fm.slot, state.flatLight.data(), nullptr);
    fm.mod.firstcmd = r->firstcmd + fm.slot * QVR_BRUSH_SLOT_CMDS;
    for (int i = 0; i <= TEXTYPE_COUNT; ++i)
    {
        fm.mod.texofs[i] = b.texofs[i];
    }
    fm.uploaded = true;
}

// The models made again from the surfaces (a rise's polygons in slots of up to a slot's vertices and indices).
void makeModels()
{
    dropModels();
    state.modelsStale = false;
    za::Vector<za::Vector<const Surface*>> groups;
    za::Vector<int>                        groupRise;
    za::Vector<int>                        verts, indexes;
    for (const Surface& s : state.surfaces)
    {
        const int n  = static_cast<int>(s.w.size());
        const int nv = 2 * n, ni = 2 * (n - 2) * 3;
        int       g = -1;
        for (za::SizeT k = 0; k < groups.size(); ++k)
        {
            if (groupRise[k] == s.rise && verts[k] + nv <= QVR_BRUSH_SLOT_VERTS && indexes[k] + ni <= QVR_BRUSH_SLOT_INDEXES)
            {
                g = static_cast<int>(k);
            }
        }
        if (g < 0)
        {
            groups.emplaceBack();
            groupRise.pushBack(s.rise);
            verts.pushBack(0);
            indexes.pushBack(0);
            g = static_cast<int>(groups.size()) - 1;
        }
        groups[static_cast<za::SizeT>(g)].pushBack(&s);
        verts[static_cast<za::SizeT>(g)] += nv;
        indexes[static_cast<za::SizeT>(g)] += ni;
    }
    for (za::SizeT k = 0; k < groups.size(); ++k)
    {
        const Rise&   r   = state.rises[static_cast<za::SizeT>(groupRise[k])];
        const Source& src = state.sources[static_cast<za::SizeT>(r.source)];
        if (!src.tex)
        {
            continue;
        }
        const int slot = brushes::takeRenderSlot();
        if (slot < 0)
        {
            break; // (the map's runtime brush room taken: the rest not drawn)
        }
        za::UniquePtr<FloodModel> fm = za::makeUnique<FloodModel>();
        fm->slot                     = slot;
        fm->epoch                    = brushes::slotEpoch();
        fm->rise                     = groupRise[k];
        fillModel(*fm, groups[k], src, static_cast<int>(k));
        upload(*fm);
        state.models.pushBack(ZA_MOVE(fm));
    }
    state.st.models = static_cast<int>(state.models.size());
}

} // namespace

// ---------------------------------------------------------------------------------------------------------------------

void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    update();
    const double now    = realtime;
    int          rising = 0;
    for (SpillFx& f : state.spills)
    {
        if (now < f.until && now >= f.next)
        {
            // A spill over a lip: the liquid falling out of the crater, sloshing.
            f.next = now + fxEvery;
            const progs::ServerVm vm;
            const glm::vec3       at{f.at};
            physics::waterSplash(at,
                                 glm::normalize(glm::vec3{f.dir} * 0.5f + glm::vec3{0.f, 0.f, -1.f}),
                                 6.f,
                                 physics::SplashSound::None);
            if ((f.count++ & 1) == 0)
            {
                physics::flowSound(at, 0.6f);
            }
        }
    }
    for (Rise& r : state.rises)
    {
        if (r.settled)
        {
            continue;
        }
        if (now - r.t0 >= riseSeconds)
        {
            r.settled = true;
            continue;
        }
        ++rising;
        if (now < r.fxNext)
        {
            continue;
        }
        r.fxNext = now + fxEvery;
        const progs::ServerVm vm;
        const glm::vec3       at{r.breach};
        // The breach: one big splash, then the water's sloshing while it pours in.
        physics::waterSplash(at,
                             glm::vec3{0.f, 0.f, -1.f},
                             r.fxCount == 0 ? 30.f : 10.f,
                             r.fxCount == 0 ? physics::SplashSound::Thing : physics::SplashSound::None);
        if (r.fxCount > 0)
        {
            physics::flowSound(at, 0.8f);
        }
        ++r.fxCount;
    }
    state.st.rising = rising;
}

void addToScene()
{
    if (!sv.active)
    {
        update();
    }
    water::syncFloods(); // (geomodwater2) the settled surfaces to the wave mesh
    if (state.cells.empty() && state.models.empty())
    {
        return;
    }
    bool stale = state.modelsStale;
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        stale |= m->epoch != brushes::slotEpoch();
    }
    if (stale)
    {
        const double t0 = Sys_DoubleTime();
        makeModels();
        costAdd(CostStep::Models, (Sys_DoubleTime() - t0) * 1000.0);
    }
    const double now = realtime;
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        if (!m->uploaded)
        {
            upload(*m);
        }
        if (!m->uploaded || cl_numvisedicts >= MAX_VISEDICTS)
        {
            continue;
        }
        const Rise& r = state.rises[static_cast<za::SizeT>(m->rise)];
        if (riseDone(r, now) && water::meshHoldsFloodRise(m->rise))
        {
            continue; // (drawn as the map's own liquid: the wave mesh's faces)
        }
        entity_t& e = m->ent;
        e.model     = &m->mod;
        e.colormap  = vid.colormap;
        e.alpha     = ENTALPHA_DEFAULT;
        e.scale     = ENTSCALE_DEFAULT;
        for (int i = 0; i < 3; ++i)
        {
            e.origin[i] = 0.f;
            e.angles[i] = 0.f;
        }
        e.origin[2]                     = static_cast<float>(riseHeight(r, now) - r.level);
        cl_visedicts[cl_numvisedicts++] = &e;
    }
}

int contents(const float* p, int c)
{
    if (state.cells.empty() || (c != CONTENTS_EMPTY && c != CONTENTS_SOLID))
    {
        return c;
    }
    const glm::dvec3 q{p[0], p[1], p[2]};
    if (q.x < state.lo.x - cell || q.y < state.lo.y - cell || q.z < state.lo.z - cell || q.x > state.hi.x + cell ||
        q.y > state.hi.y + cell || q.z > state.hi.z + cell)
    {
        return c;
    }
    if (int carved = 0; c == CONTENTS_SOLID && (!hull::carvedContents(glm::vec3{q}, carved) || carved != CONTENTS_EMPTY))
    {
        return c; // (solid as compiled and not carved open: the rock round the crater)
    }
    const glm::ivec3 ci  = cellOf(q);
    const Cell*      hit = nullptr;
    auto             own = state.cells.find(keyOf(ci.x, ci.y, ci.z));
    if (own != state.cells.end())
    {
        hit = &own->second;
    }
    else
    {
        // A neighbour's (the part of a cell at the crater's wall whose middle is in the rock): solid as compiled.
        for (int n = 0; n < 6 && !hit; ++n)
        {
            glm::ivec3 d = ci;
            d[n >> 1] += (n & 1) ? -1 : 1;
            const auto it = state.cells.find(keyOf(d.x, d.y, d.z));
            if (it != state.cells.end())
            {
                hit = &it->second;
            }
        }
        if (hit && state.world && compiledAt(state.world, q) != CONTENTS_SOLID)
        {
            hit = nullptr;
        }
    }
    if (!hit)
    {
        return c;
    }
    const Rise& r = state.rises[hit->rise];
    return q.z < riseHeight(r, realtime) ? state.sources[hit->source].contents : c;
}

bool surfaceCrossing(const glm::dvec3& from, const glm::dvec3& delta, double& fraction)
{
    if (state.cells.empty() || delta.z == 0.0 || state.world != sv.worldmodel)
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
        if ((compiledAt(state.world, p - dz) == CONTENTS_SOLID || compiledAt(state.world, p + dz) == CONTENTS_SOLID) &&
            worldtrace::isLiquid(worldtrace::contents(glm::vec3{p - dz})) &&
            worldtrace::contents(glm::vec3{p + dz}) == CONTENTS_EMPTY)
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
    for (za::SizeT i = state.rises.size(); i > 0 && !state.rises[i - 1].settled; --i)
    {
        test(riseHeight(state.rises[i - 1], realtime));
    }
    return found;
}

void settleNext()
{
    state.settle = true;
}

void reupload()
{
    for (const za::UniquePtr<FloodModel>& m : state.models)
    {
        m->uploaded = false;
        for (int i = 0; i <= TEXTYPE_COUNT; ++i)
        {
            m->mod.texofs[i] = 0;
        }
    }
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
        if (!riseDone(r, now) || static_cast<za::SizeT>(r.source) >= state.sources.size() ||
            !state.sources[static_cast<za::SizeT>(r.source)].tex)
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
        // Each surface was clipped to a single carve box. Snapshot its opening before the mesh job runs.
        f.openingLeaf = geomod::openingLeafAt(f.poly[0]);
        out.pushBack(ZA_MOVE(f));
    }
}

za::U32 meshGeneration()
{
    // (a rise that settled since changes the surfaces meshFaces gives: counted here, so the two always agree)
    int settled = 0;
    for (const Rise& r : state.rises)
    {
        settled += riseDone(r, realtime) ? 1 : 0;
    }
    if (settled != state.settledRises)
    {
        state.settledRises = settled;
        state.meshGen++;
    }
    return state.meshGen;
}

za::U32 meshEpoch()
{
    return state.meshEpoch;
}

bool isFloodModel(const qmodel_t* m)
{
    for (const za::UniquePtr<FloodModel>& fm : state.models)
    {
        if (&fm->mod == m)
        {
            return true;
        }
    }
    return false;
}

void costAdd(const CostStep step, const double ms)
{
    if (!costEnabled)
    {
        return;
    }
    if (step == CostStep::Gather)
    {
        if (costLog.size() >= costKept)
        {
            costFull = true;
            return;
        }
        if (!costLog.empty())
        {
            costFold(costLog.back());
        }
        costLog.emplaceBack();
    }
    else if (costFull)
    {
        return;
    }
    else if (costLog.empty())
    {
        costLog.emplaceBack();
    }
    CarveCost& c = costLog.back();
    c.ms[static_cast<int>(step)] += ms;
    c.meshBuilds += step == CostStep::MeshBuild ? 1 : 0;
    if (costOnMain(step))
    {
        if (c.frame != host_framecount)
        {
            c.frame    = host_framecount;
            c.frameSum = 0.0;
        }
        c.frameSum += ms;
        c.frameWorst                    = za::max(c.frameWorst, c.frameSum);
        const unsigned long long serial = profile::nextFrameSerial();
        c.first                         = c.first == 0 ? serial : c.first;
        c.last                          = za::max(c.last, serial);
        if (c.stepFrames.size() < c.stepFrames.capacity() && (c.stepFrames.empty() || c.stepFrames.back() != serial))
        {
            c.stepFrames.pushBack(serial);
        }
        costFold(c);
    }
    if (step == CostStep::Apply)
    {
        c.cells = static_cast<int>(state.cells.size());
        c.polys = static_cast<int>(state.surfaces.size());
    }
}

Stats stats()
{
    Stats s  = state.st;
    s.models = static_cast<int>(state.models.size());
    s.spills = static_cast<int>(state.spills.size());
    s.lip    = state.spills.empty() ? 0.0 : state.spills.back().level;
    s.rising = 0;
    for (const Rise& r : state.rises)
    {
        s.rising += !r.settled && realtime - r.t0 < riseSeconds ? 1 : 0;
    }
    return s;
}

namespace
{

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
void why()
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
        blastcarve::pending(),
        blastcarve::pendingStep(),
        state.job ? 1 : 0,
        state.job && state.done.ready() ? 1 : 0,
        sv.active ? 1 : 0,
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
    if (!world || geomod::boxCount() == 0 || Cmd_Argc() < 7)
    {
        Con_Printf("geomodwater_slice: <z> <x0> <y0> <x1> <y1> (a carved world)\n");
        return;
    }
    state.done.wait();
    za::UniquePtr<Job> j = listsOf(world, geomod::boxCount());
    bucketAll(j->boxp);
    bucketAll(j->pieces);
    bucketAll(j->promo);
    const glm::ivec3 a = cellOf(glm::dvec3{atof(Cmd_Argv(3)), atof(Cmd_Argv(4)), atof(Cmd_Argv(2))});
    const glm::ivec3 b = cellOf(glm::dvec3{atof(Cmd_Argv(5)), atof(Cmd_Argv(6)), atof(Cmd_Argv(2))});
    Con_Printf("geomodwater_slice: z %.0f..%.0f x %.0f..%.0f, y %.0f down to %.0f\n",
               a.z * cell,
               (a.z + 1) * cell,
               a.x * cell,
               (b.x + 1) * cell,
               (b.y + 1) * cell,
               a.y * cell);
    char line[256];
    for (int y = b.y; y >= a.y; --y)
    {
        int n = 0;
        for (int x = a.x; x <= b.x && n < 250; ++x)
        {
            const glm::dvec3 m        = middleOf(glm::ivec3{x, y, a.z});
            const int        cc       = compiledAt(world, m);
            const auto       it       = state.cells.find(keyOf(x, y, a.z));
            int              hc       = 0;
            const bool       hullOpen = hull::carvedContents(glm::vec3{m}, hc) && hc == CONTENTS_EMPTY;
            char             ch       = '#';
            if (it != state.cells.end())
            {
                ch = it->second.lid ? 'L' : hullOpen ? 'W' : 'w'; // (w: flooded, its middle solid in the hull)
            }
            else if (worldtrace::isLiquid(cc))
            {
                ch = '~';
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
        Con_Printf("geomodwater_slice: %5.0f %s\n", (y + 0.5) * cell, line);
    }
}

// (geoflood) `vr_geomod_water at <x> <y> <z>`: what the floods' working out makes of a point, each of its tests.
void at()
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
        sv.active ? SV_PointContents(pf) : 0,
        inPiece(j->boxp, p) ? 1 : 0,
        inPiece(j->promo, p) ? 1 : 0,
        inPiece(j->pieces, p) ? 1 : 0,
        state.cells.find(keyOf(c.x, c.y, c.z)) != state.cells.end() ? 1 : 0);
}

// `vr_geomod_water cost [on|off|clear]`: a row a carve (ms), then the most over them.
void cost()
{
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "off"))
    {
        costEnabled = false;
        return;
    }
    if (Cmd_Argc() > 2 && (!q_strcasecmp(Cmd_Argv(2), "clear") || !q_strcasecmp(Cmd_Argv(2), "on")))
    {
        costEnabled = true;
        costLog.clear();
        costFull = false;
        return;
    }
    if (!costEnabled && costLog.empty())
    {
        Con_Printf("Use vr_geomod_water cost on before carving to record flood costs.\n");
        return;
    }
    double worstMain = 0.0, worstFrame = 0.0, worstJob = 0.0, worstMesh = 0.0;
    int    n = 0;
    for (CarveCost& c : costLog)
    {
        costFold(c);
        double main = 0.0;
        for (int s = 0; s < static_cast<int>(CostStep::Count); ++s)
        {
            main += costOnMain(static_cast<CostStep>(s)) ? c.ms[s] : 0.0;
        }
        const auto at = [&c](const CostStep s) { return c.ms[static_cast<int>(s)]; };
        Con_Printf(
            "geomodwater_cost: carve %d main %.4f frame %.4f gather %.4f apply %.4f models %.4f take %.4f "
            "swap %.4f job %.3f mesh %.3f builds %d cells %d polys %d\n",
            ++n,
            main,
            c.frameWorst,
            at(CostStep::Gather),
            at(CostStep::Apply),
            at(CostStep::Models),
            at(CostStep::MeshTake),
            at(CostStep::MeshSwap),
            at(CostStep::Job),
            at(CostStep::MeshBuild),
            c.meshBuilds,
            c.cells,
            c.polys);
        Con_Printf(
            "geomodwater_cost: carve %d frames %d worst period %.2f late %d; with a flood step %d worst period "
            "%.2f late %d cpu worst %.2f\n",
            n,
            c.frames,
            static_cast<double>(c.periodWorst),
            c.late,
            static_cast<int>(c.stepFrames.size()),
            static_cast<double>(c.stepPeriodWorst),
            c.stepLate,
            static_cast<double>(c.stepCpuWorst));
        worstMain  = za::max(worstMain, main);
        worstFrame = za::max(worstFrame, c.frameWorst);
        worstJob   = za::max(worstJob, at(CostStep::Job));
        worstMesh  = za::max(worstMesh, at(CostStep::MeshBuild));
    }
    Con_Printf(
        "geomodwater_cost: %d carves; the most a carve: main thread %.3f ms (%.3f in one frame), the pool: "
        "the floods %.2f ms, the wave mesh %.2f ms\n",
        n,
        worstMain,
        worstFrame,
        worstJob,
        worstMesh);
}

QVR_DEBUG_CMD void water_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "cost"))
    {
        cost();
        return;
    }
    if (Cmd_Argc() > 1 && (!q_strcasecmp(Cmd_Argv(1), "off") || !q_strcasecmp(Cmd_Argv(1), "on")))
    {
        // (a cost run's control: the same craters with no flood worked out, drawn or swum; not saved)
        floodsOff = !q_strcasecmp(Cmd_Argv(1), "off");
        Con_Printf("geomodwater: floods %s\n", floodsOff ? "off (craters stay dry)" : "on");
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "slice"))
    {
        slice();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "at"))
    {
        at();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "boxes"))
    {
        dumpBoxes();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "why"))
    {
        why();
        return;
    }
    update();
    const Stats s = stats();
    Con_Printf(
        "geomodwater: side=%s floods=%d cells=%d polys=%d models=%d rising=%d builds=%d ms=%.2f job=%.2f "
        "spills=%d hash=%08x\n",
        sv.active ? "server" : "replica",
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

} // namespace

void registerTestCommands(); // (vr_geomodwater_test.cpp)

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_water", water_f);
    registerTestCommands();
}

} // namespace qvr::geomodwater
