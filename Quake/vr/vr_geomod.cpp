// vr_geomod.cpp -- the carved world, Path 3 stage A (vr_geomod.hpp; docs/vr-port/DEFORMATION.md, "Path 3"): the
// promotion of the world's own brushes around a carve to runtime brushes, the classification that finds the void's
// bedrock, the boxes the renderer and collision read, the pieces' sending, the saves' lines, and the self-test.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <stdio.h>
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
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_phys.h"
#include "vr_brushes.hpp"
#include "vr_carveperf.hpp"
#include "vr_deform.hpp"
#include "vr_hull.hpp"
#include "vr_jobs.hpp"
#include "vr_mem.hpp"
#include "vr_progs.hpp"
#include "vr_testkit.hpp"
#include "vr_geomod.hpp"
#include "vr_worldcells.hpp"
#include "vr_geomod_net.hpp"
#include "vr_geomod_water.hpp"
#include "cvars/vr_cvars_misc_g.hpp"

namespace qvr::geomod
{
namespace
{

// The world's brushes' kinds (classify).
constexpr za::U8 breakable = 0, bedrock = 1, skyKind = 2;

// This map's carve (the server's world: emptied with it).
struct State
{
    za::Vector<glm::dvec3> boxes;    // lo, hi pairs
    za::Vector<za::U8>     kind;     // [world brush]: breakable, bedrock, skyKind; empty: not classified yet
    za::Vector<int>        promoted; // the world brushes promoted (by any box)
    int                    bedrockCount = 0, skyCount = 0;
    double                 classifyMs = 0.0;
    unsigned               version    = 1; // the renderer's upload (vr_geomod_draw.cpp)
    // geomodprotect: the zones the carves keep to (protectedZones: made on the main thread, read by promote's pool),
    // for the world and the settings they were made with; the surface layer's depth.
    za::Vector<ProtectZone> zones;
    const qmodel_t*         zonesWorld  = nullptr;
    double                  zonesRadius = -1.0;
    double                  coreDepth   = 0.0;
};
State state; // seat-shared: the server's world carved (one world)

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
    state.boxes.clear();
    state.kind.clear();
    state.promoted.clear();
    state.bedrockCount = state.skyCount = 0;
    state.classifyMs                    = 0.0;
    state.zones.clear();
    state.zonesWorld  = nullptr;
    state.zonesRadius = -1.0;
    ++state.version;
    hull::setCarved(state.promoted, state.boxes); // (the collision's carve emptied too)
    cells::clear(cells::boxIndex());
    cellBoxes = 0;
    cells::changedAll();
}
mem::Reset serverWorldReset{"geomod", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset}; // seat-shared: the server's world reset
// A remote client's replica (vr_geomod_net.cpp) is its connection's: emptied with its client state (not a host's: the
// server's world is the one carved).
void resetReplica()
{
    if (!sv.active)
    {
        reset();
    }
}
mem::Reset clientStateReset{"geomod replica", mem::ResetEvent::ClientState, mem::ResetPhase::State, &resetReplica}; // seat-shared: a registration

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

[[nodiscard]] bool serverReady()
{
    return world() != nullptr; // (a server's map, or a remote client's replica: vr_geomod_net.cpp)
}

// ---------------------------------------------------------------------------------------------------------------------
// The promoted pieces' faces: each face the texture and alignment of the world face on its plane (the surface on that
// plane whose bounds overlap the face's most); faces with none (inside the solid: the leaf's splits, the box's cuts)
// take the brush's main texture (its largest matched face's, else the nearest surface's) aligned to the world.

// A world surface's texture (null: none).
[[nodiscard]] texture_t* texOf(const msurface_t& s)
{
    const int       t = s.texinfo->texnum;
    const qmodel_t* m = world();
    return t >= 0 && t < m->numtextures ? m->textures[t] : nullptr;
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

[[nodiscard]] bool surfaceUsable(const msurface_t& s)
{
    return !(s.flags & (SURF_DRAWSKY | SURF_DRAWTURB)) && s.texinfo && texOf(s) && brushes::usableTexture(texOf(s));
}

// The world's usable surfaces, packed (geomodperf: the promote's lookups walked the model's surfaces, the usable test's
// texture names each time -- splitByLooks all of them for each face of each piece, 0.1-0.9 s a crater on vrstart):
// made once a map, in the model's order.
struct Surf
{
    glm::dvec3        normal{0.0}; // facing out of the solid (SURF_PLANEBACK turned)
    double            dist{0.0};
    glm::dvec3        mins{0.0}, maxs{0.0};
    const msurface_t* s{nullptr};
};
struct SurfTable
{
    const qmodel_t*  world{nullptr};
    za::Vector<Surf> usable;
    auto             members()
    {
        return qvr::mem::list(world, usable);
    }
};
mem::Cache<SurfTable> surfTable{"geomod surfaces", mem::MapChange}; // seat-shared: the server's world (one world)

// The world's usable surfaces, in its order (from any thread: reads the model alone).
[[nodiscard]] za::Vector<Surf> surfacesOf(const qmodel_t* m)
{
    za::Vector<Surf> out;
    for (int i = 0; i < m->nummodelsurfaces; ++i)
    {
        const msurface_t& s = m->surfaces[m->firstmodelsurface + i];
        if (!surfaceUsable(s))
        {
            continue;
        }
        Surf u;
        u.normal = surfNormal(s, u.dist);
        u.mins   = glm::dvec3{s.mins[0], s.mins[1], s.mins[2]};
        u.maxs   = glm::dvec3{s.maxs[0], s.maxs[1], s.maxs[2]};
        u.s      = &s;
        out.pushBack(u);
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
    }
    return t.usable;
}

// ---------------------------------------------------------------------------------------------------------------------
// The classification: which world brushes are bedrock. The map's outside is solid in hull 0 (qbsp filled the void).
// Seeds: the sky's brushes and those reaching the map's bounds (the void's own) that touch no open space. From them the
// void is flood-filled through neighbouring brushes that touch no open space (a wall's face toward a room stops it).
// Bedrock: the flooded brushes (not the sky's): every wall a room faces stays breakable, and a carve through one ends
// on the bedrock behind it. Neighbours and open space are found by sampling just outside each face (its middle, and
// points toward its corners and edges).
//
// geomodperf: 0.8 s on vrstart, once a map -- the map's first blast's hitch. Now made on the pool as the map starts
// (prepare: the server's first frames) with the brushes' samples split between the workers, its result taken on the
// main thread (adopt) when it is first needed (waited for then if not done). The same kinds as made in one go.

// A classification's result (made on the pool: its own, the state's once adopted).
struct Kinds
{
    const qmodel_t*    world{nullptr};
    za::Vector<za::U8> kind;
    int                bedrockCount = 0, skyCount = 0;
    double             ms = 0.0;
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
                const auto      sample = [&](const glm::dvec3& p)
                {
                    if (p.x <= blo.x || p.y <= blo.y || p.z <= blo.z || p.x >= bhi.x || p.y >= bhi.y || p.z >= bhi.z)
                    {
                        seed[static_cast<za::SizeT>(i)] = 1;
                        return;
                    }
                    int       cc = 0;
                    const int j  = hull::worldSolidAt(p, cc);
                    if (!solidOrSky(cc))
                    {
                        open[static_cast<za::SizeT>(i)] = 1;
                        return;
                    }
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
                    glm::dvec3 ctr{0.0};
                    for (int k = 0; k < cnt; ++k)
                    {
                        ctr += pts[k];
                    }
                    ctr /= static_cast<double>(cnt);
                    const glm::dvec3 off = nrm * 0.25;
                    sample(ctr + off);
                    for (int k = 0; k < cnt; ++k)
                    {
                        const glm::dvec3 mid = (pts[k] + pts[(k + 1) % cnt]) * 0.5;
                        sample(ctr + (pts[k] - ctr) * 0.9 + off);
                        sample(ctr + (pts[k] - ctr) * 0.5 + off);
                        sample(ctr + (mid - ctr) * 0.9 + off);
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
    state.kind         = ZA_MOVE(k.kind);
    state.bedrockCount = k.bedrockCount;
    state.skyCount     = k.skyCount;
    state.classifyMs   = k.ms;
    if (!k.surfaces.empty())
    {
        SurfTable& t = surfTable;
        t.world      = k.world;
        t.usable     = ZA_MOVE(k.surfaces);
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
    preparing.job = jobs::async([]
    {
        Kinds k    = classifyWorld();
        k.surfaces = surfacesOf(k.world);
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
    for (const Surf& u : usableSurfaces())
    {
        if (u.mins.x <= hi.x + 16.0 && u.maxs.x >= lo.x - 16.0 && u.mins.y <= hi.y + 16.0 && u.maxs.y >= lo.y - 16.0 &&
            u.mins.z <= hi.z + 16.0 && u.maxs.z >= lo.z - 16.0)
        {
            nearSurfaces.list.pushBack(u);
        }
    }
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

[[nodiscard]] const msurface_t* surfaceOn(const glm::dvec3& n, double d, const glm::dvec3& flo, const glm::dvec3& fhi)
{
    const msurface_t* best = nullptr;
    double            most = 0.0;
    for (const Surf& u : lookupSurfaces())
    {
        if (glm::dot(u.normal, n) < 0.999 || za::abs(u.dist - d) > 0.1)
        {
            continue;
        }
        double overlap = 1.0;
        for (int a = 0; a < 3; ++a)
        {
            const double o = za::min(fhi[a], u.maxs[a] + 0.5) - za::max(flo[a], u.mins[a] - 0.5);
            if (o <= 0.0)
            {
                overlap = 0.0;
                break;
            }
            overlap *= za::max(o, 1.0);
        }
        if (overlap > most)
        {
            most = overlap;
            best = u.s;
        }
    }
    return best;
}

[[nodiscard]] const msurface_t* nearestSurface(const glm::dvec3& p)
{
    const msurface_t* best = nullptr;
    double            near = 1e30;
    for (const Surf& u : usableSurfaces())
    {
        const double d = glm::length(glm::clamp(p, u.mins, u.maxs) - p);
        if (d < near)
        {
            near = d;
            best = u.s;
        }
    }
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
// False: it has no faces.
bool worldBrush(int i, brushes::Brush& out, int& contents, char (&tex)[16])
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
        f.normal = n;
        f.dist   = d;
        glm::dvec3 flo{1e30}, fhi{-1e30}, area{0.0};
        for (int k = 0; k < cnt; ++k)
        {
            flo = glm::min(flo, pts[k]);
            fhi = glm::max(fhi, pts[k]);
            if (k >= 2)
            {
                area += glm::cross(pts[k - 1] - pts[0], pts[k] - pts[0]);
            }
        }
        const msurface_t* s = surfaceOn(n, d, flo, fhi);
        if (s)
        {
            alignTo(f, *s);
            if (glm::length(area) > mainArea)
            {
                mainArea = glm::length(area);
                q_strlcpy(tex, f.texture, sizeof(tex));
            }
        }
        matched.pushBack(s ? 1 : 0);
        out.faces.pushBack(f);
    }) ||
        out.faces.empty())
    {
        return false;
    }
    if (!tex[0])
    {
        const msurface_t* s = nearestSurface((lo + hi) * 0.5);
        q_strlcpy(tex, s ? texOf(*s)->name : brushes::currentTexture(), sizeof(tex));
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
void splitByLooks(const brushes::Brush& b, const char* tex, za::Vector<brushes::Brush>& out, int depth)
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
        const brushes::Face& f = b.faces[static_cast<za::SizeT>(face)];
        glm::dvec3           flo{1e30}, fhi{-1e30};
        for (int k = 0; k < cnt; ++k)
        {
            flo = glm::min(flo, pts[k]);
            fhi = glm::max(fhi, pts[k]);
        }
        const msurface_t*       first = nullptr;
        const za::Vector<Surf>& near  = lookupSurfaces(); // (a piece within the promote's box: its near ones)
        for (za::SizeT i = 0; i < near.size() && !split; ++i)
        {
            const Surf& u = near[i];
            if (glm::dot(u.normal, f.normal) < 0.999 || za::abs(u.dist - f.dist) > 0.1)
            {
                continue;
            }
            const msurface_t& s     = *u.s;
            bool              apart = false;
            for (int a = 0; a < 3; ++a)
            {
                apart = apart || za::min(fhi[a], u.maxs[a]) - za::max(flo[a], u.mins[a]) < -0.5;
            }
            if (apart)
            {
                continue;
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
                        sides[0] = deform::clipKeepInside(b, n, d, tex);
                        sides[1] = deform::clipKeepInside(b, -n, -d, tex);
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
    splitByLooks(sides[0], tex, out, depth + 1);
    splitByLooks(sides[1], tex, out, depth + 1);
}

// A part's faces textured again from the world's surfaces on their planes (worldBrush's rule, by the part's own face
// polygons: after splitByLooks each lies over one look). Faces over none keep what they had.
void textureFaces(brushes::Brush& b)
{
    za::Vector<brushes::Face> faces = b.faces;
    brushes::forEachPolygon(b,
                            [&](int face, const glm::dvec3* pts, int cnt)
    {
        glm::dvec3 flo{1e30}, fhi{-1e30};
        for (int k = 0; k < cnt; ++k)
        {
            flo = glm::min(flo, pts[k]);
            fhi = glm::max(fhi, pts[k]);
        }
        brushes::Face& f = faces[static_cast<za::SizeT>(face)];
        if (const msurface_t* s = surfaceOn(f.normal, f.dist, flo, fhi))
        {
            alignTo(f, *s);
        }
    });
    b.faces = faces;
}

// A piece within a brush's planes (maxFaces): halved along its longest side until it is.
void fitFaces(const brushes::Brush& b, const char* tex, za::Vector<brushes::Brush>& out, int depth)
{
    if (static_cast<int>(b.faces.size()) <= brushes::maxFaces)
    {
        out.pushBack(b);
        return;
    }
    glm::dvec3 lo{}, hi{};
    if (depth > 6 || !brushes::bounds(b, lo, hi))
    {
        return; // (dropped: a sliver)
    }
    const glm::dvec3 size = hi - lo;
    const int        axis = size.x >= size.y && size.x >= size.z ? 0 : (size.y >= size.z ? 1 : 2);
    glm::dvec3       n{0.0};
    n[axis]        = 1.0;
    const double d = (lo[axis] + hi[axis]) * 0.5;
    fitFaces(deform::clipKeepInside(b, n, d, tex), tex, out, depth + 1);
    fitFaces(deform::clipKeepInside(b, -n, -d, tex), tex, out, depth + 1);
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
    for (za::SizeT k = 0; k + 1 < state.boxes.size(); k += 2)
    {
        if (!overlaps(plo, phi, state.boxes[k], state.boxes[k + 1]))
        {
            continue;
        }
        const za::Vector<deform::FacetPlane> facets = boxFacets(state.boxes[k], state.boxes[k + 1]);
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
void brushesIn(const glm::dvec3& lo, const glm::dvec3& hi, za::Vector<int>& out)
{
    const int n = hull::worldSolidCount();
    for (int i = 0; i < n; ++i)
    {
        if (state.kind[static_cast<za::SizeT>(i)] == skyKind)
        {
            continue;
        }
        glm::dvec3 blo{}, bhi{};
        if (hull::worldSolidBounds(i, blo, bhi) && overlaps(blo, bhi, lo, hi))
        {
            out.pushBack(i);
        }
    }
}

// worldcells: the boxes in the cells' index (vr_worldcells.hpp: by box number + 1). A box added at the end: its cells
// changed; else (a load's or a replica's boxes) all of them placed again and every cell changed.
void syncBoxCells()
{
    cells::ensureGrid();
    cells::DynIndex& d  = cells::boxIndex();
    const int        n  = static_cast<int>(state.boxes.size() / 2);
    const auto       lo = [](int i) { return glm::vec3{state.boxes[static_cast<za::SizeT>(i) * 2]}; };
    const auto       hi = [](int i) { return glm::vec3{state.boxes[static_cast<za::SizeT>(i) * 2 + 1]}; };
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
    hull::setCarved(state.promoted, state.boxes);
    syncBoxCells();
    ++state.version;
}

void addPromoted(int i)
{
    for (const int p : state.promoted)
    {
        if (p == i)
        {
            return;
        }
    }
    state.promoted.pushBack(i);
}

// ---------------------------------------------------------------------------------------------------------------------
// geomodprotect (vr_geomod.hpp, "Protected progression"): a breakable brush's part in a zone split into its surface
// layer (breakable) and its reinforced core (coreGroup).

// World brush i's faces toward open space (sampled just outside each as classifyWorld samples: its middle and points
// toward its corners and edges) as planes, and whether the wall is thin (open space again within twice `depth` straight
// in from one's middle). Pure data.
void openFaces(int i, double depth, za::Vector<deform::FacetPlane>& out, bool& thin)
{
    out.clear();
    thin = false;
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
        glm::dvec3 ctr{0.0};
        for (int k = 0; k < cnt; ++k)
        {
            ctr += pts[k];
        }
        ctr /= static_cast<double>(cnt);
        const glm::dvec3 off    = nrm * 0.25;
        bool             open   = false;
        const auto       sample = [&](const glm::dvec3& p)
        {
            if (open || p.x <= blo.x || p.y <= blo.y || p.z <= blo.z || p.x >= bhi.x || p.y >= bhi.y || p.z >= bhi.z)
            {
                return;
            }
            int cc = 0;
            (void)hull::worldSolidAt(p, cc);
            open = !solidOrSky(cc);
        };
        sample(ctr + off);
        for (int k = 0; k < cnt; ++k)
        {
            const glm::dvec3 mid = (pts[k] + pts[(k + 1) % cnt]) * 0.5;
            sample(ctr + (pts[k] - ctr) * 0.9 + off);
            sample(ctr + (pts[k] - ctr) * 0.5 + off);
            sample(ctr + (mid - ctr) * 0.9 + off);
        }
        if (!open)
        {
            return;
        }
        deform::FacetPlane f;
        f.n = nrm;
        f.d = d;
        out.pushBack(f);
        // Thin: from its middle straight in, open space again within twice the depth (the wall's other side, whatever
        // leaves the wall is split into).
        for (double s = 1.0; !thin && s <= 2.0 * depth + 1.0; s += 1.0)
        {
            const glm::dvec3 p  = ctr - nrm * s;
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
    bool thin = false;
    openFaces(i, state.coreDepth, open, thin);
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
            for (brushes::Brush& rest : deform::decomposeChunk(parts[k], facets, tex))
            {
                next.pushBack(ZA_MOVE(rest));
                nextCore.pushBack(0);
            }
            next.pushBack(ZA_MOVE(c));
            nextCore.pushBack(1);
        }
        parts = next;
        core  = nextCore;
    }
}

// A core piece's look: every face the core's (world-aligned), but one that is the map's surface as it was -- on the
// brush's own open face (a wall too thin for a layer), or with open space just outside it (a face only partly open,
// which the brush's samples missed: sampled again over the piece's own, smaller face).
void coreLook(brushes::Brush& piece, const za::Vector<deform::FacetPlane>& open)
{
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
        glm::dvec3 ctr{0.0};
        for (int k = 0; k < cnt; ++k)
        {
            ctr += pts[k];
        }
        ctr /= static_cast<double>(cnt);
        const glm::dvec3 off   = piece.faces[static_cast<za::SizeT>(face)].normal * 0.25;
        int              opens = 0;
        const auto       at    = [&](const glm::dvec3& p)
        {
            int c = 0;
            (void)hull::worldSolidAt(p + off, c);
            opens += solidOrSky(c) ? 0 : 1;
        };
        at(ctr);
        for (int k = 0; k < cnt; ++k)
        {
            at(ctr + (pts[k] - ctr) * 0.5);
        }
        s = 2 * opens > cnt + 1 ? 1 : 0; // (most of it open: a face touching the open along an edge is not)
    });
    for (za::SizeT k = 0; k < piece.faces.size(); ++k)
    {
        if (!surface[k])
        {
            q_strlcpy(piece.faces[k].texture, coreTexture(), sizeof(piece.faces[k].texture));
            brushes::defaultAlignment(piece.faces[k]);
        }
    }
}

// World brush i's pieces inside lo..hi (clipped to the box and the map's, split by the world's looks, less the earlier
// boxes, split at the protected zones' cores, fitted to a brush's planes) into `out`; how many of them are bedrock.
// Pure data: any thread (promote's pool).
int piecesOf(int i, const glm::dvec3& lo, const glm::dvec3& hi, const char* rockTex, za::Vector<brushes::Brush>& out)
{
    brushes::Brush b;
    int            contents = 0;
    char           tex[16]{};
    int            rocks = 0;
    if (!worldBrush(i, b, contents, tex))
    {
        return 0;
    }
    const brushes::Brush whole = b; // (geomodprotect: its open faces, its core's depth)
    // Clipped to the box and the map's box (outside it: outsidePieces' bedrock), the cut faces inside the solid the
    // brush's main texture.
    glm::dvec3 clo = lo, chi = hi, mlo{}, mhi{};
    if (mapBox(mlo, mhi))
    {
        clo = glm::max(clo, mlo);
        chi = glm::min(chi, mhi);
    }
    if (clo.x >= chi.x || clo.y >= chi.y || clo.z >= chi.z)
    {
        return 0;
    }
    for (const deform::FacetPlane& f : boxFacets(clo, chi))
    {
        b = deform::clipKeepInside(b, f.n, f.d, tex);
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
    splitByLooks(b, tex, looks, 0);
    for (brushes::Brush& look : looks)
    {
        textureFaces(look);
        lessEarlierBoxes(look, tex, less);
        for (brushes::Brush& piece : less)
        {
            parts.pushBack(ZA_MOVE(piece));
        }
    }
    const bool                     rock     = state.kind[static_cast<za::SizeT>(i)] == bedrock;
    const char*                    rockLook = rock ? rockTex : nullptr; // (geomodC: every bedrock face one dark rock)
    za::Vector<za::U8>             cores;
    za::Vector<deform::FacetPlane> open;
    if (!rock)
    {
        splitCores(i, whole, tex, parts, cores, open);
    }
    for (za::SizeT p = 0; p < parts.size(); ++p)
    {
        const brushes::Brush&      part   = parts[p];
        const bool                 isCore = p < cores.size() && cores[p];
        za::Vector<brushes::Brush> fitted;
        fitFaces(part, tex, fitted, 0);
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
            piece.group = rock ? bedrockGroup : isCore ? coreGroup : worldGroup;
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
    bool                                   on{false};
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
    int                                    waits{0}; // frames the made pieces waited for their slots (geomodquest)
    double                                 ms{0.0};  // the main thread's time in it
};
Staged staged; // seat-shared: the server's promote (one world)

} // namespace

void prepare()
{
    startClassify();
}

bool enabled()
{
    return vr_geomod.value != 0.f;
}

bool classified()
{
    return preparing.job.valid() || !state.kind.empty();
}

bool stage(const glm::dvec3& lo, const glm::dvec3& hi)
{
    cancelStaged(true);
    if (!serverReady())
    {
        return false;
    }
    if (static_cast<int>(state.boxes.size() / 2) >= maxBoxes)
    {
        Con_Printf("geomod: not carved: the map holds %d carved boxes at most\n", maxBoxes);
        return false;
    }
    const double t0 = Sys_DoubleTime();
    ensureClassified();
    (void)protectedZones(); // (geomodprotect: the zones made here, before the job; the pool reads them and the depth)
    state.coreDepth = za::max(0.0, static_cast<double>(vr_geomod_protect_depth.value));
    Staged& g       = staged;
    g               = Staged{};
    g.on            = true;
    g.lo            = lo;
    g.hi            = hi;
    brushesIn(lo, hi, g.met);
    nearScope(lo, hi);            // (the surfaces the pieces' faces are looked up on; until the pieces are taken)
    g.rockTex = bedrockTexture(); // (the map's textures listed here, not on the pool)
    (void)brushes::currentTexture();
    g.each.resize(g.met.size());
    g.rocks.resize(g.met.size(), 0);
    // The collision's carve after it: the promoted brushes with the met ones (addPromoted's order), the boxes with it.
    za::Vector<int> promoted = state.promoted;
    for (const int i : g.met)
    {
        bool has = false;
        for (const int q : promoted)
        {
            has = has || q == i;
        }
        if (!has)
        {
            promoted.pushBack(i);
        }
    }
    za::Vector<glm::dvec3> boxes = state.boxes;
    boxes.pushBack(lo);
    boxes.pushBack(hi);
    hull::postCarved(promoted, boxes);
    // geomodperf2: each world brush's pieces made on the job pool (pure data: the world's brushes and surfaces, the
    // boxes; each brush's own list), then taken in the brushes' order: the same pieces whatever ran where. geomodperf3:
    // the whole of it a job of its own, the frames going on meanwhile (advance polls it).
    g.job = jobs::async([]
    {
        Staged& j = staged;
        jobs::parallelFor(promoteSite,
                          j.met.size(),
                          1,
                          [&](za::SizeT begin, za::SizeT end)
        {
            for (za::SizeT k = begin; k < end; ++k)
            {
                j.rocks[k] = piecesOf(j.met[k], j.lo, j.hi, j.rockTex, j.each[k]);
            }
        });
    });
    g.ms  = (Sys_DoubleTime() - t0) * 1000.0;
    return true;
}

bool staging()
{
    return staged.on;
}

bool advance(double budgetMs, PromoteStats& st, bool& ok)
{
    Staged& g = staged;
    ok        = false;
    if (!g.on)
    {
        return true;
    }
    if (g.job.valid())
    {
        if (budgetMs < 1e9 && !g.job.ready())
        {
            return false; // (the pool still on it: the next frame)
        }
        g.job.wait();
        g.job = jobs::Future<void>{};
        nearUnscope();
        for (za::SizeT k = 0; k < g.met.size(); ++k)
        {
            g.bedrock += g.rocks[k];
            for (brushes::Brush& piece : g.each[k])
            {
                g.made.pushBack(ZA_MOVE(piece));
            }
        }
        g.each.clear();
        g.bedrock += outsidePieces(g.lo, g.hi, g.rockTex, g.made); // (geomodvoid: the region past the map's box)
    }
    const double          t0 = Sys_DoubleTime();
    const progs::ServerVm vm; // (the brushes' entities spawn in the server's VM)
    // The pieces made hidden, a few a frame (the frame's budget), all or none (the map's room: vr_brush_max at its load).
    while (g.next < g.made.size())
    {
        const int id = brushes::create(g.made[g.next], 0, true);
        if (id == 0)
        {
            Con_Printf("geomod: not carved: the world's %d pieces there did not fit (vr_brush_max)\n",
                       static_cast<int>(g.made.size()));
            cancelStaged(true);
            return true;
        }
        g.ids.pushBack(id);
        if (const brushes::Brush* b = brushes::find(id))
        {
            g.log.made.pushBack(*b); // (the record's: geomodnet)
        }
        ++g.next;
        if (g.next < g.made.size() && (Sys_DoubleTime() - t0) * 1000.0 >= budgetMs)
        {
            g.ms += (Sys_DoubleTime() - t0) * 1000.0;
            ++g.frames;
            return false;
        }
    }
    // All made, shown once each one's slot is written (geomodquest: their light laid out on the pool, their slots a
    // budget a frame; a second at 72 Hz at most, or a save's flush: now).
    for (const int id : g.ids)
    {
        if (!brushes::ready(id))
        {
            if (budgetMs < 1e9 && ++g.waits <= 72)
            {
                g.ms += (Sys_DoubleTime() - t0) * 1000.0;
                ++g.frames;
                return false;
            }
            brushes::settle();
            break;
        }
    }
    // Shown, and the box applied, in this one frame (the world's faces there discarded as the pieces come, the
    // collision's carve, the PVS's openings).
    for (const int id : g.ids)
    {
        brushes::show(id);
    }
    state.boxes.pushBack(g.lo);
    state.boxes.pushBack(g.hi);
    for (const int i : g.met)
    {
        addPromoted(i);
    }
    syncHull();
    {
        geomodnet::Recorder rec; // (the remote clients make it again: vr_geomod_net.cpp)
        rec.promote(g.lo, g.hi, g.log);
    }
    st          = PromoteStats{};
    st.promoted = static_cast<int>(g.met.size());
    st.pieces   = static_cast<int>(g.ids.size());
    st.bedrock  = g.bedrock;
    for (const brushes::Brush& piece : g.made)
    {
        st.core += piece.group == coreGroup ? 1 : 0;
    }
    st.ms     = g.ms + (Sys_DoubleTime() - t0) * 1000.0;
    st.frames = g.frames + 1;
    ok        = true;
    g         = Staged{};
    return true;
}

void cancelStaged(bool removePieces)
{
    Staged& g = staged;
    if (!g.on)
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
        for (const int id : g.ids)
        {
            (void)brushes::remove(id);
        }
    }
    g = Staged{}; // (the posted carve is dropped by the next setCarved)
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
    (void)worldBrush(i, whole, contents, tex);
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
    const double    radius = vr_geomod_protect.value != 0.f
                                 ? za::max(0.0, static_cast<double>(vr_geomod_protect_radius.value))
                                 : -2.0; // (off: none)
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

int boxCount()
{
    return static_cast<int>(state.boxes.size() / 2);
}

void box(int i, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::vec3{state.boxes[static_cast<za::SizeT>(i) * 2]};
    hi = glm::vec3{state.boxes[static_cast<za::SizeT>(i) * 2 + 1]};
}

const za::Vector<glm::dvec3>& boxList()
{
    return state.boxes;
}

const za::Vector<int>& promotedList()
{
    return state.promoted;
}

void setBoxes(const za::Vector<glm::dvec3>& boxes)
{
    cancelStaged(true);
    if (!serverReady())
    {
        return;
    }
    ensureClassified();
    state.boxes = boxes;
    state.promoted.clear();
    for (za::SizeT k = 0; k + 1 < state.boxes.size(); k += 2)
    {
        za::Vector<int> met;
        brushesIn(state.boxes[k], state.boxes[k + 1], met);
        for (const int i : met)
        {
            addPromoted(i);
        }
    }
    cellBoxes = -1; // (the cells' boxes all placed again: a list of the same length may hold others)
    syncHull();
}

unsigned version()
{
    return state.version;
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

bool textureAt(const glm::dvec3& at, const glm::dvec3& normal, char (&out)[16])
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
            found = true;
        }
    }
    if (found)
    {
        return true;
    }
    // The world's own surface there: on its plane, facing the same way, `at` within its polygon (an L of two looks on
    // one plane: their bounds overlap); else the first whose bounds hold it.
    const qmodel_t* m        = world();
    const Surf*     fallback = nullptr;
    for (const Surf& s : usableSurfaces())
    {
        if (glm::dot(s.normal, normal) <= 0.99 || za::abs(glm::dot(s.normal, at) - s.dist) >= 1.0 ||
            at.x < s.mins.x - 1.0 || at.y < s.mins.y - 1.0 || at.z < s.mins.z - 1.0 || at.x > s.maxs.x + 1.0 ||
            at.y > s.maxs.y + 1.0 || at.z > s.maxs.z + 1.0)
        {
            continue;
        }
        fallback      = fallback ? fallback : &s;
        int       pos = 0, neg = 0;
        const int n = s.s->numedges;
        for (int k = 0; k < n; ++k)
        {
            const int        i0 = m->surfedges[s.s->firstedge + k], i1 = m->surfedges[s.s->firstedge + (k + 1) % n];
            const float*     va = m->vertexes[i0 >= 0 ? m->edges[i0].v[0] : m->edges[-i0].v[1]].position;
            const float*     vb = m->vertexes[i1 >= 0 ? m->edges[i1].v[0] : m->edges[-i1].v[1]].position;
            const glm::dvec3 a{va[0], va[1], va[2]}, b{vb[0], vb[1], vb[2]};
            const double     side = glm::dot(glm::cross(b - a, at - a), s.normal);
            pos += side > 0.5 ? 1 : 0;
            neg += side < -0.5 ? 1 : 0;
        }
        if (pos == 0 || neg == 0)
        {
            q_strlcpy(out, texOf(*s.s)->name, sizeof(out));
            return true;
        }
    }
    if (fallback)
    {
        q_strlcpy(out, texOf(*fallback->s)->name, sizeof(out));
        return true;
    }
    return false;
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
    for (za::SizeT k = 0; k + 1 < state.boxes.size(); k += 2)
    {
        const glm::dvec3& lo = state.boxes[k];
        const glm::dvec3& hi = state.boxes[k + 1];
        saveText += va("// qvrgeo %.3f %.3f %.3f %.3f %.3f %.3f\n", lo.x, lo.y, lo.z, hi.x, hi.y, hi.z);
    }
    return saveText.cStr();
}

void readSaveLines(const char* text)
{
    pendingBoxes.clear();
    pendingRestore = true;
    for (const char* p = text ? strstr(text, "// qvrgeo ") : nullptr; p; p = strstr(p + 1, "// qvrgeo "))
    {
        double v[6]{};
        if (sscanf(p, "// qvrgeo %lf %lf %lf %lf %lf %lf", &v[0], &v[1], &v[2], &v[3], &v[4], &v[5]) == 6)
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
    if (pendingBoxes.empty() || !serverReady())
    {
        return;
    }
    const za::Vector<glm::dvec3> boxes = pendingBoxes;
    pendingBoxes.clear();
    setBoxes(boxes);
    geomodwater::settleNext(); // (its floods back as they were: worked out from the boxes and pieces, no rise)
    geomodnet::noteLoaded();   // (the remote clients get its pieces as they are: no carve of theirs made them)
}

} // namespace qvr::geomod

// ---------------------------------------------------------------------------------------------------------------------
// Collision's bridge (vr_api_phys.h): world.c's world clip and SV_PointContents. Main thread.

extern "C" int VR_GeomodClipWorld(const float* start, const float* mins, const float* maxs, const float* end, trace_t* trace)
{
    using namespace qvr;
    if (geomod::boxCount() == 0)
    {
        return 0;
    }
    const glm::vec3 s{start[0], start[1], start[2]}, e{end[0], end[1], end[2]};
    const glm::vec3 mn{mins[0], mins[1], mins[2]}, mx{maxs[0], maxs[1], maxs[2]};
    if (!hull::carvedReach(glm::min(s, e) + mn - 1.f, glm::max(s, e) + mx + 1.f))
    {
        return 0;
    }
    const bool clips = mx.x > mn.x || mx.y > mn.y || mx.z > mn.z; // (a body's box meets the clip brushes; a point not)
    return hull::carvedTrace(s, mn, mx, e, clips, *trace) ? 1 : 0;
}

extern "C" int VR_GeomodPointContents(const float* p, int* contents)
{
    using namespace qvr;
    if (geomod::boxCount() == 0)
    {
        return 0;
    }
    const glm::vec3 q{p[0], p[1], p[2]};
    int             c = 0;
    if (!hull::carvedContents(q, c))
    {
        return 0;
    }
    if (c != CONTENTS_SOLID)
    {
        // (worldcells: the brushes in the point's cell, not every brush)
        const glm::dvec3 d{q};
        cells::forEachIn(cells::brushIndex(),
                         q,
                         q,
                         [&](int id)
        {
            const brushes::Brush* bp = c == CONTENTS_SOLID ? nullptr : brushes::find(id);
            if (!bp || !geomod::isWorldPiece(bp->group))
            {
                return;
            }
            const brushes::Brush& b = *bp;
            for (const brushes::Face& f : b.faces)
            {
                if (glm::dot(d, f.normal) - f.dist >= 0.0)
                {
                    return;
                }
            }
            c = CONTENTS_SOLID;
        });
    }
    if (c <= CONTENTS_CURRENT_0 && c >= CONTENTS_CURRENT_DOWN)
    {
        c = CONTENTS_WATER;
    }
    if (c == CONTENTS_EMPTY)
    {
        c = geomodwater::contents(p, c); // (a crater flooded from a liquid it broke into: vr_geomod_water.cpp)
    }
    *contents = c;
    return 1;
}
