// vr_agcam.cpp -- vr_agcam: a flat-screen debug camera round the nearest armed humanoid, to look at its poses and its
// attacks from any side while it fights you (Debug > Armed Humanoids; Misc/quakevr/agcam_strip.py's strips). It turns
// with the humanoid: vr_agcam_yaw 0 its front, 90 its left, 180 its back, -90 its right.

#include "client.h"
#include "cmd.h"
#include "vr_agcam.hpp"
#include "vr_arm_models.hpp"
#include "vr_flatplay.hpp"
#include "vr_flycam.hpp"
#include "vr_seat_ctx.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "vr_ragdoll.hpp"
#include "vr_rig2.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace qvr::agcam
{
namespace
{
[[nodiscard]] bool armed(const SeatCtx& ctx, int i)
{
    const entity_t& e = ctx.entities()[i];
    // (while a frame draws, its model is its copy on the authored rig: rig2::swapModels)
    // (... and a downed one's its ragdoll's)
    const qmodel_t* rag    = ragdoll::sourceModel(&e);
    const qmodel_t* source = rag ? rag : rig2::sourceModel(&e);
    const qmodel_t* m      = source ? source : e.model;
    return m && e.msgtime == ctx.client().mtime[0] && hitreact_detail::armedRigOf(m);
}

// The nearest to `eye`, or the `nth` of them (1 the first; by their entity numbers).
[[nodiscard]] int find(const SeatCtx& ctx, const float* eye, int nth)
{
    int       best  = 0;
    float     least = 1e9f;
    const int count = ctx.client().num_entities;
    for (int i = 1; i < count; i++)
    {
        if (!armed(ctx, i))
        {
            continue;
        }
        if (nth > 0 && --nth == 0)
        {
            return i;
        }
        const float* o = ctx.entities()[i].origin;
        const float  d = glm::length(glm::vec3{o[0] - eye[0], o[1] - eye[1], o[2] - eye[2]});
        if (d < least)
        {
            least = d;
            best  = i;
        }
    }
    return best;
}
} // namespace

bool view(const SeatCtx& ctx, float* eye, float* angles)
{
    if (!flatplay::active() || !ctx.hasWorld())
    {
        return false;
    }
    const int asked = static_cast<int>(vr_agcam_ent.value);
    const int ent   = asked > 0 && asked < ctx.client().num_entities && ctx.entities()[asked].model
                          ? asked
                          : find(ctx, eye, -asked);
    if (ent <= 0)
    {
        return false;
    }
    // (the frame drawn before this one: a script's "wait" goes by the server's ticks, not by these)
    if (vr_agcam_film.value != 0.f)
    {
        Cmd_ExecuteString("screenshot jpg 95", src_command);
    }
    const entity_t& e     = ctx.entities()[ent];
    const float     yaw   = glm::radians((vr_agcam_fixed.value != 0.f ? 0.f : e.angles[YAW]) + vr_agcam_yaw.value);
    const glm::vec3 focus = glm::vec3{e.origin[0], e.origin[1], e.origin[2] + vr_agcam_look.value};
    const glm::vec3 at    = focus + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * vr_agcam_dist.value +
                            glm::vec3{0.f, 0.f, vr_agcam_height.value};
    const glm::vec3 look  = focus - at;
    for (int i = 0; i < 3; i++)
    {
        eye[i] = at[i];
    }
    angles[PITCH] = glm::degrees(za::atan2(-look.z, glm::length(glm::vec2{look.x, look.y})));
    angles[YAW]   = glm::degrees(za::atan2(look.y, look.x));
    angles[ROLL]  = 0.f;
    flycam::borrowView();
    return true;
}
} // namespace qvr::agcam
