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
namespace qvr::toolgun::local
{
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
