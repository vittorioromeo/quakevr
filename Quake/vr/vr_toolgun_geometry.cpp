#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "gl_model.h"
#include "world.h"
#include "vr_brushes.hpp"
#include "vr_api_render.h"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_toolgun_geometry.hpp"
#include "vr_held.hpp"
#include "vr_geom.hpp"
namespace qvr::toolgun::local
{
void scaledBox(const PropRead& p, PropBox& g)
{
    const qmodel_t* m = p.model;
    const glm::vec3 k = p.scale, o = p.scaleOrigin;
    const glm::vec3 lo = o + (geom::vec(m->mins) - o) * k;
    const glm::vec3 hi = o + (geom::vec(m->maxs) - o) * k;
    g.axes             = held::axesFromAngles(&p.angles[0], m->type == mod_brush);
    g.half             = (hi - lo) * 0.5f;
    g.centre           = p.origin + g.axes * ((lo + hi) * 0.5f);
}

// Handle `h`'s way from the centre (unit, world) and its point.
[[nodiscard]] glm::vec3 handleLocal(int h)
{
    if (h < 6)
    {
        glm::vec3 v{0.f};
        v[h / 2] = (h & 1) ? 1.f : -1.f;
        return v;
    }
    const int c = h - 6;
    return glm::vec3{(c & 1) ? 1.f : -1.f, (c & 2) ? 1.f : -1.f, (c & 4) ? 1.f : -1.f};
}

[[nodiscard]] glm::vec3 handlePoint(const PropBox& g, int h)
{
    return g.centre + g.axes * (handleLocal(h) * g.half);
}

// Where the ray `from` + t `dir` (unit) enters the box lo..hi (t >= 0), and the box's face it enters by (its normal).
[[nodiscard]] bool rayBox(const glm::vec3& from,
                          const glm::vec3& dir,
                          const glm::vec3& lo,
                          const glm::vec3& hi,
                          float&           t,
                          glm::vec3*       normal)
{
    float enter = 0.f, leave = 1e30f;
    int   axis = -1;
    for (int k = 0; k < 3; k++)
    {
        if (za::fabs(dir[k]) < 1e-6f)
        {
            if (from[k] < lo[k] || from[k] > hi[k])
            {
                return false;
            }
            continue;
        }
        float a = (lo[k] - from[k]) / dir[k], b = (hi[k] - from[k]) / dir[k];
        if (a > b)
        {
            const float c = a;
            a             = b;
            b             = c;
        }
        if (a > enter)
        {
            enter = a;
            axis  = k;
        }
        leave = za::min(leave, b);
        if (enter > leave)
        {
            return false;
        }
    }
    t = enter;
    if (normal)
    {
        *normal = glm::vec3{0.f};
        if (axis >= 0)
        {
            (*normal)[axis] = dir[axis] > 0.f ? -1.f : 1.f;
        }
    }
    return true;
}

// (geomodtraces) Where the aim (`from`, unit `dir`, within `range`) meets a game-made brush model placed at `origin` by
// its own shape: the carved world's pieces (a cell's group of them is one entity, its box the whole cell's: across the
// hole), a brush tool's brush. Its box stood in the hole: the spawn tool's ghost stopped where the wall had been.
// Nothing when it is no such model (its box, as ever); -1 when the line misses it.
[[nodiscard]] za::Optional<float> runtimeShapeHit(
    const qmodel_t*  model,
    const glm::vec3& origin,
    const glm::vec3& from,
    const glm::vec3& dir,
    float            range)
{
    if (!model || model->type != mod_brush || !VR_IsRuntimeBrushModel(model))
    {
        return za::nullOpt;
    }
    trace_t tr;
    if (!brushes::clipBox(model, from - origin, glm::vec3{0.f}, glm::vec3{0.f}, from + dir * range - origin, tr))
    {
        return za::nullOpt;
    }
    return za::makeOptional(tr.fraction < 1.f && !tr.startsolid ? tr.fraction * range : -1.f);
}

} // namespace qvr::toolgun::local
