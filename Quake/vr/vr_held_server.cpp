#include "vr_setup_hosted.hpp"
#include "vr_flail_pose.hpp"
#include "vr_grip_measure.hpp"
#include <stdio.h>
#include <stdlib.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_disarmhull.hpp"
#include "vr_box3d.hpp"
#include "vr_netquat.hpp"
#include "vr_carry2h.hpp"
#include "vr_clientprefs.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_embed.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "cvars/vr_cvars_reload.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "tunables/vr_tunables_throw.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_grip.hpp"
#include "vr_handfit.hpp"
#include "vr_hands.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_netmove_server.hpp"
#include "vr_netsnap.hpp"
#include "vr_protocol.hpp"
#include "vr_units.hpp"
#include "vr_weapons.hpp"
#include "vr_attach.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Constants.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "vr_api_core.h"
#include "vr_api_host.h"
#include "vr_api_proto.h"


using namespace qvr;
#include "vr_held_hosted.hpp"
#include "vr_model_parts.hpp"
#include "vr_held_transform.hpp"
using qvr::held::DrawnTransform;
using qvr::held::sameTransform;
using qvr::held::visitDrawnTriangles;
namespace
{


using Triangle = handfit::Triangle;

// Only the bent positions change between catches. Retain the triangle order
// (gripped part first), welded seam representatives and cap connectivity.
struct GripTopology
{
    struct Member
    {
        int corner, group;
    };
    struct Edge
    {
        int a, b, group;
    };
    za::Vector<int>       triangles;
    za::Vector<Member>    members;
    za::Vector<Edge>      edges;
    za::Vector<glm::vec4> sums;
    int                   own{0};
};

struct GripTopologies
{
    ankerl::unordered_dense::map<const qmodel_t*, za::Vector<GripTopology>> models;
    auto                                                                    members()
    {
        return mem::list(models);
    }
};
mem::Cache<GripTopologies> gripTopologies{"limb grip rims",
                                          mem::MapChange | mem::GameDirChange | mem::ModelReload |
                                              mem::ModelSlots}; // seat-shared: server models

void buildRims(GripTopology& topology, const za::Vector<int>& corners, int n)
{
    const auto key = [](int a, int b) { return (static_cast<za::U64>(a) << 32) | static_cast<za::U64>(b); };
    ankerl::unordered_dense::map<za::U64, int> edges;
    za::Vector<int>                            last(n), parent(n, -1), group(n, -1);
    for (za::SizeT i = 0; i < corners.size(); i++)
    {
        const int a = corners[i], b = corners[i % 3 == 2 ? i - 2 : i + 1];
        edges[key(a, b)]++;
        edges[key(b, a)]--;
        last[a] = static_cast<int>(i);
    }
    const auto firstOf = [&](int v)
    {
        if (parent[v] < 0)
            parent[v] = v;
        while (parent[v] != v)
        {
            parent[v] = parent[parent[v]];
            v         = parent[v];
        }
        return v;
    };
    for (const auto& [edge, count] : edges)
    {
        if (count > 0)
        {
            const int a = firstOf(static_cast<int>(edge >> 32)), b = firstOf(static_cast<int>(edge & 0xffffffffu));
            parent[a] = b;
        }
    }
    for (int v = 0; v < n; ++v)
    {
        if (parent[v] < 0)
            continue;
        int& g = group[firstOf(v)];
        if (g < 0)
        {
            g = static_cast<int>(topology.sums.size());
            topology.sums.pushBack(glm::vec4{0.f});
        }
        topology.members.pushBack({last[v], g});
    }
    for (const auto& [edge, count] : edges)
    {
        const int a = static_cast<int>(edge >> 32), b = static_cast<int>(edge & 0xffffffffu);
        for (int i = 0; i < count; ++i)
            topology.edges.pushBack({last[b], last[a], group[firstOf(a)]});
    }
}

void closeRims(GripTopology& t, za::Vector<Triangle>& out)
{
    const auto at = [&](int i) { return out[i / 3].p[i % 3]; };
    for (auto& sum : t.sums)
        sum = glm::vec4{0.f};
    for (const auto& v : t.members)
        t.sums[v.group] += glm::vec4{at(v.corner), 1.f};
    for (const auto& edge : t.edges)
    {
        const auto& middle = t.sums[edge.group];
        out.pushBack({{at(edge.a), at(edge.b), glm::vec3{middle} / middle.w}});
    }
}

// A jointed limb's triangles bent as it is now (vr_box3d_limb.cpp), as its skinned copy is drawn; with `only`, that
// part's first: the triangles it moves the most.
int limbTriangles(edict_t* ent, const qmodel_t* model, const DrawnTransform& xf, int parts, za::Vector<Triangle>& out, int only = -1)
{
    const ragdoll::Rig* rig = ragdoll::limbRigFor(const_cast<qmodel_t*>(model));
    const auto*         hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (!rig || rig->numBones != parts || hdr->poseverttype != aliashdr_t::PV_QUAKE1)
    {
        return 0;
    }
    za::Array<glm::quat, ragdoll::maxBones> rot{};
    za::Array<glm::vec3, ragdoll::maxBones> pos{};
    for (int b = 0; b < parts; b++)
    {
        float scale = 1.f;
        (void)box3d::limbPartPose(ent, b, rot[static_cast<za::SizeT>(b)], pos[static_cast<za::SizeT>(b)], &scale);
        pos[static_cast<za::SizeT>(b)] /= scale;
    }
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    mdldequant::prepare(model);
    const auto vertex = [&](int i)
    {
        const int                   v    = mesh[indexes[i]].vertindex;
        const glm::vec3             rest = xf.so + xf.hs * mdldequant::poseVertex(hdr, 0, v);
        const ragdoll::VertWeights& w    = rig->weights[static_cast<za::SizeT>(v)];
        glm::vec3                   at{0.f};
        for (int k = 0; k < w.n; k++)
        {
            at += w.w[k] * (rot[w.bone[k]] * rest + pos[w.bone[k]]);
        }
        return xf.modelPoint(at);
    };
    if (only < 0)
    {
        out.reserve(hdr->numindexes / 3);
        for (int i = 0; i + 2 < hdr->numindexes; i += 3)
            out.pushBack({{vertex(i), vertex(i + 1), vertex(i + 2)}});
        return static_cast<int>(out.size());
    }
    auto&     variants = gripTopologies.models[model];
    const int part     = za::min(only, parts);
    if (static_cast<int>(variants.size()) <= part)
        variants.resize(part + 1);
    GripTopology& t = variants[part];
    if (t.triangles.empty())
    {
        const auto share = [&](int i)
        {
            const ragdoll::VertWeights& w  = rig->weights[static_cast<za::SizeT>(mesh[indexes[i]].vertindex)];
            float                       of = 0.f;
            for (int k = 0; k < w.n; k++)
            {
                of += w.bone[k] == only ? w.w[k] : 0.f;
            }
            return of;
        };
        za::Vector<int>                            corners;
        ankerl::unordered_dense::map<za::U64, int> places;
        corners.reserve(hdr->numindexes);
        for (const bool mine : {true, false})
        {
            for (int i = 0; i + 2 < hdr->numindexes; i += 3)
            {
                if ((share(i) + share(i + 1) + share(i + 2) > 1.5f) != mine)
                {
                    continue;
                }
                t.triangles.pushBack(i);
                t.own += mine ? 1 : 0;
                for (int j = 0; j < 3; j++)
                {
                    // (by its place, 0.01 units: a seam of its skin has two vertices in one)
                    const glm::vec3 v  = mdldequant::poseVertex(hdr, 0, mesh[indexes[i + j]].vertindex) * 100.f;
                    const za::U64   at = (static_cast<za::U64>(za::lround(v.x) & 0x1fffff) << 42) |
                                         (static_cast<za::U64>(za::lround(v.y) & 0x1fffff) << 21) |
                                         static_cast<za::U64>(za::lround(v.z) & 0x1fffff);
                    corners.pushBack(places.try_emplace(at, static_cast<int>(places.size())).first->second);
                }
            }
        }
        buildRims(t, corners, static_cast<int>(places.size()));
    }
    out.reserve(t.triangles.size() + t.edges.size());
    for (int i : t.triangles)
        out.pushBack({{vertex(i), vertex(i + 1), vertex(i + 2)}});
    closeRims(t, out);
    return t.own;
}

bool drawnTriangles(edict_t* ent, const qmodel_t* model, za::Vector<Triangle>& out)
{
    using namespace progs;
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(ent, f.model_scale),
                            fieldVec(ent, f.model_scale_origin),
                            fieldVec(ent, f.model_offset)};
    out.clear();
    if (const int parts = box3d::limbSerial(NUM_FOR_EDICT(ent)) ? static_cast<int>(model->numframes) : 0)
    {
        limbTriangles(ent, model, xf, parts, out);
        return !out.empty();
    }
    visitDrawnTriangles(model,
                        xf,
                        static_cast<int>(ent->v.frame),
                        [&](const glm::vec3& a, const glm::vec3& b, const glm::vec3& c) { out.pushBack({{a, b, c}}); });
    return !out.empty();
}

// The drawn meshes, made once (agclose: the fist's gap against an armed monster's weapon re-posed its model's triangles
// for each of the fist's spheres, every frame, 5 ms). A model is rigid in a frame: its triangles in its axes relative
// to its origin depend only on the model, its frame's pose and its drawn transform (the networked scale and offset, a
// prop's Size), so each such mesh is made once, with a box tree over it (MeshNode), and the queries bring their points
// into its space instead. Freed on a map change, a game change, a model reload.
struct MeshNode
{
    glm::vec3 lo{0.f}, hi{0.f};
    int       first{0}, count{0}; // a leaf's triangles (count > 0)
    int       right{0};           // an inner node's second child (its first is the next node)
};

struct DrawnMesh
{
    const qmodel_t*      model{nullptr};
    int                  pose{-1};
    DrawnTransform       xf;
    bool                 ok{false};
    za::Vector<Triangle> tris;
    za::Vector<MeshNode> nodes;
    float                outwards{1.f}; // which way its triangles are wound: the sign of the volume they enclose
    disarmhull::Hull     hull;          // its triangles' convex hull (drawnHull: made the first time asked)
    // drawnExtent's answer (a function of this mesh alone: made the first time asked, dropped with the mesh)
    mutable bool      extentDone{false};
    mutable bool      extentOk{false};
    mutable glm::vec3 extentBack{0.f}, extentFront{0.f};
    mutable float     extentRadius{0.f};
    DrawnMesh(const qmodel_t* m, int p, const DrawnTransform& t) : model{m}, pose{p}, xf{t}
    {
    }
};

struct DrawnMeshCache
{
    ankerl::unordered_dense::map<za::U64, DrawnMesh> meshes; // by the model, pose and transform's hash
    auto                                             members()
    {
        return mem::list(meshes);
    }
};
// seat-shared: a cache of the shared models
mem::Cache<DrawnMeshCache> drawnMeshes{"held drawn meshes", mem::MapChange | mem::GameDirChange | mem::ModelReload};

constexpr int meshLeaf = 4; // triangles a leaf holds at most
// The box tree splits by place down to this level, below it by count, so that a mesh whose triangles crowd together
// ever closer can't make it deep: at most 29 levels more (as many triangles as an int counts).
constexpr int meshSplits = 32;
// The nodes a walk of the tree may have waiting: more than it has levels.
constexpr int meshStack = 64;

void triBox(const Triangle& t, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::min(t.p[0], glm::min(t.p[1], t.p[2]));
    hi = glm::max(t.p[0], glm::max(t.p[1], t.p[2]));
}

// The box tree over tris[first, first + count) (reordered), its root at nodes' end, `level` nodes below the tree's.
void buildMeshNodes(DrawnMesh& m, int first, int count, int level = 0)
{
    const int at = static_cast<int>(m.nodes.size());
    m.nodes.pushBack(MeshNode{});
    glm::vec3 lo{1e30f}, hi{-1e30f}, clo{1e30f}, chi{-1e30f};
    for (int i = first; i < first + count; i++)
    {
        glm::vec3 a, b;
        triBox(m.tris[static_cast<za::SizeT>(i)], a, b);
        lo                = glm::min(lo, a);
        hi                = glm::max(hi, b);
        const glm::vec3 c = (a + b) * 0.5f;
        clo               = glm::min(clo, c);
        chi               = glm::max(chi, c);
    }
    m.nodes[static_cast<za::SizeT>(at)].lo = lo;
    m.nodes[static_cast<za::SizeT>(at)].hi = hi;
    if (count <= meshLeaf)
    {
        m.nodes[static_cast<za::SizeT>(at)].first = first;
        m.nodes[static_cast<za::SizeT>(at)].count = count;
        return;
    }
    // Split at the middle of the widest axis of the triangles' middles (all on one side, or too deep: halves by count).
    const glm::vec3 ext  = chi - clo;
    const int       axis = ext.x >= ext.y && ext.x >= ext.z ? 0 : ext.y >= ext.z ? 1 : 2;
    const float     mid  = (clo[axis] + chi[axis]) * 0.5f;
    Triangle*       t    = m.tris.data() + first;
    int             left = 0;
    for (int i = 0; i < count; i++)
    {
        if ((t[i].p[0][axis] + t[i].p[1][axis] + t[i].p[2][axis]) * (1.f / 3.f) < mid)
        {
            const Triangle keep = t[left];
            t[left]             = t[i];
            t[i]                = keep;
            left++;
        }
    }
    if (left == 0 || left == count || level >= meshSplits)
    {
        left = count / 2;
    }
    buildMeshNodes(m, first, left, level + 1);
    m.nodes[static_cast<za::SizeT>(at)].right = static_cast<int>(m.nodes.size());
    buildMeshNodes(m, first + left, count - left, level + 1);
}

// `ent`'s drawn mesh (null: none).
[[nodiscard]] const DrawnMesh* drawnMesh(edict_t* ent, const qmodel_t* model)
{
    using namespace progs;
    const FieldOffsets&  f = fields();
    const glm::vec3      zero{0.f};
    const DrawnTransform xf{model,
                            f.model_scale >= 0 ? fieldVec(ent, f.model_scale) : zero,
                            f.model_scale_origin >= 0 ? fieldVec(ent, f.model_scale_origin) : zero,
                            f.model_offset >= 0 ? fieldVec(ent, f.model_offset) : zero};
    int                  pose          = 0;
    int                  triangleCount = 0;
    if (model->type == mod_alias)
    {
        const auto* hdr   = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
        const int   frame = static_cast<int>(ent->v.frame);
        pose = hdr->numframes > 0 ? hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose : 0;
        triangleCount = hdr->numindexes / 3;
    }
    const za::U32 bend = box3d::limbSerial(NUM_FOR_EDICT(ent)); // (a jointed limb: made again in place as it bends)
    if (bend)
    {
        pose = static_cast<int>(bend & 0x7fffffffu);
    }
    za::U64    h   = 1469598103934665603ull;
    const auto mix = [&h](const void* p, za::SizeT n)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
        }
    };
    // NOLINTNEXTLINE(bugprone-sizeof-expression): hashes the pointer's value
    mix(&model, sizeof(model));
    const int whose = bend ? -NUM_FOR_EDICT(ent) : pose;
    mix(&whose, sizeof(whose));
    // The whole transform, the weapon model transform (vr_wofs, Weapon Studio) included: tuning it mid-map makes
    // a new mesh (and drawnExtent a new answer) instead of taking the in-place branch below.
    const float numbers[] =
        {xf.netScale.x,
         xf.netScale.y,
         xf.netScale.z,
         xf.scaleOrigin.x,
         xf.scaleOrigin.y,
         xf.scaleOrigin.z,
         xf.offset.x,
         xf.offset.y,
         xf.offset.z,
         xf.size,
         xf.alias ? 1.f : 0.f,
         xf.t.active ? 1.f : 0.f,
         xf.t.k,
         xf.t.offset.x,
         xf.t.offset.y,
         xf.t.offset.z,
         xf.t.scale.x,
         xf.t.scale.y,
         xf.t.scale.z,
         xf.so.x,
         xf.so.y,
         xf.so.z,
         xf.hs.x,
         xf.hs.y,
         xf.hs.z};
    mix(numbers, sizeof(numbers));
    auto& meshes = drawnMeshes.meshes;
    auto  it     = meshes.find(h);
    if (it != meshes.end() && it->second.model == model && it->second.pose == pose && sameTransform(it->second.xf, xf))
    {
        return it->second.ok ? &it->second : nullptr;
    }
    DrawnMesh* made = nullptr;
    if (it != meshes.end())
    {
        // (another's with the same hash: made again in its place, its vectors' room kept)
        made        = &it->second;
        made->model = model;
        made->pose  = pose;
        made->xf    = xf;
        made->nodes.clear();
        made->hull.points  = 0; // (drawnHull makes it again: disarmhull::make empties it keeping its room)
        made->hull.ok      = false;
        made->extentDone   = false; // (drawnExtent's answer was the other mesh's)
        made->extentOk     = false;
        made->extentBack   = glm::vec3{0.f};
        made->extentFront  = glm::vec3{0.f};
        made->extentRadius = 0.f;
    }
    else
    {
        made = &meshes.try_emplace(h, model, pose, xf).first->second;
    }
    DrawnMesh& m = *made;
    // A single breakable can create dozens of distinct meshes. Reserve once on the miss,
    // before triangle emission. Limb cuts reserve for their own topology in limbTriangles.
    if (model->type == mod_brush)
    {
        for (int i = 0; i < model->nummodelsurfaces; ++i)
            triangleCount += za::max(0, model->surfaces[model->firstmodelsurface + i].numedges - 2);
    }
    if (!bend && triangleCount > 0)
        m.tris.reserve(static_cast<za::SizeT>(triangleCount));
    m.ok = drawnTriangles(ent, model, m.tris);
    if (m.ok)
    {
        // Spatial splits average about three triangles per leaf. There are L-1 internal nodes.
        m.nodes.reserve(m.tris.size() * 2 / 3 + 1);
        buildMeshNodes(m, 0, static_cast<int>(m.tris.size()));
        // (a brush model's faces are wound one way, an alias model's the other)
        float volume = 0.f;
        for (const Triangle& t : m.tris)
        {
            volume += glm::dot(t.p[0], glm::cross(t.p[1], t.p[2]));
        }
        m.outwards = volume < 0.f ? -1.f : 1.f;
    }
    return m.ok ? &m : nullptr;
}

[[nodiscard]] float boxDistance(const glm::vec3& p, const glm::vec3& lo, const glm::vec3& hi)
{
    return glm::length(p - glm::clamp(p, lo, hi));
}

// Which way a walk of the box tree goes: the nearer child first (a search that shrinks its reach on the way), or as the
// triangles stand in the mesh.
enum class MeshOrder
{
    NearestFirst,
    AsInMesh
};

// Walks `m`'s box tree: `fn` gets every triangle of the leaves whose box is nearer to `p` (local) than `within`, and
// says whether to go on. `within` is read again at each box: `fn` may shrink it.
template <MeshOrder order, typename Fn>
void visitNear(const DrawnMesh& m, const glm::vec3& p, const float& within, Fn&& fn)
{
    int stack[meshStack]; // (at most one waits a level: never full)
    int n      = 0;
    stack[n++] = 0;
    while (n > 0)
    {
        const int       self = stack[--n];
        const MeshNode& node = m.nodes[static_cast<za::SizeT>(self)];
        if (boxDistance(p, node.lo, node.hi) >= within)
        {
            continue;
        }
        if (node.count > 0)
        {
            for (int i = node.first; i < node.first + node.count; i++)
            {
                if (!fn(m.tris[static_cast<za::SizeT>(i)]))
                {
                    return;
                }
            }
            continue;
        }
        const int a = self + 1;
        const int b = node.right;
        // (popped first: the one pushed last)
        bool aFirst = true;
        if constexpr (order == MeshOrder::NearestFirst)
        {
            const MeshNode& na = m.nodes[static_cast<za::SizeT>(a)];
            const MeshNode& nb = m.nodes[static_cast<za::SizeT>(b)];
            aFirst             = boxDistance(p, na.lo, na.hi) <= boxDistance(p, nb.lo, nb.hi);
        }
        stack[n++] = aFirst ? b : a;
        stack[n++] = aFirst ? a : b;
    }
}

// The nearest of `m`'s triangles to `p` (local), if nearer than `best` (updated, with `at`).
void meshNearest(const DrawnMesh& m, const glm::vec3& p, float& best, glm::vec3* at)
{
    visitNear<MeshOrder::NearestFirst>(m,
                                       p,
                                       best,
                                       [&](const Triangle& t)
    {
        const glm::vec3 q = geom::closestOnTriangle(p, t.p[0], t.p[1], t.p[2]);
        const float     d = glm::distance(p, q);
        if (d < best)
        {
            best = d;
            if (at)
            {
                *at = q;
            }
        }
        return true;
    });
}

// The mesh's nearest point to a point beside it, and its pseudo-normal there (Baerentzen and Aanaes: the outward
// normals of every triangle meeting at it, a corner's weighted by their angles there): the point is behind the surface
// when it is behind that. (One triangle's own normal says little at an edge or a corner: of a blade's or a barrel's
// triangles meeting there, all as near, some face away from a point beside it.)
struct SurfacePoint
{
    float     distance{ZA_FLOAT_MAX};
    glm::vec3 at{0.f};
    glm::vec3 normal{0.f};
};

// The drawn fist (hand_base.mdl and the finger models, all curled: grip and trigger held) as seen
// along its palm's normal: how far its surface reaches towards the palm's side, in cm from the grip
// (the tracked hand's pose, the controller's), over a 1 cm grid of the hand's forward and up. Measured
// from the drawn models' triangles as the view places them (vr_view.cpp: the finger offsets and the
// fist's angles), at the defaults the hand offsets were tuned at (vr_world_scale 1.25,
// vr_gunmodelscale 0.7); the hand scales with weapons::offsetScale(). Mirrored, the off hand's is the
// same. The grip is at the fist's front top: the fingers curl round below and behind it, their
// knuckles furthest out (4.2 cm).
constexpr float none         = -99.f;
constexpr int   fistForward0 = -19; // the first column's cell: -19..-18 cm along the hand's forward
constexpr int   fistUp0      = -2;  // the first row's: -2..-1 cm up
constexpr int   fistColumns  = 19;
constexpr int   fistRows     = 12;
constexpr float fistSurface[fistRows][fistColumns] = {
    // clang-format off
    { none,  none,  none,  none,  none,  none,  none,  -0.3f,   1.0f,   1.9f,   2.7f,   3.7f,   3.8f,   3.0f,  none,  none,  none,  none,  none}, // up -2
    { none,  none,  none,  none,  -2.2f,  -1.3f,   0.4f,   1.9f,   2.6f,   3.2f,   3.7f,   4.1f,   4.2f,   3.9f,   3.0f,  none,  none,  none,  none}, // up -3
    { none,  none,  none,  -1.8f,  -0.8f,   1.5f,   2.0f,   2.5f,   3.0f,   3.2f,   3.6f,   3.8f,   4.1f,   3.9f,   3.6f,   3.0f,  -0.4f,  -1.7f,  none}, // up -4
    { -1.7f,  -1.4f,  -1.0f,  -0.4f,   0.7f,   1.6f,   2.1f,   2.6f,   3.0f,   3.2f,   3.3f,   3.4f,   4.0f,   3.9f,   3.6f,   3.2f,   1.7f,   0.8f,  -0.3f}, // up -5
    { -0.8f,  -0.7f,  -0.7f,  -0.4f,   0.9f,   1.7f,   2.2f,   2.7f,   3.0f,   3.1f,   2.7f,   2.9f,   3.0f,   3.8f,   3.6f,   2.7f,   1.8f,   0.8f,  -0.3f}, // up -6
    { -0.8f,  -0.8f,  -0.8f,  -0.5f,   0.9f,   1.7f,   2.2f,   2.7f,   2.8f,   2.4f,   0.9f,   2.6f,   2.7f,   2.9f,   3.0f,   2.2f,   0.9f,  -0.2f,  none}, // up -7
    { -0.9f,  -0.8f,  -0.8f,  -0.6f,   0.3f,   1.2f,   1.9f,   2.3f,   2.1f,   1.7f,   0.9f,   2.5f,   2.6f,   2.7f,   2.7f,   1.7f,   0.4f,  -0.9f,  none}, // up -8
    { -1.0f,  -0.9f,  -0.9f,  -0.7f,   0.2f,   0.8f,   1.3f,   1.4f,   1.3f,   1.1f,   0.4f,   2.0f,   2.2f,   2.4f,   2.4f,   1.2f,  -0.4f,  -1.7f,  none}, // up -9
    { none,  -1.9f,  -1.3f,  -0.7f,   0.2f,   0.5f,   0.6f,   0.8f,   0.7f,   0.4f,  -0.1f,   1.5f,   1.6f,   1.8f,   1.8f,   0.8f,  -0.7f,  none,  none}, // up -10
    { none,  none,  none,  -2.6f,  -0.9f,  -0.2f,   0.0f,   0.2f,   0.2f,  -0.3f,  -0.5f,   0.8f,   1.0f,   1.2f,   1.3f,  -0.1f,  -2.1f,  none,  none}, // up -11
    { none,  none,  none,  none,  none,  none,  -2.2f,  -1.6f,  -1.0f,  -0.7f,  -0.7f,   0.1f,   0.4f,   0.6f,   0.7f,  -0.5f,  none,  none,  none}, // up -12
    { none,  none,  none,  none,  none,  none,  none,  none,  none,  none,  none,  none,  none,  -0.0f,  -0.0f,  none,  none,  none,  none}, // up -13
    // clang-format on
};

// Extra gap for the model (vr_held_fit_gaps: "name=cm ...", a name matching the end of the model's).
float modelGap(const qmodel_t* model)
{
    const char*     list       = vr_held_fit_gaps.string;
    const za::SizeT nameLength = ZA_STRLEN(model->name);
    while (list && *list)
    {
        while (*list == ' ' || *list == ',' || *list == ';')
        {
            list++;
        }
        const char* eq = ZA_STRCHR(list, '=');
        if (!eq)
        {
            break;
        }
        const za::SizeT length = static_cast<za::SizeT>(eq - list);
        const float     cm     = static_cast<float>(atof(eq + 1));
        if (length > 0 && length <= nameLength &&
            !q_strncasecmp(model->name + nameLength - length, list, static_cast<int>(length)))
        {
            return cm;
        }
        list = eq + 1;
        while (*list && *list != ' ' && *list != ',' && *list != ';')
        {
            list++;
        }
    }
    return 0.f;
}

// The held things' shape tests' buffers (the server's frame and the client's view: the main thread). Each function its
// own: drawnVertices runs inside others' tests (a hull being made).
struct HeldScratch
{
    za::Vector<glm::vec3>    centreVertices; // drawnCentre
    za::Vector<glm::vec4>    fistLocal;      // fistInMesh: the fist's spheres in the thing's axes
    za::Vector<SurfacePoint> fistNearest;    // fistContact: the surface's nearest point to each
    za::Vector<glm::vec4>    grabSpheres;    // grabTouch: the fist's spheres in the world
    za::Vector<Triangle>     fitTris;        // surfaceFit
    za::Vector<Triangle>     partTris;       // drawnVertices: a jointed limb's one part
    za::Vector<glm::vec4>    fitCells;       // surfaceFit: the fist's cells (the hand's frame)
    auto                     members()
    {
        return qvr::mem::list(centreVertices, fistLocal, fistNearest, grabSpheres, fitTris, partTris, fitCells);
    }
};
// seat-shared: scratch, used within one call
mem::Scratch<HeldScratch> heldScratch{"held"};

} // namespace

namespace qvr::held
{

bool drawnMagazineVertices(edict_t* gun, const qmodel_t* mag, za::Vector<glm::vec3>& out)
{
    out.clear();
    const int       index = static_cast<int>(gun->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    using namespace progs;
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(gun, f.model_scale),
                            fieldVec(gun, f.model_scale_origin),
                            fieldVec(gun, f.model_offset)};
    return magazinePoints(xf, mag, false, out);
}

bool drawnAttachmentVertices(edict_t* gun, int kind, za::Vector<glm::vec3>& out)
{
    out.clear();
    const int                     index = static_cast<int>(gun->v.modelindex);
    const qmodel_t*               model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const attach::KindInfo* const info  = attach::info(kind);
    if (!model || model->type != mod_alias || !info)
    {
        return false;
    }
    const attach::Mount m   = attach::mount(weapons::slotForModel(model), kind);
    qmodel_t* const     att = m.fits ? Mod_ForName(info->model, false) : nullptr;
    if (!att || att->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(att));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    using namespace progs;
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(gun, f.model_scale),
                            fieldVec(gun, f.model_scale_origin),
                            fieldVec(gun, f.model_offset)};
    const int            pose = hdr->frames[0].firstpose;
    const glm::vec3      so{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3      hs{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    mdldequant::prepare(att);
    out.reserve(static_cast<za::SizeT>(hdr->numverts) + 1);
    // (propguns: on the part that carries the mount as it is posed: the open super shotgun's barrels)
    const float open = propOpen(gun);
    for (int i = 0; i < hdr->numverts; i++)
    {
        out.pushBack(xf.modelPoint(
            posedMountPoint(model, open, attach::onGun(m, so + hs * mdldequant::poseVertex(hdr, pose, i)))));
    }
    if (glm::length(info->tip) > 1e-3f)
    {
        // (its point exactly: the stick test's tip)
        out.pushBack(xf.modelPoint(posedMountPoint(model, open, attach::onGun(m, info->tip))));
    }
    return true;
}

float propOpen(edict_t* ent)
{
    using namespace progs;
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const float     open  = view::gunOpenAngle(model);
    if (open <= 0.f)
    {
        return 0.f;
    }
    const FieldOffsets& f = fields();
    if (modelmeta::is(model, modelmeta::Id::VShot2))
    {
        constexpr int weaponFlagSsgOpen = 32; // QC's QVR_WPNFLAG_SSG_OPEN (vr_defs.qc)
        return (static_cast<int>(fieldFloatOr(ent, f.weaponflags, 0.f)) & weaponFlagSsgOpen) ? open : 0.f;
    }
    // (the revolver: its record's, wherever it is: docs/vr-port/WEAPON_STATE.md)
    const int ref = f.weaponinst >= 0 && f.wi_rv_open >= 0 ? fieldInt(ent, f.weaponinst) : 0;
    edict_t*  rec = ref > 0 ? PROG_TO_EDICT(ref) : nullptr;
    return rec && !rec->free && fieldFloatOr(rec, f.wi_rv_open, 0.f) != 0.f ? open : 0.f;
}

glm::vec3 posedMountPoint(const qmodel_t* gun, float open, const glm::vec3& p)
{
    view::GunPart parts[view::maxGunParts];
    const int     n = view::gunParts(gun, open, parts);
    for (int i = 0; i < n; i++)
    {
        if (parts[i].mount)
        {
            return parts[i].turn * p + parts[i].at;
        }
    }
    return p;
}

bool drawnPosedVertices(edict_t* ent, float open, za::Vector<glm::vec3>& out)
{
    out.clear();
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    view::GunPart   parts[view::maxGunParts];
    const int       n = model ? view::gunParts(model, open, parts) : 0;
    if (n == 0)
    {
        return false;
    }
    using namespace progs;
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(ent, f.model_scale),
                            fieldVec(ent, f.model_scale_origin),
                            fieldVec(ent, f.model_offset)};
    for (int k = 0; k < n; k++)
    {
        qmodel_t* const part = Mod_ForName(parts[k].model, false);
        if (!part || part->type != mod_alias)
        {
            out.clear();
            return false;
        }
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(part));
        if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
            hdr->numframes <= 0)
        {
            out.clear();
            return false;
        }
        const int       pose    = hdr->frames[0].firstpose;
        const auto*     base    = reinterpret_cast<const byte*>(hdr);
        const auto*     mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
        const auto*     indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
        const glm::vec3 so{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
        const glm::vec3 hs{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
        mdldequant::prepare(part);
        const int corners = hdr->numindexes - hdr->numindexes % 3; // (whole triangles)
        for (int i = 0; i < corners; i++)
        {
            const glm::vec3 p = so + hs * mdldequant::poseVertex(hdr, pose, mesh[indexes[i]].vertindex);
            out.pushBack(xf.modelPoint(parts[k].turn * p + parts[k].at));
        }
    }
    return out.size() >= 3;
}

glm::vec3 drawnModelPoint(edict_t* ent, const glm::vec3& p)
{
    using namespace progs;
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model || (model->type != mod_alias && model->type != mod_brush))
    {
        return p;
    }
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(ent, f.model_scale),
                            fieldVec(ent, f.model_scale_origin),
                            fieldVec(ent, f.model_offset)};
    return xf.modelPoint(p);
}

bool drawnVertices(edict_t* ent, za::Vector<glm::vec3>& out, int part, int* own)
{
    out.clear();
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (model && part >= 0 && box3d::limbSerial(NUM_FOR_EDICT(ent)))
    {
        const progs::FieldOffsets& f = progs::fields();
        const DrawnTransform       xf{model,
                                      progs::fieldVec(ent, f.model_scale),
                                      progs::fieldVec(ent, f.model_scale_origin),
                                      progs::fieldVec(ent, f.model_offset)};
        za::Vector<Triangle>&      tris = heldScratch.partTris;
        tris.clear();
        const int mine = limbTriangles(ent, model, xf, static_cast<int>(model->numframes), tris, part);
        if (own)
        {
            *own = mine * 3;
        }
        for (const Triangle& t : tris)
        {
            out.emplaceBackRange(t.p, 3);
        }
        if (!out.empty())
        {
            return true;
        }
    }
    const DrawnMesh* mesh = model ? drawnMesh(ent, model) : nullptr; // (made once)
    if (!mesh)
    {
        return false;
    }
    out.reserve(mesh->tris.size() * 3);
    for (const Triangle& t : mesh->tris)
    {
        out.emplaceBackRange(t.p, 3);
    }
    return true;
}

namespace
{

// drawnCentre's: each drawn shape's middle by what drawnTriangles makes it from (the model, its pose, the transform).
struct CentreKey
{
    const qmodel_t*    model{nullptr};
    int                pose{-1}; // (a brush model's faces have none)
    float              xf[25]{}; // DrawnTransform's numbers
    [[nodiscard]] bool operator==(const CentreKey& o) const
    {
        return model == o.model && pose == o.pose && !ZA_MEMCMP(xf, o.xf, sizeof(xf));
    }
};
struct CentreEntry
{
    CentreKey key;
    glm::vec3 centre{0.f};
    bool      ok{false};
};
// seat-shared: a cache of the shared models
ankerl::unordered_dense::map<za::U64, CentreEntry> drawnCentres; // by CentreKey's hash

} // namespace

bool drawnCentre(edict_t* ent, glm::vec3& out)
{
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model || (model->type != mod_brush && model->type != mod_alias))
    {
        return false;
    }
    using namespace progs;
    const FieldOffsets&  f = fields();
    const DrawnTransform xf{model,
                            fieldVec(ent, f.model_scale),
                            fieldVec(ent, f.model_scale_origin),
                            fieldVec(ent, f.model_offset)};
    CentreKey            key;
    key.model = model;
    if (model->type == mod_alias)
    {
        const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
        if (hdr->numframes <= 0)
        {
            return false;
        }
        const int frame = static_cast<int>(ent->v.frame);
        key.pose        = hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose; // (drawnTriangles')
    }
    const float numbers[] =
        {xf.alias ? 1.f : 0.f,
         xf.t.active ? 1.f : 0.f,
         xf.t.k,
         xf.t.offset.x,
         xf.t.offset.y,
         xf.t.offset.z,
         xf.t.scale.x,
         xf.t.scale.y,
         xf.t.scale.z,
         xf.so.x,
         xf.so.y,
         xf.so.z,
         xf.hs.x,
         xf.hs.y,
         xf.hs.z,
         xf.netScale.x,
         xf.netScale.y,
         xf.netScale.z,
         xf.scaleOrigin.x,
         xf.scaleOrigin.y,
         xf.scaleOrigin.z,
         xf.offset.x,
         xf.offset.y,
         xf.offset.z,
         xf.size};
    static_assert(sizeof(numbers) == sizeof(key.xf));
    ZA_MEMCPY(key.xf, numbers, sizeof(numbers));
    za::U64    h = 1469598103934665603ull; // (FNV-1a over the key's bytes: the model's address, the pose, the numbers)
    const auto mix = [&h](const void* p, za::SizeT n)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            h = (h ^ static_cast<const unsigned char*>(p)[i]) * 1099511628211ull;
        }
    };
    // NOLINTNEXTLINE(bugprone-sizeof-expression): hashes the pointer's value
    mix(&key.model, sizeof(key.model));
    mix(&key.pose, sizeof(key.pose));
    mix(key.xf, sizeof(key.xf));
    CentreEntry& e = drawnCentres[h];
    if (!(e.key == key)) // (a new one, or another's with the same hash: made again)
    {
        e                               = CentreEntry{};
        e.key                           = key;
        za::Vector<glm::vec3>& vertices = heldScratch.centreVertices;
        e.ok                            = drawnVertices(ent, vertices) && !vertices.empty();
        if (e.ok)
        {
            glm::vec3 middle{0.f};
            for (const glm::vec3& v : vertices)
            {
                middle += v;
            }
            e.centre = middle / static_cast<float>(vertices.size());
        }
    }
    out = e.centre;
    return e.ok;
}

void forgetDrawnCentres()
{
    drawnCentres.clear();
}

namespace
{

// `ent`'s drawn mesh (its triangles in its axes relative to its origin: drawnMesh, made once), and those axes and
// origin; null if it has none.
const DrawnMesh* entityMesh(edict_t* ent, glm::mat3& axes, glm::vec3& origin)
{
    const int        index = static_cast<int>(ent->v.modelindex);
    const qmodel_t*  model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const DrawnMesh* m     = model ? drawnMesh(ent, model) : nullptr;
    if (!m)
    {
        return nullptr;
    }
    axes   = axesFromAngles(ent->v.angles, model->type == mod_brush);
    origin = geom::vec(ent->v.origin);
    return m;
}

// The box `ent`'s model is drawn in (the networked scale and offset), in its axes relative to its origin.
void drawnBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi)
{
    using namespace progs;
    const FieldOffsets& f     = fields();
    const int           index = static_cast<int>(ent->v.modelindex);
    const qmodel_t*     model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    lo                        = geom::vec(ent->v.mins);
    hi                        = geom::vec(ent->v.maxs);
    if (model && (model->type == mod_alias || model->type == mod_brush))
    {
        const glm::vec3 zero{0.f};
        modelBox(model,
                 f.model_scale >= 0 ? fieldVec(ent, f.model_scale) : zero,
                 f.model_scale_origin >= 0 ? fieldVec(ent, f.model_scale_origin) : zero,
                 f.model_offset >= 0 ? fieldVec(ent, f.model_offset) : zero,
                 lo,
                 hi);
    }
}

// Whether the world point `p` is within `margin` of the box `ent` is drawn in.
bool nearDrawnBox(edict_t* ent, const glm::vec3& p, float margin)
{
    glm::vec3 lo, hi;
    drawnBox(ent, lo, hi);
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const glm::mat3 axes  = axesFromAngles(ent->v.angles, model && model->type == mod_brush);
    const glm::vec3 local = glm::transpose(axes) * (p - geom::vec(ent->v.origin));
    return glm::all(glm::lessThanEqual(glm::abs(local - (lo + hi) * 0.5f), (hi - lo) * 0.5f + glm::vec3{margin}));
}


// A sphere round all of `spheres`: its middle, and its radius.
float bounds(const za::Vector<glm::vec4>& spheres, glm::vec3& centre)
{
    centre = glm::vec3{0.f};
    for (const glm::vec4& s : spheres)
    {
        centre += glm::vec3{s};
    }
    centre /= static_cast<float>(za::max<za::SizeT>(spheres.size(), 1));
    float bound = 0.f;
    for (const glm::vec4& s : spheres)
    {
        bound = za::fmax(bound, glm::distance(glm::vec3{s}, centre) + s.w);
    }
    return bound;
}

// A fist's spheres (world) in the axes of a thing's mesh, relative to its origin (entityMesh's).
const za::Vector<glm::vec4>& fistInMesh(const za::Vector<glm::vec4>& spheres, const glm::mat3& axes, const glm::vec3& origin)
{
    const glm::mat3        toLocal = glm::transpose(axes);
    za::Vector<glm::vec4>& local   = heldScratch.fistLocal;
    local.clear();
    for (const glm::vec4& s : spheres)
    {
        local.pushBack(glm::vec4{toLocal * (glm::vec3{s} - origin), s.w});
    }
    return local;
}

} // namespace

bool nearDrawn(edict_t* ent, const glm::vec3& p, float margin)
{
    return nearDrawnBox(ent, p, margin);
}

const disarmhull::Hull* drawnHull(edict_t* ent)
{
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* cm = entityMesh(ent, axes, origin);
    if (!cm || cm->tris.empty())
    {
        return nullptr;
    }
    DrawnMesh* m = const_cast<DrawnMesh*>(cm); // (the cache's own: its hull made once)
    if (m->hull.points == 0)
    {
        za::Vector<glm::vec3>& points = heldScratch.centreVertices;
        points.clear();
        for (const Triangle& t : m->tris)
        {
            for (int i = 0; i < 3; i++)
            {
                points.pushBack(t.p[i]);
            }
        }
        disarmhull::make(points.data(), static_cast<int>(points.size()), m->hull);
    }
    return m->hull.ok ? &m->hull : nullptr;
}

namespace
{
bool computeExtent(edict_t* ent, glm::vec3& back, glm::vec3& front, float& radius)
{
    // Its hull's long axis (its two corners farthest apart: a blade's length whichever way its model has it, not its
    // model's x), through its corners' middle, from the least to the most of them along it; the radius their most off it.
    const disarmhull::Hull* h = drawnHull(ent);
    if (!h || h->corners.size() < 2)
    {
        return false;
    }
    const auto at = [h](za::SizeT i) { return glm::vec3{h->corners[i].x, h->corners[i].y, h->corners[i].z}; };
    za::SizeT  ia = 0, ib = 0;
    float      best = -1.f;
    glm::vec3  mid{0.f};
    for (za::SizeT i = 0; i < h->corners.size(); i++)
    {
        mid += at(i);
        for (za::SizeT j = i + 1; j < h->corners.size(); j++)
        {
            const float d2 = glm::dot(at(i) - at(j), at(i) - at(j));
            if (d2 > best)
            {
                best = d2;
                ia   = i;
                ib   = j;
            }
        }
    }
    mid /= static_cast<float>(h->corners.size());
    glm::vec3 dir = at(ib) - at(ia);
    if (glm::length(dir) < 1e-4f)
    {
        return false;
    }
    dir = glm::normalize(dir);
    // The line along `d` through `m`: from the least to the most of the corners along it, the radius their most off it;
    // `out` the most its two ends lie outside the hull (its faces' planes).
    const auto line = [h, &at](glm::vec3 d, const glm::vec3& m, glm::vec3& b, glm::vec3& fr, float& r, float& out)
    {
        if (d.x < 0.f || (d.x == 0.f && d.z < 0.f))
        {
            d = -d; // (its front the one further along its model's forward: a weapon's tip)
        }
        float lo = ZA_FLOAT_MAX, hi = -ZA_FLOAT_MAX;
        r = 0.f;
        for (za::SizeT i = 0; i < h->corners.size(); i++)
        {
            const glm::vec3 v = at(i) - m;
            const float     t = glm::dot(v, d);
            lo                = za::min(lo, t);
            hi                = za::max(hi, t);
            r                 = za::max(r, glm::length(v - d * t));
        }
        b   = m + d * lo;
        fr  = m + d * hi;
        out = 0.f;
        for (const glm::vec4& pl : h->planes)
        {
            out = za::max(out, za::max(glm::dot(glm::vec3{pl}, b), glm::dot(glm::vec3{pl}, fr)) - pl.w);
        }
        return hi > lo;
    };
    float      out = 0.f;
    const bool ok  = line(dir, mid, back, front, radius, out);
    // A model laid along one of its own axes (a gun's barrel along its x, an axe's haft) keeps that axis: a stubby
    // gun's two farthest corners lie across its box (a nail pistol's 28 degrees off its barrel). Only when that axis's
    // line would leave the weapon (its ends over a unit further out of the hull than the farthest corners' line's: the
    // Knight's Sword's blade, 20 degrees off its model's x) does it take the farthest corners' way.
    const glm::vec3 ext  = h->hi - h->lo;
    const int       axis = ext.x >= ext.y && ext.x >= ext.z ? 0 : ext.y >= ext.z ? 1 : 2;
    if (ext[axis] >= 0.85f * glm::sqrt(best))
    {
        glm::vec3 d{0.f};
        d[axis] = 1.f;
        glm::vec3 b, fr;
        float     r = 0.f, outAxis = 0.f;
        if (line(d, (h->lo + h->hi) * 0.5f, b, fr, r, outAxis) && outAxis <= out + 1.f)
        {
            back   = b;
            front  = fr;
            radius = r;
            return true;
        }
    }
    if (!ok)
    {
        return false;
    }
    // The farthest corners' way (a blade, a haft with its head, not a gun's barrel along its x): its ends the middles of its
    // triangles' points within a unit of its rearmost and its frontmost along it (its butt, as view::weaponLocalGeometry
    // has it, and its tip), not that line through its corners' middle, which a one-sided head pulls off the haft (test 78:
    // an axe's line 2 units beside its haft, a super axe's 5; a hammer's head top's middle).
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* m  = entityMesh(ent, axes, origin);
    const glm::vec3  d  = glm::normalize(front - back);
    float            lo = ZA_FLOAT_MAX, hi = -ZA_FLOAT_MAX;
    for (const Triangle& t : m->tris)
    {
        for (int i = 0; i < 3; i++)
        {
            lo = za::min(lo, glm::dot(t.p[i], d));
            hi = za::max(hi, glm::dot(t.p[i], d));
        }
    }
    glm::vec3 sb{0.f}, sf{0.f};
    int       nb = 0, nf = 0;
    for (const Triangle& t : m->tris)
    {
        for (int i = 0; i < 3; i++)
        {
            const float s = glm::dot(t.p[i], d);
            if (s <= lo + 1.f)
            {
                sb += t.p[i];
                nb++;
            }
            if (s >= hi - 1.f)
            {
                sf += t.p[i];
                nf++;
            }
        }
    }
    const glm::vec3 b = sb / static_cast<float>(za::max(nb, 1)), f = sf / static_cast<float>(za::max(nf, 1));
    if (glm::dot(f - b, f - b) < 1e-6f)
    {
        return true; // (degenerate: the corners' line)
    }
    const glm::vec3 n = glm::normalize(f - b);
    float           r = 0.f;
    for (za::SizeT i = 0; i < h->corners.size(); i++)
    {
        const glm::vec3 v = at(i) - b;
        r                 = za::max(r, glm::length(v - n * glm::dot(v, n)));
    }
    back   = b;
    front  = f;
    radius = r;
    return true;
}
} // namespace

bool drawnExtent(edict_t* ent, glm::vec3& back, glm::vec3& front, float& radius)
{
    // (its mesh's: worked out once a mesh, computeExtent; QC asks for each held weapon several times a frame)
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* m = entityMesh(ent, axes, origin);
    if (!m)
    {
        return false;
    }
    if (!m->extentDone)
    {
        m->extentOk   = computeExtent(ent, m->extentBack, m->extentFront, m->extentRadius);
        m->extentDone = true;
    }
    if (m->extentOk)
    {
        back   = m->extentBack;
        front  = m->extentFront;
        radius = m->extentRadius;
    }
    return m->extentOk;
}

float surfaceDistance(edict_t* ent, const glm::vec3& point, glm::vec3* nearest)
{
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* m = entityMesh(ent, axes, origin);
    if (!m)
    {
        return -1.f;
    }
    const glm::vec3 p    = glm::transpose(axes) * (point - origin);
    float           best = ZA_FLOAT_MAX;
    glm::vec3       at{0.f};
    meshNearest(*m, p, best, &at);
    if (nearest)
    {
        *nearest = origin + axes * at;
    }
    return best;
}

float fistGap(edict_t* ent, const za::Vector<glm::vec4>& spheres, float within, bool& surface, float stopAt)
{
    surface = true;
    if (spheres.empty())
    {
        return ZA_FLOAT_MAX;
    }
    // Its mesh made once (drawnMesh: not re-posed for each sphere, nor each call: 5 ms a frame by an armed monster's
    // weapon, vrragtriggers_2026-10-24_23-01-03); the fist brought into its space; nothing of the fist within `within`
    // of its mesh's box: not measured; each sphere's search pruned by the gap so far (its box tree); `stopAt`: done as
    // soon as a sphere is that near (a grab asks only whether it is within its allowance).
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* m = entityMesh(ent, axes, origin);
    if (!m)
    {
        surface = false;
        return ZA_FLOAT_MAX;
    }
    const za::Vector<glm::vec4>& local = fistInMesh(spheres, axes, origin);
    glm::vec3                    centre;
    const float                  bound = bounds(local, centre);
    const MeshNode&              root  = m->nodes[0];
    if (boxDistance(centre, root.lo, root.hi) > bound + za::fmax(within, 0.f))
    {
        return ZA_FLOAT_MAX;
    }
    float gap = ZA_FLOAT_MAX;
    for (const glm::vec4& s : local)
    {
        float best = gap < ZA_FLOAT_MAX ? gap + s.w : ZA_FLOAT_MAX;
        meshNearest(*m, glm::vec3{s}, best, nullptr);
        if (best < ZA_FLOAT_MAX)
        {
            gap = za::min(gap, best - s.w);
        }
        if (gap <= stopAt)
        {
            break;
        }
    }
    return gap;
}

void benchFistGap(edict_t* ent, const za::Vector<glm::vec4>& spheres, float allowed, int calls)
{
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!model || spheres.empty())
    {
        Con_Printf("vr_agrunt_grab_bench: no model or no fist\n");
        return;
    }
    calls                      = za::clamp(calls, 1, 100000);
    const glm::mat3       axes = axesFromAngles(ent->v.angles, model->type == mod_brush);
    const glm::vec3       origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    za::Vector<Triangle>& tris = heldScratch.fitTris;
    // 1. Before agclose: each sphere's distance by re-posing the model's triangles (surfaceDistance a sphere).
    double t0     = Sys_DoubleTime();
    float  gapOld = ZA_FLOAT_MAX;
    for (int c = 0; c < calls; c++)
    {
        gapOld = ZA_FLOAT_MAX;
        for (const glm::vec4& s : spheres)
        {
            (void)drawnTriangles(ent, model, tris);
            const glm::vec3 p    = glm::transpose(axes) * (glm::vec3{s} - origin);
            float           best = ZA_FLOAT_MAX;
            for (const Triangle& t : tris)
            {
                best = za::min(best, glm::distance(p, geom::closestOnTriangle(p, t.p[0], t.p[1], t.p[2])));
            }
            gapOld = za::min(gapOld, best - s.w);
        }
    }
    const double old = (Sys_DoubleTime() - t0) / calls;
    // 2. The first fix: posed once a call, every triangle for every sphere.
    t0            = Sys_DoubleTime();
    float gapOnce = ZA_FLOAT_MAX;
    for (int c = 0; c < calls; c++)
    {
        (void)drawnTriangles(ent, model, tris);
        gapOnce = ZA_FLOAT_MAX;
        for (const glm::vec4& s : spheres)
        {
            const glm::vec3 p = glm::transpose(axes) * (glm::vec3{s} - origin);
            for (const Triangle& t : tris)
            {
                gapOnce = za::min(gapOnce, glm::distance(p, geom::closestOnTriangle(p, t.p[0], t.p[1], t.p[2])) - s.w);
            }
        }
    }
    const double once = (Sys_DoubleTime() - t0) / calls;
    // 3. The cached mesh and its box tree, exact; 4. stopping at the grab's allowance.
    bool surface  = true;
    t0            = Sys_DoubleTime();
    float gapTree = 0.f;
    for (int c = 0; c < calls; c++)
    {
        gapTree = fistGap(ent, spheres, 1e9f, surface);
    }
    const double tree = (Sys_DoubleTime() - t0) / calls;
    t0                = Sys_DoubleTime();
    float gapStop     = 0.f;
    for (int c = 0; c < calls; c++)
    {
        gapStop = fistGap(ent, spheres, 1e9f, surface, allowed);
    }
    const double     stop = (Sys_DoubleTime() - t0) / calls;
    const DrawnMesh* m    = drawnMesh(ent, model);
    Con_Printf(
        "vr_agrunt_grab_bench: %s, %d triangles (%d nodes), %d spheres, %d calls: re-posed a sphere %.4f ms (gap %.3f), "
        "posed a call %.4f ms (gap %.3f), cached mesh and tree %.4f ms (gap %.3f), stopping at %.2f %.4f ms (gap %.3f)\n",
        model->name,
        m ? static_cast<int>(m->tris.size()) : 0,
        m ? static_cast<int>(m->nodes.size()) : 0,
        static_cast<int>(spheres.size()),
        calls,
        old * 1000.0,
        gapOld,
        once * 1000.0,
        gapOnce,
        tree * 1000.0,
        gapTree,
        allowed,
        stop * 1000.0,
        gapStop);
}

void fistInWorld(const edict_t* player, int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out)
{
    out.clear();
    const za::Vector<glm::vec4>& spheres = fistOf(player, hand);
    const glm::mat3              axes    = axesFromAngles(&angles[0], true);
    for (const glm::vec4& s : spheres)
    {
        out.pushBack(glm::vec4{pos + axes * glm::vec3{s}, s.w});
    }
}

namespace
{

constexpr float samePoint = 1e-3f; // units: one point of the mesh as two triangles find it (an edge's, a corner's)

// The winding number of `tris` round `p` (`outwards`: their winding's sign): the solid angles they span seen from it
// (Van Oosterom and Strackee) over 4 pi. 1 inside a closed mesh and 0 outside; a part of 1 by an open one.
[[nodiscard]] float windingNumber(const za::Vector<Triangle>& tris, const glm::vec3& p, float outwards)
{
    double sum = 0.0;
    for (const Triangle& t : tris)
    {
        const glm::vec3 a = t.p[0] - p, b = t.p[1] - p, c = t.p[2] - p;
        const float     la = glm::length(a), lb = glm::length(b), lc = glm::length(c);
        const float     det = glm::dot(a, glm::cross(b, c));
        const float     div = la * lb * lc + glm::dot(a, b) * lc + glm::dot(b, c) * la + glm::dot(c, a) * lb;
        sum += static_cast<double>(za::atan2(det, div));
    }
    return static_cast<float>(sum / (2.0 * za::piDouble)) * outwards;
}

// Triangle t's angle at its corner k (that triangle's weight in the corner's pseudo-normal).
[[nodiscard]] float cornerAngle(const Triangle& t, int k)
{
    const glm::vec3 u = t.p[(k + 1) % 3] - t.p[k], v = t.p[(k + 2) % 3] - t.p[k];
    const float     l = glm::length(u) * glm::length(v);
    return l > 0.f ? za::acos(za::clamp(glm::dot(u, v) / l, -1.f, 1.f)) : 0.f;
}

// Triangle t's normal, of length 1, out of the mesh (0: it has no area).
[[nodiscard]] glm::vec3 outwardNormal(const DrawnMesh& m, const Triangle& t)
{
    const glm::vec3 n      = m.outwards * glm::cross(t.p[1] - t.p[0], t.p[2] - t.p[0]);
    const float     length = glm::length(n);
    return length > 0.f ? n / length : glm::vec3{0.f};
}

// Triangle t in the search for a point's nearest surface point `s`: `q` its own nearest point, `d` off, `normal` its
// outwardNormal. (Its answer depends on the order of the triangles by a hair: every search takes them as in the mesh.)
void addTriangle(SurfacePoint& s, const Triangle& t, const glm::vec3& normal, const glm::vec3& q, float d)
{
    if (d > s.distance + samePoint)
    {
        return;
    }
    // Its weight in the pseudo-normal: at a corner its angle there, on an edge or a face the same.
    float weight = za::pi;
    for (int k = 0; k < 3; k++)
    {
        if (glm::distance(q, t.p[k]) <= samePoint)
        {
            weight = cornerAngle(t, k);
            break;
        }
    }
    if (d < s.distance - samePoint || glm::distance(q, s.at) > samePoint)
    {
        if (d < s.distance) // (a nearer point, or another as near: the nearer kept)
        {
            s = SurfacePoint{d, q, normal * weight};
        }
        return;
    }
    s.normal += normal * weight; // (the same point: an edge's or a corner's other triangle)
    if (d < s.distance)
    {
        s.distance = d;
        s.at       = q;
    }
}

// The part of a mesh a fist (local) is measured against: the triangles within twice its bounds and `reach` of its
// middle. Every triangle a sphere near the surface is nearest to is in it, and the nearest to any sphere sunk in.
struct FistRegion
{
    glm::vec3 centre{0.f};
    float     keep{0.f};

    FistRegion(const za::Vector<glm::vec4>& local, float reach)
    {
        const float bound = bounds(local, centre);
        keep              = 2.f * bound + za::fmax(reach, 0.f);
    }

    [[nodiscard]] bool has(const Triangle& t) const
    {
        const glm::vec3 mid  = (t.p[0] + t.p[1] + t.p[2]) / 3.f;
        const float     size = za::fmax(glm::distance(mid, t.p[0]),
                                        za::fmax(glm::distance(mid, t.p[1]), glm::distance(mid, t.p[2])));
        return !(glm::distance(mid, centre) - size > keep);
    }
};

// The nearest point to `p` (local) among `region`'s triangles, by the box tree: what addTriangle makes of all of them,
// bit for bit. (None of them: no distance, no normal.)
[[nodiscard]] SurfacePoint nearestSurface(const DrawnMesh& m, const glm::vec3& p, const FistRegion& region)
{
    const auto distanceTo = [&](const Triangle& t, glm::vec3& q)
    {
        q = geom::closestOnTriangle(p, t.p[0], t.p[1], t.p[2]);
        return glm::distance(p, q);
    };
    float best = ZA_FLOAT_MAX;
    visitNear<MeshOrder::NearestFirst>(m,
                                       p,
                                       best,
                                       [&](const Triangle& t)
    {
        glm::vec3   q;
        const float d = distanceTo(t, q);
        if (d < best && region.has(t))
        {
            best = d;
        }
        return true;
    });
    if (best == ZA_FLOAT_MAX)
    {
        return SurfacePoint{};
    }
    // What addTriangle makes of the triangles depends on their order among those about as near as the nearest: all of them
    // are taken, as they stand in the mesh. That is those up to `most` off, once none is within two samePoints past it: the
    // first of them then starts the search anew, whatever it had, and those past it are too far. (Mostly so at once.)
    for (float most = best + samePoint;;)
    {
        const float  last   = most + 2.f * samePoint;
        const float  within = last + samePoint; // (a little over: a box's distance is rounded too)
        float        found  = most;
        SurfacePoint s;
        visitNear<MeshOrder::AsInMesh>(m,
                                       p,
                                       within,
                                       [&](const Triangle& t)
        {
            glm::vec3   q;
            const float d = distanceTo(t, q);
            if (d <= last && region.has(t))
            {
                found = za::max(found, d);
                addTriangle(s, t, outwardNormal(m, t), q, d);
            }
            return true;
        });
        if (found <= most)
        {
            return s;
        }
        most = found;
    }
}

// Whether `p` (local) is in the box round the mesh: nothing outside it is inside the thing.
[[nodiscard]] bool inMeshBox(const DrawnMesh& m, const glm::vec3& p)
{
    return boxDistance(p, m.nodes[0].lo, m.nodes[0].hi) <= 0.f;
}

// Whether `p` (local, in the mesh's box) is inside the thing: behind the surface's nearest point to it (`nearest`), and
// the mesh winds round it (an open or overlapping part).
[[nodiscard]] bool insideMesh(const DrawnMesh& m, const glm::vec3& p, const SurfacePoint& nearest)
{
    return glm::dot(p - nearest.at, nearest.normal) < 0.f && windingNumber(m.tris, p, m.outwards) > 0.5f;
}

} // namespace

bool fistContact(edict_t* ent, const za::Vector<glm::vec4>& spheres, float reach, FistContact& out)
{
    out     = FistContact{};
    out.gap = ZA_FLOAT_MAX;
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* mesh = spheres.empty() ? nullptr : entityMesh(ent, axes, origin);
    if (!mesh)
    {
        return false;
    }
    const za::Vector<glm::vec4>& local = fistInMesh(spheres, axes, origin);
    const FistRegion             region{local, reach};

    // Each sphere against every triangle near the fist: the nearest point to its middle, and whether that is inside.
    za::Vector<SurfacePoint>& nearest = heldScratch.fistNearest;
    nearest.clear();
    nearest.resize(local.size(), SurfacePoint{});
    for (const Triangle& t : mesh->tris)
    {
        if (!region.has(t))
        {
            continue;
        }
        const glm::vec3 normal = outwardNormal(*mesh, t);
        for (za::SizeT i = 0; i < local.size(); i++)
        {
            const glm::vec3 c{local[i]};
            const glm::vec3 q = geom::closestOnTriangle(c, t.p[0], t.p[1], t.p[2]);
            addTriangle(nearest[i], t, normal, q, glm::distance(c, q));
        }
    }
    for (za::SizeT i = 0; i < local.size(); i++)
    {
        const SurfacePoint& s = nearest[i];
        if (s.distance == ZA_FLOAT_MAX)
        {
            continue;
        }
        const glm::vec3 c{local[i]};
        const bool      inside = inMeshBox(*mesh, c) && insideMesh(*mesh, c, s);
        const float     gap    = inside ? -s.distance - local[i].w : s.distance - local[i].w;
        if (gap < out.gap)
        {
            out.gap    = gap;
            out.sphere = static_cast<int>(i);
            out.from   = glm::vec3{spheres[i]};
            out.at     = origin + axes * s.at;
        }
    }
    return out.sphere >= 0;
}

float touchReach(float allowed)
{
    return za::fmax(allowed, 0.f) + 1.f;
}

bool fistTouches(edict_t* ent, const za::Vector<glm::vec4>& spheres, float allowed)
{
    glm::mat3        axes;
    glm::vec3        origin;
    const DrawnMesh* mesh = spheres.empty() ? nullptr : entityMesh(ent, axes, origin);
    if (!mesh)
    {
        return false;
    }
    const za::Vector<glm::vec4>& local = fistInMesh(spheres, axes, origin);
    // A sphere with some of the surface that near: touching, whichever side its middle is on.
    for (const glm::vec4& s : local)
    {
        const glm::vec3 c{s};
        const float     within  = allowed + s.w + samePoint; // (a little over: a box's distance is rounded too)
        bool            touches = false;
        visitNear<MeshOrder::NearestFirst>(*mesh,
                                           c,
                                           within,
                                           [&](const Triangle& t)
        {
            touches = glm::distance(c, geom::closestOnTriangle(c, t.p[0], t.p[1], t.p[2])) - s.w <= allowed;
            return !touches;
        });
        if (touches)
        {
            return true;
        }
    }
    // Else only one sunk in, its middle inside the thing and that far from the surface.
    const FistRegion region{local, touchReach(allowed)};
    for (const glm::vec4& s : local)
    {
        const glm::vec3 c{s};
        if (!inMeshBox(*mesh, c))
        {
            continue;
        }
        const SurfacePoint nearest = nearestSurface(*mesh, c, region);
        if (-nearest.distance - s.w <= allowed && insideMesh(*mesh, c, nearest))
        {
            return true;
        }
    }
    return false;
}

bool grabTouch(edict_t* ent, edict_t* player, int hand, float slack)
{
    using namespace progs;
    const FieldOffsets& f = fields();
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const int posField = hand == 0 ? f.offhandpos : f.handpos;
    const int rotField = hand == 0 ? f.offhandrot : f.handrot;
    if (posField < 0 || rotField < 0)
    {
        return false;
    }
    const glm::vec3 pos    = fieldVec(player, posField);
    const glm::vec3 angles = fieldVec(player, rotField);
    const float     m2u    = units::metresToUnits();
    const bool      debug  = vr_debug_carry.value || vr_debug_physics_shapes.value;

    const za::Vector<glm::vec4>& fist = fistOf(player, hand); // (his own: B3)
    if (fist.empty())
    {
        // Not known (no jointed hand model): the old test, the hand's point in its box and near its surface.
        constexpr float legacyReach = 0.08f; // metres
        if (!physics::pointInModelBox(ent, pos, 2.f))
        {
            return false;
        }
        glm::vec3   nearest{0.f};
        const float distance = surfaceDistance(ent, pos, &nearest);
        noteCarryProbe(hand, ent, pos, distance, nearest, legacyReach * m2u);
        return distance < 0.f || distance <= legacyReach * m2u;
    }

    za::Vector<glm::vec4>& spheres = heldScratch.grabSpheres;
    fistInWorld(player, hand, pos, angles, spheres);
    const float allowed = vr_carry_grab_bias.value * 0.01f * m2u + slack;
    // Nothing of it near (the fist's bounds farther than it may be from the box the thing is drawn in: not its entity
    // box, which for the brush-model ammo and health boxes is a small cube round their origin, a corner): no
    // triangles to test.
    glm::vec3   centre;
    const float bound = bounds(spheres, centre);
    if (!nearDrawnBox(ent, centre, bound + za::fmax(allowed, 0.f)))
    {
        if (vr_debug_carry.value >= 3.f)
        {
            glm::vec3 lo, hi;
            drawnBox(ent, lo, hi);
            Con_Printf(
                "grab: %s hand, %s: the fist is not near the box it is drawn in (the hand at %.1f %.1f %.1f, "
                "its fist's middle %.1f %.1f %.1f, reach %.1f; the thing at %.1f %.1f %.1f, drawn in %.0f %.0f "
                "%.0f to %.0f %.0f %.0f, turned %.0f %.0f %.0f)\n",
                hand == 0 ? "off" : "main",
                PR_GetString(ent->v.classname),
                pos.x,
                pos.y,
                pos.z,
                centre.x,
                centre.y,
                centre.z,
                bound + za::fmax(allowed, 0.f),
                ent->v.origin[0],
                ent->v.origin[1],
                ent->v.origin[2],
                lo.x,
                lo.y,
                lo.z,
                hi.x,
                hi.y,
                hi.z,
                ent->v.angles[0],
                ent->v.angles[1],
                ent->v.angles[2]);
        }
        return false;
    }
    const bool touches = fistTouches(ent, spheres, allowed);
    if (touches)
    {
        const int slot = progs::clientSlot(player);
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            countFistGrab(slot); // (a remote player's fist on a thing, his own fist's: vr_mp_prefs)
        }
    }
    if (!debug)
    {
        return touches;
    }
    // What is drawn and printed: how far off, and where.
    FistContact c;
    const bool  found = fistContact(ent, spheres, touchReach(allowed), c);
    noteCarryProbe(hand,
                   ent,
                   found ? c.from : centre,
                   found ? c.gap : -1.f,
                   found ? c.at : centre,
                   allowed,
                   &spheres,
                   touches ? c.sphere : -1);
    if (vr_debug_carry.value >= 2.f)
    {
        Con_Printf("grab: %s hand, %s: the fist %s, %.2f cm from its surface (allowed %.2f cm; it is at %.1f %.1f %.1f, %.0f u/s%s%s; entity %d, the hand at %.1f %.1f %.1f, the fist's nearest %.1f %.1f %.1f)\n",
                   hand == 0 ? "off" : "main",
                   PR_GetString(ent->v.classname),
                   touches ? "touches" : "doesn't touch",
                   found ? c.gap / m2u * 100.f : 999.f,
                   allowed / m2u * 100.f,
                   ent->v.origin[0],
                   ent->v.origin[1],
                   ent->v.origin[2],
                   glm::length(geom::vec(ent->v.velocity)),
                   (static_cast<int>(ent->v.flags) & FL_ONGROUND) ? " on the ground" : "",
                   box3d::restsOnHand(NUM_FOR_EDICT(ent), NUM_FOR_EDICT(player), hand) ? ", on this hand"
                   : box3d::restsOnHand(NUM_FOR_EDICT(ent), NUM_FOR_EDICT(player), hand, -2.f)
                       ? ", against this hand"
                       : "",
                   NUM_FOR_EDICT(ent),
                   pos.x,
                   pos.y,
                   pos.z,
                   found ? c.from.x : centre.x,
                   found ? c.from.y : centre.y,
                   found ? c.from.z : centre.z);
    }
    return touches;
}

namespace
{

// seat-shared: a debug readout (one at a time) (vr_debug_carry's probe and its trace file)
CarryProbe carryProbes[2];

} // namespace

void noteCarryProbe(int                          hand,
                    edict_t*                     ent,
                    const glm::vec3&             at,
                    float                        distance,
                    const glm::vec3&             nearest,
                    float                        reach,
                    const za::Vector<glm::vec4>* fist,
                    int                          touching)
{
    if ((!vr_debug_carry.value && !vr_debug_physics_shapes.value) || hand < 0 || hand > 1)
    {
        return;
    }
    CarryProbe& p = carryProbes[hand];
    p.time        = vr_gametime;
    p.at          = at;
    p.nearest     = nearest;
    p.distance    = distance;
    p.reach       = reach;
    p.fist.clear();
    if (fist)
    {
        p.fist = *fist;
    }
    p.touching = touching;
    // The model's turned box (as the touch test's), its corners in the world.
    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    glm::vec3       lo, hi;
    drawnBox(ent, lo, hi);
    const glm::mat3 axes = axesFromAngles(ent->v.angles, model && model->type == mod_brush);
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    for (int i = 0; i < 8; i++)
    {
        p.corners[i] = origin + axes * glm::vec3{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z};
    }
}

const CarryProbe& carryProbe(int h)
{
    return carryProbes[h];
}
glm::vec3 surfaceFit(edict_t* ent, const glm::vec3& hand, const glm::vec3& palm, glm::vec3 forward, glm::vec3 up)
{
    // Never pushed further out than this (round 21, second pass: was half a metre; a thing is taken only where
    // the fist touches it now, so a big thing gripped deep inside its box no longer floats away), nor drawn
    // in further than this (the fingers short of it: a hand reaches a little way round what it grips).
    constexpr float mostPush = 0.15f; // metres
    constexpr float mostPull = 0.08f;

    const int       index = static_cast<int>(ent->v.modelindex);
    const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    if (!vr_held_surface_fit.value || !model || glm::length(palm) < 0.5f)
    {
        return glm::vec3{0.f};
    }

    const glm::vec3 p = glm::normalize(palm);
    if (glm::length(forward) == 0.f || za::fabs(glm::dot(forward, p)) > 0.1f) // not found: any upright pair across the palm
    {
        up      = za::fabs(p.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
        forward = glm::normalize(glm::cross(p, up));
        up      = glm::cross(forward, p);
    }

    // What it looks like: its drawn surface, or else its box.
    za::Vector<Triangle>& triangles = heldScratch.fitTris;
    if (!drawnTriangles(ent, model, triangles))
    {
        glm::vec3 lo{ent->v.mins[0], ent->v.mins[1], ent->v.mins[2]};
        glm::vec3 hi{ent->v.maxs[0], ent->v.maxs[1], ent->v.maxs[2]};
        if (model->type == mod_alias)
        {
            using namespace progs;
            const FieldOffsets& f = fields();
            modelBox(model,
                     fieldVec(ent, f.model_scale),
                     fieldVec(ent, f.model_scale_origin),
                     fieldVec(ent, f.model_offset),
                     lo,
                     hi);
        }
        const auto corner = [&](int i)
        { return glm::vec3{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z}; };
        constexpr int faces[6][4] = {{0, 2, 6, 4}, {1, 5, 7, 3}, {0, 4, 5, 1}, {2, 3, 7, 6}, {0, 1, 3, 2}, {4, 6, 7, 5}};
        for (const auto& q : faces)
        {
            triangles.pushBack({{corner(q[0]), corner(q[1]), corner(q[2])}});
            triangles.pushBack({{corner(q[0]), corner(q[2]), corner(q[3])}});
        }
    }

    // In the hand's frame (forward, towards the palm's side, up) from the grip.
    const bool      brush  = model->type == mod_brush;
    const glm::mat3 toHand = glm::transpose(glm::mat3{forward, p, up});
    const glm::mat3 axes   = toHand * axesFromAngles(ent->v.angles, brush);
    const glm::vec3 from   = toHand * (geom::vec(ent->v.origin) - hand);
    for (Triangle& t : triangles)
    {
        for (glm::vec3& v : t.p)
        {
            v = from + axes * v;
        }
    }

    // Each cell of the fist a probe at its middle, on the fingers' surface there, kept `gap` clear of the object: the
    // object (a Surface along the palm's normal: what of it is nearest the back of the hand over each cell) is moved
    // along the normal until the tightest cell touches, out of the fist or in to it (handfit::slide). Moving it that
    // way changes nothing of what is over which cell.
    const float m2u = units::metresToUnits();
    const float cm  = 0.01f * units::perMetre * 1.25f * weapons::offsetScale(); // the hand's cm (as measured), in units
    const float gap = (vr_held_fit_gap.value + modelGap(model)) * 0.01f * m2u;
    za::Vector<glm::vec4>& cells = heldScratch.fitCells;
    cells.clear();
    for (int row = 0; row < fistRows; row++)
    {
        for (int column = 0; column < fistColumns; column++)
        {
            const float surface = fistSurface[row][column];
            if (surface != none)
            {
                cells.pushBack(glm::vec4{(static_cast<float>(fistForward0 + column) + 0.5f) * cm,
                                         surface * cm,
                                         (static_cast<float>(fistUp0 - row) + 0.5f) * cm,
                                         -gap});
            }
        }
    }
    // Only the triangles over the cells (x, z) count (a Surface's probes move along y alone): the rest dropped, the order
    // kept (a unit's margin: one the barycentric test would turn down anyway), so each probe tests a few, not all.
    glm::vec2 cellLo{1e30f}, cellHi{-1e30f};
    for (const glm::vec4& c : cells)
    {
        cellLo = glm::min(cellLo, glm::vec2{c.x, c.z});
        cellHi = glm::max(cellHi, glm::vec2{c.x, c.z});
    }
    constexpr float cullMargin = 1.f; // units
    za::SizeT       kept       = 0;
    for (za::SizeT i = 0; i < triangles.size(); i++)
    {
        const Triangle& t  = triangles[i];
        const float     x0 = za::min(t.p[0].x, za::min(t.p[1].x, t.p[2].x)),
                        x1 = za::max(t.p[0].x, za::max(t.p[1].x, t.p[2].x));
        const float     z0 = za::min(t.p[0].z, za::min(t.p[1].z, t.p[2].z)),
                        z1 = za::max(t.p[0].z, za::max(t.p[1].z, t.p[2].z));
        if (x1 < cellLo.x - cullMargin || x0 > cellHi.x + cullMargin || z1 < cellLo.y - cullMargin ||
            z0 > cellHi.y + cullMargin)
        {
            continue;
        }
        triangles[kept++] = t;
    }
    triangles.resize(kept);
    const handfit::Group all{0, static_cast<int>(cells.size()), 1};
    const handfit::Slide fit = handfit::slide(handfit::Shape::ofSurface(triangles.data(), static_cast<int>(triangles.size())),
                                              handfit::Probes{cells.data(), &all, 1},
                                              glm::vec3{0.f, -1.f, 0.f},
                                              0.f);
    if (!fit.found)
    {
        return glm::vec3{0.f}; // nothing of it over the fist: beside it
    }

    const float t = CLAMP(-mostPull * m2u, fit.t, mostPush * m2u);
    if (vr_debug_throw.value)
    {
        Con_Printf("carryfit %s: moved %.1f cm along the palm's normal\n", model->name, t * 100.f / m2u);
    }
    return p * t;
}

} // namespace qvr::held

namespace qvr::held
{
// A listen server: where the server has entity `ent` (drawn with `model`) in the local player's hand `h`: its place
// and turn in the server's hand (the move's, moved with the body: vr_server.cpp rebaseHands), both as the server's last
// frame left them. Exact, whatever the hand and the body did since. Taken from where the server has it and this
// frame's controller instead, a hand or a body on the move (the server runs at 72 Hz, the headset faster; the
// player's origin is interpolated) left it that far off the hand for as long as it was held (a force grab caught on
// the move; archive/ROUND21.md, "Held props: no gap after two hands"). False: a remote server (or not there).
[[nodiscard]] bool serverPlaceOf(edict_t* player, edict_t* ed, int h, bool brush, glm::vec3& pos, glm::mat3& rot);

[[nodiscard]] bool serverInHand(int seat, int ent, int h, const qmodel_t* model, glm::vec3& pos, glm::mat3& rot)
{
    edict_t* ed     = progs::edictAt(ent);
    edict_t* player = progs::loopbackPlayer(seat);
    if (!ed || !player)
    {
        return false;
    }
    const int index = static_cast<int>(ed->v.modelindex);
    if (index <= 0 || index >= MAX_MODELS || sv.models[index] != model)
    {
        return false;
    }
    return serverPlaceOf(player, ed, h, model->type == mod_brush, pos, rot);
}

// Server side: where `player`'s hand `h` (0 off, 1 main) holds `ed`: its place and turn in the server's hand (forward,
// left, up), as the server's last frame left them (serverInHand: a listen server's own player; QVR_SVC_HELDPLACE: a
// remote one's, MP B27). False: no hand fields.
[[nodiscard]] bool serverPlaceOf(edict_t* player, edict_t* ed, int h, bool brush, glm::vec3& pos, glm::mat3& rot)
{
    using namespace progs;
    const FieldOffsets& f        = fields();
    const int           posField = h == 0 ? f.offhandpos : f.handpos;
    const int           rotField = h == 0 ? f.offhandrot : f.handrot;
    if (posField < 0 || rotField < 0)
    {
        return false;
    }
    const glm::vec3 angles = fieldVec(player, rotField);
    const glm::mat3 hand   = held::axesFromAngles(&angles[0], true);
    if (f.carry_offset >= 0)
    {
        // Its place in the hand as the server keeps it (QC's .carry_offset: forward, right, up), where it goes from the
        // next frame on even if a wall held it short this one (VR_Carry_Follow), or a catch put it elsewhere.
        const glm::vec3 o = fieldVec(ed, f.carry_offset);
        pos               = {o.x, -o.y, o.z};
    }
    else
    {
        pos = glm::transpose(hand) * (geom::vec(ed->v.origin) - fieldVec(player, posField));
    }
    rot = glm::transpose(hand) * held::axesFromAngles(ed->v.angles, brush);
    return true;
}


void localBodyFrame(int seat, int num, carry2h::Frame& to, const carry2h::Frame* previous)
{
    edict_t* ent    = progs::edictAt(num);
    edict_t* player = progs::loopbackPlayer(seat);
    if (!ent || !player)
    {
        return;
    }
    progs::ServerVm serverVm;
    if (previous)
        carry2h::clear(num, *previous, to);
    const auto& f    = progs::fields();
    const int   prog = EDICT_TO_PROG(ent);
    const bool  held = (f.mainhand_held >= 0 && progs::fieldInt(player, f.mainhand_held) == prog) ||
                       (f.offhand_held >= 0 && progs::fieldInt(player, f.offhand_held) == prog);
    if (held)
    {
        const carry2h::Frame from{geom::vec(ent->v.origin), to.rot};
        carry2h::bodyClear(ent, player, from, to);
    }
}

bool both(int ent, carry2h::Hold& hold)
{
    return progs::edictAt(ent) && carry2h::serverHold(ent, hold);
}
bool physical(int seat, int ent, int h, bool brush, Physical& state)
{
    auto* player = progs::loopbackPlayer(seat);
    auto* ed     = progs::edictAt(ent);
    if (!player || !ed)
        return false;
    const auto& f      = progs::fields();
    const auto& fields = progs::handFields(h);
    if (fields.pos < 0 || fields.rot < 0)
        return false;
    state.origin     = geom::vec(ed->v.origin);
    state.rot        = axesFromAngles(ed->v.angles, brush);
    state.handPos    = progs::fieldVec(player, fields.pos);
    state.handAngles = progs::fieldVec(player, fields.rot);
    state.hasOffset  = f.carry_offset >= 0;
    if (state.hasOffset)
        state.offset = progs::fieldVec(ed, f.carry_offset);
    state.speed  = glm::length(geom::vec(player->v.velocity));
    state.height = player->v.origin[2];
    return true;
}
bool contact(int ent, const za::Vector<glm::vec4>& spheres, float limit, FistContact& out)
{
    progs::ServerVm vm;
    auto*           ed = progs::edictAt(ent);
    return ed && fistContact(ed, spheres, limit, out);
}
bool handle(int ent, glm::vec3& a, glm::vec3& b)
{
    progs::ServerVm vm;
    auto*           ed = progs::edictAt(ent);
    return ed && grip::handleEnds(ed, a, b);
}
template <class Visit>
static void playerSkewers(edict_t* player, int count, Visit visit)
{
    using namespace progs;
    const FieldOffsets& f = fields();
    if (!sv.active || f.vr_skewer_p < 0 || f.vr_skewer_w < 0 || f.vr_skewer_hand < 0 || f.handpos < 0 ||
        f.handrot < 0 || f.offhandpos < 0 || f.offhandrot < 0)
    {
        return;
    }
    if (!player)
    {
        return;
    }
    // (Only with gibs on a blade in a hand: their weight's tally, QC VR_Skewer_Tally, is not 0. No walk otherwise.)
    const bool loaded = (f.vr_skewer_load_main >= 0 && fieldVec(player, f.vr_skewer_load_main).x > 0.f) ||
                        (f.vr_skewer_load_off >= 0 && fieldVec(player, f.vr_skewer_load_off).x > 0.f);
    if (!loaded)
    {
        return;
    }
    const int mine = EDICT_TO_PROG(player);
    glm::mat3 serverHand[2];
    glm::vec3 serverPos[2];
    for (int h = 0; h < 2; h++)
    {
        const glm::vec3 angles = fieldVec(player, h == 0 ? f.offhandrot : f.handrot);
        serverHand[h]          = held::axesFromAngles(&angles[0], true);
        serverPos[h]           = fieldVec(player, h == 0 ? f.offhandpos : f.handpos);
    }
    const int last = za::min(sv.qcvm.num_edicts, count);
    for (int i = svs.maxclients + 1; i < last; i++)
    {
        edict_t* const ed = EDICT_NUM(i);
        if (ed->free || fieldInt(ed, f.vr_skewer_p) != mine || fieldInt(ed, f.vr_skewer_w) != 0)
        {
            continue;
        }
        const int h     = fieldFloatOr(ed, f.vr_skewer_hand, 1.f) == 0.f ? 0 : 1;
        const int index = static_cast<int>(ed->v.modelindex);

        if (index <= 0 || index >= MAX_MODELS || !sv.models[index] || sv.models[index]->type != mod_alias)
            continue;
        SkewerDrawn d;
        d.ent  = i;
        d.hand = h;
        d.pos  = glm::transpose(serverHand[h]) * (geom::vec(ed->v.origin) - serverPos[h]);
        d.rot  = glm::transpose(serverHand[h]) * held::axesFromAngles(ed->v.angles, false);

        if (!visit(d, sv.models[index]))
            break;
    }
}
void visitSkewers(int seat, int entity, int count, SkewerVisit visit)
{
    const progs::ServerVm vm;
    edict_t*              player = progs::loopbackPlayer(seat);
    if (player && entity > 0 && progs::clientSlot(player) == entity - 1)
        playerSkewers(player, count, visit);
}

extern constexpr Queries queries{.inHand       = serverInHand,
                                 .reposition   = grip::serverPlace,
                                 .slack        = grip::handSlack,
                                 .both         = both,
                                 .constrain    = localBodyFrame,
                                 .visitSkewers = visitSkewers,
                                 .physical     = physical,
                                 .contact      = contact,
                                 .handle       = handle,
                                 .carryProbe   = carryProbe,
                                 .takeFrame    = grip::serverTakeFrame,
                                 .overlap      = gripfit::measureOverlap};
} // namespace qvr::held
using qvr::held::axisScale;
using qvr::held::placeScale;
using qvr::held::serverPlaceOf;

// A remote client's datagram, in his snapshot (a record: unchanged, it costs nothing): what his hands hold, and where.
extern "C" void VR_WriteHeldPlaces(sizebuf_t* msg, client_t* client)
{
    const int slot   = static_cast<int>(client - svs.clients);
    edict_t*  player = client->edict;
    if (!sv.active || !player || !netmove::serverSends(slot) || msg->cursize + 64 > msg->maxsize)
    {
        return;
    }
    int       ents[2]{0, 0};
    glm::vec3 pos[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::mat3 rot[2]{glm::mat3{1.f}, glm::mat3{1.f}};
    int       mask = 0;
    for (int h = 0; h < 2; h++)
    {
        const int       ofs   = progs::handFields(h).held;
        const int       v     = ofs >= 0 ? progs::fieldInt(player, ofs) : 0;
        edict_t*        e     = v ? PROG_TO_EDICT(v) : nullptr;
        const int       index = e && !e->free ? static_cast<int>(e->v.modelindex) : 0;
        const qmodel_t* model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
        if (model && serverPlaceOf(player, e, h, model->type == mod_brush, pos[h], rot[h]))
        {
            ents[h] = NUM_FOR_EDICT(e);
            mask |= 1 << h;
        }
    }
    const auto toShort = [](float f)
    { return static_cast<int>(za::clamp(f, -32767.f, 32767.f) + (f < 0.f ? -0.5f : 0.5f)); };
    box3d::RagdollHold grips[2];
    int                extra = 0;
    for (int h = 0; h < 2; ++h)
        if (box3d::ragdollHold(slot + 1, h, grips[h]))
        {
            mask |= 4 << h;
            extra += grips[h].tug ? 27 : 13;
        }
    if (msg->cursize + 64 + extra > msg->maxsize)
        return;
    const int at = msg->cursize;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_HELDPLACE);
    MSG_WriteByte(msg, mask);
    for (int h = 0; h < 2; h++)
    {
        if (!(mask & (1 << h)))
        {
            continue;
        }
        MSG_WriteShort(msg, ents[h]);
        for (int i = 0; i < 3; i++)
        {
            MSG_WriteShort(msg, toShort(pos[h][i] * placeScale));
        }
        for (int c = 0; c < 2; c++)
        {
            for (int i = 0; i < 3; i++)
            {
                MSG_WriteShort(msg, toShort(rot[h][c][i] * axisScale));
            }
        }
    }
    // A transfer or release must reach the owner even when the pose is budgeted out.
    for (int h = 0; h < 2; ++h)
    {
        if (!(mask & (4 << h)))
            continue;
        const auto& g = grips[h];
        MSG_WriteShort(msg, g.num);
        MSG_WriteByte(msg, g.part | (g.kept ? 32 : 0) | (g.tug ? 64 : 0));
        for (int i = 0; i < 3; ++i)
            MSG_WriteShort(msg, toShort(g.at[i] * placeScale));
        MSG_WriteLong(msg, static_cast<int>(netquat::pack(g.turn)));
        if (g.tug)
        {
            MSG_WriteShort(msg, toShort(g.stretch * 1024.f));
            for (int i = 0; i < 3; ++i)
                MSG_WriteLong(msg, static_cast<int>(g.target[i] * 8.f));
        }
    }
    // Same delta record as HELDPLACE. An empty hand's previous load clears on
    // the next HELDPLACE even if the packet dropping the gib was lost.
    {
        const auto& f = progs::fields();
        glm::vec3   loads[2]{};
        int         loaded = 0;
        for (int h = 0; h < 2; ++h)
        {
            const int field = h == 1 ? f.vr_skewer_load_main : f.vr_skewer_load_off;
            if (field < 0)
                continue;
            loads[h] = progs::fieldVec(player, field);
            if (loads[h].x > 0.f)
                loaded |= 1 << h;
        }
        if (loaded)
        {
            MSG_WriteByte(msg, protocol::svc_quakevr);
            MSG_WriteByte(msg, protocol::QVR_SVC_SKEWER_LOAD);
            MSG_WriteByte(msg, loaded);
            for (int h = 0; h < 2; ++h)
                if (loaded & (1 << h))
                    for (int k = 0; k < 3; ++k)
                    {
                        const float value = loads[h][k];
                        MSG_WriteShort(msg, value > 0.f ? toShort(value * held::loadScale) : 0);
                    }
            const int countAt = msg->cursize;
            MSG_WriteByte(msg, 0);
            held::playerSkewers(player,
                                MAX_EDICTS,
                                [&](const held::SkewerDrawn& d, const qmodel_t*)
            {
                if (msg->cursize + 27 > msg->maxsize)
                    return false;
                auto*      ed     = EDICT_NUM(d.ent);
                const int  grip   = static_cast<int>(progs::fieldFloatOr(ed, f.vr_skewer_grip, 0.f));
                const bool pinned = grip >= 1 && grip <= 2 && f.vr_skewer_c >= 0 && f.vr_skewer_gripd >= 0;
                MSG_WriteShort(msg, d.ent);
                MSG_WriteByte(msg, d.hand | (pinned ? grip << 1 : 0));
                for (int i = 0; i < 3; ++i)
                    MSG_WriteShort(msg, toShort(d.pos[i] * placeScale));
                for (int c = 0; c < 2; ++c)
                    for (int i = 0; i < 3; ++i)
                        MSG_WriteShort(msg, toShort(d.rot[c][i] * axisScale));
                if (pinned)
                {
                    const auto point = progs::fieldVec(ed, f.vr_skewer_c) + progs::fieldVec(ed, f.vr_skewer_gripd);
                    const auto local = glm::transpose(held::axesFromAngles(ed->v.angles, false)) *
                                       (point - geom::vec(ed->v.origin));
                    for (int i = 0; i < 3; ++i)
                        MSG_WriteShort(msg, toShort(local[i] * placeScale));
                }
                return ++msg->data[countAt] < held::skewerDrawnMost;
            });
        }
    }
    VR_SnapTake(msg, at, netsnap::heldKey);
    qvr::mapui::write(*client, slot);
    qvr::flail::writeHead(msg, slot);
}
