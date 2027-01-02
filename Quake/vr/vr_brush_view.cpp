#include "vr_api_fs.h"
#include "vr_brush_view.hpp"
#include "vr_brush_query_internal.hpp"
#include "vr_worldcells.hpp"
#include "vr_entlists.hpp"
#include "Zancle/Container/Bitset.hpp"
#include "vr_geom.hpp"
#include "vr_api_runtime.h"
#include "vr_api_render.h"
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
const entity_t* entityOf(int ent)
{
    return ent > 0 && ent < cl.num_entities ? &cl_entities[ent] : nullptr;
}
const char* modelStatus(int ent, const qmodel_t* model)
{
    const entity_t* e = entityOf(ent);
    return !e ? "no client entity" : e->model == model ? "the client draws it" : "the client has another model";
}
bool draws(int ent, const qmodel_t* model)
{
    const entity_t* e = entityOf(ent);
    return e && e->model == model; // (an entity its last update left out has none)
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
// The registry can hold thousands of pieces after a fight. Only the cells
// touched by this mark or ray can contribute a static face. Standalone brush
// entities may still be interpolating to their new position after an edit.
void forEachDrawn(const glm::vec3&                                                           lo,
                  const glm::vec3&                                                           hi,
                  za::FunctionRef<void(const Built&, int, const qmodel_t*, const entity_t&)> f)
{
    if (detail::liveBrushes.entries.empty())
        return;
    // IDs are one-based and bounded by the slot budget. Visiting set bits keeps
    // registry order for clipping limits and equal-distance hits, without a sort.
    za::Bitset<QVR_BRUSH_MAX_SLOTS + 1> ids;
    const auto                          include = [&](int id)
    {
        if (id > 0 && id <= QVR_BRUSH_MAX_SLOTS)
            ids.set(static_cast<za::SizeT>(id));
    };
    cells::forEachIn(cells::brushIndex(), lo, hi, include);
    const entity_t* const entities = cl_entities;
    for (const int num : entlists::here(ENTLIST_BRUSH))
        if (const auto* m = entities[num].model; m && m->brush_kind == MOD_BRUSH_RUNTIME)
            include(m->brush_id);
    ids.forEachSet([&](za::SizeT bit)
    {
        const int   id = static_cast<int>(bit);
        const auto* e  = detail::entryOf(id);
        if (!e || !e->built || e->built->surfaces.empty())
            return;
        const auto* g = detail::groupAt(e->group);
        if (g && e->hidden)
            return;
        const int   num   = g ? g->edict : e->edict;
        const auto* model = g ? g->model : e->model;
        if (model && num > 0 && num < cl.num_entities && entities[num].model == model)
            f(*e->built, id, e->model, entities[num]);
    });
}
} // namespace
void facesIn(const glm::vec3&                                                                       lo,
             const glm::vec3&                                                                       hi,
             za::FunctionRef<void(za::Span<const glm::vec3> poly, const glm::vec3& normal, int id)> f)
{
    za::SmallVector<glm::vec3, maxFaces> poly;
    forEachDrawn(lo,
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
                const float* v = b.corner(static_cast<za::SizeT>(s.firstedge + i));
                poly.pushBack(origin + geom::vec(v));
            }
            glm::vec3 n{s.plane->normal[0], s.plane->normal[1], s.plane->normal[2]};
            if (s.flags & SURF_PLANEBACK)
            {
                n = -n;
            }
            f({poly.data(), poly.size()}, n, id);
        }
    });
}

bool traceLine(const glm::vec3& start, const glm::vec3& end, glm::vec3& where, glm::vec3& normal, float& fraction)
{
    // Spatial-grid early reject via cells::brushIndex() (blocks() is O(1) per cell).
    if (!blocks(start, end, 0, false))
    {
        fraction = 1.f;
        return false;
    }
    bool hit        = false;
    fraction        = 1.f;
    glm::vec3 curLo = glm::min(start, end);
    glm::vec3 curHi = glm::max(start, end);
    forEachDrawn(curLo,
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

extern "C" qboolean VR_IsBrushGroup(const entity_t* e)
{
    return e && e->model && qvr::brushes::isGroup(e->model);
}
