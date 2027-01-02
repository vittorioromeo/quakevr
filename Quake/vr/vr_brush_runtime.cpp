// Runtime brushes shared by the authoritative simulation and replicated
// world. Only geometry, spatial indexes, slot ownership and edit replay live
// here. Entity lifetime and game rules are in vr_brushes.cpp.
#include "vr_brush_runtime.hpp"
#include "vr_map_authority.h"
#include "vr_map_resources.hpp"
#include "vr_brush_view.hpp"
#include "vr_brush_draw.h"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "Zancle/String/StringView.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "vr_alloccount.h"
#include "vr_box3d_ahead.hpp"
#include "vr_brushes.hpp"
#include "vr_brush_materials.hpp"
#include "vr_brush_query_internal.hpp"
#include "vr_geom.hpp"
#include "vr_worldcells.hpp"

#include "vr_local_sink.hpp"
#include "vr_carveperf.hpp"
#include "vr_carve_budget.hpp"
#include "vr_jobs.hpp" // (geomodperf2: the light laid out on the pool)
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "vr_ledges.hpp"
#include "vr_lightfixtures.hpp"
#include "vr_mem.hpp"
#include "vr_geomod.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "vr_api_render.h"

#include <stdio.h>
#include <stdlib.h>

namespace qvr::brushview
{
namespace
{
seat::LocalSink<Uploads> uploads;
}
void attach(const Uploads& view)
{
    uploads.attach(view);
}
const Uploads* current()
{
    return uploads.get();
}
} // namespace qvr::brushview
namespace qvr::brushes
{
using brushview::uploads;
bool trySyncLighting()
{
    const auto* view = uploads.get();
    return !view || view->trySync();
}
void syncLighting()
{
    if (const auto* view = uploads.get())
        view->sync();
}

using namespace detail;

namespace
{

// ---------------------------------------------------------------------------------------------------------------------
// The brushes of the map.

// carvefast4: a group's model as a swap's commit will leave it, merged ahead on the job pool (mergeBody): its cell,
// the parts foreseen in their order (the group's members less the swap's removes, then its made pieces: remakeGroup
// takes the model only if its parts are exactly these), the model less its surfaces, and what mergeSurfaces needs.
struct GroupAhead
{
    glm::ivec3               cell{0};
    za::Vector<const Built*> parts;
    za::UniquePtr<Built>     built;
    MergeLinks               links;
};

// Staging, slot ownership and edit replay. Committed pieces live in the shared index.
struct Registry
{
    seat::LocalSink<Authority> authority;
    Journal*                   journal      = nullptr;
    za::U32                    slotsEmptied = 1;
    int                        occupied{0};
    za::Vector<za::U8>         slotUsed;    // geomodquest: the slots taken (by index)
    za::Vector<int>            slotFreedAt; // ... the host frame each was let go in (taken again frames later)
    // The swaps' brushes prepared (Swap, by key), and the keys and staged revisions given out (a staged brush's
    // revision is its own count's: editSerial unchanged until it is made).
    za::Vector<za::U32> stagedKeys; // (staged's)
    za::U32             nextStagedKey{0};
    za::U32             stagedRevisions{0x80000000u};
    // geomodcap2: the groups (by index), the runs of their commands let go, the pieces' models no brush has now (taken
    // again: never freed while a map lasts, a pointer to one kept somewhere stays good), a batch's depth (the groups
    // made again at its end, not at each change), and the brush names (`*qvrbrush/`, `*qvrgroup/`) precached
    za::Vector<za::UniquePtr<qmodel_t>> spareModels;
    int                                 batch{0};
    int                                 gameEdits{0}; // the GameEdits alive
    // geomoddraw: the boxes rebakeNear was given in a batch, as one (flushRebake at its end: each brush near a crater
    // marked once, not once a piece made or removed: a dense crater's hundreds walked for each)
    glm::vec3 rebakeLo{1.f}, rebakeHi{0.f};
    glm::vec3 movedLo{1.f}, movedHi{0.f}; // ... and the places its pieces left and took, told of as one
    bool      rebakeHeld{false};          // carvefast: ... and a crater's batches' as one, at its end (holdRebakes)
    bool      replica = false;
    bool      byEdictStale{true};
    bool      aheadChecking{false};
    // geomodperf4: each edict's brush id (ofEntity, run on every edict freed), made again from the entries when stale
    // (an entry given an edict marks it; a name the entry no longer holds is found stale at the lookup)
    za::Vector<int> byEdict;
    // carvefast4: the swaps whose groups are being merged on the pool (waited for before any Built is freed:
    // aheadWait), the one being committed (remakeGroup takes its models), the counts, and a test's check
    za::Vector<GroupsAhead*> aheadRunning;
    GroupsAhead*             aheadReady{nullptr};
    AheadStats               aheadStats;
};
mem::Cache<Registry> registry{"brush runtime", mem::Never};

[[nodiscard]] const Authority* authority()
{
    return VR_HostsWorld() ? registry.authority.get() : nullptr;
}

} // namespace

namespace detail
{
struct GroupsAhead
{
    za::Vector<GroupAhead> items;
    jobs::Future<void>     job;
};
} // namespace detail

namespace
{

// carvefast4: the pool's merges of groups ahead waited for (they read the brushes' models: before one is freed or made
// again, as brushlight::sync for the bake). Nothing running: nothing.
void aheadWait()
{
    for (GroupsAhead* a : registry.aheadRunning)
    {
        if (a->job.valid())
        {
            a->job.wait();
        }
    }
    registry.aheadRunning.clear();
}

// geomodcap: the budget a PC's or a Quest's brushes get (vr_brush_budget_mb 0), megabytes; the ids kept back from the
// models' lists (the precache's, the known models') for the models a map precaches later.
constexpr double budgetMbQuest = 96.0;
#ifdef __ANDROID__
constexpr double budgetMbDefault = budgetMbQuest;
#else
constexpr double budgetMbDefault = 256.0;
#endif

// Use the original unlit budget for a headless server. A local renderer also
// accounts for its directional map and available texture rows.
int maxSlots()
{
    const auto* view = uploads.get();
    return view ? view->slots.limit() : slotBudget(false);
}

[[nodiscard]] bool drawing()
{
    return uploads.get() && uploads.get()->drawingMap();
}

// geomodquest: a free slot taken, -1: none (geomodcap: the reserve grown first when it has none). The lowest let go at
// least slotRest host frames ago (the frames in flight may still draw from it: its writes are unsynchronized,
// r_brush_runtime.c), else the lowest. Before the reserve is made for this map (a saved game's brushes made before the
// client's load) or with none drawn here, any up to maxSlots (the map's load makes as many as were taken).

[[nodiscard]] int takeSlot(int preferred = -1)
{
    const auto* view = uploads.get();
    const int   room = view ? view->slots.available() : -1;
    const int   cap  = room >= 0 ? room : maxSlots();
    if (static_cast<int>(registry.slotUsed.size()) < cap)
    {
        registry.slotUsed.resize(static_cast<za::SizeT>(cap), 0);
        registry.slotFreedAt.resize(static_cast<za::SizeT>(cap), -slotRest);
    }
    if (preferred >= 0 && preferred < cap)
    {
        const auto k = static_cast<za::SizeT>(preferred);
        if (!registry.slotUsed[k] && host_framecount - registry.slotFreedAt[k] >= slotRest)
        {
            ++registry.occupied;
            registry.slotUsed[k] = 1;
            return preferred;
        }
    }
    int resting = -1;
    for (int i = 0; i < cap; i++)
    {
        const za::SizeT k = static_cast<za::SizeT>(i);
        if (registry.slotUsed[k])
        {
            continue;
        }
        if (host_framecount - registry.slotFreedAt[k] < slotRest)
        {
            resting = resting < 0 ? i : resting;
            continue;
        }
        ++registry.occupied;
        registry.slotUsed[k] = 1;
        return i;
    }
    if (resting >= 0)
    {
        ++registry.occupied;
        registry.slotUsed[static_cast<za::SizeT>(resting)] = 1;
    }
    else if (view && room >= 0 && view->slots.grow())
    {
        return takeSlot();
    }
    return resting;
}

void freeSlot(int slot)
{
    if (slot >= 0 && slot < static_cast<int>(registry.slotUsed.size()))
    {
        registry.occupied -= registry.slotUsed[static_cast<za::SizeT>(slot)];
        registry.slotUsed[static_cast<za::SizeT>(slot)]    = 0;
        registry.slotFreedAt[static_cast<za::SizeT>(slot)] = host_framecount;
    }
}

} // namespace

// How many brushes the map may have at once (geomodcap): as many as the budget's slots (the reserve grows to them).
// geomodcap2: a world piece takes no model name (its group's model draws it); the others' names are counted as they
// are precached (placeEntity: the models' lists' room).
int capacity()
{
    return maxSlots();
}

int smallestCapacity()
{
    return static_cast<int>(budgetMbQuest * 1048576.0 / static_cast<double>(slotBytes(true)));
}

int takeRenderSlot()
{
    return takeSlot();
}

void freeRenderSlot(int slot)
{
    freeSlot(slot);
}

za::U32 slotEpoch()
{
    return registry.slotsEmptied;
}

namespace
{

// What else keeps things of a model learns that it changed: the ledges (climbing), the held weapons' triangles, the
// decals on its old faces (only those: the world's beside it stay).
void forgetModel(qmodel_t* mod, int id = 0, const glm::vec3& oldLo = glm::vec3{1.f}, const glm::vec3& oldHi = glm::vec3{0.f})
{
    ledges::forget(mod);
    const auto* view = uploads.get();
    if (!view)
        return;
    view->surfaces.forget(mod);
    if (oldLo.x <= oldHi.x)
    {
        view->surfaces.removeMarks(id, oldLo - glm::vec3{2.f}, oldHi + glm::vec3{2.f});
    }
}

} // namespace

// geomodcap2: a brush its cell's group draws and collides (a carve's world pieces: not an entity's, not a tool's).
bool detail::groupable(const Brush& b)
{
    return b.group == geomod::worldGroup || b.group == geomod::bedrockGroup || b.group == geomod::coreGroup;
}

namespace
{
// worldcells: brush `id`'s place in the cells' index (vr_worldcells.hpp) made its built shape's now (none: empty or
// gone), padded a unit (a point on a face still finds it), and the cells it left and took changed. The registry's
// entries only (a staged one is not a brush yet).
void placeInCells(const int id, const Built* built)
{
    const auto moved = [](const glm::vec3& lo, const glm::vec3& hi)
    {
        if (registry.batch == 0)
        {
            cells::changed(lo, hi, cells::KindBrush);
            return;
        }
        const bool any   = registry.movedLo.x <= registry.movedHi.x;
        registry.movedLo = any ? glm::min(registry.movedLo, lo) : lo;
        registry.movedHi = any ? glm::max(registry.movedHi, hi) : hi;
    };
    cells::DynIndex& d = cells::brushIndex();
    const za::SizeT  k = static_cast<za::SizeT>(id);
    if (k < d.lo.size() && d.lo[k].x <= d.hi[k].x && d.world == cells::grid().world)
    {
        moved(d.lo[k], d.hi[k]);
    }
    if (built && !built->surfaces.empty())
    {
        const glm::vec3 lo = built->origin + built->mins - 1.f, hi = built->origin + built->maxs + 1.f;
        cells::place(d, id, lo, hi);
        moved(lo, hi);
    }
    else
    {
        cells::place(d, id, glm::vec3{1.f}, glm::vec3{0.f});
    }
}

// The brushes near the box lo..hi (where `e` was or is) baked again: its shadows on them (lo.x > hi.x: none).
void rebakeNear(const Entry* e, const glm::vec3& lo, const glm::vec3& hi)
{
    if (lo.x > hi.x)
    {
        return;
    }
    if (registry.batch > 0 || registry.rebakeHeld) // (geomoddraw: the batch's boxes as one, at its end)
    {
        const bool any    = registry.rebakeLo.x <= registry.rebakeHi.x;
        registry.rebakeLo = any ? glm::min(registry.rebakeLo, lo) : lo;
        registry.rebakeHi = any ? glm::max(registry.rebakeHi, hi) : hi;
        return;
    }
    const glm::vec3 reach{vr_brush_bake_reach.value};
    // (worldcells: the brushes in the cells within reach, not every brush)
    cells::forEachIn(cells::brushIndex(),
                     lo - reach,
                     hi + reach,
                     [&](int id)
    {
        Entry* other = id <= static_cast<int>(liveBrushes.entries.size())
                           ? liveBrushes.entries[static_cast<za::SizeT>(id - 1)].get()
                           : nullptr;
        if (other && other != e && other->built && !other->built->surfaces.empty())
        {
            const glm::vec3 olo = other->built->origin + other->built->mins, ohi = other->built->origin + other->built->maxs;
            if (glm::all(glm::lessThan(olo, hi + reach)) && glm::all(glm::greaterThan(ohi, lo - reach)))
            {
                other->requestRebake();
            }
        }
    });
}

// The model of `e` made again from its brush (or empty), in place. `texturesOnly`: only its faces' textures changed
// (Paint, vr_brush_texture): its revision kept and nothing else told (Box3D's hulls, the ledges, the held weapons'
// triangles, the marks on it all stay as they are).

} // namespace
void detail::attachAuthority(const Authority& callbacks)
{
    registry.authority.attach(callbacks);
}

void detail::rebuild(Entry& e, bool empty, bool texturesOnly, Prebuilt* pre)
{
    syncLighting(); // (the bake on the pool reads the brushes' models: stopped first)
    aheadWait();    // (carvefast4: ... and a swap's groups being merged there)
    glm::vec3 oldLo{1.f}, oldHi{0.f};
    if (e.built && !e.built->surfaces.empty())
    {
        oldLo = e.built->origin + e.built->mins;
        oldHi = e.built->origin + e.built->maxs;
    }
    e.retired = ZA_MOVE(e.built);
    if (pre && pre->built)
    {
        e.built    = za::UniquePtr<Built>{pre->built};
        pre->built = nullptr;
    }
    else if (!empty) // Removal already uses the empty model and clears the upload slot for a null build.
    {
        e.built = za::makeUnique<Built>();
        build(&e.brush, *e.built, groupable(e.brush));
    }
    if (!texturesOnly)
    {
        e.revision = ++liveBrushes.revisions;
        liveBrushes.worldRevisions += geomod::isWorldPiece(e.brush.group) ? 1u : 0u;
        if (e.brush.id > 0 && e.brush.id <= static_cast<int>(liveBrushes.entries.size()) &&
            liveBrushes.entries[static_cast<za::SizeT>(e.brush.id - 1)].get() == &e)
        {
            placeInCells(e.brush.id, e.built.get());
        }
    }
    if (e.model)
    {
        apply(e.model, e.built.get(), e.brush.id, MOD_BRUSH_RUNTIME, e.brush.id);
        if (!texturesOnly)
        {
            forgetModel(e.model, e.brush.id, oldLo, oldHi);
        }
    }
    if (!texturesOnly)
    {
        // Its light laid out again at its upload; the brushes near where it was and is baked again (its shadows on them).
        e.lightReady = false;
        e.baked      = false;
        e.lightSerial++;
        if (const auto* view = uploads.get())
            view->cancel(e.brush.id);
        glm::vec3 lo = oldLo, hi = oldHi;
        if (e.built && !e.built->surfaces.empty())
        {
            const glm::vec3 nlo = e.built->origin + e.built->mins, nhi = e.built->origin + e.built->maxs;
            lo = lo.x <= hi.x ? glm::min(lo, nlo) : nlo;
            hi = oldLo.x <= oldHi.x ? glm::max(hi, nhi) : nhi;
        }
        rebakeNear(&e, lo, hi);
    }
    e.requestUpload();
    e.uploaded = 0; // (apply drew it from nothing: its slot written before it is drawn again)
}

namespace
{
// ---------------------------------------------------------------------------------------------------------------------
// geomodcap2: the groups (Group).

// A piece's own model (a spare one, else a new one), named as its brush's (isRuntime, revision, clipBox find it).
void ownModel(Entry& e)
{
    if (!e.own)
    {
        if (!registry.spareModels.empty())
        {
            e.own = ZA_MOVE(registry.spareModels.back());
            registry.spareModels.popBack();
            forgetModel(e.own.get());
        }
        else
        {
            e.own = za::makeUnique<qmodel_t>();
        }
        q_snprintf(e.own->name, sizeof(e.own->name), "%s%d", modelPrefix, e.brush.id);
        e.model = nullptr;
    }
    if (e.model != e.own.get())
    {
        e.model = e.own.get();
        apply(e.model, e.built.get(), e.brush.id, MOD_BRUSH_RUNTIME, e.brush.id);
    }
}

// A piece's own model let go (kept for the next piece: a pointer to it somewhere stays good).
void spareModel(Entry& e)
{
    if (e.own)
    {
        apply(e.own.get(), nullptr, 0, MOD_BRUSH_RUNTIME, 0);
        registry.spareModels.pushBack(ZA_MOVE(e.own));
    }
    e.model = nullptr;
}

void markGroup(int k, bool hull)
{
    if (Group* g = groupAt(k))
    {
        g->hullDirty = g->hullDirty || hull;
        g->cmdDirty  = true;
    }
}

void leaveGroup(Entry& e)
{
    if (Group* g = groupAt(e.group))
    {
        for (za::SizeT i = 0; i < g->members.size(); i++)
        {
            if (g->members[i] == e.brush.id)
            {
                for (za::SizeT j = i; j + 1 < g->members.size(); j++)
                {
                    g->members[j] = g->members[j + 1];
                }
                g->members.popBack();
                break;
            }
        }
        markGroup(e.group, !e.hidden); // (a hidden piece was in no model: only its commands' list)
    }
    e.group = -1;
}

[[nodiscard]] glm::ivec3 cellOf(const Built& b)
{
    return glm::ivec3{glm::floor((b.origin + (b.mins + b.maxs) * 0.5f) / groupCell)};
}

// The piece into its cell's group (made if it has none); a remote client's replica makes them as the host does
// (no entity: vr_geomod_net.cpp draws their models).
void joinGroup(Entry& e)
{
    const glm::ivec3 cell = e.built && !e.built->surfaces.empty() ? cellOf(*e.built) : glm::ivec3{0};
    if (Group* g = groupAt(e.group); g && g->cell == cell)
    {
        markGroup(e.group, !e.hidden);
        return;
    }
    leaveGroup(e);
    int k = -1, spare = -1;
    for (za::SizeT i = 0; i < liveBrushes.groups.size() && k < 0; i++)
    {
        const Group* g = liveBrushes.groups[i].get();
        if (!g)
        {
            spare = spare < 0 ? static_cast<int>(i) : spare;
        }
        else if (g->cell == cell)
        {
            k = static_cast<int>(i);
        }
    }
    if (k < 0)
    {
        k = spare >= 0 ? spare : static_cast<int>(liveBrushes.groups.size());
        if (k == static_cast<int>(liveBrushes.groups.size()))
        {
            liveBrushes.groups.pushBack(nullptr);
        }
        liveBrushes.groups[static_cast<za::SizeT>(k)]       = za::makeUnique<Group>();
        liveBrushes.groups[static_cast<za::SizeT>(k)]->cell = cell;
    }
    liveBrushes.groups[static_cast<za::SizeT>(k)]->members.pushBack(e.brush.id);
    e.group = k;
    markGroup(k, !e.hidden || !liveBrushes.groups[static_cast<za::SizeT>(k)]->model); // (a new group: its model made)
}

// A remote client's group: its model alone (`*qvrgroup/<k + 1>`, a known model: no server, no entity; the replica
// draws it).
void placeGroupModel(Group& g, int k)
{
    if (!g.model)
    {
        char name[MAX_QPATH];
        q_snprintf(name, sizeof(name), "%s%d", groupPrefix, k + 1);
        g.model = Mod_ForName(name, false);
        if (!g.model)
        {
            return;
        }
    }
    apply(g.model, g.built.get(), 0x7000 + k, MOD_BRUSH_RUNTIME_GROUP, k);
    if (auto* view = uploads.get())
        view->slots.bind(g);
}

// geomoddraw: node `n` of the group's parts tree over partOrder[first, first + count): its box, then split at the
// median of the parts' centres along the widest spread of them, down to a few parts a leaf.
void buildPartNode(Group& g, za::Vector<glm::vec3>& L, za::Vector<glm::vec3>& H, int n, int first, int count)
{
    constexpr int leafParts = 4;
    glm::vec3     blo{1e30f}, bhi{-1e30f}, clo{1e30f}, chi{-1e30f};
    for (int i = first; i < first + count; i++)
    {
        const za::SizeT j = static_cast<za::SizeT>(i);
        blo               = glm::min(blo, L[j]);
        bhi               = glm::max(bhi, H[j]);
        clo               = glm::min(clo, (L[j] + H[j]) * 0.5f);
        chi               = glm::max(chi, (L[j] + H[j]) * 0.5f);
    }
    g.partNodes[static_cast<za::SizeT>(n)].lo    = blo;
    g.partNodes[static_cast<za::SizeT>(n)].hi    = bhi;
    g.partNodes[static_cast<za::SizeT>(n)].first = first;
    g.partNodes[static_cast<za::SizeT>(n)].count = count;
    const glm::vec3 spread                       = chi - clo;
    const int       axis = spread.x >= spread.y && spread.x >= spread.z ? 0 : spread.y >= spread.z ? 1 : 2;
    if (count <= leafParts || spread[axis] < 1.f)
    {
        return;
    }
    // (partition by centre about the middle of their spread: a few dozen a level, a handful of levels)
    const float mid = (clo[axis] + chi[axis]) * 0.5f;
    int         a = first, b = first + count - 1;
    while (a <= b)
    {
        const za::SizeT ja = static_cast<za::SizeT>(a);
        if ((L[ja][axis] + H[ja][axis]) * 0.5f < mid)
        {
            a++;
            continue;
        }
        const za::SizeT jb = static_cast<za::SizeT>(b);
        za::genericSwap(L[ja], L[jb]);
        za::genericSwap(H[ja], H[jb]);
        za::genericSwap(g.partOrder[ja], g.partOrder[jb]);
        b--;
    }
    const int left = a - first;
    if (left == 0 || left == count)
    {
        return;
    }
    const int c0 = static_cast<int>(g.partNodes.size());
    g.partNodes.pushBack(Group::PartNode{});
    g.partNodes.pushBack(Group::PartNode{});
    g.partNodes[static_cast<za::SizeT>(n)].child[0] = c0;
    g.partNodes[static_cast<za::SizeT>(n)].child[1] = c0 + 1;
    buildPartNode(g, L, H, c0, first, left);
    buildPartNode(g, L, H, c0 + 1, first + left, count - left);
}

void buildPartTree(Group& g)
{
    g.partNodes.clear();
    g.partOrder.clear();
    za::Vector<glm::vec3> lo, hi;
    for (const int id : g.parts)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->built->clipnodes[1].empty())
        {
            g.partOrder.pushBack(id);
            lo.pushBack(e->built->origin + e->built->mins);
            hi.pushBack(e->built->origin + e->built->maxs);
        }
    }
    if (g.partOrder.empty())
    {
        return;
    }
    g.partNodes.pushBack(Group::PartNode{});
    buildPartNode(g, lo, hi, 0, 0, static_cast<int>(g.partOrder.size()));
}

// carvefast4: whether two models are the same (a merge ahead against the plain one: the check's).
[[nodiscard]] bool sameBuilt(const Built& a, const Built& b)
{
    const auto same = [](const auto& x, const auto& y)
    { return x.size() == y.size() && (x.empty() || !ZA_MEMCMP(x.data(), y.data(), x.size() * sizeof(x[0]))); };
    if (!same(a.planes, b.planes) || !same(a.clipnodes[0], b.clipnodes[0]) || !same(a.clipnodes[1], b.clipnodes[1]) ||
        !same(a.clipnodes[2], b.clipnodes[2]) || !same(a.vertexes, b.vertexes) || !same(a.edges, b.edges) ||
        !same(a.surfedges, b.surfedges) || !same(a.surfaceFace, b.surfaceFace) || !same(a.textures, b.textures) ||
        !same(a.partTextures, b.partTextures) || !same(a.used, b.used) || a.texinfo.size() != b.texinfo.size() ||
        a.surfaces.size() != b.surfaces.size() || a.nodes.size() != b.nodes.size() || a.mins != b.mins ||
        a.maxs != b.maxs || a.origin != b.origin || a.worldSpace != b.worldSpace)
    {
        return false;
    }
    for (za::SizeT i = 0; i < a.texinfo.size(); i++)
    {
        const mtexinfo_t &x = a.texinfo[i], &y = b.texinfo[i];
        if (ZA_MEMCMP(x.vecs, y.vecs, sizeof(x.vecs)) || x.texnum != y.texnum || x.flags != y.flags)
        {
            return false;
        }
    }
    for (za::SizeT i = 0; i < a.surfaces.size(); i++)
    {
        msurface_t x = a.surfaces[i], y = b.surfaces[i];
        if (x.plane - a.planes.data() != y.plane - b.planes.data() ||
            x.texinfo - a.texinfo.data() != y.texinfo - b.texinfo.data())
        {
            return false;
        }
        x.plane = y.plane = nullptr;
        x.texinfo = y.texinfo = nullptr;
        if (ZA_MEMCMP(&x, &y, sizeof(x)))
        {
            return false;
        }
    }
    for (int i = 0; i < 2; i++)
    {
        if (a.leafs[i].contents != b.leafs[i].contents ||
            ZA_MEMCMP(a.leafs[i].minmaxs, b.leafs[i].minmaxs, sizeof(a.leafs[i].minmaxs)))
        {
            return false;
        }
    }
    return true;
}

// carvefast4: the model of the group of `cell` made ahead by the swap being committed, if its parts were foreseen
// (the same models in the same order: merge's input); its surfaces set now. Null: none (merged the plain way).
[[nodiscard]] za::UniquePtr<Built> aheadTake(const glm::ivec3& cell, const za::Vector<const Built*>& parts)
{
    if (!registry.aheadReady)
    {
        return nullptr;
    }
    for (GroupAhead& it : registry.aheadReady->items)
    {
        if (it.cell != cell || !it.built)
        {
            continue;
        }
        bool same = it.parts.size() == parts.size();
        for (za::SizeT i = 0; same && i < parts.size(); i++)
        {
            same = it.parts[i] == parts[i];
        }
        if (!same)
        {
            break;
        }
        mergeSurfaces(parts, *it.built, it.links);
        ++registry.aheadStats.used;
        if (registry.aheadChecking)
        {
            Built plain;
            merge(parts, plain);
            ++registry.aheadStats.checked;
            registry.aheadStats.differed += sameBuilt(*it.built, plain) ? 0 : 1;
        }
        return ZA_MOVE(it.built);
    }
    ++registry.aheadStats.missed;
    return nullptr;
}

// Group `k`'s model made again from its shown members (none left: the group, its entity and its run let go).
void remakeGroup(int k)
{
    Group& g    = *liveBrushes.groups[static_cast<za::SizeT>(k)];
    g.hullDirty = false;
    if (g.members.empty())
    {
        if (const auto* server = authority(); server && g.edict > 0)
        {
            const int num = g.edict;
            g.edict       = 0; // edictFreed must no longer find this group
            server->freeEntity(num);
        }
        if (auto* view = uploads.get())
            view->slots.retire(g);
        if (g.model)
        {
            apply(g.model, nullptr, 0, MOD_BRUSH_RUNTIME_GROUP, -1);
            forgetModel(g.model);
        }
        liveBrushes.groups[static_cast<za::SizeT>(k)].reset();
        return;
    }
    za::Vector<const Built*> parts;
    g.parts.clear();
    for (const int id : g.members)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->hidden && !e->built->surfaces.empty())
        {
            parts.pushBack(e->built.get());
            g.parts.pushBack(id);
        }
    }
    buildPartTree(g);
    za::UniquePtr<Built> built = aheadTake(g.cell, parts); // (carvefast4: the swap's, merged on the pool)
    if (!built)
    {
        built = za::makeUnique<Built>();
        merge(parts, *built);
    }
    g.retired  = ZA_MOVE(g.built);
    g.built    = ZA_MOVE(built);
    g.revision = ++liveBrushes.revisions;
    liveBrushes.worldRevisions++;
    if (const auto* server = authority())
    {
        server->placeGroup(g, k);
    }
    else
    {
        placeGroupModel(g, k);
    }
    if (g.model)
    {
        forgetModel(g.model);
    }
    g.cmdDirty = true;
}

// Finish changed hulls at the end of the batch, before the view uses them.
bool syncGroups()
{
    if (registry.batch > 0)
    {
        return false;
    }
    for (za::SizeT k = 0; k < liveBrushes.groups.size(); k++)
    {
        if (liveBrushes.groups[k] && liveBrushes.groups[k]->hullDirty)
        {
            remakeGroup(static_cast<int>(k));
        }
    }
    return true;
}


// A world piece placed: its own model, its group (made again now, or at the batch's end); an entity it had before (a
// change made it one) let go.
void placePiece(Entry& e)
{
    if (const auto* server = authority(); server && e.edict > 0)
    {
        const int num = e.edict;
        e.edict       = 0; // edictFreed must no longer find this brush
        server->freeEntity(num);
    }
    e.modelIndex = 0;
    ownModel(e);
    joinGroup(e);
    syncGroups();
}

} // namespace

// The entity of brush `e` placed at its model (made if it has none).
bool detail::placeEntity(Entry& e)
{
    if (groupable(e.brush))
    {
        placePiece(e);
        return true;
    }
    if (e.own) // (a world piece no more: its own name and entity from here)
    {
        leaveGroup(e);
        syncGroups();
        spareModel(e);
    }
    char name[MAX_QPATH];
    q_snprintf(name, sizeof(name), "%s%d", modelPrefix, e.brush.id);
    if (const auto* server = authority())
    {
        const int  before = e.edict;
        const bool ok     = server->placeBrush(e, name);
        registry.byEdictStale |= before != e.edict;
        return ok;
    }
    // A remote client's replica of the carved world (vr_geomod_net.cpp): its model alone (no server, no
    // entity; the replica draws it).
    qmodel_t* mod = Mod_ForName(name, false);
    if (!mod)
    {
        return false;
    }
    if (e.model != mod)
    {
        e.model = mod;
        apply(mod, e.built.get(), e.brush.id, MOD_BRUSH_RUNTIME, e.brush.id);
    }
    return true;
}

namespace
{
// A brush made ready to be made (a swap's, its id `id` then): its model built, a slot taken (its light and slot
// written by writeSlots over the frames); 0 when no slot is free (made the plain way then).
[[nodiscard]] za::U32 stage(const Brush& b, int id, Prebuilt* pre, int preferred)
{
    QVR_CARVE_PERF(Create);
    const int slot = takeSlot(preferred);
    if (slot < 0)
    {
        return 0;
    }
    za::UniquePtr<Entry> e = za::makeUnique<Entry>();
    e->brush               = b;
    e->brush.id            = id;
    e->brush.rev           = b.rev > 0 ? b.rev : 1;
    e->staged              = true;
    e->slot                = slot;
    if (pre && pre->built)
    {
        e->built   = za::UniquePtr<Built>{pre->built}; // (carvefast2: built on the pool, the same model)
        pre->built = nullptr;
    }
    else
    {
        e->built = za::makeUnique<Built>();
        build(&e->brush, *e->built, groupable(e->brush)); // (geomodfix: a world piece in world space, as rebuild's:
                                                          // its group draws its slot's vertices at the origin)
    }
    e->revision = ++registry.stagedRevisions; // (editSerial unchanged: nothing made yet)
    e->requestUpload();
    if (pre && pre->light && drawing())
    {
        e->stagedLight = pre->light;
        uploads.get()->useLayout(*e, *e->stagedLight);
    }
    za::U32 key = ++registry.nextStagedKey;
    if (key == 0)
    {
        key = ++registry.nextStagedKey;
    }
    liveBrushes.staged.pushBack(ZA_MOVE(e));
    registry.stagedKeys.pushBack(key);
    return key;
}

[[nodiscard]] Entry* stagedOf(za::U32 key)
{
    for (za::SizeT i = 0; i < registry.stagedKeys.size(); ++i)
    {
        if (registry.stagedKeys[i] == key)
        {
            return liveBrushes.staged[i].get();
        }
    }
    return nullptr;
}

// A staged brush taken out of the staged list (null: gone, a world since).
[[nodiscard]] za::UniquePtr<Entry> unstage(za::U32 key)
{
    for (za::SizeT i = 0; i < registry.stagedKeys.size(); ++i)
    {
        if (registry.stagedKeys[i] == key)
        {
            za::UniquePtr<Entry> e = ZA_MOVE(liveBrushes.staged[i]);
            liveBrushes.staged.erase(liveBrushes.staged.begin() + i);
            registry.stagedKeys.erase(registry.stagedKeys.begin() + i);
            return e;
        }
    }
    return nullptr;
}

} // namespace
namespace detail
{
[[nodiscard]] int idArg(int i)
{
    const int id = Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) : 0;
    if (!find(id))
    {
        Con_Printf("brush: no brush %s\n", Cmd_Argc() > i ? Cmd_Argv(i) : "(none given)");
        return 0;
    }
    return id;
}

bool parseVec(int first, glm::dvec3& v)
{
    if (Cmd_Argc() < first + 3)
    {
        return false;
    }
    for (int i = 0; i < 3; i++)
    {
        v[i] = Q_atof(Cmd_Argv(first + i));
    }
    return true;
}
} // namespace detail
// ---------------------------------------------------------------------------------------------------------------------
// The registry.

namespace
{
[[nodiscard]] bool canMake()
{
    return (VR_HostsWorld() || registry.replica) && mapresources::world();
}
} // namespace

void setJournal(Journal* j)
{
    registry.journal = j;
}

void setReplica(bool on)
{
    registry.replica = on;
}

int create(const Brush& b, int wantId, bool hidden)
{
    return detail::installBrush(b, wantId, hidden, 0);
}

int detail::installBrush(const Brush& b, int wantId, bool hidden, int adopt, Prebuilt* pre)
{
    QVR_CARVE_PERF(Create);
    if (!canMake())
    {
        return 0;
    }
    if (registry.journal && registry.journal->nextId < registry.journal->ids.size())
    {
        wantId = registry.journal->ids[registry.journal->nextId++]; // (a replica's: the server's id for it)
    }
    if (const char* why = invalid(b))
    {
        Con_Printf("brush: not made: %s\n", why);
        return 0;
    }
    const int cap = capacity();
    int       id  = 0;
    if (wantId > 0 && wantId <= cap && !entryOf(wantId))
    {
        id = wantId;
    }
    for (int i = 0; i < cap && !id; i++)
    {
        if (i >= static_cast<int>(liveBrushes.entries.size()) || !liveBrushes.entries[static_cast<za::SizeT>(i)])
        {
            id = i + 1;
            break;
        }
    }
    if (!id)
    {
        Con_Printf("brush: not made: the map has room for %d brushes (vr_brush_budget_mb, the models' lists)\n", cap);
        return 0;
    }
    syncLighting(); // (the bake on the pool walks the registry: stopped before it changes)
    if (id > static_cast<int>(liveBrushes.entries.size()))
    {
        liveBrushes.entries.resize(static_cast<za::SizeT>(id));
    }
    liveBrushes.entries[static_cast<za::SizeT>(id - 1)] = za::makeUnique<Entry>();
    Entry& e                                            = *liveBrushes.entries[static_cast<za::SizeT>(id - 1)];
    e.brush                                             = b;
    e.brush.id                                          = id;
    e.brush.rev                                         = b.rev > 0 ? b.rev : 1;
    e.edict                                             = adopt;
    registry.byEdictStale                               = true;
    e.hidden                                            = hidden && VR_HostsWorld(); // (a replica's: shown as made)
    e.slot                                              = takeSlot();
    if (e.slot < 0)
    {
        Con_Printf("brush: not made: no slot free (%d, some held by a crater's pieces being made)\n", cap);
        liveBrushes.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    rebuild(e, false, false, pre);
    if (!placeEntity(e))
    {
        freeSlot(e.slot);
        placeInCells(id, nullptr);
        liveBrushes.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    if (pre && pre->light && drawing())
    {
        uploads.get()->useLayout(e, *pre->light);
    }
    if (const auto* server = authority())
    {
        const bool bounded = pre && e.built && e.built->worldSpace && !e.built->surfaces.empty();
        server->made(e.brush, bounded ? &e.built->mins : nullptr, bounded ? &e.built->maxs : nullptr);
    }
    if (registry.journal)
    {
        registry.journal->made.pushBack(e.brush);
    }
    return id;
}

bool remove(int id)
{
    QVR_CARVE_PERF(Create);
    Entry* e = entryOf(id);
    if (!e)
    {
        return false;
    }
    const int   num    = e->edict;
    const auto* server = authority();
    if (server)
        server->removing(e->brush);
    if (registry.journal)
    {
        registry.journal->removed.pushBack(e->brush);
    }
    e->edict = 0; // (its entity's free below finds no brush: edictFreed)
    rebuild(*e, true);
    if (const auto* view = uploads.get())
        view->removed(*e);
    freeSlot(e->slot);
    leaveGroup(*e); // (geomodcap2: its group made again without it, now)
    spareModel(*e);
    liveBrushes.entries[static_cast<za::SizeT>(id - 1)].reset();
    syncGroups();
    if (num > 0 && server)
        server->freeEntity(num);
    return true;
}

za::U32 worldPieceSerial()
{
    return liveBrushes.worldRevisions;
}

bool hidden(int id)
{
    const Entry* e = entryOf(id);
    return e && e->hidden;
}

bool ready(int id)
{
    const Entry* e = entryOf(id);
    return !e || e->slot < 0 || !drawing() || e->uploaded == e->revision;
}

namespace
{
[[nodiscard]] bool groupDrawn(const Group* g)
{
    return g && g->edict > 0 && g->model && uploads.get()->draws(g->edict, g->model);
}

[[nodiscard]] const Group* groupIn(const glm::ivec3& cell)
{
    for (const auto& g : liveBrushes.groups)
    {
        if (g && g->cell == cell)
        {
            return g.get();
        }
    }
    return nullptr;
}
} // namespace

bool drawnNow(const za::Vector<int>& ids)
{
    for (const int id : ids)
    {
        const Entry* e = entryOf(id);
        if (drawing() && e && !groupDrawn(groupAt(e->group)))
        {
            return false;
        }
    }
    return true;
}

void startHiddenLayouts(double until)
{
    if (drawing())
    {
        uploads.get()->startHiddenLayouts(until);
    }
}

void publishReadyGroups()
{
    if (const auto* view = uploads.get())
    {
        view->slots.publishReadyGroups();
    }
}

void settle()
{
    if (!drawing())
    {
        return;
    }
    syncLighting();
    uploads.get()->writeSlots(false, true);
}

void settle(const za::Vector<int>& ids)
{
    if (!drawing())
    {
        return;
    }
    syncLighting();
    za::Vector<Entry*> list;
    for (const int id : ids)
    {
        if (Entry* e = entryOf(id))
        {
            list.pushBack(e);
        }
    }
    uploads.get()->writeNow(list);
}

namespace
{
// The lowest free id from `from` on (create's for wantId 0), 0: none.
[[nodiscard]] int lowestFree(int from)
{
    const int cap = capacity();
    for (int i = za::max(from, 1) - 1; i < cap; i++)
    {
        if (i >= static_cast<int>(liveBrushes.entries.size()) || !liveBrushes.entries[static_cast<za::SizeT>(i)])
        {
            return i + 1;
        }
    }
    return 0;
}

// A staged brush made (create's, its model and slot already made: no build, no light laid, no upload); its id.
int install(za::UniquePtr<Entry> ep)
{
    QVR_CARVE_PERF(Create);
    const int id = ep->brush.id;
    syncLighting(); // (the bake on the pool walks the registry: stopped before it changes)
    if (id > static_cast<int>(liveBrushes.entries.size()))
    {
        liveBrushes.entries.resize(static_cast<za::SizeT>(id));
    }
    liveBrushes.entries[static_cast<za::SizeT>(id - 1)] = ZA_MOVE(ep);
    registry.byEdictStale                               = true;
    Entry&     e                                        = *liveBrushes.entries[static_cast<za::SizeT>(id - 1)];
    const bool written                                  = e.uploaded == e.revision && !e.dirty;
    e.staged                                            = false;
    e.hidden                                            = false;
    e.revision                                          = ++liveBrushes.revisions;
    liveBrushes.worldRevisions += geomod::isWorldPiece(e.brush.group) ? 1u : 0u;
    e.lightSerial++;
    placeInCells(id, e.built.get());
    if (!e.built->surfaces.empty())
    {
        rebakeNear(&e, e.built->origin + e.built->mins, e.built->origin + e.built->maxs);
    }
    if (!placeEntity(e))
    {
        freeSlot(e.slot);
        placeInCells(id, nullptr);
        liveBrushes.entries[static_cast<za::SizeT>(id - 1)].reset();
        return 0;
    }
    // Precaching a static entity piece may call VR_RuntimeBrushModel. It attaches
    // this same model to the name. The staged slot already holds its vertices.
    e.uploaded = written ? e.revision : 0;
    if (written)
        e.dirty = false;
    if (auto* view = uploads.get())
        view->installed(e);
    e.stagedLight = nullptr;
    // (carvefast4: a world piece's bounds from its model, built in world space from the same polygons: not built again)
    const bool bounded = e.built->worldSpace && !e.built->surfaces.empty();
    if (bounded && registry.aheadChecking) // (a test's: the same numbers as worked out from its faces)
    {
        glm::dvec3 lo{}, hi{};
        const bool same = bounds(e.brush, lo, hi) && glm::vec3{lo} == e.built->mins && glm::vec3{hi} == e.built->maxs;
        ++registry.aheadStats.bounds;
        registry.aheadStats.boundsDiffered += same ? 0 : 1;
    }
    if (const auto* server = authority())
        server->made(e.brush, bounded ? &e.built->mins : nullptr, bounded ? &e.built->maxs : nullptr);
    if (registry.journal)
    {
        registry.journal->made.pushBack(e.brush);
    }
    return id;
}
} // namespace

Swap::~Swap()
{
    swapDrop(*this);
}

Prebuilt::~Prebuilt()
{
    const za::UniquePtr<LaidLight> seed{light};
    const za::UniquePtr<Built>     gone{built};
}

Prebuilt& Prebuilt::operator=(Prebuilt&& o) noexcept
{
    if (this != &o)
    {
        const za::UniquePtr<Built>     gone{built};
        const za::UniquePtr<LaidLight> seed{light};
        light   = o.light;
        o.light = nullptr;
        built   = o.built;
        o.built = nullptr;
    }
    return *this;
}

void noteTexture(const char* name, TextureTable& t)
{
    if (!name || !name[0])
    {
        return;
    }
    for (const TextureTable::Item& it : t.items)
    {
        if (!q_strcasecmp(it.name, name))
        {
            return;
        }
    }
    texture_t* tex = worldTexture(name);
    if (tex && usableTexture(tex)) // (else the build's fallbacks: the main thread's)
    {
        TextureTable::Item it;
        q_strlcpy(it.name, name, sizeof(it.name));
        it.texture = tex;
        // skylight: a lamp's texture while some fixture is dark: its twin, and the dark fixtures for the job
        const auto* view = materialView();
        if (view && lightfixtures::lightTexture(name) && !view->dark().empty())
        {
            it.unlit = view->unlit(tex);
            if (t.dark.empty())
                t.dark = view->dark();
        }
        t.items.pushBack(it);
    }
}

int retexture(const glm::vec3& lo, const glm::vec3& hi)
{
    za::Vector<int> ids;
    cells::listIn(cells::brushIndex(), lo, hi, ids);
    int count = 0;
    for (const int id : ids)
    {
        Entry* e = id > 0 && id <= static_cast<int>(liveBrushes.entries.size()) ? entryOf(id) : nullptr;
        if (!e || !e->built || e->built->surfaces.empty())
        {
            continue;
        }
        bool lamp = false;
        for (const Face& f : e->brush.faces)
        {
            lamp = lamp || lightfixtures::lightTexture(f.texture);
        }
        if (!lamp)
        {
            continue;
        }
        rebuild(*e, false, true);
        markGroup(e->group, !e->hidden); // (a world piece's group: its model made again at the sync)
        count++;
    }
    if (count > 0)
    {
        syncGroups();
    }
    return count;
}

int facesWith(bool (*wanted)(const texture_s*))
{
    int count = 0;
    for (const auto& e : liveBrushes.entries)
    {
        if (!e || !e->built)
        {
            continue;
        }
        for (const msurface_t& s : e->built->surfaces)
        {
            const int k = s.texinfo ? s.texinfo->texnum : -1;
            count += k >= 0 && static_cast<za::SizeT>(k) < e->built->textures.size() &&
                             wanted(e->built->textures[static_cast<za::SizeT>(k)])
                         ? 1
                         : 0;
        }
    }
    return count;
}

void noteTextures(const Brush& b, TextureTable& t)
{
    for (const Face& f : b.faces)
    {
        noteTexture(f.texture, t);
    }
}

Prebuilt prebuild(const Brush& b, const TextureTable& t)
{
    Prebuilt             p;
    za::UniquePtr<Built> built = za::makeUnique<Built>();
    if (buildPooled(b, *built, groupable(b), t))
    {
        if (built->worldSpace)
        {
            ::box3d::ahead::prepare(built->partPlanes); // (its group's body: vr_box3d_props.cpp updateMoverBody)
        }
        p.built = built.release();
    }
    return p;
}

namespace
{
// carvefast4: the swap's groups ahead let go (its job waited for first: it reads the staged pieces' models).
void aheadDrop(Swap& s)
{
    if (s.ahead)
    {
        if (s.ahead->job.valid())
        {
            s.ahead->job.wait();
        }
        for (za::SizeT i = 0; i < registry.aheadRunning.size(); i++)
        {
            if (registry.aheadRunning[i] == s.ahead)
            {
                registry.aheadRunning.erase(registry.aheadRunning.begin() + i);
                break;
            }
        }
        const za::UniquePtr<GroupsAhead> gone{s.ahead};
        s.ahead = nullptr;
    }
    s.aheadTried = false;
}

// carvefast4: the groups the swap's commit will change, as it will leave them (every made piece staged: its removes
// taken out of their groups, its pieces put into their cells' in order, as remove's leaveGroup and install's joinGroup
// will), their models merged on the pool from now. A piece not staged, or no group changed: none.
void aheadStart(Swap& s)
{
    if (registry.batch > 0 || s.keys.size() != s.made.size())
    {
        return;
    }
    struct Sim
    {
        int                      group{-1}; // (-1: a group the commit makes, of `cell`)
        glm::ivec3               cell{0};
        za::Vector<const Entry*> members;
    };
    za::Vector<Sim> sims;
    const auto      simOf = [&](int k, const glm::ivec3& cell) -> Sim&
    {
        for (Sim& m : sims)
        {
            if (k >= 0 ? m.group == k : m.group < 0 && m.cell == cell)
            {
                return m;
            }
        }
        Sim m;
        m.group = k;
        m.cell  = cell;
        if (const Group* g = groupAt(k))
        {
            m.cell = g->cell;
            for (const int id : g->members)
            {
                m.members.pushBack(entryOf(id));
            }
        }
        sims.pushBack(ZA_MOVE(m));
        return sims.back();
    };
    for (const int id : s.remove)
    {
        const Entry* e = entryOf(id);
        if (!e || !groupAt(e->group))
        {
            continue;
        }
        Sim& m = simOf(e->group, glm::ivec3{0});
        for (za::SizeT i = 0; i < m.members.size(); i++)
        {
            if (m.members[i] == e)
            {
                m.members.erase(m.members.begin() + i);
                break;
            }
        }
    }
    for (const za::U32 key : s.keys)
    {
        const Entry* e = key ? stagedOf(key) : nullptr;
        if (!e || !e->built)
        {
            return; // (made the plain way: its model is not made yet)
        }
        if (!groupable(e->brush))
        {
            continue;
        }
        const glm::ivec3 cell = !e->built->surfaces.empty() ? cellOf(*e->built) : glm::ivec3{0};
        int              k    = -1;
        for (za::SizeT i = 0; i < liveBrushes.groups.size() && k < 0; i++)
        {
            if (liveBrushes.groups[i] && liveBrushes.groups[i]->cell == cell)
            {
                k = static_cast<int>(i);
            }
        }
        simOf(k, cell).members.pushBack(e);
    }
    za::UniquePtr<GroupsAhead> a = za::makeUnique<GroupsAhead>();
    for (const Sim& m : sims)
    {
        GroupAhead it;
        it.cell = m.cell;
        for (const Entry* e : m.members)
        {
            if (e && e->built && (e->staged || !e->hidden) && !e->built->surfaces.empty())
            {
                it.parts.pushBack(e->built.get());
            }
        }
        if (!it.parts.empty())
        {
            a->items.pushBack(ZA_MOVE(it));
        }
    }
    if (a->items.empty())
    {
        return;
    }
    s.ahead        = a.release();
    GroupsAhead* w = s.ahead;
    registry.aheadRunning.pushBack(w);
    w->job = jobs::async([w]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Group};
        for (GroupAhead& it : w->items)
        {
            it.built = za::makeUnique<Built>();
            mergeBody(it.parts, *it.built, it.links);
        }
    });
}
} // namespace

void swapDrop(Swap& s)
{
    aheadDrop(s);
    for (const za::U32 key : s.keys)
    {
        if (key)
        {
            const za::UniquePtr<Entry> e = unstage(key);
            if (e)
            {
                freeSlot(e->slot);
            }
        }
    }
    s.keys.clear();
    s.ids.clear();
    s.preferredSlots.clear();
    s.next     = 0;
    s.waited   = 0;
    s.waitFrom = 0.0;
}

void swapBegin(Swap& s)
{
    swapDrop(s);
    s.serial = editSerial();
    if (!drawing() || !canMake() || registry.journal || registry.replica || !VR_HostsWorld())
    {
        return; // (made the plain way: nothing drawn here to wait for, or a replay's ids)
    }
    const int          cap = capacity();
    za::Vector<za::U8> taken(static_cast<za::SizeT>(cap + 1), 0);
    for (int id = 1; id <= cap; id++)
    {
        taken[static_cast<za::SizeT>(id)] = entryOf(id) ? 1 : 0;
    }
    for (const int id : s.remove)
    {
        if (id >= 1 && id <= cap)
        {
            taken[static_cast<za::SizeT>(id)] = 0;
        }
    }
    int low = 1;
    for (const Brush& b : s.made)
    {
        int id = 0;
        if (!invalid(b))
        {
            while (low <= cap && taken[static_cast<za::SizeT>(low)])
            {
                low++;
            }
            if (low <= cap)
            {
                id                                 = low;
                taken[static_cast<za::SizeT>(low)] = 1;
            }
        }
        s.ids.pushBack(id);
        s.keys.pushBack(0);
    }
}

bool swapPrepare(Swap& s, double budgetMs, double until)
{
    if (s.ids.empty() || s.serial != editSerial())
    {
        return true; // (the plain way at the commit)
    }
    const double t0 = Sys_DoubleTime();
    budgetMs        = carve::remaining(budgetMs, until, t0);
    // Large swaps normally leave the uploads to the renderer. A prelit batch can write
    // already ready slots immediately, still bounded by the same deadline.
    if (s.made.size() > carve::smallBatch && (s.built.empty() || !s.built[0].light))
    {
        until = 0.0;
    }
    while (s.next < s.made.size())
    {
        if (s.ids[s.next])
        {
            const int slot = s.next < s.preferredSlots.size() ? s.preferredSlots[s.next] : -1;
            s.keys[s.next] = stage(s.made[s.next],
                                   s.ids[s.next],
                                   s.built.size() == s.made.size() ? &s.built[s.next] : nullptr,
                                   slot);
        }
        ++s.next;
        if (s.next < s.made.size() && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs)
        {
            return false;
        }
    }
    if (!s.aheadTried)
    {
        s.aheadTried = true;
        aheadStart(s); // (carvefast4: its groups' models merged on the pool from here)
        if (budgetMs < 1e9)
        {
            startHiddenLayouts(until);
        }
    }
    bool done = true;
    for (const za::U32 key : s.keys)
    {
        const Entry* e = key ? stagedOf(key) : nullptr;
        done           = done && (!e || e->slot < 0 || e->uploaded == e->revision);
    }
    // (a save's flush, or no frames drawn to write them: now; a second at 72 Hz at most, then now)
    const bool now = budgetMs >= 1e9 || !drawing();
    if (done)
    {
        // (carvefast4: ... and its groups merged: a frame more at most in practice, the merge began frames ago)
        return now || !s.ahead || !s.ahead->job.valid() || carve::ready(s.ahead->job, until);
    }
    if (now)
    {
        settle();
        return true;
    }
    // (geomodcutpool: a second at 72 Hz at most, and a second of the clock: a fast uncapped frame no shorter a wait;
    // then its own pieces written now, not every brush's)
    if (s.waitFrom <= 0.0)
    {
        s.waitFrom = Sys_DoubleTime();
    }
    if (++s.waited > 72 && Sys_DoubleTime() - s.waitFrom >= 1.0)
    {
        syncLighting();
        za::Vector<Entry*> list;
        for (const za::U32 key : s.keys)
        {
            if (Entry* e = key ? stagedOf(key) : nullptr)
            {
                list.pushBack(e);
            }
        }
        uploads.get()->writeNow(list);
        return true;
    }
    return false;
}

namespace
{
// carvefast4: a commit's hold on its swap's groups ahead: the job waited for, the models offered to remakeGroup while
// the commit's batch ends (fresh only: no brush changed since they were foreseen), then let go.
struct AheadUse
{
    za::UniquePtr<GroupsAhead> ahead;
    AheadUse(Swap& s, bool fresh)
    {
        aheadWait();
        ahead   = za::UniquePtr<GroupsAhead>{s.ahead};
        s.ahead = nullptr;
        if (ahead && fresh && registry.batch == 0)
        {
            registry.aheadReady = ahead.get();
        }
    }
    ~AheadUse()
    {
        registry.aheadReady = nullptr;
    }
    AheadUse(const AheadUse&)            = delete;
    AheadUse& operator=(const AheadUse&) = delete;
};
} // namespace

// Unlike swapBegin, this set was already validated on the pool and includes its final ids.
// Check that the ids are still free before reserving any slots.
bool beginPrepared(Swap& s)
{
    if (!drawing() || !canMake() || registry.journal || registry.replica || !VR_HostsWorld() || !s.ids.empty())
        return false;
    const int          cap = capacity();
    za::Vector<za::U8> used(static_cast<za::SizeT>(cap + 1), 0);
    for (const Brush& b : s.made)
    {
        const int id = b.id;
        if (id <= 0 || id > cap || entryOf(id) || used[static_cast<za::SizeT>(id)])
            return false;
        used[static_cast<za::SizeT>(id)] = 1;
        s.ids.pushBack(id);
    }
    // Keep the staged path's atlas coordinates. Even a translation to another rectangle can
    // change filtered samples through float rounding. Skip the discarded slots without taking
    // them or growing the reserve. Each preference is checked again when staging the brush.
    int last = -1;
    for (const int rank : s.preferredSlots)
        last = za::max(last, rank);
    za::Vector<int> slots;
    for (int i = 0; i < cap && static_cast<int>(slots.size()) <= last; ++i)
    {
        const auto k = static_cast<za::SizeT>(i);
        if (k >= registry.slotUsed.size() ||
            (!registry.slotUsed[k] && host_framecount - registry.slotFreedAt[k] >= slotRest))
            slots.pushBack(i);
    }
    for (int& rank : s.preferredSlots)
        rank = static_cast<za::SizeT>(rank) < slots.size() ? slots[static_cast<za::SizeT>(rank)] : -1;
    s.serial = editSerial();
    s.keys.resize(s.ids.size(), 0);
    return true;
}

bool publishPrepared(Swap& s)
{
    // These ids can have gaps where an intermediate brush would have been removed.
    // Validate the entire set before changing the registry. Never rebuild a missing slot on this path.
    if (s.serial != editSerial() || s.keys.size() != s.made.size() || !s.remove.empty() || !canMake() ||
        registry.journal || registry.replica)
        return false;
    for (const auto key : s.keys)
    {
        const auto* e = key ? stagedOf(key) : nullptr;
        if (!e || e->uploaded != e->revision || entryOf(e->brush.id))
            return false;
    }
    const AheadUse   use{s, true};
    const GroupBatch batch;
    const GameEdit   edit;
    for (za::SizeT i = 0; i < s.keys.size(); ++i)
    {
        if (!install(unstage(s.keys[i])))
        {
            for (za::SizeT j = 0; j < i; ++j)
                (void)remove(s.ids[j]);
            return false;
        }
    }
    swapDrop(s);
    return true;
}

bool drawnNow(const Swap& s)
{
    if (!drawing())
    {
        return true;
    }
    if (s.keys.size() != s.made.size() || !drawnNow(s.remove))
    {
        return false;
    }
    for (const za::U32 key : s.keys)
    {
        const Entry* e = key ? stagedOf(key) : nullptr;
        if (!e || !e->built || !groupable(e->brush) ||
            (!e->built->surfaces.empty() && !groupDrawn(groupIn(cellOf(*e->built)))))
        {
            return false;
        }
    }
    return true;
}

int swapCommit(Swap& s)
{
    const bool       fresh = s.serial == editSerial() && !s.ids.empty();
    const AheadUse   use{s, fresh}; // (carvefast4: declared first: let go after the batch's end)
    const GroupBatch batch;         // (geomodcap2: the groups its removes and makes touch made again once, at its end)
    const GameEdit   edit;          // (a carve's: not the player's to undo)
    for (const int id : s.remove)
    {
        (void)remove(id);
    }
    int made = 0, low = 1; // (none below `low` is free: each piece takes the lowest)
    for (za::SizeT i = 0; i < s.made.size(); ++i)
    {
        za::UniquePtr<Entry> e = fresh && i < s.keys.size() && s.keys[i] ? unstage(s.keys[i]) : nullptr;
        if (e && e->uploaded == e->revision && canMake() &&
            !(registry.journal && registry.journal->nextId < registry.journal->ids.size()) &&
            s.ids[i] == (low = lowestFree(low)))
        {
            made += install(ZA_MOVE(e)) != 0 ? 1 : 0;
            continue;
        }
        if (e)
        {
            freeSlot(e->slot);
        }
        made += create(s.made[i]) != 0 ? 1 : 0;
    }
    swapDrop(s); // (any left staged: a stale swap's)
    return made;
}

AheadStats aheadStats()
{
    return registry.aheadStats;
}

void aheadCheck(bool on)
{
    registry.aheadChecking = on;
    registry.aheadStats    = AheadStats{};
}

int ofEntity(int num)
{
    if (num <= 0)
    {
        return 0;
    }
    for (const auto& g : liveBrushes.groups) // (geomodcap2: a group's entity: its first piece's)
    {
        if (g && g->edict == num)
        {
            return g->members.empty() ? 0 : g->members[0];
        }
    }
    // (the first entry holding it, as the walk of the entries found)
    for (int pass = 0; pass < 2; ++pass)
    {
        if (registry.byEdictStale)
        {
            registry.byEdict.clear();
            for (za::SizeT i = 0; i < liveBrushes.entries.size(); i++)
            {
                const int ed = liveBrushes.entries[i] ? liveBrushes.entries[i]->edict : 0;
                if (ed > 0)
                {
                    if (registry.byEdict.size() <= static_cast<za::SizeT>(ed))
                    {
                        registry.byEdict.resize(static_cast<za::SizeT>(ed) + 1, 0);
                    }
                    int& slot = registry.byEdict[static_cast<za::SizeT>(ed)];
                    slot      = slot ? slot : static_cast<int>(i) + 1;
                }
            }
            registry.byEdictStale = false;
        }
        const int    id = static_cast<za::SizeT>(num) < registry.byEdict.size()
                              ? registry.byEdict[static_cast<za::SizeT>(num)]
                              : 0;
        const Entry* e  = id ? entryOf(id) : nullptr;
        if (!id || (e && e->edict == num))
        {
            return id;
        }
        registry.byEdictStale = true; // (its entry gone or given another edict since)
    }
    return 0;
}

int ofEntityAt(int num, const glm::vec3& at)
{
    for (const auto& g : liveBrushes.groups)
    {
        if (!g || g->edict != num || num <= 0)
        {
            continue;
        }
        int   best = 0;
        float near = 1e30f;
        for (const int id : g->parts)
        {
            const Entry* e = entryOf(id);
            if (!e || !e->built)
            {
                continue;
            }
            const glm::vec3 lo = e->built->origin + e->built->mins, hi = e->built->origin + e->built->maxs;
            const glm::vec3 d  = glm::max(glm::max(lo - at, at - hi), glm::vec3{0.f});
            const float     d2 = glm::dot(d, d);
            // The bounds of a tapered rim often cover an empty hole. Prefer the actual solid
            // there (notably a reinforced core). A point trace stops 1/32 short of its face.
            if (d2 <= 0.0625f * 0.0625f)
            {
                bool inside = true;
                for (const auto& face : e->brush.faces)
                {
                    if (glm::dot(face.normal, glm::dvec3{at}) - face.dist > 0.0625)
                    {
                        inside = false;
                        break;
                    }
                }
                if (inside)
                    return id;
            }
            if (d2 < near)
            {
                near = d2;
                best = id;
            }
        }
        return best;
    }
    return ofEntity(num);
}

int ofModel(const char* modelName)
{
    if (const Group* g = groupFromName(modelName)) // (geomodcap2: a group's model: its first piece's)
    {
        return g->members.empty() ? 0 : g->members[0];
    }
    const int id = modelName ? idFromName(modelName) : 0;
    return entryOf(id) ? id : 0;
}

int entityOf(int id)
{
    const Entry* e = entryOf(id);
    if (const Group* g = e ? groupAt(e->group) : nullptr)
    {
        return g->edict; // (geomodcap2: a world piece's: its group's)
    }
    return e ? e->edict : 0;
}

bool bakeShape(const Brush& b, BakeShape& out)
{
    out = BakeShape{};
    Built built;
    build(&b, built, false, &out);
    if (built.surfaces.empty())
    {
        return false;
    }
    const glm::dvec3 origin{built.origin};
    out.lo = origin + glm::dvec3{built.mins};
    out.hi = origin + glm::dvec3{built.maxs};
    for (za::SizeT k = 0; k < built.surfaces.size(); k++)
    {
        const msurface_t&  s = built.surfaces[k];
        const Face&        f = b.faces[static_cast<za::SizeT>(built.surfaceFace[k])];
        BakeShape::Surface o;
        o.normal = f.normal;
        o.dist   = f.dist;
        for (int i = 0; i < s.numedges; i++)
        {
            const int    se = built.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
            const float* v  = built
                                  .vertexes[se >= 0 ? built.edges[static_cast<za::SizeT>(se)].v[0]
                                                    : built.edges[static_cast<za::SizeT>(-se)].v[1]]
                                  .position;
            o.poly.pushBack(glm::dvec3{v[0], v[1], v[2]} + origin);
        }
        o.vecs[0]          = glm::dvec4{f.uAxis / (f.scaleU != 0.0 ? f.scaleU : 1.0), f.uOffset};
        o.vecs[1]          = glm::dvec4{f.vAxis / (f.scaleV != 0.0 ? f.scaleV : 1.0), f.vOffset};
        const texture_t* t = built.textures[static_cast<za::SizeT>(s.texinfo->texnum)];
        q_strlcpy(o.texture, t ? t->name : f.texture, sizeof(o.texture));
        out.surfaces.pushBack(ZA_MOVE(o));
    }
    return true;
}

unsigned long long bakeHash(const Brush& b)
{
    // Its faces' numbers rounded (a sloped face read back from a save's text moves in its last digits), and textures.
    unsigned long long h   = 1469598103934665603ull;
    const auto         add = [&h](const void* p, za::SizeT n)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
        }
    };
    for (const Face& f : b.faces)
    {
        const double v[14] =
            {f.normal.x,
             f.normal.y,
             f.normal.z,
             f.dist / 64.0,
             f.uAxis.x,
             f.uAxis.y,
             f.uAxis.z,
             f.uOffset / 64.0,
             f.vAxis.x,
             f.vAxis.y,
             f.vAxis.z,
             f.vOffset / 64.0,
             f.scaleU,
             f.scaleV};
        for (const double x : v)
        {
            const long long q = static_cast<long long>(za::round(x * 1e4));
            add(&q, sizeof(q));
        }
        add(f.texture, ZA_STRLEN(f.texture));
    }
    return h;
}

// ---------------------------------------------------------------------------------------------------------------------
namespace
{

// The boxes rebakeNear was given in a batch (or a crater's hold), as one.
void flushRebake()
{
    const glm::vec3 lo = registry.rebakeLo, hi = registry.rebakeHi;
    registry.rebakeLo = glm::vec3{1.f};
    registry.rebakeHi = glm::vec3{0.f};
    rebakeNear(nullptr, lo, hi);
}

} // namespace

GameEdit::GameEdit()
{
    registry.gameEdits++;
}

GameEdit::~GameEdit()
{
    registry.gameEdits--;
}

bool gameEditing()
{
    return registry.gameEdits > 0;
}

GroupBatch::GroupBatch()
{
    registry.batch++;
}

GroupBatch::~GroupBatch()
{
    if (--registry.batch == 0)
    {
        if (registry.movedLo.x <= registry.movedHi.x)
        {
            cells::changed(registry.movedLo, registry.movedHi, cells::KindBrush);
            registry.movedLo = glm::vec3{1.f};
            registry.movedHi = glm::vec3{0.f};
        }
        if (!registry.rebakeHeld)
        {
            flushRebake();
        }
        syncGroups();
    }
}

void holdRebakes(bool on)
{
    if (registry.rebakeHeld == on)
    {
        return;
    }
    registry.rebakeHeld = on;
    if (!on && registry.batch == 0)
    {
        flushRebake();
    }
}

void forEachGroupModel(za::FunctionRef<void(qmodel_t* model)> f)
{
    for (const auto& g : liveBrushes.groups)
    {
        if (g && g->model && g->built && !g->built->surfaces.empty() && g->cmdFirst >= 0)
        {
            f(g->model);
        }
    }
}

za::U32 groupDrawSerial(const qmodel_t* model)
{
    const Group* g = groupOf(model);
    return g ? g->drawSerial : 0u;
}

bool inGroup(int id)
{
    const Entry* e = entryOf(id);
    return e && groupAt(e->group);
}

bool forEachPart(const qmodel_t* model, za::FunctionRef<void(za::Span<const glm::dvec4> planes)> f)
{
    const Group* g = groupOf(model);
    if (!g)
    {
        return false;
    }
    for (const int id : g->parts)
    {
        const Entry* e = entryOf(id);
        if (e && e->built && !e->built->clipnodes[0].empty())
        {
            f(e->built->partPlanes);
        }
    }
    return true;
}

bool blocks(const glm::vec3& a, const glm::vec3& b, int except, bool worldPieces)
{
    // (worldcells: the brushes in the cells the segment's box meets, not every brush; any thread, the bake's: the
    // index changes only after brushlight::sync)
    return cells::anyIn(cells::brushIndex(),
                        glm::min(a, b),
                        glm::max(a, b),
                        [&](int id)
    {
        if (id > static_cast<int>(liveBrushes.entries.size()))
        {
            return false;
        }
        const Entry* ep = liveBrushes.entries[static_cast<za::SizeT>(id - 1)].get();
        if (!ep || !ep->built || ep->built->surfaces.empty() || ep->brush.id == except ||
            (worldPieces && !geomod::isWorldPiece(ep->brush.group)))
        {
            return false;
        }
        const Built&    bt = *ep->built;
        const glm::vec3 pa = a - bt.origin, pb = b - bt.origin;
        if (glm::any(glm::lessThan(glm::max(pa, pb), bt.mins)) || glm::any(glm::greaterThan(glm::min(pa, pb), bt.maxs)))
        {
            return false;
        }
        // (the segment against its planes: in front of one all along, out; else the part behind them all)
        float enter = 0.f, leave = 1.f;
        bool  out = false;
        for (const glm::vec4& p : bt.clipPlanes)
        {
            const glm::vec3 n{p};
            const float     d1 = glm::dot(n, pa) - p.w, d2 = glm::dot(n, pb) - p.w;
            if (d1 > 0.f && d2 > 0.f)
            {
                out = true;
                break;
            }
            if (d1 <= 0.f && d2 <= 0.f)
            {
                continue;
            }
            const float f = d1 / (d1 - d2);
            if (d1 > d2)
            {
                enter = za::max(enter, f);
            }
            else
            {
                leave = za::min(leave, f);
            }
            if (enter > leave)
            {
                out = true;
                break;
            }
        }
        return !out;
    });
}

// ---------------------------------------------------------------------------------------------------------------------
// Hooks.

void reset()
{
    syncLighting(); // (the bake on the pool reads the registry)
    aheadWait();    // (carvefast4: ... and a swap's groups being merged there: the staged pieces' models)
    if (const auto* view = uploads.get())
        view->dropLayouts(); // (the layouts on the pool read the map's lights, cleared below)
    liveBrushes.staged.clear();
    registry.stagedKeys.clear();
    registry.slotUsed.clear();
    registry.occupied = 0;
    registry.slotFreedAt.clear();
    ++registry.slotsEmptied; // (the floods' slots too: vr_geomod_water.cpp)
    // The models keep their names (the next map's load may find them in mod_known): empty until made again.
    for (auto& e : liveBrushes.entries)
    {
        if (e && e->model)
        {
            apply(e->model, nullptr, e->brush.id, MOD_BRUSH_RUNTIME, e->brush.id);
        }
        if (e && e->own)
        {
            registry.spareModels.pushBack(ZA_MOVE(e->own)); // (geomodcap2: kept: a pointer to it stays good)
        }
    }
    for (auto& g : liveBrushes.groups)
    {
        if (g && g->model)
        {
            apply(g->model, nullptr, 0, MOD_BRUSH_RUNTIME_GROUP, -1);
        }
    }
    liveBrushes.groups.clear();
    registry.batch = 0;
    liveBrushes.entries.clear();
    liveBrushes.uploadsPending = false;
    liveBrushes.rebakesPending = false;
    cells::clear(cells::brushIndex());
    cells::changedAll();
    if (const auto* view = uploads.get())
        view->clear();
}

namespace
{
// ... and with a remote client's (no server here: its replica of the carved world's pieces, vr_geomod_net.cpp).
void resetReplica()
{
    if (!VR_HostsWorld())
    {
        reset();
    }
}
mem::Reset clientStateReset{"brushes replica", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration
} // namespace

namespace detail
{
bool prepareGroups()
{
    return syncGroups();
}
int occupiedSlots()
{
    return registry.occupied;
}
int slotsNeeded()
{
    int need = 0;
    for (za::SizeT i = 0; i < registry.slotUsed.size(); i++)
    {
        need = registry.slotUsed[i] ? static_cast<int>(i) + 1 : need;
    }
    return need;
}
bool currentDrawMap(const qmodel_t* map)
{
    return !VR_HostsWorld() || mapresources::world() == map;
}
int slotBytes(bool lux)
{
    constexpr int lm = QVR_BRUSH_SLOT_LMW * QVR_BRUSH_SLOT_LMH * sizeof(unsigned) * 2;
    return QVR_BRUSH_SLOT_VERTS * sizeof(glvert_t) + QVR_BRUSH_SLOT_INDEXES * sizeof(unsigned) +
           QVR_BRUSH_SLOT_CMDS * sizeof(bmodel_draw_indirect_t) * 2 * 3 + (lux ? lm * 2 : lm);
}
int slotBudget(bool lux)
{
    const double mb = vr_brush_budget_mb.value > 0.f ? static_cast<double>(vr_brush_budget_mb.value) : budgetMbDefault;
    const double bytes = mb * 1048576.0 / static_cast<double>(za::max(slotBytes(lux), 1));
    return static_cast<int>(za::min(bytes, static_cast<double>(QVR_BRUSH_MAX_SLOTS)));
}
} // namespace detail

void rebakeIn(const glm::vec3& lo, const glm::vec3& hi)
{
    cells::forEachIn(cells::brushIndex(),
                     lo,
                     hi,
                     [&](int id)
    {
        Entry* e = id >= 1 && id <= static_cast<int>(liveBrushes.entries.size())
                       ? liveBrushes.entries[static_cast<za::SizeT>(id - 1)].get()
                       : nullptr;
        if (e && e->built && !e->built->surfaces.empty())
        {
            const glm::vec3 elo = e->built->origin + e->built->mins, ehi = e->built->origin + e->built->maxs;
            if (glm::all(glm::lessThan(elo, hi)) && glm::all(glm::greaterThan(ehi, lo)))
            {
                e->requestRebake();
            }
        }
    });
}

} // namespace qvr::brushes

// ---------------------------------------------------------------------------------------------------------------------
// The engine's hooks.

extern "C" int VR_RuntimeBrushModel(qmodel_t* mod)
{
    using namespace qvr::brushes;
    if (mod->name[0] == '*' && !ZA_STRNCMP(mod->name, groupPrefix, ZA_STRLEN(groupPrefix)))
    {
        // geomodcap2: a group's (its entity's precache, a saved game's: empty until the group places it)
        const int k = Q_atoi(mod->name + ZA_STRLEN(groupPrefix)) - 1;
        Group*    g = groupAt(k);
        apply(mod, g && g->model == mod ? g->built.get() : nullptr, 0, MOD_BRUSH_RUNTIME_GROUP, k);
        if (g && g->model == mod)
        {
            if (auto* view = uploads.get())
                view->slots.bind(*g);
        }
        return 1;
    }
    const int id = idFromName(mod->name);
    if (mod->name[0] != '*' || id <= 0)
    {
        return 0;
    }
    Entry* e = entryOf(id);
    if (e && e->own)
    {
        apply(mod, nullptr, id, MOD_BRUSH_RUNTIME, id); // (geomodcap2: a world piece draws from its own model: this name an older save's)
    }
    else if (e && e->built)
    {
        e->model = mod;
        apply(mod, e->built.get(), id, MOD_BRUSH_RUNTIME, id);
        e->requestUpload();
        e->uploaded = 0;
    }
    else
    {
        apply(mod, nullptr, id, MOD_BRUSH_RUNTIME, id); // (a save's brush, or one gone: empty)
    }
    return 1;
}
