// vr_blastcarve.cpp -- the carved world's explosions; see vr_blastcarve.hpp and docs/vr-port/DEFORMATION.md ("Path 3
// stage C").

#include "console.h"
#include "vr_carve_view.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "common.h"
#include "host.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "sys.h"
#include "strl_fn.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "Zancle/Math/Cbrt.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_brushes.hpp"
#include "vr_carveislands.hpp"
#include "vr_carveperf.hpp"
#include "vr_carve_budget.hpp"
#include "vr_carve_ahead.hpp"
#include "vr_profile.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomodtex.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_random.hpp"
#include "vr_trace_server.hpp"
#include "vr_api_progs.h"
#include "vr_blastcarve.hpp"
#include "vr_geom.hpp"
#include "vr_worldcells.hpp"

namespace qvr::blastcarve
{
namespace
{


constexpr double squash       = 0.8; // the crater's depth along the surface's normal, of its radius
constexpr double standOff     = 0.2; // its centre this share of the radius out of the surface (a bowl, not a ball)
constexpr double damageToR    = 1.0 / 3.0; // a rocket's 120 damage: a 40-unit crater
constexpr double reachShare   = 0.8;       // a surface this share of the radius away is near enough to crater
constexpr int    sphereFacets = 18;        // sphere: the drill's round hole's facets (rounder: more pieces a carve)

constexpr double roundMargin = 16.0; // the world pieces round a cut listed for its merge: this far
constexpr double shellMargin = 32.0; // carvebits: ... and this far past there, for its islands alone

using carveview::IslandBit;
// A merge in parts (geomodperf3): gathered on the main thread, solved on the pool, applied on the main thread.
struct MergeItem
{
    brushes::Brush b;
    glm::dvec3     lo{0.0}, hi{0.0};
    bool           alive{true}, changed{false};
    bool           cutPiece{false}; // carvefast6: a piece of the cut under way (no brush yet: made grown or not)
    int            slotOrder{};     // position in the staged path's sequence of lightmap allocations
    // carvefast: its corners and volume (shapeOf), made at its first pair with a facing plane and kept until it grows
    bool                   shaped{false};
    double                 vol{0.0};
    za::Vector<glm::dvec3> corners;
};
struct MergeWork
{
    glm::dvec3            lo{0.0}, hi{0.0};
    za::Vector<MergeItem> near;
    za::Vector<int>       gone;
    int                   fewer{0};
    za::U32               serial{0}; // brushes::editSerial() at the gather
    // carvefast2: the gathered faces' textures (the main thread's), and each grown piece's model built on the pool
    // (mergeBuild: [near], empty where none)
    brushes::TextureTable         textures;
    za::Vector<brushes::Prebuilt> built;
    brushes::Swap                 swap; // its removes and creates (mergeLists'), prepared over frames (geomodquest)
    bool                          swapSet{false};
    // carvefast6: a cut settled in memory (settleSolve): the chunks and the pieces merged away, the pieces made in their
    // place (the list's cut and grown pieces in its order, then the cut's pieces that are no world's) and their models
    za::Vector<int>               outRemove;
    za::Vector<brushes::Brush>    outMade;
    za::Vector<brushes::Prebuilt> outBuilt;
    int                           chunks{0};
    // carveislands: what the solve reads of the world beside the list and the islands' most volume (the gather's), the
    // pieces of the islands the cut takes away (their debris) and the counts (settleSolve's)
    za::Vector<MergeItem> beyond; // carvebits: the world pieces past the list within shellMargin (never merged)
    carveislands::World   world;
    double                islandMax{0.0};
    za::Vector<IslandBit> islandBits;
    int                   islands{0}, islandsLeft{0};
    za::Vector<carveislands::Found::Note> islandNotes; // (every island found: `developer`'s lines at the commit)
};

// A crater's steps (geomodperf3: the heavy parts on the job pool, the frames going on; the
// brushes made a budget a frame, hidden until all are, then shown at once: vr_geomod.hpp advance).
enum class Step : int
{
    Stage,   // the promote's pieces started on the pool (geomod::stage)
    Promote, // its brushes made, then shown with the box (geomod::advance); the merge gathered and started
    Merge,   // the merge applied; the cut gathered and started
    Cut,     // the cut's pieces merged in memory where they make one (carvefast6), then the cut applied: the hole
    Rubble   // the rubble thrown: done
};

struct Request
{
    Plan   p;
    bool   rubble;
    int    queuedAt;
    double queuedTime;
};

// Isolated regions can be solved from the promotion's ordered pieces without reading the live
// registry on the pool. Check both predicted inputs against the ordinary gathers before adoption.
struct Forecast : geomod::Preview
{
    Plan                  plan;
    MergeWork             first, settled;
    za::Vector<MergeItem> initial, mergedPieces;
    za::Vector<int>       freeIds;
    bool                  solved{};
    unsigned              worldVersion{};
    char                  texture[16]{};
    bool                  unchanged() const override
    {
        return brushes::editSerial() == first.serial && worldVersion == geomod::version() &&
               settled.world.model == hull::carvedWorldModel() && settled.islandMax == vr_geomod_island_max.value;
    }
    void survivors(int nextSlot);
    explicit Forecast(Plan p) : plan{ZA_MOVE(p)}
    {
    }
    void capture(const glm::dvec3& lo, const glm::dvec3& hi) override;
    void solve(const za::Vector<brushes::Brush>& pieces) override;
    void solveRegion(const za::Vector<brushes::Brush>& pieces);
};

// Only the active job needs scratch storage and a stable address for its worker.
struct Pending : Request
{
    Step                    step{Step::Stage};
    bool                    small{true}; // set before the merge worker starts
    char                    rubbleTexture[16]{};
    MergeWork               merge;
    deform::CutWork         cut;
    za::UniquePtr<Forecast> forecast;
    bool                    predictedCut{};
    jobs::Future<void>      job; // the pool's part of the step under way (it holds pointers into this: never moved)
    ~Pending()
    {
        if (forecast && step == Step::Promote)
            geomod::joinStaged(forecast.get());
    }
};

struct State
{
    za::Vector<Request>     queue;
    za::UniquePtr<Pending>  active;
    za::UniquePtr<Forecast> flight;
    int                     missile{}, expire{};
    za::SizeT               head{0};
    Stats                   stats;
    Plan                    last;
    bool                    hasLast{false};
    int                     frame{0};     // server frames counted (serverFrame)
    bool                    flush{false}; // (flush: the pool's parts waited for)
};
State state; // seat-shared: the listen server's craters (one server, no seat's)

void reset()
{
    state.head = 0;
    geomod::discardPrediction();
    state.flight  = {};
    state.missile = state.expire = 0;
    state.active                 = {}; // Join the pool job before dropping its inputs.
    state.queue.clear();
    state.hasLast = false;
    brushes::holdRebakes(false);
}
mem::Reset serverWorldReset{"blastcarve", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: a registration

// FNV-1a over a few numbers: the crater's seed.
[[nodiscard]] za::U32 hashInts(const int* v, int n)
{
    za::U32 h = 2166136261u;
    for (int i = 0; i < n; ++i)
    {
        za::U32 x = static_cast<za::U32>(v[i]);
        for (int b = 0; b < 4; ++b)
        {
            h ^= (x >> (b * 8)) & 0xffu;
            h *= 16777619u;
        }
    }
    return h ? h : 1u;
}

[[nodiscard]] double draw(za::U32& s, double lo, double hi)
{
    return static_cast<double>(vrand::xorshiftRange(s, static_cast<float>(lo), static_cast<float>(hi)));
}

// A turn from three seeded angles (Euler, any: it only scatters the facets' directions).
[[nodiscard]] glm::dmat3 randomTurn(za::U32& s)
{
    const double a = draw(s, 0.0, 6.2831853), b = draw(s, 0.0, 6.2831853), c = draw(s, 0.0, 6.2831853);
    double       ca = 0.0, sa = 0.0, cb = 0.0, sb = 0.0, cc = 0.0, sc = 0.0; // (portable: the same crater everywhere)
    geom::portableSinCos(a, sa, ca);
    geom::portableSinCos(b, sb, cb);
    geom::portableSinCos(c, sc, cc);
    const glm::dmat3 rz{ca, sa, 0.0, -sa, ca, 0.0, 0.0, 0.0, 1.0};
    const glm::dmat3 ry{cb, 0.0, -sb, 0.0, 1.0, 0.0, sb, 0.0, cb};
    const glm::dmat3 rx{1.0, 0.0, 0.0, 0.0, cc, sc, 0.0, -sc, cc};
    return rz * ry * rx;
}

// The texture of the face the crater opens: of the brushes it reaches, the face nearest its centre that faces it.
void considerTexture(const Plan&           p,
                     const brushes::Brush& b,
                     const glm::dvec3&     lo,
                     const glm::dvec3&     hi,
                     double&               best,
                     char (&out)[16])
{
    const glm::dvec3 q = glm::clamp(p.centre, lo, hi);
    if (glm::length(q - p.centre) > p.shape.radius)
    {
        return;
    }
    for (const brushes::Face& f : b.faces)
    {
        const double s = glm::dot(f.normal, p.centre) - f.dist;  // >= 0: the face looks at the centre
        const double w = s - glm::dot(f.normal, p.normal) * 4.0; // (facing the way the surface does: preferred)
        if (s >= -1.0 && w < best && f.texture[0] && f.texture[0] != '*' && q_strncasecmp(f.texture, "sky", 3))
        {
            best = w;
            q_strlcpy(out, f.texture, sizeof(out));
        }
    }
}

void pickTexture(const Plan& p, char (&out)[16])
{
    out[0]      = '\0';
    double best = 1e30;
    // (worldcells: the brushes in the cells within the radius, in the registry's order: not every brush's polygons)
    za::Vector<int> near;
    cells::listIn(cells::brushIndex(), glm::vec3{p.centre - p.shape.radius}, glm::vec3{p.centre + p.shape.radius}, near);
    for (const int id : near)
    {
        glm::dvec3            lo{}, hi{};
        const brushes::Brush* bp = brushes::findWithBounds(id, lo, hi);
        if (!bp)
        {
            continue;
        }
        const brushes::Brush& b = *bp;
        considerTexture(p, b, lo, hi, best, out);
    }
}

// The surface a blast at `origin` craters: the nearest of a line along its flight and the six axes, within `reach`.
// False: none; `brushModel`: the nearest is a door's, lift's or other brush model's (not the world, not a runtime brush).
[[nodiscard]] bool findSurface(
    const glm::vec3& origin,
    const glm::vec3& velocity,
    float            reach,
    edict_t*         pass,
    glm::vec3&       hit,
    glm::vec3&       normal,
    bool&            brushModel)
{
    brushModel = false;
    glm::vec3 dirs[7];
    int       n = 0;
    if (glm::length(velocity) > 1.f)
    {
        dirs[n++] = glm::normalize(velocity);
    }
    const glm::vec3 axes[6] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    for (const glm::vec3& a : axes)
    {
        dirs[n++] = a;
    }
    float best = 1e30f;
    for (int i = 0; i < n; ++i)
    {
        // A missile's touch leaves it on the surface: its own line starts a little back.
        const glm::vec3 start = origin - dirs[i] * (i == 0 && n == 7 ? 4.f : 0.f);
        const trace_t   tr    = worldtrace::serverLine(start, start + dirs[i] * reach, pass);
        if (tr.fraction >= 1.f || tr.startsolid || tr.allsolid || !tr.ent)
        {
            continue;
        }
        const glm::vec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const float     d = glm::length(at - origin);
        if (d >= best)
        {
            continue;
        }
        best          = d;
        hit           = at;
        normal        = glm::vec3{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        const int num = NUM_FOR_EDICT(tr.ent);
        brushModel    = num != 0 && brushes::ofEntity(num) == 0 && !geomod::carvableEntity(num); // (geomodents)
    }
    return best < 1e29f;
}

// ---------------------------------------------------------------------------------------------------------------------
// Merging the promoted pieces before the cut (the brush budget). The world's walls are hull 0's solid leaves -- a wall
// round a crater is often 4-8 of them -- and each piece the crater cuts makes 4-10 pieces: merged first where their
// union is convex and looks the same (each plane they share with one look), a crater cuts 2-3 brushes, not 6.

[[nodiscard]] bool sameLook(const brushes::Face& a, const brushes::Face& b)
{
    return !q_strcasecmp(a.texture, b.texture) && glm::length(a.uAxis - b.uAxis) < 1e-4 &&
           glm::length(a.vAxis - b.vAxis) < 1e-4 && glm::abs(a.uOffset - b.uOffset) < 1e-3 &&
           glm::abs(a.vOffset - b.vOffset) < 1e-3 && glm::abs(a.scaleU - b.scaleU) < 1e-4 &&
           glm::abs(a.scaleV - b.scaleV) < 1e-4;
}

// A brush's corners, and its volume (each face's area times its distance, over three).
[[nodiscard]] double shapeOf(const brushes::Brush& b, za::Vector<glm::dvec3>& corners, brushes::Brush* kept = nullptr)
{
    double vol = 0.0;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        glm::dvec3 area{0.0};
        for (int k = 2; k < cnt; ++k)
        {
            area += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
        }
        vol += glm::length(area) * 0.5 * b.faces[static_cast<za::SizeT>(face)].dist / 3.0; // (closed: any origin)
        if (kept)
            kept->faces.pushBack(b.faces[static_cast<za::SizeT>(face)]);
        for (int k = 0; k < cnt; ++k)
            corners.pushBack(pts[k]);
    });
    return vol;
}

// A and B as one convex brush (C), or false: their union is not convex, or a plane they share has two looks, or it
// would pass the brush's planes.
[[nodiscard]] bool merged(MergeItem& itemA, MergeItem& itemB, brushes::Brush& c)
{
    const brushes::Brush& a = itemA.b;
    const brushes::Brush& b = itemB.b;
    // Two pieces whose union is convex meet on a plane that is a face of each, facing each other (their common part
    // has area: within a face of each). Without one, no merge -- found before their polygons are built (drill6: the
    // merge's solve, every touching pair's polygons built, took up to 350 ms by a drilled hole's slivers).
    bool facing = false;
    for (za::SizeT i = 0; i < a.faces.size() && !facing; ++i)
    {
        for (const brushes::Face& g : b.faces)
        {
            if (glm::dot(a.faces[i].normal, g.normal) < -1.0 + 1e-6 && glm::abs(a.faces[i].dist + g.dist) < 0.02)
            {
                facing = true;
                break;
            }
        }
    }
    if (!facing)
    {
        return false;
    }
    // (carvefast: each piece's polygons built once, not once a pair: the solve was 50 ms by a drilled wall's pieces)
    for (MergeItem* it : {&itemA, &itemB})
    {
        if (!it->shaped)
        {
            it->corners.clear();
            it->vol    = shapeOf(it->b, it->corners);
            it->shaped = true;
        }
    }
    const za::Vector<glm::dvec3>& ca = itemA.corners;
    const za::Vector<glm::dvec3>& cb = itemB.corners;
    const double                  va = itemA.vol, vb = itemB.vol;
    const auto                    holds = [](const brushes::Face& f, const za::Vector<glm::dvec3>& pts)
    {
        for (const glm::dvec3& p : pts)
        {
            if (glm::dot(f.normal, p) > f.dist + 0.01)
            {
                return false;
            }
        }
        return true;
    };
    c       = brushes::Brush{};
    c.group = a.group;
    for (const brushes::Face& f : a.faces)
    {
        if (holds(f, cb))
        {
            c.faces.pushBack(f);
        }
    }
    for (const brushes::Face& f : b.faces)
    {
        if (!holds(f, ca))
        {
            continue;
        }
        bool dup = false;
        for (const brushes::Face& g : c.faces)
        {
            if (glm::dot(g.normal, f.normal) > 1.0 - 1e-9 && glm::abs(g.dist - f.dist) < 0.01)
            {
                if (!sameLook(g, f))
                {
                    return false; // (one plane, two looks: merged, one would change)
                }
                dup = true;
            }
        }
        if (!dup)
        {
            c.faces.pushBack(f);
        }
    }
    if (c.faces.size() < 4)
    {
        return false; // (as below, before its polygons are built)
    }
    // Keep the measurements from the face-area pass unless a redundant plane actually
    // dropped out. In that case clip again against exactly the remaining planes.
    brushes::Brush kept;
    kept.group = c.group;
    za::Vector<glm::dvec3> cc;
    double                 vc = shapeOf(c, cc, &kept);
    if (kept.faces.size() < 4 || kept.faces.size() > brushes::maxFaces)
        return false;
    if (kept.faces.size() != c.faces.size())
    {
        c = ZA_MOVE(kept);
        cc.clear();
        vc = shapeOf(c, cc);
    }
    if (!(glm::abs(vc - (va + vb)) <= 1e-3 * (va + vb) + 1e-3))
        return false;
    // geomodslot: every corner of the one a corner of A or B (two of a small carve's slivers round its hole, their
    // union not convex, made one whose planes met past them: a spike into the hole), and the volumes the same -- the
    // slack relative, and a hair (it was half a unit cubed, more than such slivers hold).
    const auto isCorner = [](const glm::dvec3& p, const za::Vector<glm::dvec3>& pts)
    {
        for (const glm::dvec3& q : pts)
        {
            if (glm::length(p - q) <= 0.02)
            {
                return true;
            }
        }
        return false;
    };
    for (const glm::dvec3& p : cc)
    {
        if (!isCorner(p, ca) && !isCorner(p, cb))
        {
            return false;
        }
    }
    return !brushes::invalid(c);
}

} // namespace

namespace
{

void mergeGather(const glm::dvec3& lo, const glm::dvec3& hi, MergeWork& w)
{
    w.lo = lo;
    w.hi = hi;
    w.near.clear();
    w.gone.clear();
    w.built.clear();
    w.textures.items.clear();
    w.fewer  = 0;
    w.serial = brushes::editSerial();
    // (worldcells: the brushes in the cells the box meets, in the registry's order: not every brush's polygons)
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), glm::vec3{lo}, glm::vec3{hi}, ids);
    for (const int id : ids)
    {
        MergeItem             it;
        const brushes::Brush* b = brushes::findWithBounds(id, it.lo, it.hi);
        if (b && geomod::isWorldPiece(b->group) && it.lo.x <= hi.x && it.hi.x >= lo.x && it.lo.y <= hi.y &&
            it.hi.y >= lo.y && it.lo.z <= hi.z && it.hi.z >= lo.z)
        {
            it.b = *b;
            brushes::noteTextures(*b, w.textures);
            w.near.pushBack(it);
        }
    }
}

// Pure data (the pool's): the gathered pieces merged where they can be, in memory.
jobs::Site mergeShapes{"crater merge shapes"};
jobs::Site mergePairs{"crater merge pairs"};

// Probe independent candidate pairs in parallel. Only cache failures and only in this
// operand order. The serial sweep below still decides every merge. Growing either
// operand invalidates the result, even if its bounds happen to stay the same.
void probePairs(za::Vector<MergeItem>& near, const za::Vector<za::SizeT>& items, double e, za::Vector<za::U8>& rejected)
{
    if (rejected.empty())
        rejected.resize(near.size() * near.size(), 0);
    jobs::parallelFor(mergeShapes,
                      items.size(),
                      4,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (auto k = begin; k < end; ++k)
        {
            auto& it = near[items[k]];
            it.corners.clear();
            it.vol    = shapeOf(it.b, it.corners);
            it.shaped = true;
        }
    });
    jobs::parallelFor(mergePairs,
                      items.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (auto p = begin; p < end; ++p)
        {
            const auto i = items[p];
            auto&      a = near[i];
            for (auto q = p + 1; q < items.size(); ++q)
            {
                const auto j = items[q];
                auto&      b = near[j];
                if (b.lo.x > a.hi.x + e)
                    break;
                if (a.lo.y > b.hi.y + e || b.lo.y > a.hi.y + e || a.lo.z > b.hi.z + e || b.lo.z > a.hi.z + e)
                    continue;
                brushes::Brush c;
                if (!merged(a, b, c))
                    rejected[i * near.size() + j] = 1;
            }
        }
    });
}

void mergeSolve(MergeWork& w, bool parallel = false)
{
    za::Vector<MergeItem>& near = w.near;
    if (near.size() < 2)
    {
        return;
    }
    za::Vector<za::U8> rejected;
    constexpr double   e = 0.05;
    // Partition by brush group (different groups never merge) and run X-axis sweep-and-prune per group so distant
    // pairs break early instead of O(N^2)/O(N^3) all-pairs scanning.
    za::Vector<za::SizeT> order;
    order.reserve(near.size());
    for (za::SizeT i = 0; i < near.size(); ++i)
    {
        if (near[i].alive)
        {
            order.pushBack(i);
        }
    }
    za::quickSort(order.begin(),
                  order.end(),
                  [&](za::SizeT a, za::SizeT b)
    {
        if (near[a].b.group != near[b].b.group)
        {
            return near[a].b.group < near[b].b.group;
        }
        return near[a].lo.x < near[b].lo.x;
    });
    za::SizeT start = 0;
    while (start < order.size())
    {
        const int group = near[order[start]].b.group;
        za::SizeT end   = start + 1;
        while (end < order.size() && near[order[end]].b.group == group)
        {
            ++end;
        }
        if (end - start >= 2)
        {
            za::Vector<za::SizeT> items(order.begin() + static_cast<za::PtrDiffT>(start),
                                        order.begin() + static_cast<za::PtrDiffT>(end));
            bool                  probe     = parallel && items.size() >= 24 && near.size() <= 384;
            bool                  mergedAny = true;
            while (mergedAny && items.size() >= 2)
            {
                mergedAny = false;
                za::quickSort(items.begin(), items.end(), [&](za::SizeT a, za::SizeT b) {
                    return near[a].lo.x < near[b].lo.x;
                });
                if (probe)
                {
                    probePairs(near, items, e, rejected);
                    probe = false;
                }
                for (za::SizeT p = 0; p < items.size(); ++p)
                {
                    const za::SizeT i = items[p];
                    if (!near[i].alive)
                    {
                        continue;
                    }
                    for (za::SizeT q = p + 1; q < items.size(); ++q)
                    {
                        const za::SizeT j = items[q];
                        if (!near[j].alive)
                        {
                            continue;
                        }
                        if (near[j].lo.x > near[i].hi.x + e)
                        {
                            break; // sorted by lo.x: no remaining item in this group can touch near[i]
                        }
                        if (near[i].lo.y > near[j].hi.y + e || near[j].lo.y > near[i].hi.y + e ||
                            near[i].lo.z > near[j].hi.z + e || near[j].lo.z > near[i].hi.z + e)
                        {
                            continue;
                        }
                        if (!rejected.empty() && rejected[i * near.size() + j])
                            continue;
                        brushes::Brush c;
                        if (!merged(near[i], near[j], c))
                        {
                            if (!rejected.empty())
                                rejected[i * near.size() + j] = 1;
                            continue;
                        }
                        if (!rejected.empty())
                        {
                            // j is dead. Clear both orientations involving the growing i.
                            for (za::SizeT k = 0; k < near.size(); ++k)
                                rejected[i * near.size() + k] = rejected[k * near.size() + i] = 0;
                        }
                        for (MergeItem* it : {&near[i], &near[j]})
                        {
                            if (it->b.id)
                            {
                                w.gone.pushBack(it->b.id);
                                it->b.id = 0;
                            }
                        }
                        near[j].alive    = false;
                        near[i].b.faces  = ZA_MOVE(c.faces);
                        near[i].changed  = true;
                        near[i].cutPiece = near[i].cutPiece || near[j].cutPiece;
                        near[i].shaped   = false; // (grown: its corners and volume made again when next needed)
                        (void)brushes::bounds(near[i].b, near[i].lo, near[i].hi);
                        ++w.fewer;
                        mergedAny = true;
                    }
                }
                if (mergedAny)
                {
                    za::SizeT kept = 0;
                    for (za::SizeT p = 0; p < items.size(); ++p)
                    {
                        if (near[items[p]].alive)
                        {
                            items[kept++] = items[p];
                        }
                    }
                    items.resize(kept);
                }
            }
        }
        start = end;
    }
}

// carvefast2: each grown piece's model built (the pool's, after the solve: the main thread's stage only takes it).
void mergeBuild(MergeWork& w)
{
    w.built.clear();
    w.built.resize(w.near.size());
    for (za::SizeT i = 0; i < w.near.size(); ++i)
    {
        if (w.near[i].alive && w.near[i].changed)
        {
            w.built[i] = brushes::prebuild(w.near[i].b, w.textures);
        }
    }
}

// The merge's removes and creates set in its swap (gathered and solved again first if a brush changed since the
// gather): the merged ones removed, then each grown one made.
void mergeSwap(MergeWork& w)
{
    if (w.serial != brushes::editSerial())
    {
        ++state.stats.redone;
        mergeGather(w.lo, w.hi, w);
        mergeSolve(w);
    }
    brushes::swapDrop(w.swap);
    w.swap.remove = w.gone;
    w.swap.made.clear();
    w.swap.built.clear();
    const bool pre = w.built.size() == w.near.size();
    for (za::SizeT i = 0; i < w.near.size(); ++i)
    {
        MergeItem& it = w.near[i];
        if (it.alive && it.changed)
        {
            it.b.id = 0;
            w.swap.made.pushBack(it.b);
            if (pre)
            {
                w.swap.built.pushBack(ZA_MOVE(w.built[i]));
            }
        }
    }
    w.built.clear();
    w.swapSet = true;
}

// The merge made (its swap: set again first if a brush changed since); how many brushes fewer.
int mergeCommit(MergeWork& w)
{
    if (!w.swapSet || w.serial != brushes::editSerial())
    {
        mergeSwap(w);
    }
    geomodnet::Recorder rec; // (the remote clients merge them again: vr_geomod_net.cpp)
    (void)brushes::swapCommit(w.swap);
    rec.merge(w.lo, w.hi);
    const int fewer = w.fewer;
    w.near.clear();
    w.gone.clear();
    w.swap.remove.clear();
    w.swap.made.clear();
    w.swap.built.clear();
    w.swapSet = false;
    return fewer;
}

int mergeApply(MergeWork& w)
{
    mergeSwap(w);
    return mergeCommit(w);
}

// carvefast6: a crater's cut and the merge of its pieces as one swap (one commit where the cut and the merge after it
// were two: a piece merged away is never made, and what follows a commit -- the group's model, its body, the cells,
// the light's marks -- runs once). The world pieces round the cut are gathered as a merge's (settleGather); on the
// pool the cut's pieces take their chunks' place at the list's end and the list is merged (settleSolve); the swap
// removes the chunks and the pieces merged away and makes the cut's pieces left, the grown ones, and the cut's pieces
// that are no world's (settleSwap, settleCommit). A remote client makes it again from the cut's record (cutMergeIn:
// the same lists in the same order, the server's ids).
// carvebits: the world pieces within shellMargin of the list's box that are not in it: a crumb the cut leaves at the
// box's edge is known to hang or not by its neighbours past there. Main thread: the brushes' index picks them, and they
// are copied, no more (their bounds are the pool's: dropIslands).
void shellGather(MergeWork& m)
{
    m.beyond.clear();
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), glm::vec3{m.lo - shellMargin}, glm::vec3{m.hi + shellMargin}, ids);
    za::SizeT k = 0; // (both lists are in the registry's order)
    for (const int id : ids)
    {
        while (k < m.near.size() && m.near[k].b.id < id)
        {
            ++k;
        }
        const brushes::Brush* b = k < m.near.size() && m.near[k].b.id == id ? nullptr : brushes::find(id);
        if (b && geomod::isWorldPiece(b->group))
        {
            MergeItem it;
            it.b = *b;
            m.beyond.pushBack(ZA_MOVE(it));
        }
    }
}

void settleGather(const deform::Carve& s, const deform::CutWork& c, MergeWork& m)
{
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(s, lo, hi);
    mergeGather(lo - roundMargin, hi + roundMargin, m);
    shellGather(m);
    m.outRemove.clear();
    m.outMade.clear();
    m.outBuilt.clear();
    m.chunks = 0;
    // (carveislands: the islands the cut leaves are looked for in this list, with the boxes and the size as they are now)
    constexpr double out = roundMargin + shellMargin;
    carveislands::snapshot(lo - out, hi + out, m.world);
    m.islandMax = static_cast<double>(vr_geomod_island_max.value);
    // (a grown piece's faces are its two pieces': the cut's textures -- its chunks' and their insides' -- in this table too)
    for (const brushes::TextureTable::Item& it : c.textures.items)
    {
        brushes::noteTexture(it.name, m.textures);
    }
}

// carveislands: the islands the cut leaves among the list's pieces (vr_carveislands.hpp: pieces hanging in the air)
// taken out of it -- a piece that is a brush goes with the chunks, one of the cut's own is never made -- and kept for
// their debris. Pure data (the pool's); the same on a remote client's replay.
void dropIslands(MergeWork& m)
{
    if (m.islandMax <= 0.0)
    {
        return; // (vr_geomod_island_max 0: none taken)
    }
    za::Vector<carveislands::Piece> pieces;
    za::Vector<za::SizeT>           of;
    const glm::dvec3                lo = m.lo - shellMargin + 0.05, hi = m.hi + shellMargin - 0.05;
    const auto                      add = [&](const MergeItem& it)
    {
        carveislands::Piece p;
        p.brush = &it.b;
        p.lo    = it.lo;
        p.hi    = it.hi;
        // (a piece within the shell's box: all its neighbours are listed)
        p.open = it.lo.x <= lo.x || it.lo.y <= lo.y || it.lo.z <= lo.z || it.hi.x >= hi.x || it.hi.y >= hi.y ||
                 it.hi.z >= hi.z;
        pieces.pushBack(p);
    };
    for (za::SizeT i = 0; i < m.near.size(); ++i)
    {
        if (m.near[i].alive)
        {
            add(m.near[i]);
            of.pushBack(i);
        }
    }
    for (za::SizeT i = 0; i < m.beyond.size(); ++i)
    {
        MergeItem& it = m.beyond[i];
        if (brushes::bounds(it.b, it.lo, it.hi))
        {
            add(it);
            of.pushBack(m.near.size() + i);
        }
    }
    carveislands::Found found = carveislands::find(pieces, m.world, m.islandMax);
    for (za::SizeT k = 0; k < pieces.size(); ++k)
        m.islands = static_cast<int>(found.volumes.size());
    m.islandsLeft = found.left;
    m.islandNotes = ZA_MOVE(found.notes);
    for (za::SizeT k = 0; k < pieces.size(); ++k)
    {
        const carveislands::Piece& p = pieces[k];
        if (p.island < 0)
        {
            continue;
        }
        IslandBit bit;
        bit.at           = glm::vec3{p.centre};
        bit.volume       = static_cast<float>(p.volume);
        bit.islandVolume = static_cast<float>(found.volumes[static_cast<za::SizeT>(p.island)]);
        q_strlcpy(bit.texture, p.texture, sizeof(bit.texture));
        m.islandBits.pushBack(bit);
        MergeItem& it = of[k] < m.near.size() ? m.near[of[k]] : m.beyond[of[k] - m.near.size()];
        if (it.b.id)
        {
            m.outRemove.pushBack(it.b.id);
        }
        it.alive = false;
    }
}

jobs::Site settleSite{"blast carve settled pieces' models"}; // seat-shared: a parallelFor site (vr_jobs_sites)

// Pure data (the pool's): `c` solved (deform::cutSolve) and `m` gathered at the same serial. Nothing is cut (no
// chunk): nothing out.
void settleSolve(const za::Vector<deform::FacetPlane>& facets, const deform::CutWork& c, MergeWork& m, bool models = true)
{
    m.outRemove.clear();
    m.outMade.clear();
    m.outBuilt.clear();
    m.chunks = static_cast<int>(c.chunks.size());
    m.fewer  = 0;
    m.gone.clear();
    m.islandBits.clear();
    m.islands     = 0;
    m.islandsLeft = 0;
    m.islandNotes.clear();
    if (c.chunks.empty() || c.pieces.size() != c.chunks.size())
    {
        m.near.clear();
        m.beyond.clear();
        return;
    }
    // The chunks leave the list (each is removed either way: contained, or cut) ...
    za::Vector<int> chunkIds;
    for (const brushes::Brush& chunk : c.chunks)
    {
        chunkIds.pushBack(chunk.id);
        m.outRemove.pushBack(chunk.id);
    }
    const auto isChunk = [&chunkIds](int id)
    {
        for (const int k : chunkIds)
        {
            if (k == id)
            {
                return true;
            }
        }
        return false;
    };
    za::SizeT kept = 0;
    for (za::SizeT i = 0; i < m.near.size(); ++i)
    {
        if (!isChunk(m.near[i].b.id))
        {
            if (kept != i)
            {
                m.near[kept] = ZA_MOVE(m.near[i]);
            }
            ++kept;
        }
    }
    m.near.resize(kept);
    // ... and their pieces come after the pieces left, chunk by chunk (a piece of no world's group, or without a
    // volume, merges with nothing: made as it is, after the others).
    za::Vector<brushes::Brush> loose;
    for (za::SizeT k = 0; k < c.pieces.size(); ++k)
    {
        for (const brushes::Brush& p : c.pieces[k])
        {
            MergeItem it;
            if (geomod::isWorldPiece(p.group) && brushes::bounds(p, it.lo, it.hi))
            {
                it.b        = p;
                it.b.id     = 0;
                it.cutPiece = true;
                m.near.pushBack(ZA_MOVE(it));
            }
            else
            {
                loose.pushBack(p);
            }
        }
    }
    mergeSolve(m, !models);
    for (const int id : m.gone)
    {
        m.outRemove.pushBack(id);
    }
    dropIslands(m);
    for (MergeItem& it : m.near)
    {
        if (it.alive && (it.cutPiece || it.changed))
        {
            it.b.id = 0;
            m.outMade.pushBack(ZA_MOVE(it.b));
        }
    }
    for (brushes::Brush& p : loose)
    {
        p.id = 0;
        m.outMade.pushBack(ZA_MOVE(p));
    }
    m.near.clear();
    m.beyond.clear();
    if (!models)
        return; // the combined swap builds only its survivors, all together
    // Each made piece's model (carvefast2: the pool's; the main thread's stage only takes it).
    m.outBuilt.resize(m.outMade.size());
    jobs::parallelFor(settleSite,
                      m.outMade.size(),
                      4,
                      [&m](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            m.outBuilt[i] = brushes::prebuild(m.outMade[i], m.textures);
        }
    });
}

void Forecast::capture(const glm::dvec3& lo, const glm::dvec3& hi)
{
    glm::dvec3 a{}, b{};
    deform::shapeBounds(plan.shape, a, b);
    first.lo = settled.lo = a - roundMargin;
    first.hi = settled.hi = b + roundMargin;
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), glm::vec3{first.lo - shellMargin}, glm::vec3{first.hi + shellMargin}, ids);
    if (!ids.empty())
    {
        direct = false;
        return;
    }
    first.serial = brushes::editSerial();
    worldVersion = geomod::version();
    carveislands::snapshot(first.lo - shellMargin, first.hi + shellMargin, settled.world);
    settled.world.boxes.pushBack(lo);
    settled.world.boxes.pushBack(hi);
    settled.islandMax = vr_geomod_island_max.value;
    const int needed  = direct ? directLimit : limit;
    for (int id = 1; id <= 4 * needed && freeIds.size() < static_cast<za::SizeT>(needed); ++id)
        if (!brushes::find(id))
            freeIds.pushBack(id);
}

jobs::Site previewSite{"crater preview models"};

void Forecast::solve(const za::Vector<brushes::Brush>& pieces)
{
    if (pieces.empty())
        return;
    if (direct)
    {
        solveRegion(pieces);
        return;
    }
    // The models and their seed lighting are independent of the CSG. Join both branches before
    // publishing the promotion result, including when a region was already occupied.
    auto models = jobs::async([&]
    {
        built.resize(pieces.size());
        jobs::parallelFor(previewSite,
                          pieces.size(),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT i = begin; i < end; ++i)
                build(pieces[i], built[i]);
        });
    });
    solveRegion(pieces);
    models.wait();
}

void Forecast::solveRegion(const za::Vector<brushes::Brush>& pieces)
{
    if (pieces.size() > freeIds.size())
        return;
    // The entire promotion must be the same ordered set that mergeGather and
    // shellGather would see. Existing brushes anywhere in the shell ruled this out at capture.
    first.near.resize(pieces.size());
    jobs::parallelFor(previewSite,
                      pieces.size(),
                      4,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (auto i = begin; i < end; ++i)
        {
            auto& it = first.near[i];
            it.b     = pieces[i];
            it.b.id  = freeIds[i];
            it.b.rev = 1;
            it.alive = brushes::bounds(it.b, it.lo, it.hi) &&
                       (!direct || (geomod::isWorldPiece(it.b.group) && !brushes::invalid(it.b) &&
                                    it.lo.x <= first.hi.x && it.hi.x >= first.lo.x && it.lo.y <= first.hi.y &&
                                    it.hi.y >= first.lo.y && it.lo.z <= first.hi.z && it.hi.z >= first.lo.z));
        }
    });
    for (const auto& it : first.near)
        if (!it.alive)
            return;
    if (!direct)
        initial = first.near;
    mergeSolve(first, direct);
    if (!direct)
        first.built.resize(first.near.size());
    // A swap reuses the lowest available ids. The next gather is in registry order.
    za::Vector<int> holes = first.gone;
    za::quickSort(holes.begin(), holes.end(), [](int a, int b) { return a < b; });
    int       nextSlot = static_cast<int>(pieces.size());
    za::SizeT next     = 0;
    for (za::SizeT i = 0; i < first.near.size(); ++i)
    {
        const MergeItem& it = first.near[i];
        if (!it.alive)
            continue;
        MergeItem copy;
        copy.b         = it.b;
        copy.lo        = it.lo;
        copy.hi        = it.hi;
        copy.slotOrder = it.changed ? nextSlot++ : static_cast<int>(i);
        if (it.changed)
        {
            if (next >= holes.size())
                return;
            copy.b.id = holes[next++];
        }
        settled.near.pushBack(ZA_MOVE(copy));
    }
    za::quickSort(settled.near.begin(), settled.near.end(), [](const MergeItem& a, const MergeItem& b) {
        return a.b.id < b.b.id;
    });
    mergedPieces = settled.near;
    jobs::Future<void> grown;
    if (!direct)
        grown = jobs::async([&]
        {
            jobs::parallelFor(previewSite,
                              first.near.size(),
                              1,
                              [&](za::SizeT begin, za::SizeT end)
            {
                for (za::SizeT i = begin; i < end; ++i)
                    if (first.near[i].alive && first.near[i].changed)
                        build(first.near[i].b, first.built[i]);
            });
        });
    deform::CutWork cut{};
    cut.insides = insides;
    for (const auto& it : mergedPieces)
        if (!geomod::isUncarvable(it.b.group) && deform::cutReaches(plan.shape, it.lo, it.hi))
            cut.chunks.pushBack(it.b);
    settled.textures = textures;
    deform::cutSolve(plan.facets, cut);
    settleSolve(plan.facets, cut, settled, !direct);
    if (direct)
    {
        survivors(nextSlot);
        return;
    }
    jobs::parallelFor(previewSite,
                      settled.outMade.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
            view->prepareLayout(input, settled.outMade[i], settled.outBuilt[i]);
    });
    grown.wait();
    solved = true;
}

// Only isolated local promotions can take this path. Simulate the cut swap's lowest-free
// allocation after the merge. A survivor keeps its original id even if that leaves a gap.
void Forecast::survivors(int nextSlot)
{
    if (!settled.chunks)
        return;
    double          best      = 1e30;
    za::Vector<int> available = freeIds;
    for (const auto& it : mergedPieces)
    {
        considerTexture(plan, it.b, it.lo, it.hi, best, texture);
        bool removed = false;
        for (const int id : settled.outRemove)
            removed |= id == it.b.id;
        if (removed)
            continue;
        finalPieces.made.pushBack(it.b);
        finalPieces.preferredSlots.pushBack(it.slotOrder);
        for (int& id : available)
            if (id == it.b.id)
                id = 0;
    }
    if (finalPieces.made.size() + settled.outMade.size() > available.size())
    {
        finalPieces.made.clear();
        return;
    }
    za::SizeT next = 0;
    for (auto& b : settled.outMade)
    {
        while (!available[next])
            ++next;
        b.id = available[next++];
        finalPieces.made.pushBack(ZA_MOVE(b));
        finalPieces.preferredSlots.pushBack(nextSlot++);
    }
    finalPieces.built.resize(finalPieces.made.size());
    jobs::parallelFor(previewSite,
                      finalPieces.made.size(),
                      1,
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; ++i)
        {
            auto& b = finalPieces.made[i];
            if (brushes::invalid(b))
                b.id = 0; // beginPrepared refuses the entire set
            else
                build(b, finalPieces.built[i]);
        }
    });
}

bool sameInputs(const MergeWork& actual, const za::Vector<MergeItem>& expected)
{
    if (actual.near.size() != expected.size() || !actual.beyond.empty())
        return false;
    for (za::SizeT i = 0; i < expected.size(); ++i)
    {
        const auto& a = actual.near[i];
        const auto& b = expected[i];
        if (a.b.id != b.b.id || a.b.kind != b.b.kind || a.b.group != b.b.group || a.lo != b.lo || a.hi != b.hi ||
            a.b.faces.size() != b.b.faces.size())
            return false;
        for (za::SizeT k = 0; k < b.b.faces.size(); ++k)
        {
            const auto& x = a.b.faces[k];
            const auto& y = b.b.faces[k];
            if (x.normal != y.normal || x.dist != y.dist || x.uAxis != y.uAxis || x.vAxis != y.vAxis ||
                x.scaleU != y.scaleU || x.scaleV != y.scaleV || x.uOffset != y.uOffset || x.vOffset != y.vOffset ||
                x.rotation != y.rotation || Q_strcmp(x.texture, y.texture))
                return false;
        }
    }
    return true;
}

// The settled cut's lists set in the cut's swap (gathered and solved again first, here, if a brush changed since the
// gather); false: refused, the pieces would not fit (said).
bool settleSwap(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets, deform::CutWork& c, MergeWork& m)
{
    if (m.serial != brushes::editSerial() || c.serial != m.serial)
    {
        ++state.stats.redone;
        deform::cutGather(s, c);
        settleGather(s, c, m);
        deform::cutSolve(facets, c);
        settleSolve(facets, c, m);
    }
    brushes::swapDrop(c.swap);
    c.swap.remove = m.outRemove;
    c.swap.made   = ZA_MOVE(m.outMade);
    c.swap.built  = ZA_MOVE(m.outBuilt);
    m.outMade.clear();
    m.outBuilt.clear();
    c.pieces.clear();
    c.built.clear();
    c.swapSet = true;
    // (all of the cut or none: a chunk removed whose pieces found no room left a hole into what is behind it -- deform's cutLists)
    if (brushes::count() - static_cast<int>(c.swap.remove.size()) + static_cast<int>(c.swap.made.size()) >
        geomodnet::carveRoom())
    {
        Con_Printf("deform: not cut: its %d pieces do not fit (room for %d brushes: vr_brush_budget_mb)\n",
                   static_cast<int>(c.swap.made.size()),
                   geomodnet::carveRoom());
        c.swapSet = false;
        return false;
    }
    return true;
}

void noteIslands(const MergeWork& m)
{
    // (carveislands: the islands it took away with it; their debris is the caller's: m.islandBits)
    state.stats.islands += m.islands;
    state.stats.islandPieces += static_cast<int>(m.islandBits.size());
    state.stats.islandsLeft += m.islandsLeft;
    carveperf::islands(m.islands, static_cast<int>(m.islandBits.size()), m.islandsLeft);
    for (const carveislands::Found::Note& note : m.islandNotes)
    {
        Con_DPrintf("carveislands: island %s: %d pieces, %.1f units cubed, at (%.1f %.1f %.1f)\n",
                    note.taken ? "taken" : "left",
                    note.pieces,
                    note.volume,
                    note.at.x,
                    note.at.y,
                    note.at.z);
    }
}

// The settled cut made (its swap: set again first if a brush changed since); how many chunks were cut, `made` the
// brushes made in their place (-1: refused), `fewer` the brushes fewer by the merge.
int settleCommit(const deform::Carve&                  s,
                 const za::Vector<deform::FacetPlane>& facets,
                 deform::CutWork&                      c,
                 MergeWork&                            m,
                 int&                                  made,
                 int&                                  fewer)
{
    made  = 0;
    fewer = 0;
    if ((!c.swapSet || m.serial != brushes::editSerial()) && !settleSwap(s, facets, c, m))
    {
        made = -1;
        return 0;
    }
    const int cut = m.chunks;
    fewer         = m.fewer;
    if (cut > 0)
    {
        geomodnet::Recorder rec; // (the remote clients cut and merge them again: vr_geomod_net.cpp)
        made = brushes::swapCommit(c.swap);
        rec.cutMerge(s, facets);
        noteIslands(m);
    }
    else
    {
        brushes::swapDrop(c.swap); // (nothing breakable reached: nothing staged, nothing made)
        m.islandBits.clear();
    }
    c.swap.remove.clear();
    c.swap.made.clear();
    c.swap.built.clear();
    c.swapSet = false;
    m.outRemove.clear();
    m.gone.clear();
    return cut;
}

// geomodquest: the swap's brushes prepared over the frames (a budget a frame: vr_geomod_blast_ms; a save's flush: now);
// false: again next frame.
template <typename Set>
bool swapReady(brushes::Swap& swap, bool& set, double until, Set&& setUp)
{
    if (!set)
    {
        if (!setUp())
        {
            return true; // (refused: the commit says so)
        }
        if (!state.flush)
        {
            brushes::swapBegin(swap);
        }
    }
    const double budget = state.flush ? 1e30 : za::max(static_cast<double>(vr_geomod_blast_ms.value), 0.05);
    return brushes::swapPrepare(swap, budget, until);
}

} // namespace

int mergeIn(const glm::dvec3& lo, const glm::dvec3& hi)
{
    MergeWork w;
    mergeGather(lo, hi, w);
    mergeSolve(w);
    return mergeApply(w);
}

int cutMergeIn(const deform::Carve& s, const za::Vector<deform::FacetPlane>& facets, int& made, bool debris)
{
    const progs::ServerVm vm; // replay uses the same VM scope as the other carve operations
    deform::CutWork       c;
    MergeWork             m;
    deform::cutGather(s, c);
    settleGather(s, c, m);
    deform::cutSolve(facets, c);
    settleSolve(facets, c, m);
    int       fewer = 0;
    const int cut   = settleCommit(s, facets, c, m, made, fewer);
    if (debris && cut > 0 && made >= 0)
    {
        carveview::throwIslands(m.islandBits, s.a, static_cast<za::U32>(made) * 2654435761u + static_cast<za::U32>(cut));
    }
    return cut;
}

namespace
{

// carvefast5: before a step changes the brushes (what the light's slices on the pool read: each change stops them
// first, brushlight::sync), they are asked to stop within vr_brush_sync_ms; one still running then (its worker not
// scheduled) puts the step off to the next frame, where the frame waited for it before (the worst carve frames). A
// flush waits as before.
[[nodiscard]] bool lightStopped()
{
    if (state.flush || brushes::trySyncLighting())
    {
        return true;
    }
    carveperf::putOff(carveperf::PutOff::Carve);
    return false;
}

// Whether the step's pool work is done (flush: waited for) and the light's stopped (lightStopped).
[[nodiscard]] bool poolDone(Pending& job, double until)
{
    if (!job.job.valid())
    {
        return lightStopped();
    }
    if (!state.flush && (!carve::ready(job.job, until) || !lightStopped()))
    {
        return false;
    }
    job.job.wait();
    job.job = jobs::Future<void>{};
    return true;
}

// The world pieces within the crater's reach to merge where they can be (in memory on the pool, then made, so the map
// never holds more): gathered here, solved on the pool.
void startMerge(Pending& job, int pieces)
{
    QVR_CARVE_PERF(Merge);
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(job.p.shape, lo, hi);
    mergeGather(lo - 16.0, hi + 16.0, job.merge);
    job.small    = pieces <= carve::smallBatch && job.merge.near.size() <= carve::smallBatch;
    MergeWork* w = &job.merge;
    if (job.forecast && job.forecast->solved && job.forecast->current() && sameInputs(*w, job.forecast->initial))
    {
        auto& f   = job.forecast->first;
        w->near   = ZA_MOVE(f.near);
        w->gone   = ZA_MOVE(f.gone);
        w->built  = ZA_MOVE(f.built);
        w->fewer  = f.fewer;
        job.small = true;
        return;
    }
    job.forecast = {};
    job.job      = jobs::async([w]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Merge};
        mergeSolve(*w);
        mergeBuild(*w);
    });
}

void startCut(Pending& job)
{
    QVR_CARVE_PERF(Cut);
    // A bore is centred on the face the bit touched. Prefer that material to a neighbouring face at a seam.
    if (job.rubble || !geomod::textureAt(job.p.centre, job.p.normal, job.rubbleTexture))
    {
        pickTexture(job.p, job.rubbleTexture);
    }
    deform::cutGather(job.p.shape, job.cut);
    // Both gathers read the same brush revision. Run the dependent solves in order on one worker
    // without waiting for the next server tick between them. settleSwap still checks both revisions.
    {
        QVR_CARVE_PERF(Merge);
        settleGather(job.p.shape, job.cut, job.merge);
    }
    deform::CutWork* w = &job.cut;
    MergeWork*       m = &job.merge;
    if (job.forecast && job.forecast->current() && sameInputs(*m, job.forecast->mergedPieces))
    {
        auto&     f       = job.forecast->settled;
        za::SizeT at      = 0;
        bool      matches = true;
        for (const auto& it : m->near)
        {
            if (!geomod::isUncarvable(it.b.group) && deform::cutReaches(job.p.shape, it.lo, it.hi))
            {
                matches = matches && at < w->chunks.size() && w->chunks[at].id == it.b.id;
                ++at;
            }
        }
        if (matches && at == w->chunks.size() && m->world.model == f.world.model && m->world.boxes == f.world.boxes &&
            m->islandMax == f.islandMax)
        {
            m->outRemove     = ZA_MOVE(f.outRemove);
            m->outMade       = ZA_MOVE(f.outMade);
            m->outBuilt      = ZA_MOVE(f.outBuilt);
            m->islandBits    = ZA_MOVE(f.islandBits);
            m->islandNotes   = ZA_MOVE(f.islandNotes);
            m->islands       = f.islands;
            m->islandsLeft   = f.islandsLeft;
            m->chunks        = f.chunks;
            m->fewer         = f.fewer;
            job.predictedCut = true;
            return;
        }
    }
    const za::Vector<deform::FacetPlane>* facets = &job.p.facets;
    job.job                                      = jobs::async([w, m, facets]
    {
        {
            const carveperf::PoolScope poolTime{carveperf::Pool::Cut};
            deform::cutSolve(*facets, *w);
        }
        const carveperf::PoolScope poolTime{carveperf::Pool::Merge};
        settleSolve(*facets, *w, *m);
    });
}

void noteMs(double& stat, double ms)
{
    stat                = za::max(stat, ms);
    state.stats.worstMs = za::max(state.stats.worstMs, ms);
}

bool finishHole(Pending& job, int made, int cut, int fewer)
{
    if (!state.flush)
    {
        QVR_CARVE_PERF(Upload);
        brushes::publishReadyGroups();
    }
    ++state.stats.carved;
    state.stats.pieces += made - cut;
    state.stats.cut += cut;
    state.stats.made += made;
    state.stats.merged += fewer; // (the cut's pieces merged where they make one: slivers of two leaves on one facet)
    state.stats.lastHoleFrames = state.frame - job.queuedAt;
    state.stats.holeFrames     = za::max(state.stats.holeFrames, state.stats.lastHoleFrames);
    state.stats.lastHoleMs     = (Sys_DoubleTime() - job.queuedTime) * 1000.0;
    state.stats.holeMs         = za::max(state.stats.holeMs, state.stats.lastHoleMs);
    state.stats.holeMsSum += state.stats.lastHoleMs;
    state.stats.holeFramesSum += state.stats.lastHoleFrames;
    ++state.stats.holes;
    state.last    = job.p;
    state.hasLast = true;
    if (job.rubble && job.rubbleTexture[0])
    {
        // (each remote client throws its own: the cut's record carries it, vr_geomod_net.cpp)
        const glm::dvec3 open = job.p.centre - job.p.normal * (job.p.radius * standOff);
        geomodnet::noteRubble(job.rubbleTexture,
                              glm::vec3{open},
                              glm::vec3{job.p.normal},
                              static_cast<float>(job.p.radius),
                              job.p.seed);
    }
    else if (!job.rubble)
    {
        // The bore breaks through on this commit, just as on a remote client's live replay.
        const glm::vec3 centre{job.p.centre}, normal{job.p.normal};
        const float     radius = static_cast<float>(job.p.radius);
        geomodnet::noteRubble(job.rubbleTexture, centre, normal, radius, job.p.seed, true);
        carveview::bore(centre, normal, radius, job.rubbleTexture, job.p.seed);
        if (job.merge.islandBits.empty())
        {
            return true; // no rubble step left, release the held brush rebakes now
        }
    }
    // The rubble thrown the next frame (geomodperf2: its model of a texture made the first time, a frame of its own).
    job.step = Step::Rubble;
    return false;
}

// A matching seed alone is insufficient: the hit and roughness still affect
// the planes. Compare the entire plan before adopting any work done in flight.
bool samePlan(const Plan& a, const Plan& b)
{
    if (a.centre != b.centre || a.normal != b.normal || a.radius != b.radius || a.seed != b.seed ||
        a.shape.radius != b.shape.radius || a.facets.size() != b.facets.size())
        return false;
    for (za::SizeT i = 0; i < a.facets.size(); ++i)
        if (a.facets[i].n != b.facets[i].n || a.facets[i].d != b.facets[i].d)
            return false;
    return true;
}

// One step of the queue's first crater; true when it is done (carved, or refused).
bool step(Pending& job, double until)
{
    const double t0   = Sys_DoubleTime();
    const auto   took = [t0] { return (Sys_DoubleTime() - t0) * 1000.0; };
    switch (job.step)
    {
        case Step::Stage:
        {
            if (!lightStopped())
            {
                return false;
            }
            QVR_CARVE_PERF(Promote);
            glm::dvec3 lo{}, hi{};
            deform::promoteBox(job.p.shape, lo, hi);
            if (state.flight && !state.flush && geomod::previewRunning())
                return false; // never join an unfinished prediction on a live tick
            if (state.flight && until > 0.0 && samePlan(state.flight->plan, job.p) && geomod::acceptPromotion(*state.flight))
                job.forecast = ZA_MOVE(state.flight);
            else
            {
                if (state.flight)
                {
                    geomod::discardPrediction();
                    state.flight = {};
                }
                if (until > 0.0)
                    job.forecast = za::makeUnique<Forecast>(job.p);
                if (!hull::carvedWorldModel() || !geomod::stage(lo, hi, job.forecast.get()))
                {
                    ++state.stats.refused; // (said on the console)
                    return true;
                }
            }
            state.stats.promoteMs = took();
            noteMs(state.stats.promoteMs, took());
            job.step = Step::Promote;
            return false;
        }
        case Step::Promote:
        {
            if (!lightStopped())
            {
                return false;
            }
            geomod::PromoteStats ps;
            bool                 ok = false;
            {
                QVR_CARVE_PERF(Promote);
                const double budget = state.flush ? 1e30 : za::max(static_cast<double>(vr_geomod_blast_ms.value), 0.05);
                if (!geomod::advance(budget, ps, ok, until))
                {
                    noteMs(state.stats.promoteMs, took());
                    return false;
                }
            }
            noteMs(state.stats.promoteMs, took());
            if (!ok)
            {
                ++state.stats.refused; // (said on the console)
                return true;
            }
            state.stats.pieces = ps.pieces;
            state.stats.promoted += ps.pieces;
            if (job.forecast && job.forecast->published)
            {
                auto& f = *job.forecast;
                noteIslands(f.settled);
                job.merge.islandBits = ZA_MOVE(f.settled.islandBits);
                q_strlcpy(job.rubbleTexture, f.texture, sizeof(job.rubbleTexture));
                return finishHole(job,
                                  static_cast<int>(f.settled.outMade.size()),
                                  f.settled.chunks,
                                  f.first.fewer + f.settled.fewer);
            }
            startMerge(job, ps.pieces);
            job.step = Step::Merge;
            return false;
        }
        case Step::Merge:
        {
            if (!poolDone(job, until))
            {
                return false;
            }
            {
                QVR_CARVE_PERF(Merge);
                if (!swapReady(job.merge.swap, job.merge.swapSet, until, [&] { return mergeSwap(job.merge), true; }))
                {
                    noteMs(state.stats.mergeMs, took());
                    return false;
                }
                state.stats.merged += mergeCommit(job.merge);
            }
            noteMs(state.stats.mergeMs, took());
            startCut(job);
            job.step = Step::Cut;
            return false;
        }
        case Step::Cut:
        {
            if (!poolDone(job, 0.0))
            {
                return false;
            }
            int made = 0, cut = 0, fewer = 0;
            {
                QVR_CARVE_PERF(Cut);
                const progs::ServerVm vm;
                bool                  refused = false;
                // (geomodquest: its pieces prepared over the frames, then the chunks and the pieces merged away removed
                // and the pieces made at once)
                if (!swapReady(job.cut.swap,
                               job.cut.swapSet,
                               until,
                               [&]
                {
                    refused = !settleSwap(job.p.shape, job.p.facets, job.cut, job.merge);
                    return !refused;
                }))
                {
                    noteMs(state.stats.cutMs, took());
                    return false;
                }
                if (refused)
                {
                    made = -1;
                }
                else
                {
                    cut = settleCommit(job.p.shape, job.p.facets, job.cut, job.merge, made, fewer);
                }
            }
            noteMs(state.stats.cutMs, took());
            if (made < 0)
            {
                ++state.stats.refused; // the pieces did not fit (said on the console): nothing cut
                return true;
            }
            if (cut == 0)
            {
                return true; // nothing breakable reached (bedrock only)
            }
            return finishHole(job, made, cut, fewer);
        }
        case Step::Rubble:
        {
            carveview::rubbleFx(job.merge.islandBits,
                                job.p.centre,
                                job.p.normal,
                                job.p.radius,
                                job.p.seed,
                                job.rubble ? job.rubbleTexture : "",
                                standOff);
            return true; // (carvefast6: the cut's pieces were merged with it: no merge after)
        }
    }
    return true;
}

// The sphere that holds a plan's polyhedron (what the carve reaches, the promoted box): its corners' farthest.
void holdFacets(Plan& p)
{
    brushes::Brush poly;
    for (const deform::FacetPlane& f : p.facets)
    {
        brushes::Face face;
        face.normal = f.n;
        face.dist   = f.d;
        poly.faces.pushBack(face);
    }
    double far = p.radius;
    brushes::forEachPolygon(poly,
                            [&](int, const glm::dvec3* pts, int cnt)
    {
        for (int i = 0; i < cnt; ++i)
        {
            far = za::max(far, glm::length(pts[i] - p.centre));
        }
    });
    p.shape.kind   = deform::ShapeKind::Sphere;
    p.shape.a      = p.centre;
    p.shape.b      = p.centre;
    p.shape.radius = far + 0.5;
}

// A crater queued (its checks passed): `rubble` false for the drill's bore (it throws its own chips).
void enqueue(Plan&& p, bool rubble)
{
    state.queue.pushBack(Request{ZA_MOVE(p), rubble, state.frame, Sys_DoubleTime()});
}

// Whether a crater has room: its brush slots free (vr_geomod_blast_reserve), a carved box left, room for each pending box even in a chain reaction.
[[nodiscard]] bool roomFor()
{
    const int reserve = za::max(0, static_cast<int>(vr_geomod_blast_reserve.value));
    return geomodnet::carveRoom() - brushes::count() >= reserve && geomod::boxCount() < geomod::maxBoxes &&
           static_cast<int>(state.queue.size() - state.head) < geomod::maxBoxes - geomod::boxCount();
}

} // namespace

Plan plan(const glm::dvec3& hit, const glm::dvec3& normal, double radius, double roughness)
{
    Plan p;
    p.normal = glm::length(normal) > 1e-6 ? glm::normalize(normal) : glm::dvec3{0.0, 0.0, 1.0};
    p.radius = radius;
    p.centre = hit + p.normal * (radius * standOff);
    // The seed: the place (quarter units), the surface's way, the size -- nothing else, so the same blast is the
    // same crater.
    const int key[7] = {static_cast<int>(glm::floor(hit.x * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.y * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(hit.z * 4.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.x * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.y * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(p.normal.z * 64.0 + 0.5)),
                        static_cast<int>(glm::floor(radius * 4.0 + 0.5))};
    p.seed           = hashInts(key, 7);
    za::U32 s        = p.seed;
    roughness        = za::clamp(roughness, 0.0, 1.0);
    // Facets: a Fibonacci sphere's directions (any count, evenly spread), fewer for small blasts, turned at random.
    const int        n    = za::clamp(static_cast<int>(6.0 + radius * 0.25 + 0.5), 12, 24);
    const glm::dmat3 turn = randomTurn(s);
    const double     gold = 2.39996322972865332; // the golden angle
    for (int i = 0; i < n; ++i)
    {
        const double z  = 1.0 - 2.0 * (i + 0.5) / n;
        const double r  = glm::sqrt(za::max(0.0, 1.0 - z * z));
        double       sg = 0.0, cg = 0.0;
        geom::portableSinCos(gold * i, sg, cg);
        const glm::dvec3 d = turn * glm::dvec3{r * cg, r * sg, z};
        // The plane tangent to the ellipsoid (the sphere squashed along the normal): its support along d.
        const double k  = glm::dot(d, p.normal);
        const double sp = glm::sqrt(za::max(1e-9, 1.0 + (squash * squash - 1.0) * k * k));
        // Pushed in and out: rock broken off, a few facets cut deeper (a chunk gone).
        double jitter = draw(s, -0.22, 0.12);
        if (draw(s, 0.0, 1.0) < 0.2)
        {
            jitter -= 0.2;
        }
        deform::FacetPlane f;
        f.n = d;
        f.d = glm::dot(d, p.centre) + radius * sp * (1.0 + roughness * jitter);
        p.facets.pushBack(f);
    }
    holdFacets(p);
    return p;
}

Plan sphere(const glm::dvec3& centre, const glm::dvec3& normal, double radius)
{
    Plan p;
    p.normal = glm::length(normal) > 1e-6 ? glm::normalize(normal) : glm::dvec3{0.0, 0.0, 1.0};
    p.radius = radius;
    p.centre = centre;
    // The seed: the place (quarter units) and the size; its facets an even Fibonacci sphere's, turned by it.
    const int key[4]      = {static_cast<int>(glm::floor(centre.x * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(centre.y * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(centre.z * 4.0 + 0.5)),
                             static_cast<int>(glm::floor(radius * 4.0 + 0.5))};
    p.seed                = hashInts(key, 4);
    za::U32          s    = p.seed;
    const glm::dmat3 turn = randomTurn(s);
    const double     gold = 2.39996322972865332; // the golden angle
    for (int i = 0; i < sphereFacets; ++i)
    {
        const double z  = 1.0 - 2.0 * (i + 0.5) / sphereFacets;
        const double r  = glm::sqrt(za::max(0.0, 1.0 - z * z));
        double       sg = 0.0, cg = 0.0;
        geom::portableSinCos(gold * i, sg, cg);
        deform::FacetPlane f;
        f.n = turn * glm::dvec3{r * cg, r * sg, z};
        f.d = glm::dot(f.n, centre) + radius;
        p.facets.pushBack(f);
    }
    holdFacets(p);
    return p;
}

double radiusFor(float damage, Kind kind, Material material)
{
    const double r = static_cast<double>(damage) * damageToR * static_cast<double>(vr_geomod_explosion_scale.value) *
                     static_cast<double>(kindStrength(kind)) * static_cast<double>(materialScale(material));
    if (r < static_cast<double>(vr_geomod_blast_radius_min.value) || r <= 0.0)
    {
        return 0.0;
    }
    return za::min(r, static_cast<double>(vr_geomod_blast_radius_max.value));
}

const char* outcomeName(Outcome o)
{
    switch (o)
    {
        case Outcome::Queued:
            return "queued";
        case Outcome::Off:
            return "off";
        case Outcome::Small:
            return "small";
        case Outcome::NoSurface:
            return "no surface";
        case Outcome::BrushModel:
            return "brush model";
        case Outcome::Sky:
            return "sky";
        case Outcome::Full:
            return "full";
        case Outcome::Count:
            break;
    }
    return "?";
}

namespace
{
double impactRadius(const glm::vec3& hit, const glm::vec3& normal, float damage, Kind kind, Stats& st)
{
    // geomodkinds: the wall's material (its texture's name) scales the crater: metal gives less, dirt more.
    (void)geomod::textureAt(glm::dvec3{hit}, glm::dvec3{normal}, st.lastTexture);
    st.lastKind = kind;
    // texmarksmat: the texture's own marks on its material's (Materials Matter on): its resistance takes from the
    // damage (a weak blast may carve nothing), its size scales the crater that carves.
    const geomodtex::Marks tm = geomodtex::marksOf(st.lastTexture);
    st.lastMaterial           = materialOf(st.lastTexture, tm);
    const bool marked         = vr_blastmat.value != 0.f;
    double     radius         = radiusFor(marked ? damage / za::max(tm.resist, 0.05f) : damage, kind, st.lastMaterial);
    if (marked && radius > 0.0)
    {
        radius = za::min(radius * static_cast<double>(za::max(tm.size, 0.f)),
                         static_cast<double>(vr_geomod_blast_radius_max.value));
    }
    st.lastRadius = radius;
    return radius;
}

double carveDeadline()
{
    // Let small blasts use spare time this frame. Charge earlier work (including uploads and any
    // previous server ticks) against one millisecond at most. Keep tight budgets on the staged path.
    double slice = za::min(1.0, static_cast<double>(za::min(vr_geomod_blast_ms.value, vr_brush_upload_ms.value)));
    carveperf::Frame frame;
    if (carveperf::frame(0, frame) && frame.serial == profile::nextFrameSerial())
    {
        slice -= frame.totalMs;
    }
    return !state.flush && !isDedicated && slice >= 0.3 ? Sys_DoubleTime() + slice * 0.001 : 0.0;
}

// The world itself (edict 0) of the server's VM.
[[nodiscard]] bool isWorld(const edict_t* e)
{
    return e == qcvm->edicts;
}

// The stock player's rocket uses 120 radius damage. This is a hint only:
// the real blast still traces, resolves its material, and builds its own plan.
void predictRocket(int missile)
{
    const double until = carveDeadline();
    if (until == 0.0 || !roomFor())
        return;
    edict_t* e = progs::edictAt(missile);
    if (!e || e->v.movetype != static_cast<float>(MOVETYPE_FLYMISSILE) || kindOf(e, false) != Kind::Rocket)
        return;
    QVR_CARVE_PERF(Promote);
    // Match SV_Physics_Toss rounding at each tick, including the final missile trace.
    const glm::vec3 v     = geom::vec(e->v.velocity);
    const glm::vec3 start = geom::vec(e->v.origin);
    const glm::vec3 move  = v * static_cast<float>(host_frametime);
    constexpr int   ticks = 5;
    const auto      ahead = worldtrace::serverLine(start, start + move * static_cast<float>(ticks), e);
    if (!isWorld(ahead.ent) || ahead.startsolid || ahead.allsolid || ahead.fraction >= 1.f || ahead.fraction * ticks < 1.f)
        return;
    glm::vec3 from  = start;
    const int steps = static_cast<int>(ahead.fraction * ticks);
    for (int k = 0; k < steps; ++k)
        from += move;
    const auto touch = worldtrace::serverLine(from, from + move, e, MOVE_MISSILE);
    if (!isWorld(touch.ent) || touch.startsolid || touch.allsolid || touch.fraction >= 1.f)
        return;
    // A small wall should pay for at most one gather on the approach.
    state.expire           = host_framecount + steps + 1;
    constexpr float damage = 120.f;
    const float     reach  = static_cast<float>(radiusFor(damage, Kind::Rocket) * reachShare);
    glm::vec3       hit{}, normal{};
    bool            brushModel = false;
    if (reach <= 0.f || !findSurface(geom::vec(touch.endpos), v, reach, e, hit, normal, brushModel) || brushModel)
        return;
    Stats        scratch{};
    const double radius = impactRadius(hit, normal, damage, Kind::Rocket, scratch);
    if (radius <= 0.0 || Sys_DoubleTime() + 0.00015 >= until || !brushes::trySyncLighting())
        return;
    auto f = za::makeUnique<Forecast>(plan(glm::dvec3{hit}, glm::dvec3{normal}, radius, vr_geomod_roughness.value));
    glm::dvec3 lo{}, hi{};
    deform::promoteBox(f->plan.shape, lo, hi);
    if (Sys_DoubleTime() + 0.00015 < until && geomod::predictPromotion(lo, hi, *f))
        state.flight = ZA_MOVE(f);
}
} // namespace

extern "C" void VR_MissileFlight(edict_t* e)
{
    if (!isDedicated && svs.maxclients == 1 && !state.flight && host_framecount >= state.expire && state.queue.empty() &&
        geomod::enabled() && vr_geomod_explosions.value != 0.f && kindOf(e, false) == Kind::Rocket)
        state.missile = NUM_FOR_EDICT(e);
}

Outcome blast(edict_t* inflictor, float damage, const edict_t* ignore, const Source& from)
{
    if (!inflictor)
    {
        return Outcome::Off;
    }
    if (!geomod::enabled())
    {
        ++state.stats.outcomes[static_cast<int>(Outcome::Off)];
        return Outcome::Off; // (the destructible world off, vr_geomod 0: as 1.1)
    }
    QVR_CARVE_PERF(Blast);
    const glm::vec3 origin = from.hasOrigin
                                 ? from.origin
                                 : glm::vec3{inflictor->v.origin[0], inflictor->v.origin[1], inflictor->v.origin[2]};
    geomoddoors::blast(inflictor, origin, damage); // (geomoddoors: unlocked doors near it blown off their hinges)
    const glm::vec3 velocity{inflictor->v.velocity[0], inflictor->v.velocity[1], inflictor->v.velocity[2]};
    const bool      on   = vr_geomod_explosions.value != 0.f;
    const auto      done = [](Outcome o)
    {
        ++state.stats.outcomes[static_cast<int>(o)];
        return o;
    };
    if (!on || !sv.active || !sv.worldmodel)
    {
        return done(Outcome::Off);
    }
    const progs::ServerVm vm;
    const Kind            kind = from.kind != Kind::Count ? from.kind : kindOf(inflictor, from.ad); // (geomodkinds)
    const double          reachRadius = radiusFor(damage, kind); // (the kind's: the wall's material is not known yet)
    if (reachRadius <= 0.0)
    {
        return done(Outcome::Small);
    }
    // A rocket that hit a door, a lift, a button: it is theirs (brush models are never carved; a static one is:
    // geomodents, vr_geomod.hpp "Static brush entities").
    if (ignore && !isWorld(ignore) && static_cast<int>(ignore->v.solid) == SOLID_BSP &&
        brushes::ofEntity(NUM_FOR_EDICT(const_cast<edict_t*>(ignore))) == 0 &&
        !geomod::carvableEntity(NUM_FOR_EDICT(const_cast<edict_t*>(ignore))))
    {
        return done(Outcome::BrushModel);
    }
    glm::vec3 hit{}, normal{};
    bool      brushModel = false;
    if (!findSurface(origin, velocity, static_cast<float>(reachRadius * reachShare), inflictor, hit, normal, brushModel))
    {
        return done(Outcome::NoSurface);
    }
    if (brushModel)
    {
        return done(Outcome::BrushModel);
    }
    const double radius = impactRadius(hit, normal, damage, kind, state.stats);
    if (radius <= 0.0)
    {
        return done(Outcome::Small);
    }
    Plan       p = plan(glm::dvec3{hit}, glm::dvec3{normal}, radius, static_cast<double>(vr_geomod_roughness.value));
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(p.shape, lo, hi);
    if (geomod::skyIn(lo - 8.0, hi + 8.0))
    {
        return done(Outcome::Sky);
    }
    if (!roomFor())
    {
        return done(Outcome::Full);
    }
    enqueue(static_cast<Plan&&>(p), true);
    return done(Outcome::Queued);
}

Outcome bore(const glm::dvec3& centre, const glm::dvec3& normal, double radius)
{
    if (!geomod::enabled() || !sv.active || !sv.worldmodel || radius <= 0.0)
    {
        return Outcome::Off;
    }
    QVR_CARVE_PERF(Blast);
    Plan       p = sphere(centre, normal, radius);
    glm::dvec3 lo{}, hi{};
    deform::shapeBounds(p.shape, lo, hi);
    if (geomod::skyIn(lo - 8.0, hi + 8.0))
    {
        return Outcome::Sky;
    }
    if (!roomFor())
    {
        return Outcome::Full;
    }
    enqueue(static_cast<Plan&&>(p), false);
    return Outcome::Queued;
}

void serverFrame()
{
    const bool enabled = geomod::enabled() && vr_geomod_explosions.value != 0.f && sv.active && sv.worldmodel;
    if (enabled)
    {
        geomod::prepare(); // (the map's classification on the pool, before its first blast needs it)
    }
    geomod::serverFrame(); // (geomodents: a carved static brush entity QC removed takes its pieces)
    const int missile = state.missile;
    state.missile     = 0;
    if (state.queue.empty())
    {
        if (state.flight && host_framecount >= state.expire && !geomod::previewRunning())
        {
            geomod::discardPrediction();
            state.flight = {};
        }
        if (missile && enabled)
            predictRocket(missile);
        return;
    }
    if (!sv.active || !sv.worldmodel)
    {
        state.active = {};
        state.head   = 0;
        state.queue.clear();
        geomod::cancelStaged();
        brushes::holdRebakes(false);
        return;
    }
    ++state.frame;
    state.expire          = 0;
    const double deadline = carveDeadline();
    // Once rubble is out, the next crater can start its promotion job while this frame renders.
    while (!state.queue.empty())
    {
        brushes::holdRebakes(true);
        if (!state.active)
        {
            state.active                         = za::makeUnique<Pending>();
            static_cast<Request&>(*state.active) = ZA_MOVE(state.queue[state.head]);
        }
        const Step   before = state.active->step;
        const bool   rubble = before == Step::Rubble;
        const double until  = state.active->rubble && state.active->small ? deadline : 0.0;
        if (!step(*state.active, until))
        {
            // Only follow transitions to small or already solved work. Never retry a stalled
            // step or wait on a new cut here. Leave rubble for after the hole.
            if (state.active->small && state.active->step != before &&
                (state.active->step == Step::Promote || state.active->step == Step::Merge ||
                 (state.active->step == Step::Cut && state.active->predictedCut)) &&
                until > Sys_DoubleTime() + 0.00006)
            {
                continue;
            }
            return;
        }
        state.active = {};
        if (++state.head == state.queue.size())
        {
            state.queue.clear();
            state.head = 0;
        }
        else if (state.head >= 64 && state.head * 2 >= state.queue.size())
        {
            state.queue.erase(state.queue.begin(), state.queue.begin() + state.head);
            state.head = 0;
        }
        brushes::holdRebakes(false);
        if (!rubble || state.flush)
        {
            return;
        }
    }
}

void flush()
{
    state.flush = true;
    while (!state.queue.empty() && sv.active)
    {
        serverFrame();
    }
    state.flush = false;
}

void shutdown()
{
    state.active = {}; // (its pool job joined first)
    state.queue.clear();
    state.head = 0;
}

int pending()
{
    return static_cast<int>(state.queue.size() - state.head);
}

int pendingStep()
{
    return state.queue.empty() ? -1 : static_cast<int>(state.active ? state.active->step : Step::Stage);
}

const Stats& stats()
{
    return state.stats;
}

void resetStats()
{
    state.stats = Stats{};
}

bool lastPlan(Plan& out)
{
    if (state.hasLast)
    {
        out = state.last;
    }
    return state.hasLast;
}

} // namespace qvr::blastcarve

// geomodsave: before a save's snapshot (host_cmd.c Host_SavegameRun: save, quicksave, the autosaves): the craters
// under way and queued carved now, as their frames would have (the same steps in the same order: the same pieces and
// ids), so the save holds them whole. A half-built one's hidden pieces are not saved, and the queue is not: without
// this the crater was lost, or half its world left promoted with no cut.
extern "C" void VR_GeomodBeforeSave(void)
{
    if (qvr::blastcarve::pending() > 0)
    {
        qvr::blastcarve::flush();
    }
}
