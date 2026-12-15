#include "vr_walljump.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "q_defs.h"
#include "cvar_type.h"
#include "cvars/vr_cvars_misc_w.hpp"
#include "tunables/vr_tunables_walljump.hpp"
#include "common.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::walljump
{
Tuning tuning()
{
    Tuning t;
    t.on          = vr_walljump.value != 0.f;
    t.window      = za::clamp(vr_walljump_window.value, 0.f, 1.f);
    t.reach       = za::clamp(vr_walljump_reach.value, 0.f, 64.f);
    t.cooldown    = za::clamp(vr_walljump_cooldown.value, 0.f, 5.f);
    t.most        = static_cast<int>(za::clamp(vr_walljump_max.value, 0.f, 20.f));
    t.sameWall    = za::clamp(vr_walljump_same_wall.value, 0.f, 180.f);
    t.restitution = za::clamp(vr_walljump_restitution.value, 0.f, 2.f);
    t.keep        = za::clamp(vr_walljump_keep.value, 0.f, 2.f);
    t.minSpeed    = za::clamp(vr_walljump_min_speed.value, 0.f, 1000.f);
    t.maxSpeed    = za::clamp(vr_walljump_max_speed.value, 0.f, 2000.f);
    t.bank        = za::clamp(vr_walljump_bank.value, 0.f, 4.f);
    t.wish        = za::clamp(vr_walljump_wish.value, 0.f, 4.f);
    t.look        = za::clamp(vr_walljump_look.value, 0.f, 4.f);
    t.minOut      = za::clamp(vr_walljump_min_out.value, 0.f, 1.f);
    t.outSpeed    = za::clamp(vr_walljump_out_speed.value, 0.f, 1000.f);
    t.ledge       = za::clamp(vr_walljump_ledge.value, 0.f, 128.f);
    t.propLedge   = za::clamp(vr_walljump_prop_ledge.value, 0.f, 128.f);
    t.grace       = za::clamp(vr_walljump_grace.value, 0.f, 5.f);
    t.up          = za::clamp(vr_walljump_up.value, 0.f, 1000.f);
    t.stamina     = za::clamp(vr_walljump_stamina.value, 0.f, 200.f);
    return t;
}

void bankShot(const Tuning& t, const float* inVel, const float* n, const float* wish, const float* look, float* out)
{
    const glm::vec2 v{inVel[0], inVel[1]}, nn{n[0], n[1]};
    // The bounce: the part into the wall turned out times the restitution, the part along it kept.
    const float     into    = za::min(glm::dot(v, nn), 0.f);
    const glm::vec2 bounced = v - (1.f + t.restitution) * into * nn;
    const float     len     = glm::length(bounced);
    glm::vec2       d       = (len > 1.f ? bounced / len : nn) * t.bank + glm::vec2{wish[0], wish[1]} * t.wish +
                              glm::vec2{look[0], look[1]} * t.look;
    const float     dl      = glm::length(d);
    d                       = dl > 1e-4f ? d / dl : nn;
    // At least minOut of it off the wall.
    const float least = za::clamp(t.minOut, 0.f, 1.f);
    const float off   = glm::dot(d, nn);
    if (off < least)
    {
        const glm::vec2 along = d - off * nn;
        const float     al    = glm::length(along);
        d                     = al > 1e-4f ? nn * least + along / al * za::sqrt(1.f - least * least) : nn;
    }
    const float speed = za::clamp(glm::length(v) * t.keep, t.minSpeed, za::max(t.minSpeed, t.maxSpeed));
    glm::vec2   o     = d * speed;
    // (walljump3) At least outSpeed straight off the wall (a jump straight up into it, or a slow drift along it, still
    // pushes him off: never a second jump straight up), the part along it cut back to keep within the most.
    const float outSpeed = za::max(0.f, t.outSpeed);
    const float offNow   = glm::dot(o, nn);
    if (offNow < outSpeed)
    {
        const glm::vec2 along = o - offNow * nn;
        const float     most  = za::max(za::max(t.minSpeed, t.maxSpeed), outSpeed);
        const float     al    = glm::length(along);
        const float     room  = za::sqrt(za::max(0.f, most * most - outSpeed * outSpeed));
        o                     = nn * outSpeed + (al > room && al > 1e-4f ? along * (room / al) : along);
    }
    out[0] = o.x;
    out[1] = o.y;
}

void hold(State& w, bool jump, const Tuning& t)
{
    w.jumpWas  = jump;
    w.used     = 0;
    w.pressAgo = w.wallAgo = never;
    w.cooldown             = za::max(w.cooldown, za::max(0.f, t.grace));
}

void keepOff(const State& w, float* wishvel)
{
    if (w.used <= 0 || w.cooldown <= 0.f) // (hold() gives the count back: its grace is no wall jump's)
    {
        return;
    }
    const float into = wishvel[0] * w.lastNormal[0] + wishvel[1] * w.lastNormal[1];
    if (into < 0.f)
    {
        wishvel[0] -= into * w.lastNormal[0];
        wishvel[1] -= into * w.lastNormal[1];
    }
}

} // namespace qvr::walljump
