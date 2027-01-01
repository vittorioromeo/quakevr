#include "vr_map_resources.hpp"
// vr_worldrelight.cpp -- the world's own light round a carve made again in the game (vr_worldrelight.hpp).

#include "vr_worldrelight.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "bspfile.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_api_render.h"
#include "vr_ambient.hpp"
#include "vr_brushlight.hpp"
#include "vr_carveperf.hpp"
#include "vr_geomod.hpp"
#include "vr_brushes.hpp"
#include "vr_jobs.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_skyholes.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_worldcells.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "tunables/vr_tunables_misc_b.hpp"

#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <string.h>
#include <glm/common.hpp>
#include <glm/geometric.hpp>

namespace qvr::worldrelight
{
namespace
{

constexpr int minimumLuxels = 8; // the luxels a frame's first slice does at least (work)
constexpr int stopFrame     = 1; // state.stop: the frame's (stopSlices)
constexpr int stopNow       = 2; // ... any other: at once

// A surface whose light the carve changed (or is going back to its compiled light).
struct Relit
{
    za::Vector<za::U8>      base;      // its compiled samples
    int                     rect[4]{}; // its lightmap rectangle (x, y, w, h)
    za::Vector<unsigned>    fade;      // consecutive source and target rectangles (empty: no fade)
    [[nodiscard]] unsigned* target()
    {
        return fade.data() + fade.size() / 2;
    }
    double start{0.0};      // ... begun (realtime)
    int    step{-1};        // ... its last step uploaded
    int    steps{1};        // ... of this many (skylight3: by how far its light changes)
    bool   compiled{false}; // its samples the compiled ones again: dropped at the fade's end
};

// A job: a few surfaces, nearest first, each its delta (made on the pool, a slice a frame).
struct Batch
{
    za::Vector<int>                  faces; // world surface items (brushlight::worldSurfaces)
    za::Vector<za::U32>              serials;
    za::Vector<za::Vector<float>>    deltas;
    za::Vector<brushlight::SkySight> sights;          // skylight3: what each surface's luxels see of the holes' lights
    int                              next{0}, row{0}; // the surface under way, its next row
    bool                             finished{false};
    bool                             off{false}; // vr_brush_bake_world 0: every surface back to compiled
    double                           ms{0.0};
    int                              traces{0};
};

struct Queued
{
    float   dist{0.f};
    int     face{0};
    za::U32 serial{0};
};

// Consecutive carved boxes and their bounds (boxDistance: a crater's boxes lie together).
struct BoxGroup
{
    glm::dvec3 lo{0.0}, hi{0.0};
    za::SizeT  first{0}, last{0}; // boxes' indices (pairs), last not included
};

// A gathering: what changed, copied on the main thread, and the surfaces it asks for, found by a pool job (gatherJob).
struct Gathering
{
    const qmodel_t*                world{nullptr};
    const cells::Index*            index{nullptr};
    cells::Taken                   taken;
    bool                           on{true};
    double                         reach{0.0};
    za::Vector<glm::dvec3>         boxes;
    za::Vector<BoxGroup>           groups;
    za::Vector<lightfixtures::Off> out, sky, gone;
    za::Vector<glm::vec3>          switched; // the switched lights' reach (lo, hi)
    za::Vector<za::U8>             had;      // per surface item: its light changed before (Relit)
    za::Vector<za::U8>             mark;     // per surface item: looked at
    za::Vector<Queued>             found;    // nearest first (their serials given as they are taken)
};

struct State
{
    const qmodel_t*                          world{nullptr};
    ankerl::unordered_dense::map<int, Relit> relit; // by surface item
    za::Vector<za::U32>                      want;  // per surface item: its latest request (0: none)
    Gathering                                gathering;
    jobs::Future<void>                       gatherJob; // valid: a gathering under way (its result not taken yet)
    // skylight3: by surface item, what its luxels saw of the holes' lights at its last relight (the slices read it;
    // written at the hand-over, the slices stopped)
    ankerl::unordered_dense::map<int, brushlight::SkySight> sight;
    za::Vector<Queued>               queue;  // nearest at the back, so consuming a batch never shifts the rest
    za::Vector<Queued>               merged; // (takeGathered's: the queue made again, geomodperf4)
    za::U32                          serial{0};
    za::Vector<za::UniquePtr<Batch>> batches, idle; // completed batches reused within this map
    za::Vector<jobs::Future<void>>   running;
    za::Atomic<int>                  stop{0};
    za::Atomic<int>                  nextBatch{0}; // the next job a worker takes (work)
    za::Atomic<int> late{0}, early{0}; // the worker shares begun at the next frame's stop, and before it (work: info)
    za::Vector<glm::dvec3> boxes;      // the carve's boxes, as the slices read them
    za::U32                pieces{0};  // skylight3: ... and the world pieces' count (brushlight::SkySight::pieces)
    za::Vector<za::U8>     samples;
    za::Vector<unsigned>   texels;
    cells::Taken           taken;
    Stats                  stats;
    bool                   wasOn{true};
    bool                   fadesPending{};
    bool                   warmed{false}; // carvefast6: this world's lights and fixtures read (frameBody, its start)
    za::Vector<int>        switched;      // geomodlights: the lights switched this frame (vr_lightfixtures.hpp)
    za::Vector<glm::vec3> rebakeAfter; // ... their reach (lo, hi): the brushes there baked again once the world's relit
    // carvefast3: the samples' changes counted (never reset: a bake's stamp is held against it), and each surface
    // item's count at its last change (changedAt)
    za::U32             changes{0};
    za::Vector<za::U32> changedAt;
};
State state; // seat-shared: the one world's (the listen server's, or a remote client's replica)

cells::Subscriber carveCells{"world relight", cells::KindBox | cells::KindBrush, 512.f}; // seat-shared: as `state`

[[nodiscard]] const qmodel_t* currentWorld()
{
    return cl.worldmodel; // (the client's lightmap: a listen server's world is the same model)
}

[[nodiscard]] msurface_t* surfaceIn(const qmodel_t* w, int item)
{
    return w && item >= 0 && item < w->nummodelsurfaces ? &w->surfaces[w->firstmodelsurface + item] : nullptr;
}

// (main thread: the pool's slices read state.world, never cl, which is the seat the main thread has current;
// modellight2)
[[nodiscard]] msurface_t* surfaceOf(int item)
{
    return surfaceIn(cl.worldmodel, item);
}

[[nodiscard]] int styleCount(const msurface_t& s)
{
    int n = 0;
    while (n < MAXLIGHTMAPS && s.styles[n] != 255)
    {
        n++;
    }
    return n;
}

[[nodiscard]] za::SizeT sampleBytes(const msurface_t& s)
{
    return static_cast<za::SizeT>(styleCount(s) * ((s.extents[0] >> 4) + 1) * ((s.extents[1] >> 4) + 1) * 3);
}

void dropAll()
{
    sync();
    if (state.gatherJob.valid())
    {
        state.gatherJob.get(); // (its world gone: what it found is dropped)
    }
    state.relit.clear();
    state.fadesPending = false;
    state.stats.fading = 0;
    state.sight.clear();
    state.want.clear();
    state.queue.clear();
    state.batches.clear();
    state.idle.clear();
    state.boxes.clear();
    state.rebakeAfter.clear();
    state.changedAt.clear();
    state.world  = nullptr;
    state.warmed = false;
    lightfixtures::reset(); // (the lights as their fixtures say again, every one out relit: the samples are made anew)
    skyholes::reset();
    ambient::gridRelightDrop();
}
// These are client lightmaps and renderer jobs, not replicated collision. A new local
// signon invalidates them even if a listen server still owns the same BSP.
mem::Reset serverWorldReset{"world relight", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &dropAll}; // seat-shared: a registration
mem::Reset clientStateReset{"world relight", mem::ResetEvent::ClientWorld, mem::ResetPhase::World, &dropAll}; // seat-shared: a registration

constexpr za::SizeT groupBoxes = 8;

void groupsOf(const za::Vector<glm::dvec3>& boxes, za::Vector<BoxGroup>& groups)
{
    groups.clear();
    for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
    {
        if (i % (groupBoxes * 2) == 0)
        {
            groups.pushBack(BoxGroup{boxes[i], boxes[i + 1], i, i + 2});
            continue;
        }
        BoxGroup& g = groups.back();
        g.lo        = glm::min(g.lo, boxes[i]);
        g.hi        = glm::max(g.hi, boxes[i + 1]);
        g.last      = i + 2;
    }
}

// The distance from p to the nearest carved box (huge: none). A group no nearer than the best so far is skipped.
[[nodiscard]] double boxDistance(const glm::dvec3& p, const za::Vector<glm::dvec3>& boxes, const za::Vector<BoxGroup>& groups)
{
    const auto squared = [&p](const glm::dvec3& lo, const glm::dvec3& hi)
    {
        const glm::dvec3 d = p - glm::clamp(p, lo, hi);
        return glm::dot(d, d);
    };
    double best = 1e60;
    for (const BoxGroup& g : groups)
    {
        if (squared(g.lo, g.hi) >= best)
        {
            continue;
        }
        for (za::SizeT i = g.first; i < g.last; i += 2)
        {
            best = za::min(best, squared(boxes[i], boxes[i + 1]));
        }
    }
    return za::sqrt(best);
}

// The surfaces the taken cells hold (and every changed one, at a change of every cell), queued by their distance to
// the nearest box; those out of reach of every box only when changed now (back to compiled).
// geomodlights: and those in reach of a light switched now (`switched`), or of one out (vr_lightfixtures.hpp), by their
// distance to it when nearer.
// A pool job: it reads `g`, the world's surfaces and their index alone (none of them change while a world stays: sync
// and dropAll wait for it). On the main thread it was a frame of 20-70 ms when a light went out in a big carved map.
void gather(Gathering& g)
{
    const qmodel_t*                       w     = g.world;
    const za::Vector<glm::dvec3>&         boxes = g.boxes;
    const za::Vector<lightfixtures::Off>& out   = g.out;
    const za::Vector<lightfixtures::Off>& sky   = g.sky;
    const za::Vector<lightfixtures::Off>& gone  = g.gone;
    const cells::Index&                   idx   = *g.index;
    const cells::Taken&                   taken = g.taken;
    const double                          reach = g.reach;
    groupsOf(boxes, g.groups);
    g.mark.assign(static_cast<za::SizeT>(w->nummodelsurfaces), 0);
    g.found.clear();
    const auto consider = [&](za::U32 item)
    {
        if (item >= g.mark.size() || g.mark[item])
        {
            return;
        }
        g.mark[item]          = 1;
        const msurface_t* s   = surfaceIn(w, static_cast<int>(item));
        const bool        had = g.had[item] != 0;
        if (!s || (!had && (!s->samples || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) || !s->texinfo)))
        {
            return;
        }
        const glm::dvec3 c       = (glm::dvec3{s->mins[0], s->mins[1], s->mins[2]} +
                                    glm::dvec3{s->maxs[0], s->maxs[1], s->maxs[2]}) *
                                   0.5;
        const glm::dvec3 e       = (glm::dvec3{s->maxs[0], s->maxs[1], s->maxs[2]} -
                                    glm::dvec3{s->mins[0], s->mins[1], s->mins[2]}) *
                                   0.5;
        const double     radius  = glm::length(e);
        double           d       = za::max(boxDistance(c, boxes, g.groups) - radius, 0.0);
        bool             near    = d <= reach;
        const auto       reached = [&](const lightfixtures::Off& o, bool facing)
        {
            const double dl = za::max(glm::length(c - o.origin) - radius, 0.0);
            if (dl > o.reach)
            {
                return;
            }
            if (facing && s->plane)
            {
                const glm::dvec3 n{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]};
                const double     side = (glm::dot(n, o.origin) - static_cast<double>(s->plane->dist)) *
                                        ((s->flags & SURF_PLANEBACK) ? -1.0 : 1.0);
                if (side <= 0.0)
                {
                    return; // (behind it: none of its light)
                }
            }
            d    = near ? za::min(d, dl) : dl;
            near = true;
        };
        for (const lightfixtures::Off& o : out)
        {
            reached(o, false);
        }
        for (const lightfixtures::Off& o : sky)
        {
            reached(o, true);
        }
        for (const lightfixtures::Off& o : gone)
        {
            reached(o, true);
        }
        if (!had && (!g.on || !near))
        {
            return;
        }
        g.found.pushBack(Queued{static_cast<float>(d), static_cast<int>(item), 0});
    };
    if (taken.all)
    {
        for (za::SizeT i = 0; i + 1 < boxes.size(); i += 2)
        {
            cells::forEachIn(idx, glm::vec3{boxes[i] - reach}, glm::vec3{boxes[i + 1] + reach}, consider);
        }
        for (const lightfixtures::Off& o : out)
        {
            cells::forEachIn(idx, glm::vec3{o.origin - o.reach}, glm::vec3{o.origin + o.reach}, consider);
        }
        for (const lightfixtures::Off& o : sky)
        {
            cells::forEachIn(idx, glm::vec3{o.origin - o.reach}, glm::vec3{o.origin + o.reach}, consider);
        }
        for (za::SizeT i = 0; i < g.had.size(); i++)
        {
            if (g.had[i])
            {
                consider(static_cast<za::U32>(i));
            }
        }
    }
    else
    {
        // (one query over the taken cells' bounds: the reach test above keeps the surfaces near a box)
        glm::vec3 lo{1e30f}, hi{-1e30f};
        for (const za::U32 cell : taken.cells)
        {
            glm::vec3 clo, chi;
            cells::cellBounds(cell, clo, chi);
            lo = glm::min(lo, clo);
            hi = glm::max(hi, chi);
        }
        if (!taken.cells.empty())
        {
            // (a border cell is open-ended: the bounds kept in the grid's box, which its border cells hold)
            const cells::Grid& g   = cells::grid();
            const glm::vec3    gHi = g.origin + glm::vec3{static_cast<float>(g.n[0]),
                                                          static_cast<float>(g.n[1]),
                                                          static_cast<float>(g.n[2])} *
                                                    g.size;
            cells::forEachIn(idx, glm::clamp(lo, g.origin, gHi), glm::clamp(hi, g.origin, gHi), consider);
        }
    }
    // (a light out now: the surfaces in its reach darkened; on again: those it lit back to their light)
    for (za::SizeT i = 0; i + 1 < g.switched.size(); i += 2)
    {
        cells::forEachIn(idx, g.switched[i], g.switched[i + 1], consider);
    }
    for (const lightfixtures::Off& o : gone)
    {
        cells::forEachIn(idx, glm::vec3{o.origin - o.reach}, glm::vec3{o.origin + o.reach}, consider);
    }
    za::stableSort(g.found.begin(), g.found.end(), [](const Queued& a, const Queued& b) { return a.dist < b.dist; });
}

// A gathering of the surfaces `taken`'s cells and the `switched` lights reach begun (main thread; none under way).
void startGather(const cells::Taken& taken, bool on, const za::Vector<int>& switched)
{
    const qmodel_t* w = currentWorld();
    Gathering&      g = state.gathering;
    g.boxes           = geomod::boxList();
    // skylight: ... and in reach of a hole's soft light (vr_skyholes.hpp), or of where one was till now
    // (skylight3: only the surfaces it can reach: in its reach and facing it)
    g.out  = lightfixtures::offLights();
    g.sky  = skyholes::lights();
    g.gone = skyholes::vacated();
    if (!w || (g.boxes.empty() && state.relit.empty() && g.out.empty() && g.sky.empty() && g.gone.empty()))
    {
        return;
    }
    g.index = &brushlight::worldSurfaces();
    if (!g.index->valid())
    {
        return;
    }
    g.world = w;
    g.taken = taken;
    g.on    = on;
    g.reach = za::max(static_cast<double>(vr_brush_bake_reach.value), 0.0);
    g.had.assign(static_cast<za::SizeT>(w->nummodelsurfaces), 0);
    for (const auto& [item, r] : state.relit)
    {
        g.had[static_cast<za::SizeT>(item)] = 1;
    }
    g.switched.clear();
    for (const int j : switched)
    {
        brushlight::LightView l;
        if (brushlight::lightView(j, l))
        {
            g.switched.pushBack(glm::vec3{l.origin - l.reach});
            g.switched.pushBack(glm::vec3{l.origin + l.reach});
        }
    }
    state.gatherJob = jobs::async([] { gather(state.gathering); });
}

// The gathering's surfaces into the queue (main thread, its job done): each asked for anew, so what a job makes of an
// older request of it is dropped.
void takeGathered()
{
    state.gatherJob.get();
    za::Vector<Queued>& found = state.gathering.found;
    if (found.empty())
    {
        return;
    }
    if (state.stats.firstAt < 0.0)
    {
        state.stats.firstAt    = realtime;
        state.stats.firstFrame = host_framecount;
    }
    state.stats.requests += static_cast<za::U32>(found.size());
    if (state.want.size() < state.gathering.had.size())
    {
        state.want.resize(state.gathering.had.size(), 0u);
    }
    for (Queued& q : found)
    {
        q.serial                                   = ++state.serial;
        state.want[static_cast<za::SizeT>(q.face)] = q.serial;
    }
    // geomodperf4: the queue without its stale entries (a surface asked for again: only its newest request is live),
    // merged with the new ones (the old first on a tie). Kept, the stale grew it past a million entries on vrstart.
    state.merged.clear();
    state.merged.reserve(state.queue.size() + found.size());
    // Walk the new (nearest-first) list backwards. On ties insert new entries first so the old ones pop first.
    za::SizeT b = found.size();
    for (const Queued& q : state.queue)
    {
        if (state.want[static_cast<za::SizeT>(q.face)] != q.serial)
        {
            continue;
        }
        while (b && found[b - 1].dist >= q.dist)
        {
            state.merged.pushBack(found[--b]);
        }
        state.merged.pushBack(q);
    }
    while (b)
    {
        state.merged.pushBack(found[--b]);
    }
    state.queue.swap(state.merged);
}

// Slice of batch `b` until `until` or a stop (any thread): its surfaces' deltas, `minimum` luxels at least.
void slice(Batch& b, double until, int minimum)
{
    const double t0     = Sys_DoubleTime();
    int          luxels = 0;
    // (a sync's stop at once, a luxel's traces at most; the time every 8 luxels)
    const auto stop = [&]
    {
        const int how = state.stop.loadRelaxed();
        return how == stopNow || (luxels++ >= minimum && (how != 0 || ((luxels & 7) == 0 && Sys_DoubleTime() >= until)));
    };
    const auto abort = [] { return state.stop.loadRelaxed() == stopNow; };
    while (b.next < static_cast<int>(b.faces.size()))
    {
        const za::SizeT   k    = static_cast<za::SizeT>(b.next);
        const msurface_t* s    = surfaceIn(state.world, b.faces[k]); // (on the pool: the world of the frame's start)
        const auto        seen = state.sight.find(b.faces[k]);
        b.sights[k].pieces     = state.pieces;
        if (b.off || !s ||
            brushlight::carveDelta(s,
                                   state.boxes,
                                   b.deltas[k],
                                   b.row,
                                   b.traces,
                                   stop,
                                   abort,
                                   seen != state.sight.end() ? &seen->second : nullptr,
                                   &b.sights[k]))
        {
            b.next++;
            b.row = 0;
            continue;
        }
        break;
    }
    b.finished = b.next >= static_cast<int>(b.faces.size());
    b.ms += (Sys_DoubleTime() - t0) * 1000.0;
}

// A worker's share of the frame (any thread): the jobs in order, each taken once (the shared counter), for `ms`
// milliseconds from its own start (it may start after the bake's slices on the same workers). The first worker's first
// slice does a few luxels even when stopped before it began (no worker free before the next frame's stop: it then runs
// on the main thread by the stop) so the relight still moves on. geomodrelight2: the bake's run() stopped every share
// at once (its sync was the relight's too), so all ran that way, 8 luxels a frame (~0.7 s a blast); now they run beside
// the bake's until the next frame (late/early: vr_brush_bake_world_info).
void work(double ms, bool first)
{
    const carveperf::PoolScope poolTime{carveperf::Pool::Relight};
    (void)(state.stop.loadRelaxed() != 0 ? state.late : state.early).fetchAddRelaxed(1);
    const double until = Sys_DoubleTime() + ms * 0.001;
    for (int n = 0;; n++)
    {
        const int  i       = state.nextBatch.fetchAddRelaxed(1);
        const bool minimum = first && n == 0;
        const int  how     = state.stop.loadRelaxed();
        if (i >= static_cast<int>(state.batches.size()) || how == stopNow || (!minimum && how != 0))
        {
            return;
        }
        slice(*state.batches[static_cast<za::SizeT>(i)], until, minimum ? minimumLuxels : 0);
        if (Sys_DoubleTime() >= until)
        {
            return;
        }
    }
}

// Surface `item`'s light: its compiled samples plus `delta` (empty: as compiled), written, its fade begun.
void apply(int item, const za::Vector<float>& delta)
{
    msurface_t* s = surfaceOf(item);
    if (!s || !s->samples)
    {
        return;
    }
    const za::SizeT n   = sampleBytes(*s);
    auto            it  = state.relit.find(item);
    bool            any = false;
    if (delta.size() == n)
    {
        for (const float v : delta)
        {
            any = any || za::abs(v) >= 0.5f;
        }
    }
    if (it == state.relit.end())
    {
        if (!any)
        {
            return; // (as compiled, and so it stays)
        }
        Relit r;
        r.base.resize(n);
        for (za::SizeT i = 0; i < n; i++)
        {
            r.base[i] = s->samples[i];
        }
        it = state.relit.emplace(item, ZA_MOVE(r)).first;
    }
    Relit& r = it->second;
    state.samples.resize(n);
    // geomodlights2: never under the map's minimum (the compiler's floor of its style-0 luxels, ericw's LightFace_Min),
    // nor raised over the compiled light where that was under it.
    int styles = 0;
    while (styles < MAXLIGHTMAPS && s->styles[styles] != 255)
    {
        styles++;
    }
    const glm::vec3 least  = glm::vec3{brushlight::minlightBytes()};
    const za::SizeT floors = any && s->styles[0] == 0 && styles > 0 ? n / static_cast<za::SizeT>(styles) : 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        const float base = static_cast<float>(r.base[i]);
        float       v    = base + (any ? delta[i] : 0.f);
        if (i < floors)
        {
            v = za::max(v, za::min(base, least[static_cast<int>(i % 3)]));
        }
        state.samples[i] = static_cast<za::U8>(za::clamp(v + 0.5f, 0.f, 255.f));
    }
    // skylight3: how far the light changes (lightmap units): its fade takes a step for every few of them, so a change
    // too small to see in steps is one upload, not nine (a hole's light changes hundreds of surfaces by a little)
    int most = 0;
    for (za::SizeT i = 0; i < n; i++)
    {
        most = za::max(most, za::abs(static_cast<int>(state.samples[i]) - static_cast<int>(s->samples[i])));
    }
    const bool same = most == 0;
    r.compiled      = !any;
    if (same && r.fade.empty())
    {
        if (r.compiled)
        {
            state.relit.erase(item);
        }
        return;
    }
    for (za::SizeT i = 0; i < n; i++)
    {
        s->samples[i] = state.samples[i];
    }
    const bool fading = !r.fade.empty();
    // (carvefast3: the brushes whose bake read this surface's light are baked again: brushes::frame)
    if (static_cast<za::SizeT>(item) >= state.changedAt.size())
    {
        state.changedAt.resize(static_cast<za::SizeT>(item) + 1, 0u);
    }
    state.changedAt[static_cast<za::SizeT>(item)] = ++state.changes;
    state.stats.changed++;
    ambient::gridRelit(item); // (modellight: the light probes round it gathered again, the models' light faded in too)
    state.stats.lastChangeAt    = realtime;
    state.stats.lastChangeFrame = host_framecount;
    const int texels            = R_WorldSurfaceLightmap(s, nullptr, nullptr, 0, r.rect);
    if (texels <= 0)
    {
        return;
    }
    r.fade.resize(2 * static_cast<za::SizeT>(texels));
    if (R_WorldSurfaceLightmap(s, r.fade.data(), r.target(), texels, r.rect) <= 0)
    {
        r.fade.clear();
        return;
    }
    state.fadesPending = true;
    const int unit     = za::max(static_cast<int>(vr_brush_bake_world_step_light.value), 1);
    const int left = fading ? za::max(r.steps - za::max(r.step, 0), 0) : 0; // (a fade under way: what was left of it)
    r.steps        = za::max(za::max((most + unit - 1) / unit, left), 1);
    r.start        = realtime;
    r.step         = 0; // (step 0 is what it shows already: not uploaded again)
}

// The fades a frame: each surface's rectangle at its step (from -> to, byte by byte), at most `cap` uploads.
void fades()
{
    // Thousands of surfaces can keep their changed samples long after the last visible transition.
    if (!state.fadesPending)
        return;
    const double    fade  = za::max(static_cast<double>(vr_brush_bake_world_fade.value), 0.0);
    const int       steps = za::max(static_cast<int>(vr_brush_bake_world_steps.value), 1);
    int             cap   = za::max(static_cast<int>(vr_brush_bake_world_uploads.value), 1);
    za::Vector<int> gone;
    int             fading = 0;
    QVR_PROFILE("relight: fades");
    R_LightPagesHold();
    for (auto& [item, r] : state.relit)
    {
        if (r.fade.empty())
        {
            continue;
        }
        fading++;
        const int    count = za::clamp(r.steps, 1, steps); // (skylight3: its own count of steps; one: at once)
        const double t     = fade > 0.0 && count > 1 ? za::clamp((realtime - r.start) / fade, 0.0, 1.0) : 1.0;
        const int    step  = static_cast<int>(t * count);
        if (step == r.step || cap <= 0)
        {
            continue;
        }
        cap--;
        r.step = step;
        state.stats.uploads++;
        if (step >= count)
        {
            R_WorldLightmapWrite(r.rect, r.target());
            r.fade.clear();
            r.fade.shrinkToFit();
            state.stats.doneAt    = realtime;
            state.stats.doneFrame = host_framecount;
            if (r.compiled)
            {
                gone.pushBack(item);
            }
            continue;
        }
        const unsigned a = static_cast<unsigned>(step * 256 / count);
        state.texels.resize(r.fade.size() / 2);
        brushlight::blendTexels(r.fade.data(), r.target(), state.texels.size(), a, state.texels.data());
        R_WorldLightmapWrite(r.rect, state.texels.data());
    }
    R_LightPagesRelease();
    for (const int item : gone)
    {
        state.relit.erase(item);
    }
    state.stats.fading = fading;
    state.fadesPending = fading != 0;
}

} // namespace

namespace
{

// The slices stopped and waited for: `how` stopFrame (the frame's own: the first slice's minimum luxels still done, so
// the relight moves on when no worker was free) or stopNow (anything else, a carve's: no minimum, a luxel left between
// its lights -- geomodperf4: a carve waited up to 12.7 ms on vrstart for the minimum run on the main thread).
// modellight: the light grid's probes gathered again on the pool (ambient::gridRelightFrame) read the samples too:
// stopped with these.
void stopSlices(int how)
{
    ambient::gridRelightStop();
    if (state.running.empty())
    {
        return;
    }
    const carveperf::Scope waiting{carveperf::Step::Wait};
    state.stop.storeRelaxed(how);
    for (jobs::Future<void>& f : state.running)
    {
        f.get();
    }
    state.running.clear();
    state.stop.storeRelaxed(0);
}

} // namespace

void sync()
{
    stopSlices(stopNow);
    if (state.gatherJob.valid())
    {
        state.gatherJob.wait(); // (it reads the world's surfaces and their index: taken by the next frame)
    }
}

bool trySync(za::I64 deadlineNs)
{
    if (!state.running.empty())
    {
        state.stop.storeRelaxed(stopNow); // (asked before the grid's are waited for: one bound for both)
    }
    const bool grid = ambient::gridRelightStopBy(deadlineNs);
    if (state.running.empty())
    {
        return grid;
    }
    const carveperf::Scope waiting{carveperf::Step::Wait};
    if (!jobs::doneBy(state.running, deadlineNs))
    {
        return false; // (the stop left asked: the slices end when their workers run; the next sync finds them done)
    }
    state.running.clear();
    state.stop.storeRelaxed(0);
    return grid;
}

namespace
{

void frameBody();

} // namespace

void frame()
{
    frameBody();
    // modellight: then the light grid's probes round the surfaces relit (their jobs wait while surfaces are queued or
    // being lit: the samples they read stay as they are)
    ambient::gridRelightFrame(!settled());
}

namespace
{

// The finished jobs handed over, in order (a surface asked for again meanwhile: its newer request wins).
void handOver()
{
    QVR_PROFILE("relight: hand-over");
    const za::Vector<float> empty;
    for (za::SizeT i = 0; i < state.batches.size();)
    {
        Batch& b = *state.batches[i];
        if (!b.finished)
        {
            i++;
            continue;
        }
        state.stats.poolMs += b.ms;
        state.stats.traces += b.traces;
        for (za::SizeT k = 0; k < b.faces.size(); k++)
        {
            za::U32&   want = state.want[static_cast<za::SizeT>(b.faces[k])];
            const bool live = want == b.serials[k];
            // skylight3: what its luxels saw of the holes' lights kept for its next relight (none lit there: none).
            // Also when the surface was asked for again meanwhile and this light of it is dropped: what the lines met
            // holds (a carve's frames ask for a surface two or three times: each traced them all from nothing).
            bool    sees  = false;
            za::U32 stamp = 0;
            for (const brushlight::SkySight::Light& l : b.sights[k].lights)
            {
                sees  = sees || l.used;
                stamp = l.used ? za::max(stamp, l.boxes) : stamp;
            }
            if (sees && !b.off)
            {
                bool       newer = true;
                const auto seen  = state.sight.find(b.faces[k]);
                for (int o = 0; !live && seen != state.sight.end() && o < brushlight::skyLightSlots; o++)
                {
                    newer = newer && !(seen->second.lights[o].used && seen->second.lights[o].boxes > stamp);
                }
                if (newer)
                {
                    state.sight[b.faces[k]] = ZA_MOVE(b.sights[k]);
                }
            }
            else if (live && !state.sight.empty())
            {
                state.sight.erase(b.faces[k]);
            }
            if (!live)
            {
                continue;
            }
            want = 0;
            state.stats.faces++;
            apply(b.faces[k], b.off ? empty : b.deltas[k]);
        }
        // The slices are joined. Keep the per-job buffers, but never carry a previous face's sight or
        // delta into a new request (including an unlit or missing surface).
        b.faces.clear();
        b.serials.clear();
        b.sights.clear();
        for (auto& delta : b.deltas)
            delta.clear();
        b.next = b.row = b.traces = 0;
        b.ms                      = 0.0;
        b.finished                = false;
        state.idle.pushBack(ZA_MOVE(state.batches[i]));
        state.batches.erase(state.batches.begin() + i);
    }
}

void frameBody()
{
    const double t0   = Sys_DoubleTime();
    double       mark = t0;
    const auto   part = [&](int k)
    {
        const double t             = Sys_DoubleTime();
        state.stats.partMsWorst[k] = za::max(state.stats.partMsWorst[k], (t - mark) * 1000.0);
        mark                       = t;
    };
    stopSlices(stopFrame);
    part(0);
    const qmodel_t* w = currentWorld();
    if (w != state.world)
    {
        dropAll();
        state.world = w;
    }
    if (!w || !w->lightdata || cls.state != ca_connected || mapresources::world() != w)
    {
        (void)cells::take(carveCells, state.taken);
        return;
    }
    const bool on     = vr_brush_bake_world.value != 0.f;
    carveCells.margin = za::max(static_cast<float>(vr_brush_bake_reach.value), 0.f);
    // carvefast6: a world that can be carved has its lights read (brushlight::prepare: the map's entities parsed) and
    // its light fixtures found (lightfixtures::prepare) in its first frame here, the map's start. They were made in
    // the first carve's frame: 2.1 ms of vrstart's worst carve frame (2.6-2.9 ms). The same lists either way.
    if (on && !state.warmed && geomod::enabled())
    {
        state.warmed = true;
        brushlight::prepare();
        lightfixtures::prepare();
    }
    // The last gathering taken, then what its jobs finished; while one is under way the changes since wait in the cells
    // and nothing is handed over (which requests are still live is known once it is taken).
    if (state.gatherJob.valid() && state.gatherJob.ready())
    {
        QVR_CARVE_PERF(Relight);
        QVR_PROFILE("relight: gather");
        takeGathered();
    }
    const bool gathering = state.gatherJob.valid();
    part(2);
    if (!gathering && state.relit.empty() && state.queue.empty() && state.batches.empty() &&
        geomod::boxList().empty() && !lightfixtures::busy())
    {
        (void)cells::take(carveCells, state.taken);
        state.wasOn = on;
        return; // (no carve: no cost)
    }
    if (!brushlight::worldSurfacesReady())
    {
        return; // (the surfaces' index made on the pool first: the changes wait in the cells)
    }
    const bool changed = !gathering && cells::take(carveCells, state.taken);
    const bool turned  = !gathering && on != state.wasOn;
    state.wasOn        = gathering ? state.wasOn : on;
    QVR_CARVE_PERF(Relight);
    if (!gathering)
    {
        handOver(); // (before this frame's changes: they ask for the surfaces they touch again)
    }
    part(4);
    // geomodlights: the lights whose fixtures the carve took (or gave back) switched, the surfaces in their reach
    // queued, the brushes there baked again now and once more when the world's light is done (their fill reads it)
    state.switched.clear();
    if (on && !gathering)
    {
        QVR_PROFILE("relight: lights");
        brushlight::prepare();
        (void)lightfixtures::update(state.switched);
        (void)skyholes::update(state.switched); // skylight: a roof holed: its soft light's slot among the switched
    }
    part(1);
    if (changed || turned || !state.switched.empty())
    {
        QVR_PROFILE("relight: gather");
        cells::Taken all, none;
        all.all = true;
        startGather(turned ? all : (changed ? state.taken : none), on, state.switched);
    }
    part(2);
    const auto rebake = [](const auto& light)
    {
        QVR_PROFILE("relight: rebake");
        const glm::vec3 lo{light.origin - light.reach}, hi{light.origin + light.reach};
        brushes::rebakeIn(lo, hi);
        state.rebakeAfter.pushBack(lo);
        state.rebakeAfter.pushBack(hi);
    };
    if (on && !state.switched.empty())
    {
        for (const lightfixtures::Off& old : skyholes::vacated())
        {
            rebake(old);
        }
    }
    for (const int j : state.switched)
    {
        brushlight::LightView l;
        if (brushlight::lightView(j, l))
        {
            rebake(l);
        }
    }
    part(3);
    fades();
    part(5);
    // The next jobs from the queue's back, then the workers' share of them on the pool (each worker takes the next job
    // when one ends, for vr_brush_bake_ms).
    const int workers = za::max(static_cast<int>(vr_brush_bake_workers.value), 1);
    const int most    = workers * za::max(static_cast<int>(vr_brush_bake_world_jobs.value), 1);
    const int per     = za::max(static_cast<int>(vr_brush_bake_world_faces.value), 1);
    while (static_cast<int>(state.batches.size()) < most && !state.queue.empty())
    {
        auto b = state.idle.empty() ? za::makeUnique<Batch>() : ZA_MOVE(state.idle.back());
        if (!state.idle.empty())
            state.idle.popBack();
        b->off           = !on;
        const auto limit = za::min(static_cast<za::SizeT>(per), state.queue.size());
        b->faces.reserve(limit);
        b->serials.reserve(limit);
        while (static_cast<int>(b->faces.size()) < per && !state.queue.empty())
        {
            const Queued q = state.queue.back();
            state.queue.popBack();
            if (state.want[static_cast<za::SizeT>(q.face)] == q.serial)
            {
                b->faces.pushBack(q.face);
                b->serials.pushBack(q.serial);
            }
        }
        if (b->faces.empty())
        {
            break;
        }
        if (b->deltas.size() < b->faces.size())
            b->deltas.resize(b->faces.size());
        b->sights.resize(b->faces.size());
        state.batches.pushBack(ZA_MOVE(b));
    }
    if (!state.batches.empty())
    {
        brushlight::prepare(); // (the map's lights read here: the slices read them)
        (void)brushlight::worldSurfaces();
        // (skylight3: the list made again -- a rollback: what the luxels saw of the holes' lights holds no more)
        if (geomod::boxList().size() < state.boxes.size())
        {
            state.sight.clear();
        }
        state.boxes     = geomod::boxList();
        state.pieces    = brushes::worldPieceSerial();
        const double ms = za::max(static_cast<double>(vr_brush_bake_ms.value), 0.1);
        state.nextBatch.storeRelaxed(0);
        for (int k = 0; k < workers; k++)
        {
            const bool first = k == 0;
            state.running.pushBack(jobs::async([ms, first] { work(ms, first); }));
        }
    }
    if (!state.rebakeAfter.empty() && settled())
    {
        for (za::SizeT i = 0; i + 1 < state.rebakeAfter.size(); i += 2)
        {
            brushes::rebakeIn(state.rebakeAfter[i], state.rebakeAfter[i + 1]);
        }
        state.rebakeAfter.clear();
    }
    part(6);
    state.stats.queued      = static_cast<int>(state.queue.size());
    state.stats.batches     = static_cast<int>(state.batches.size());
    state.stats.relit       = static_cast<int>(state.relit.size());
    state.stats.mainMsLast  = (Sys_DoubleTime() - t0) * 1000.0;
    state.stats.mainMsWorst = za::max(state.stats.mainMsWorst, state.stats.mainMsLast);
    state.stats.frames++;
    state.stats.overBudget += state.stats.mainMsLast > 0.5 ? 1 : 0;
}

} // namespace

const Stats& stats()
{
    return state.stats;
}

za::U32 changes()
{
    return state.changes;
}

za::U32 changedAt(int item)
{
    return item >= 0 && static_cast<za::SizeT>(item) < state.changedAt.size()
               ? state.changedAt[static_cast<za::SizeT>(item)]
               : 0u;
}

bool settled()
{
    return state.queue.empty() && state.batches.empty() && !state.gatherJob.valid();
}

void resetStats()
{
    state.stats = Stats{};
}

bool idle()
{
    if (!settled())
    {
        return false;
    }
    for (const auto& [item, r] : state.relit)
    {
        if (!r.fade.empty())
        {
            return false;
        }
    }
    return true;
}

int fadingRects(int* rects, int cap)
{
    int n = 0;
    for (const auto& [item, r] : state.relit)
    {
        if (r.fade.empty())
        {
            continue;
        }
        if (n < cap)
        {
            for (int k = 0; k < 4; k++)
            {
                rects[n * 4 + k] = r.rect[k];
            }
        }
        n++;
    }
    return n;
}

za::U64 hash()
{
    za::U64 h = 0;
    for (const auto& [item, r] : state.relit)
    {
        const msurface_t* s = surfaceOf(item);
        if (!s || !s->samples)
        {
            continue;
        }
        za::U64         f = 1469598103934665603ull ^ static_cast<za::U64>(item);
        const za::SizeT n = sampleBytes(*s);
        for (za::SizeT i = 0; i < n; i++)
        {
            f = (f ^ s->samples[i]) * 1099511628211ull;
        }
        h += f; // (the surfaces' order not counted)
    }
    return h;
}

bool probe(const glm::vec3& p, const glm::vec3& normal, glm::vec3& now, glm::vec3& compiled, glm::vec3& shown, int* style)
{
    const qmodel_t* w = currentWorld();
    if (!w)
    {
        return false;
    }
    const cells::Index& idx  = brushlight::worldSurfaces();
    int                 best = -1;
    cells::forEachIn(idx,
                     p - 2.f,
                     p + 2.f,
                     [&](za::U32 item)
    {
        const msurface_t* s = surfaceOf(static_cast<int>(item));
        if (best >= 0 || !s || !s->samples || !s->texinfo || (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)))
        {
            return;
        }
        const float     side = (s->flags & SURF_PLANEBACK) ? -1.f : 1.f;
        const glm::vec3 n    = glm::vec3{s->plane->normal[0], s->plane->normal[1], s->plane->normal[2]} * side;
        if (glm::dot(n, normal) > 0.99f && brushlight::surfaceHolds(w, s, glm::dvec3{p}, 1.0))
        {
            best = static_cast<int>(item);
        }
    });
    const msurface_t* s = surfaceOf(best);
    if (!s)
    {
        return false;
    }
    const int    smax = (s->extents[0] >> 4) + 1, tmax = (s->extents[1] >> 4) + 1;
    const float* v[2] = {s->texinfo->vecs[0], s->texinfo->vecs[1]};
    int          c[2];
    for (int a = 0; a < 2; a++)
    {
        const float t = p.x * v[a][0] + p.y * v[a][1] + p.z * v[a][2] + v[a][3] - static_cast<float>(s->texturemins[a]);
        c[a]          = za::clamp(static_cast<int>(t / 16.f + 0.5f), 0, (a ? tmax : smax) - 1);
    }
    if (style)
    {
        *style = s->styles[0];
    }
    const za::SizeT at = static_cast<za::SizeT>((c[1] * smax + c[0]) * 3);
    now                = glm::vec3{s->samples[at], s->samples[at + 1], s->samples[at + 2]};
    const auto it      = state.relit.find(best);
    compiled = it == state.relit.end() ? now
                                       : glm::vec3{it->second.base[at], it->second.base[at + 1], it->second.base[at + 2]};
    int rect[4]{};
    shown = glm::vec3{-1.f};
    if (R_WorldSurfaceLightmap(const_cast<msurface_t*>(s), nullptr, nullptr, 0, rect) > 0)
    {
        // (the rectangle's row: one style's texels as RGB; 2 styles side by side; 3-4 a channel's bytes a texel)
        const int            nsty = styleCount(*s);
        za::Vector<unsigned> row(static_cast<za::SizeT>(rect[2] * rect[3]));
        if (R_WorldLightmapRead(rect, row.data()))
        {
            const unsigned* r = row.data() + c[1] * rect[2];
            if (nsty <= 2)
            {
                const unsigned t = r[c[0]];
                shown            = glm::vec3{t & 255u, (t >> 8) & 255u, (t >> 16) & 255u};
            }
            else
            {
                shown = glm::vec3{r[c[0]] & 255u, r[c[0] + smax] & 255u, r[c[0] + smax * 2] & 255u};
            }
        }
    }
    return true;
}

namespace
{

void info_f()
{
    if (Cmd_Argc() == 2 && !strcmp(Cmd_Argv(1), "reset")) // (the counts and the worst times from now on)
    {
        resetStats();
        Con_Printf("world relight: counts reset\n");
        return;
    }
    const Stats& s = state.stats;
    Con_Printf("world relight: %d worker shares begun on the pool, %d at the next frame's stop (no worker free before)\n",
               state.early.loadRelaxed(),
               state.late.loadRelaxed());
    Con_Printf("world relight: index %s, %d cells dirty%s, %d boxes\n",
               brushlight::worldSurfacesReady() ? "ready" : "not ready",
               static_cast<int>(carveCells.dirty.size()),
               carveCells.all ? " (all)" : "",
               static_cast<int>(geomod::boxList().size() / 2));
    Con_Printf("world relight: %s; %d queued, %d jobs, %d fading, %d surfaces changed from compiled\n",
               vr_brush_bake_world.value != 0.f ? "on" : "off",
               s.queued,
               s.batches,
               s.fading,
               s.relit);
    Con_Printf(
        "world relight: %d surfaces done (%d changed), %d traces, pool %.1f ms, %d uploads; main thread %.3f ms "
        "last, %.3f worst; hash %016llx\n",
        s.faces,
        s.changed,
        s.traces,
        s.poolMs,
        s.uploads,
        s.mainMsLast,
        s.mainMsWorst,
        static_cast<unsigned long long>(hash()));
    Con_Printf(
        "world relight: main thread's parts at their worst: stop %.2f, lights %.2f, gather %.2f, rebakes %.2f, "
        "hand-over %.2f, fades %.2f, starts %.2f ms\n",
        s.partMsWorst[0],
        s.partMsWorst[1],
        s.partMsWorst[2],
        s.partMsWorst[3],
        s.partMsWorst[4],
        s.partMsWorst[5],
        s.partMsWorst[6]);
    const ambient::GridRelightStats& g = ambient::gridRelightStats();
    Con_Printf(
        "world relight: models' light probes gathered again: %d rounds, %d probes (%d changed), %d fading, pool "
        "%.1f ms, main thread %.3f ms worst%s\n",
        g.rounds,
        g.probes,
        g.changed,
        g.fading,
        g.poolMs,
        g.mainMsWorst,
        ambient::gridRelightIdle() ? "" : " (working)");
    if (Cmd_Argc() >= 7) // (geomoddraw: vr_brush_bake_world_info x y z nx ny nz -- the world face's light there)
    {
        const glm::vec3 p{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
        const glm::vec3 n{Q_atof(Cmd_Argv(4)), Q_atof(Cmd_Argv(5)), Q_atof(Cmd_Argv(6))};
        glm::vec3       now{0.f}, compiled{0.f}, shown{0.f};
        const bool      ok = probe(p, n, now, compiled, shown);
        Con_Printf("world relight probe %.0f %.0f %.0f: %s; now %.0f %.0f %.0f, compiled %.0f %.0f %.0f, shown %.0f %.0f %.0f\n",
                   p.x,
                   p.y,
                   p.z,
                   ok ? "a world face" : "no world face",
                   now.x,
                   now.y,
                   now.z,
                   compiled.x,
                   compiled.y,
                   compiled.z,
                   shown.x,
                   shown.y,
                   shown.z);
        // (modellight: what a model standing 24 units out from it is lit by, the light grid's probes)
        glm::vec3 model{-1.f};
        if (!ambient::gridOn() || !ambient::gridLightAt(p + n * 24.f, model))
        {
            model = glm::vec3{-1.f};
        }
        Con_Printf("world relight model light %.0f %.0f %.0f: %.1f %.1f %.1f\n", p.x, p.y, p.z, model.x, model.y, model.z);
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_brush_bake_world_info", info_f);
}

} // namespace qvr::worldrelight

extern "C" int VR_WorldRelightFading(int* rects, int cap)
{
    return qvr::worldrelight::fadingRects(rects, cap);
}
