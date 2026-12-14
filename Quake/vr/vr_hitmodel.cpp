// vr_hitmodel.cpp -- see vr_hitmodel.hpp.

#include "q_types.h"
#include "vr_geom_closest.hpp"
#include "vr_tracy.h"
#include "vr_hitmodel_internal.hpp"
#include "glm/fwd.hpp"
#include "vr_ad.hpp" // AD support: small pellets retain precise model/corpse impacts.
#include "vr_animsmooth.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/vector_relational.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "zone.h"
#include "mathlib.h"
#include "protocol.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "modelgen.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/Memcmp.hpp"
#include "vr_engine_render.hpp"
#include "vr_hitmodel.hpp"
#include "vr_profile.h"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_misc_a.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_drawnpose.hpp"
#include "vr_edictindex.hpp"
#include "vr_held.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "vr_jobs.hpp"
#include "vr_lines.hpp"
#include "vr_modelcollide.hpp"
#include "vr_mpavatar.hpp"
#include "vr_playerhit.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_mem.hpp"
#include "vr_ragdoll.hpp"
#include "vr_region_shared.h"
#include "vr_render.hpp"
#include "vr_seat.hpp"
#include "vr_flatplay.hpp"

#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Copy.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Algorithm/Iota.hpp"
#include "Zancle/Algorithm/NthElement.hpp"
#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_zancle.hpp"

namespace qvr::hitmodel
{
using namespace detail;

namespace
{

void resetZones();

constexpr int leafSize = 4;

// ----------------------------------------------------------------------------
// A model's triangles in a hierarchy, and each pose's bounds of its nodes.

// The model's data as a Quake alias model's, or none. `loaded`: its data only if already in the cache (Cache_Check,
// which loads nothing: no other model's data moves); else loaded if need be (Mod_Extradata).
[[nodiscard]] const aliashdr_t* quakeAlias(const qmodel_t* model, bool loaded = false)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    auto*       m   = const_cast<qmodel_t*>(model);
    const auto* hdr = static_cast<const aliashdr_t*>(loaded ? Cache_Check(&m->cache) : Mod_Extradata(m));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0 || hdr->numverts <= 0 || hdr->numposes <= 0 || hdr->numbones)
    {
        return nullptr;
    }
    return hdr;
}

[[nodiscard]] int restPoseOf(const aliashdr_t* hdr)
{
    for (int f = 0; f < hdr->numframes; f++)
    {
        if (!q_strncasecmp(hdr->frames[f].name, "stand", 5))
        {
            return hdr->frames[f].firstpose;
        }
    }
    // Chthon's model and its kin (id's boss.mdl, MG3's lavaman.mdl) begin under the lava (rise*): they stand in walk1.
    if (!q_strncasecmp(hdr->frames[0].name, "rise", 4))
    {
        for (int f = 0; f < hdr->numframes; f++)
        {
            if (!q_strncasecmp(hdr->frames[f].name, "walk", 4))
            {
                return hdr->frames[f].firstpose;
            }
        }
    }
    return hdr->frames[0].firstpose;
}

void build(Mesh& m, const aliashdr_t* hdr)
{
    const auto t0 = za::Clock::nowNanoseconds();
    m             = Mesh{};
    m.hdr         = hdr;
    m.numverts    = hdr->numverts;
    m.numposes    = hdr->numposes;
    m.restPose    = za::clamp(restPoseOf(hdr), 0, hdr->numposes - 1);

    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        const za::U16 a = mesh[indexes[i]].vertindex, b = mesh[indexes[i + 1]].vertindex, c = mesh[indexes[i + 2]].vertindex;
        if (a != b && b != c && a != c && a < hdr->numverts && b < hdr->numverts && c < hdr->numverts)
        {
            m.tris.pushBack({a, b, c});
        }
    }
    if (m.tris.empty() || m.tris.size() > 65535)
    {
        return;
    }
    const trivertx_t* poses = posesOf(hdr);
    const glm::vec3   hs{hdr->scale[0], hdr->scale[1], hdr->scale[2]};

    // Which way the triangles wind: the signed volume they enclose at rest (outward normals give a positive one).
    {
        const trivertx_t* v   = poses + static_cast<za::SizeT>(m.restPose) * m.numverts;
        double            vol = 0.;
        for (const auto& t : m.tris)
        {
            const glm::vec3 a = raw(v[t[0]]) * hs, b = raw(v[t[1]]) * hs, c = raw(v[t[2]]) * hs;
            vol += glm::dot(a, glm::cross(b, c));
        }
        m.winding = vol < 0. ? -1.f : 1.f;
    }

    // The hierarchy, over the triangles' centroids averaged over all the poses (one layout serves every pose).
    const za::SizeT       n = m.tris.size();
    za::Vector<glm::vec3> centroid(n, glm::vec3{0.f});
    for (int p = 0; p < m.numposes; p++)
    {
        const trivertx_t* v = poses + static_cast<za::SizeT>(p) * m.numverts;
        for (za::SizeT i = 0; i < n; i++)
        {
            const auto& t = m.tris[i];
            centroid[i] += raw(v[t[0]]) + raw(v[t[1]]) + raw(v[t[2]]);
        }
    }
    za::Vector<za::U32> order(n);
    za::iota(order.begin(), order.end(), 0u);
    m.nodes.reserve(n / 2 + 1);
    const auto split = [&](auto&& self, za::U32 lo, za::U32 hi) -> void
    {
        const auto idx = static_cast<za::U32>(m.nodes.size());
        m.nodes.pushBack({});
        if (hi - lo <= static_cast<za::U32>(leafSize))
        {
            m.nodes[idx].first = lo;
            m.nodes[idx].count = hi - lo;
            return;
        }
        glm::vec3 cmin{1e30f}, cmax{-1e30f};
        for (za::U32 i = lo; i < hi; i++)
        {
            cmin = glm::min(cmin, centroid[order[i]]);
            cmax = glm::max(cmax, centroid[order[i]]);
        }
        const glm::vec3 ext  = cmax - cmin;
        const int       axis = ext.x >= ext.y && ext.x >= ext.z ? 0 : ext.y >= ext.z ? 1 : 2;
        const za::U32   mid  = (lo + hi) / 2;
        // (The median by the axis: a tie's sides are the partition's. Zancle's nthElement splits some ties otherwise than
        // std::nth_element did: vr_hitmodel_bench 5000 on e1m1, e2m1 and e1m3, 9 monsters, the same hits but for 83 of
        // 45000 rays (a zombie's and a fiend's) meeting another of two triangles at the same place: the same t and normal.)
        za::nthElement(order.begin() + lo, order.begin() + mid, order.begin() + hi, [&](za::U32 a, za::U32 b) {
            return centroid[a][axis] < centroid[b][axis];
        });
        self(self, lo, mid);
        m.nodes[idx].first = static_cast<za::U32>(m.nodes.size()); // the right child
        self(self, mid, hi);
    };
    split(split, 0u, static_cast<za::U32>(n));
    const auto skips = [&](auto&& self, za::U32 idx, za::U32 skip) -> void
    {
        m.nodes[idx].skip = skip;
        if (m.nodes[idx].count == 0)
        {
            const za::U32 right = m.nodes[idx].first;
            self(self, idx + 1, right);
            self(self, right, skip);
        }
    };
    skips(skips, 0u, static_cast<za::U32>(m.nodes.size()));
    za::Vector<za::Array<za::U16, 3>> sorted(n);
    for (za::SizeT i = 0; i < n; i++)
    {
        sorted[i] = m.tris[order[i]];
    }
    m.tris = ZA_MOVE(sorted);

    // Each pose's bounds of each node (children after their parent: from the last node back).
    const za::SizeT nn = m.nodes.size();
    m.bounds.resize(nn * static_cast<za::SizeT>(m.numposes));
    for (int p = 0; p < m.numposes; p++)
    {
        const trivertx_t* v = poses + static_cast<za::SizeT>(p) * m.numverts;
        Bounds*           b = m.bounds.data() + nn * static_cast<za::SizeT>(p);
        for (za::SizeT i = nn; i-- > 0;)
        {
            const Node& nd = m.nodes[i];
            za::U8      lo[3]{255, 255, 255}, hi[3]{0, 0, 0};
            if (nd.count)
            {
                for (za::U32 k = nd.first; k < nd.first + nd.count; k++)
                {
                    for (const za::U16 vi : m.tris[k])
                    {
                        for (int a = 0; a < 3; a++)
                        {
                            lo[a] = za::min(lo[a], v[vi].v[a]);
                            hi[a] = za::max(hi[a], v[vi].v[a]);
                        }
                    }
                }
            }
            else
            {
                const Bounds& l = b[i + 1];
                const Bounds& r = b[nd.first];
                for (int a = 0; a < 3; a++)
                {
                    lo[a] = za::min(l.lo[a], r.lo[a]);
                    hi[a] = za::max(l.hi[a], r.hi[a]);
                }
            }
            za::copy(lo, lo + 3, b[i].lo);
            za::copy(hi, hi + 3, b[i].hi);
        }
    }
    m.valid   = true;
    m.buildMs = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0);
}

// The model's hierarchy (made now if it has none yet: a model precached after the map loaded).
} // namespace
namespace detail
{
const Mesh* meshOf(int index, const qmodel_t* model, const aliashdr_t*& hdr)
{
    hdr = nullptr;
    if (!model || index <= 0 || index >= MAX_MODELS)
    {
        return nullptr;
    }
    hdr = quakeAlias(model);
    if (!hdr)
    {
        return nullptr;
    }
    Mesh* m = byIndexModel[index] == model ? byIndex[index] : nullptr;
    if (!m || m->hdr != hdr)
    {
        m = &qza::stableAt<Mesh>(meshes, model->name);
        if (m->hdr != hdr || m->numverts != hdr->numverts || m->numposes != hdr->numposes)
        {
            build(*m, hdr);
        }
        byIndex[index]      = m;
        byIndexModel[index] = model;
    }
    return m->valid ? m : nullptr;
}
} // namespace detail
namespace
{

// ----------------------------------------------------------------------------
// The client's lerp, kept on the server (r_alias.c R_SetupAliasFrame, R_SetupEntityTransform; cl_parse.c).

[[nodiscard]] int poseAt(const aliashdr_t* hdr, float frameValue, double time, float* interval)
{
    int frame = static_cast<int>(frameValue);
    if (frame < 0 || frame >= hdr->numframes)
    {
        frame = 0;
    }
    int       pose     = hdr->frames[frame].firstpose;
    const int numposes = hdr->frames[frame].numposes;
    if (interval)
    {
        *interval = 0.f;
    }
    if (numposes > 1 && hdr->frames[frame].interval > 0.f)
    {
        pose += static_cast<int>(time / hdr->frames[frame].interval) % numposes;
        if (interval)
        {
            *interval = hdr->frames[frame].interval;
        }
    }
    return za::clamp(pose, 0, hdr->numposes - 1);
}

[[nodiscard]] bool isTarget(edict_t* ent)
{
    if (!ent || ent->free || !((int)ent->v.flags & FL_MONSTER))
    {
        return false;
    }
    const int solid = static_cast<int>(ent->v.solid);
    return solid == SOLID_SLIDEBOX || solid == SOLID_BBOX || solid == SOLID_NOT_BUT_TOUCHABLE;
}

// Where and how `ent` is drawn now.

// A skinned body's (a ragdoll's, an armed humanoid's as drawn) node bounds: its model's hierarchy (Mesh::nodes, the
// same layout) refit to the skinned vertices. Each node's box round its vertices (world) and the largest part of their
// normals on each axis: a vertex grown by g moves at most g times that, so one refit serves every growth.
struct SkinBounds
{
    glm::vec3 lo{0.f}, hi{0.f}, n{0.f};
};

// A ragdoll's skinned vertices for the test under way (drawnOf; the server's frame: the main thread), and their bounds.
struct RagdollScratch
{
    za::Vector<glm::vec3>  pos, nor;
    za::Vector<SkinBounds> tree;
    auto                   members()
    {
        return mem::list(pos, nor, tree);
    }
};
mem::Scratch<RagdollScratch> ragdollScratch{"hit model ragdolls"};

// Each armed humanoid's bounds, refit once a making of its mesh (drawnpose::armedMesh's build: a frame's shots and
// blows share it; archive/PERF_1102.md, "Follow-up: a triangle hierarchy").
struct SkinTree
{
    int                    num{0};
    za::U32                build{0};
    const Mesh*            mesh{nullptr};
    za::Vector<SkinBounds> nodes;
};
[[nodiscard]] za::SizeT heldBytes(const SkinTree& x) // (vr_mem.hpp)
{
    return mem::heldBytes(x.nodes);
}
struct SkinTrees
{
    za::Vector<SkinTree> trees; // (one an entity: its last)
    auto                 members()
    {
        return mem::list(trees);
    }
};
mem::Cache<SkinTrees> skinTrees{"hit model skinned bounds", mem::MapChange | mem::ModelReload};
constexpr za::SizeT   maxSkinTrees = 256; // (past it: all begun again)

// The model's hierarchy refit to skinned vertices `pos` and normals `nor` (children after their parent: from the end).
void refit(const Mesh& m, const glm::vec3* pos, const glm::vec3* nor, za::Vector<SkinBounds>& out)
{
    stats.refits++;
    const za::SizeT nn = m.nodes.size();
    out.resize(nn);
    for (za::SizeT j = nn; j-- > 0;)
    {
        const Node& nd = m.nodes[j];
        SkinBounds& b  = out[j];
        if (nd.count == 0)
        {
            const SkinBounds& l = out[j + 1];
            const SkinBounds& r = out[nd.first];
            b.lo                = glm::min(l.lo, r.lo);
            b.hi                = glm::max(l.hi, r.hi);
            b.n                 = glm::max(l.n, r.n);
            continue;
        }
        b.lo = glm::vec3{1e30f};
        b.hi = glm::vec3{-1e30f};
        b.n  = glm::vec3{0.f};
        for (za::U32 k = nd.first; k < nd.first + nd.count; k++)
        {
            for (const za::U16 vi : m.tris[k])
            {
                b.lo = glm::min(b.lo, pos[vi]);
                b.hi = glm::max(b.hi, pos[vi]);
                b.n  = glm::max(b.n, glm::abs(nor[vi]));
            }
        }
    }
}

// Skinned body d's node bounds: an armed humanoid's kept by its mesh's making, a ragdoll's made now.
[[nodiscard]] const SkinBounds* skinBoundsOf(const Drawn& d)
{
    if (d.build == 0u)
    {
        refit(*d.mesh, d.skinned, d.skinnedN, ragdollScratch.tree);
        return ragdollScratch.tree.data();
    }
    za::Vector<SkinTree>& trees = skinTrees.trees;
    SkinTree*             t     = nullptr;
    for (SkinTree& x : trees)
    {
        if (x.num == d.num)
        {
            t = &x;
            break;
        }
    }
    if (t && t->build == d.build && t->mesh == d.mesh)
    {
        return t->nodes.data();
    }
    if (!t)
    {
        if (trees.size() >= maxSkinTrees)
        {
            trees.clear(); // (entities gone: begun again)
        }
        trees.pushBack(SkinTree{});
        t      = &trees.back();
        t->num = d.num;
    }
    t->build = d.build;
    t->mesh  = d.mesh;
    refit(*d.mesh, d.skinned, d.skinnedN, t->nodes);
    return t->nodes.data();
}

// The entity's own scale as drawn: QC's `scale` (as the network carries it) times a prop's Size; not its model's.
float entityScale(edict_t* ent)
{
    float es = 1.f;
    if (const eval_t* val = GetEdictFieldValue(ent, qcvm->extfields.scale); val && val->_float)
    {
        es = ENTSCALE_DECODE(ENTSCALE_ENCODE(val->_float));
    }
    return es * props::drawnSize(modelOf(ent)); // a prop's Size (Held Object Offsets)
}

// The drawn shapes (vr_hitmodel_drawn; shapeOf): each entity's last, in the world, kept while its lerp, place and time
// are the same (a frame's shots, blows and armour queries share one; lag compensation's rewound pose is another).
struct ShapeKey
{
    const Mesh*        mesh{nullptr};
    double             time{-1.};
    int                frame{-1};
    int                pose0{-1}, pose1{0}, pose2{0};
    float              blend{0.f}, span0{0.f}, span1{0.f};
    glm::mat3          A{1.f};
    glm::vec3          b{0.f};
    [[nodiscard]] bool operator==(const ShapeKey& o) const
    {
        return mesh == o.mesh && time == o.time && frame == o.frame && pose0 == o.pose0 && pose1 == o.pose1 &&
               pose2 == o.pose2 && blend == o.blend && span0 == o.span0 && span1 == o.span1 && A == o.A && b == o.b;
    }
};
struct Shape
{
    ShapeKey              key;
    bool                  drawn{false}; // false: Quake's blend now (no spline, no rebuild): the bytes' lerp
    za::U32               build{0};
    za::Vector<glm::vec3> pos, nor;      // world: the vertices and their normals (the posed triangles', area-weighted)
    bool                  hasNor{false}; // `nor` made for this key (Drawn::deferNormals: only once needed)
    glm::vec3             lo{0.f}, hi{0.f}; // `pos`'s box
    bool                  boxOnly{false};   // (hitbox9) `pos` not made for this key: lo, hi its sure box (serverBox)
};
[[nodiscard]] za::SizeT heldBytes(const Shape& x) // (vr_mem.hpp)
{
    return mem::heldBytes(x.pos) + mem::heldBytes(x.nor);
}
struct Shapes
{
    za::Vector<Shape> byNum;
    za::U32           builds{0};
    auto              members()
    {
        return mem::list(byNum, builds);
    }
};
mem::Cache<Shapes> shapes{"hit model drawn shapes",
                          mem::MapChange | mem::ModelReload}; // seat-shared: the drawn shapes by entity number (model data)

// vr_hitmodel_points_subset 2's check (drawnVertexPoints: the vertices alone against the whole shape's)
struct PointsCheck
{
    int compared{0};
    int differed{0};
};
PointsCheck pointsCheck; // seat-shared: a debug comparison's counts

// Shape s's vertex normals (the posed triangles', area-weighted), from its world vertices.
void shapeNormalsMade(Shape& s, const Mesh& m)
{
    s.nor.assign(s.pos.size(), glm::vec3{0.f});
    for (const auto& t : m.tris)
    {
        const glm::vec3 n = glm::cross(s.pos[t[1]] - s.pos[t[0]], s.pos[t[2]] - s.pos[t[0]]) * m.winding;
        s.nor[t[0]] += n;
        s.nor[t[1]] += n;
        s.nor[t[2]] += n;
    }
    for (glm::vec3& n : s.nor)
    {
        const float len = glm::length(n);
        n               = len > 1e-9f ? n / len : glm::vec3{0.f, 0.f, 1.f};
    }
    s.hasNor = true;
}

// d (drawnOf's lerp of the bytes) as the renderer draws it: its vertices from animsmooth::serverPoints, carried as a
// skinned body (`shaped`) so the hierarchy is refit to them once a making (skinBoundsOf). Quake's blend now: d unchanged.
void shapeOf(edict_t* ent, Drawn& d)
{
    const int num = d.num;
    if (num <= 0 || d.mesh->numverts <= 0)
    {
        return;
    }
    za::Vector<Shape>& all = shapes.byNum;
    if (all.size() <= static_cast<za::SizeT>(num))
    {
        all.resize(static_cast<za::SizeT>(num) + 1);
    }
    Shape& s = all[static_cast<za::SizeT>(num)];
    const ShapeKey key{d.mesh, poseNow(), host_framecount, d.pose0, d.pose1, d.pose2, d.blend, d.span0, d.span1, d.A, d.b};
    animsmooth::ServerLerp l;
    l.pose0          = d.pose0;
    l.pose1          = d.pose1;
    l.pose2          = d.pose2;
    l.blend          = d.blend;
    l.span0          = d.span0;
    l.span1          = d.span1;
    const bool fresh = !(s.key == key);
    if (fresh)
    {
        s.key     = key;
        s.boxOnly = false;
    }
    // (hitbox9) A segment's test (lazyShape): the shape's sure box first, in the world (its centre moved, its half
    // sizes through |A|); the vertices only once a test meets it (shapeMade)
    if (fresh && d.lazyShape)
    {
        QVR_TRACY_SCOPE(zoneSureBox, "hit model: sure box");
        const double t0 = Sys_DoubleTime();
        glm::vec3    lo, hi;
        if (animsmooth::serverBox(const_cast<qmodel_t*>(modelOf(ent)), l, lo, hi))
        {
            const glm::vec3 c = (lo + hi) * 0.5f, e = (hi - lo) * 0.5f;
            const glm::vec3 wc = d.A * c + d.b;
            glm::vec3       we{0.f};
            for (int col = 0; col < 3; col++)
            {
                we += glm::abs(d.A[col]) * e[col];
            }
            s.lo      = wc - we;
            s.hi      = wc + we;
            s.boxOnly = true;
            s.drawn   = true;
            s.hasNor  = false;
        }
        stats.bounds++;
        stats.boundNs += (Sys_DoubleTime() - t0) * 1e9;
    }
    if (s.boxOnly && d.lazyShape)
    {
        d.shapePending = true;
        d.shapeLo      = s.lo;
        d.shapeHi      = s.hi;
        return;
    }
    if (fresh || s.boxOnly)
    {
        QVR_TRACY_SCOPE(zoneShape, "hit model: drawn shape");
        const double    t0 = Sys_DoubleTime();
        const za::SizeT nv = static_cast<za::SizeT>(d.mesh->numverts);
        s.boxOnly          = false;
        s.pos.resize(nv);
        s.drawn  = animsmooth::serverPoints(const_cast<qmodel_t*>(modelOf(ent)), l, s.pos.data(), d.mesh->numverts);
        s.hasNor = false;
        if (s.drawn)
        {
            s.lo = glm::vec3{1e30f};
            s.hi = glm::vec3{-1e30f};
            for (glm::vec3& p : s.pos)
            {
                p    = d.A * p + d.b;
                s.lo = glm::min(s.lo, p);
                s.hi = glm::max(s.hi, p);
            }
            if (!d.deferNormals)
            {
                shapeNormalsMade(s, *d.mesh);
            }
            shapes.builds = (shapes.builds + 1u) & 0x7fffffffu;
            s.build = 0x80000000u | shapes.builds; // (never an armed body's making: skinBoundsOf keeps one an entity)
        }
        stats.shapes++;
        stats.shapesDrawn += s.drawn ? 1 : 0;
        stats.shapeNs += (Sys_DoubleTime() - t0) * 1e9;
    }
    if (!s.drawn)
    {
        return;
    }
    if (!s.hasNor && !d.deferNormals)
    {
        shapeNormalsMade(s, *d.mesh); // (kept from a test that deferred them: made now, the same)
    }
    d.skinned  = s.pos.data();
    d.skinnedN = s.hasNor ? s.nor.data() : nullptr;
    d.shapeLo  = s.lo;
    d.shapeHi  = s.hi;
    d.build    = vr_hitmodel_skin_keep.value != 0.f ? s.build : 0u;
    d.shaped   = true;
}

// (deepquest2) A drawn shape's deferred normals (Drawn::deferNormals) made now, for a test that meets its box.
void shapeNormals(Drawn& d)
{
    if (!d.shaped || d.skinnedN)
    {
        return;
    }
    Shape& s = shapes.byNum[static_cast<za::SizeT>(d.num)];
    if (!s.hasNor)
    {
        shapeNormalsMade(s, *d.mesh);
    }
    d.skinnedN = s.nor.data();
}

// (hitbox9) A pending drawn shape (Drawn::shapePending: its sure box met) made now: its vertices, as shapeOf makes them.
void shapeMade(edict_t* ent, Drawn& d)
{
    d.shapePending = false;
    d.lazyShape    = false;
    shapeOf(ent, d);
}

// (deepquest2) Whether segment a + dir t (t in 0..maxT) misses a drawn shape's vertices' box grown by more than
// firstCrossing's root ever is (a normal's part at most 1, its margins, 0.1 more): then it crosses none of its
// triangles, and a shaped body has no start inside (inside()): the same answer without its normals or refit.
[[nodiscard]] bool shapeBoxMissed(const Drawn& d, const glm::vec3& a, const glm::vec3& dir, float grow, float maxT)
{
    const float g  = za::fabs(grow) * 1.001f + 0.1f;
    float       t0 = 0.f, t1 = maxT;
    for (int k = 0; k < 3; k++)
    {
        const float pad = g + (d.shapeHi[k] - d.shapeLo[k]) * 1e-3f + 0.05f;
        const float lo = d.shapeLo[k] - pad, hi = d.shapeHi[k] + pad;
        if (za::fabs(dir[k]) < 1e-9f)
        {
            if (a[k] < lo || a[k] > hi)
            {
                return true;
            }
            continue;
        }
        const float inv = 1.f / dir[k];
        float       ta = (lo - a[k]) * inv, tb = (hi - a[k]) * inv;
        if (ta > tb)
        {
            za::genericSwap(ta, tb);
        }
        t0 = za::max(t0, ta);
        t1 = za::min(t1, tb);
        if (t0 > t1)
        {
            return true;
        }
    }
    return false;
}

} // namespace
namespace detail
{
bool drawnOf(edict_t* ent, Drawn& d, bool asDrawn, bool shape)
{
    const int index = static_cast<int>(ent->v.modelindex);
    d.mesh          = meshOf(index, modelOf(ent), d.hdr);
    if (!d.mesh)
    {
        return false;
    }
    const double now = poseNow();
    d.origin         = vec(ent->v.origin);
    d.angles         = vec(ent->v.angles);
    d.pose1 = d.pose2 = poseAt(d.hdr, ent->v.frame, now, nullptr);
    d.blend           = 0.f;
    const int num     = NUM_FOR_EDICT(ent);
    if (num >= 0 && num < static_cast<int>(tracks.size()) && !checkNoLerp)
    {
        const Track& t = tracks[static_cast<za::SizeT>(num)];
        if (t.model == modelOf(ent) && t.seen >= now - 0.25 && t.seen >= ent->freetime)
        {
            const qmodel_t* model = modelOf(ent);
            const bool lerpModels = r_lerpmodels.value && !((model->flags & MOD_NOLERP) && r_lerpmodels.value != 2);
            d.pose1               = t.prevPose;
            d.pose2               = t.pose;
            d.pose0               = t.pose0;
            d.span0               = t.span0;
            d.span1               = t.poseDur;
            d.blend = lerpModels ? za::clamp(static_cast<float>(now - t.poseStart) / za::max(t.poseDur, 1e-3f), 0.f, 1.f)
                                 : 1.f;
            if (t.step && r_lerpmove.value)
            {
                const float mb = za::clamp(static_cast<float>(now - t.moveStart) / za::max(t.moveDur, 1e-3f), 0.f, 1.f);
                d.origin       = t.prevOrigin + (t.origin - t.prevOrigin) * mb;
                glm::vec3 da   = t.angles - t.prevAngles;
                for (int i = 0; i < 3; i++)
                {
                    da[i] = da[i] > 180.f ? da[i] - 360.f : da[i] < -180.f ? da[i] + 360.f : da[i];
                }
                d.angles = t.prevAngles + da * mb;
            }
        }
    }
    if (d.blend <= 0.f)
    {
        d.pose2 = d.pose1;
    }
    else if (d.blend >= 1.f)
    {
        d.pose1 = d.pose2;
        d.blend = 0.f;
    }

    // vr_render.cpp's transform: R * S(scale) * [network scale about model_scale_origin] * T(scale_origin) *
    // S(hdr scale) * T(model_offset).
    using namespace progs;
    const FieldOffsets& f   = fields();
    const glm::vec3     ns  = glm::vec3{1.f} + fieldVec(ent, f.model_scale);
    const glm::vec3     so  = fieldVec(ent, f.model_scale_origin);
    const glm::vec3     off = fieldVec(ent, f.model_offset);
    const float         es  = entityScale(ent);
    const glm::vec3     hs{d.hdr->scale[0], d.hdr->scale[1], d.hdr->scale[2]};
    const glm::vec3     ho{d.hdr->scale_origin[0], d.hdr->scale_origin[1], d.hdr->scale_origin[2]};
    d.L = es * ns * hs;
    d.l = es * (so * (glm::vec3{1.f} - ns) + ns * (ho + hs * off));
    d.R = held::axesFromAngles(&d.angles[0], false);
    d.A = d.R * glm::mat3{glm::vec3{d.L.x, 0.f, 0.f}, glm::vec3{0.f, d.L.y, 0.f}, glm::vec3{0.f, 0.f, d.L.z}};
    if (za::fabs(glm::determinant(d.A)) < 1e-9f)
    {
        return false;
    }
    d.Ainv        = glm::inverse(d.A);
    d.b           = d.origin + d.R * d.l;
    d.invNetScale = glm::vec3{1.f} / glm::max(glm::abs(ns), glm::vec3{1e-3f});
    d.num         = num;
    d.build       = 0u;
    // A ragdoll: its mesh as its parts carry it (the triangles tested one by one: the hierarchy's bounds are its
    // frames').
    // (Both kept while unchanged, not copied: ragdoll::skinnedView, drawnpose::armedMeshView. The same vertices as made
    // afresh, bit for bit; `build` names the making, so the hierarchy refit to it is kept too: skinBoundsOf.)
    QVR_TRACY_SCOPE(zoneSkinnedOf, "hit model: skinned/armed");
    const glm::vec3* skinPos   = nullptr;
    const glm::vec3* skinNor   = nullptr;
    za::SizeT        skinCount = 0;
    za::U32          skinBuild = 0u;
    if (vr_hitmodel_skin_keep.value == 0.f)
    {
        if (ragdoll::skinnedVertices(NUM_FOR_EDICT(ent), ragdollScratch.pos, &ragdollScratch.nor) &&
            ragdollScratch.pos.size() >= static_cast<za::SizeT>(d.mesh->numverts))
        {
            d.skinned  = ragdollScratch.pos.data();
            d.skinnedN = ragdollScratch.nor.data();
            d.pose2    = d.pose1;
            d.blend    = 0.f;
        }
        else if (asDrawn && !checkNoLerp && drawnpose::armedMesh(ent, ragdollScratch.pos, &ragdollScratch.nor, &d.build) &&
                 ragdollScratch.pos.size() >= static_cast<za::SizeT>(d.mesh->numverts))
        {
            d.skinned  = ragdollScratch.pos.data();
            d.skinnedN = ragdollScratch.nor.data();
            d.pose2    = d.pose1;
            d.blend    = 0.f;
        }
    }
    else if (ragdoll::skinnedView(NUM_FOR_EDICT(ent), skinPos, skinNor, skinCount, skinBuild) &&
             skinCount >= static_cast<za::SizeT>(d.mesh->numverts))
    {
        d.skinned  = skinPos;
        d.skinnedN = skinNor;
        d.build    = skinBuild;
        d.pose2    = d.pose1;
        d.blend    = 0.f;
    }
    // An armed humanoid alive: its body as drawn on the authored rig (drawnpose::armedMesh: its posed arms, its takes,
    // its hit reactions), not its animation frame: a shot at its drawn arm meets that arm (archive/ROUND23.md, "Armed
    // humanoids: shots and grip spheres from the drawn pose"). Not for `asDrawn` false (vertexPoint: the frame's own
    // vertices, its arms' inputs) nor vr_hitmodel_check's frame comparison.
    else if (asDrawn && !checkNoLerp && drawnpose::armedMeshView(ent, skinPos, skinNor, skinCount, skinBuild) &&
             skinCount >= static_cast<za::SizeT>(d.mesh->numverts))
    {
        d.skinned  = skinPos;
        d.skinnedN = skinNor;
        d.build    = skinBuild;
        d.pose2    = d.pose1;
        d.blend    = 0.f;
    }
    // Any other body: its lerp as the renderer draws it (the spline, the skeleton rebuild), not the stored bytes' blend:
    // a shot at the drawn arm meets that arm, the armour's pieces and debris start where drawn (archive/ROUND26.md "drawnhits")
    if (!d.skinned && asDrawn && shape && !checkNoLerp && vr_hitmodel_drawn.value != 0.f)
    {
        shapeOf(ent, d);
    }
    return true;
}
} // namespace detail
namespace
{

// A vertex as drawn (the blend of its two poses), in the world, grown by `grow` along its normal.

// ----------------------------------------------------------------------------
// The segment against the grown triangles.

struct Found
{
    float     t{2.f};
    za::U32   tri{0};
    float     u{0.f}, v{0.f};
    bool      front{true};
    glm::vec3 faceN{0.f, 0.f, 1.f};
};

// The drawn vertices a test uses, each made once (a vertex is shared by about six triangles).
struct VertCache
{
    za::Vector<za::U32>   stamp;
    za::Vector<glm::vec3> pos;
    za::U32               now{0};

    void begin(int numverts)
    {
        if (stamp.size() < static_cast<za::SizeT>(numverts))
        {
            stamp.clear();
            stamp.resize(static_cast<za::SizeT>(numverts), 0u);
            pos.resize(static_cast<za::SizeT>(numverts));
        }
        if (++now == 0u)
        {
            za::fill(stamp, 0u);
            now = 1u;
        }
    }
};
VertCache vcache;

// The first crossing of a..a+dir (t 0..maxT) with the triangles grown by `grow`: the hierarchy nearest node first.
bool firstCrossing(const Drawn& d, const glm::vec3& a, const glm::vec3& dir, float grow, float maxT, Found& f)
{
    const Mesh& m  = *d.mesh;
    const Verts vs = vertsOf(d);
    vcache.begin(m.numverts);
    const auto vert = [&](za::U16 vi) -> const glm::vec3&
    {
        if (vcache.stamp[vi] != vcache.now)
        {
            vcache.stamp[vi] = vcache.now;
            vcache.pos[vi]   = vs.at(d, vi, grow);
        }
        return vcache.pos[vi];
    };
    // A ragdoll, an armed humanoid as drawn: the hierarchy refit to its skinned vertices (world; its frames' bounds
    // don't hold them), each node's box grown by its normals' largest parts times `grow`, and a margin for the
    // crossing's rounding (never a triangle missed: the same hits as testing every triangle, archive/PERF_1102.md).
    const SkinBounds* sk = d.skinned ? skinBoundsOf(d) : nullptr;
    const glm::vec3   sb = sk ? a : d.Ainv * (a - d.b);
    const glm::vec3   db = sk ? dir : d.Ainv * dir;
    const float       g  = za::fabs(grow);
    glm::vec3         e, inv;
    for (int i = 0; i < 3; i++)
    {
        e[i]   = sk ? (sk[0].hi[i] - sk[0].lo[i]) * 1e-3f + 0.05f
                    : grow * glm::length(glm::vec3{d.Ainv[0][i], d.Ainv[1][i], d.Ainv[2][i]}) + 0.01f;
        inv[i] = za::fabs(db[i]) < 1e-9f ? 0.f : 1.f / db[i];
    }
    const za::SizeT nn    = m.nodes.size();
    const Bounds*   b1    = m.bounds.data() + nn * static_cast<za::SizeT>(d.pose1);
    const Bounds*   b2    = m.bounds.data() + nn * static_cast<za::SizeT>(d.pose2);
    const bool      two   = d.pose1 != d.pose2;
    float           best  = maxT;
    bool            found = false;
    // Where the segment enters node i's bounds (grown), or a value past `best`.
    const auto enter = [&](za::U32 i)
    {
        stats.nodes++;
        float t0 = 0.f, t1 = best;
        for (int k = 0; k < 3; k++)
        {
            float lo, hi;
            if (sk)
            {
                lo = sk[i].lo[k] - g * sk[i].n[k];
                hi = sk[i].hi[k] + g * sk[i].n[k];
            }
            else
            {
                lo = b1[i].lo[k];
                hi = b1[i].hi[k];
                if (two)
                {
                    lo = za::min(lo, static_cast<float>(b2[i].lo[k]));
                    hi = za::max(hi, static_cast<float>(b2[i].hi[k]));
                }
            }
            lo -= e[k];
            hi += e[k];
            if (inv[k] == 0.f)
            {
                if (sb[k] < lo || sb[k] > hi)
                {
                    return 1e30f;
                }
                continue;
            }
            float ta = (lo - sb[k]) * inv[k], tb = (hi - sb[k]) * inv[k];
            if (ta > tb)
            {
                za::genericSwap(ta, tb);
            }
            t0 = za::max(t0, ta);
            t1 = za::min(t1, tb);
            if (t0 > t1)
            {
                return 1e30f;
            }
        }
        return t0;
    };
    struct Entry
    {
        za::U32 node;
        float   t;
    };
    // Triangle k against the segment: the nearest crossing so far kept.
    const auto test = [&](za::U32 k)
    {
        stats.tris++;
        const auto&      t  = m.tris[k];
        const glm::vec3& p0 = vert(t[0]);
        const glm::vec3  e1 = vert(t[1]) - p0, e2 = vert(t[2]) - p0;
        const glm::vec3  pv  = glm::cross(dir, e2);
        const float      det = glm::dot(e1, pv);
        if (za::fabs(det) < 1e-12f)
        {
            return;
        }
        const float     id = 1.f / det;
        const glm::vec3 tv = a - p0;
        const float     u  = glm::dot(tv, pv) * id;
        if (u < 0.f || u > 1.f)
        {
            return;
        }
        const glm::vec3 qv = glm::cross(tv, e1);
        const float     v  = glm::dot(dir, qv) * id;
        if (v < 0.f || u + v > 1.f)
        {
            return;
        }
        const float tt = glm::dot(e2, qv) * id;
        // (a skinned body's tie: the first triangle, as when they were all tested in order)
        if (tt < 0.f || tt > best || (tt == best && !(sk && found && k < f.tri)))
        {
            return;
        }
        best    = tt;
        found   = true;
        f.t     = tt;
        f.tri   = k;
        f.u     = u;
        f.v     = v;
        f.faceN = glm::cross(e1, e2) * m.winding;
        f.front = glm::dot(dir, f.faceN) < 0.f;
    };
    za::Array<Entry, 64> stack{};
    int                  sp = 0;
    if (const float t = enter(0); t <= best)
    {
        stack[sp++] = {0u, t};
    }
    while (sp > 0)
    {
        const Entry top = stack[--sp];
        if (top.t > best)
        {
            continue;
        }
        const Node& nd = m.nodes[top.node];
        if (nd.count == 0)
        {
            const za::U32 l = top.node + 1, r = nd.first;
            const float   tl = enter(l), tr = enter(r);
            // The nearer one popped first.
            if (tl <= tr)
            {
                if (tr <= best && sp < 64)
                {
                    stack[sp++] = {r, tr};
                }
                if (tl <= best && sp < 64)
                {
                    stack[sp++] = {l, tl};
                }
            }
            else
            {
                if (tl <= best && sp < 64)
                {
                    stack[sp++] = {l, tl};
                }
                if (tr <= best && sp < 64)
                {
                    stack[sp++] = {r, tr};
                }
            }
            continue;
        }
        for (za::U32 k = nd.first; k < nd.first + nd.count; k++)
        {
            test(k);
        }
    }
    return found;
}

// Whether `p` is within the model's bounds as drawn (the frame's and the next's, or a ragdoll's skinned ones, grown by
// `grow`).
bool withinBounds(const Drawn& d, const glm::vec3& p, float grow)
{
    if (d.skinned)
    {
        const SkinBounds* sk = skinBoundsOf(d);
        if (!sk)
        {
            return true; // (not known: as before, a crossing on the way out is a start inside)
        }
        const glm::vec3 g = glm::abs(sk[0].n) * za::fabs(grow) + glm::vec3{0.05f};
        return glm::all(glm::greaterThanEqual(p, sk[0].lo - g)) && glm::all(glm::lessThanEqual(p, sk[0].hi + g));
    }
    const Mesh&     m  = *d.mesh;
    const za::SizeT nn = m.nodes.size();
    const Bounds&   r1 = m.bounds[nn * static_cast<za::SizeT>(d.pose1)];
    const Bounds&   r2 = m.bounds[nn * static_cast<za::SizeT>(d.pose2)];
    const glm::vec3 lo = glm::min(glm::vec3{r1.lo[0], r1.lo[1], r1.lo[2]}, glm::vec3{r2.lo[0], r2.lo[1], r2.lo[2]});
    const glm::vec3 hi = glm::max(glm::vec3{r1.hi[0], r1.hi[1], r1.hi[2]}, glm::vec3{r2.hi[0], r2.hi[1], r2.hi[2]});
    const glm::vec3 pb = d.Ainv * (p - d.b);
    for (int i = 0; i < 3; i++)
    {
        const float e = grow * glm::length(glm::vec3{d.Ainv[0][i], d.Ainv[1][i], d.Ainv[2][i]}) + 0.01f;
        if (pb[i] < lo[i] - e || pb[i] > hi[i] + e)
        {
            return false;
        }
    }
    return true;
}

// Whether `p` is inside the model grown by `grow`: a ray onwards along `dir` first crosses its surface on the way out.
bool inside(const Drawn& d, const glm::vec3& p, glm::vec3 dir, float grow)
{
    if (d.skinned)
    {
        return false; // (a ragdoll: only its surface's crossings)
    }
    if (!withinBounds(d, p, grow))
    {
        return false;
    }
    const Mesh&     m   = *d.mesh;
    const za::SizeT nn  = m.nodes.size();
    const Bounds&   r1  = m.bounds[nn * static_cast<za::SizeT>(d.pose1)];
    const Bounds&   r2  = m.bounds[nn * static_cast<za::SizeT>(d.pose2)];
    const glm::vec3 lo  = glm::min(glm::vec3{r1.lo[0], r1.lo[1], r1.lo[2]}, glm::vec3{r2.lo[0], r2.lo[1], r2.lo[2]});
    const glm::vec3 hi  = glm::max(glm::vec3{r1.hi[0], r1.hi[1], r1.hi[2]}, glm::vec3{r2.hi[0], r2.hi[1], r2.hi[2]});
    const float     len = glm::length(dir);
    dir                 = len > 1e-6f ? dir / len : glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 wlo = d.A * lo, whi = d.A * hi;
    const float     reach = glm::length(whi - wlo) + 2.f * grow + 2.f;
    Found           f;
    return firstCrossing(d, p, dir * reach, grow, 1.f, f) && !f.front;
}

// ----------------------------------------------------------------------------
// The last hit (restPoint), and what the debug view shows (vr_debug_hits).

struct Last
{
    int       num{-1};
    double    time{-1.};
    za::U32   tri{0};
    float     u{0.f}, v{0.f};
    glm::vec3 point{0.f}, surface{0.f};
};
Last last;

struct Event
{
    double                  when{0.};
    bool                    hit{false};
    Class                   klass{Class::Guns};
    int                     num{0};
    glm::vec3               a{0.f}, b{0.f}; // the segment (to its hit)
    glm::vec3               point{0.f}, surface{0.f}, normal{0.f};
    za::Array<glm::vec3, 3> tri{};
    float                   grow{0.f};
    za::Vector<glm::vec3>   wire; // the model as drawn then (3 a triangle)
};
za::Vector<Event>   events; // the latest last
constexpr za::SizeT maxEvents = 12;
constexpr double    eventLife = 4.;

const char* className(Class c)
{
    switch (c)
    {
        case Class::Guns:
            return "guns";
        case Class::Grapple:
            return "grapple";
        case Class::Melee:
            return "melee";
        case Class::Thrown:
            return "thrown";
    }
    return "?";
}

void record(edict_t* ent, const Drawn& d, const glm::vec3& a, const glm::vec3& b, float grow, Class c, const Hit* hit, const Found* f)
{
    if (!vr_debug_hits.value || cls.state == ca_dedicated)
    {
        return;
    }
    if (!hit && (vr_debug_hits.value < 2.f || c == Class::Melee))
    {
        return;
    }
    if (!hit) // a miss shown only if it went through its box (grown by the radius): the shots the model stopped counting
    {
        const glm::vec3 lo = vec(ent->v.absmin) - glm::vec3{grow}, hi = vec(ent->v.absmax) + glm::vec3{grow};
        const glm::vec3 dir = b - a;
        float           t0 = 0.f, t1 = 1.f;
        for (int k = 0; k < 3; k++)
        {
            if (za::fabs(dir[k]) < 1e-9f)
            {
                if (a[k] < lo[k] || a[k] > hi[k])
                {
                    return;
                }
                continue;
            }
            float ta = (lo[k] - a[k]) / dir[k], tb = (hi[k] - a[k]) / dir[k];
            if (ta > tb)
            {
                za::genericSwap(ta, tb);
            }
            t0 = za::max(t0, ta);
            t1 = za::min(t1, tb);
            if (t0 > t1)
            {
                return;
            }
        }
    }
    Event e;
    e.when         = vr_gametime;
    e.hit          = hit != nullptr;
    e.klass        = c;
    e.num          = NUM_FOR_EDICT(ent);
    e.a            = a;
    e.b            = hit ? hit->point : b;
    e.grow         = grow;
    const Verts vs = vertsOf(d);
    e.wire.reserve(d.mesh->tris.size() * 3);
    for (const auto& t : d.mesh->tris)
    {
        for (const za::U16 vi : t)
        {
            e.wire.pushBack(vs.at(d, vi, 0.f));
        }
    }
    if (hit)
    {
        e.point   = hit->point;
        e.surface = hit->surface;
        e.normal  = hit->normal;
        if (f)
        {
            const auto& t = d.mesh->tris[f->tri];
            e.tri         = {vs.at(d, t[0], 0.f), vs.at(d, t[1], 0.f), vs.at(d, t[2], 0.f)};
        }
    }
    if (events.size() >= maxEvents)
    {
        events.erase(events.begin());
    }
    const char* name = PR_GetString(ent->v.classname);
    if (hit)
    {
        Con_Printf("hit model: %s %d (%s, grown %.1f): at %.1f %.1f %.1f, on the model %.1f %.1f %.1f%s\n",
                   name,
                   e.num,
                   className(c),
                   grow,
                   hit->point.x,
                   hit->point.y,
                   hit->point.z,
                   hit->surface.x,
                   hit->surface.y,
                   hit->surface.z,
                   hit->startInside ? " (started inside)" : "");
    }
    else
    {
        Con_Printf("hit model: %s %d (%s, grown %.1f): through its box, the model missed\n", name, e.num, className(c), grow);
    }
    events.pushBack(ZA_MOVE(e));
}

} // namespace

bool target(edict_t* ent)
{
    if (!isTarget(ent))
    {
        return false;
    }
    const aliashdr_t* hdr = nullptr;
    return meshOf(static_cast<int>(ent->v.modelindex), modelOf(ent), hdr) != nullptr;
}

bool hasMesh(edict_t* ent)
{
    if (!ent || ent->free)
    {
        return false;
    }
    const aliashdr_t* hdr = nullptr;
    return meshOf(static_cast<int>(ent->v.modelindex), modelOf(ent), hdr) != nullptr;
}

float tolerance(Class c)
{
    switch (c)
    {
        case Class::Guns:
            return za::max(0.f, vr_hit_tolerance_guns.value);
        case Class::Grapple:
            return za::max(0.f, vr_hit_tolerance_grapple.value);
        // The melee probe is the tolerance times its size multiplier (vr_hit_melee_scale, Combat > Hit Detection >
        // Melee Hitbox Size). The striking points' own thickness (QC's VR_MELEE_RADIUS, 3 units) and the broad-phase
        // box are not part of it: what connects, not how big a monster's model is drawn to a blow.
        case Class::Melee:
            return za::max(0.f, vr_hit_tolerance_melee.value * za::clamp(vr_hit_melee_scale.value, 0.25f, 4.f));
        case Class::Thrown:
            return za::max(0.f, vr_hit_tolerance_thrown.value);
    }
    return 0.f;
}

bool segment(edict_t* ent, const glm::vec3& a, const glm::vec3& b, float radius, float maxT, Class c, Hit& out)
{
    Drawn d;
    d.deferNormals = vr_debug_hits.value == 0.f; // (deepquest2: the debug view draws what it tested)
    d.lazyShape    = d.deferNormals && boxCheckMode != 2 && boxCheckMode != 3; // (hitbox9)
    if (!drawnOf(ent, d))
    {
        return false;
    }
    const auto t0 = za::Clock::nowNanoseconds();
    stats.narrow++;
    const glm::vec3 dir   = b - a;
    const float     reach = za::min(maxT, 1.f);
    Found           f;
    bool            crossed = false, in = false;
    // (hitbox9) A drawn shape's sure box (animsmooth::serverBox: it holds every vertex) missed: its box below is missed
    // too (it lies within the sure one, and shapeBoxMissed's growth only grows with the box), so the answer is that
    // skip's, a miss, with no vertices made at all (vr_hitmodel_boxcheck 1 makes them anyway: every vertex inside the
    // sure box, and the whole test's answer, counted)
    const bool sureSkip = d.shapePending && shapeBoxMissed(d, a, dir, radius, reach);
    if (d.shapePending && (!sureSkip || boxCheckMode == 1))
    {
        const glm::vec3 lo = d.shapeLo, hi = d.shapeHi;
        const long long outsideBefore = stats.boundOutside;
        shapeMade(ent, d);
        if (sureSkip)
        {
            stats.boundChecked++;
            for (int i = 0; d.shaped && i < d.mesh->numverts; i++)
            {
                const glm::vec3 p = d.skinned[i];
                stats.boundOutside += p.x < lo.x || p.y < lo.y || p.z < lo.z || p.x > hi.x || p.y > hi.y || p.z > hi.z ? 1 : 0;
            }
            stats.boundOutside += d.shaped ? 0 : 1; // (no shape after all: the box promised one)
            if (stats.boundOutside != outsideBefore)
            {
                Con_Printf("hitbox9 sure box error: %s %d, %lld vertices outside its sure box\n",
                           PR_GetString(ent->v.classname),
                           d.num,
                           stats.boundOutside - outsideBefore);
            }
            if (stats.boundChecked % 64 == 0) // (a test run's tally: QVR_HITMODEL_BOXCHECK=1)
            {
                Con_Printf("hitbox9 check: %lld checked, %lld vertices outside, %lld differed\n",
                           stats.boundChecked,
                           stats.boundOutside,
                           stats.boundDiffered);
            }
        }
    }
    stats.boundSkips += sureSkip ? 1 : 0;
    if (!d.shapePending)
    {
        // (deepquest2) A drawn shape's box missed: no normals, no refit, no crossing (vr_hitmodel_boxcheck: 1 also
        // tests it the whole way and counts a differing answer, 2 never skips)
        const bool skip = boxCheckMode != 2 && d.shaped && !d.skinnedN && shapeBoxMissed(d, a, dir, radius, reach);
        if (!skip || boxCheckMode == 1)
        {
            shapeNormals(d);
            crossed = firstCrossing(d, a, dir, radius, reach, f);
        }
        if (sureSkip && (crossed || inside(d, a, dir, radius)))
        {
            stats.boundDiffered++;
            Con_Printf("hitbox9 sure box error: %s %d, its skipped test met the model\n",
                       PR_GetString(ent->v.classname),
                       d.num);
        }
        if (skip)
        {
            stats.boxSkips++;
            if (boxCheckMode == 1)
            {
                stats.boxChecked++;
                stats.boxDiffered += crossed || inside(d, a, dir, radius) ? 1 : 0;
                crossed = false;
            }
        }
        // Started inside: its first crossing is on the way out, or it has none and a ray onwards leaves the model. A
        // first crossing on the way out from a start outside the model's bounds is not that: the line came in through a
        // seam or the grown mesh's folds (a knight's head from 70-300 units, 2026-11-09: a shot's or the flat
        // crosshair's line read as starting inside him, its point at its own start), and it meets the model there, from
        // behind.
        in = crossed ? !f.front && withinBounds(d, a, radius) : inside(d, a, dir, radius);
        if (sureSkip)
        {
            crossed = in = false; // (the skip's answer: checked above)
        }
    }
    const bool hit = crossed || in;
    out            = Hit{};
    if (in)
    {
        stats.insides++;
        out.t           = 0.f;
        out.startInside = true;
        out.point = out.surface = a; // (the model's place: the nearest triangle, restPoint)
        const float len         = glm::length(dir);
        out.normal              = len > 1e-6f ? -dir / len : glm::vec3{0.f, 0.f, 1.f};
        last                    = Last{};
    }
    else if (hit)
    {
        out.t           = f.t;
        out.point       = a + dir * f.t;
        const float len = glm::length(f.faceN);
        out.normal      = len > 1e-9f ? f.faceN / len : glm::vec3{0.f, 0.f, 1.f};
        if (!f.front)
        {
            out.normal = -out.normal; // (met from behind: the side it came from)
        }
        const Verts     vs = vertsOf(d);
        const auto&     t  = d.mesh->tris[f.tri];
        const glm::vec3 p0 = vs.at(d, t[0], 0.f), p1 = vs.at(d, t[1], 0.f), p2 = vs.at(d, t[2], 0.f);
        out.surface = p0 + (p1 - p0) * f.u + (p2 - p0) * f.v;
        out.tri     = static_cast<int>(f.tri);
        out.u       = f.u;
        out.v       = f.v;
        last        = Last{NUM_FOR_EDICT(ent), poseNow(), f.tri, f.u, f.v, out.point, out.surface};
    }
    if (hit)
    {
        stats.hits++;
    }
    else
    {
        stats.throughs++;
    }
    stats.ns += static_cast<double>(za::Clock::nowNanoseconds() - t0);
    record(ent, d, a, b, radius, c, hit ? &out : nullptr, hit && !in ? &f : nullptr);
    return hit;
}

bool clip(edict_t*         ent,
          const glm::vec3& a,
          const glm::vec3& b,
          const glm::vec3& mins,
          const glm::vec3& maxs,
          float            tol,
          Class            c,
          float            maxT,
          Hit&             out)
{
    stats.clips++;
    // The broad phase is Quake's: the boxes the engine's clip met (grown by the tolerance and the reach, world.c), and
    // here the model's own bounds as drawn (the hierarchy's root), not its box: an arm reaching out of it is hit too.
    // The mover: the largest sphere in its box.
    float moverRadius = 1e30f;
    for (int k = 0; k < 3; k++)
    {
        moverRadius = za::min(moverRadius, -mins[k], maxs[k]);
    }
    moverRadius = za::max(0.f, moverRadius);
    bool hit    = segment(ent, a, b, tol + moverRadius, maxT, c, out);
    // A part drawn as an entity of its own, not solid (QC .vr_hit_extra: the Armagon's torso on its legs): met as this
    // monster's, the nearer of the two.
    const int partOfs = qvr::progs::fields().vr_hit_extra;
    const int partNum = partOfs >= 0 ? qvr::progs::fieldInt(ent, partOfs) : 0;
    if (partNum != 0)
    {
        edict_t* part = PROG_TO_EDICT(partNum);
        Hit      h;
        if (part != ent && !part->free && part->v.modelindex > 0.f &&
            segment(part, a, b, tol + moverRadius, hit ? out.t : maxT, c, h) && (!hit || h.t < out.t))
        {
            out = h;
            hit = true;
        }
    }
    return hit;
}

namespace
{

// The point of triangle (a, b, c) nearest `p` (geom::closestOnTriangle): its squared distance from `p` to its nearest
// point, a + ab s + ac w.
[[nodiscard]] float nearestOnTri(const glm::vec3& a, const glm::vec3& b, const glm::vec3& c, const glm::vec3& p, float& s, float& w)
{
    glm::vec3 bary;
    (void)geom::closestOnTriangle(p, a, b, c, &bary);
    s                  = bary.y;
    w                  = bary.z;
    const glm::vec3 ab = b - a, ac = c - a;
    const glm::vec3 q = a + ab * s + ac * w;
    return glm::dot(q - p, q - p);
}

// The drawn triangle nearest `p` (nearestOnTri), and where on it: its squared distance.
float nearestDrawn(const Drawn& d, const glm::vec3& p, za::U32& tri, float& u, float& v)
{
    const Mesh& m    = *d.mesh;
    const Verts vs   = vertsOf(d);
    float       best = 1e30f;
    for (za::U32 k = 0; k < m.tris.size(); k++)
    {
        const auto& t = m.tris[k];
        float       s = 0.f, w = 0.f;
        const float dist = nearestOnTri(vs.at(d, t[0], 0.f), vs.at(d, t[1], 0.f), vs.at(d, t[2], 0.f), p, s, w);
        if (dist < best)
        {
            best = dist;
            tri  = k;
            u    = s;
            v    = w;
        }
    }
    return best;
}

} // namespace

namespace
{
// The triangle of `ent`'s model as drawn that the point `p` on it is on (restPoint's, restRegion's): the last hit's
// when `p` is its point, else the drawn triangle nearest `p`. False: `ent` is no target.
[[nodiscard]] bool struckTri(edict_t* ent, const glm::vec3& p, Drawn& d, za::U32& tri, float& u, float& v)
{
    if (!target(ent) || !drawnOf(ent, d))
    {
        return false;
    }
    const Mesh& m = *d.mesh;
    tri           = 0;
    u = v         = 0.f;
    const int num = NUM_FOR_EDICT(ent);
    if (last.num == num && last.time == poseNow() &&
        (glm::length(last.point - p) < 1.f || glm::length(last.surface - p) < 1.f) && last.tri < m.tris.size())
    {
        tri = last.tri;
        u   = last.u;
        v   = last.v;
    }
    else
    {
        (void)nearestDrawn(d, p, tri, u, v);
    }
    return true;
}
} // namespace

int restRegion(edict_t* ent, const glm::vec3& p)
{
    Drawn   d;
    za::U32 tri = 0;
    float   u = 0.f, v = 0.f;
    if (!struckTri(ent, p, d, tri, u, v))
    {
        return VR_REGION_NONE;
    }
    const auto& t = d.mesh->tris[tri];
    return cornersRegion(modelOf(ent), d.mesh->numverts, t[0], t[1], t[2]);
}

int detail::cornersRegion(const qmodel_t* model, int numverts, int a, int b, int c)
{
    qmodel_t*           mod = const_cast<qmodel_t*>(model);
    const ragdoll::Rig* rig = mod && ragdoll::eligible(mod) ? ragdoll::rigFor(mod) : nullptr;
    if (!rig || rig->numVerts != numverts)
    {
        return VR_REGION_NONE;
    }
    return ragdoll::triangleRegion(*rig, a, b, c);
}

bool restPoint(edict_t* ent, const glm::vec3& p, glm::vec3& out)
{
    Drawn   d;
    za::U32 tri = 0;
    float   u = 0.f, v = 0.f;
    if (!struckTri(ent, p, d, tri, u, v))
    {
        return false;
    }
    const Mesh& m = *d.mesh;
    // The same place on the standing pose, in its own space, placed at its origin and turned with its yaw.
    const trivertx_t* rest = posesOf(d.hdr) + static_cast<za::SizeT>(m.restPose) * m.numverts;
    const auto&       t    = m.tris[tri];
    const glm::vec3   r0 = raw(rest[t[0]]), r1 = raw(rest[t[1]]), r2 = raw(rest[t[2]]);
    const glm::vec3   local = d.L * (r0 + (r1 - r0) * u + (r2 - r0) * v) + d.l;
    const float       yaw[3]{0.f, ent->v.angles[1], 0.f};
    out = vec(ent->v.origin) + held::axesFromAngles(yaw, false) * local;
    return true;
}

bool nearest(edict_t* ent, const glm::vec3& p, Hit& out, float& dist)
{
    return target(ent) && nearestAny(ent, p, out, dist);
}

bool surfacePoint(edict_t* ent, int tri, float u, float v, glm::vec3& point, glm::vec3& normal)
{
    Drawn d;
    if (tri < 0 || !drawnOf(ent, d) || static_cast<za::SizeT>(tri) >= d.mesh->tris.size())
    {
        return false;
    }
    const Verts     vs = vertsOf(d);
    const auto&     t  = d.mesh->tris[static_cast<za::SizeT>(tri)];
    const glm::vec3 p0 = vs.at(d, t[0], 0.f), p1 = vs.at(d, t[1], 0.f), p2 = vs.at(d, t[2], 0.f);
    point             = p0 + (p1 - p0) * u + (p2 - p0) * v;
    const glm::vec3 n = glm::cross(p1 - p0, p2 - p0) * d.mesh->winding;
    normal            = glm::length(n) > 1e-9f ? glm::normalize(n) : glm::vec3{0.f, 0.f, 1.f};
    return true;
}

bool vertexPoint(edict_t* ent, int vert, glm::vec3& point)
{
    Drawn d;
    if (vert < 0 || !drawnOf(ent, d, false) || vert >= d.mesh->numverts) // (the frame's: the arms' inputs, QC modelvertex)
    {
        return false;
    }
    point = vertsOf(d).at(d, vert, 0.f);
    return true;
}

void vertexPoints(edict_t* ent, const int* verts, int n, const glm::vec3& fallback, glm::vec3* out)
{
    Drawn      d;
    const bool ok = drawnOf(ent, d, false);
    for (int i = 0; i < n; ++i)
    {
        out[i] = ok && verts[i] >= 0 && verts[i] < d.mesh->numverts ? vertsOf(d).at(d, verts[i], 0.f) : fallback;
    }
}

bool drawnPlace(edict_t* ent, glm::vec3& origin, glm::vec3& angles)
{
    Drawn d;
    if (!drawnOf(ent, d, false))
    {
        return false;
    }
    origin = d.origin;
    angles = d.angles;
    return true;
}

float drawnScale(edict_t* ent)
{
    using namespace progs;
    const glm::vec3 ns = glm::vec3{1.f} + fieldVec(ent, fields().model_scale);
    return entityScale(ent) * (ns.x + ns.y + ns.z) / 3.f;
}

bool drawnVertexPoints(edict_t* ent, const int* verts, int n, glm::vec3* out)
{
    Drawn d;
    // (vr_hitmodel_points_subset: the drawn shape's vertices asked for alone, animsmooth::serverPoints on just them: the
    // same values as shapeOf's whole body, which a body out of view made again every frame for 3 anchors: a worn pack's
    // place, agarmor::packWhere; questopt: ~16 us a wearer on the PC, hip1m1's 23 wearers 3+ ms a frame on the Quest)
    const bool subset = vr_hitmodel_points_subset.value != 0.f;
    if (!drawnOf(ent, d, true, !subset))
    {
        return false;
    }
    if (subset && !d.skinned && !checkNoLerp && vr_hitmodel_drawn.value != 0.f && d.num > 0)
    {
        animsmooth::ServerLerp l;
        l.pose0 = d.pose0;
        l.pose1 = d.pose1;
        l.pose2 = d.pose2;
        l.blend = d.blend;
        l.span0 = d.span0;
        l.span1 = d.span1;
        if (animsmooth::serverPoints(const_cast<qmodel_t*>(modelOf(ent)), l, out, n, verts))
        {
            for (int i = 0; i < n; i++)
            {
                out[i] = d.A * out[i] + d.b;
            }
            if (vr_hitmodel_points_subset.value == 2.f) // the check: the whole shape's too, compared bit for bit
            {
                Drawn       whole;
                bool        same = drawnOf(ent, whole) && whole.mesh == d.mesh;
                const Verts wv   = vertsOf(whole);
                for (int i = 0; same && i < n; i++)
                {
                    const glm::vec3 w = wv.at(whole, verts[i], 0.f);
                    same              = !ZA_MEMCMP(&w, &out[i], sizeof(w));
                }
                pointsCheck.compared++;
                pointsCheck.differed += same ? 0 : 1;
                if (pointsCheck.compared % 2000 == 0)
                {
                    Con_Printf("vr_hitmodel_points_subset check: %d compared, %d differed\n",
                               pointsCheck.compared,
                               pointsCheck.differed);
                }
            }
            return true;
        }
    }
    const Verts vs = vertsOf(d);
    for (int i = 0; i < n; i++)
    {
        if (verts[i] < 0 || verts[i] >= d.mesh->numverts)
        {
            return false;
        }
        out[i] = vs.at(d, verts[i], 0.f);
    }
    return true;
}

bool detail::relerp(Drawn& d, const DrawnLerp& lerp)
{
    if (d.skinned && !d.shaped)
    {
        return true; // (a ragdoll's parts, an armed humanoid's skinned body: drawn as the hit model has them)
    }
    d.skinned = d.skinnedN = nullptr; // (the server's drawn shape: another lerp now)
    d.shaped               = false;
    d.build                = 0u;
    if (lerp.pose1 < 0 || lerp.pose2 < 0 || lerp.pose1 >= d.hdr->numposes || lerp.pose2 >= d.hdr->numposes)
    {
        return false;
    }
    d.pose1  = lerp.pose1;
    d.pose2  = lerp.pose2;
    d.blend  = lerp.blend;
    d.origin = lerp.origin;
    d.angles = lerp.angles;
    d.R      = held::axesFromAngles(&d.angles[0], false);
    d.A      = d.R * glm::mat3{glm::vec3{d.L.x, 0.f, 0.f}, glm::vec3{0.f, d.L.y, 0.f}, glm::vec3{0.f, 0.f, d.L.z}};
    if (za::fabs(glm::determinant(d.A)) < 1e-9f)
    {
        return false;
    }
    d.Ainv = glm::inverse(d.A);
    d.b    = d.origin + d.R * d.l;
    return true;
}

bool clientLerp(entity_t* e, DrawnLerp& out)
{
    if (!e || !e->model || e->model->type != mod_alias)
    {
        return false;
    }
    VR_AliasLerpNow(e, &out.pose1, &out.pose2, &out.blend);
    if (out.pose1 == out.pose2)
    {
        out.blend = 0.f; // (as R_AliasTransform)
    }
    render::drawnPlace(*e, out.origin, out.angles);
    out.entity = e;
    return true;
}

bool drawnVertexPoints(edict_t* ent, const DrawnLerp& lerp, const int* verts, int n, glm::vec3* out)
{
    Drawn d;
    if (!drawnOf(ent, d, true, false) || !relerp(d, lerp))
    {
        return false;
    }
    // The vertices as the shader draws them (the spline, the swing, the rebuild: the renderer's own rows), when the
    // client entity is drawn with this model (a listen server's: the same model, the same header)
    if (!d.skinned && lerp.entity && vr_armour_on_drawn.value != 0.f && lerp.entity->model &&
        Mod_Extradata(lerp.entity->model) == static_cast<const void*>(d.hdr) &&
        animsmooth::drawnPoints(lerp.entity, lerp.pose1, lerp.pose2, lerp.blend, verts, n, out))
    {
        for (int i = 0; i < n; i++)
        {
            out[i] = d.A * out[i] + d.b;
        }
        return true;
    }
    const Verts vs = vertsOf(d);
    for (int i = 0; i < n; i++)
    {
        if (verts[i] < 0 || verts[i] >= d.mesh->numverts)
        {
            return false;
        }
        out[i] = vs.at(d, verts[i], 0.f);
    }
    return true;
}

float skinCrossing(edict_t* ent, const glm::vec3& a, const glm::vec3& b)
{
    Drawn d;
    if (!drawnOf(ent, d))
    {
        return -1.f;
    }
    Found f;
    return firstCrossing(d, a, b - a, 0.f, 1.f, f) ? f.t : -1.f;
}

bool nearestAny(edict_t* ent, const glm::vec3& p, Hit& out, float& dist)
{
    Drawn d;
    if (!drawnOf(ent, d) || d.mesh->tris.empty())
    {
        return false;
    }
    za::U32 tri = 0;
    float   u = 0.f, v = 0.f;
    dist               = za::sqrt(nearestDrawn(d, p, tri, u, v));
    const Verts     vs = vertsOf(d);
    const auto&     t  = d.mesh->tris[tri];
    const glm::vec3 p0 = vs.at(d, t[0], 0.f), p1 = vs.at(d, t[1], 0.f), p2 = vs.at(d, t[2], 0.f);
    out         = Hit{};
    out.surface = out.point = p0 + (p1 - p0) * u + (p2 - p0) * v;
    const glm::vec3 n       = glm::cross(p1 - p0, p2 - p0) * d.mesh->winding;
    out.normal              = glm::length(n) > 1e-9f ? glm::normalize(n) : glm::vec3{0.f, 0.f, 1.f};
    out.tri                 = static_cast<int>(tri);
    out.u                   = u;
    out.v                   = v;
    return true;
}

namespace
{

// The model posed by pose() (nearestPosed's): its vertices as drawn, in the world, and each triangle's bounds (grown by
// posedSlack); the main thread's (the server's frame).
struct PosedScratch
{
    za::Vector<glm::vec3> verts;
    za::Vector<glm::vec3> triLo, triHi;
    auto                  members()
    {
        return mem::list(verts, triLo, triHi);
    }
};
mem::Scratch<PosedScratch> posedScratch{"hit model posed"};

struct Posed
{
    const Mesh* mesh{nullptr};
    glm::vec3   lo{0.f}, hi{0.f}; // all its vertices' bounds (grown by posedSlack)
    za::U32     seed{0};          // the triangle the last point found nearest (the next point's first bound)
    bool        seeded{false};
};
Posed posed;

// Units the posed bounds are grown by: more than the rounding of a nearest point (a few ulps of the world's
// coordinates) can take it out of its triangle's bounds, so a bound's distance is never more than a found distance.
constexpr float posedSlack = 0.03f;

// The squared distance from `p` to the box (lo, hi): 0 inside.
[[nodiscard]] float boxDist2(const glm::vec3& p, const glm::vec3& lo, const glm::vec3& hi)
{
    const glm::vec3 d = glm::max(glm::max(lo - p, p - hi), glm::vec3{0.f});
    return glm::dot(d, d);
}

} // namespace

bool pose(edict_t* ent)
{
    posed = Posed{};
    Drawn d;
    if (!target(ent) || !drawnOf(ent, d) || d.mesh->tris.empty())
    {
        return false;
    }
    const Mesh&            m     = *d.mesh;
    const Verts            vs    = vertsOf(d);
    za::Vector<glm::vec3>& verts = posedScratch.verts;
    verts.clear();
    glm::vec3 lo{1e30f}, hi{-1e30f};
    for (int vi = 0; vi < m.numverts; vi++)
    {
        verts.pushBack(vs.at(d, vi, 0.f));
        lo = glm::min(lo, verts.back());
        hi = glm::max(hi, verts.back());
    }
    za::Vector<glm::vec3>& triLo = posedScratch.triLo;
    za::Vector<glm::vec3>& triHi = posedScratch.triHi;
    triLo.clear();
    triHi.clear();
    for (const auto& t : m.tris)
    {
        const glm::vec3 &a = verts[t[0]], &b = verts[t[1]], &c = verts[t[2]];
        triLo.pushBack(glm::min(glm::min(a, b), c) - posedSlack);
        triHi.pushBack(glm::max(glm::max(a, b), c) + posedSlack);
    }
    posed.mesh = &m;
    posed.lo   = lo - posedSlack;
    posed.hi   = hi + posedSlack;
    return true;
}

bool nearestPosed(const glm::vec3& p, float beyond, Hit& out, float& dist)
{
    const Mesh&      m     = *posed.mesh;
    const glm::vec3* verts = posedScratch.verts.data();
    const float      far2  = boxDist2(p, posed.lo, posed.hi);
    if (far2 > beyond * beyond)
    {
        dist = za::sqrt(far2);
        return false;
    }
    // nearestDrawn's search over the posed vertices (its ties too: the first triangle at the least distance), a
    // triangle passed over when its bounds are no nearer than the nearest so far, or farther than the seed (the last
    // point's triangle: the least is no farther than it).
    const glm::vec3* triLo = posedScratch.triLo.data();
    const glm::vec3* triHi = posedScratch.triHi.data();
    float            bound = 1e30f;
    if (posed.seeded)
    {
        const auto& t = m.tris[posed.seed];
        float       s = 0.f, w = 0.f;
        bound = nearestOnTri(verts[t[0]], verts[t[1]], verts[t[2]], p, s, w);
    }
    float         best = 1e30f;
    za::U32       tri  = 0;
    float         u = 0.f, v = 0.f;
    const za::U32 count = static_cast<za::U32>(m.tris.size());
    for (za::U32 k = 0; k < count; k++)
    {
        const float lb = boxDist2(p, triLo[k], triHi[k]);
        if (lb >= best || lb > bound)
        {
            continue;
        }
        const auto& t = m.tris[k];
        float       s = 0.f, w = 0.f;
        const float d2 = nearestOnTri(verts[t[0]], verts[t[1]], verts[t[2]], p, s, w);
        if (d2 < best)
        {
            best = d2;
            tri  = k;
            u    = s;
            v    = w;
        }
    }
    posed.seed   = tri;
    posed.seeded = true;
    // nearest()'s hit.
    dist               = za::sqrt(best);
    const auto&     t  = m.tris[tri];
    const glm::vec3 p0 = verts[t[0]], p1 = verts[t[1]], p2 = verts[t[2]];
    out         = Hit{};
    out.surface = out.point = p0 + (p1 - p0) * u + (p2 - p0) * v;
    const glm::vec3 n       = glm::cross(p1 - p0, p2 - p0) * m.winding;
    out.normal              = glm::length(n) > 1e-9f ? glm::normalize(n) : glm::vec3{0.f, 0.f, 1.f};
    out.tri                 = static_cast<int>(tri);
    out.u                   = u;
    out.v                   = v;
    return true;
}

bool anchorFrame(edict_t* ent, int tri, float u, float v, glm::vec3& point, glm::mat3& axes, bool notSolid)
{
    Drawn      d;
    const bool body = notSolid ? (ent && !ent->free && ((int)ent->v.flags & FL_MONSTER)) : target(ent);
    if (tri < 0 || !body || !drawnOf(ent, d) || static_cast<za::SizeT>(tri) >= d.mesh->tris.size())
    {
        return false;
    }
    const Verts     vs = vertsOf(d);
    const auto&     t  = d.mesh->tris[static_cast<za::SizeT>(tri)];
    const glm::vec3 p0 = vs.at(d, t[0], 0.f), p1 = vs.at(d, t[1], 0.f), p2 = vs.at(d, t[2], 0.f);
    point              = p0 + (p1 - p0) * u + (p2 - p0) * v;
    const glm::vec3 e1 = p1 - p0, n = glm::cross(e1, p2 - p0) * d.mesh->winding;
    if (glm::length(e1) < 1e-4f || glm::length(n) < 1e-6f)
    {
        return false; // (a triangle squashed flat in this pose)
    }
    const glm::vec3 x = glm::normalize(e1), z = glm::normalize(n);
    axes = glm::mat3{x, glm::cross(z, x), z};
    return true;
}

bool boneAnchor(edict_t* ent, int tri, int (&verts)[3], const glm::vec3* at)
{
    Drawn d;
    if (tri < 0 || !ent || ent->free || !drawnOf(ent, d) || static_cast<za::SizeT>(tri) >= d.mesh->tris.size())
    {
        return false;
    }
    qmodel_t* const           mod = const_cast<qmodel_t*>(modelOf(ent));
    const ragdoll::Rig* const rig = mod && ragdoll::eligible(mod) ? ragdoll::rigFor(mod) : nullptr;
    const int                 nv  = d.mesh->numverts;
    if (!rig || rig->numVerts != nv || rig->vertBone.size() < static_cast<za::SizeT>(nv))
    {
        return false;
    }
    const auto& t = d.mesh->tris[static_cast<za::SizeT>(tri)];
    // The triangle's bone: two or three of its corners' (else its first corner's).
    const int       b0 = rig->vertBone[t[0]], b1 = rig->vertBone[t[1]], b2 = rig->vertBone[t[2]];
    int             bone    = (b1 == b2 && b1 != b0) ? b1 : b0;
    const bool      blended = rig->weights.size() >= static_cast<za::SizeT>(nv);
    const Verts     vs      = vertsOf(d);
    const glm::vec3 hit     = (vs.at(d, t[0], 0.f) + vs.at(d, t[1], 0.f) + vs.at(d, t[2], 0.f)) / 3.f;
    // Not a loose bone (all its vertices at one point in some frame: a grunt's gun, dropped as he dies, the blade
    // carried off the body with it): the nearest bone of the body that never is.
    const auto loose = [&](int b)
    {
        for (int p = 0; p < rig->numPoses; p++)
        {
            if (ragdoll::collapsed(*rig, p, b))
            {
                return true;
            }
        }
        return false;
    };
    // With the blade's point given (`at`: in the body, past the skin it went in by), the bone of the body nearest it: a
    // point-first blade through the arm or the gun in front of the chest is in the chest.
    if (at || loose(bone))
    {
        const glm::vec3 deep    = at ? *at : hit;
        float           nearest = 1e30f;
        int             kept    = -1;
        for (int i = 0; i < nv; i++)
        {
            const float d2 = glm::distance(vs.at(d, i, 0.f), deep);
            if (d2 < nearest && !loose(rig->vertBone[i]))
            {
                nearest = d2;
                kept    = rig->vertBone[i];
            }
        }
        if (kept < 0)
        {
            return false;
        }
        bone = kept;
    }
    const auto onBone = [&](int vi)
    {
        if (rig->vertBone[vi] != bone)
        {
            return false;
        }
        const ragdoll::VertWeights& w = blended ? rig->weights[static_cast<za::SizeT>(vi)] : ragdoll::VertWeights{};
        return !blended || w.n <= 1 || w.w[0] >= 0.75f;
    };
    int   a = -1, b = -1, c = -1;
    float best = 1e30f;
    for (int i = 0; i < nv; i++)
    {
        const float d2 = onBone(i) ? glm::distance(vs.at(d, i, 0.f), hit) : 1e30f;
        if (d2 < best)
        {
            best = d2;
            a    = i;
        }
    }
    if (a < 0)
    {
        return false;
    }
    const glm::vec3 pa = vs.at(d, a, 0.f);
    best               = 0.f;
    for (int i = 0; i < nv; i++)
    {
        const float d2 = onBone(i) ? glm::distance(vs.at(d, i, 0.f), pa) : 0.f;
        if (d2 > best)
        {
            best = d2;
            b    = i;
        }
    }
    if (b < 0 || best < 2.f) // (units: a bone too small to give a frame)
    {
        return false;
    }
    const glm::vec3 pb = vs.at(d, b, 0.f), ab = glm::normalize(pb - pa);
    best = 0.f;
    for (int i = 0; i < nv; i++)
    {
        const glm::vec3 ap   = vs.at(d, i, 0.f) - pa;
        const float     away = onBone(i) ? glm::length(ap - ab * glm::dot(ap, ab)) : 0.f;
        if (away > best)
        {
            best = away;
            c    = i;
        }
    }
    if (c < 0 || best < 1.f)
    {
        return false;
    }
    verts[0] = a;
    verts[1] = b;
    verts[2] = c;
    return true;
}

bool vertsFrame(edict_t* ent, const int (&verts)[3], glm::vec3& point, glm::mat3& axes, bool notSolid)
{
    Drawn      d;
    const bool body = notSolid ? (ent && !ent->free && ((int)ent->v.flags & FL_MONSTER)) : target(ent);
    if (!body || !drawnOf(ent, d))
    {
        return false;
    }
    for (const int vi : verts)
    {
        if (vi < 0 || vi >= d.mesh->numverts)
        {
            return false;
        }
    }
    const Verts     vs = vertsOf(d);
    const glm::vec3 p0 = vs.at(d, verts[0], 0.f), p1 = vs.at(d, verts[1], 0.f), p2 = vs.at(d, verts[2], 0.f);
    const glm::vec3 e1 = p1 - p0, n = glm::cross(e1, p2 - p0);
    if (glm::length(e1) < 1e-4f || glm::length(n) < 1e-6f)
    {
        return false;
    }
    point             = p0;
    const glm::vec3 x = glm::normalize(e1), z = glm::normalize(n);
    axes = glm::mat3{x, glm::cross(z, x), z};
    return true;
}

void serverFrame()
{
    if (!sv.active)
    {
        return;
    }
    const double now = qcvm->time;
    if (tracks.size() < static_cast<za::SizeT>(qcvm->max_edicts))
    {
        tracks.resize(static_cast<za::SizeT>(qcvm->max_edicts));
    }
    // The targets (monsters) now and the edicts it left a track on (no longer targets: theirs cleared), in edict order;
    // every other edict's track has no model already (the edict index's FL_MONSTER: isTarget's).
    edictindex::flaggedOrKept(0, FL_MONSTER, trackNums, trackScan);
    for (const int num : trackScan)
    {
        edict_t*          ent   = EDICT_NUM(num);
        Track&            t     = tracks[static_cast<za::SizeT>(num)];
        const qmodel_t*   model = isTarget(ent) ? modelOf(ent) : nullptr;
        const aliashdr_t* hdr   = nullptr;
        if (!model || !meshOf(static_cast<int>(ent->v.modelindex), model, hdr))
        {
            t.model = nullptr;
            continue;
        }
        float           interval = 0.f;
        const int       pose     = poseAt(hdr, ent->v.frame, now, &interval);
        const glm::vec3 origin = vec(ent->v.origin), angles = vec(ent->v.angles);
        // The client's lerp time: a framegroup's interval; else to its next think (U_LERPFINISH: the time left to it,
        // as the message says; a think begun out of turn, a pain's, ends its lerp there too), or 0.1 s.
        const float lerpTime = ent->sendinterval ? za::max(0.01f, static_cast<float>(ent->v.nextthink - now)) : 0.1f;
        if (t.model != model || t.seen < now - 0.25 || t.seen < ent->freetime)
        {
            t       = Track{};
            t.model = model;
            t.pose = t.prevPose = pose;
            t.origin = t.prevOrigin = origin;
            t.angles = t.prevAngles = angles;
        }
        else
        {
            if (pose != t.pose)
            {
                // The lerp ending here is the next one's history if it ran about its time (R_AnimHistoryPush): the
                // drawn shape's spline key before (shapeOf)
                const float since   = static_cast<float>(now - t.poseStart);
                const bool  history = t.poseStart > 0. && since >= t.poseDur * 0.5f &&
                                      since <= t.poseDur * 1.6f + 0.02f && t.prevPose != t.pose;
                t.pose0             = history ? t.prevPose : -1;
                t.span0             = history ? since : 0.f;
                t.prevPose          = t.pose;
                t.pose              = pose;
                t.poseStart         = now;
                t.poseDur           = interval > 0.f ? interval : lerpTime;
            }
            if (origin != t.origin || angles != t.angles)
            {
                // (the client lerps a step of any length: a dog's 64-unit bound, a 70-degree turn) From where it is
                // drawn now (R_MoveLerpStart, vr_monster_lerp_continue), over the frame when it moves every frame (in
                // the air: U_QVR_MOVEFRAME, VR_StepMovesEveryFrame), else to its next think: the renderer's rule, so
                // the armour placed from this model keeps to the drawn body (archive/ROUND26.md, "doglerp").
                const float mb = vr_monster_lerp_continue.value != 0.f && t.moveStart > 0.
                                     ? za::clamp(static_cast<float>(now - t.moveStart) / za::max(t.moveDur, 1e-3f), 0.f, 1.f)
                                     : 1.f;
                glm::vec3 da = t.angles - t.prevAngles;
                for (int i = 0; i < 3; i++)
                {
                    da[i] = da[i] > 180.f ? da[i] - 360.f : da[i] < -180.f ? da[i] + 360.f : da[i];
                }
                t.prevOrigin = t.prevOrigin + (t.origin - t.prevOrigin) * mb;
                t.prevAngles = t.prevAngles + da * mb;
                t.origin     = origin;
                t.angles     = angles;
                t.moveStart  = now;
                t.moveDur    = VR_StepMovesEveryFrame(ent) ? za::clamp(static_cast<float>(host_frametime), 0.001f, 0.1f)
                                                           : lerpTime;
            }
        }
        t.step = static_cast<int>(ent->v.movetype) == MOVETYPE_STEP;
        t.seen = now;
    }
    // The tracks left with a model: those it visited that have one, and those past the edicts (not visited: kept).
    za::SizeT past = 0;
    while (past < trackNums.size() && trackNums[past] < qcvm->num_edicts)
    {
        past++;
    }
    trackNums.erase(trackNums.begin(), trackNums.begin() + past);
    za::SizeT n = 0;
    for (const int num : trackScan)
    {
        if (tracks[static_cast<za::SizeT>(num)].model)
        {
            trackScan[n++] = num;
        }
    }
    trackNums.insert(trackNums.begin(), trackScan.begin(), trackScan.begin() + n);
}

namespace
{
qvr::jobs::Site buildSite{"hitmodel build"}; // (its parallelFor: vr_jobs_sites)
} // namespace

void afterLoad()
{
    const auto t0    = za::Clock::nowNanoseconds();
    int        built = 0, tris = 0;
    // The meshes to make, made at once on the game's thread pool (each build writes only its own mesh), before the
    // walk below finds them made.
    // Every model's data loaded first (the cache is the main thread's), then the headers taken again with Cache_Check,
    // which loads nothing: a load can let an earlier model's data go from the cache (its header then stale), and the
    // pool reads these headers (ragdoll's warmRigs). One gone again by then is made by meshOf below, on this thread.
    const qmodel_t* prev = nullptr;
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        const qmodel_t* model = sv.models[i];
        if (!quakeAlias(model))
        {
            continue;
        }
        if (vr_hitmodel_cachestress.value && prev && prev != model && prev->cache.data)
        {
            Cache_Free(&const_cast<qmodel_t*>(prev)->cache, true); // (the test: the eviction a small cache makes)
        }
        prev = model;
    }
    za::Array<bool, MAX_MODELS>                    had{};
    za::Vector<za::Pair<Mesh*, const aliashdr_t*>> todo;
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        const qmodel_t*   model = sv.models[i];
        const aliashdr_t* hdr   = model ? quakeAlias(model, true) : nullptr;
        had[i]                  = hdr && meshes.count(model->name) && meshes[model->name]->hdr == hdr;
        if (!hdr || (byIndexModel[i] == model && byIndex[i] && byIndex[i]->hdr == hdr))
        {
            continue; // (none, or the one meshOf keeps)
        }
        Mesh& m = qza::stableAt<Mesh>(meshes, model->name);
        if ((m.hdr != hdr || m.numverts != hdr->numverts || m.numposes != hdr->numposes) &&
            !za::anyOf(todo.begin(), todo.end(), [&m](const auto& t) { return t.first == &m; }))
        {
            todo.emplaceBack(&m, hdr);
        }
    }
    qvr::jobs::parallelFor(buildSite,
                           todo.size(),
                           1,
                           [&todo](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT k = begin; k < end; k++)
        {
            build(*todo[k].first, todo[k].second);
        }
    });
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++)
    {
        const aliashdr_t* hdr  = nullptr;
        const bool        had_ = had[i];
        if (const Mesh* m = meshOf(i, sv.models[i], hdr); m && !had_)
        {
            built++;
            tris += static_cast<int>(m->tris.size());
            stats.builds++;
            stats.buildMs += m->buildMs;
        }
    }
    // The models this map doesn't use are forgotten (the memory is this map's models').
    for (auto it = meshes.begin(); it != meshes.end();)
    {
        const bool used = za::anyOf(byIndex.begin(), byIndex.end(), [&](const Mesh* m) { return m == it->second.get(); });
        it = used ? (it + 1) : meshes.erase(it);
    }
    const double ms = za::nanosecondsToMilliseconds(za::Clock::nowNanoseconds() - t0);
    // (the precached models' meshes' hash, FNV-1a: the same made on the pool or not)
    za::U32    hash = 2166136261u;
    const auto add  = [&hash](const void* data, za::SizeT size)
    {
        for (za::SizeT k = 0; k < size; k++)
        {
            hash = (hash ^ static_cast<const unsigned char*>(data)[k]) * 16777619u;
        }
    };
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i] && developer.value; i++)
    {
        if (const Mesh* m = byIndexModel[i] == sv.models[i] ? byIndex[i] : nullptr)
        {
            add(&m->restPose, sizeof(m->restPose));
            add(&m->winding, sizeof(m->winding));
            add(m->tris.data(), m->tris.size() * sizeof(m->tris[0]));
            add(m->nodes.data(), m->nodes.size() * sizeof(Node));
            add(m->bounds.data(), m->bounds.size() * sizeof(Bounds));
        }
    }
    Con_DPrintf("hit models: %d made (%d triangles) in %.1f ms, hash %08x\n", built, tris, ms, static_cast<unsigned>(hash));
    // The drawn shape's rig data (shapeOf: animsmooth::serverPoints) made now on a dedicated server, as a client's map load
    // makes it (animsmooth::prepare: the same data, shared by a listen server): no first shot's hitch (5 ms a kind)
    if (cls.state == ca_dedicated && vr_hitmodel_drawn.value != 0.f)
    {
        animsmooth::prepareModels(sv.models);
    }
}

void reset()
{
    za::fill(byIndex, nullptr);
    za::fill(byIndexModel, nullptr);
    tracks.clear();
    trackNums.clear();
    last = Last{};
    events.clear();
    resetZones();
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): the hit models by model index, the tracks.
mem::Reset serverWorldReset{"hitmodel", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset};
} // namespace

void debugDraw()
{
    if (!vr_debug_hits.value || events.empty())
    {
        return;
    }
    const double now = vr_gametime;
    while (!events.empty() && (now - events.front().when > eventLife || now < events.front().when))
    {
        events.erase(events.begin());
    }
    // The latest event's model in full (its wireframe), the others' hits only.
    for (za::SizeT i = 0; i < events.size(); i++)
    {
        const Event& e      = events[i];
        const float  fade   = static_cast<float>(1. - (now - e.when) / eventLife);
        const bool   latest = i + 1 == events.size();
        if (latest)
        {
            const glm::vec4 wire{0.2f, 0.8f, 1.f, 0.35f * fade};
            for (za::SizeT k = 0; k + 2 < e.wire.size(); k += 3)
            {
                lines::line(e.wire[k], e.wire[k + 1], 0.12f, wire, wire);
                lines::line(e.wire[k + 1], e.wire[k + 2], 0.12f, wire, wire);
                lines::line(e.wire[k + 2], e.wire[k], 0.12f, wire, wire);
            }
        }
        if (!e.hit)
        {
            const glm::vec4 miss{1.f, 0.5f, 0.1f, 0.9f * fade};
            lines::line(e.a, e.b, 0.25f, miss, miss);
            continue;
        }
        const glm::vec4 ray{1.f, 1.f, 1.f, 0.6f * fade}, tri{0.2f, 1.f, 0.2f, fade}, onModel{1.f, 0.1f, 0.1f, fade},
            grown{1.f, 0.9f, 0.1f, fade};
        lines::line(e.a, e.point, 0.15f, ray, ray);
        lines::line(e.tri[0], e.tri[1], 0.3f, tri, tri);
        lines::line(e.tri[1], e.tri[2], 0.3f, tri, tri);
        lines::line(e.tri[2], e.tri[0], 0.3f, tri, tri);
        lines::point(e.surface, 1.6f, onModel);
        lines::point(e.point, 0.9f, grown);
        lines::line(e.surface, e.surface + e.normal * 6.f, 0.2f, onModel, onModel);
    }
}

// ---- Show Hit Zones (vr_debug_hitzones) ----

// Body green, head red, extremities yellow, legs blue, melee beheading magenta.
const za::Array<glm::vec4, 5> zoneColours{glm::vec4{0.2f, 1.f, 0.3f, 0.7f},
                                          glm::vec4{1.f, 0.15f, 0.15f, 0.9f},
                                          glm::vec4{1.f, 0.9f, 0.1f, 0.7f},
                                          glm::vec4{0.25f, 0.5f, 1.f, 0.7f},
                                          glm::vec4{1.f, 0.2f, 1.f, 0.95f}};

constexpr float flatZoneLineWidth = 0.004f; // flatscreen: a zone's line this wide a unit away (about 2 px at 1080p, 90 degrees)

void zoneAdd(int num, int zone, const glm::vec3& lo, const glm::vec3& hi, float radius)
{
    if (sv.qcvm.time != zonesTime)
    {
        zones.clear();
        zonesTime = sv.qcvm.time;
    }
    zones.pushBack(Zone{num, zone, lo, hi, radius});
}

namespace
{
// Clip in the exact standing-pose coordinates used by restPoint, carrying the same barycentric
// interpolation onto the renderer's animated triangle. No tolerance-expanded melee volumes.

void resetZones()
{
    zones.clear();
    zonesTime = -1.;
    zoneSamples.clear();
    zoneModels = zoneFallbacks = zoneDecapModels = 0;
    zonePieces                                   = {};
    zonePoseHash                                 = 0;
}

void splitZone(const ZonePolygon& poly, const glm::vec3& normal, float distance, ZonePolygon& inside, ZonePolygon& outside)
{
    inside.clear();
    outside.clear();
    if (poly.empty())
    {
        return;
    }
    ZoneVertex a  = poly.back();
    float      da = glm::dot(a.rest, normal) - distance;
    for (const ZoneVertex& b : poly)
    {
        const float db = glm::dot(b.rest, normal) - distance;
        if ((da < 0.f) != (db < 0.f))
        {
            const float      t = da / (da - db);
            const ZoneVertex cut{glm::mix(a.rest, b.rest, t), glm::mix(a.drawn, b.drawn, t)};
            inside.pushBack(cut);
            outside.pushBack(cut);
        }
        (db < 0.f ? inside : outside).pushBack(b);
        a  = b;
        da = db;
    }
}

// A zone's outline, over the scene (Show Hit Zones' lines are seen through what stands in front). splitfix3 (his item
// 6, 2026-11-30: "doesn't seem to show anything on players/bots in flatscreen games"): flatscreen play has no UI pass,
// so lines::line drew nothing there and the players' and bots' zones (outlines only) were never seen; its stand-in is
// sceneOverLine, at least about two pixels across at its distance on a monitor (0.2 units is under one across a room).
void zoneLine(const glm::vec3& a, const glm::vec3& b, float width, const glm::vec4& ca, const glm::vec4& cb)
{
    if (!flatplay::active())
    {
        lines::line(a, b, width, ca, cb);
        return;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    lines::sceneOverLine(a, b, za::max(width, glm::distance((a + b) * 0.5f, eye) * flatZoneLineWidth), ca, cb);
}

// Paints `poly` (on the model as drawn) in `region`'s colour, `lift` units off the surface (a layer over another:
// more); `fill` false: only its edges (the melee beheading zone over Both's regions). The melee zone's (4) pieces are
// not samples for vr_hitzones_check (positional damage's regions).
void paintZone(const ZonePolygon& poly, int num, int region, float lift = 0.08f, bool fill = true)
{
    if (poly.size() < 3)
    {
        return;
    }
    const bool xray  = vr_debug_hitzones_xray.value != 0;
    glm::vec4  color = zoneColours[static_cast<za::SizeT>(region)];
    color.a          = xray ? 0.25f : 0.48f;
    for (za::SizeT i = 1; i + 1 < poly.size(); ++i)
    {
        glm::vec3   normal = glm::cross(poly[i].drawn - poly[0].drawn, poly[i + 1].drawn - poly[0].drawn);
        const float len    = glm::length(normal);
        if (len < 1e-6f)
        {
            continue;
        }
        // Keep the overlay just off the opaque surface; both windings receive it without covering walls.
        normal *= lift / len;
        for (float side : {-1.f, 1.f})
        {
            if (fill)
            {
                lines::triangle(poly[0].drawn + normal * side,
                                poly[i].drawn + normal * side,
                                poly[i + 1].drawn + normal * side,
                                color,
                                xray);
            }
        }
        ++zonePieces[static_cast<za::SizeT>(region)];
        if (zoneSampling && zoneSamples.size() < 32768)
        {
            zoneSamples.pushBack({num, region, (poly[0].rest + poly[i].rest + poly[i + 1].rest) / 3.f, zonePart});
        }
    }
    color.a = 0.8f;
    for (za::SizeT i = 0; i < poly.size(); ++i)
    {
        const auto& a = poly[i].drawn;
        const auto& b = poly[(i + 1) % poly.size()].drawn;
        if (xray)
        {
            zoneLine(a, b, 0.12f, color, color);
        }
        else
        {
            lines::sceneLine(a, b, 0.12f, color, color);
        }
    }
}

// Split the sphere's intersection with this triangle's plane into an inscribed 64-sided circle.
// The maximum inward error is r * (1 - cos(pi / 64)): under 0.02 units for the game's heads.
// Outside fragments are retained, so every part of a triangle gets exactly one damage region.
// `region` (the head's; the melee beheading zone's ends: 4), `lift` and `fill` as paintZone's.
template <class Outside>
void headZone(const ZonePolygon& poly,
              int                num,
              const glm::vec3&   centre,
              float              radius,
              Outside&&          outside,
              int                region = 1,
              float              lift   = 0.08f,
              bool               fill   = true)
{
    if (poly.size() < 3)
    {
        return;
    }
    glm::vec3 lo{1e30f}, hi{-1e30f};
    bool      allHead = true;
    for (const auto& p : poly)
    {
        lo      = glm::min(lo, p.rest);
        hi      = glm::max(hi, p.rest);
        allHead = allHead && glm::distance(p.rest, centre) < radius;
    }
    if (allHead)
    {
        paintZone(poly, num, region, lift, fill);
        return;
    }
    if (glm::distance(glm::clamp(centre, lo, hi), centre) >= radius)
    {
        outside(poly);
        return;
    }
    glm::vec3 normal{0.f};
    for (za::SizeT i = 1; i + 1 < poly.size() && glm::length(normal) < 1e-6f; ++i)
    {
        normal = glm::cross(poly[i].rest - poly[0].rest, poly[i + 1].rest - poly[0].rest);
    }
    const float len = glm::length(normal);
    if (len < 1e-6f)
    {
        outside(poly);
        return;
    }
    normal /= len;
    const float d = glm::dot(poly[0].rest - centre, normal);
    if (za::fabs(d) >= radius)
    {
        outside(poly);
        return;
    }
    const glm::vec3 circle = centre + normal * d;
    const float     r      = za::sqrt(za::max(0.f, radius * radius - d * d));
    const glm::vec3 axis   = glm::normalize(
        glm::cross(normal, za::fabs(normal.z) < .9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 side      = glm::cross(normal, axis);
    ZonePolygon     remaining = poly, in, out;
    constexpr int   sides     = 64;
    using geom::pi;
    const float apothem = r * za::cos(pi / sides);
    for (int i = 0; i < sides && remaining.size() >= 3; ++i)
    {
        const float     angle = 2.f * pi * (i + 0.5f) / sides;
        const glm::vec3 n     = axis * za::cos(angle) + side * za::sin(angle);
        splitZone(remaining, n, glm::dot(circle, n) + apothem, in, out);
        outside(out);
        remaining.swap(in);
    }
    paintZone(remaining, num, region, lift, fill);
}

// The melee's beheading zone (QC VR_Decap_MeleeZone, magenta): an upright capsule from `bottom` to `top` (standing-pose
// coordinates, as the head's sphere) of `radius`. Above its top, the top's sphere; below its bottom, the bottom's;
// between, the upright cylinder (a 64-sided prism inside it, as headZone's circle). VR_Decap_OnMeleeHead tests a point
// on the model as drawn mapped to its standing pose (hitmodel_rest), so this is the part of the model, as it moves,
// that a slash beheads at.
template <class Outside>
void capsuleZone(const ZonePolygon& poly,
                 int                num,
                 const glm::vec3&   bottom,
                 const glm::vec3&   top,
                 float              radius,
                 Outside&&          outside,
                 float              lift,
                 bool               fill)
{
    ZonePolygon above, rest, below, middle;
    splitZone(poly, {0.f, 0.f, 1.f}, top.z, rest, above);
    splitZone(rest, {0.f, 0.f, -1.f}, -bottom.z, middle, below);
    headZone(above, num, top, radius, outside, 4, lift, fill);
    headZone(below, num, bottom, radius, outside, 4, lift, fill);
    constexpr int sides = 64;
    using geom::pi;
    const float apothem   = radius * za::cos(pi / sides);
    ZonePolygon remaining = middle, in, out;
    for (int i = 0; i < sides && remaining.size() >= 3; ++i)
    {
        const float     angle = 2.f * pi * (i + 0.5f) / sides;
        const glm::vec3 n{za::cos(angle), za::sin(angle), 0.f};
        splitZone(remaining, n, glm::dot(top, n) + apothem, in, out);
        outside(out);
        remaining.swap(in);
    }
    paintZone(remaining, num, 4, lift, fill);
}

// Positional damage's regions on a triangle (QC PositionalPointRegion) outside the head sphere's claim: its body part
// `part` (cornersRegion) when known, an arm's or a leg's whole; else (and for the torso's, under the head sphere with
// priority off) by place: out at its sides (`lateral`) the arms, below its origin the legs.
void bodyZones(const ZonePolygon& poly, int num, float lateral, const glm::vec3& head, float radius, bool priority, int part)
{
    if (part == VR_REGION_ARM || part == VR_REGION_LEG)
    {
        paintZone(poly, num, part);
        return;
    }
    if (part != VR_REGION_NONE)
    {
        if (priority)
        {
            paintZone(poly, num, 0);
        }
        else
        {
            headZone(poly, num, head, radius, [&](const ZonePolygon& p) { paintZone(p, num, 0); });
        }
        return;
    }
    ZonePolygon left, central, right, upper, lower, middle;
    splitZone(poly, {0.f, -1.f, 0.f}, lateral, central, left);
    splitZone(central, {0.f, 1.f, 0.f}, lateral, middle, right);
    paintZone(left, num, 2);
    paintZone(right, num, 2);
    splitZone(middle, {0.f, 0.f, -1.f}, 0.f, upper, lower);
    paintZone(lower, num, 3);
    if (priority)
    {
        paintZone(upper, num, 0);
    }
    else
    {
        headZone(upper, num, head, radius, [&](const ZonePolygon& p) { paintZone(p, num, 0); });
    }
}

// Each triangle of entity `num`'s model as drawn (`e`), its corners in its standing pose and as drawn: `each(triangle)`.
// False: it isn't a precise hits target drawn now (its zones are drawn as boxes and spheres where it stands).
template <class Each>
bool drawnZoneTriangles(int num, const entity_t& e, Each&& each)
{
    if (num >= sv.qcvm.num_edicts || e.msgtime != cl.mtime[0])
    {
        return false;
    }
    qcvm_t* oldvm = nullptr;
    PR_PushQCVM(&sv.qcvm, &oldvm);
    edict_t*              ent = EDICT_NUM(num);
    Drawn                 d;
    za::Vector<glm::vec3> drawn;
    const bool            valid = target(ent) && e.model == modelOf(ent) && drawnOf(ent, d) &&
                                  modelcollide::drawnTriangles(e, num, drawn);
    PR_PopQCVM(oldvm);
    if (!valid)
    {
        return false;
    }
    const auto*       base    = reinterpret_cast<const byte*>(d.hdr);
    const auto*       desc    = reinterpret_cast<const aliasmesh_t*>(base + d.hdr->meshdesc);
    const auto*       indices = reinterpret_cast<const unsigned short*>(base + d.hdr->indexes);
    const trivertx_t* rest    = posesOf(d.hdr) + static_cast<za::SizeT>(d.mesh->restPose) * d.mesh->numverts;
    for (za::SizeT i = 0; i + 2 < drawn.size() && i + 2 < static_cast<za::SizeT>(d.hdr->numindexes); i += 3)
    {
        ZonePolygon triangle;
        int         corner[3]{};
        for (int k = 0; k < 3; ++k)
        {
            const za::SizeT idx = i + k;
            corner[k]           = desc[indices[idx]].vertindex;
            triangle.pushBack({d.L * raw(rest[corner[k]]) + d.l, drawn[idx]});
            for (int axis = 0; axis < 3; ++axis)
            {
                zonePoseHash = (zonePoseHash ^ ZA_BIT_CAST(za::U32, drawn[idx][axis])) * 16777619u;
            }
        }
        each(triangle, cornersRegion(e.model, d.mesh->numverts, corner[0], corner[1], corner[2]));
    }
    return true;
}

bool animatedZones(const Zone& body, const Zone& head, const entity_t& e)
{
    const bool priority = vr_hit_head_priority.value != 0;
    zoneSampling        = true;
    const bool drawn    = drawnZoneTriangles(body.num,
                                             e,
                                             [&](const ZonePolygon& triangle, int part)
    {
        zonePart           = part;
        const auto outside = [&](const ZonePolygon& p)
        { bodyZones(p, body.num, body.hi.y, head.lo, head.radius, priority, part); };
        if (priority)
        {
            headZone(triangle, body.num, head.lo, head.radius, outside);
        }
        else
        {
            outside(triangle);
        }
    });
    zoneSampling        = false;
    zonePart            = VR_REGION_NONE;
    zoneModels += drawn ? 1 : 0;
    return drawn;
}

// The melee beheading zone `decap` (4) painted on the model as drawn: Decapitation (`alone`) fills it, and the head's
// sphere `head` (if any: shots' and thrown axes') over it; Both outlines it over positional damage's regions.
bool animatedDecap(const Zone& decap, const Zone* head, const entity_t& e, bool alone)
{
    const auto none  = [](const ZonePolygon&) {};
    const bool drawn = drawnZoneTriangles(decap.num,
                                          e,
                                          [&](const ZonePolygon& triangle, int)
    {
        capsuleZone(triangle, decap.num, decap.lo, decap.hi, decap.radius, none, alone ? 0.08f : 0.16f, alone);
        if (alone && head)
        {
            headZone(triangle, decap.num, head->lo, head->radius, none, 1, 0.16f, true);
        }
    });
    zoneDecapModels += drawn ? 1 : 0;
    return drawn;
}
} // namespace

namespace
{
// (bots4) A player's zones on a client, where no server sends them (QC VR_Decap_DebugFrame's for a client: keep in
// step): his standing box (client.qc's setsize; crouching is not sent) and PositionalHead's "player" head.
constexpr glm::vec3 playerMins{-16.f, -16.f, -24.f};
constexpr glm::vec3 playerMaxs{16.f, 16.f, 26.f};
constexpr glm::vec3 playerHead{4.f, 0.f, 23.f};
constexpr float     playerHeadRadius = 7.2f;

// (bots4) Each player's zones as last drawn (the harness's mp_debugviz line): the host frame, how many, the head's centre.
struct PlayerZonesShown
{
    int       frame{-1};
    int       count{0};
    glm::vec3 head{0.f};
};
// seat-shared: a debug view's readout of what was drawn (the harness's mp_debugviz line), one a seat (splitfix3: each tile's)
za::Array<za::Array<PlayerZonesShown, MAX_SCOREBOARD + 1>, seat::maxSeats> playerZonesShown{};

[[nodiscard]] za::Array<PlayerZonesShown, MAX_SCOREBOARD + 1>& zonesShown()
{
    return playerZonesShown[static_cast<za::SizeT>(za::clamp(seat::current().index, 0, seat::maxSeats - 1))];
}

[[nodiscard]] bool isPlayerNum(int num)
{
    return num >= 1 && num <= za::min(cl.maxclients, MAX_SCOREBOARD);
}

// (bots4) A client's rebuild: each other player drawn here, his zones on his entity as drawn (the box path below turns
// them with its yaw), as the QC lays them out from his box.
void playerZones(za::Vector<Zone>& out, const za::Array<bool, MAX_SCOREBOARD + 1>& shaped)
{
    const float w = playerMaxs.x - playerMins.x, side = w * 0.35f, outer = w * 0.75f;
    for (int e = 1; isPlayerNum(e); e++)
    {
        if (e == cl.viewentity || !mpavatar::drawnNow(e) || shaped[static_cast<za::SizeT>(e)])
        {
            continue;
        }
        out.pushBack(Zone{e, 0, {playerMins.x, -side, 0.f}, {playerMaxs.x, side, playerMaxs.z}, 0.f});
        out.pushBack(Zone{e, 3, {playerMins.x, -side, playerMins.z}, {playerMaxs.x, side, 0.f}, 0.f});
        out.pushBack(Zone{e, 2, {playerMins.x, side, playerMins.z}, {playerMaxs.x, outer, playerMaxs.z}, 0.f});
        out.pushBack(Zone{e, 2, {playerMins.x, -outer, playerMins.z}, {playerMaxs.x, -side, playerMaxs.z}, 0.f});
        out.pushBack(Zone{e, 1, playerHead, playerHead, playerHeadRadius});
    }
}

// (hitzones) Each other player's shape (vr_playerhit.cpp) as zones on his entity as drawn: a host the server's shape
// (at the server's origin), a client its rebuild; the zones in his entity's frame (the drawing below turns them back
// with his drawn yaw and place). `shaped`: who has one.
void playerShapeZones(bool client, za::Vector<Zone>& out, za::Array<bool, MAX_SCOREBOARD + 1>& shaped)
{
    for (int e = 1; isPlayerNum(e) && e < cl.num_entities; e++)
    {
        if (e == cl.viewentity)
        {
            continue;
        }
        playerhit::Shape s;
        glm::vec3        origin{0.f};
        if (client)
        {
            if (!playerhit::clientShape(e, s))
            {
                continue;
            }
            origin = glm::vec3{cl_entities[e].origin[0], cl_entities[e].origin[1], cl_entities[e].origin[2]};
        }
        else
        {
            const progs::ServerVm vm; // (the view draws in no VM of its own: the server's edicts)
            edict_t*              ent = sv.active && e <= svs.maxclients ? EDICT_NUM(e) : nullptr;
            if (!ent || !playerhit::serverShape(ent, s))
            {
                continue;
            }
            origin = glm::vec3{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
        }
        shaped[static_cast<za::SizeT>(e)] = true;
        const float     yaw               = cl_entities[e].angles[1] * (3.14159265f / 180.f);
        const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f};
        const auto      local = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - origin;
            return glm::vec3{glm::dot(d, f), glm::dot(d, l), d.z};
        };
        for (int i = 0; i < s.n; i++)
        {
            const playerhit::Capsule& c = s.c[i];
            out.pushBack(Zone{e, c.zone, local(c.a), local(c.b), c.r});
        }
    }
}
} // namespace

bool playerZonesDrawn(int ent, int& count, glm::vec3& head)
{
    if (!isPlayerNum(ent) || zonesShown()[static_cast<za::SizeT>(ent)].frame < host_framecount - 1)
    {
        return false;
    }
    count = zonesShown()[static_cast<za::SizeT>(ent)].count;
    head  = zonesShown()[static_cast<za::SizeT>(ent)].head;
    return true;
}

void zonesDraw()
{
    zoneSamples.clear();
    zoneModels = zoneFallbacks = zoneDecapModels = 0;
    zonePieces                                   = {};
    zonePoseHash                                 = 2166136261u;
    if (!vr_debug_hitzones.value)
    {
        return;
    }
    // (bots4) A client (no server here): the other players' zones rebuilt from their entities as drawn (the monsters'
    // need the server's QC: the host's alone).
    const bool       client = !sv.active && cls.state == ca_connected && !cls.demoplayback;
    za::Vector<Zone> rebuilt;
    // (hitzones) The players' shapes (vr_playerhit.cpp: what shots meet of them), the host's the server's, a client's
    // its rebuild from the same avatars; a player with none keeps his box's zones (the QC's, a client's playerZones).
    za::Array<bool, MAX_SCOREBOARD + 1> shaped{};
    if (static_cast<int>(vr_debug_hitzones.value) != 2 && cls.state == ca_connected && !cls.demoplayback)
    {
        playerShapeZones(client, rebuilt, shaped);
    }
    if (client && static_cast<int>(vr_debug_hitzones.value) != 2)
    {
        playerZones(rebuilt, shaped);
    }
    // (Stale: the option just turned off, a map change, the QC sending none; a frame's zones last a 0.25 s at most.)
    else if (sv.active && !(zones.empty() || sv.qcvm.time < zonesTime || sv.qcvm.time - zonesTime > 0.25))
    {
        for (const Zone& z : zones)
        {
            if (!isPlayerNum(z.num) || !shaped[static_cast<za::SizeT>(z.num)])
            {
                rebuilt.pushBack(z);
            }
        }
    }
    if (rebuilt.empty())
    {
        return;
    }
    const za::Vector<Zone>& list      = rebuilt;
    static constexpr int    ringSteps = 24;
    constexpr float         width     = 0.2f;
    // One colored animated surface per entity. The QC supplies its actual head centre/radius and body side threshold.
    // (Not a player's: player.mdl is not what is drawn of him; his zones are outlined on his box, below.)
    za::Vector<int> animated;
    if (static_cast<int>(vr_debug_hitzones.value) != 2)
    {
        for (const Zone& body : list)
        {
            if (body.zone != 0 || body.num <= 0 || body.num >= cl.num_entities || isPlayerNum(body.num))
            {
                continue;
            }
            const entity_t& e = cl_entities[body.num];
            if (!e.model || e.msgtime != cl.mtime[0])
            {
                continue;
            }
            for (const Zone& head : list)
            {
                if (head.num == body.num && head.zone == 1)
                {
                    if (animatedZones(body, head, e))
                    {
                        animated.pushBack(body.num);
                    }
                    else
                    {
                        ++zoneFallbacks;
                    }
                    break;
                }
            }
        }
    }
    // The melee's beheading zone (4) on the animated surface too, as the melee tests it (VR_Decap_OnMeleeHead: the
    // point struck mapped to the standing pose); Decapitation alone: with the head's sphere (1) over it.
    const bool      decapAlone = static_cast<int>(vr_debug_hitzones.value) == 2;
    za::Vector<int> decapAnimated;
    for (const Zone& decap : list)
    {
        if (decap.zone != 4 || decap.num <= 0 || decap.num >= cl.num_entities)
        {
            continue;
        }
        const entity_t& e = cl_entities[decap.num];
        if (!e.model || e.msgtime != cl.mtime[0])
        {
            continue;
        }
        const Zone* head = nullptr;
        for (const Zone& h : list)
        {
            head = !head && h.num == decap.num && h.zone == 1 ? &h : head;
        }
        if (animatedDecap(decap, decapAlone ? head : nullptr, e, decapAlone))
        {
            decapAnimated.pushBack(decap.num);
        }
    }
    for (const Zone& z : list)
    {
        const auto in = [&](const za::Vector<int>& nums)
        { return za::anyOf(nums.begin(), nums.end(), [&](int num) { return num == z.num; }); };
        if (z.zone != 4 && in(animated))
        {
            continue;
        }
        if ((z.zone == 4 || (decapAlone && z.zone == 1)) && in(decapAnimated))
        {
            continue;
        }
        if (z.num <= 0 || z.num >= cl.num_entities)
        {
            continue;
        }
        // (bots4) A player (a bot, a human): not the viewer's own; his entity's model may be none (his avatar is drawn).
        const bool      player = isPlayerNum(z.num);
        const entity_t& ent    = cl_entities[z.num];
        if ((!player && !ent.model) || ent.msgtime != cl.mtime[0] || (player && z.num == cl.viewentity))
        {
            continue;
        }
        // On the entity as drawn (the client's lerped place and yaw), as positional damage turns its zones.
        const float     yaw = ent.angles[1] * (3.14159265f / 180.f);
        const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f}, u{0.f, 0.f, 1.f};
        const glm::vec3 o{ent.origin[0], ent.origin[1], ent.origin[2]};
        const auto      at = [&](const glm::vec3& p) { return o + f * p.x + l * p.y + u * p.z; };
        if (player)
        {
            PlayerZonesShown& s = zonesShown()[static_cast<za::SizeT>(z.num)];
            if (s.frame != host_framecount)
            {
                s = PlayerZonesShown{host_framecount, 0, glm::vec3{0.f}};
            }
            s.count++;
            s.head = z.zone == 1 ? at(z.hi) : s.head;
        }
        const glm::vec4 c = zoneColours[static_cast<za::SizeT>(za::clamp(z.zone, 0, 4))];
        if (z.radius <= 0.f)
        {
            za::Array<glm::vec3, 8> k{};
            for (int i = 0; i < 8; i++)
            {
                k[static_cast<za::SizeT>(i)] = at(
                    glm::vec3{(i & 1) ? z.hi.x : z.lo.x, (i & 2) ? z.hi.y : z.lo.y, (i & 4) ? z.hi.z : z.lo.z});
            }
            static constexpr za::Array<int, 24> edges{0, 1, 2, 3, 4, 5, 6, 7, 0, 2, 1, 3,
                                                      4, 6, 5, 7, 0, 4, 1, 5, 2, 6, 3, 7};
            for (za::SizeT e = 0; e < edges.size(); e += 2)
            {
                zoneLine(k[static_cast<za::SizeT>(edges[e])], k[static_cast<za::SizeT>(edges[e + 1])], width, c, c);
            }
            continue;
        }
        // A capsule (lo below, hi above; a sphere when they meet): a ring round each end and its middle's, the
        // upright rings at each end (their halves away from the other end), and the sides between.
        const glm::vec3 top = at(z.hi), bottom = at(z.lo);
        const float     r = z.radius;
        const auto ring   = [&](const glm::vec3& centre, const glm::vec3& a, const glm::vec3& b, float from, float to)
        {
            for (int i = 0; i < ringSteps; i++)
            {
                const float t0 = from + (to - from) * static_cast<float>(i) / ringSteps;
                const float t1 = from + (to - from) * static_cast<float>(i + 1) / ringSteps;
                zoneLine(centre + (a * za::cos(t0) + b * za::sin(t0)) * r,
                         centre + (a * za::cos(t1) + b * za::sin(t1)) * r,
                         width,
                         c,
                         c);
            }
        };
        using geom::pi;
        // (hitzones: along its own axis, a limb's slanted; upright: the entity's frame as before)
        glm::vec3 ax = u, s1 = f, s2 = l;
        if (glm::distance(top, bottom) > 0.01f)
        {
            ax = glm::normalize(top - bottom);
            s1 = glm::cross(ax, za::abs(ax.z) < 0.9f ? u : f);
            s1 = glm::normalize(s1);
            s2 = glm::cross(ax, s1);
        }
        ring(top, s1, s2, 0.f, 2.f * pi);
        ring(top, s1, ax, 0.f, pi);
        ring(top, s2, ax, 0.f, pi);
        ring(bottom, s1, s2, 0.f, 2.f * pi);
        ring(bottom, s1, ax, pi, 2.f * pi);
        ring(bottom, s2, ax, pi, 2.f * pi);
        if (glm::distance(top, bottom) > 0.01f)
        {
            ring((top + bottom) * 0.5f, s1, s2, 0.f, 2.f * pi);
            for (const glm::vec3& side : {s1, -s1, s2, -s2})
            {
                zoneLine(top + side * r, bottom + side * r, width, c, c);
            }
        }
    }
}

} // namespace qvr::hitmodel

// ----------------------------------------------------------------------------
// The engine's side (world.c, sv_phys.c).

extern "C" float VR_HitModelTolerance(int type)
{
    if (!(type & MOVE_HITMODEL))
    {
        return -1.f;
    }
    return qvr::hitmodel::tolerance(static_cast<qvr::hitmodel::Class>((type >> MOVE_HITMODEL_CLASS_SHIFT) & 3));
}

extern "C" int VR_HitModelTarget(edict_t* ent)
{
    return qvr::hitmodel::target(ent);
}

extern "C" int VR_HitModelClip(
    edict_t*     ent,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          type,
    float        tolerance,
    float        maxfraction,
    trace_t*     trace)
{
    using namespace qvr::hitmodel;
    QVR_TRACY_SCOPE(zoneHitModelClip, "hit model clip");
    const glm::vec3 a{start[0], start[1], start[2]}, b{end[0], end[1], end[2]};
    Hit             h;
    const Class     c    = static_cast<Class>((type >> MOVE_HITMODEL_CLASS_SHIFT) & 3);
    const bool      fine = vr_profile_fine != 0;
    if (fine)
    {
        VR_ProfileBegin("hit model");
    }
    bool hit = clip(ent, a, b, qvr::geom::vec(mins), qvr::geom::vec(maxs), tolerance, c, maxfraction, h);
    if (fine)
    {
        VR_ProfileEnd();
    }
    // A living wearer's backpack (QC vr_wornpack.qc): met at its box as it sits on the back (the model's bounds), the
    // monster's hit there (T_Damage: VR_WP_Hit counts it on the pack).
    if (ent->v.health > 0.f)
    {
        const glm::vec3 lo = qvr::geom::vec(mins), hi = qvr::geom::vec(maxs);
        const glm::vec3 grow = glm::max(glm::abs(lo), glm::abs(hi));
        glm::vec3       point{0.f}, normal{0.f};
        const float t = qvr::box3d::wornPackSegment(ent, a, b, za::max(grow.x, za::max(grow.y, grow.z)), point, normal);
        if (t >= 0.f && t < maxfraction && (!hit || t < h.t))
        {
            h             = Hit{};
            h.t           = t;
            h.startInside = t <= 0.f;
            h.point       = point;
            h.surface     = point;
            h.normal      = normal;
            hit           = true;
        }
    }
    if (!hit)
    {
        return 0;
    }
    ZA_MEMSET(trace, 0, sizeof(*trace));
    trace->fraction        = h.t;
    trace->startsolid      = h.startInside;
    trace->allsolid        = false;
    trace->inopen          = true;
    trace->endpos[0]       = h.point.x;
    trace->endpos[1]       = h.point.y;
    trace->endpos[2]       = h.point.z;
    trace->plane.normal[0] = h.normal.x;
    trace->plane.normal[1] = h.normal.y;
    trace->plane.normal[2] = h.normal.z;
    trace->plane.dist      = glm::dot(h.normal, h.point);
    trace->ent             = ent;
    return 1;
}

// A projectile's move (SV_PushEntity): a solid missile (MOVETYPE_FLYMISSILE, a bouncing grenade) meets monsters'
// models; its class from .vr_hitclass (the grappling hook's), else a gun's. AD support: its small MOVETYPE_FLY
// pellets retain that precision and meet corpses without changing AD's chosen projectile size/movement mode. Any
// projectile marked so (.vr_projectile, QC VR_Proj_Mark: AD's bolts, lasers and plasma, small MOVETYPE_FLY ones, and
// grenades) likewise meets corpses, gibs, knocked-down bodies and the shot boxes of grenades and wall torches
// (MOVE_HITGIBS), as a flying missile does (MOVE_MISSILE).
extern "C" int VR_HitModelMoveFlags(edict_t* ent)
{
    if (static_cast<int>(ent->v.solid) != SOLID_BBOX && static_cast<int>(ent->v.solid) != SOLID_SLIDEBOX)
    {
        return 0;
    }
    const bool marked = qvr::ad::precisePellet(ent) ||
                        qvr::progs::fieldFloatOr(ent, qvr::progs::fields().vr_projectile, 0.f) != 0.f;
    const int  move   = static_cast<int>(ent->v.movetype);
    // (A marked MOVETYPE_TOSS one too: the flare gun's flares, which set the corpses and ragdolls they meet on fire.)
    if (move != MOVETYPE_FLYMISSILE && move != MOVETYPE_BOUNCE &&
        !(marked && (move == MOVETYPE_FLY || move == MOVETYPE_TOSS)))
    {
        return 0;
    }
    const int corpseFlags = marked ? MOVE_HITGIBS : 0;
    const int klass       = static_cast<int>(qvr::progs::fieldFloatOr(ent, qvr::progs::fields().vr_hitclass, 0.f));
    if (klass < 0)
    {
        return corpseFlags; // its box, as before
    }
    return corpseFlags | MOVE_HITMODEL | ((klass & 3) << MOVE_HITMODEL_CLASS_SHIFT);
}

// ----------------------------------------------------------------------------
// Small things shots set off (vr_grenade_shoot; QC vr_grenade.qc, "Shooting grenades"; archive/ROUND21.md, "Shooting
// grenades"): a grenade with .vr_shot_radius (and takedamage) is met by shots and missiles at a cube that big round its
// middle (its model's half size and vr_grenade_shoot_pad; Quake's grenades are points, which a shot never meets), its
// owner's own shots too once .vr_shot_ownfrom has passed (not as it leaves his launcher). Any other move (a body's, a
// grenade's own, a gib's) meets it by Quake's rules.

namespace
{

// Whether a move (SV_Move's type, with its flags; `mover` the passedict) is a shot's or a missile's that sets a grenade
// off: a missile's move (MOVE_MISSILE: nails, rockets, lasers, spit, Vore pods), a gun's trace (MOVE_HITGIBS: the
// pellets, the lightning; MOVE_HITMODEL of the guns' class), a thrown thing's hit (MOVE_HITGIBS with the thrown class),
// and a melee blow's (vr_grenade_shoot_melee). Not a tossed thing's move (a grenade's own, a gib's, a prop's: they
// bounce past it as before), nor the grappling hook's.
[[nodiscard]] bool shotTargetMove(const edict_t* mover, int type)
{
    if (mover && mover != qcvm->edicts)
    {
        const int m = static_cast<int>(mover->v.movetype);
        if (m == MOVETYPE_BOUNCE || m == MOVETYPE_TOSS || m == MOVETYPE_GIB)
        {
            return false;
        }
    }
    const int base = type & ~(MOVE_HITGIBS | MOVE_HITMODEL | MOVE_HITMODEL_CLASS);
    if (base == MOVE_MISSILE)
    {
        return true;
    }
    if (base == MOVE_NOMONSTERS)
    {
        return false;
    }
    if (type & MOVE_HITMODEL)
    {
        const auto c = static_cast<qvr::hitmodel::Class>((type & MOVE_HITMODEL_CLASS) >> MOVE_HITMODEL_CLASS_SHIFT);
        if (c == qvr::hitmodel::Class::Melee)
        {
            return qvr::vr_grenade_shoot_melee.value != 0.f;
        }
        if (c == qvr::hitmodel::Class::Thrown)
        {
            return (type & MOVE_HITGIBS) != 0;
        }
        return c == qvr::hitmodel::Class::Guns;
    }
    return (type & MOVE_HITGIBS) != 0;
}

} // namespace

extern "C" int VR_ShotTargetClip(
    edict_t*     mover,
    edict_t*     touch,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          type,
    trace_t*     trace)
{
    const auto& f = qvr::progs::fields();
    if (f.vr_shot_radius < 0 || touch->v.takedamage == 0.f)
    {
        return -1;
    }
    const float r = za::min(qvr::progs::fieldFloat(touch, f.vr_shot_radius), static_cast<float>(VR_SHOT_TARGET_REACH));
    if (r <= 0.f || !shotTargetMove(mover, type))
    {
        return -1;
    }
    if (mover && mover != qcvm->edicts)
    {
        if (PROG_TO_EDICT(touch->v.owner) == mover &&
            qcvm->time < static_cast<double>(qvr::progs::fieldFloatOr(touch, f.vr_shot_ownfrom, 0.f)))
        {
            return 0; // (just left his launcher or hand)
        }
        if (PROG_TO_EDICT(mover->v.owner) == touch)
        {
            return 0;
        }
    }

    // Grenades use a cube. The longer charges use the projected bounds
    // of a capsule around the prop's current axis, also when thrown.
    glm::vec3   extent{r};
    const char* name   = PR_GetString(touch->v.classname);
    const bool  bundle = !ZA_STRCMP(name, "vr_dynbundle");
    const bool  charge = bundle || !ZA_STRCMP(name, "vr_dynamite");
    if (charge)
    {
        const auto up = qvr::held::axesFromAngles(touch->v.angles, false)[2];
        extent += glm::abs(up) * (4.5f - (bundle ? 2.55f : 0.85f));
    }
    float lo[3], hi[3];
    for (int i = 0; i < 3; i++)
    {
        const float mid = touch->v.origin[i] + (charge ? 0.f : 0.5f * (touch->v.mins[i] + touch->v.maxs[i]));
        lo[i]           = mid - extent[i] - maxs[i];
        hi[i]           = mid + extent[i] - mins[i];
    }
    float enter = -1.f, exit = 1.f;
    int   axis = -1;
    float sign = 0.f;
    for (int i = 0; i < 3; i++)
    {
        const float d = end[i] - start[i];
        if (za::fabs(d) < 1e-6f)
        {
            if (start[i] < lo[i] || start[i] > hi[i])
            {
                return 0;
            }
            continue;
        }
        float t0 = (lo[i] - start[i]) / d, t1 = (hi[i] - start[i]) / d;
        float s = -1.f; // (entering by the low face: its normal points down the axis)
        if (t0 > t1)
        {
            const float t = t0;
            t0            = t1;
            t1            = t;
            s             = 1.f;
        }
        if (t0 > enter)
        {
            enter = t0;
            axis  = i;
            sign  = s;
        }
        exit = za::min(exit, t1);
        if (enter > exit)
        {
            return 0;
        }
    }
    if (exit < 0.f || enter > 1.f)
    {
        return 0;
    }

    ZA_MEMSET(trace, 0, sizeof(*trace));
    trace->inopen = true;
    trace->ent    = touch;
    if (enter <= 0.f || axis < 0)
    {
        // (The move starts in it: met where it starts, facing back along the move.)
        trace->fraction = 0.f;
        VectorCopy(start, trace->endpos);
        float       d[3]{end[0] - start[0], end[1] - start[1], end[2] - start[2]};
        const float len = za::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        for (int i = 0; i < 3; i++)
        {
            trace->plane.normal[i] = len > 0.f ? -d[i] / len : 0.f;
        }
    }
    else
    {
        float       d[3]{end[0] - start[0], end[1] - start[1], end[2] - start[2]};
        const float len = za::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
        trace->fraction = za::max(0.f, enter - (len > 0.f ? 0.03125f / len : 0.f)); // (DIST_EPSILON short of it)
        for (int i = 0; i < 3; i++)
        {
            trace->endpos[i] = start[i] + d[i] * trace->fraction;
        }
        trace->plane.normal[axis] = sign;
    }
    trace->plane.dist = trace->endpos[0] * trace->plane.normal[0] + trace->endpos[1] * trace->plane.normal[1] +
                        trace->endpos[2] * trace->plane.normal[2];
    return 1;
}
