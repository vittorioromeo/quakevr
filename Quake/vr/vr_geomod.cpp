// vr_geomod.cpp -- the carved world, Path 3 stage A (vr_geomod.hpp; docs/vr-port/DEFORMATION.md, "Path 3"): the
// promotion of the world's own brushes around a carve to runtime brushes, the classification that finds the void's
// bedrock, the boxes the renderer and collision read, the pieces' sending, the saves' lines, and the self-test.

#include "vr_map_authority.h"
#include "vr_carve_view.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "sys.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "gl_model.h"
#include "strl_fn.h"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_content.h"
#include "vr_api_phys.h"
#include "vr_brushes.hpp"
#include "vr_carveislands.hpp"
#include "tunables/vr_tunables_geomod.hpp"
#include "vr_brushes_internal.hpp" // (geomodsquares: Winding, clipWinding: a face's area shared with a world surface)
#include "vr_carveperf.hpp"
#include "vr_carve_budget.hpp"
#include "vr_carve_ahead.hpp"
#include "vr_brush_runtime.hpp"
#include "vr_deform.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomod.hpp"
#include "vr_profile.hpp"
#include "vr_api_core.h"
#include "vr_geomod_index.hpp"
#include "vr_geomodtex.hpp"
#include "vr_breach.hpp"
#include "vr_debris.hpp"
#include "vr_worldcells.hpp"
#include "vr_geomod_net.hpp"
#include "vr_shootlights.hpp"
#include "vr_box3d.hpp"
#include "vr_geomoddoors.hpp"
#include "vr_geomod_water.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

namespace qvr::geomod
{
using detail::carveIndex;
namespace
{

// The world's brushes' kinds (classify).
constexpr za::U8 breakable = 0, bedrock = 1, skyKind = 2;

// This map's carve (the server's world: emptied with it).
// geomodents: the static brush entities (refreshEntities: made on the main thread, read by promote's pool). By submodel
// what carves take now (0 none, entSolid, entGhost) and its server edict (0: none, a static entity's);
// [world brush - worldCount]: its submodel.
struct EntityList
{
    za::Vector<za::U8>  entKind;
    za::Vector<int>     entEdict;
    za::Vector<za::U16> brushSub;
    int                 worldCount = 0;
};

struct State : EntityList
{
    cells::Index       solids;
    za::Vector<za::U8> kind; // [world brush]: breakable, bedrock, skyKind; empty: not classified yet
    int                bedrockCount = 0, skyCount = 0;
    double             classifyMs = 0.0;
    // geomodprotect: the zones the carves keep to (protectedZones: made on the main thread, read by promote's pool),
    // for the world and the settings they were made with; the surface layer's depth.
    za::Vector<ProtectZone> zones;
    const qmodel_t*         zonesWorld  = nullptr;
    double                  zonesRadius = -1.0;
    double                  coreDepth   = 0.0;
    // geomodents: the submodels whose pieces a live edict owns (serverFrame's check).
    za::Vector<int> owned;
};
State state; // seat-shared: the server's world carved (one world)

constexpr za::U8 entSolid = 1, entGhost = 2; // (State::entKind)

// geomodents: the submodels made static on this server's map (PF_makestatic: id1's func_illusionary; their edicts are
// freed, the client draws them), emptied with the server's world (not by reset(): a saved game's load keeps them).
za::Vector<int> staticSubs; // seat-shared: the server's map (one server)
void            dropStatics()
{
    staticSubs.clear();
}
mem::Reset staticsReset{"geomod statics",
                        mem::ResetEvent::ServerWorld,
                        mem::ResetPhase::State,
                        &dropStatics}; // seat-shared: the server's world reset

// A saved game's boxes, read before its load and set again after it (not the world's: the load's reset comes between).
za::Vector<glm::dvec3> pendingBoxes;           // seat-shared: a saved game's load (one server)
bool                   pendingRestore = false; // seat-shared: a saved game's load (one server)
za::String             saveText;               // seat-shared: the save being written (one server)

void dropClassify(); // (below)

int cellBoxes = 0; // seat-shared: the boxes the cells' index holds (syncBoxCells; the server's world)

void reset()
{
    cancelStaged(); // (a crater's promote under way: its job joined, its hidden pieces dropped)
    dropClassify(); // (the pool's classification of the world going: joined first)
    carveIndex.boxes.clear();
    state.kind.clear();
    state.solids = {};
    carveIndex.pines.clear();
    carveIndex.pineVersion = 0;
    carveIndex.pineSerial  = 0;
    carveIndex.promoted.clear();
    state.bedrockCount = state.skyCount = 0;
    state.classifyMs                    = 0.0;
    state.zones.clear();
    state.zonesWorld  = nullptr;
    state.zonesRadius = -1.0;
    carveIndex.lumpStatics.clear();
    carveIndex.lumpWorld            = nullptr;
    static_cast<EntityList&>(state) = EntityList{};
    state.owned.clear();
    ++carveIndex.version;
    hull::clearCarved(); // (the collision's carve emptied too: it needs no world, which may be gone)
    cells::clear(cells::boxIndex());
    cellBoxes = 0;
    cells::changedAll();
}
mem::Reset serverWorldReset{"geomod", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: the server's world reset
// A remote client's replica (vr_geomod_net.cpp) is its connection's: emptied with its client state (not a host's: the
// server's world is the one carved).
void resetReplica()
{
    if (!VR_HostsWorld())
    {
        reset();
    }
}
mem::Reset clientStateReset{"geomod replica", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration

// The world carved: the server's map, or a remote client's own copy of it (hull::carvedWorldModel).
[[nodiscard]] qmodel_t* world()
{
    return hull::carvedWorldModel();
}

[[nodiscard]] bool solidOrSky(int contents)
{
    return contents == CONTENTS_SOLID || contents == CONTENTS_SKY;
}

[[nodiscard]] bool overlaps(const glm::dvec3& alo, const glm::dvec3& ahi, const glm::dvec3& blo, const glm::dvec3& bhi)
{
    return alo.x < bhi.x && alo.y < bhi.y && alo.z < bhi.z && ahi.x > blo.x && ahi.y > blo.y && ahi.z > blo.z;
}

// A convex polygon's area.
[[nodiscard]] double polygonArea(const glm::dvec3* pts, int cnt)
{
    glm::dvec3 sum{0.0};
    for (int k = 2; k < cnt; ++k)
    {
        sum += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
    }
    return 0.5 * glm::length(sum);
}

// geomodsquares: what lies just outside a world brush's face (its polygon, outward normal n), pushed a quarter unit out
// and split down the world's tree (hull::worldLeavesOn): the area of it in open space (not solid, not sky), the middle
// of its largest open part, whether a corner of it is past the box blo..bhi (the map's outside), and each solid brush
// it meets (neighbour(j), j may repeat). Exact however large the face: the old samples (its middle, points toward its
// corners) missed a room in front of part of a big leaf's face (start's hall: a 3000-unit slab), so the wall a rocket
// hit was taken for the void's bedrock -- promoted whole as a box of rock -- and a protected wall's surface for core.
struct Outside
{
    double     open{0.0}, area{0.0};
    glm::dvec3 openMid{0.0};
    bool       beyond{false};
};

// One open part's box, on the face (geomodwater4: it was the quarter unit in front of it, so a partly open face's layer
// (its box grown by the depth) stopped a quarter unit short of the depth: e1m1's pool wall's crater 11.75 deep, the
// 16-wide player no longer fit in it).
struct OpenBox
{
    glm::dvec3 lo{0.0}, hi{0.0};
};

struct NoOpenParts
{
    void operator()(const OpenBox&) const
    {
    }
};

template <typename Neighbour, typename Parts = NoOpenParts>
[[nodiscard]] Outside outsideOf(
    const glm::dvec3& n,
    const glm::dvec3* pts,
    int               cnt,
    const glm::dvec3& blo,
    const glm::dvec3& bhi,
    Neighbour&&       neighbour,
    Parts&&           parts = {})
{
    Outside                  o;
    brushes::detail::Winding out;
    for (int k = 0; k < cnt; ++k)
    {
        const glm::dvec3 p = pts[k] + n * 0.25;
        o.beyond = o.beyond || p.x <= blo.x || p.y <= blo.y || p.z <= blo.z || p.x >= bhi.x || p.y >= bhi.y || p.z >= bhi.z;
        out.pushBack(p);
    }
    o.area = polygonArea(out.data(), cnt);
    for (int a = 0; a < 3 && o.beyond; ++a)
    {
        // (only its part inside the box looked at: past it the rebuilt tree is not the map's)
        glm::dvec3 axis{0.0};
        axis[a] = 1.0;
        brushes::detail::clipWinding(out, axis, bhi[a]);
        brushes::detail::clipWinding(out, -axis, -blo[a]);
    }
    if (out.size() < 3)
    {
        return o;
    }
    double best = 0.0;
    hull::worldLeavesOn(out.data(),
                        static_cast<int>(out.size()),
                        [&](int contents, int brush, const glm::dvec3* part, int count)
    {
        if (solidOrSky(contents))
        {
            neighbour(brush);
            return;
        }
        const double a = polygonArea(part, count);
        o.open += a;
        OpenBox ob{part[0], part[0]};
        for (int k = 1; k < count; ++k)
        {
            ob.lo = glm::min(ob.lo, part[k]);
            ob.hi = glm::max(ob.hi, part[k]);
        }
        ob.lo -= n * 0.25; // (back on the face)
        ob.hi -= n * 0.25;
        parts(ob);
        if (a > best)
        {
            best = a;
            glm::dvec3 c{0.0};
            for (int k = 0; k < count; ++k)
            {
                c += part[k];
            }
            o.openMid = c / static_cast<double>(count) - n * 0.25;
        }
    });
    return o;
}

constexpr double openAreaMin = 1.0; // (square units: a face with less open space outside it is not open)

[[nodiscard]] bool serverReady()
{
    return world() != nullptr; // (a server's map, or a remote client's replica: vr_geomod_net.cpp)
}

// ---------------------------------------------------------------------------------------------------------------------
// geomodents: the static brush entities (vr_geomod.hpp, "Static brush entities").

// The lump's static brush entities checked against the game now (main thread: before a promote's job, at setBoxes):
// an EntityList. A server's: each one's edict as it spawned (solid as a func_wall, not as a
// func_illusionary), or made static; a remote client's: an entity seen so, or a static entity of it.
[[nodiscard]] EntityList readEntities()
{
    EntityList      out;
    const qmodel_t* w    = world();
    const int       subs = w ? za::max(w->numsubmodels, 0) : 0;
    out.entKind.resize(static_cast<za::SizeT>(subs), 0);
    out.entEdict.resize(static_cast<za::SizeT>(subs), 0);
    out.worldCount = hull::worldSolidCount();
    out.brushSub.resize(static_cast<za::SizeT>(za::max(0, hull::worldSolidTotal() - out.worldCount)), 0);
    if (!w)
    {
        return out;
    }
    ensureLumpStatics();
    if (carveIndex.lumpStatics.empty())
    {
        return out;
    }
    za::Vector<za::U8> seen(static_cast<za::SizeT>(subs), 0); // (entSolid, entGhost: as the game has it)
    const auto see = [&](const char* name, const float* origin, const float* angles, int frame, int alpha, za::U8 k)
    {
        const int sub = subOfName(name);
        if (sub > 0 && sub < subs && seen[static_cast<za::SizeT>(sub)] == 0)
        {
            seen[static_cast<za::SizeT>(sub)] = atRest(origin, angles, frame, alpha) ? k : za::U8{3}; // (3: moved)
        }
    };
    if (sv.active)
    {
        const progs::ServerVm vm;
        for (int e = 1; e < qcvm->num_edicts; ++e)
        {
            const edict_t* ed  = EDICT_NUM(e);
            const int      idx = static_cast<int>(ed->v.modelindex);
            if (ed->free || idx <= 0 || idx >= MAX_MODELS || !sv.models[idx])
            {
                continue;
            }
            const int sub = subOfName(sv.models[idx]->name);
            if (sub > 0 && sub < subs && out.entEdict[static_cast<za::SizeT>(sub)] == 0)
            {
                out.entEdict[static_cast<za::SizeT>(sub)] = e;
            }
            const int solid = static_cast<int>(ed->v.solid);
            see(sv.models[idx]->name,
                ed->v.origin,
                ed->v.angles,
                static_cast<int>(ed->v.frame),
                ed->alpha,
                solid == SOLID_BSP   ? entSolid
                : solid == SOLID_NOT ? entGhost
                                     : za::U8{3});
        }
        for (const int sub : staticSubs)
        {
            if (sub > 0 && sub < subs && seen[static_cast<za::SizeT>(sub)] == 0)
            {
                seen[static_cast<za::SizeT>(sub)] = entGhost;
            }
        }
    }
    else
    {
        carveview::replicaBrushes(
            [&](const char* name, const float* origin, const float* angles, int frame, int alpha, bool ghost)
        { see(name, origin, angles, frame, alpha, ghost ? entGhost : entSolid); });
    }
    for (const StaticEntity& se : carveIndex.lumpStatics)
    {
        za::U8 k = se.model < subs ? seen[static_cast<za::SizeT>(se.model)] : za::U8{0};
        if (k == entSolid && se.ghost)
        {
            k = entGhost; // (a func_illusionary: never solid, whatever a remote client guessed)
        }
        int first = 0, count = 0;
        if ((k != entSolid && k != entGhost) || !hull::subSolids(se.model, first, count))
        {
            continue;
        }
        out.entKind[static_cast<za::SizeT>(se.model)] = k;
        for (int i = first; i < first + count; ++i)
        {
            const za::SizeT at = static_cast<za::SizeT>(i - out.worldCount);
            if (at < out.brushSub.size())
            {
                out.brushSub[at] = static_cast<za::U16>(se.model);
            }
        }
    }
    return out;
}

// The state's list made again: never while a staged promote's job reads it (stage and setBoxes drop that first).
void refreshEntities()
{
    static_cast<EntityList&>(state) = readEntities();
}

[[nodiscard]] bool lumpStaticSub(int sub)
{
    ensureLumpStatics();
    int first = 0, count = 0;
    for (const StaticEntity& se : carveIndex.lumpStatics)
    {
        if (se.model == sub)
        {
            return hull::subSolids(sub, first, count);
        }
    }
    return false;
}

[[nodiscard]] bool subCarvableNow(int sub)
{
    if (sub <= 0)
    {
        return false;
    }
    if (static_cast<za::SizeT>(sub) < state.entKind.size())
    {
        return state.entKind[static_cast<za::SizeT>(sub)] != 0;
    }
    return lumpStaticSub(sub);
}

// World brush i's model (0: the world's own; else the static brush entity's submodel, refreshEntities').
[[nodiscard]] int modelOfBrush(int i, const EntityList& ents = state)
{
    const za::SizeT at = static_cast<za::SizeT>(i - ents.worldCount);
    return i >= ents.worldCount && at < ents.brushSub.size() ? ents.brushSub[at] : 0;
}

// Submodel `sub`'s pieces are ghosts (a func_illusionary's).
[[nodiscard]] bool entityGhost(int sub, const EntityList& ents = state)
{
    return sub > 0 && static_cast<za::SizeT>(sub) < ents.entKind.size() &&
           ents.entKind[static_cast<za::SizeT>(sub)] == entGhost;
}

// World brush i is met by the collision's carve (hull::setCarved): the world's, a solid entity's (a ghost's never).
[[nodiscard]] bool collides(int i)
{
    return !entityGhost(modelOfBrush(i));
}

// The submodels whose pieces a live edict owns (serverFrame), from the pieces there are (a load, a promote).
void noteOwners()
{
    state.owned.clear();
    if (!sv.active)
    {
        return;
    }
    brushes::forEach([](const brushes::Brush& b)
    {
        const int sub = entityPieceSub(b.group);
        if (sub <= 0 || static_cast<za::SizeT>(sub) >= state.entEdict.size() ||
            state.entEdict[static_cast<za::SizeT>(sub)] <= 0)
        {
            return;
        }
        for (const int o : state.owned)
        {
            if (o == sub)
            {
                return;
            }
        }
        state.owned.pushBack(sub);
    });
}

// ---------------------------------------------------------------------------------------------------------------------
// The promoted pieces' faces: each face the texture and alignment of the world face on its plane (the surface on that
// plane whose bounds overlap the face's most); faces with none (inside the solid: the leaf's splits, the box's cuts)
// take the brush's main texture (its largest matched face's, else the nearest surface's) aligned to the world.

// A surface of model m's: its texture (null: none) (from any thread: reads the model alone).
[[nodiscard]] texture_t* texOf(const qmodel_t& m, const msurface_t& s)
{
    const int t = s.texinfo->texnum;
    return t >= 0 && t < m.numtextures ? m.textures[t] : nullptr;
}

// A world surface's texture (null: none).
[[nodiscard]] texture_t* texOf(const msurface_t& s)
{
    return texOf(*world(), s);
}

[[nodiscard]] glm::dvec3 surfNormal(const msurface_t& s, double& dist)
{
    glm::dvec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
    dist = s.plane->dist;
    if (s.flags & SURF_PLANEBACK)
    {
        n    = -n;
        dist = -dist;
    }
    return n;
}

[[nodiscard]] bool surfaceUsable(const qmodel_t& m, const msurface_t& s)
{
    return !(s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) && s.texinfo && texOf(m, s) && brushes::usableTexture(texOf(m, s));
}

// The world's usable surfaces, packed (geomodperf: the promote's lookups walked the model's surfaces, the usable test's
// texture names each time -- splitByLooks all of them for each face of each piece, 0.1-0.9 s a crater on vrstart):
// made once a map, in the model's order.
struct Surf
{
    glm::dvec3 normal{0.0}; // facing out of the solid (SURF_PLANEBACK turned)
    double     dist{0.0};
    // Keep source bounds in their native precision. Plane tests and clipping
    // still use doubles. Resolve the map-relative index only after a match.
    glm::vec3                       mins{0.f}, maxs{0.f};
    int                             surface{};
    [[nodiscard]] const msurface_t* source() const
    {
        return &world()->surfaces[surface];
    }
    int model{0}; // its model: 0 the world's own, else submodel *model's (geomodents)
};
static_assert(sizeof(Surf) <= 64);
// One immutable index per compiled map. Surface bounds originate as floats.
// Always retain source order for equal distances and coincident texture matches.
void indexSurfaces(const za::Vector<Surf>& surfaces, cells::Index& index)
{
    za::Vector<glm::vec3> lo, hi;
    lo.reserve(surfaces.size());
    hi.reserve(surfaces.size());
    for (const Surf& u : surfaces)
    {
        lo.pushBack(glm::vec3{u.mins});
        hi.pushBack(glm::vec3{u.maxs});
    }
    cells::build(index, lo, hi);
}

struct SurfTable
{
    cells::Index     index;
    const qmodel_t*  world{nullptr};
    za::Vector<Surf> usable;
};
mem::Cache<SurfTable> surfTable{"geomod surfaces", mem::MapChange}; // seat-shared: the server's world (one world)

// The world's usable surfaces, in its order, then each submodel's (geomodents: a static brush entity's pieces take its
// own; every lookup keeps to one model's) (from any thread: reads the model alone).
[[nodiscard]] za::Vector<Surf> surfacesOf(const qmodel_t* m)
{
    za::Vector<Surf> out;
    const auto       add = [&](int first, int count, int model)
    {
        for (int i = 0; i < count; ++i)
        {
            if (first + i < 0 || first + i >= m->numsurfaces)
            {
                break;
            }
            const msurface_t& s = m->surfaces[first + i];
            if (!surfaceUsable(*m, s))
            {
                continue;
            }
            Surf u;
            u.normal  = surfNormal(s, u.dist);
            u.mins    = glm::vec3{s.mins[0], s.mins[1], s.mins[2]};
            u.maxs    = glm::vec3{s.maxs[0], s.maxs[1], s.maxs[2]};
            u.surface = first + i;
            u.model   = model;
            out.pushBack(u);
        }
    };
    add(m->firstmodelsurface, m->nummodelsurfaces, 0);
    for (int k = 1; k < m->numsubmodels && m->submodels; ++k)
    {
        add(m->submodels[k].firstface, m->submodels[k].numfaces, k);
    }
    return out;
}

void ensureClassified(); // (below: prepare's job makes the surfaces too)

[[nodiscard]] const za::Vector<Surf>& usableSurfaces()
{
    if (surfTable.world != world())
    {
        ensureClassified();
    }
    SurfTable& t = surfTable;
    if (t.world != world())
    {
        t.world  = world();
        t.usable = surfacesOf(world());
        cells::ensureGrid();
        indexSurfaces(t.usable, t.index);
    }
    return t.usable;
}

// ---------------------------------------------------------------------------------------------------------------------
// The classification: which world brushes are bedrock. The map's outside is solid in hull 0 (qbsp filled the void).
// Seeds: the sky's brushes and those reaching the map's bounds (the void's own) that touch no open space. From them the
// void is flood-filled through neighbouring brushes that touch no open space (a wall's face toward a room stops it).
// Bedrock: the flooded brushes (not the sky's): every wall a room faces stays breakable, and a carve through one ends
// on the bedrock behind it. Neighbours and open space are found from each face's whole polygon pushed just outside it
// and split down the world's tree (outsideOf; geomodsquares: points sampled on it missed rooms before a big face).
//
// geomodperf: 0.8 s on vrstart, once a map -- the map's first blast's hitch. Now made on the pool as the map starts
// (prepare: the server's first frames) with the brushes' samples split between the workers, its result taken on the
// main thread (adopt) when it is first needed (waited for then if not done). The same kinds as made in one go.

// A classification's result (made on the pool: its own, the state's once adopted).
struct Kinds
{
    cells::Index       solids;
    const qmodel_t*    world{nullptr};
    za::Vector<za::U8> kind;
    int                bedrockCount = 0, skyCount = 0;
    double             ms = 0.0;
    cells::Index       index;
    za::Vector<Surf>   surfaces; // the usable surfaces (prepare's job makes them too)
};

jobs::Site          classifySite{"geomod classify"}; // seat-shared: a parallelFor site (vr_jobs_sites)
constexpr za::SizeT classifyChunk = 32; // brushes a chunk (fixed: the neighbours' order never depends on threads)

// The world's brushes classified: reads the server's world brushes (vr_hull's, built: prepare's call on the main thread
// first) and nothing else, from any thread.
[[nodiscard]] Kinds classifyWorld()
{
    const double t0 = Sys_DoubleTime();
    Kinds        r;
    r.world     = world();
    const int n = hull::worldSolidCount();
    r.kind.resize(static_cast<za::SizeT>(n), breakable);
    glm::dvec3 blo{}, bhi{};
    hull::worldSolidBox(blo, bhi);
    za::Vector<za::U8> open(static_cast<za::SizeT>(n), 0), seed(static_cast<za::SizeT>(n), 0);
    // Each chunk's brushes' neighbours (in its brushes' order) and how many each: joined in the chunks' order below.
    struct Chunk
    {
        za::Vector<int> list, count;
    };
    const za::SizeT   chunks = (static_cast<za::SizeT>(n) + classifyChunk - 1) / classifyChunk;
    za::Vector<Chunk> parts(chunks);
    jobs::parallelFor(classifySite,
                      chunks,
                      1,
                      [&](za::SizeT c0, za::SizeT c1)
    {
        for (za::SizeT c = c0; c < c1; ++c)
        {
            Chunk&    out  = parts[c];
            const int last = za::min(n, static_cast<int>((c + 1) * classifyChunk));
            for (int i = static_cast<int>(c * classifyChunk); i < last; ++i)
            {
                const za::SizeT mine     = out.list.size();
                int             contents = 0;
                glm::dvec3      lo{}, hi{};
                const auto      neighbour = [&](int j)
                {
                    if (j < 0 || j == i)
                    {
                        return;
                    }
                    for (za::SizeT k = mine; k < out.list.size(); ++k)
                    {
                        if (out.list[k] == j)
                        {
                            return;
                        }
                    }
                    out.list.pushBack(j);
                };
                (void)hull::worldSolid(i,
                                       contents,
                                       lo,
                                       hi,
                                       [&](const glm::dvec3& nrm, double, const glm::dvec3* pts, int cnt)
                {
                    const Outside o = outsideOf(nrm, pts, cnt, blo, bhi, neighbour);
                    if (o.beyond)
                    {
                        seed[static_cast<za::SizeT>(i)] = 1;
                    }
                    if (o.open >= openAreaMin)
                    {
                        open[static_cast<za::SizeT>(i)] = 1;
                    }
                });
                out.count.pushBack(static_cast<int>(out.list.size() - mine));
                if (contents == CONTENTS_SKY)
                {
                    r.kind[static_cast<za::SizeT>(i)] = skyKind;
                    seed[static_cast<za::SizeT>(i)]   = 1;
                }
                if (lo.x <= blo.x + 1.0 || lo.y <= blo.y + 1.0 || lo.z <= blo.z + 1.0 || hi.x >= bhi.x - 1.0 ||
                    hi.y >= bhi.y - 1.0 || hi.z >= bhi.z - 1.0)
                {
                    seed[static_cast<za::SizeT>(i)] = 1;
                }
                if (open[static_cast<za::SizeT>(i)] && contents != CONTENTS_SKY)
                {
                    seed[static_cast<za::SizeT>(i)] = 0; // (a wall a room faces is never the void's, whatever it reaches)
                }
            }
        }
    });
    za::Vector<int> nbStart, nbList;
    nbStart.reserve(static_cast<za::SizeT>(n) + 1);
    for (const Chunk& c : parts)
    {
        za::SizeT k = 0;
        for (const int cnt : c.count)
        {
            nbStart.pushBack(static_cast<int>(nbList.size()));
            for (int j = 0; j < cnt; ++j)
            {
                nbList.pushBack(c.list[k++]);
            }
        }
    }
    nbStart.pushBack(static_cast<int>(nbList.size()));

    // The flood: from the seeds through the brushes that touch no open space.
    za::Vector<za::U8> flooded(static_cast<za::SizeT>(n), 0);
    za::Vector<int>    queue;
    for (int i = 0; i < n; ++i)
    {
        if (seed[static_cast<za::SizeT>(i)])
        {
            flooded[static_cast<za::SizeT>(i)] = 1;
            queue.pushBack(i);
        }
    }
    for (za::SizeT q = 0; q < queue.size(); ++q)
    {
        const int x = queue[q];
        for (int k = nbStart[static_cast<za::SizeT>(x)]; k < nbStart[static_cast<za::SizeT>(x) + 1]; ++k)
        {
            const int y = nbList[static_cast<za::SizeT>(k)];
            if (!flooded[static_cast<za::SizeT>(y)] && !open[static_cast<za::SizeT>(y)])
            {
                flooded[static_cast<za::SizeT>(y)] = 1;
                queue.pushBack(y);
            }
        }
    }
    for (int i = 0; i < n; ++i)
    {
        za::U8& k = r.kind[static_cast<za::SizeT>(i)];
        if (k == skyKind)
        {
            ++r.skyCount;
            continue;
        }
        if (flooded[static_cast<za::SizeT>(i)])
        {
            k = bedrock;
            ++r.bedrockCount;
        }
    }
    r.ms = (Sys_DoubleTime() - t0) * 1000.0;
    return r;
}

// The classification on its way (prepare), for its world.
struct Preparing
{
    jobs::Future<Kinds> job;
};
Preparing preparing; // seat-shared: the server's world (one world)

void adopt(Kinds&& k)
{
    if (k.world != world() || k.kind.size() != static_cast<za::SizeT>(hull::worldSolidCount()))
    {
        return; // (another world's: made again below)
    }
    state.solids       = ZA_MOVE(k.solids);
    state.kind         = ZA_MOVE(k.kind);
    state.bedrockCount = k.bedrockCount;
    state.skyCount     = k.skyCount;
    state.classifyMs   = k.ms;
    if (!k.surfaces.empty())
    {
        SurfTable& t = surfTable;
        t.world      = k.world;
        t.usable     = ZA_MOVE(k.surfaces);
        t.index      = ZA_MOVE(k.index);
    }
}

void ensureClassified()
{
    if (preparing.job.valid())
    {
        QVR_CARVE_PERF(Classify); // (the wait, if it is not done: the map's first blast came early)
        adopt(preparing.job.get());
    }
    if (state.kind.size() != static_cast<za::SizeT>(hull::worldSolidCount()) || state.kind.empty())
    {
        QVR_CARVE_PERF(Classify);
        adopt(classifyWorld());
    }
}

// The classification (and the usable surfaces) made on the pool, if not yet made nor on its way.
void startClassify()
{
    if (preparing.job.valid() || !state.kind.empty() || !serverReady() || hull::worldSolidCount() <= 0)
    {
        return; // (worldSolidCount: the world's brushes built here, on the main thread, before the job reads them)
    }
    cells::ensureGrid();
    (void)brushes::defaultTexture(); // Build the map's texture cache before the first explosion.
    preparing.job = jobs::async([]
    {
        Kinds k    = classifyWorld();
        k.surfaces = surfacesOf(k.world);
        indexSurfaces(k.surfaces, k.index);
        hull::indexWorldSolids(k.solids);
        return k;
    });
}

// The job joined, its result dropped (the server's world reset: another map's comes).
void dropClassify()
{
    if (preparing.job.valid())
    {
        (void)preparing.job.get();
    }
}

// A promote's usable world surfaces near its box (geomodX: surfaceOn walked all of the map's for each face, ~1 ms a
// world brush met -- a rocket crater's promote took 7-40 ms); not set outside a promote: all of them.
struct NearSurfaces
{
    za::Vector<Surf> list; // in the model's order
    bool             set{false};
};
NearSurfaces nearSurfaces; // seat-shared: the server's promote (one world)

// A promote's scope: the usable surfaces within 16 units of lo..hi listed (a face of a piece clipped to the box lies
// on one of them, if on any), unlisted at its end.
// (geomodperf3: set while a staged promote's job runs: stage .. advance)
void nearScope(const glm::dvec3& lo, const glm::dvec3& hi)
{
    nearSurfaces.list.clear();
    const auto& surfaces = usableSurfaces();
    const auto  add      = [&](const Surf& u)
    {
        if (u.mins.x <= hi.x + 16.0 && u.maxs.x >= lo.x - 16.0 && u.mins.y <= hi.y + 16.0 && u.maxs.y >= lo.y - 16.0 &&
            u.mins.z <= hi.z + 16.0 && u.maxs.z >= lo.z - 16.0)
        {
            nearSurfaces.list.pushBack(u);
        }
    };
    if (surfTable.index.valid())
    {
        za::Vector<za::U32> hits;
        cells::listIn(surfTable.index, glm::vec3{lo - 16.0}, glm::vec3{hi + 16.0}, hits);
        for (const auto i : hits)
            add(surfaces[i]);
    }
    else
        for (const Surf& u : surfaces)
            add(u);
    nearSurfaces.set = true;
}

void nearUnscope()
{
    nearSurfaces.set = false;
}

// The surfaces a lookup walks: the promote's near ones, else all usable ones.
[[nodiscard]] const za::Vector<Surf>& lookupSurfaces()
{
    return nearSurfaces.set ? nearSurfaces.list : usableSurfaces();
}

// geomodsquares: the area a face's polygon (pts, cnt) shares with world surface u (on the same plane, convex): the face
// clipped by each of the surface's edges. The bounding boxes compared before were wrong twice: on an axis-aligned
// plane a box is flat, so the overlap's `o <= 0` threw every axis-aligned surface out (the face then took the brush's
// one fallback texture: e2m1's floor plate square), and a slanted surface's box covers faces it never touches.
[[nodiscard]] double sharedArea(const glm::dvec3* pts, int cnt, const Surf& u)
{
    glm::dvec3 flo{1e30}, fhi{-1e30};
    for (int k = 0; k < cnt; ++k)
    {
        flo = glm::min(flo, pts[k]);
        fhi = glm::max(fhi, pts[k]);
    }
    for (int a = 0; a < 3; ++a)
    {
        if (fhi[a] < u.mins[a] - 0.5 || flo[a] > u.maxs[a] + 0.5)
        {
            return 0.0;
        }
    }
    const qmodel_t*                 m = world();
    const msurface_t&               s = m->surfaces[u.surface];
    za::SmallVector<glm::dvec3, 16> poly;
    for (int k = 0; k < s.numedges; ++k)
    {
        const int    e = m->surfedges[s.firstedge + k];
        const float* v = m->vertexes[e >= 0 ? m->edges[e].v[0] : m->edges[-e].v[1]].position;
        poly.pushBack(glm::dvec3{v[0], v[1], v[2]});
    }
    glm::dvec3 turn{0.0}; // (the winding's own normal: its edges' inside is to its left about it)
    for (za::SizeT k = 2; k < poly.size(); ++k)
    {
        turn += glm::cross(poly[k - 1] - poly[0], poly[k] - poly[0]);
    }
    brushes::detail::Winding w;
    for (int k = 0; k < cnt; ++k)
    {
        w.pushBack(pts[k]);
    }
    for (za::SizeT k = 0; k < poly.size() && w.size() >= 3; ++k)
    {
        const glm::dvec3 a = poly[k], b = poly[(k + 1) % poly.size()];
        glm::dvec3       out = glm::cross(b - a, turn); // (outward from the surface's edge)
        const double     len = glm::length(out);
        if (len < 1e-9)
        {
            continue;
        }
        out /= len;
        brushes::detail::clipWinding(w, out, glm::dot(out, a));
    }
    return w.size() >= 3 ? polygonArea(w.data(), static_cast<int>(w.size())) : 0.0;
}

// The world surface a face (plane n, d; its polygon pts, cnt) lies on: the one on its plane it shares most area with;
// null: none (a face inside the solid). (model: the surfaces of that model alone, Surf::model)
[[nodiscard]] const msurface_t* surfaceOn(const glm::dvec3& n, double d, const glm::dvec3* pts, int cnt, int model)
{
    const msurface_t* best = nullptr;
    double            most = 0.01; // (a face touching a surface along an edge shares none)
    for (const Surf& u : lookupSurfaces())
    {
        if (u.model != model || glm::dot(u.normal, n) < 0.999 || za::abs(u.dist - d) > 0.1)
        {
            continue;
        }
        const double area = sharedArea(pts, cnt, u);
        if (area > most)
        {
            most = area;
            best = u.source();
        }
    }
    return best;
}

[[nodiscard]] const msurface_t* nearestSurface(const glm::dvec3& p, int model)
{
    const msurface_t* best     = nullptr;
    double            near     = 1e30;
    const auto&       surfaces = usableSurfaces();
    const auto        consider = [&](const Surf& u)
    {
        if (u.model != model)
        {
            return;
        }
        const double d = glm::length(glm::clamp(p, glm::dvec3{u.mins}, glm::dvec3{u.maxs}) - p);
        if (d < near)
        {
            near = d;
            best = u.source();
        }
    };
    // A hit strictly inside the search radius beats every surface outside the cube.
    // Retry in original order if the nearest candidate is only in a corner of it.
    if (surfTable.index.valid())
    {
        constexpr double    reach = 128.0;
        za::Vector<za::U32> hits;
        cells::listIn(surfTable.index, glm::vec3{p - reach}, glm::vec3{p + reach}, hits);
        for (const auto i : hits)
            consider(surfaces[i]);
        if (near < reach)
            return best;
        near = 1e30;
    }
    for (const Surf& u : surfaces)
        consider(u);
    return best;
}

void alignTo(brushes::Face& f, const msurface_t& s)
{
    q_strlcpy(f.texture, texOf(s)->name, sizeof(f.texture));
    for (int k = 0; k < 2; ++k)
    {
        const float*     v = s.texinfo->vecs[k];
        const glm::dvec3 axis{v[0], v[1], v[2]};
        const double     len             = za::max(glm::length(axis), 1e-9);
        (k == 0 ? f.uAxis : f.vAxis)     = axis / len;
        (k == 0 ? f.scaleU : f.scaleV)   = 1.0 / len;
        (k == 0 ? f.uOffset : f.vOffset) = v[3];
    }
    f.rotation = 0.0;
}

// A world brush as a runtime brush (its faces with area, textured as the world's); `tex` set to its main texture.
// False: it has no faces, or it is a sliver (geomodbridge: a leaf of no volume, or one under 4 faces with area -- the
// rest dropped as areas of nothing -- bounds nothing: clipped to the carve's box it became the whole box below its one
// face; vrstart's bridge, a flat leaf under a plank, grew a cube of planks where the rocket hit).
bool worldBrush(int i, int model, brushes::Brush& out, int& contents, char (&tex)[16])
{
    out = brushes::Brush{};
    za::Vector<za::U8> matched;
    double             mainArea = -1.0;
    tex[0]                      = '\0';
    glm::dvec3 lo{}, hi{};
    if (!hull::worldSolid(i,
                          contents,
                          lo,
                          hi,
                          [&](const glm::dvec3& n, double d, const glm::dvec3* pts, int cnt)
    {
        brushes::Face f;
        f.normal            = n;
        f.dist              = d;
        const msurface_t* s = surfaceOn(n, d, pts, cnt, model);
        if (s)
        {
            alignTo(f, *s);
            const double area = polygonArea(pts, cnt);
            if (area > mainArea)
            {
                mainArea = area;
                q_strlcpy(tex, f.texture, sizeof(tex));
            }
        }
        matched.pushBack(s ? 1 : 0);
        out.faces.pushBack(f);
    }) ||
        out.faces.size() < 4 || hi.x - lo.x < brushes::minExtent || hi.y - lo.y < brushes::minExtent ||
        hi.z - lo.z < brushes::minExtent)
    {
        return false; // (no faces; or a sliver: geomodbridge, above)
    }
    if (!tex[0])
    {
        const msurface_t* s = nearestSurface((lo + hi) * 0.5, model);
        q_strlcpy(tex, s ? texOf(*s)->name : brushes::defaultTexture(), sizeof(tex));
    }
    for (za::SizeT k = 0; k < out.faces.size(); ++k)
    {
        if (!matched[k])
        {
            q_strlcpy(out.faces[k].texture, tex, sizeof(out.faces[k].texture));
            brushes::defaultAlignment(out.faces[k]);
        }
    }
    return true;
}

// Two world surfaces drawn alike: the same texture, the same alignment.
[[nodiscard]] bool sameLook(const msurface_t& a, const msurface_t& b)
{
    if (texOf(a) != texOf(b))
    {
        return false;
    }
    for (int k = 0; k < 2; ++k)
    {
        for (int e = 0; e < 4; ++e)
        {
            if (za::abs(a.texinfo->vecs[k][e] - b.texinfo->vecs[k][e]) > 1e-3f)
            {
                return false;
            }
        }
    }
    return true;
}

// A promoted piece's faces each over one look of the world's: a face over world surfaces drawn differently (two map
// brushes' faces in one leaf, a pillar's two textures) is cut along an edge of theirs that crosses it, again until
// none does (geomodB: "their texture changes" -- the whole face took one surface's). Each part's faces then textured
// again (textureFaces). Depth 6 at most; a part left with two looks keeps its largest's.
void splitByLooks(const brushes::Brush& b, const char* tex, za::Vector<brushes::Brush>& out, int depth, int model)
{
    const qmodel_t* m     = world();
    bool            split = false;
    brushes::Brush  sides[2];
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        if (split || depth >= 6 || cnt < 3)
        {
            return;
        }
        const brushes::Face&    f     = b.faces[static_cast<za::SizeT>(face)];
        const msurface_t*       first = nullptr;
        const za::Vector<Surf>& near  = lookupSurfaces(); // (a piece within the promote's box: its near ones)
        for (za::SizeT i = 0; i < near.size() && !split; ++i)
        {
            const Surf& u = near[i];
            if (u.model != model || glm::dot(u.normal, f.normal) < 0.999 || za::abs(u.dist - f.dist) > 0.1)
            {
                continue;
            }
            const msurface_t& s = *u.source();
            if (sharedArea(pts, cnt, u) < 0.25)
            {
                continue; // (not over this face: geomodsquares, its polygon's, not its box's)
            }
            if (!first)
            {
                first = &s;
                continue;
            }
            if (sameLook(*first, s))
            {
                continue;
            }
            // (another look over this face: an edge of either crossing it cuts the piece)
            for (const msurface_t* e : {first, &s})
            {
                for (int k = 0; k < e->numedges && !split; ++k)
                {
                    const int i0 = m->surfedges[e->firstedge + k], i1 = m->surfedges[e->firstedge + (k + 1) % e->numedges];
                    const float*     va = m->vertexes[i0 >= 0 ? m->edges[i0].v[0] : m->edges[-i0].v[1]].position;
                    const float*     vb = m->vertexes[i1 >= 0 ? m->edges[i1].v[0] : m->edges[-i1].v[1]].position;
                    const glm::dvec3 a{va[0], va[1], va[2]}, bb{vb[0], vb[1], vb[2]};
                    glm::dvec3       n = glm::cross(bb - a, f.normal);
                    if (glm::length(n) < 1e-6)
                    {
                        continue;
                    }
                    n               = glm::normalize(n);
                    const double d  = glm::dot(n, a);
                    double       lo = 1e30, hi = -1e30;
                    for (int q = 0; q < cnt; ++q)
                    {
                        lo = za::min(lo, glm::dot(n, pts[q]) - d);
                        hi = za::max(hi, glm::dot(n, pts[q]) - d);
                    }
                    if (lo < -1.0 && hi > 1.0)
                    {
                        sides[0] = deform::clipKeepInside(b, n, d, tex, nullptr, &sides[1]);
                        glm::dvec3 l0{}, h0{}, l1{}, h1{};
                        split = sides[0].faces.size() >= 4 && sides[1].faces.size() >= 4 &&
                                brushes::bounds(sides[0], l0, h0) && brushes::bounds(sides[1], l1, h1);
                    }
                }
            }
        }
    });
    if (!split)
    {
        out.pushBack(b);
        return;
    }
    splitByLooks(sides[0], tex, out, depth + 1, model);
    splitByLooks(sides[1], tex, out, depth + 1, model);
}

// A part's faces textured again from the world's surfaces on their planes (worldBrush's rule, by the part's own face
// polygons: after splitByLooks each lies over one look). Faces over none keep what they had.
void textureFaces(brushes::Brush& b, int model)
{
    za::Vector<brushes::Face> faces = b.faces;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        brushes::Face& f = faces[static_cast<za::SizeT>(face)];
        if (const msurface_t* s = surfaceOn(f.normal, f.dist, pts, cnt, model))
        {
            alignTo(f, *s);
        }
    });
    b.faces = faces;
}

[[nodiscard]] za::Vector<deform::FacetPlane> boxFacets(const glm::dvec3& lo, const glm::dvec3& hi)
{
    za::Vector<deform::FacetPlane> f;
    for (int axis = 0; axis < 3; ++axis)
    {
        for (int s = 0; s < 2; ++s)
        {
            deform::FacetPlane p;
            p.n       = glm::dvec3{0.0};
            p.n[axis] = s ? 1.0 : -1.0;
            p.d       = s ? hi[axis] : -lo[axis];
            f.pushBack(p);
        }
    }
    return f;
}

// geomodvoid: the map's box (the world model's bounds: every brush of the map inside it, every room). Nothing outside
// it is ever carved: the world's pieces are promoted within it alone, and a region's part outside it is made bedrock
// (outsidePieces), whatever world brush is there or none (the recovered brushes stop 64 units out: past them a carve
// emptied the void's own leaf, and a tunnel through a breakable leaf reaching the map's edge opened onto nothing).
// False: no world.
bool mapBox(glm::dvec3& lo, glm::dvec3& hi)
{
    const qmodel_t* m = world();
    if (!m || m->numsubmodels <= 0 || !m->submodels)
    {
        return false;
    }
    const dmodel_t& w = m->submodels[0];
    lo                = glm::dvec3{w.mins[0], w.mins[1], w.mins[2]};
    hi                = glm::dvec3{w.maxs[0], w.maxs[1], w.maxs[2]};
    return true;
}

// Brush `b` less the earlier boxes (what they promoted is there already: the regions compose) into `out`.
void lessEarlierBoxes(const brushes::Brush& b, const char* tex, za::Vector<brushes::Brush>& out)
{
    glm::dvec3 plo{}, phi{};
    out.clear();
    out.pushBack(b);
    if (!brushes::bounds(b, plo, phi))
    {
        return;
    }
    za::Vector<brushes::Brush> next;
    for (za::SizeT k = 0; k + 1 < carveIndex.boxes.size(); k += 2)
    {
        if (!overlaps(plo, phi, carveIndex.boxes[k], carveIndex.boxes[k + 1]))
        {
            continue;
        }
        const za::Vector<deform::FacetPlane> facets = boxFacets(carveIndex.boxes[k], carveIndex.boxes[k + 1]);
        next.clear();
        for (const brushes::Brush& part : out)
        {
            for (const brushes::Brush& piece : deform::decomposeChunk(part, facets, tex))
            {
                next.pushBack(piece);
            }
        }
        out = next;
    }
}

// The bedrock lo..hi holds outside the map's box (each face `rockTex`, world-aligned; less the earlier boxes) into
// `out`: the region less the map's box as slabs, one each side it passes. How many.
int outsidePieces(const glm::dvec3& lo, const glm::dvec3& hi, const char* rockTex, za::Vector<brushes::Brush>& out)
{
    glm::dvec3 mlo{}, mhi{};
    if (!mapBox(mlo, mhi))
    {
        return 0;
    }
    const za::SizeT            before = out.size();
    glm::dvec3                 rlo = lo, rhi = hi; // (what is left to cut slabs from)
    za::Vector<brushes::Brush> parts;
    const auto                 slab = [&](const glm::dvec3& slo, const glm::dvec3& shi)
    {
        if (shi.x - slo.x < 0.5 || shi.y - slo.y < 0.5 || shi.z - slo.z < 0.5)
        {
            return;
        }
        lessEarlierBoxes(brushes::box(slo, shi, rockTex), rockTex, parts);
        for (brushes::Brush& piece : parts)
        {
            for (brushes::Face& f : piece.faces)
            {
                q_strlcpy(f.texture, rockTex, sizeof(f.texture));
                brushes::defaultAlignment(f);
            }
            piece.group = bedrockGroup;
            out.pushBack(ZA_MOVE(piece));
        }
    };
    for (int a = 0; a < 3; ++a)
    {
        if (rlo[a] < mlo[a])
        {
            glm::dvec3 shi = rhi;
            shi[a]         = za::min(mlo[a], rhi[a]);
            slab(rlo, shi);
            rlo[a] = za::min(mlo[a], rhi[a]);
        }
        if (rhi[a] > mhi[a])
        {
            glm::dvec3 slo = rlo;
            slo[a]         = za::max(mhi[a], rlo[a]);
            slab(slo, rhi);
            rhi[a] = za::max(mhi[a], rlo[a]);
        }
    }
    return static_cast<int>(out.size() - before);
}

// The world brushes meeting a box (the sky's left out): promoted there.
void brushesIn(const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<int>& out, const EntityList& ents = state)
{
    // The world's brushes come first, then the static entities'. The hull already knows
    // each leaf's contents. Rebuilding every face here just to reject sky is expensive
    // on detailed submodels, and happens both in flight and on the impact tick.
    hull::worldSolidsMeeting(lo,
                             hi,
                             [&](int i, int contents)
    {
        if (i < ents.worldCount)
        {
            if (state.kind[static_cast<za::SizeT>(i)] != skyKind)
                out.pushBack(i);
            return;
        }
        const auto sub = static_cast<za::SizeT>(i - ents.worldCount);
        if (contents == CONTENTS_SOLID && sub < ents.brushSub.size() && ents.brushSub[sub])
            out.pushBack(i);
    },
                             &state.solids);
}

// worldcells: the boxes in the cells' index (vr_worldcells.hpp: by box number + 1). A box added at the end: its cells
// changed; else (a load's or a replica's boxes) all of them placed again and every cell changed.
void syncBoxCells()
{
    cells::ensureGrid();
    cells::DynIndex& d  = cells::boxIndex();
    const int        n  = static_cast<int>(carveIndex.boxes.size() / 2);
    const auto       lo = [](int i) { return glm::vec3{carveIndex.boxes[static_cast<za::SizeT>(i) * 2]}; };
    const auto       hi = [](int i) { return glm::vec3{carveIndex.boxes[static_cast<za::SizeT>(i) * 2 + 1]}; };
    if (cellBoxes >= 0 && n == cellBoxes + 1 && d.world == cells::grid().world)
    {
        cells::place(d, n, lo(n - 1), hi(n - 1));
        cells::changed(lo(n - 1), hi(n - 1), cells::KindBox);
    }
    else if (n != cellBoxes || d.world != cells::grid().world)
    {
        cells::clear(d);
        for (int i = 0; i < n; ++i)
        {
            cells::place(d, i + 1, lo(i), hi(i));
        }
        cells::changedAll();
    }
    cellBoxes = n;
}

// The collision's view of the carve: every promoted brush less every box.
void syncHull()
{
    hull::setCarved(carveIndex.promoted, carveIndex.boxes);
    syncBoxCells();
    ++carveIndex.version;
}

void addPromoted(int i)
{
    if (!collides(i))
    {
        return; // (a ghost's brush: its entity is never solid, nothing to carve out of its collision)
    }
    for (const int p : carveIndex.promoted)
    {
        if (p == i)
        {
            return;
        }
    }
    carveIndex.promoted.pushBack(i);
}

// ---------------------------------------------------------------------------------------------------------------------
// geomodprotect (vr_geomod.hpp, "Protected progression"): a breakable brush's part in a zone split into its surface
// layer (breakable) and its reinforced core (coreGroup).

// A face's layer where only part of it is open: behind each open part (its box grown by the depth), the depth deep.
struct PartLayer
{
    glm::dvec3 n{0.0};
    double     d{0.0};
    glm::dvec3 lo{0.0}, hi{0.0};
};

// World brush i's faces mostly toward open space (outsideOf: more than half of each open) as planes, the faces open
// only in part as their open parts' layers (`partial`, when given), and whether the wall is thin (open space again
// within twice `depth` straight in from the middle of one's open part). Pure data.
void openFaces(int i, double depth, za::Vector<deform::FacetPlane>& out, bool& thin, za::Vector<PartLayer>* partial = nullptr)
{
    out.clear();
    thin = false;
    if (partial)
    {
        partial->clear();
    }
    glm::dvec3 blo{}, bhi{};
    hull::worldSolidBox(blo, bhi);
    int        contents = 0;
    glm::dvec3 lo{}, hi{};
    (void)hull::worldSolid(i,
                           contents,
                           lo,
                           hi,
                           [&](const glm::dvec3& nrm, double d, const glm::dvec3* pts, int cnt)
    {
        // (geomodsquares: a face open only in part, its layer only behind its open parts: e1m2's lift shaft, its wall's
        // back brush open in strips either side of the front one, pushed in as a whole plane took the core away behind
        // the front brush too -- the hole 20 deep where the depth is 12)
        za::Vector<OpenBox> boxes;
        const Outside o = outsideOf(nrm, pts, cnt, blo, bhi, [](int) {}, [&](const OpenBox& b) { boxes.pushBack(b); });
        if (o.open < openAreaMin)
        {
            return;
        }
        if (2.0 * o.open > o.area)
        {
            deform::FacetPlane f;
            f.n = nrm;
            f.d = d;
            out.pushBack(f);
        }
        else if (partial)
        {
            for (const OpenBox& b : boxes)
            {
                partial->pushBack(PartLayer{nrm, d, b.lo - depth, b.hi + depth});
            }
        }
        // Thin: from the middle of its open part straight in, open space again within twice the depth (the wall's other
        // side, whatever leaves the wall is split into).
        for (double s = 1.0; !thin && s <= 2.0 * depth + 1.0; s += 1.0)
        {
            const glm::dvec3 p  = o.openMid - nrm * s;
            int              cc = 0;
            (void)hull::worldSolidAt(p, cc);
            thin = !solidOrSky(cc);
        }
    });
}

// A convex brush with volume (not a sliver).
[[nodiscard]] bool solidPiece(const brushes::Brush& b)
{
    glm::dvec3 lo{}, hi{};
    return b.faces.size() >= 4 && brushes::bounds(b, lo, hi) && hi.x - lo.x >= 0.25 && hi.y - lo.y >= 0.25 &&
           hi.z - lo.z >= 0.25;
}

// The depth the whole brush's open faces are pushed in by for its core: `depth`; a thin wall's (open space behind it
// within twice the depth) halved until a core is left, 0 when none is (the whole brush is core); -1: no core (a brush
// along the surface of a thick wall: all of it within the depth of it, the core behind it).
[[nodiscard]] double coreDepthOf(const brushes::Brush&                 whole,
                                 const za::Vector<deform::FacetPlane>& open,
                                 bool                                  thin,
                                 double                                depth,
                                 const char*                           tex)
{
    for (double dep = depth; dep >= 1.0; dep *= 0.5)
    {
        brushes::Brush b = whole;
        for (const deform::FacetPlane& f : open)
        {
            b = deform::clipKeepInside(b, f.n, f.d - dep, tex);
            if (b.faces.empty())
            {
                break;
            }
        }
        if (solidPiece(b))
        {
            return dep;
        }
        if (!thin)
        {
            return -1.0;
        }
    }
    return 0.0;
}

// Core piece `c` less the partly open faces' layers (`dep` deep behind each open part): the layers' parts breakable,
// the rest core, appended to `out`/`outCore`. A split the numbers broke keeps the piece whole, core.
void lessLayers(brushes::Brush               c,
                const za::Vector<PartLayer>& partial,
                double                       dep,
                const char*                  tex,
                za::Vector<brushes::Brush>&  out,
                za::Vector<za::U8>&          outCore)
{
    za::Vector<brushes::Brush> cores, next;
    cores.pushBack(ZA_MOVE(c));
    for (const PartLayer& l : partial)
    {
        za::Vector<deform::FacetPlane> facets = boxFacets(l.lo, l.hi);
        deform::FacetPlane             back;
        back.n = -l.n;
        back.d = -(l.d - dep);
        facets.pushBack(back);
        next.clear();
        for (brushes::Brush& k : cores)
        {
            glm::dvec3 klo{}, khi{};
            if (!brushes::bounds(k, klo, khi) || !overlaps(klo, khi, l.lo, l.hi))
            {
                next.pushBack(ZA_MOVE(k));
                continue;
            }
            brushes::Brush in = k;
            for (const deform::FacetPlane& f : facets)
            {
                in = deform::clipKeepInside(in, f.n, f.d, tex);
                if (in.faces.empty())
                {
                    break;
                }
            }
            if (!solidPiece(in))
            {
                next.pushBack(ZA_MOVE(k));
                continue;
            }
            za::Vector<brushes::Brush> rests  = deform::decomposeChunk(k, facets, tex);
            bool                       broken = brushes::invalid(in) != nullptr;
            for (const brushes::Brush& rest : rests)
            {
                broken = broken || brushes::invalid(rest) != nullptr;
            }
            if (broken)
            {
                next.pushBack(ZA_MOVE(k));
                continue;
            }
            out.pushBack(ZA_MOVE(in));
            outCore.pushBack(0);
            for (brushes::Brush& rest : rests)
            {
                if (solidPiece(rest))
                {
                    next.pushBack(ZA_MOVE(rest));
                }
            }
        }
        cores.swap(next);
    }
    for (brushes::Brush& k : cores)
    {
        out.pushBack(ZA_MOVE(k));
        outCore.pushBack(1);
    }
}

// The parts of world brush i (`whole`, its pieces so far `parts`) split where the zones reach: each part's core
// (inside a zone and deeper than the depth under the brush's open faces) apart from the rest; `core[k]` says which.
void splitCores(int                             i,
                const brushes::Brush&           whole,
                const char*                     tex,
                za::Vector<brushes::Brush>&     parts,
                za::Vector<za::U8>&             core,
                za::Vector<deform::FacetPlane>& open)
{
    core.clear();
    core.resize(parts.size(), 0);
    open.clear();
    glm::dvec3 wlo{}, whi{};
    if (state.zones.empty() || !brushes::bounds(whole, wlo, whi))
    {
        return;
    }
    bool near = false;
    for (const ProtectZone& z : state.zones)
    {
        near = near || overlaps(wlo, whi, z.lo, z.hi);
    }
    if (!near)
    {
        return;
    }
    bool                  thin = false;
    za::Vector<PartLayer> partial;
    openFaces(i, state.coreDepth, open, thin, &partial);
    const double dep = coreDepthOf(whole, open, thin, state.coreDepth, tex);
    if (dep < 0.0)
    {
        return;
    }
    za::Vector<brushes::Brush> next;
    za::Vector<za::U8>         nextCore;
    for (const ProtectZone& z : state.zones)
    {
        if (!overlaps(wlo, whi, z.lo, z.hi))
        {
            continue;
        }
        za::Vector<deform::FacetPlane> facets = boxFacets(z.lo, z.hi);
        for (const deform::FacetPlane& f : open)
        {
            deform::FacetPlane in = f;
            in.d -= dep;
            facets.pushBack(in);
        }
        next.clear();
        nextCore.clear();
        for (za::SizeT k = 0; k < parts.size(); ++k)
        {
            glm::dvec3 plo{}, phi{};
            if (core[k] || !brushes::bounds(parts[k], plo, phi) || !overlaps(plo, phi, z.lo, z.hi))
            {
                next.pushBack(parts[k]);
                nextCore.pushBack(core[k]);
                continue;
            }
            brushes::Brush c = parts[k];
            for (const deform::FacetPlane& f : facets)
            {
                c = deform::clipKeepInside(c, f.n, f.d, tex);
                if (c.faces.empty())
                {
                    break;
                }
            }
            if (!solidPiece(c))
            {
                next.pushBack(parts[k]);
                nextCore.pushBack(0);
                continue;
            }
            // (geomodwaterfix) A split the cut's numbers broke (a piece that lost a face, unbounded: vrstart's big
            // floor brushes by its buttons) would refuse the whole carve: the part kept whole instead, all of it core.
            za::Vector<brushes::Brush> rests  = deform::decomposeChunk(parts[k], facets, tex);
            bool                       broken = brushes::invalid(c) != nullptr;
            for (const brushes::Brush& rest : rests)
            {
                broken = broken || brushes::invalid(rest) != nullptr;
            }
            if (broken)
            {
                next.pushBack(parts[k]);
                nextCore.pushBack(1);
                continue;
            }
            for (brushes::Brush& rest : rests)
            {
                next.pushBack(ZA_MOVE(rest));
                nextCore.pushBack(0);
            }
            lessLayers(c, partial, dep, tex, next, nextCore);
        }
        parts = next;
        core  = nextCore;
    }
}

// A core piece's look: every face the core's (world-aligned), but one that is the map's surface as it was -- on the
// brush's own open face (a wall too thin for a layer), or with open space outside most of it (a face on no open face's
// plane: outsideOf over the piece's own face).
void coreLook(brushes::Brush& piece, const za::Vector<deform::FacetPlane>& open)
{
    glm::dvec3 blo{}, bhi{};
    hull::worldSolidBox(blo, bhi);
    za::Vector<za::U8> surface(piece.faces.size(), 0);
    for (za::SizeT k = 0; k < piece.faces.size(); ++k)
    {
        const brushes::Face& f = piece.faces[k];
        for (const deform::FacetPlane& o : open)
        {
            surface[k] = surface[k] || (glm::dot(o.n, f.normal) > 0.9999 && za::abs(o.d - f.dist) < 0.01);
        }
    }
    brushes::forEachPolygon(piece,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        za::U8& s = surface[static_cast<za::SizeT>(face)];
        if (s || cnt < 3)
        {
            return;
        }
        const Outside o = outsideOf(piece.faces[static_cast<za::SizeT>(face)].normal, pts, cnt, blo, bhi, [](int) {});
        s = o.open >= openAreaMin && 2.0 * o.open > o.area ? 1 : 0; // (most of it open: not one touching it at an edge)
    });
    for (za::SizeT k = 0; k < piece.faces.size(); ++k)
    {
        if (!surface[k])
        {
            q_strlcpy(piece.faces[k].texture, coreName, sizeof(piece.faces[k].texture));
            brushes::defaultAlignment(piece.faces[k]);
        }
    }
}

// World brush i's pieces inside lo..hi (clipped to the box and the map's, split by the world's looks, less the earlier
// boxes, split at the protected zones' cores, fitted to a brush's planes) into `out`; how many of them are bedrock.
// A negative result refuses the entire promotion. Pure data on the promotion pool.
int piecesOf(int                         i,
             const EntityList&           ents,
             bool                        insides,
             const glm::dvec3&           lo,
             const glm::dvec3&           hi,
             const char*                 rockTex,
             za::Vector<brushes::Brush>& out)
{
    brushes::Brush b;
    int            contents = 0;
    char           tex[16]{};
    int            rocks = 0;
    const int      model = modelOfBrush(i, ents); // (geomodents: 0 the world's, else a static brush entity's)
    if (!worldBrush(i, model, b, contents, tex))
    {
        return 0;
    }
    const brushes::Brush whole = b; // (geomodprotect: its open faces, its core's depth)
    // Every face cut inside the solid below (the box's, the looks' and the fit's splits, the earlier boxes', the core's
    // layer) the main texture's inside (geomodinsides: insideTexture; the wall's own faces keep theirs).
    const char* inner = insideTexture(tex, insides);
    // Clipped to the box and the map's box (outside it: outsidePieces' bedrock).
    glm::dvec3 clo = lo, chi = hi, mlo{}, mhi{};
    if (mapBox(mlo, mhi))
    {
        clo = glm::max(clo, mlo);
        chi = glm::min(chi, mhi);
    }
    if (hull::worldSolidBounds(i, mlo, mhi)) // (geomodbridge: and to the brush's own bounds, a unit out -- a brush open
    {                                        // on a side, a face of it lost, never grows to the carve's box)
        clo = glm::max(clo, mlo - glm::dvec3{1.0});
        chi = glm::min(chi, mhi + glm::dvec3{1.0});
    }
    if (clo.x >= chi.x || clo.y >= chi.y || clo.z >= chi.z)
    {
        return 0;
    }
    for (const deform::FacetPlane& f : boxFacets(clo, chi))
    {
        b = deform::clipKeepInside(b, f.n, f.d, inner);
        if (b.faces.empty())
        {
            break;
        }
    }
    glm::dvec3 plo{}, phi{};
    if (b.faces.size() < 4 || !brushes::bounds(b, plo, phi))
    {
        return 0; // (it only touched the box, or a sliver)
    }
    // Each face over one look of the world's (splitByLooks), then less what earlier boxes promoted already (the
    // regions compose).
    za::Vector<brushes::Brush> looks, parts, less;
    splitByLooks(b, inner, looks, 0, model);
    for (brushes::Brush& look : looks)
    {
        textureFaces(look, model);
        lessEarlierBoxes(look, inner, less);
        for (brushes::Brush& piece : less)
        {
            parts.pushBack(ZA_MOVE(piece));
        }
    }
    // (an entity's brush is never bedrock: it stands in a room, the void's flood never reaches it)
    const bool                     rock     = model == 0 && state.kind[static_cast<za::SizeT>(i)] == bedrock;
    const char*                    rockLook = rock ? rockTex : nullptr; // (geomodC: every bedrock face one dark rock)
    za::Vector<za::U8>             cores;
    za::Vector<deform::FacetPlane> open;
    if (!rock)
    {
        splitCores(i, whole, inner, parts, cores, open);
    }
    for (za::SizeT p = 0; p < parts.size(); ++p)
    {
        const brushes::Brush&      part   = parts[p];
        const bool                 isCore = p < cores.size() && cores[p];
        za::Vector<brushes::Brush> fitted;
        if (!deform::fitFaces(part, inner, fitted))
            return -1;
        for (brushes::Brush& piece : fitted)
        {
            // The main texture's face first: the carve's cut faces take faces[0]'s (vr_deform.cpp carve).
            for (za::SizeT k = 1; k < piece.faces.size(); ++k)
            {
                if (q_strcasecmp(piece.faces[k].texture, tex) == 0 && q_strcasecmp(piece.faces[0].texture, tex) != 0)
                {
                    const brushes::Face tmp = piece.faces[0];
                    piece.faces[0]          = piece.faces[k];
                    piece.faces[k]          = tmp;
                    break;
                }
            }
            if (rockLook)
            {
                // The bedrock's look, laid as the world lays a texture (no stretch on the box's cut faces).
                for (brushes::Face& f : piece.faces)
                {
                    q_strlcpy(f.texture, rockLook, sizeof(f.texture));
                    brushes::defaultAlignment(f);
                }
            }
            if (isCore)
            {
                coreLook(piece, open);
            }
            piece.group = model != 0 ? entityGroup(model, isCore, entityGhost(model, ents))
                          : rock     ? bedrockGroup
                          : isCore   ? coreGroup
                                     : worldGroup;
            rocks += rock ? 1 : 0;
            out.pushBack(piece);
        }
    }
    return rocks;
}

jobs::Site promoteSite{"geomod promote"}; // seat-shared: a parallelFor site (vr_jobs_sites)

// geomodperf3: the promote in frames (stage, advance): its pieces made on the pool, then made as brushes, hidden, a few
// a frame, then shown with the box applied at once.
struct Staged
{
    bool                                   predicted{};
    EntityList                             entities; // private until the actual hit confirms the static submodels
    unsigned                               marks{};
    bool                                   insides{};
    Preview*                               preview{};
    glm::dvec3                             lo{0.0}, hi{0.0};
    za::Vector<int>                        met;
    za::Vector<za::Vector<brushes::Brush>> each; // [met]: its pieces (the job's)
    za::Vector<int>                        rocks;
    const char*                            rockTex{nullptr};
    jobs::Future<void>                     job;
    za::Vector<brushes::Brush>             made; // the pieces in order
    za::SizeT                              next{0};
    za::Vector<int>                        ids; // made so far (hidden)
    brushes::Journal                       log; // ... as made (the record's)
    int                                    bedrock{0}, frames{0};
    int                                    waits{0};      // frames the made pieces waited for their slots (geomodquest)
    double                                 waitFrom{0.0}; // ... since (Sys_DoubleTime: geomodcutpool)
    double                                 ms{0.0};       // the main thread's time in it
};
Staged staged; // seat-shared: the server's promote (one world)

} // namespace

void prepare()
{
    startClassify();
}

bool stagedPreviewRunning()
{
    return staged.preview && staged.job.valid() && !staged.job.ready();
}

void joinStaged(Preview* retiring)
{
    if (staged.job.valid())
    {
        staged.job.wait();
    }
    if (retiring && staged.preview == retiring)
        staged.preview = nullptr;
}

void joinHullReaders()
{
    joinStaged();
    if (preparing.job.valid())
    {
        preparing.job.wait(); // (its result stays for adopt, or the reset drops it)
    }
}

void finishLoads()
{
    joinHullReaders();
    geomodwater::finishLoads();
}

bool classified()
{
    return preparing.job.valid() || !state.kind.empty();
}

namespace
{
void postCollision(const Staged& g)
{
    // The collision's carve after it: the promoted brushes with the met ones (addPromoted's order), the boxes with it.
    za::Vector<int> promoted = carveIndex.promoted;
    for (const int i : g.met)
    {
        bool has = !collides(i); // (addPromoted's rule: a ghost's brush is not in the collision's carve)
        for (const int q : promoted)
        {
            has = has || q == i;
        }
        if (!has)
        {
            promoted.pushBack(i);
        }
    }
    za::Vector<glm::dvec3> boxes = carveIndex.boxes;
    boxes.pushBack(g.lo);
    boxes.pushBack(g.hi);
    hull::postCarved(promoted, boxes);
}

bool startPromotion(const glm::dvec3& lo, const glm::dvec3& hi, Preview* preview, bool predicted)
{
    QVR_PROFILE("crater stage");
    cancelStaged(true);
    if (!serverReady())
    {
        return false;
    }
    if (static_cast<int>(carveIndex.boxes.size() / 2) >= maxBoxes)
    {
        Con_Printf("geomod: not carved: the map holds %d carved boxes at most\n", maxBoxes);
        return false;
    }
    const double t0 = Sys_DoubleTime();
    ensureClassified();
    (void)protectedZones(); // (geomodprotect: the zones made here, before the job; the pool reads them and the depth)
    state.coreDepth    = za::max(0.0, static_cast<double>(vr_geomod_protect_depth.value));
    Staged& g          = staged;
    g                  = Staged{};
    carveIndex.staging = !predicted;
    g.predicted        = predicted;
    g.marks            = geomodtex::generation();
    g.insides          = vr_geomod_insides.value != 0.f;
    g.lo               = lo;
    g.hi               = hi;
    if (predicted)
        g.entities = readEntities();
    else
        refreshEntities();
    brushesIn(lo, hi, g.met, predicted ? g.entities : state);
    if (predicted && (g.met.empty() || g.met.size() > Preview::directLimit))
    {
        cancelStaged();
        return false;
    }
    nearScope(lo, hi);            // (the surfaces the pieces' faces are looked up on; until the pieces are taken)
    g.rockTex = bedrockTexture(); // (the map's textures listed here, not on the pool)
    (void)brushes::defaultTexture();
    g.each.resize(g.met.size());
    g.rocks.resize(g.met.size(), 0);
    if (!predicted)
        postCollision(g);
    // A close-fitting fracture box can touch very few brushes yet cut them into many pieces.
    // Use the time in flight for any isolated wall. Tiny jobs begun at impact can finish on the tick.
    if (preview && (predicted || g.met.size() > 4) && g.met.size() <= Preview::directLimit &&
        nearSurfaces.list.size() <= 1024)
    {
        preview->view         = brushview::current();
        const auto* materials = brushes::materialView();
        if (preview->view && preview->view->drawingMap() && (!materials || materials->dark().empty()))
        {
            preview->view->captureLayout(preview->input);
            brushes::noteTexture(g.rockTex, preview->textures);
            brushes::noteTexture(coreName, preview->textures);
            brushes::noteTexture(brushes::defaultTexture(), preview->textures);
            for (const Surf& u : nearSurfaces.list)
            {
                const char* name   = texOf(*u.source())->name;
                const auto  before = preview->textures.items.size();
                brushes::noteTexture(name, preview->textures);
                if (before != preview->textures.items.size())
                    brushes::noteTexture(insideTexture(name), preview->textures);
            }
            g.preview        = preview;
            preview->insides = g.insides;
            // Multiplayer still needs the individual promotion, merge and cut journals.
            preview->direct = svs.maxclients == 1;
            preview->capture(lo, hi);
        }
    }
    if (predicted && (!g.preview || !g.preview->direct))
    {
        cancelStaged();
        return false;
    }
    // geomodperf2: each world brush's pieces made on the job pool (pure data: the world's brushes and surfaces, the
    // boxes; each brush's own list), then taken in the brushes' order: the same pieces whatever ran where. geomodperf3:
    // the whole of it a job of its own, the frames going on meanwhile (advance polls it).
    g.job = jobs::async([]
    {
        const carveperf::PoolScope poolTime{carveperf::Pool::Promote};
        Staged&                    j = staged;
        jobs::parallelFor(promoteSite,
                          j.met.size(),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT k = begin; k < end; ++k)
            {
                j.rocks[k] = piecesOf(j.met[k], j.predicted ? j.entities : state, j.insides, j.lo, j.hi, j.rockTex, j.each[k]);
            }
        });
        for (za::SizeT k = 0; k < j.each.size(); ++k)
        {
            if (j.rocks[k] < 0)
            {
                j.bedrock = -1; // Never publish a partial replacement for a solid.
                return;
            }
            j.bedrock += j.rocks[k];
            for (auto& piece : j.each[k])
                j.made.pushBack(ZA_MOVE(piece));
        }
        j.each.clear();
        if (j.preview && j.made.size() <= (j.preview->direct ? Preview::directLimit : Preview::limit))
            j.preview->solve(j.made);
    });
    g.ms  = (Sys_DoubleTime() - t0) * 1000.0;
    return true;
}

double protectionRadius()
{
    return vr_geomod_protect.value != 0.f && !extreme()
               ? za::max(0.0, static_cast<double>(vr_geomod_protect_radius.value))
               : -2.0;
}
} // namespace

bool stage(const glm::dvec3& lo, const glm::dvec3& hi, Preview* preview)
{
    return startPromotion(lo, hi, preview, false);
}

bool predictPromotion(const glm::dvec3& lo, const glm::dvec3& hi, Preview& preview)
{
    if (carveIndex.staging || staged.predicted || !serverReady() ||
        (preparing.job.valid() ? !preparing.job.ready() : state.kind.empty()))
        return false;
    return startPromotion(lo, hi, &preview, true);
}

void discardPrediction()
{
    if (staged.predicted)
        cancelStaged();
}

bool acceptPromotion(Preview& preview)
{
    Staged& g = staged;
    if (!g.predicted || g.preview != &preview || !g.job.ready() || !preview.unchanged() || !preview.current() ||
        preview.finalPieces.made.empty() || svs.maxclients != 1 || g.marks != geomodtex::generation() ||
        g.insides != (vr_geomod_insides.value != 0.f) || g.rockTex != bedrockTexture() ||
        state.zonesRadius != protectionRadius() ||
        state.coreDepth != za::max(0.0, static_cast<double>(vr_geomod_protect_depth.value)))
        return false;

    // A submodel may have disappeared or changed solidity in flight. Validate the
    // ordered gather and group inputs before touching the live ownership table.
    EntityList      now = readEntities();
    za::Vector<int> met;
    brushesIn(g.lo, g.hi, met, now);
    if (met.size() != g.met.size())
        return false;
    for (za::SizeT i = 0; i < met.size(); ++i)
    {
        const int model = modelOfBrush(met[i], now);
        if (met[i] != g.met[i] || model != modelOfBrush(met[i], g.entities) ||
            entityGhost(model, now) != entityGhost(model, g.entities))
            return false;
    }
    static_cast<EntityList&>(state) = ZA_MOVE(now);
    g.predicted                     = false;
    preview.fromFlight              = true;
    carveIndex.staging              = true;
    postCollision(g);
    return true;
}

namespace
{
Preview::Result publishFinal(Preview& p, za::SizeT count, double budgetMs, double until)
{
    using Result = Preview::Result;
    auto& swap   = p.finalPieces;
    if (swap.made.empty() || !p.unchanged() || svs.maxclients != 1 ||
        count + brushes::count() > static_cast<za::SizeT>(geomodnet::carveRoom()) ||
        swap.made.size() + brushes::count() > static_cast<za::SizeT>(geomodnet::carveRoom()))
        return Result::Fallback;
    // Installing the ready set is atomic. Leave about 4 us per brush on the
    // impact tick or publish next tick, keeping this tick's uploads and group job.
    const double reserve = p.fromFlight && swap.ids.empty() ? 0.000004 * swap.made.size() : 0.0;
    if (swap.ids.empty() && !brushes::beginPrepared(swap))
        return Result::Fallback;
    if (!brushes::swapPrepare(swap, budgetMs, until) || !carve::showsNow(swap) ||
        (budgetMs < 1e9 && (!hull::carvedReady() || (until > 0.0 && Sys_DoubleTime() + reserve >= until))))
        return Result::Waiting;
    return brushes::publishPrepared(swap) ? Result::Published : Result::Fallback;
}

void finishPromotion(Staged& g, PromoteStats& st, double t0, bool& ok)
{
    carveIndex.boxes.pushBack(g.lo);
    carveIndex.boxes.pushBack(g.hi);
    for (const int i : g.met)
    {
        addPromoted(i);
    }
    syncHull();
    noteOwners(); // (geomodents: the entities whose pieces these are)
    // The world's faces in the box are gone from this frame on: the pieces' draw commands in it too, or you see through
    // the wall for a frame (their slots are written: advance waited for them).
    brushes::publishReadyGroups();
    if (!g.preview || !g.preview->published)
    {
        geomodnet::Recorder rec; // (the remote clients make it again: vr_geomod_net.cpp)
        rec.promote(g.lo, g.hi, g.log);
    }
    st          = PromoteStats{};
    st.promoted = static_cast<int>(g.met.size());
    st.pieces   = static_cast<int>(g.made.size());
    st.bedrock  = g.bedrock;
    for (const brushes::Brush& piece : g.made)
    {
        st.core += isUncarvable(piece.group) && piece.group != bedrockGroup ? 1 : 0;
    }
    st.ms              = g.ms + (Sys_DoubleTime() - t0) * 1000.0;
    st.frames          = g.frames + 1;
    ok                 = true;
    carveIndex.staging = false;
    g                  = Staged{};
}
} // namespace

bool advance(double budgetMs, PromoteStats& st, bool& ok, double until)
{
    Staged& g = staged;
    ok        = false;
    if (!carveIndex.staging)
    {
        return true;
    }
    if (g.job.valid())
    {
        if (budgetMs < 1e9 && !carve::ready(g.job, !g.preview && g.met.size() <= carve::smallBatch ? until : 0.0))
        {
            return false; // (the pool still on it: the next frame)
        }
        g.job.wait();
        g.job = jobs::Future<void>{};
        if (g.bedrock < 0)
        {
            Con_Printf("geomod: not carved: cannot split a world brush within the face limit\n");
            cancelStaged();
            return true;
        }
        nearUnscope();
        const auto predicted = g.made.size();
        g.bedrock += outsidePieces(g.lo, g.hi, g.rockTex, g.made);
        if (g.preview && predicted != g.made.size())
            g.preview->direct = false; // (geomodvoid: the region past the map's box)
    }
    const double          t0 = Sys_DoubleTime();
    const progs::ServerVm vm; // the brushes' entities spawn in the server's VM
    if (g.preview && g.preview->direct && !g.preview->finalPieces.made.empty())
    {
        auto&      p      = *g.preview;
        const auto result = p.current() ? publishFinal(p, g.made.size(), budgetMs, until) : Preview::Result::Fallback;
        if (result == Preview::Result::Waiting)
        {
            g.ms += (Sys_DoubleTime() - t0) * 1000.0;
            ++g.frames;
            return false;
        }
        if (result == Preview::Result::Published)
        {
            p.published = true;
            finishPromotion(g, st, t0, ok);
            return true;
        }
        brushes::swapDrop(p.finalPieces);
        p.view = nullptr;
    }
    if (g.preview && !g.preview->current())
    {
        g.preview->built.clear();
        g.preview->view = nullptr;
        g.preview       = nullptr;
    }
    if (g.met.size() > carve::smallBatch && (!g.preview || g.preview->built.empty()))
    {
        until = 0.0;
    }
    budgetMs = carve::remaining(budgetMs, until, t0);
    const brushes::GameEdit edit;
    bool                    createdAny = false;
    if (g.next == 0 && brushes::count() + static_cast<int>(g.made.size()) > geomodnet::carveRoom())
    {
        Con_Printf("geomod: not carved: the world's %d pieces there do not fit (room for %d brushes: vr_brush_budget_mb)\n",
                   static_cast<int>(g.made.size()),
                   geomodnet::carveRoom());
        cancelStaged(true);
        return true;
    }
    // The pieces made hidden, a few a frame (the frame's budget), all or none (the map's room: vr_brush_budget_mb).
    while (g.next < g.made.size())
    {
        auto*     pre = g.preview && g.next < g.preview->built.size() ? &g.preview->built[g.next] : nullptr;
        const int id  = brushes::detail::installBrush(g.made[g.next], 0, true, 0, pre);
        if (id == 0)
        {
            Con_Printf("geomod: not carved: the world's %d pieces there did not fit (vr_brush_budget_mb)\n",
                       static_cast<int>(g.made.size()));
            cancelStaged(true);
            return true;
        }
        g.ids.pushBack(id);
        if (const brushes::Brush* b = brushes::find(id))
        {
            g.log.made.pushBack(*b); // (the record's: geomodnet)
        }
        createdAny = true;
        ++g.next;
        if (g.next < g.made.size() && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs)
        {
            g.ms += (Sys_DoubleTime() - t0) * 1000.0;
            ++g.frames;
            return false;
        }
    }
    if (createdAny && budgetMs < 1e9)
    {
        brushes::startHiddenLayouts(until);
    }
    // Don't pile GroupBatch/brushes::show + syncHull onto the same tick if creating the final pieces already used the
    // frame budget, and don't block the main thread waiting on the background postCarved hull job.
    if (budgetMs < 1e9 && ((createdAny && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs) || !hull::carvedReady()))
    {
        g.ms += (Sys_DoubleTime() - t0) * 1000.0;
        ++g.frames;
        return false;
    }
    // All made, shown once each one's slot is written (geomodquest: their light laid out on the pool, their slots a
    // budget a frame; a second at 72 Hz at most, or a save's flush: now).
    for (const int id : g.ids)
    {
        if (!brushes::ready(id))
        {
            g.waitFrom = g.waitFrom > 0.0 ? g.waitFrom : Sys_DoubleTime();
            if (budgetMs < 1e9 && (++g.waits <= 72 || Sys_DoubleTime() - g.waitFrom < 1.0)) // (geomodcutpool: and a second)
            {
                g.ms += (Sys_DoubleTime() - t0) * 1000.0;
                ++g.frames;
                return false;
            }
            brushes::settle(g.ids); // (its own pieces: geomodcutpool)
            break;
        }
    }
    if (!carve::showsNow(g.ids))
    {
        g.ms += (Sys_DoubleTime() - t0) * 1000.0;
        ++g.frames;
        return false; // (their group is new to the client: with the tick)
    }
    // Shown, and the box applied, in this one frame (the world's faces there discarded as the pieces come, the
    // collision's carve, the PVS's openings).
    {
        const brushes::GroupBatch batch; // (geomodcap2: their groups made again once)
        for (const int id : g.ids)
        {
            brushes::show(id);
        }
    }
    finishPromotion(g, st, t0, ok);
    return true;
}

void cancelStaged(bool removePieces)
{
    Staged& g = staged;
    if (!carveIndex.staging && !g.predicted)
    {
        return;
    }
    if (g.job.valid())
    {
        g.job.wait();
    }
    nearUnscope();
    if (removePieces)
    {
        const brushes::GameEdit edit;
        for (const int id : g.ids)
        {
            (void)brushes::remove(id);
        }
    }
    carveIndex.staging = false;
    g                  = Staged{}; // (the posted carve is dropped by the next setCarved or clearCarved)
}

void protectProbe(const glm::dvec3& p)
{
    int       contents = 0;
    const int i        = hull::worldSolidAt(p, contents);
    if (i < 0 || !serverReady())
    {
        Con_Printf("geomod probe: (%.0f %.0f %.0f): no world brush\n", p.x, p.y, p.z);
        return;
    }
    ensureClassified();
    (void)protectedZones();
    brushes::Brush whole;
    char           tex[16]{};
    (void)worldBrush(i, modelOfBrush(i), whole, contents, tex);
    za::Vector<deform::FacetPlane> open;
    bool                           thin  = false;
    const double                   depth = za::max(0.0, static_cast<double>(vr_geomod_protect_depth.value));
    openFaces(i, depth, open, thin);
    const double dep = coreDepthOf(whole, open, thin, depth, tex);
    glm::dvec3   lo{}, hi{};
    (void)brushes::bounds(whole, lo, hi);
    int zones = 0;
    for (const ProtectZone& z : state.zones)
    {
        zones += overlaps(lo, hi, z.lo, z.hi) ? 1 : 0;
    }
    Con_Printf(
        "geomod probe: (%.0f %.0f %.0f): brush %d kind %d (%.0f %.0f %.0f)..(%.0f %.0f %.0f), %d faces, %d open%s, "
        "core depth %.1f, %d zones\n",
        p.x,
        p.y,
        p.z,
        i,
        kindOf(i),
        lo.x,
        lo.y,
        lo.z,
        hi.x,
        hi.y,
        hi.z,
        static_cast<int>(whole.faces.size()),
        static_cast<int>(open.size()),
        thin ? " (thin)" : "",
        dep,
        zones);
}

const za::Vector<ProtectZone>& protectedZones()
{
    const qmodel_t* w      = world();
    const double    radius = protectionRadius();
    if (w != state.zonesWorld || radius != state.zonesRadius)
    {
        cancelStaged(); // (the pool reads them)
        state.zones.clear();
        state.zonesWorld  = w;
        state.zonesRadius = radius;
        if (radius >= 0.0)
        {
            protectZones(w, radius, state.zones);
        }
    }
    return state.zones;
}

bool promote(const glm::dvec3& lo, const glm::dvec3& hi, PromoteStats& st)
{
    st = PromoteStats{};
    if (!stage(lo, hi))
    {
        return false;
    }
    bool ok = false;
    while (!advance(1e30, st, ok))
    {
    }
    return ok;
}

void setBoxes(const za::Vector<glm::dvec3>& boxes)
{
    cancelStaged(true);
    if (!serverReady())
    {
        return;
    }
    ensureClassified();
    refreshEntities(); // (geomodents: the static brush entities' brushes the boxes met)
    carveIndex.boxes = boxes;
    carveIndex.promoted.clear();
    for (za::SizeT k = 0; k + 1 < carveIndex.boxes.size(); k += 2)
    {
        za::Vector<int> met;
        brushesIn(carveIndex.boxes[k], carveIndex.boxes[k + 1], met);
        for (const int i : met)
        {
            addPromoted(i);
        }
    }
    cellBoxes = -1; // (the cells' boxes all placed again: a list of the same length may hold others)
    syncHull();
}

bool skyIn(const glm::dvec3& lo, const glm::dvec3& hi)
{
    if (!serverReady())
    {
        return false;
    }
    ensureClassified();
    const int n = hull::worldSolidCount();
    for (int i = 0; i < n; ++i)
    {
        glm::dvec3 blo{}, bhi{};
        if (state.kind[static_cast<za::SizeT>(i)] == skyKind && hull::worldSolidBounds(i, blo, bhi) &&
            overlaps(blo, bhi, lo, hi))
        {
            return true;
        }
    }
    return false;
}

bool textureAt(const glm::dvec3& at, const glm::dvec3& normal, char (&out)[16], brushes::Face* alignment)
{
    out[0] = '\0';
    if (!serverReady())
    {
        return false;
    }
    // A runtime brush's face first (a promoted piece, a chunk): on its plane, facing the same way, `at` within it.
    // (worldcells: the brushes in the cells round `at`, in the registry's order as before)
    bool            found = false;
    za::Vector<int> near;
    cells::listIn(cells::brushIndex(), glm::vec3{at} - 4.f, glm::vec3{at} + 4.f, near);
    for (const int id : near)
    {
        const brushes::Brush* bp = found ? nullptr : brushes::find(id);
        if (!bp)
        {
            continue;
        }
        const brushes::Brush& b       = *bp;
        const brushes::Face*  on      = nullptr;
        bool                  outside = false;
        for (const brushes::Face& f : b.faces)
        {
            const double s = glm::dot(f.normal, at) - f.dist;
            if (s > 1.0)
            {
                outside = true; // (outside the brush)
                break;
            }
            if (s > -1.0 && glm::dot(f.normal, normal) > 0.99)
            {
                on = &f;
            }
        }
        if (!outside && on && on->texture[0])
        {
            q_strlcpy(out, on->texture, sizeof(out));
            if (alignment)
                *alignment = *on;
            found = true;
        }
    }
    if (found)
    {
        return true;
    }
    // The world's own surface there: on its plane, facing the same way, `at` within its polygon (an L of two looks on
    // one plane: their bounds overlap); else the first whose bounds hold it.
    const qmodel_t*     m        = world();
    const Surf*         fallback = nullptr;
    const auto&         surfaces = usableSurfaces();
    za::Vector<za::U32> candidates;
    const bool          indexed = surfTable.index.valid();
    if (indexed)
        cells::listIn(surfTable.index, glm::vec3{at - 2.0}, glm::vec3{at + 2.0}, candidates);
    const auto count = indexed ? candidates.size() : surfaces.size();
    for (za::SizeT j = 0; j < count; ++j)
    {
        const Surf& s     = surfaces[indexed ? candidates[j] : j];
        const bool  other = s.model != 0 && !subCarvableNow(s.model);
        if (other || glm::dot(s.normal, normal) <= 0.99 || za::abs(glm::dot(s.normal, at) - s.dist) >= 1.0 ||
            at.x < s.mins.x - 1.0 || at.y < s.mins.y - 1.0 || at.z < s.mins.z - 1.0 || at.x > s.maxs.x + 1.0 ||
            at.y > s.maxs.y + 1.0 || at.z > s.maxs.z + 1.0)
        {
            continue;
        }
        fallback        = fallback ? fallback : &s;
        int         pos = 0, neg = 0;
        const auto& source = m->surfaces[s.surface];
        const int   n      = source.numedges;
        for (int k = 0; k < n; ++k)
        {
            const int        i0 = m->surfedges[source.firstedge + k], i1 = m->surfedges[source.firstedge + (k + 1) % n];
            const float*     va = m->vertexes[i0 >= 0 ? m->edges[i0].v[0] : m->edges[-i0].v[1]].position;
            const float*     vb = m->vertexes[i1 >= 0 ? m->edges[i1].v[0] : m->edges[-i1].v[1]].position;
            const glm::dvec3 a{va[0], va[1], va[2]}, b{vb[0], vb[1], vb[2]};
            const double     side = glm::dot(glm::cross(b - a, at - a), s.normal);
            pos += side > 0.5 ? 1 : 0;
            neg += side < -0.5 ? 1 : 0;
        }
        if (pos == 0 || neg == 0)
        {
            q_strlcpy(out, texOf(source)->name, sizeof(out));
            if (alignment)
                alignTo(*alignment, source);
            return true;
        }
    }
    if (fallback)
    {
        q_strlcpy(out, texOf(m->surfaces[fallback->surface])->name, sizeof(out));
        if (alignment)
            alignTo(*alignment, m->surfaces[fallback->surface]);
        return true;
    }
    return false;
}

// The caller holds ServerVm. Carve eligibility and ownership must resolve the same live submodel.
static const edict_t* liveSubmodel(int num, int& sub)
{
    const edict_t* ed  = num > 0 && num < qcvm->num_edicts ? EDICT_NUM(num) : nullptr;
    const int      idx = ed && !ed->free ? static_cast<int>(ed->v.modelindex) : 0;
    sub                = idx > 0 && idx < MAX_MODELS && sv.models[idx] ? subOfName(sv.models[idx]->name) : 0;
    return ed;
}

bool carvableEntity(int num)
{
    const qmodel_t* w = world();
    if (!sv.active || num <= 0 || !w)
    {
        return false;
    }
    // Check this edict directly in O(1) without touching state (a staged promote's job may be reading it).
    const progs::ServerVm vm;
    int                   sub;
    const edict_t*        ed = liveSubmodel(num, sub);
    if (!ed)
        return false;
    const int solid = static_cast<int>(ed->v.solid);
    if (sub <= 0 || sub >= w->numsubmodels || (solid != SOLID_BSP && solid != SOLID_NOT) ||
        !atRest(ed->v.origin, ed->v.angles, static_cast<int>(ed->v.frame), ed->alpha))
    {
        return false;
    }
    return lumpStaticSub(sub);
}

bool carvablePiece(int num)
{
    const int             id = num > 0 ? brushes::ofEntity(num) : 0;
    const brushes::Brush* b  = id != 0 ? brushes::find(id) : nullptr;
    return b && !isUncarvable(b->group);
}

void entityPieces(int sub, int& pieces, int& ghosts)
{
    pieces = ghosts = 0;
    brushes::forEach([&](const brushes::Brush& b)
    {
        if (entityPieceSub(b.group) == sub && sub > 0)
        {
            ++(isGhostPiece(b.group) ? ghosts : pieces);
        }
    });
}

// The uncut top is normally outside the explosion box. Promote just this
// column and remove its detached wood through the usual replicated edit.
void fellPines()
{
    if (!boxCount() || staging() || !serverReady())
        return;
    (void)hubPines();
    for (auto& p : carveIndex.pines)
    {
        if (p.removed || p.split >= p.hi.z)
            continue;
        const glm::dvec3 a{p.lo.x - 2.f, p.lo.y - 2.f, p.split}, b = glm::dvec3{p.hi} + 2.0;
        bool             covered = false;
        for (int i = 0; i < boxCount(); ++i)
        {
            glm::vec3 lo{}, hi{};
            box(i, lo, hi);
            if (lo.x <= p.lo.x && lo.y <= p.lo.y && lo.z <= p.split && hi.x >= p.hi.x && hi.y >= p.hi.y && hi.z >= p.hi.z)
                covered = true;
        }
        PromoteStats st;
        if (!covered && !promote(a, b, st))
            continue;
        p.removed = true;
        za::Vector<int> ids;
        brushes::forEach([&](const brushes::Brush& piece)
        {
            glm::dvec3 lo{}, hi{};
            if (piece.group != worldGroup || !brushes::findWithBounds(piece.id, lo, hi) || lo.x < a.x - 0.1 ||
                lo.y < a.y - 0.1 || lo.z < a.z - 0.1 || hi.x > b.x + 0.1 || hi.y > b.y + 0.1 || hi.z > b.z + 0.1)
                return;
            for (const auto& face : piece.faces)
                if (!q_strcasecmp(face.texture, "qvr_pinebark"))
                {
                    ids.pushBack(piece.id);
                    break;
                }
        });
        if (!ids.empty())
        {
            const progs::ServerVm   vm;
            geomodnet::Recorder     rec;
            const brushes::GameEdit edit;
            {
                const brushes::GroupBatch batch;
                for (int id : ids)
                    (void)brushes::remove(id);
            }
            rec.pieces();
            ++carveIndex.version;
        }
        Con_DPrintf("pine: severed at %.1f %.1f %.1f, %d upper pieces removed\n",
                    p.lo.x,
                    p.lo.y,
                    p.split,
                    static_cast<int>(ids.size()));
    }
}

void serverFrame()
{
    if (state.owned.empty() || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    for (za::SizeT k = 0; k < state.owned.size();)
    {
        const int sub = state.owned[k];
        const int num = static_cast<za::SizeT>(sub) < state.entEdict.size() ? state.entEdict[static_cast<za::SizeT>(sub)] : 0;
        int current;
        liveSubmodel(num, current);
        if (current == sub && sub > 0)
        {
            ++k;
            continue;
        }
        // QC removed it (or took its model): its pieces go with it, recorded for the remote clients as they are
        // (no edit of the carved world a replay could make).
        za::Vector<int> ids;
        brushes::forEach([&](const brushes::Brush& b)
        {
            if (entityPieceSub(b.group) == sub)
            {
                ids.pushBack(b.id);
            }
        });
        if (!ids.empty())
        {
            geomodnet::Recorder     rec;
            const brushes::GameEdit edit;
            for (const int id : ids)
            {
                (void)brushes::remove(id);
            }
            rec.pieces();
            ++carveIndex.version;
            Con_DPrintf("geomod: entity %d (*%d) removed: its %d pieces with it\n", num, sub, static_cast<int>(ids.size()));
        }
        state.owned[k] = state.owned.back();
        state.owned.popBack();
    }
}

void noteStatic(const ::edict_s* ent)
{
    const int idx = ent ? static_cast<int>(ent->v.modelindex) : 0;
    const int sub = idx > 0 && idx < MAX_MODELS && sv.models[idx] ? subOfName(sv.models[idx]->name) : 0;
    if (sub > 0 && atRest(ent->v.origin, ent->v.angles, static_cast<int>(ent->v.frame), ent->alpha))
    {
        staticSubs.pushBack(sub);
    }
}

int kindOf(int worldBrush)
{
    if (!serverReady() || worldBrush < 0)
    {
        return -1;
    }
    ensureClassified();
    return worldBrush < static_cast<int>(state.kind.size()) ? state.kind[static_cast<za::SizeT>(worldBrush)] : -1;
}

// ---------------------------------------------------------------------------------------------------------------------
// Saved games: a line a box (`// qvrgeo lo.x lo.y lo.z hi.x hi.y hi.z`); the promoted brushes are found again from the
// boxes (every world brush meeting one, the sky's left out: promote's rule), the pieces come back as runtime brushes.

const char* saveLines(const char* prefix)
{
    saveText.clear();
    saveText += prefix ? prefix : "";
    for (za::SizeT k = 0; k + 1 < carveIndex.boxes.size(); k += 2)
    {
        const glm::dvec3& lo = carveIndex.boxes[k];
        const glm::dvec3& hi = carveIndex.boxes[k + 1];
        saveText += va("// qvrgeo %.3f %.3f %.3f %.3f %.3f %.3f", lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
        for (const double d : {lo.x, lo.y, lo.z, hi.x, hi.y, hi.z}) // (and their bits: the box back exactly, xplatmath)
        {
            za::U64 u = 0;
            ZA_MEMCPY(&u, &d, sizeof(u));
            saveText += va(" %llx", static_cast<unsigned long long>(u));
        }
        saveText += "\n";
    }
    box3d::appendSaveLines(saveText);
    geomoddoors::appendSaveLines(saveText);
    geomodwater::appendSaveLines(saveText);
    breach::appendSaveLines(saveText);
    debris::appendLoose(saveText);
    shootlights::appendSaveLines(saveText); // (the shot-out lamps: vr_shootlights.cpp)
    return saveText.cStr();
}

void readSaveLines(const char* text)
{
    pendingBoxes.clear();
    pendingRestore = true;
    geomodwater::readSaveLines(text);
    for (const char* p = text ? strstr(text, "// qvrgeo ") : nullptr; p; p = strstr(p + 1, "// qvrgeo "))
    {
        double             v[6]{};
        unsigned long long u[6]{};
        const int          got = sscanf(p,
                                        "// qvrgeo %lf %lf %lf %lf %lf %lf %llx %llx %llx %llx %llx %llx",
                                        &v[0],
                                        &v[1],
                                        &v[2],
                                        &v[3],
                                        &v[4],
                                        &v[5],
                                        &u[0],
                                        &u[1],
                                        &u[2],
                                        &u[3],
                                        &u[4],
                                        &u[5]);
        for (int i = 0; got == 12 && i < 6; i++) // (the exact box: its bits; an older save's line has only the decimals)
        {
            double exact = 0.0;
            ZA_MEMCPY(&exact, &u[i], sizeof(exact));
            if (za::fabs(exact - v[i]) <= 0.001)
            {
                v[i] = exact;
            }
        }
        if (got >= 6)
        {
            pendingBoxes.pushBack(glm::dvec3{v[0], v[1], v[2]});
            pendingBoxes.pushBack(glm::dvec3{v[3], v[4], v[5]});
        }
    }
}

void restoreAfterLoad()
{
    if (!pendingRestore)
    {
        return;
    }
    pendingRestore = false;
    reset();
    if (!serverReady())
    {
        return;
    }
    if (!pendingBoxes.empty())
    {
        const za::Vector<glm::dvec3> boxes = pendingBoxes;
        pendingBoxes.clear();
        setBoxes(boxes);
        noteOwners(); // (geomodents: the saved pieces' entities)
        // (carvebits: what its carves left hanging in the air, before any client has the pieces)
        (void)carveislands::dropLoaded(static_cast<double>(vr_geomod_island_max.value));
        geomodwater::settleNext(); // (its floods back as they were: worked out from the boxes and pieces, no rise)
        geomodnet::noteLoaded();   // (the remote clients get its pieces as they are: no carve of theirs made them)
    }
    geomodwater::restoreAfterLoad();
}

} // namespace qvr::geomod

// ---------------------------------------------------------------------------------------------------------------------
// Collision's bridge (vr_api_phys.h): world.c's world clip and SV_PointContents. Main thread.

// geomodents: a static brush entity's own clip (world.c's SV_ClipMoveToEntityQVR): a move reaching a carved box meets
// its brushes less the boxes (its pieces there are runtime brushes of their own). 0: as compiled.
extern "C" int VR_GeomodClipEntity(edict_t* ent, const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace)
{
    using namespace qvr;
    if (geomod::boxCount() == 0 || static_cast<int>(ent->v.solid) != SOLID_BSP)
    {
        return 0;
    }
    const int idx = static_cast<int>(ent->v.modelindex);
    if (idx <= 0 || idx >= MAX_MODELS || !Mod_IsBspSubmodel(sv.models[idx]))
    {
        return 0;
    }
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    const glm::vec3 mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    if (!hull::carvedReach(glm::min(s, e) + mn - 1.f, glm::max(s, e) + mx + 1.f) ||
        !geomod::carvedModelDrawn(sv.models[idx], ent->v.origin, ent->v.angles, static_cast<int>(ent->v.frame), ent->alpha))
    {
        return 0;
    }
    if (!hull::carvedSubTrace(sv.models[idx]->brush_id, s, mn, mx, e, *trace))
    {
        return 0;
    }
    if (trace->fraction < 1.f || trace->startsolid)
    {
        trace->ent = ent;
    }
    return 1;
}

// PF_makestatic: a static brush entity made static (its edict freed, the client draws it).
extern "C" void VR_GeomodNoteStatic(const edict_t* ent)
{
    qvr::geomod::noteStatic(ent);
}
