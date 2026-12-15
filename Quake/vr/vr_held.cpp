// vr_held.cpp -- see vr_held.hpp.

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
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "vr_backend.hpp"
#include "vr_geom_closest.hpp"
#include "vr_held.hpp"
#include "vr_disarmhull.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_carry2h.hpp"
#include "vr_clientprefs.hpp"
#include "vr_client.hpp"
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
#include "vr_fatigue.hpp"
#include "vr_painknock.hpp"
#include "vr_grip.hpp"
#include "vr_handfit.hpp"
#include "vr_hands.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_mdldequant.hpp"
#include "vr_mem.hpp"
#include "vr_profile.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_props.hpp"
#include "vr_netmove_server.hpp"
#include "vr_netsnap.hpp"
#include "vr_protocol.hpp"
#include "vr_seat.hpp"
#include "vr_throw.hpp"
#include "vr_trace.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"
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

namespace
{

// How vr_render.cpp draws a model's vertices, in its axes relative to the entity's origin: the
// networked scale about model_scale_origin, the weapon scaling, then the model's own, the post
// scale and the networked offset on raw vertices (brush models: the offset, then the scale).
struct DrawnTransform
{
    bool                    alias{false};
    weapons::ModelTransform t{};
    glm::vec3               so{0.f}, hs{1.f};
    glm::vec3               netScale{1.f}, scaleOrigin{0.f}, offset{0.f};
    float size{1.f}; // a prop's Size (Held Object Offsets), about its origin: vr_render.cpp's applyPre

    DrawnTransform(const qmodel_t* model, const glm::vec3& scale, const glm::vec3& origin, const glm::vec3& off) :
        alias{model->type == mod_alias},
        netScale{glm::vec3{1.f} + scale},
        scaleOrigin{origin},
        offset{off},
        size{props::drawnSize(model)}
    {
        if (alias)
        {
            const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
            t               = weapons::modelTransform(model);
            so              = geom::vec(hdr->scale_origin);
            hs              = geom::vec(hdr->scale);
        }
    }

    // A vertex as stored: an alias model's raw one (0..255 an axis), a brush model's in its space.
    [[nodiscard]] glm::vec3 stored(const glm::vec3& v) const
    {
        glm::vec3 p;
        if (!alias)
        {
            p = v + offset;
        }
        else if (t.active)
        {
            p = so + hs * ((v + offset) * t.scale);
            p = (t.offset + p) * t.k;
        }
        else
        {
            p = so + hs * (v + offset);
        }
        return size * (scaleOrigin + (p - scaleOrigin) * netScale);
    }

    // A point in the model's own space (its bounds).
    [[nodiscard]] glm::vec3 modelPoint(const glm::vec3& v) const
    {
        return stored(alias ? (v - so) / hs : v);
    }
};

void transformedModelBox(const qmodel_t* model, const DrawnTransform& xf, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::vec3{1e9f};
    hi = glm::vec3{-1e9f};
    for (int i = 0; i < 8; i++)
    {
        const glm::vec3 p = xf.modelPoint(glm::vec3{(i & 1) ? model->maxs[0] : model->mins[0],
                                                    (i & 2) ? model->maxs[1] : model->mins[1],
                                                    (i & 4) ? model->maxs[2] : model->mins[2]});
        lo                = glm::min(lo, p);
        hi                = glm::max(hi, p);
    }
}

// The common unscaled prop transform is shared by hundreds of instances. Keep the last
// exact transform per model, including the resolved settings and model/header bounds.
struct ModelBoxMemo
{
    DrawnTransform transform;
    glm::vec3      modelLo, modelHi, lo, hi;
    ModelBoxMemo(const DrawnTransform& xf, const glm::vec3& a, const glm::vec3& b) :
        transform{xf},
        modelLo{a},
        modelHi{b},
        lo{0.f},
        hi{0.f}
    {
    }
};
struct ModelBoxCache
{
    ankerl::unordered_dense::map<const qmodel_t*, ModelBoxMemo> models;
    auto                                                        members()
    {
        return mem::list(models);
    }
};
// seat-shared: a cache of the shared models
mem::Cache<ModelBoxCache> modelBoxes{"held model boxes", mem::MapChange | mem::GameDirChange | mem::ModelReload};

[[nodiscard]] bool sameTransform(const DrawnTransform& a, const DrawnTransform& b)
{
    return a.alias == b.alias && a.so == b.so && a.hs == b.hs && a.netScale == b.netScale &&
           a.scaleOrigin == b.scaleOrigin && a.offset == b.offset && a.size == b.size && a.t.active == b.t.active &&
           a.t.k == b.t.k && a.t.scale == b.t.scale && a.t.offset == b.t.offset;
}

using Triangle = handfit::Triangle;

// Use the same posed triangles for the server and a remote player's joining
// wrist. Neither side needs the other side's entity or transform state.
template <class Emit>
void visitDrawnTriangles(const qmodel_t* model, const DrawnTransform& xf, int frame, Emit emit)
{
    if (model->type == mod_brush)
    {
        for (int i = 0; i < model->nummodelsurfaces; i++)
        {
            const msurface_t& surf   = model->surfaces[model->firstmodelsurface + i];
            const auto        vertex = [&](int k)
            {
                const int        e = model->surfedges[surf.firstedge + k];
                const mvertex_t& v = model->vertexes[e >= 0 ? model->edges[e].v[0] : model->edges[-e].v[1]];
                return xf.stored(geom::vec(v.position));
            };
            for (int k = 2; k < surf.numedges; k++)
            {
                emit(vertex(0), vertex(k - 1), vertex(k));
            }
        }
        return;
    }

    if (model->type != mod_alias)
    {
        return;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0)
    {
        return;
    }
    const int   pose    = hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose;
    const auto* base    = reinterpret_cast<const byte*>(hdr);
    const auto* mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto* indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    const auto vertex = [&](int i) { return xf.stored(mdldequant::poseVertex(hdr, pose, mesh[indexes[i]].vertindex)); };
    for (int i = 0; i + 2 < hdr->numindexes; i += 3)
    {
        emit(vertex(i), vertex(i + 1), vertex(i + 2));
    }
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
    disarmhull::Hull     hull; // its triangles' convex hull (drawnHull: made the first time asked)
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

void triBox(const Triangle& t, glm::vec3& lo, glm::vec3& hi)
{
    lo = glm::min(t.p[0], glm::min(t.p[1], t.p[2]));
    hi = glm::max(t.p[0], glm::max(t.p[1], t.p[2]));
}

// The box tree over tris[first, first + count) (reordered), its root at nodes' end.
void buildMeshNodes(DrawnMesh& m, int first, int count)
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
    // Split at the middle of the widest axis of the triangles' middles (all on one side: halves by count).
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
    if (left == 0 || left == count)
    {
        left = count / 2;
    }
    buildMeshNodes(m, first, left);
    m.nodes[static_cast<za::SizeT>(at)].right = static_cast<int>(m.nodes.size());
    buildMeshNodes(m, first + left, count - left);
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
    int                  pose = 0;
    if (model->type == mod_alias)
    {
        const auto* hdr   = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
        const int   frame = static_cast<int>(ent->v.frame);
        pose = hdr->numframes > 0 ? hdr->frames[frame >= 0 && frame < hdr->numframes ? frame : 0].firstpose : 0;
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
    mix(&pose, sizeof(pose));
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
    m.ok         = drawnTriangles(ent, model, m.tris);
    if (m.ok)
    {
        m.nodes.reserve(m.tris.size() / 2 + 1);
        buildMeshNodes(m, 0, static_cast<int>(m.tris.size()));
    }
    return m.ok ? &m : nullptr;
}

[[nodiscard]] float boxDistance(const glm::vec3& p, const glm::vec3& lo, const glm::vec3& hi)
{
    return glm::length(p - glm::clamp(p, lo, hi));
}

// The nearest of `m`'s triangles to `p` (local), if nearer than `best` (updated, with `at`); the box tree pruned by
// `best + slack` (a sphere's radius: a box farther than best + radius can't hold a nearer surface for it).
void meshNearest(const DrawnMesh& m, const glm::vec3& p, float& best, glm::vec3* at)
{
    int stack[64];
    int n      = 0;
    stack[n++] = 0;
    while (n > 0)
    {
        const MeshNode& node = m.nodes[static_cast<za::SizeT>(stack[--n])];
        if (boxDistance(p, node.lo, node.hi) >= best)
        {
            continue;
        }
        if (node.count > 0)
        {
            for (int i = node.first; i < node.first + node.count; i++)
            {
                const Triangle& t = m.tris[static_cast<za::SizeT>(i)];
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
            }
            continue;
        }
        const int self = static_cast<int>(&node - m.nodes.data());
        const int a    = self + 1;
        const int b    = node.right;
        // (the nearer child last: popped first)
        const MeshNode& na     = m.nodes[static_cast<za::SizeT>(a)];
        const MeshNode& nb     = m.nodes[static_cast<za::SizeT>(b)];
        const bool      aFirst = boxDistance(p, na.lo, na.hi) <= boxDistance(p, nb.lo, nb.hi);
        if (n + 2 <= 64)
        {
            stack[n++] = aFirst ? b : a;
            stack[n++] = aFirst ? a : b;
        }
    }
}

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
    za::Vector<glm::vec3> centreVertices; // drawnCentre
    za::Vector<glm::vec4> gapLocal;       // fistGap: the fist in the thing's space
    za::Vector<glm::vec4> fistLocal;      // the fist's spheres in the thing's axes
    za::Vector<float>     nearest;        // each sphere's nearest distance
    za::Vector<glm::vec3> nearestAt;      // and point
    za::Vector<glm::vec3> nearestNormal;  // and that point's pseudo-normal (fistContact)
    za::Vector<char>      inside;         // and whether its middle is inside
    za::Vector<glm::vec4> grabSpheres;    // grabTouch: the fist's spheres in the world
    za::Vector<Triangle>  fitTris;        // surfaceFit
    za::Vector<glm::vec4> fitCells;       // surfaceFit: the fist's cells (the hand's frame)
    auto                  members()
    {
        return qvr::mem::list(centreVertices, gapLocal, fistLocal, nearest, nearestAt, nearestNormal, inside, grabSpheres, fitTris, fitCells);
    }
};
// seat-shared: scratch, used within one call
mem::Scratch<HeldScratch> heldScratch{"held"};

} // namespace

namespace qvr::held
{

glm::mat3 axesFromAngles(const float* angles, bool brush)
{
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): angles is a vec3 (3 floats)
    vec3_t a{brush ? angles[0] : -angles[0], angles[1], angles[2]}, f, r, u;
    AngleVectors(a, f, r, u);
    return glm::mat3{geom::vec(f), -geom::vec(r), geom::vec(u)};
}

void anglesFromAxes(const glm::mat3& m, float* out, bool brush)
{
    const glm::vec3 a = hands::anglesFromVectors(glm::normalize(m[0]), glm::normalize(m[2]));
    out[0]            = brush ? a.x : -a.x;
    out[1]            = a.y;
    out[2]            = a.z;
}

void modelBox(const qmodel_t*  model,
              const glm::vec3& scale,
              const glm::vec3& scaleOrigin,
              const glm::vec3& offset,
              glm::vec3&       lo,
              glm::vec3&       hi)
{
    lo = glm::vec3{0.f};
    hi = glm::vec3{0.f};
    if (!model || (model->type != mod_alias && model->type != mod_brush))
    {
        return;
    }

    const DrawnTransform xf{model, scale, scaleOrigin, offset};
    const glm::vec3      modelLo{model->mins[0], model->mins[1], model->mins[2]};
    const glm::vec3      modelHi{model->maxs[0], model->maxs[1], model->maxs[2]};
    const auto [it, inserted] = modelBoxes.models.try_emplace(model, xf, modelLo, modelHi);
    ModelBoxMemo& memo        = it->second;
    if (!inserted && memo.modelLo == modelLo && memo.modelHi == modelHi && sameTransform(memo.transform, xf))
    {
        lo = memo.lo;
        hi = memo.hi;
        if (vr_prop_query_verify.value)
        {
            glm::vec3 expectedLo, expectedHi;
            transformedModelBox(model, xf, expectedLo, expectedHi);
            if (lo != expectedLo || hi != expectedHi)
            {
                Sys_Error("model box cache changed %s", model->name);
            }
        }
        return;
    }
    transformedModelBox(model, xf, lo, hi);
    memo.transform = xf;
    memo.modelLo   = modelLo;
    memo.modelHi   = modelHi;
    memo.lo        = lo;
    memo.hi        = hi;
}

glm::vec3 drawnPoint(const qmodel_t*  model,
                     const glm::vec3& scale,
                     const glm::vec3& scaleOrigin,
                     const glm::vec3& offset,
                     const glm::vec3& point)
{
    if (!model || (model->type != mod_alias && model->type != mod_brush))
    {
        return point;
    }
    return DrawnTransform{model, scale, scaleOrigin, offset}.modelPoint(point);
}

float roundPortEase(const hands::State& s, int roundHand)
{
    const int       num = roundHand == 0 || roundHand == 1 ? heldEntity(roundHand) : 0;
    const qmodel_t* m   = num > 0 && num < cl_max_edicts ? cl_entities[num].model : nullptr;
    glm::vec3       ref{0.f};
    if (!m || !modelmeta::isRound(m) || !s.loadPortValid[1 - roundHand] || !view::heldRoundRef(roundHand, ref))
    {
        return 1.f;
    }
    const float within = za::max(vr_reload_collide_leniency.value, 0.f) * 0.01f * units::metresToUnits();
    if (within <= 0.f)
    {
        return 1.f; // (Collision Leniency 0: kept apart even at the port, as asked: reload_test.sh)
    }
    const float near = within * 1.6f + 2.f;
    return geom::smoothstep(near, near * 2.f + 2.f, glm::distance(ref, s.loadPort[1 - roundHand]));
}

bool drawnBox(int num, glm::vec3& lo, glm::vec3& hi)
{
    const entity_t& e = cl_entities[num];
    if (!e.model || (e.model->type != mod_alias && e.model->type != mod_brush))
    {
        return false;
    }
    const client::EntityVr* net = client::entityVr(num);
    const glm::vec3         zero{0.f};
    modelBox(e.model, net ? net->scale : zero, net ? net->scaleOrigin : zero, net ? net->offset : zero, lo, hi);
    lo *= ENTSCALE_DECODE(e.scale); // and Ironwail's scale
    hi *= ENTSCALE_DECODE(e.scale);
    return true;
}

glm::vec3 drawnCentre(int num)
{
    const entity_t& e = cl_entities[num];
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    glm::vec3       lo, hi;
    if (!drawnBox(num, lo, hi))
    {
        return origin;
    }
    const bool brush = e.model->type == mod_brush;
    return origin + axesFromAngles(e.angles, brush) * ((lo + hi) * 0.5f);
}

bool modelVertices(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const DrawnTransform xf{model, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    const int            pose = hdr->frames[0].firstpose;
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        glm::vec3 p = xf.stored(mdldequant::poseVertex(hdr, pose, i));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    return true;
}

bool modelTriangles(const qmodel_t* model, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!model || model->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(model)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || !hdr->indexes || !hdr->meshdesc ||
        hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const DrawnTransform xf{model, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}};
    const auto*          base    = reinterpret_cast<const byte*>(hdr);
    const int            pose    = hdr->frames[0].firstpose;
    const auto*          mesh    = reinterpret_cast<const aliasmesh_t*>(base + hdr->meshdesc);
    const auto*          indexes = reinterpret_cast<const unsigned short*>(base + hdr->indexes);
    mdldequant::prepare(model); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numindexes));
    for (int i = 0; i < hdr->numindexes; i++)
    {
        glm::vec3 p = xf.stored(mdldequant::poseVertex(hdr, pose, mesh[indexes[i]].vertindex));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    out.resize(out.size() - out.size() % 3);
    return out.size() >= 3;
}

namespace
{

// A seated magazine's vertices (its first pose, in its model space: the gun's) through the gun's drawn transform `xf`.
bool magazinePoints(const DrawnTransform& xf, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!mag || mag->type != mod_alias)
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(mag)));
    if (hdr->poseverttype != aliashdr_t::PV_QUAKE1 || !hdr->vertexes || hdr->numframes <= 0 || hdr->numverts <= 0)
    {
        return false;
    }
    const int       pose = hdr->frames[0].firstpose;
    const glm::vec3 so{hdr->scale_origin[0], hdr->scale_origin[1], hdr->scale_origin[2]};
    const glm::vec3 hs{hdr->scale[0], hdr->scale[1], hdr->scale[2]};
    mdldequant::prepare(mag); // the vertices as drawn (dequantised), not the stored bytes
    out.reserve(static_cast<za::SizeT>(hdr->numverts));
    for (int i = 0; i < hdr->numverts; i++)
    {
        glm::vec3 p = xf.modelPoint(so + hs * mdldequant::poseVertex(hdr, pose, i));
        if (mirrored)
        {
            p.y = -p.y;
        }
        out.pushBack(p);
    }
    return true;
}

} // namespace

bool magazineVertices(const qmodel_t* gun, const qmodel_t* mag, bool mirrored, za::Vector<glm::vec3>& out)
{
    out.clear();
    if (!gun || gun->type != mod_alias)
    {
        return false;
    }
    return magazinePoints(DrawnTransform{gun, glm::vec3{0.f}, glm::vec3{0.f}, glm::vec3{0.f}}, mag, mirrored, out);
}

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

bool drawnVertices(edict_t* ent, za::Vector<glm::vec3>& out)
{
    out.clear();
    const int        index = static_cast<int>(ent->v.modelindex);
    const qmodel_t*  model = index > 0 && index < MAX_MODELS ? sv.models[index] : nullptr;
    const DrawnMesh* mesh  = model ? drawnMesh(ent, model) : nullptr; // (made once)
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

struct Held
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    double          since{0.0};
    bool            placed{false};
    glm::vec3       pos{0.f}; // in the hand's frame
    glm::mat3       rot{1.f};
    bool            drawn{false}; // drawn in the hand last frame, at:
    glm::vec3       lastPos{0.f};
    glm::mat3       lastRot{1.f};
    unsigned        generation{0}; // props::settingsGeneration() its place is for
    // Held in both hands until now (leaveBoth): drawn eased from where both had it (fromPos, fromRot: world) onto its
    // place in this hand, as the hand eases off its grip onto the controller (handEaseTime, fromTime). Or just taken
    // (holdFrame): from where it was drawn in the world onto its grip's place (vr_carry_grab_ease: a Fixed or In the
    // Palm grip turned it there at once, his note 2026-11-05).
    double    fromSince{-1.0};
    double    fromTime{0.0};
    bool      fromStarted{false};
    glm::vec3 fromPos{0.f};
    glm::quat fromRot{1.f, 0.f, 0.f, 0.f};
    glm::vec3 fromOffset{0.f};
    glm::quat fromTurn{1.f, 0.f, 0.f, 0.f};
    // Flatscreen play (followDrawnHands): the hand it was placed on this frame (the game's, shaken: holdFrame) and
    // where the frame's placing left it (after the meet and the wall), what the view moves onto the hand as drawn.
    glm::vec3 baseHandPos{0.f};
    glm::mat3 baseHandAxes{1.f};
    glm::vec3 basePos{0.f};
    glm::mat3 baseRot{1.f};
    bool      baseSet{false};
};

struct Easing
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    double          since{0.0};
    bool            started{false};
    glm::vec3       lastPos{0.f};
    glm::mat3       lastRot{1.f};
    glm::vec3       offset{0.f};
    glm::quat       turn{1.f, 0.f, 0.f, 0.f};
};

// Held in both hands (vr_carry2h.hpp): the hold kept when the second hand took it, and this frame's solve.
struct Both
{
    int             ent{0};
    const qmodel_t* model{nullptr};
    carry2h::Hold   hold;
    carry2h::Frame  object;     // drawn this frame
    carry2h::Frame  hands[2];   // the controllers this frame
    carry2h::Frame  contact[2]; // each drawn wrist relative to the prop, computed once at pickup
    carry2h::Frame  drawn[2];   // each hand drawn on its grip this frame
    double          joinedAt{}; // start of the visual correction, independent of the physics grips
};

// Let go of by one hand, or both: a hand drawn off its controller (on its grip) eases back onto it.
constexpr double handEaseTime = 0.15;
struct HandEase
{
    double    since{-1.0};
    glm::vec3 offset{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
};

// When a hand let go of what it held in both (tracking clock), for the other's two-handed throw.
struct BothRelease
{
    int    ent{0};
    double at{-1.0};
};

// Props held one in each hand meet (archive/ROUND21.md, "Held props meet"): their drawn boxes are kept apart, each hand
// and what it holds drawn moved back along the way they meet by half how deep they would be, at most
// vr_held_collide_max (the looks only: the server has them in the hands, the throw is the hands'). Eased in and out, a
// buzz as they meet. So do a prop in one hand and the weapon in the other (the weapon's drawn box; its hand drawn moved
// back by the view: modelcollide::beginView, drawnPush), and a prop and the walls (wallFrame; archive/ROUND21.md, "Held
// props against weapons, monsters and walls").
struct Meet
{
    glm::vec3 offset[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's, drawn now (units)
    double    last{-1.0};                                // cl.time of the last frame
    bool      touching{false};
    bool      weapon{false};                           // a prop against the other hand's weapon (not two props)
    bool      magazine{false};                         // against its seated magazine (deeper in it than in the gun)
    glm::vec3 wall[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // each hand's prop held out of the walls, drawn now (units)
    bool      wallTouching[2]{false, false};
    glm::vec3 viewPush[2]{glm::vec3{0.f}, glm::vec3{0.f}}; // and out of the monsters (the view's: viewPush)
};

// A held weapon's box: its model's first pose (as its body in Box3D: held::modelVertices), by model and mirrored (the
// off hand's), in its entity's axes; each hand's last.
struct WeaponBox
{
    const qmodel_t* model{nullptr};
    bool            mirrored{false};
    za::String      name;
    bool            valid{false};
    glm::vec3       lo{0.f}, hi{0.f};
};

// A remote server's places of what the local player's hands hold, in its hands (QVR_SVC_HELDPLACE, MP B27: a snapshot
// record, as its last frame left them). Taken from where it had the thing and this frame's controller instead (the
// hand's place the server used was the network's delay older), a round taken up on the move was drawn up to 3 units
// off where the server had it, the whole time it was held: a magazine drawn at the well missed it (mp_disarm).
struct NetPlace
{
    int       ent{0}; // 0: none
    glm::vec3 pos{0.f};
    glm::mat3 rot{1.f};
};

// Gibs, heads and limbs on a blade in the local player's hand (QC vr_skewer.qc; his note 2026-11-08 17:0x, item 5): the
// server places each on the blade from its hand every frame, and drawn where its last message left it one lagged the
// drawn hand and blade (drawn from this frame's controllers, the body's stick turn and move since carried) by that turn
// and move. Drawn as a held prop is: its place in the server's hand (as the server's last frame left both: exact) put
// on the hand drawn this frame, shaken and knocked as it is. With vr_carry_local, as the held props. A gib on a thrown
// or dropped blade, or another player's, is drawn where the server has it.
struct SkewerDrawn
{
    int       ent{0};
    int       hand{0};
    glm::vec3 pos{0.f}; // its origin in the server's hand's frame
    glm::mat3 rot{1.f}; // its axes there
};

constexpr int skewerDrawnMost = 16;

// A seat's held things: what each hand holds, the eases, the hold in both hands, the meets, the skewered gibs (phase
// 4b)
struct HeldSeat
{
    // The fists in their hands' frames (setFist).
    za::Vector<glm::vec4> fists[2];
    // Frames in a row the local player has been placed in the world (signed on, its entity linked). The hands are
    // computed before the entities are relinked (the move is sent first), so on the player's first frame they are
    // still round the world's origin: nothing is taken from them (a place in the hand, a two-handed hold) until the
    // second. (A loaded game's box was held 20 metres off the hand, drawn out of sight, until let go.)
    int        playerFrames = 0;
    Held       holding[2]; // [0] off hand, [1] main hand (as hands::State)
    Easing     easing[2];
    Both       both;
    grip::Prop remoteSurface; // reuse the triangle buffer across remote two-hand grabs
    // For the throw (bothHandsThrow): what each hand holds (the carry stats, drawn in the hand or not), and the
    // object's centre from the middle of the hands (metres, world axes), the last frame held in both.
    int         carried[2]{0, 0};
    glm::vec3   bothCentre{0.f};
    HandEase    handEase[2];
    BothRelease bothRelease[2];
    Meet        meet;
    WeaponBox   weaponBoxes[2];
    double      wallLast[2]{0.0, 0.0}; // cl.time of each hand's last wallFrame

    // The hands this frame's held things were drawn from (vr_carry_check: the hands move on before the next frame's check).
    hands::State drawnFrom;
    NetPlace     netPlaces[2];
    SkewerDrawn  skewerDrawn[skewerDrawnMost];
    int          skewerDrawnCount = 0;
    // (vr_embed_probe_skewj: last frame's, to see how much a gib's place in the hand moves frame to frame: a jitter)
    SkewerDrawn skewerDrawnBefore[skewerDrawnMost];
    int         skewerDrawnBeforeCount = 0;
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::Held)
[[nodiscard]] HeldSeat& hs()
{
    return seat::part<HeldSeat>(seat::current(), seat::Part::Held);
}

const za::Vector<glm::vec4> noFist; // (fist: a hand that is neither)
// The server's: each client slot's fists as his client sent them (setPlayerFist), and the grabs they judged.
// seat-shared: the server's, each player slot's
za::Vector<glm::vec4> playerFists[MAX_SCOREBOARD][2];
// seat-shared: the server's, each player slot's
int playerFistGrabCount[MAX_SCOREBOARD]{};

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
    const glm::mat3        toLocal = glm::transpose(axes);
    za::Vector<glm::vec4>& local   = heldScratch.gapLocal;
    local.clear();
    for (const glm::vec4& s : spheres)
    {
        local.pushBack(glm::vec4{toLocal * (glm::vec3{s} - origin), s.w});
    }
    glm::vec3       centre;
    const float     bound = bounds(local, centre);
    const MeshNode& root  = m->nodes[0];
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

void setFist(int hand, const za::Vector<glm::vec4>& spheres)
{
    if (hand >= 0 && hand < 2)
    {
        hs().fists[hand] = spheres;
        if (const int own = clientprefs::ownSlot(); own >= 0)
        {
            setPlayerFist(own, hand, spheres); // (hosting: into its own player's slot, as a remote player's message does)
        }
    }
}

const za::Vector<glm::vec4>& fist(int hand)
{
    return hand == 0 || hand == 1 ? hs().fists[hand] : noFist;
}

const za::Vector<glm::vec4>& fistOf(const edict_t* player, int hand)
{
    if ((hand != 0 && hand != 1) || !player)
    {
        return noFist;
    }
    // (every player's from his slot, this game's own too: clientprefs::ownSlot)
    const int slot = static_cast<int>(((const byte*)player - (const byte*)sv.qcvm.edicts) / sv.qcvm.edict_size) - 1;
    return slot >= 0 && slot < svs.maxclients && slot < MAX_SCOREBOARD ? playerFists[slot][hand] : noFist;
}

void setPlayerFist(int slot, int hand, const za::Vector<glm::vec4>& spheres)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD && (hand == 0 || hand == 1))
    {
        playerFists[slot][hand] = spheres;
        if (spheres.empty() && hand == 0)
        {
            playerFistGrabCount[slot] = 0; // (a new player in the slot)
        }
    }
}

int playerFistGrabs(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? playerFistGrabCount[slot] : 0;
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

void fistInWorld(int hand, const glm::vec3& pos, const glm::vec3& angles, za::Vector<glm::vec4>& out)
{
    out.clear();
    if (hand < 0 || hand > 1)
    {
        return;
    }
    const glm::mat3 axes = axesFromAngles(&angles[0], true);
    for (const glm::vec4& s : hs().fists[hand])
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
    const za::Vector<Triangle>& triangles = mesh->tris; // (made once: drawnMesh)

    // The fist in the thing's axes, and a sphere round all of it.
    za::Vector<glm::vec4>& local = heldScratch.fistLocal;
    local.clear();
    for (const glm::vec4& s : spheres)
    {
        local.pushBack(glm::vec4{glm::transpose(axes) * (glm::vec3{s} - origin), s.w});
    }
    glm::vec3   centre;
    const float bound = bounds(local, centre);

    // Each sphere against the triangles near the fist (within twice its bounds and the reach: every triangle a sphere
    // near the surface is nearest to, and the nearest to any sphere sunk in). A sphere's middle is inside when it is
    // behind its nearest point's pseudo-normal (Baerentzen and Aanaes: the normals of every triangle meeting there, a
    // corner's weighted by their angles at it) and the mesh winds round it (windingNumber: an open or overlapping
    // part). Before (fistcontact), the first nearest triangle's own normal decided: at an edge or a corner every
    // triangle meeting there is as near, and one of a thin part's (a blade, a barrel) faces away from a point off its
    // edge, so a fist 20 cm off a gun read as sunk 30 cm in (corpsegun8; vr_fistcontact_test).
    za::Vector<float>&     nearest       = heldScratch.nearest;
    za::Vector<glm::vec3>& nearestAt     = heldScratch.nearestAt;
    za::Vector<glm::vec3>& nearestNormal = heldScratch.nearestNormal;
    za::Vector<char>&      inside        = heldScratch.inside;
    nearest.clear();
    nearest.resize(local.size(), ZA_FLOAT_MAX);
    nearestAt.clear();
    nearestAt.resize(local.size(), glm::vec3{0.f});
    nearestNormal.clear();
    nearestNormal.resize(local.size(), glm::vec3{0.f});
    inside.clear();
    inside.resize(local.size(), 0);
    // Which way the triangles are wound (a brush model's faces one way, an alias model's the other): the sign of the
    // volume they enclose.
    float volume = 0.f;
    for (const Triangle& t : triangles)
    {
        volume += glm::dot(t.p[0], glm::cross(t.p[1], t.p[2]));
    }
    const float outwards = volume < 0.f ? -1.f : 1.f;
    const float keep     = 2.f * bound + za::fmax(reach, 0.f);
    bool        any      = false;
    for (const Triangle& t : triangles)
    {
        const glm::vec3 mid  = (t.p[0] + t.p[1] + t.p[2]) / 3.f;
        const float     size = za::fmax(glm::distance(mid, t.p[0]),
                                        za::fmax(glm::distance(mid, t.p[1]), glm::distance(mid, t.p[2])));
        if (glm::distance(mid, centre) - size > keep)
        {
            continue;
        }
        any                = true;
        glm::vec3   n      = outwards * glm::cross(t.p[1] - t.p[0], t.p[2] - t.p[0]);
        const float length = glm::length(n);
        n                  = length > 0.f ? n / length : glm::vec3{0.f};
        for (za::SizeT i = 0; i < local.size(); i++)
        {
            const glm::vec3 c{local[i]};
            const glm::vec3 q = geom::closestOnTriangle(c, t.p[0], t.p[1], t.p[2]);
            const float     d = glm::distance(c, q);
            if (d > nearest[i] + samePoint)
            {
                continue;
            }
            // Its weight in the point's pseudo-normal: at a corner its angle there, on an edge or a face the same.
            float weight = za::pi;
            for (int k = 0; k < 3; k++)
            {
                if (glm::distance(q, t.p[k]) <= samePoint)
                {
                    weight = cornerAngle(t, k);
                    break;
                }
            }
            if (d < nearest[i] - samePoint || glm::distance(q, nearestAt[i]) > samePoint)
            {
                if (d < nearest[i]) // (a nearer point, or another as near: the nearer kept)
                {
                    nearest[i]       = d;
                    nearestAt[i]     = q;
                    nearestNormal[i] = n * weight;
                }
                continue;
            }
            nearestNormal[i] += n * weight; // (the same point: an edge's or a corner's other triangle)
            if (d < nearest[i])
            {
                nearest[i]   = d;
                nearestAt[i] = q;
            }
        }
    }
    if (!any)
    {
        return false;
    }
    for (za::SizeT i = 0; i < local.size(); i++)
    {
        if (nearest[i] == ZA_FLOAT_MAX)
        {
            continue;
        }
        const glm::vec3 c{local[i]};
        inside[i] = glm::dot(c - nearestAt[i], nearestNormal[i]) < 0.f && windingNumber(triangles, c, outwards) > 0.5f;
        const float gap = inside[i] ? -nearest[i] - local[i].w : nearest[i] - local[i].w;
        if (gap < out.gap)
        {
            out.gap    = gap;
            out.sphere = static_cast<int>(i);
            out.from   = glm::vec3{spheres[i]};
            out.at     = origin + axes * nearestAt[i];
        }
    }
    return out.sphere >= 0;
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
    FistContact c;
    const bool  found   = fistContact(ent, spheres, za::fmax(allowed, 0.f) + 1.f, c);
    const bool  touches = found && c.gap <= allowed;
    if (touches && &fist != &hs().fists[hand])
    {
        const int slot = static_cast<int>(((const byte*)player - (const byte*)sv.qcvm.edicts) / sv.qcvm.edict_size) - 1;
        if (slot >= 0 && slot < MAX_SCOREBOARD)
        {
            playerFistGrabCount[slot]++; // (a remote player's fist on a thing, his own fist's: vr_mp_prefs)
        }
    }
    if (debug)
    {
        noteCarryProbe(hand,
                       ent,
                       found ? c.from : centre,
                       found ? c.gap : -1.f,
                       found ? c.at : centre,
                       allowed,
                       &spheres,
                       touches ? c.sphere : -1);
    }
    if (vr_debug_carry.value >= 2.f)
    {
        Con_Printf("grab: %s hand, %s: the fist %s, %.2f cm from its surface (allowed %.2f cm; it is at %.1f %.1f %.1f, %.0f u/s%s%s)\n",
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
                       : "");
    }
    return touches;
}

namespace
{

// vr_debug_carry: per hand, the last probe (the server's), shown for a moment.
struct CarryProbe
{
    double                time{-1.0};
    glm::vec3             corners[8]{};
    glm::vec3             at{0.f}, nearest{0.f};
    float                 distance{0.f}, reach{0.f};
    za::Vector<glm::vec4> fist;         // the fist tested (world), if it was
    int                   touching{-1}; // its sphere that touches
};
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

void drawCarryProbes()
{
    if (!vr_debug_carry.value && !vr_debug_physics_shapes.value)
    {
        return;
    }
    for (const CarryProbe& p : carryProbes)
    {
        if (p.time < 0.0 || vr_gametime - p.time > 0.1)
        {
            continue;
        }
        // The fist tested: in reach if its nearest sphere is (its gap may be negative: sunk in); the old point test by
        // its distance.
        const bool      within = !p.fist.empty() ? p.touching >= 0
                                                 : p.reach <= 0.f || (p.distance >= 0.f && p.distance <= p.reach);
        const glm::vec4 colour = within ? glm::vec4{0.2f, 1.f, 0.3f, 1.f} : glm::vec4{1.f, 0.25f, 0.2f, 1.f};
        constexpr int   edges[12][2] =
            {{0, 1}, {2, 3}, {4, 5}, {6, 7}, {0, 2}, {1, 3}, {4, 6}, {5, 7}, {0, 4}, {1, 5}, {2, 6}, {3, 7}};
        for (const auto& e : edges)
        {
            lines::line(p.corners[e[0]], p.corners[e[1]], 0.2f, colour, colour);
        }
        if (!p.fist.empty())
        {
            // The fist's spheres (faint; the touching one bright), the nearest of them to the surface's nearest point.
            for (za::SizeT i = 0; i < p.fist.size(); i++)
            {
                const bool touching = static_cast<int>(i) == p.touching;
                lines::point(glm::vec3{p.fist[i]},
                             2.f * p.fist[i].w,
                             touching ? glm::vec4{0.2f, 1.f, 0.3f, 0.6f} : glm::vec4{0.8f, 0.8f, 0.8f, 0.25f});
            }
            lines::line(p.at, p.nearest, 0.2f, colour, colour);
            lines::point(p.nearest, 0.8f, colour);
            continue;
        }
        if (p.distance >= 0.f)
        {
            lines::line(p.at, p.nearest, 0.2f, colour, colour);
            lines::point(p.nearest, 0.8f, colour);
        }
        lines::point(p.at, 2.f * za::fmax(p.reach, 0.5f), glm::vec4{colour.r, colour.g, colour.b, 0.2f});
    }
}

glm::vec3 surfaceFit(edict_t* ent, const glm::vec3& hand, const glm::vec3& palm)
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

    // The hand's axes: the player's whose hand grips (its forward and up; the palm faces its side).
    const glm::vec3 p = glm::normalize(palm);
    glm::vec3       forward{0.f}, up{0.f};
    {
        using namespace progs;
        const FieldOffsets& f = fields();
        for (int i = 1; i <= svs.maxclients && glm::length(forward) == 0.f; i++)
        {
            edict_t* player = EDICT_NUM(i);
            for (const auto& [pos, rot] : {za::Pair{f.handpos, f.handrot}, za::Pair{f.offhandpos, f.offhandrot}})
            {
                if (pos >= 0 && rot >= 0 && fieldVec(player, pos) == hand)
                {
                    const glm::vec3 angles = fieldVec(player, rot);
                    const glm::mat3 axes   = axesFromAngles(&angles[0], true);
                    forward                = axes[0];
                    up                     = axes[2];
                    break;
                }
            }
        }
    }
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

namespace
{

// The held things' types and the seat's part (qvr::held's, where the fists also are: phase 4b).
using qvr::held::Both;
using qvr::held::BothRelease;
using qvr::held::Easing;
using qvr::held::HandEase;
using qvr::held::handEaseTime;
using qvr::held::Held;
using qvr::held::hs;
using qvr::held::Meet;
using qvr::held::NetPlace;
using qvr::held::SkewerDrawn;
using qvr::held::skewerDrawnMost;
using qvr::held::WeaponBox;

// For this long after its place in the hand is first taken, it is still taken from where the server has it (a
// caught object's jump to the hand may come a packet late); then it is kept. Timed from the first place taken, not
// from when the server said it: a loaded game's carry stats come in the signon, before the client's clock jumps
// to the saved time, and the window would be over at its first frame.
constexpr double placeTime = 0.1;

constexpr int handsInWorld = 2;

// Fraction of the old pose still visible. A clock rewind or a zero duration
// completes the transition immediately, just like the single-hand pickup.
[[nodiscard]] float carryEaseRemaining(double elapsed, double duration)
{
    if (elapsed < 0.0 || elapsed >= duration)
        return 0.f;
    const float w = 1.f - static_cast<float>(elapsed / duration);
    return w * w * (3.f - 2.f * w);
}

// Let go, it eases back to where the server has it over this long.
constexpr double easeTime = 0.2;


// The most a drawn hand turns off its controller to stay on its grip (a hand's own twist the other doesn't share).
constexpr float mostHandTurn = glm::radians(40.f);


constexpr double meetEaseTime = 0.04; // s: the offsets follow the push this fast (and back when apart)

struct Box
{
    glm::vec3 centre;
    glm::mat3 axes; // columns: its unit axes
    glm::vec3 half;
};

// How deep two boxes overlap along the axis they are least deep on (separating axes: each's 3 faces and the 9 edge
// pairs), with that axis from `a` to `b` in `normal`; 0 apart.
[[nodiscard]] float overlap(const Box& a, const Box& b, glm::vec3& normal)
{
    const glm::vec3 d     = b.centre - a.centre;
    float           least = ZA_FLOAT_MAX;
    const auto      test  = [&](glm::vec3 axis)
    {
        const float len = glm::length(axis);
        if (len < 1e-4f)
        {
            return true; // (parallel edges: the faces' axes decide)
        }
        axis /= len;
        float ra = 0.f, rb = 0.f;
        for (int i = 0; i < 3; i++)
        {
            ra += a.half[i] * za::fabs(glm::dot(a.axes[i], axis));
            rb += b.half[i] * za::fabs(glm::dot(b.axes[i], axis));
        }
        const float along = glm::dot(d, axis);
        const float depth = ra + rb - za::fabs(along);
        if (depth <= 0.f)
        {
            return false;
        }
        if (depth < least)
        {
            least  = depth;
            normal = along < 0.f ? -axis : axis;
        }
        return true;
    };
    for (int i = 0; i < 3; i++)
    {
        if (!test(a.axes[i]) || !test(b.axes[i]))
        {
            return 0.f;
        }
    }
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (!test(glm::cross(a.axes[i], b.axes[j])))
            {
                return 0.f;
            }
        }
    }
    return least == ZA_FLOAT_MAX ? 0.f : least;
}

[[nodiscard]] bool valid(int ent, const qmodel_t* model)
{
    return ent > 0 && ent < cl.num_entities && cl_entities[ent].model && (!model || cl_entities[ent].model == model) &&
           cl_entities[ent].model->type != mod_sprite;
}

// A listen server: where the server has entity `ent` (drawn with `model`) in the local player's hand `h`: its place
// and turn in the server's hand (the move's, moved with the body: vr_server.cpp rebaseHands), both as the server's last
// frame left them. Exact, whatever the hand and the body did since. Taken from where the server has it and this
// frame's controller instead, a hand or a body on the move (the server runs at 72 Hz, the headset faster; the
// player's origin is interpolated) left it that far off the hand for as long as it was held (a force grab caught on
// the move; archive/ROUND21.md, "Held props: no gap after two hands"). False: a remote server (or not there).
[[nodiscard]] bool serverPlaceOf(edict_t* player, edict_t* ed, int h, bool brush, glm::vec3& pos, glm::mat3& rot);

[[nodiscard]] bool serverInHand(int ent, int h, const qmodel_t* model, glm::vec3& pos, glm::mat3& rot)
{
    edict_t* ed     = progs::edictAt(ent);
    edict_t* player = progs::edictAt(cl.viewentity);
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


[[nodiscard]] bool netPlace(int ent, int h, glm::vec3& pos, glm::mat3& rot)
{
    const NetPlace& p = hs().netPlaces[h];
    if (!ent || p.ent != ent || cls.state != ca_connected || sv.active)
    {
        return false;
    }
    pos = p.pos;
    rot = p.rot;
    return true;
}

void reset()
{
    for (int h = 0; h < 2; h++)
    {
        hs().holding[h]     = Held{};
        hs().easing[h]      = Easing{};
        hs().handEase[h]    = HandEase{};
        hs().bothRelease[h] = BothRelease{};
        hs().netPlaces[h]   = NetPlace{};
    }
    hs().both = Both{};
    hs().meet = Meet{};
}

// The weapon drawn in hand `h` as a box in the world: where it is in the hand as drawn last frame (view::drawnWeapon),
// placed from this frame's hand `s`. False: none (the fist, or not drawn lately).
[[nodiscard]] bool weaponBox(const hands::State& s, int h, Box& out)
{
    const view::DrawnWeapon& d = view::drawnWeapon(h);
    if (!d.model || d.when < 0.0 || vr_gametime - d.when > 0.5 || !s.valid)
    {
        return false;
    }
    WeaponBox& wb = hs().weaponBoxes[h];
    if (wb.model != d.model || wb.mirrored != d.mirrored || wb.name != d.model->name)
    {
        wb.model    = d.model;
        wb.mirrored = d.mirrored;
        wb.name     = d.model->name;
        za::Vector<glm::vec3> vertices;
        wb.valid = held::modelVertices(d.model, d.mirrored, vertices) && !vertices.empty();
        wb.lo    = glm::vec3{1e9f};
        wb.hi    = glm::vec3{-1e9f};
        for (const glm::vec3& v : vertices)
        {
            wb.lo = glm::min(wb.lo, v);
            wb.hi = glm::max(wb.hi, v);
        }
    }
    if (!wb.valid)
    {
        return false;
    }
    glm::mat4 hand{held::axesFromAngles(&s.rot[h][0], true)};
    hand[3]              = glm::vec4{s.pos[h], 1.f};
    const glm::mat4 m    = hand * d.inHand;
    const glm::vec3 half = (wb.hi - wb.lo) * 0.5f;
    out.centre           = glm::vec3{m * glm::vec4{(wb.lo + wb.hi) * 0.5f, 1.f}};
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 axis{m[i]};
        const float     len = glm::length(axis);
        out.axes[i]         = len > 1e-6f ? axis / len : glm::vec3{0.f};
        out.half[i]         = half[i] * len;
    }
    return true;
}

// The seated magazine of the weapon drawn in hand `h` (vr_reload_mag_collide: solid with the gun), its box in the world
// as weaponBox places the gun's: as drawn last frame in the hand (view::DrawnWeapon::magBox), placed from this frame's
// hand `s`. False: none.
[[nodiscard]] bool magazineBox(const hands::State& s, int h, Box& out)
{
    const view::DrawnWeapon& d = view::drawnWeapon(h);
    if (!d.mag || !d.model || d.when < 0.0 || vr_gametime - d.when > 0.5 || !s.valid || !vr_reload_mag_collide.value)
    {
        return false;
    }
    const glm::mat3 rot = held::axesFromAngles(&s.rot[h][0], true);
    out.centre          = s.pos[h] + rot * d.magBox[0];
    for (int i = 0; i < 3; i++)
    {
        const glm::vec3 axis = rot * d.magBox[i + 1];
        const float     len  = glm::length(axis);
        out.axes[i]          = len > 1e-6f ? axis / len : glm::vec3{0.f};
        out.half[i]          = len;
    }
    return true;
}

// The drawn box of the prop `hd` holds, where the hand has it now.
[[nodiscard]] bool propBox(const Held& hd, Box& out)
{
    glm::vec3 lo, hi;
    if (!held::drawnBox(hd.ent, lo, hi))
    {
        return false;
    }
    out = Box{hd.lastPos + hd.lastRot * ((lo + hi) * 0.5f), hd.lastRot, (hi - lo) * 0.5f};
    return true;
}

[[nodiscard]] carry2h::Frame controller(const hands::State& s, int h)
{
    return {s.pos[h], carry2h::fromAngles(&s.rot[h][0], true)};
}

// Drawn props use the same torso sweep as QC; local hand following must not draw a crate through the body. Only
// while your hand holds it (mainhand_held/offhand_held): a dropped crate easing back to its body is drawn where it is.
void localBodyFrame(int num, carry2h::Frame& to)
{
    edict_t* ent    = progs::edictAt(num);
    edict_t* player = progs::edictAt(cl.viewentity);
    if (!ent || !player)
    {
        return;
    }
    progs::ServerVm serverVm;
    const auto&     f    = progs::fields();
    const int       prog = EDICT_TO_PROG(ent);
    const bool      held = (f.mainhand_held >= 0 && progs::fieldInt(player, f.mainhand_held) == prog) ||
                           (f.offhand_held >= 0 && progs::fieldInt(player, f.offhand_held) == prog);
    if (held)
    {
        const carry2h::Frame from{geom::vec(ent->v.origin), to.rot};
        carry2h::bodyClear(ent, player, from, to);
    }
}

// `bodyChecked`: the pose was put through localBodyFrame already this frame (holdFrame, bothFrame): not swept again.
void heldPlace(entity_t& e, const glm::vec3& desired, const glm::mat3& rot, bool bodyChecked = false)
{
    carry2h::Frame to{desired, glm::quat_cast(rot)};
    if (!bodyChecked)
    {
        localBodyFrame(static_cast<int>(&e - cl_entities), to);
    }
    const glm::vec3 pos = to.pos;
    e.origin[0]         = pos.x;
    e.origin[1]         = pos.y;
    e.origin[2]         = pos.z;
    held::anglesFromAxes(rot, e.angles, e.model->type == mod_brush);
}

void holdFrame(int h, const hands::State& s, int bothEnt)
{
    Held&     hd   = hs().holding[h];
    const int want = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
    if (want != hd.ent)
    {
        // (Let go of by both hands at once: eased once.)
        if (hd.ent && hd.drawn && hs().easing[0].ent != hd.ent && hs().easing[1].ent != hd.ent)
        {
            hs().easing[h] = Easing{hd.ent, hd.model, cl.time, false, hd.lastPos, hd.lastRot};
        }
        hd     = Held{};
        hd.ent = want;
    }

    hd.drawn = false;
    if (!hd.ent || !s.valid || hs().playerFrames < handsInWorld || !valid(hd.ent, hd.placed ? hd.model : nullptr))
    {
        return;
    }

    if (hd.ent == bothEnt)
    {
        return; // held in both hands: bothFrame places it
    }

    entity_t&       e     = cl_entities[hd.ent];
    const bool      brush = e.model->type == mod_brush;
    const glm::mat3 hand  = held::axesFromAngles(&s.rot[h][0], true);
    if (!hd.placed)
    {
        hd.since = cl.time;
        // Just taken (not from the other hand: leaveBoth set its own): drawn from where it was in the world onto its
        // place in the hand over vr_carry_grab_ease s (its grip may turn and move it there: Fixed, In the Palm).
        if (hd.fromSince < 0.0 && vr_carry_grab_ease.value > 0.f && e.model)
        {
            hd.fromSince   = cl.time;
            hd.fromTime    = vr_carry_grab_ease.value;
            hd.fromStarted = false;
            // (the server put it in the hand at once: its last message before that has where it was)
            hd.fromPos = glm::vec3{e.msg_origins[1][0], e.msg_origins[1][1], e.msg_origins[1][2]};
            hd.fromRot = glm::quat_cast(held::axesFromAngles(e.msg_angles[1], brush));
        }
    }
    if (!hd.placed || cl.time - hd.since < placeTime)
    {
        if (!serverInHand(hd.ent, h, e.model, hd.pos, hd.rot) && !netPlace(hd.ent, h, hd.pos, hd.rot))
        {
            // A remote server without its place yet: from where it has it, and this frame's controller.
            const glm::vec3 o{e.msg_origins[0][0], e.msg_origins[0][1], e.msg_origins[0][2]};
            hd.pos = glm::transpose(hand) * (o - s.pos[h]);
            hd.rot = glm::transpose(hand) * held::axesFromAngles(e.msg_angles[0], brush);
        }
        hd.model      = e.model;
        hd.placed     = true;
        hd.generation = props::settingsGeneration();
    }
    else if (netPlace(hd.ent, h, hd.pos, hd.rot))
    {
        hd.generation = props::settingsGeneration(); // (a remote server's place as it sends it: its changes too)
    }
    else if (hd.generation != props::settingsGeneration())
    {
        // Its Held Object Offsets changed while it is held (a slider, its Grip mode): placed again at once, where the
        // server places it (a listen server: vr_grip.hpp); a remote server's place is taken again (for placeTime).
        hd.generation = props::settingsGeneration();
        grip::Place p;
        if (grip::serverPlace(hd.ent, p))
        {
            hd.pos = p.pos;
            hd.rot = p.rot;
            if (developer.value || vr_debug_carry.value)
            {
                Con_Printf("held: %d placed again in the %s hand at %.2f %.2f %.2f (generation %u, frame %d)\n",
                           hd.ent,
                           h == 1 ? "main" : "off",
                           hd.pos.x,
                           hd.pos.y,
                           hd.pos.z,
                           hd.generation,
                           host_framecount);
            }
        }
        else
        {
            hd.since = cl.time;
        }
    }

    // Drawn in the drawn hand: tired arms shake it (looks only: vr_fatigue.cpp) and hits knock it (vr_painknock.cpp),
    // as the hand drawn round it.
    glm::vec3 shakePos, shakeAngles, painPos, painAngles;
    fatigue::shake(h, shakePos, shakeAngles);
    painknock::offset(h, painPos, painAngles);
    shakePos += painPos;
    shakeAngles += painAngles;
    const glm::vec3 shakenRot = s.rot[h] + shakeAngles;
    const glm::mat3 drawnAxes = held::axesFromAngles(&shakenRot[0], true);
    hd.baseHandPos            = s.pos[h] + shakePos;
    hd.baseHandAxes           = drawnAxes;
    hd.lastPos                = s.pos[h] + shakePos + drawnAxes * hd.pos;
    hd.lastRot                = drawnAxes * hd.rot;
    if (hd.fromSince >= 0.0)
    {
        // Just let go of by the other hand: from where both had it onto its place in this one (leaveBoth).
        const double t = cl.time - hd.fromSince;
        if (!hd.fromStarted)
        {
            hd.fromStarted = true;
            hd.fromOffset  = hd.fromPos - hd.lastPos;
            hd.fromTurn    = glm::normalize(hd.fromRot * glm::inverse(glm::quat_cast(hd.lastRot)));
            if (hd.fromTurn.w < 0.f)
            {
                hd.fromTurn = -hd.fromTurn; // (the short way round)
            }
            if (developer.value || vr_debug_carry.value)
            {
                Con_Printf("held: %d eased into the %s hand over %.2f s from %.1f units and %.1f degrees off its place\n",
                           hd.ent,
                           h == 1 ? "main" : "off",
                           hd.fromTime,
                           glm::length(hd.fromOffset),
                           glm::degrees(2.f * za::acos(za::min(hd.fromTurn.w, 1.f))));
            }
        }
        if (t < 0.0 || t >= hd.fromTime || glm::length(hd.fromOffset) > 64.f)
        {
            hd.fromSince = -1.0;
        }
        else
        {
            const float w = carryEaseRemaining(t, hd.fromTime);
            hd.lastPos += hd.fromOffset * w;
            hd.lastRot = glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, hd.fromTurn, w)) * hd.lastRot;
        }
    }
    carry2h::Frame bodyPose{hd.lastPos, glm::quat_cast(hd.lastRot)};
    localBodyFrame(hd.ent, bodyPose);
    hd.lastPos = bodyPose.pos;
    heldPlace(e, hd.lastPos, hd.lastRot, true);
    hd.drawn = true;
}


// vr_embed_probe_skewj: the most the gib's place in the server's hand moved since the frame before (it rides the blade
// rigidly, so 0 but for a slide along it: anything else is the server placing it from a hand other than the one it reports).
void skewerJitterProbe(const SkewerDrawn& d)
{
    if (!vr_embed_probe.string[0])
    {
        return;
    }
    for (int k = 0; k < hs().skewerDrawnBeforeCount; k++)
    {
        const SkewerDrawn& b = hs().skewerDrawnBefore[k];
        if (b.ent == d.ent && b.hand == d.hand)
        {
            const float moved = glm::distance(b.pos, d.pos) / units::metresToUnits() * 100.f;
            Cvar_SetValueQuick(&vr_embed_probe_skewj, za::fmax(vr_embed_probe_skewj.value, moved));
            return;
        }
    }
}

void skewerFrame(const hands::State& s)
{
    hs().skewerDrawnBeforeCount = hs().skewerDrawnCount;
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        hs().skewerDrawnBefore[k] = hs().skewerDrawn[k];
    }
    hs().skewerDrawnCount = 0;
    using namespace progs;
    const FieldOffsets& f = fields();
    if (!sv.active || !s.valid || hs().playerFrames < handsInWorld || f.vr_skewer_p < 0 || f.vr_skewer_w < 0 ||
        f.vr_skewer_hand < 0 || f.handpos < 0 || f.handrot < 0 || f.offhandpos < 0 || f.offhandrot < 0)
    {
        return;
    }
    const ServerVm vm;
    edict_t* const player = localPlayer();
    if (!player || NUM_FOR_EDICT(player) != cl.viewentity)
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
    glm::mat3 drawnAxes[2];
    glm::vec3 drawnPos[2];
    for (int h = 0; h < 2; h++)
    {
        const glm::vec3 angles = fieldVec(player, h == 0 ? f.offhandrot : f.handrot);
        serverHand[h]          = held::axesFromAngles(&angles[0], true);
        serverPos[h]           = fieldVec(player, h == 0 ? f.offhandpos : f.handpos);
        // (shaken and knocked as the held props and the weapon are: holdFrame)
        glm::vec3 shakePos, shakeAngles, painPos, painAngles;
        fatigue::shake(h, shakePos, shakeAngles);
        painknock::offset(h, painPos, painAngles);
        const glm::vec3 shakenRot = s.rot[h] + shakeAngles + painAngles;
        drawnAxes[h]              = held::axesFromAngles(&shakenRot[0], true);
        drawnPos[h]               = s.pos[h] + shakePos + painPos;
    }
    const int last = za::min(sv.qcvm.num_edicts, cl.num_entities);
    for (int i = svs.maxclients + 1; i < last && hs().skewerDrawnCount < skewerDrawnMost; i++)
    {
        edict_t* const ed = EDICT_NUM(i);
        if (ed->free || fieldInt(ed, f.vr_skewer_p) != mine || fieldInt(ed, f.vr_skewer_w) != 0)
        {
            continue;
        }
        const int h     = fieldFloatOr(ed, f.vr_skewer_hand, 1.f) == 0.f ? 0 : 1;
        const int index = static_cast<int>(ed->v.modelindex);
        entity_t& e     = cl_entities[i];
        if (index <= 0 || index >= MAX_MODELS || !sv.models[index] || e.model != sv.models[index] ||
            e.model->type != mod_alias)
        {
            continue;
        }
        SkewerDrawn& d = hs().skewerDrawn[hs().skewerDrawnCount++];
        d.ent          = i;
        d.hand         = h;
        d.pos          = glm::transpose(serverHand[h]) * (geom::vec(ed->v.origin) - serverPos[h]);
        d.rot          = glm::transpose(serverHand[h]) * held::axesFromAngles(ed->v.angles, false);
        skewerJitterProbe(d);
        if (vr_carry_local.value)
        {
            heldPlace(e, drawnPos[h] + drawnAxes[h] * d.pos, drawnAxes[h] * d.rot, true);
        }
    }
}

// After both hands' holdFrame: props held one in each hand kept apart, or a prop and the other hand's weapon (Meet).
void meetFrame(const hands::State& s)
{
    const double dt = hs().meet.last < 0.0 ? 0.0 : za::clamp(cl.time - hs().meet.last, 0.0, 0.1);
    hs().meet.last  = cl.time;
    glm::vec3 want[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    float     depth = 0.f;
    Held&     a     = hs().holding[0];
    Held&     b     = hs().holding[1];
    // A prop held in one hand (not in both), against the other hand's prop or its weapon.
    const bool propA = a.drawn && a.ent != hs().both.ent;
    const bool propB = b.drawn && b.ent != hs().both.ent;
    Box        boxA{}, boxB{};
    bool       haveA = false, haveB = false;
    // The weapon's seated magazine (vr_reload_mag_collide), solid with it: the prop kept off whichever it is deeper in.
    Box  magA{}, magB{};
    bool haveMagA = false, haveMagB = false;
    hs().meet.weapon   = !propA || !propB;
    hs().meet.magazine = false;
    if (vr_held_collide.value && (propA || propB) && a.ent != b.ent)
    {
        haveA    = propA ? propBox(a, boxA) : !a.ent && weaponBox(s, 0, boxA);
        haveB    = propB ? propBox(b, boxB) : !b.ent && weaponBox(s, 1, boxB);
        haveMagA = haveA && !propA && magazineBox(s, 0, magA);
        haveMagB = haveB && !propB && magazineBox(s, 1, magB);
    }
    if (haveA && haveB)
    {
        // Where the hands have them: each drawn moved back along the way they are least deep by half of it, at most
        // vr_held_collide_max (deeper, they overlap by the rest).
        glm::vec3 n{0.f};
        depth = overlap(boxA, boxB, n);
        // A round from the ammo pouch (a shell, a magazine: QC vr_reload.qc) against the other hand's gun: it may go
        // vr_reload_collide_leniency cm into the gun's box before the two are kept apart, so that it reaches the port
        // under the receiver or the well (the box is the whole gun's, down to its grip).
        const auto isRound = [](const Held& hd)
        {
            const qmodel_t* m = hd.drawn && hd.ent > 0 ? cl_entities[hd.ent].model : nullptr;
            return m && modelmeta::isRound(m);
        };
        if (hs().meet.weapon && (isRound(a) || isRound(b)))
        {
            depth = za::max(0.f, depth - za::max(vr_reload_collide_leniency.value, 0.f) * units::metresToUnits() / 100.f);
            // And none at all as the round comes to the port (MP B27): pushed apart there, the round was drawn off its
            // place in the hand (where the server has it, and tests it) while the gun's drawn port (the one the server
            // tests it against: the move's) moved away, 0.6-1.3 units each: a magazine drawn at the well did not seat,
            // and one placed by its drawn port missed (mp_disarm).
            depth *= held::roundPortEase(s, isRound(a) ? 0 : 1);
        }
        // Its seated magazine's own box (none of the leniency: its well is taken), where it is deeper.
        if (haveMagA || haveMagB)
        {
            glm::vec3   magN{0.f};
            const float magDepth = haveMagA ? overlap(magA, boxB, magN) : overlap(boxA, magB, magN);
            hs().meet.magazine   = magDepth > depth;
            if (hs().meet.magazine)
            {
                depth = magDepth;
                n     = magN;
            }
        }
        if (depth > 0.f)
        {
            const float most = za::max(vr_held_collide_max.value, 0.f) * units::metresToUnits() / 100.f;
            const float each = za::min(depth * 0.5f, most);
            want[0]          = -n * each;
            want[1]          = n * each;
        }
    }

    // A buzz in both hands as they meet.
    const bool touching = depth > 0.f;
    if (touching && !hs().meet.touching)
    {
        haptics::meet();
    }
    if (touching != hs().meet.touching && vr_debug_carry.value)
    {
        Con_Printf("held: %d and %d %s%s (boxes' half sizes %.1f %.1f %.1f and %.1f %.1f %.1f units; the hands %.1f units apart)\n",
                   a.ent,
                   b.ent,
                   touching ? "meet" : "apart",
                   hs().meet.weapon ? " (a weapon)" : "",
                   boxA.half.x,
                   boxA.half.y,
                   boxA.half.z,
                   boxB.half.x,
                   boxB.half.y,
                   boxB.half.z,
                   glm::distance(s.pos[0], s.pos[1]));
    }
    hs().meet.touching = touching;

    const float w = dt > 0.0 ? static_cast<float>(za::min(1.0, dt / meetEaseTime)) : 1.f;
    for (int h = 0; h < 2; h++)
    {
        Held& hd = hs().holding[h];
        hs().meet.offset[h] += (want[h] - hs().meet.offset[h]) * w;
        if (glm::length(hs().meet.offset[h]) < 0.01f)
        {
            hs().meet.offset[h] = glm::vec3{0.f};
            continue;
        }
        if (!hd.drawn)
        {
            continue; // a weapon: its hand drawn moved by the view (drawnPush)
        }
        hd.lastPos += hs().meet.offset[h];
        heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot);
    }
    if (vr_debug_carry.value && touching)
    {
        Con_Printf("held: %d and %d%s meet %.1f cm deep (%.1f cm apart); drawn moved apart by %.1f and %.1f cm\n",
                   a.ent,
                   b.ent,
                   hs().meet.magazine ? " (a weapon's magazine)"
                   : hs().meet.weapon ? " (a weapon)"
                                      : "",
                   depth / units::metresToUnits() * 100.f,
                   glm::distance(boxA.centre, boxB.centre) / units::metresToUnits() * 100.f,
                   glm::length(hs().meet.offset[0]) / units::metresToUnits() * 100.f,
                   glm::length(hs().meet.offset[1]) / units::metresToUnits() * 100.f);
    }
}

// A prop held in one hand against the walls (and the level's brush entities: doors, lifts), after meetFrame: drawn held
// out of them, the hand with it, as far as vr_held_collide_wall_max (deeper, it goes in by the rest; the server drops
// it when the hand is 32 units past where it stops: VR_Carry_Follow). The test: lines from the hand (out of the walls:
// handpose) to its drawn box's corners and faces' middles; each that meets a wall, a plane there the point must be
// moved back out of; the push the least move out of them all (Gauss-Seidel), tested again from there (three rounds at
// most). Looks only, as meetFrame. Out at once; back in over meetEaseTime; a buzz in the hand as it touches.
void wallFrame(const hands::State& s)
{
    const float     m2u    = units::metresToUnits();
    const float     most   = za::max(vr_held_collide_wall_max.value, 0.f) * m2u / 100.f;
    constexpr float margin = 0.25f; // units off the wall
    for (int h = 0; h < 2; h++)
    {
        Held&     hd = hs().holding[h];
        glm::vec3 want{0.f};
        float     deepest    = 0.f;
        int       deepestEnt = 0; // the client entity met deepest (0: the world)
        Box       box{};
        if (vr_held_collide_walls.value && most > 0.f && hd.drawn && hd.ent != hs().both.ent && s.valid && propBox(hd, box))
        {
            glm::vec3 points[14];
            int       n = 0;
            for (int i = 0; i < 8; i++)
            {
                const glm::vec3 c{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
                points[n++] = box.centre + box.axes * (c * box.half);
            }
            for (int i = 0; i < 3; i++)
            {
                points[n++] = box.centre + box.axes[i] * box.half[i];
                points[n++] = box.centre - box.axes[i] * box.half[i];
            }
            const glm::vec3 grip = s.pos[h] + hs().meet.offset[h];
            struct Plane
            {
                glm::vec3 n;
                float     c;
            };
            Plane     planes[3 * 14];
            int       count = 0;
            glm::vec3 p{0.f};
            for (int round = 0; round < 3; round++)
            {
                bool found = false;
                for (const glm::vec3& point : points)
                {
                    const glm::vec3 end    = point + p;
                    int             hitEnt = 0;
                    const trace_t tr = worldtrace::world(grip + p, end, true, true, hs().holding[0].ent, hs().holding[1].ent, &hitEnt);
                    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
                    {
                        continue;
                    }
                    const glm::vec3 wallN = worldtrace::normal(tr);
                    const float     depth = glm::dot(worldtrace::endPos(tr) - end, wallN); // behind the wall
                    if (depth + margin <= 0.f || count >= 3 * 14)
                    {
                        continue;
                    }
                    if (depth >= deepest)
                    {
                        deepestEnt = hitEnt;
                    }
                    deepest         = za::max(deepest, depth);
                    planes[count++] = Plane{wallN, depth + margin + glm::dot(p, wallN)};
                    found           = true;
                }
                if (!found)
                {
                    break;
                }
                for (int sweep = 0; sweep < 16; sweep++)
                {
                    float worst = 0.f;
                    for (int i = 0; i < count; i++)
                    {
                        const float short_ = planes[i].c - glm::dot(p, planes[i].n);
                        if (short_ > 0.f)
                        {
                            p += planes[i].n * short_;
                            worst = za::max(worst, short_);
                        }
                    }
                    if (worst < 0.01f)
                    {
                        break;
                    }
                }
                if (glm::length(p) > 2.f * most)
                {
                    break;
                }
            }
            want = glm::length(p) > most ? p * (most / glm::length(p)) : p;
        }

        // Out at once, back over meetEaseTime.
        glm::vec3& wall = hs().meet.wall[h];
        if (glm::dot(want - wall, want) > 0.f)
        {
            wall = want;
        }
        else
        {
            const float w = static_cast<float>(za::min(1.0, za::max(cl.time - hs().wallLast[h], 0.0) / meetEaseTime));
            wall += (want - wall) * w;
        }
        hs().wallLast[h] = cl.time;
        if (glm::length(wall) < 0.01f || !hd.drawn)
        {
            wall = glm::vec3{0.f};
        }

        const bool touching = want != glm::vec3{0.f};
        if (touching && !hs().meet.wallTouching[h])
        {
            // (sysweap, B Dual 5: the canonical buzz, whose mixed-seat guard keeps a desk seat's wall touch off the
            // headset's controllers; it checks vr_disablehaptics itself)
            haptics::pulse(h, 0.03f, 0.3f, 90.f);
        }
        if (vr_debug_carry.value && (touching || hs().meet.wallTouching[h]))
        {
            // Its drawn box's lowest corner over the surface under it (below: into it; a floor, a table top).
            float lowest = 1e9f;
            if (Box drawnBox{}; propBox(hd, drawnBox))
            {
                for (int i = 0; i < 8; i++)
                {
                    const glm::vec3 c{(i & 1) ? 1.f : -1.f, (i & 2) ? 1.f : -1.f, (i & 4) ? 1.f : -1.f};
                    const glm::vec3 at = drawnBox.centre + drawnBox.axes * (c * drawnBox.half) + wall;
                    const trace_t   tr = worldtrace::world(at + glm::vec3{0.f, 0.f, 32.f},
                                                           at - glm::vec3{0.f, 0.f, 64.f},
                                                           true,
                                                           true,
                                                           hs().holding[0].ent,
                                                           hs().holding[1].ent);
                    if (!tr.allsolid && tr.fraction < 1.f)
                    {
                        lowest = za::min(lowest, at.z - tr.endpos[2]);
                    }
                }
            }
            Con_Printf(
                "held: %d in the %s hand %s a wall: %.1f cm deep; drawn moved back %.1f cm (%.2f %.2f %.2f); lowest "
                "corner %.2f units over the surface below\n",
                hd.ent,
                h == 1 ? "main" : "off",
                touching ? "against" : "off",
                deepest / m2u * 100.f,
                glm::length(wall) / m2u * 100.f,
                wall.x,
                wall.y,
                wall.z,
                lowest);
            if (touching && deepestEnt)
            {
                // A brush entity (a door, a lift, the prop table): its model's box against the box it is drawn in.
                const entity_t& w = cl_entities[deepestEnt];
                glm::vec3       lo{0.f}, hi{0.f};
                qvr::held::drawnBox(deepestEnt, lo, hi);
                Con_Printf(
                    "held: the wall is entity %d (%s) at %.1f %.1f %.1f, angles %.1f %.1f %.1f: its model's box %.1f %.1f %.1f .. "
                    "%.1f %.1f %.1f, drawn in %.1f %.1f %.1f .. %.1f %.1f %.1f\n",
                    deepestEnt,
                    w.model ? w.model->name : "?",
                    w.origin[0],
                    w.origin[1],
                    w.origin[2],
                    w.angles[0],
                    w.angles[1],
                    w.angles[2],
                    w.model ? w.model->mins[0] : 0.f,
                    w.model ? w.model->mins[1] : 0.f,
                    w.model ? w.model->mins[2] : 0.f,
                    w.model ? w.model->maxs[0] : 0.f,
                    w.model ? w.model->maxs[1] : 0.f,
                    w.model ? w.model->maxs[2] : 0.f,
                    lo.x,
                    lo.y,
                    lo.z,
                    hi.x,
                    hi.y,
                    hi.z);
            }
        }
        hs().meet.wallTouching[h] = touching;
        if (wall != glm::vec3{0.f})
        {
            hd.lastPos += wall;
            heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot);
        }
    }
}

// Held in both hands no more (one let go, or both): each hand drawn on its grip eases back onto its controller. The
// hand still holding it holds it where the server now has it, moved onto that hand's grip (carry2h::keep), not where
// both had it: the hand held it as far off as it was off its grip (up to the drift; the drift and the detach pulled
// off), and what hands and shots meet was there, not where it was drawn. Its place is taken again from the server
// (placeTime) and it is drawn eased onto it from where both had it, with the hand.
void leaveBoth()
{
    for (int h = 0; h < 2; h++)
    {
        hs().handEase[h] = {cl.time,
                            hs().both.drawn[h].pos - hs().both.hands[h].pos,
                            glm::normalize(hs().both.drawn[h].rot * glm::inverse(hs().both.hands[h].rot))};
        Held& hd         = hs().holding[h];
        if (hd.ent == hs().both.ent && valid(hd.ent, hs().both.model))
        {
            // (Until the server's place is taken: on its grip in this hand, as carry2h::keep puts it.)
            const glm::mat3 hand = glm::mat3_cast(hs().both.hands[h].rot);
            hd.pos               = glm::transpose(hand) * -(hs().both.object.rot * hs().both.hold.grip[h]);
            hd.rot               = glm::transpose(hand) * glm::mat3_cast(hs().both.object.rot);
            hd.model             = hs().both.model;
            hd.placed            = true;
            hd.since             = cl.time;
            hd.fromSince         = cl.time;
            hd.fromTime          = handEaseTime;
            hd.fromStarted       = false;
            hd.fromPos           = hs().both.object.pos;
            hd.fromRot           = hs().both.object.rot;
        }
    }
    if (vr_debug_carry.value)
    {
        Con_Printf("carry2h: %d held in both hands no more\n", hs().both.ent);
    }
    hs().both = Both{};
}

// Held in both hands (`ent`, both carry stats): placed by both hands' controllers this frame (vr_carry2h.hpp), and
// each hand drawn on its grip.
void bothFrame(const hands::State& s, int ent, double now)
{
    if (!ent || !s.valid || hs().playerFrames < handsInWorld ||
        !valid(ent, hs().both.ent == ent ? hs().both.model : nullptr))
    {
        if (ent && !valid(ent, nullptr))
        {
            hs().both = Both{};
        }
        return;
    }

    entity_t&            e        = cl_entities[ent];
    const bool           brush    = e.model->type == mod_brush;
    const carry2h::Frame hands[2] = {controller(s, 0), controller(s, 1)};
    carry2h::Frame last = hs().both.object; // (where it was drawn last: kept out of walls from there, carry2h::clear)
    if (hs().both.ent != ent)
    {
        // The second hand took it: from where it is drawn now, in the hand that held it (its place this frame), or
        // where the server has it.
        carry2h::Frame object{geom::vec(e.msg_origins[0]), carry2h::fromAngles(e.msg_angles[0], brush)};
        int            joining = -1;
        for (int h = 0; h < 2; h++)
        {
            const Held& hd = hs().holding[h];
            if (hd.ent == ent && hd.placed && hd.model == e.model)
            {
                const glm::mat3 hand = glm::mat3_cast(hands[h].rot);
                joining              = 1 - h;
                object               = {hands[h].pos + hand * hd.pos, glm::normalize(glm::quat_cast(hand * hd.rot))};
                break;
            }
        }
        hs().both       = Both{};
        hs().both.ent   = ent;
        hs().both.model = e.model;
        // A listen server: the server's own hold (its grips and turns in the hands as it took them when the second
        // hand gripped), so that both place it alike. Recorded here, a frame or more later from hands that moved since,
        // the grips differed from the server's by as much. A remote server: from where it is drawn now.
        const bool local = progs::edictAt(ent) && carry2h::serverHold(ent, hs().both.hold);
        if (!local)
            hs().both.hold = carry2h::record(object, hands);
        // The server already recorded each fitted wrist. On a remote client
        // fit the joining wrist to the visible surface once at pickup.
        auto& both = hs().both;
        for (int h = 0; h < 2; ++h)
            both.contact[h] = carry2h::onGrip(both.hold, {}, h);
        auto& prop = hs().remoteSurface;
        if (!local && joining >= 0 && held::drawnBox(ent, prop.lo, prop.hi))
        {
            prop.slot  = props::slotForModel(e.model);
            prop.brush = brush;
            if (grip::freeGrip(prop))
            {
                const auto*     net = client::entityVr(ent);
                const glm::vec3 zero{0.f};
                DrawnTransform xf{e.model, net ? net->scale : zero, net ? net->scaleOrigin : zero, net ? net->offset : zero};
                xf.size *= ENTSCALE_DECODE(e.scale);
                prop.vertices.clear();
                visitDrawnTriangles(e.model,
                                    xf,
                                    e.frame,
                                    [&](const glm::vec3& a, const glm::vec3& b, const glm::vec3& c)
                {
                    prop.vertices.pushBack(a);
                    prop.vertices.pushBack(b);
                    prop.vertices.pushBack(c);
                });
                auto&      at    = both.contact[joining];
                const auto rot   = glm::mat3_cast(both.hold.inHand[joining]);
                const auto frame = grip::handFrame(joining, joining == HAND_OFF, true);
                at.pos           = -(at.rot * grip::surfacePlace(prop, frame, {-(rot * at.pos), rot}));
            }
        }
        // Blend from the actual free wrist, which may already be pushed
        // out of the other hand's prop. Consume that push so the view
        // doesn't also ease it off independently. Preserve interrupted releases.
        for (int h = 0; h < 2; ++h)
        {
            auto&       start = hs().handEase[h];
            const float left  = start.since < 0.0 ? 0.f : carryEaseRemaining(now - start.since, handEaseTime);
            start.offset      = start.offset * left + view::takePropPush(h, e);
            start.turn        = glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, start.turn, left);
            start.since       = -1.0;
        }
        both.joinedAt = now;
        last          = object;
        if (vr_debug_carry.value)
        {
            Con_Printf("carry2h: %d in both hands, grips %.1f units apart\n", ent, hs().both.hold.span);
        }
    }

    hs().both.hands[0] = hands[0];
    hs().both.hands[1] = hands[1];
    hs().both.object   = carry2h::solve(hs().both.hold, hands);
    if (progs::edictAt(ent))
    {
        carry2h::clear(ent, last, hs().both.object); // (a listen server: its level; as the server holds it)
    }
    localBodyFrame(ent, hs().both.object);
    const glm::mat3 rot = glm::mat3_cast(hs().both.object.rot);
    heldPlace(e, hs().both.object.pos, rot, true);
    for (Held& hd : hs().holding)
    {
        hd.drawn   = true;
        hd.model   = e.model;
        hd.lastPos = hs().both.object.pos;
        hd.lastRot = rot;
    }

    // Each hand on its grip, never further than vr_carry_two_hands_drift from its controller (pulled further apart,
    // it leaves the grip), nor turned more than mostHandTurn off it.
    const float m2u      = units::metresToUnits();
    const float drift    = za::fmax(vr_carry_two_hands_drift.value, 0.f) * 0.01f * m2u;
    const float entering = carryEaseRemaining(now - hs().both.joinedAt, vr_carry_grab_ease.value);
    for (int h = 0; h < 2; h++)
    {
        const auto&          at     = hs().both.contact[h];
        const auto&          object = hs().both.object;
        const carry2h::Frame grip{object.pos + object.rot * at.pos, object.rot * at.rot};
        const glm::vec3 from = carry2h::reached(hs().both.hold, hands[h], h).pos; // (a hand held out of it: from its reach)
        glm::vec3   off    = grip.pos - from;
        const float length = glm::length(off);
        if (length > drift)
        {
            off *= length > 0.f ? drift / length : 0.f;
        }
        glm::quat turn = grip.rot * glm::inverse(hands[h].rot);
        if (turn.w < 0.f)
        {
            turn = -turn;
        }
        const float angle = glm::angle(turn);
        const float share = drift <= 0.f ? 0.f : angle > mostHandTurn ? mostHandTurn / angle : 1.f;
        // Blend only the visual wrist correction. Tracking stays live and
        // releasing mid-transition starts from the actual pose drawn here.
        auto&           drawn = hs().both.drawn[h];
        const glm::quat identity{1.f, 0.f, 0.f, 0.f};
        drawn = {from + off, glm::normalize(glm::slerp(identity, turn, share) * hands[h].rot)};
        if (entering > 0.f)
        {
            const auto& start = hs().handEase[h];
            drawn.pos         = glm::mix(drawn.pos, hands[h].pos + start.offset, entering);
            drawn.rot         = glm::normalize(glm::slerp(drawn.rot, start.turn * hands[h].rot, entering));
        }
    }
}

void easeFrame(Easing& ea)
{
    const double t = cl.time - ea.since;
    if (!ea.ent || hs().holding[0].ent == ea.ent || hs().holding[1].ent == ea.ent || t >= easeTime || t < 0.0 ||
        !valid(ea.ent, ea.model))
    {
        ea = Easing{};
        return;
    }

    entity_t&       e     = cl_entities[ea.ent];
    const bool      brush = e.model->type == mod_brush;
    const glm::vec3 serverPos{e.origin[0], e.origin[1], e.origin[2]};
    const glm::mat3 serverRot = held::axesFromAngles(e.angles, brush);
    if (!ea.started)
    {
        ea.started = true;
        ea.offset  = ea.lastPos - serverPos;
        ea.turn    = glm::quat_cast(ea.lastRot * glm::transpose(serverRot));
        if (glm::length(ea.offset) > 64.f) // gone somewhere else (a teleport): no easing
        {
            ea = Easing{};
            return;
        }
    }

    float w = 1.f - static_cast<float>(t / easeTime);
    w *= w;
    heldPlace(e, serverPos + ea.offset * w, glm::mat3_cast(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, ea.turn, w)) * serverRot);
}

// vr_debug_carry 2: one line a frame into carry_trace.txt (the game directory): the time; what is held (2 both hands,
// 1 the main hand, 0 the off hand, -1 nothing or easing back) and its entity; its drawn place and turn (x y z, then
// the quaternion w x y z of its axes); each hand's controller and drawn place and turn (main, then off).
// seat-shared: a debug readout (one at a time) (vr_debug_carry's probe and its trace file)
FILE* carryTrace = nullptr; // carry_trace.txt, open while vr_debug_carry is 2 (trace)

void trace(const hands::State& s)
{
    FILE*& file = carryTrace;
    if (vr_debug_carry.value < 2.f)
    {
        if (file)
        {
            fclose(file);
            file = nullptr;
        }
        return;
    }
    if (!s.valid)
    {
        return;
    }
    const int mode = hs().both.ent ? 2 : hs().holding[1].drawn ? 1 : hs().holding[0].drawn ? 0 : -1;
    int       ent  = hs().both.ent           ? hs().both.ent
                     : hs().holding[1].drawn ? hs().holding[1].ent
                     : hs().holding[0].drawn ? hs().holding[0].ent
                                             : 0;
    for (const Easing& ea : hs().easing)
    {
        ent = ent ? ent : ea.ent;
    }
    if (!ent || !valid(ent, nullptr))
    {
        return;
    }
    if (!file)
    {
        file = fopen(va("%s/carry_trace.txt", com_gamedir), "w");
        if (!file)
        {
            return;
        }
    }
    const entity_t& e    = cl_entities[ent];
    const auto      pose = [](const glm::vec3& p, const glm::quat& q)
    { return za::String{va(" %.4f %.4f %.4f %.7f %.7f %.7f %.7f", p.x, p.y, p.z, q.w, q.x, q.y, q.z)}; };
    za::String line = va("%.4f %d %d", cl.time, mode, ent);
    line += pose(geom::vec(e.origin), carry2h::fromAngles(e.angles, e.model->type == mod_brush));
    for (int h = 1; h >= 0; h--)
    {
        glm::vec3 pos = s.pos[h], angles = s.rot[h];
        line += pose(pos, carry2h::fromAngles(&angles[0], true));
        held::drawnHand(h, pos, angles);
        if (!hs().both.ent && hs().holding[1 - h].drawn)
            pos += view::heldOutOf(h, hs().holding[1 - h].ent);
        line += pose(pos, carry2h::fromAngles(&angles[0], true));
    }
    line += "\n";
    fputs(line.cStr(), file);
    fflush(file);
}

} // namespace

namespace qvr::held
{

int placeInHand(int hand, glm::vec3& origin, glm::mat3& axes, bool& bothHands, glm::vec3& otherHand)
{
    if (hand < 0 || hand > 1)
    {
        return 0;
    }
    const Held& hd = hs().holding[hand];
    if (!hd.ent || !valid(hd.ent, nullptr))
    {
        return 0;
    }
    bothHands = hs().both.ent && hd.ent == hs().both.ent && hs().both.model;
    if (bothHands)
    {
        const glm::mat3 r = glm::mat3_cast(hs().both.hands[hand].rot);
        origin            = glm::transpose(r) * (hs().both.object.pos - hs().both.hands[hand].pos);
        axes              = glm::transpose(r) * glm::mat3_cast(hs().both.object.rot);
        otherHand         = glm::transpose(r) * (hs().both.hands[1 - hand].pos - hs().both.hands[hand].pos);
        return hd.ent;
    }
    if (!hd.placed || !hd.drawn)
    {
        return 0;
    }
    origin = hd.pos;
    axes   = hd.rot;
    return hd.ent;
}

float skewerDrawnOff(int hand, const glm::mat4& weapon, const glm::mat4& handPose)
{
    // Its place on the blade: its place in the server's hand, carried into the weapon's frame by the weapon's place in
    // the hand as drawn. Against where it is drawn, in the drawn weapon's frame (rigid both: units as in the world).
    const glm::mat4 weaponFromHand  = glm::inverse(glm::inverse(handPose) * weapon);
    const glm::mat4 weaponFromWorld = glm::inverse(weapon);
    float           most            = -1.f;
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        const SkewerDrawn& d = hs().skewerDrawn[k];
        if (d.hand != hand || d.ent <= 0 || d.ent >= cl.num_entities)
        {
            continue;
        }
        const entity_t& e = cl_entities[d.ent];
        const glm::vec3 drawn{weaponFromWorld * glm::vec4{e.origin[0], e.origin[1], e.origin[2], 1.f}};
        const glm::vec3 slot{weaponFromHand * glm::vec4{d.pos, 1.f}};
        most = za::fmax(most, glm::distance(drawn, slot) / units::metresToUnits() * 100.f);
    }
    return most;
}

bool drawnInHands(int num)
{
    if (num <= 0)
    {
        return false;
    }
    return heldEntity(0) == num || heldEntity(1) == num ||
           (hs().both.ent == num && cl.stats[protocol::STAT_QVR_CARRYMAIN] == num &&
            cl.stats[protocol::STAT_QVR_CARRYOFF] == num);
}

int heldEntity(int hand)
{
    const Held& hd = hs().holding[hand];
    return hd.drawn && valid(hd.ent, hd.model) ? hd.ent : 0;
}

bool handEmpty(int hand)
{
    using namespace protocol;
    const bool main = hand == 1;
    return cl.stats[main ? STAT_QVR_WEAPON : STAT_QVR_WEAPON2] == 0 && // QC's WID_FIST
           cl.stats[main ? STAT_QVR_CARRYMAIN : STAT_QVR_CARRYOFF] == 0 &&
           !climb::holding(hand); // (a hand on a ledge holds the ledge)
}

bool drawnHand(int hand, glm::vec3& pos, glm::vec3& angles)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    if (hs().both.ent && hs().holding[hand].ent == hs().both.ent && hs().holding[hand].drawn)
    {
        pos = hs().both.drawn[hand].pos;
        carry2h::toAngles(hs().both.drawn[hand].rot, &angles[0], true);
        return true;
    }
    // Moved back with what it holds, pressed against what the other holds (meetFrame) or a wall (wallFrame).
    if (hs().holding[hand].drawn && (hs().meet.offset[hand] != glm::vec3{0.f} || hs().meet.wall[hand] != glm::vec3{0.f}))
    {
        pos += hs().meet.offset[hand] + hs().meet.wall[hand];
        return true;
    }
    const HandEase& he = hs().handEase[hand];
    const float     w  = he.since < 0.0 ? 0.f : carryEaseRemaining(cl.time - he.since, handEaseTime);
    if (w == 0.f)
        return false;
    pos += he.offset * w;
    carry2h::toAngles(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, he.turn, w) * carry2h::fromAngles(&angles[0], true),
                      &angles[0],
                      true);
    return true;
}

int heldAlone(int hand, glm::vec3* drawnOffset)
{
    if (hand < 0 || hand > 1)
    {
        return 0;
    }
    const Held& hd = hs().holding[hand];
    if (!hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        return 0;
    }
    if (drawnOffset)
    {
        *drawnOffset = hs().meet.offset[hand] + hs().meet.wall[hand];
    }
    return hd.ent;
}

glm::vec3 drawnPush(int hand)
{
    return (hand == 0 || hand == 1) && !hs().holding[hand].drawn ? hs().meet.offset[hand] : glm::vec3{0.f};
}

void viewPush(int hand, const glm::vec3& push)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    Held& hd = hs().holding[hand];
    if (!hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        hs().meet.viewPush[hand] = glm::vec3{0.f};
        return;
    }
    hs().meet.viewPush[hand] = push;
    heldPlace(cl_entities[hd.ent], hd.lastPos + push, hd.lastRot); // (again in a frame drawn twice: the same)
}

void followDrawnHands(const hands::State& drawn)
{
    if (!drawn.valid)
    {
        return;
    }
    for (int h = 0; h < 2; h++)
    {
        Held& hd = hs().holding[h];
        if (!hd.baseSet || !hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
        {
            continue;
        }
        // The hand it was placed on (the frame's start, the game's) to the hand as drawn now: one rigid move of both.
        const glm::mat3 to   = held::axesFromAngles(&drawn.rot[h][0], true);
        const glm::mat3 turn = to * glm::transpose(hd.baseHandAxes);
        hd.lastPos           = drawn.pos[h] + turn * (hd.basePos - hd.baseHandPos);
        hd.lastRot           = turn * hd.baseRot;
        heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot, true); // (from the base each time: a frame drawn twice, the same)
    }
    // The gibs, heads and limbs on a blade in the hand (skewerFrame), the same way: their place in the server's hand put on
    // the hand as drawn now, on the drawn blade (his note 2026-11-10, item 8: they bobbed, lagged and led the axe).
    if (!vr_carry_local.value)
    {
        return;
    }
    for (int k = 0; k < hs().skewerDrawnCount; k++)
    {
        const SkewerDrawn& d = hs().skewerDrawn[k];
        if (d.ent <= 0 || d.ent >= cl.num_entities || !cl_entities[d.ent].model)
        {
            continue;
        }
        const glm::mat3 axes = held::axesFromAngles(&drawn.rot[d.hand][0], true);
        heldPlace(cl_entities[d.ent], drawn.pos[d.hand] + axes * d.pos, axes * d.rot, true);
    }
}

void followHand(int hand, const glm::vec3& pos, const glm::vec3& rot)
{
    if (hand < 0 || hand > 1)
    {
        return;
    }
    Held& hd = hs().holding[hand];
    if (!hd.baseSet || !hd.drawn || hd.ent == hs().both.ent || !valid(hd.ent, hd.model))
    {
        return;
    }
    // (As followDrawnHands: the hand it was placed on to this one, one rigid move.)
    const glm::mat3 turn = held::axesFromAngles(&rot[0], true) * glm::transpose(hd.baseHandAxes);
    hd.lastPos           = pos + turn * (hd.basePos - hd.baseHandPos);
    hd.lastRot           = turn * hd.baseRot;
    heldPlace(cl_entities[hd.ent], hd.lastPos, hd.lastRot, true);
}

bool bothHandsThrow(int hand, double at, bool release, throwing::Estimate& out)
{
    if (hand < 0 || hand > 1)
    {
        return false;
    }
    const int          ent    = hs().carried[hand];
    const bool         inBoth = ent && hs().carried[1 - hand] == ent;
    const BothRelease& other  = hs().bothRelease[1 - hand];
    const double       window = za::fmax(vr_throw_2h_window.value, 0.f);
    const bool afterOther     = release && ent && other.ent == ent && at - other.at >= -0.02 && at - other.at <= window;
    if (!inBoth && !afterOther)
    {
        return false;
    }
    out = throwing::release(3, at, hs().bothCentre);
    if (release)
    {
        hs().bothRelease[hand] = {ent, at};
        if (vr_debug_throw.value)
        {
            Con_Printf("throw both hands (%s let go%s): %.2f m/s (%.2f %.2f %.2f), spin %.1f rad/s (%.2f %.2f %.2f)\n",
                       hand == 1 ? "main" : "off",
                       afterOther ? va(", %.0f ms after the other", (at - other.at) * 1000.0) : "",
                       glm::length(out.vel),
                       out.vel.x,
                       out.vel.y,
                       out.vel.z,
                       glm::length(out.angVel),
                       out.angVel.x,
                       out.angVel.y,
                       out.angVel.z);
        }
    }
    return true;
}

void resetClientState()
{
    reset();
    hs().carried[0] = hs().carried[1] = 0;
    hs().bothCentre                   = glm::vec3{0.f};
    hs().playerFrames                 = 0;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): what the hands held (taken from the new map's
// state).
// seat-shared: the reset hook (it resets the current seat's)
mem::Reset heldClientStateReset{"held", mem::ResetEvent::ClientState, mem::ResetPhase::State, &resetClientState};
} // namespace

void carryCheck();

// The last vr_carry_check's drawn fist gaps (cm; 999 nothing held), by hand (0 off, 1 main): lastCarryCheckGap.
float carryCheckGaps[2]{999.f, 999.f}; // seat-shared: a local game's test read-out (vr_carry_check measures EDICT 1)

float carryCheckHandles[2]{999.f, 999.f}; // seat-shared: the same check's handle gaps (lastCarryCheckHandle)

float lastCarryCheckGap(int h)
{
    return h == 0 || h == 1 ? carryCheckGaps[h] : 999.f;
}

float lastCarryCheckHandle(int h)
{
    return h == 0 || h == 1 ? carryCheckHandles[h] : 999.f;
}

void carryCheck_f()
{
    if (!sv.active || cls.state != ca_connected)
    {
        Con_Printf("vr_carry_check: needs a local game\n");
        return;
    }
    qcvm_t* const old = qcvm;
    if (old != &sv.qcvm)
    {
        if (old)
        {
            PR_SwitchQCVM(nullptr);
        }
        PR_SwitchQCVM(&sv.qcvm);
    }
    carryCheck();
    if (old != &sv.qcvm)
    {
        PR_SwitchQCVM(nullptr);
        if (old)
        {
            PR_SwitchQCVM(old);
        }
    }
}

void carryCheck()
{
    using namespace progs;
    const FieldOffsets& f           = fields();
    const hands::State& s           = hs().drawnFrom;
    const float         m2u         = units::metresToUnits();
    const auto          turnBetween = [](const glm::mat3& a, const glm::mat3& b)
    {
        const float c = (glm::dot(a[0], b[0]) + glm::dot(a[1], b[1]) + glm::dot(a[2], b[2]) - 1.f) * 0.5f;
        return glm::degrees(za::acos(glm::clamp(c, -1.f, 1.f)));
    };
    float    worstApart = 0.f, worstTurn = 0.f, worstGap = -999.f, worstWorld = 0.f;
    int      count    = 0;
    edict_t* player   = EDICT_NUM(1);
    carryCheckGaps[0] = carryCheckGaps[1] = 999.f;
    carryCheckHandles[0] = carryCheckHandles[1] = 999.f;
    for (int h = 1; h >= 0; h--)
    {
        const int ent      = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
        const int posField = h == 0 ? f.offhandpos : f.handpos;
        const int rotField = h == 0 ? f.offhandrot : f.handrot;
        if (!ent || ent >= sv.qcvm.num_edicts || !valid(ent, nullptr) || !s.valid || posField < 0 || rotField < 0)
        {
            continue;
        }
        edict_t*        ed    = EDICT_NUM(ent);
        const entity_t& e     = cl_entities[ent];
        const bool      brush = e.model->type == mod_brush;
        const glm::vec3 drawnPos{e.origin[0], e.origin[1], e.origin[2]};
        const glm::mat3 drawnRot = axesFromAngles(e.angles, brush);
        const glm::vec3 physPos{ed->v.origin[0], ed->v.origin[1], ed->v.origin[2]};
        const glm::mat3 physRot = axesFromAngles(ed->v.angles, brush);
        const float     world   = glm::distance(drawnPos, physPos) / m2u * 100.f;

        // Its place in the hand: drawn, from the controller; physical, from the server's hand (the move's). They differ
        // by as much as the two hands do (the server's hand is moved with the body: vr_server.cpp rebaseHands).
        const glm::vec3 svHandPos    = fieldVec(player, posField);
        const glm::vec3 svHandAngles = fieldVec(player, rotField);
        const glm::mat3 ctrl         = axesFromAngles(&s.rot[h][0], true);
        const glm::mat3 svHand       = axesFromAngles(&svHandAngles[0], true);
        const float     apart        = glm::distance(glm::transpose(ctrl) * (drawnPos - s.pos[h]),
                                                     glm::transpose(svHand) * (physPos - svHandPos)) /
                                       m2u * 100.f;
        const float     turn         = turnBetween(glm::transpose(ctrl) * drawnRot, glm::transpose(svHand) * physRot);
        {
            // As drawn, in the controller's frame (forward, left, up): the same every time for a grenade from the pouch.
            const glm::mat3 r  = glm::transpose(ctrl) * drawnRot;
            const glm::vec3 at = glm::transpose(ctrl) * (drawnPos - s.pos[h]) / m2u * 100.f;
            Con_Printf(
                "carry check: %s hand: drawn in the hand (forward, left, up) at %.2f %.2f %.2f cm, its x %.3f %.3f %.3f, "
                "its z %.3f %.3f %.3f\n",
                h == 1 ? "main" : "off",
                at.x,
                at.y,
                at.z,
                r[0].x,
                r[0].y,
                r[0].z,
                r[2].x,
                r[2].y,
                r[2].z);
        }
        if (f.carry_offset >= 0 && vr_debug_carry.value)
        {
            const glm::vec3 o    = fieldVec(ed, f.carry_offset);
            const glm::vec3 want = svHandPos + svHand * glm::vec3{o.x, -o.y, o.z};
            const Held&     hd   = hs().holding[h];
            glm::vec3       p{0.f};
            glm::mat3       r{1.f};
            const bool      listen = serverInHand(ent, h, e.model, p, r);
            Con_Printf(
                "carry check: the physical %.2f cm off its hand's place for it (.carry_offset); drawn at %.2f cm from "
                "it in the hand (listen %d, placed %d, %.3f s ago); the player's speed %.2f; drawn %.2f cm off its place from the controller\n",
                glm::distance(want, physPos) / m2u * 100.f,
                glm::distance(hd.pos, glm::vec3{o.x, -o.y, o.z}) / m2u * 100.f,
                listen ? 1 : 0,
                hd.placed ? 1 : 0,
                cl.time - hd.since,
                glm::length(geom::vec(player->v.velocity)),
                glm::distance(drawnPos, s.pos[h] + ctrl * hd.pos) / m2u * 100.f);
            Con_Printf("carry check: the player at z %.2f, the hand at z %.2f\n", player->v.origin[2], s.pos[h].z);
        }

        // The drawn fist against the drawn prop: moved with it onto the physical one, measured there.
        glm::vec3 pos = s.pos[h], angles = s.rot[h];
        drawnHand(h, pos, angles);
        za::Vector<glm::vec4> spheres;
        fistInWorld(h, pos, angles, spheres);
        const glm::mat3 toPhys = physRot * glm::transpose(drawnRot);
        for (glm::vec4& sp : spheres)
        {
            sp = glm::vec4{physPos + toPhys * (glm::vec3{sp} - drawnPos), sp.w};
        }
        FistContact drawnGap, physGap;
        const bool  haveDrawn = fistContact(ed, spheres, 64.f * m2u, drawnGap);
        // The server's hand against the physical prop.
        fistInWorld(h, svHandPos, svHandAngles, spheres);
        const bool  havePhys = fistContact(ed, spheres, 64.f * m2u, physGap);
        const float gap      = haveDrawn ? drawnGap.gap / m2u * 100.f : 999.f;
        carryCheckGaps[h]    = gap;
        if (glm::vec3 a, b; grip::handleEnds(ed, a, b))
        {
            // bayonet7 (his flat note vrtesthall_2026-12-04_10-37-35: a force-grabbed bayonet held off the hand): the drawn
            // handle against the drawn fist's grip channel point (the hand's frame now, and as the server took it with).
            const glm::mat3       handAxes = axesFromAngles(&angles[0], true);
            const grip::HandFrame now      = grip::handFrame(h, h == 0, true);
            grip::HandFrame       took     = now;
            const bool            kept     = grip::serverTakeFrame(ent, took);
            const glm::vec3       p0 = drawnPos + drawnRot * a, p1 = drawnPos + drawnRot * b;
            const auto            off = [&](const glm::vec3& cpLocal)
            {
                const glm::vec3 cp = pos + handAxes * cpLocal;
                const float t = za::clamp(glm::dot(cp - p0, p1 - p0) / za::max(glm::dot(p1 - p0, p1 - p0), 1e-6f), 0.f, 1.f);
                return glm::distance(cp, p0 + (p1 - p0) * t) / m2u * 100.f;
            };
            const float handle   = off(now.channelPoint);
            carryCheckHandles[h] = handle;
            Con_Printf(
                "carry check: %s hand's handle %.2f cm from the drawn grip channel's point (%.2f from the one taken "
                "with%s; the two %.2f cm apart), along it %.2f\n",
                h == 1 ? "main" : "off",
                handle,
                off(took.channelPoint),
                kept ? "" : ", none kept",
                glm::distance(now.channelPoint, took.channelPoint) / m2u * 100.f,
                glm::dot(glm::normalize(p1 - p0), glm::normalize(handAxes * now.channelDir)));
        }
        Con_Printf(
            "carry check: %s hand holds %d (%s%s): in the hand, drawn %.2f cm %.1f deg off the physical; fist gap drawn "
            "%.2f cm, physical %.2f cm; in the world %.2f cm apart (the controller %.2f cm off the server's hand)\n",
            h == 1 ? "main" : "off",
            ent,
            e.model->name,
            hs().both.ent == ent ? ", both hands" : "",
            apart,
            turn,
            gap,
            havePhys ? physGap.gap / m2u * 100.f : 999.f,
            world,
            glm::distance(s.pos[h], svHandPos) / m2u * 100.f);
        worstApart = za::fmax(worstApart, apart);
        worstTurn  = za::fmax(worstTurn, turn);
        worstGap   = za::fmax(worstGap, gap);
        worstWorld = za::fmax(worstWorld, world);
        count++;
    }
    Con_Printf("carry check: %d held; worst in the hand %.2f cm %.1f deg off the physical, fist gap %.2f cm, world %.2f cm\n",
               count,
               worstApart,
               worstTurn,
               count ? worstGap : 0.f,
               worstWorld);
}

void heldReport_f()
{
    // The view last drawn (an eye's, in VR): a point is in it when ahead of the near plane and inside its field.
    glm::vec3 vf, vr, vu;
    hands::angleVectors(geom::vec(r_refdef.viewangles), vf, vr, vu);
    const glm::vec3 eye = geom::vec(r_refdef.vieworg);
    const float tx = za::tan(glm::radians(r_refdef.fov_x * 0.5f)), ty = za::tan(glm::radians(r_refdef.fov_y * 0.5f));
    const auto  inView = [&](const glm::vec3& p)
    {
        const glm::vec3 d     = p - eye;
        const float     depth = glm::dot(d, vf);
        return depth > 4.f && za::fabs(glm::dot(d, vr)) <= depth * tx && za::fabs(glm::dot(d, vu)) <= depth * ty;
    };
    const hands::State& s = hs().drawnFrom;
    for (int h = 0; h < 2; h++)
    {
        const Held& hd         = hs().holding[h];
        const int   carriedEnt = cl.stats[h == 1 ? protocol::STAT_QVR_CARRYMAIN : protocol::STAT_QVR_CARRYOFF];
        const bool  drawn      = hd.drawn && valid(hd.ent, nullptr);
        glm::vec3   blade{0.f};
        int         corners = 0;
        if (drawn && s.valid)
        {
            const entity_t& e   = cl_entities[hd.ent];
            const glm::mat3 rot = axesFromAngles(e.angles, e.model->type == mod_brush);
            blade = glm::transpose(axesFromAngles(&s.rot[h][0], true)) * rot[0]; // (its +x in the hand: forward, left, up)
            glm::vec3 lo, hi;
            if (drawnBox(hd.ent, lo, hi))
            {
                for (int i = 0; i < 8; i++)
                {
                    const glm::vec3 c{(i & 1) ? hi.x : lo.x, (i & 2) ? hi.y : lo.y, (i & 4) ? hi.z : lo.z};
                    corners += inView(geom::vec(e.origin) + rot * c) ? 1 : 0;
                }
            }
        }
        // (flatbayonet) In the view's axes (forward, left, up): where it is drawn from the eye, where the server has it
        // (its last message), its +x.
        const auto inViewAxes = [&](const glm::vec3& d)
        { return glm::vec3{glm::dot(d, vf), -glm::dot(d, vr), glm::dot(d, vu)}; };
        glm::vec3 at{0.f}, net{0.f}, xView{0.f};
        if (drawn)
        {
            const entity_t& e = cl_entities[hd.ent];
            at                = inViewAxes(geom::vec(e.origin) - eye);
            net               = inViewAxes(geom::vec(e.msg_origins[0]) - eye);
            xView             = inViewAxes(axesFromAngles(e.angles, e.model->type == mod_brush)[0]);
        }
        Con_Printf(
            "held_report: %s carried=%d ent=%d drawn=%d model=%s x_in_hand=%.2f %.2f %.2f inview=%d/8 "
            "at_eye=%.1f %.1f %.1f net_at_eye=%.1f %.1f %.1f x_in_view=%.2f %.2f %.2f\n",
            h == 1 ? "main" : "off",
            carriedEnt,
            hd.ent,
            drawn ? 1 : 0,
            drawn ? cl_entities[hd.ent].model->name : "-",
            blade.x,
            blade.y,
            blade.z,
            corners,
            at.x,
            at.y,
            at.z,
            net.x,
            net.y,
            net.z,
            xView.x,
            xView.y,
            xView.z);
    }
}

} // namespace qvr::held

// End of CL_RelinkEntities: the local player's held objects are drawn in the hands drawn this
// frame (and ease back to the server's position when let go).
extern "C" void VR_RelinkHeld(void)
{
    if (!(cl.protocolflags & PRFL_QUAKEVR) || cls.state != ca_connected || cls.demoplayback)
    {
        reset();
        hs().carried[0] = hs().carried[1] = 0;
        hs().skewerDrawnCount             = 0;
        return;
    }

    QVR_PROFILE("held");
    const hands::State& s      = hands::current();
    const auto&         client = cl;
    const bool playerPlaced = cls.signon == SIGNONS && client.viewentity > 0 &&
                              client.viewentity < client.num_entities && cl_entities[client.viewentity].msgtime > 0.0;
    hs().playerFrames       = playerPlaced ? za::min(hs().playerFrames + 1, handsInWorld) : 0;
    hs().carried[0]         = client.stats[protocol::STAT_QVR_CARRYOFF];
    hs().carried[1]         = client.stats[protocol::STAT_QVR_CARRYMAIN];
    const int bothEnt       = hs().carried[1] && hs().carried[1] == hs().carried[0] ? hs().carried[1] : 0;
    if (!vr_carry_local.value)
    {
        reset();
    }
    else
    {
        if (hs().both.ent && hs().both.ent != bothEnt)
        {
            leaveBoth();
        }
        for (int h = 0; h < 2; h++)
        {
            holdFrame(h, s, bothEnt);
        }
        meetFrame(s);
        wallFrame(s);
        bothFrame(s, bothEnt, client.time);
        for (Easing& ea : hs().easing)
        {
            easeFrame(ea);
        }
        for (Held& hd : hs().holding)
        {
            hd.baseSet = hd.drawn && hd.ent != hs().both.ent;
            hd.basePos = hd.lastPos;
            hd.baseRot = hd.lastRot;
        }
        trace(s);
        hs().drawnFrom = s;
    }
    skewerFrame(s); // (with vr_carry_local 0 only noted, for vr_embed_probe_skew)

    // Held in both hands: its centre (as drawn: in the hands this frame, or where the server has it) from the middle
    // of the hands, for a two-handed throw.
    if (bothEnt && s.valid && valid(bothEnt, nullptr))
    {
        hs().bothCentre = (held::drawnCentre(bothEnt) - (s.pos[0] + s.pos[1]) * 0.5f) / units::metresToUnits();
    }
}

// QVR_SVC_HELDPLACE (MP B27): [byte hands: 1 off, 2 main] then each one's [short entity][short3 place * 64: forward,
// left, up][short3 its forward * 32767][short3 its left * 32767], in the server's hand. Integers: nothing a corrupt or
// hostile one can make infinite.
namespace
{
constexpr float placeScale = 64.f;
constexpr float axisScale  = 32767.f;
} // namespace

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
    VR_SnapTake(msg, at, netsnap::heldKey);
}

namespace qvr::held
{

void parsePlaces()
{
    const int mask = MSG_ReadByte();
    for (int h = 0; h < 2; h++)
    {
        NetPlace& p = hs().netPlaces[h];
        if (mask < 0 || !(mask & (1 << h)))
        {
            p = NetPlace{};
            continue;
        }
        const int ent = MSG_ReadShort();
        glm::vec3 v[3];
        for (glm::vec3& c : v)
        {
            for (int i = 0; i < 3; i++)
            {
                c[i] = static_cast<float>(MSG_ReadShort());
            }
        }
        const glm::vec3 f = v[1] / axisScale;
        const glm::vec3 l = v[2] / axisScale - f * glm::dot(f, v[2] / axisScale) / za::max(glm::dot(f, f), 1e-6f);
        if (msg_badread || ent <= 0 || ent >= cl_max_edicts || glm::length(f) < 0.5f || glm::length(l) < 0.5f)
        {
            p = NetPlace{}; // (a corrupt or hostile one: none, its place taken as before)
            continue;
        }
        const glm::vec3 fn = glm::normalize(f);
        const glm::vec3 ln = glm::normalize(l);
        p.ent              = ent;
        p.pos              = v[0] / placeScale;
        p.rot              = glm::mat3{fn, ln, glm::cross(fn, ln)};
    }
}

} // namespace qvr::held
