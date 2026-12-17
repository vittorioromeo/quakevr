#include "vr_model_observations.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "client.h"
#include "vr_api_render.h"
#include "vr_hitreact.hpp"
#include "vr_seat_dispatch.hpp"
namespace qvr::modelobs
{
bool stepImpl(int num, float frameLength, Step& out)
{
    const auto ctx = seat::currentCtx({});
    if (!ctx.entities() || num <= 0 || num >= ctx.client().num_entities)
        return false;
    const auto& d = ctx.entities()[num];
    if (ctx.client().time - d.lerpstart > 2.0 * frameLength)
        return false;
    out = {d.previouspose, d.currentpose, ctx.client().time, d.lerpstart, static_cast<float>(d.lerptime)};
    return true;
}
bool reactingImpl(int num)
{
    const auto ctx = seat::currentCtx({});
    return ctx.entities() && num > 0 && num < ctx.client().num_entities && hitreact::reacting(&ctx.entities()[num]);
}
namespace
{
[[nodiscard]] const entity_t* modelEntity(int k, int monster)
{
    const auto ctx = seat::currentCtx({});
    if (!ctx.entities())
        return nullptr;
    if (k == 0)
    {
        return monster > 0 && monster < ctx.client().num_entities ? &ctx.entities()[monster] : nullptr;
    }
    if (k == 1)
    {
        return &ctx.client().viewent;
    }
    return ctx.client().viewentity > 0 && ctx.client().viewentity < ctx.client().num_entities
               ? &ctx.entities()[ctx.client().viewentity]
               : nullptr;
}

} // namespace
bool modelLight(int k, int monster, glm::vec3& out)
{
    const entity_t* e = modelEntity(k, monster);
    float           v[3];
    if (!e || !e->model || !VR_ModelLightGrid(e, v))
    {
        return false;
    }
    out = glm::vec3{v[0], v[1], v[2]};
    return true;
}

} // namespace qvr::modelobs
