// Shared by server collision, prediction, lighting and liquid propagation.
#include "q_types.h"
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "world.h"
#include "vr_brush_clip.h"
#include "vr_brush_query_internal.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "vr_brush_materials.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Swap.hpp"
#include <stdlib.h>

namespace qvr::brushes
{
namespace detail
{
// The writer detaches model data before clearing entries. Revision counters
// survive that reset so consumers cannot mistake a new world for the old one.
mem::Cache<LiveBrushes> liveBrushes{"live brushes", mem::Never};
// geomodcap2: the group whose model's name it is (`*qvrgroup/<n>`), null: none.
[[nodiscard]] Group* groupFromName(const char* name)
{
    const za::SizeT n = ZA_STRLEN(groupPrefix);
    if (!name || ZA_STRNCMP(name, groupPrefix, n) != 0)
    {
        return nullptr;
    }
    const int k = atoi(name + n) - 1;
    return groupAt(k);
}

[[nodiscard]] Group* groupOf(const qmodel_t* model)
{
    Group* g = model && model->brush_kind == MOD_BRUSH_RUNTIME_GROUP ? groupAt(model->brush_id) : nullptr;
    return g && g->model == model ? g : nullptr;
}

} // namespace detail
using namespace detail;

bool modelOf(int id, qmodel_t*& model, glm::vec3& origin)
{
    const Entry* e = entryOf(id);
    if (!e || !e->model || !e->built)
    {
        return false;
    }
    model  = e->model;
    origin = e->built->origin;
    return true;
}

za::U32 editSerial()
{
    return liveBrushes.revisions;
}

const Brush* find(int id)
{
    const Entry* e = entryOf(id);
    return e ? &e->brush : nullptr;
}

const Brush* findWithBounds(int id, glm::dvec3& lo, glm::dvec3& hi)
{
    const Entry* e = entryOf(id);
    if (!e)
        return nullptr;
    // Each entry owns its build, even inside a group. A swap or edit replaces the build along with the brush.
    if (!e->built || e->built->surfaces.empty())
        return bounds(e->brush, lo, hi) ? &e->brush : nullptr;
    lo = e->built->worldLo;
    hi = e->built->worldHi;
    return hi.x - lo.x >= minExtent && hi.y - lo.y >= minExtent && hi.z - lo.z >= minExtent ? &e->brush : nullptr;
}

int count()
{
    int n = 0;
    for (const auto& e : liveBrushes.entries)
    {
        n += e ? 1 : 0;
    }
    return n;
}

void forEach(za::FunctionRef<void(const Brush&)> f)
{
    for (const auto& e : liveBrushes.entries)
    {
        if (e)
        {
            f(e->brush);
        }
    }
}

// The models.

bool isGroup(const qmodel_t* model)
{
    return groupOf(model) != nullptr;
}

za::U32 revision(const qmodel_t* model)
{
    if (!isRuntime(model))
    {
        return 0;
    }
    if (const Group* g = groupOf(model))
    {
        return g->revision;
    }
    const Entry* e = entryOf(model->brush_kind == MOD_BRUSH_RUNTIME ? model->brush_id : 0);
    return e && e->model == model ? e->revision : 0u;
}

namespace
{
void clearTrace(const glm::vec3& end, trace_t& trace)
{
    ZA_MEMSET(&trace, 0, sizeof(trace));
    trace.fraction = 1.f;
    trace.inopen   = true;
    VectorCopy(end, trace.endpos);
}

// clipBox's against one brush's planes (model space) and its bevels: hulls 1 and 2's before they were pushed out.
// crouchfps: a line (no box: `mins` and `maxs` 0) takes each plane's distance as it is (the box's share of it is 0),
// and the planes are left once the move is known to miss (outside at its start, and in past a plane only after it is
// out past another: nothing a later plane says changes that). A line near a crater met a dozen of its parts' boxes
// and read every plane of each, 250 a line, to find it met one or none.
bool clipConvex(za::Span<const glm::vec4> planes,
                const glm::vec3&          start,
                const glm::vec3&          mins,
                const glm::vec3&          maxs,
                const glm::vec3&          end,
                trace_t&                  trace)
{
    clearTrace(end, trace);
    float      enter = -1.f, leave = 1.f;
    int        lead     = -1;
    bool       startOut = false, getOut = false;
    const bool line = mins == glm::vec3{0.f} && maxs == glm::vec3{0.f};
    for (za::SizeT i = 0; i < planes.size(); i++)
    {
        const glm::vec3 n{planes[i]};
        float           dist = planes[i].w;
        if (!line)
        {
            glm::vec3 ofs;
            for (int k = 0; k < 3; k++)
            {
                ofs[k] = n[k] < 0.f ? maxs[k] : mins[k];
            }
            dist = planes[i].w - glm::dot(ofs, n);
        }
        const float d1 = glm::dot(start, n) - dist, d2 = glm::dot(end, n) - dist;
        if (d2 > 0.f)
        {
            getOut = true;
        }
        if (d1 > 0.f)
        {
            startOut = true;
        }
        if (d1 > 0.f && d2 >= d1)
        {
            return true; // (wholly in front of a plane: never in it)
        }
        if (d1 <= 0.f && d2 <= 0.f)
        {
            continue;
        }
        if (d1 > d2)
        {
            const float f = (d1 - distEpsilon) / (d1 - d2);
            if (f > enter)
            {
                enter = f;
                lead  = static_cast<int>(i);
            }
        }
        else
        {
            const float f = (d1 + distEpsilon) / (d1 - d2);
            leave         = za::min(leave, f);
        }
        if (startOut && enter >= leave)
        {
            return true; // (a miss: `enter` only grows from here and `leave` only shrinks)
        }
    }
    if (!startOut)
    {
        trace.startsolid = true;
        trace.allsolid   = !getOut;
        trace.inopen     = !trace.allsolid;
        if (trace.allsolid)
        {
            return true;
        }
        // (starting in it, getting out: Quake's trace from within a solid goes on to the end)
        return true;
    }
    if (enter < leave && enter > -1.f && lead >= 0)
    {
        const float f  = za::max(enter, 0.f);
        trace.fraction = f;
        for (int k = 0; k < 3; k++)
        {
            trace.endpos[k] = start[k] + f * (end[k] - start[k]);
        }
        const glm::vec3 n{planes[static_cast<za::SizeT>(lead)]};
        glm::vec3       ofs;
        for (int k = 0; k < 3; k++)
        {
            ofs[k] = n[k] < 0.f ? maxs[k] : mins[k];
        }
        VectorCopy(n, trace.plane.normal);
        trace.plane.dist = planes[static_cast<za::SizeT>(lead)].w - glm::dot(ofs, n);
    }
    return true;
}
} // namespace

bool clipBox(const qmodel_t*  model,
             const glm::vec3& start,
             const glm::vec3& mins,
             const glm::vec3& maxs,
             const glm::vec3& end,
             trace_t&         trace)
{
    const Group* const g = groupOf(model); // (a group's model is a runtime one: no second look at its name)
    if (!g && !isRuntime(model))
    {
        return false;
    }
    clearTrace(end, trace);
    if (g) // (geomodcap2: its pieces' each, the nearest hit kept)
    {
        // geomoddraw: only the parts whose box the swept box meets (the parts tree: a crater's hundreds of pieces
        // were each clipped by every trace near the cell)
        if (g->partNodes.empty())
        {
            return true;
        }
        const glm::vec3 d = end - start;
        int             stack[64];
        int             top = 0;
        stack[top++]        = 0;
        while (top > 0)
        {
            const Group::PartNode& n = g->partNodes[static_cast<za::SizeT>(stack[--top])];
            // (the node's box grown by the moving box and a unit, against the segment: slabs)
            const glm::vec3 lo = n.lo - maxs - 1.f, hi = n.hi - mins + 1.f;
            float           t0 = 0.f, t1 = 1.f;
            bool            meets = true;
            for (int k = 0; k < 3 && meets; k++)
            {
                if (d[k] > -1e-6f && d[k] < 1e-6f)
                {
                    meets = start[k] >= lo[k] && start[k] <= hi[k];
                    continue;
                }
                float a = (lo[k] - start[k]) / d[k], b = (hi[k] - start[k]) / d[k];
                if (a > b)
                {
                    za::genericSwap(a, b);
                }
                t0    = za::max(t0, a);
                t1    = za::min(t1, b);
                meets = t0 <= t1;
            }
            if (!meets)
            {
                continue;
            }
            if (n.child[0] >= 0 && top + 2 <= 64)
            {
                stack[top++] = n.child[0];
                stack[top++] = n.child[1];
                continue;
            }
            for (int i = n.first; i < n.first + n.count; i++)
            {
                const Entry* e = entryOf(g->partOrder[static_cast<za::SizeT>(i)]);
                if (!e || !e->built || e->built->clipnodes[1].empty())
                {
                    continue;
                }
                trace_t t;
                (void)clipConvex(e->built->clipPlanes, start, mins, maxs, end, t);
                if (t.allsolid)
                {
                    trace = t;
                    return true;
                }
                const bool startsolid = trace.startsolid || t.startsolid;
                if (t.fraction < trace.fraction || (mins.x < maxs.x && VR_PreferBrushPlane(&t, &trace)))
                {
                    trace = t;
                }
                trace.startsolid = startsolid;
            }
        }
        return true;
    }
    const Entry* e = entryOf(model->brush_kind == MOD_BRUSH_RUNTIME ? model->brush_id : 0);
    if (!e || e->model != model || !e->built || e->built->clipnodes[1].empty())
    {
        return true; // (nothing solid)
    }
    return clipConvex(e->built->clipPlanes, start, mins, maxs, end, trace);
}

} // namespace qvr::brushes
