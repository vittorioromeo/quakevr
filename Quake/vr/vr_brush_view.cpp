#include "vr_api_fs.h"
#include "vr_brush_view.hpp"
#include "vr_brushes_internal.hpp"
#include "vr_geom.hpp"
#include "vr_api_runtime.h"
#include "vr_api_render.h"
#include "cvars/vr_cvars_debug.hpp"
#include "client.h"
#include "glquake.h"
#include "vr_engine_render.hpp"
#include <glm/vector_relational.hpp>
namespace qvr::brushview
{
const char* modelName(int i)
{
    const auto* m = cl.model_precache[i];
    return m ? m->name : nullptr;
}
const char* modelStatus(int ent, const qmodel_t* model)
{
    if (ent <= 0 || ent >= cl.num_entities)
        return "no client entity";
    return cl_entities[ent].model == model ? "the client draws it" : "the client has another model";
}
const qmodel_t* drawMap()
{
    return cls.state != ca_dedicated && cls.signon == SIGNONS ? cl.worldmodel : nullptr;
}
const qmodel_t* loadingMap()
{
    return cl.worldmodel;
}
} // namespace qvr::brushview
namespace qvr::brushes
{
using detail::Built;
namespace
{
template <class Fn>
void forEachDrawnIn(const glm::vec3& lo, const glm::vec3& hi, Fn&& f)
{
    brushModelsIn(lo,
                  hi,
                  [&](const Built& b, int id, int num, const qmodel_t* drawn, const qmodel_t* piece)
    {
        if (num >= cl.num_entities)
            return;
        const auto& ent = cl_entities[num];
        if (ent.model == drawn)
            f(b, id, piece, ent);
    });
}
} // namespace
void facesIn(const glm::vec3&                                                                          lo,
             const glm::vec3&                                                                          hi,
             za::FunctionRef<void(const za::Vector<glm::vec3>& poly, const glm::vec3& normal, int id)> f)
{
    za::Vector<glm::vec3> poly;
    forEachDrawnIn(lo,
                   hi,
                   [&](const Built& b, int id, const qmodel_t*, const entity_t& ent)
    {
        const glm::vec3 origin{ent.origin[0], ent.origin[1], ent.origin[2]};

        if (glm::any(glm::lessThan(origin + b.maxs, lo)) || glm::any(glm::greaterThan(origin + b.mins, hi)))
        {
            return;
        }
        for (const msurface_t& s : b.surfaces)
        {
            const glm::vec3 smin = origin + geom::vec(s.mins);
            const glm::vec3 smax = origin + geom::vec(s.maxs);
            if (glm::any(glm::lessThan(smax, lo)) || glm::any(glm::greaterThan(smin, hi)))
            {
                continue;
            }
            poly.clear();
            for (int i = 0; i < s.numedges; i++)
            {
                const int    se = b.surfedges[static_cast<za::SizeT>(s.firstedge + i)];
                const float* v  = b.vertexes[se >= 0 ? b.edges[static_cast<za::SizeT>(se)].v[0]
                                                     : b.edges[static_cast<za::SizeT>(-se)].v[1]]
                                      .position;
                poly.pushBack(origin + geom::vec(v));
            }
            glm::vec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
            if (s.flags & SURF_PLANEBACK)
            {
                n = -n;
            }
            f(poly, n, id);
        }
    });
}

bool traceLine(const glm::vec3& start, const glm::vec3& end, glm::vec3& where, glm::vec3& normal, float& fraction)
{
    bool hit        = false;
    fraction        = 1.f;
    glm::vec3 curLo = glm::min(start, end);
    glm::vec3 curHi = glm::max(start, end);
    forEachDrawnIn(curLo,
                   curHi,
                   [&](const Built& b, int, const qmodel_t* model, const entity_t& ent)
    {
        const glm::vec3 origin{ent.origin[0], ent.origin[1], ent.origin[2]};
        if (glm::any(glm::lessThan(origin + b.maxs, curLo)) || glm::any(glm::greaterThan(origin + b.mins, curHi)))
        {
            return;
        }

        trace_t tr;
        if (clipBox(model, start - origin, glm::vec3{0.f}, glm::vec3{0.f}, end - origin, tr) && !tr.startsolid &&
            tr.fraction < fraction)
        {
            fraction = tr.fraction;
            where    = geom::vec(tr.endpos) + origin;
            normal   = geom::vec(tr.plane.normal);
            curLo    = glm::min(start, where);
            curHi    = glm::max(start, where);
            hit      = true;
        }
    });
    return hit;
}

} // namespace qvr::brushes
namespace
{
// Whether lo..hi meets a leaf `vis` holds (the world's BSP walked over the box).
[[nodiscard]] bool boxInVis(const mnode_t* node, float* lo, float* hi, const byte* vis)
{
    while (node->contents >= 0)
    {
        const int side = BoxOnPlaneSide(lo, hi, const_cast<mplane_t*>(node->plane));
        if (side == 3 && boxInVis(node->children[0], lo, hi, vis))
        {
            return true;
        }
        node = node->children[side == 1 ? 0 : 1];
    }
    const int leaf = static_cast<int>(reinterpret_cast<const mleaf_t*>(node) - cl.worldmodel->leafs) - 1;
    return leaf >= 0 && (vis[leaf >> 3] & (1 << (leaf & 7))) != 0;
}
} // namespace

extern "C" int VR_GroupDrawSkip(const entity_t* e, int stage)
{
    const int bits = static_cast<int>(qvr::vr_debug_group_draw.value);
    // (questbugs) Under the ES profile the groups stay out of the depth pre-pass: their shading pass writes the same
    // depth (opaque, depth test and writes on), so the image is the same; his destroyed e1m1 on the Quest 3 went from
    // 31.5 to 18.1 ms of GPU a frame (31 -> 53 fps; half the groups left out of both passes cost the same as all:
    // the groups' cost there is the pre-pass's, not their triangles'). 32: in the pre-pass as before (the A/B).
    const bool es = VR_GLESCompat() || VR_Android();
    if ((bits == 0 && !es) || !e || !e->model || !qvr::brushes::isGroup(e->model) || !cl.worldmodel)
    {
        return 0;
    }
    if (stage == 1)
    {
        return (bits & 1) != 0 || (es && (bits & 32) == 0) ? 1 : 0;
    }
    if (stage == 2)
    {
        return (bits & 8) != 0 ? 1 : 0;
    }
    if ((bits & 4) != 0 && ((e - cl_entities) & 1) != 0)
    {
        return 1;
    }
    const byte* vis = R_ViewVis();
    if ((bits & 2) != 0 && vis)
    {
        float lo[3], hi[3];
        for (int i = 0; i < 3; ++i)
        {
            lo[i] = e->origin[i] + e->model->mins[i];
            hi[i] = e->origin[i] + e->model->maxs[i];
        }
        return boxInVis(cl.worldmodel->nodes, lo, hi, vis) ? 0 : 1;
    }
    return 0;
}
