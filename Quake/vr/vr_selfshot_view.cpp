#include "vr_selfshot.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "render.h"
#include "client.h"
#include "glquake.h"
#include "vr_avatar.hpp"
#include "vr_flatplay.hpp"
#include "vr_geom_closest.hpp"
#include "vr_units.hpp"
#include "vr_view.hpp"

#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_seat_dispatch.hpp"
namespace qvr::selfshot
{

namespace
{
constexpr float chinUnderEyes = 6.f; // units: the torso's top below the eyes (the view's height) for your own shots
// Your own head for your own shots (metres): its middle this far behind the eyes and under them, its axis's half
// height, its radius (the front 0.5 cm ahead of the eyes; from 13 cm under them to 10.5 cm over).
constexpr float headBack       = 0.08f;
constexpr float headDown       = 0.02f;
constexpr float headHalfHeight = 0.04f;
constexpr float headRadius     = 0.085f;

} // namespace

Capsules build(entity_t* const own[3])
{
    Capsules        out;
    const glm::vec3 up{0.f, 0.f, 1.f};
    if (own[0])
    {
        const glm::vec3 pelvis{own[0]->origin[0], own[0]->origin[1], own[0]->origin[2]};
        out.pushBack({pelvis - up * 4.f, pelvis + up * 24.f, 7.5f, PartTorso});
        out.pushBack({pelvis - up * 30.f, pelvis - up * 4.f, 6.f, PartLegs});
    }
    for (int hand = 0; hand < 2; hand++) // (HAND_OFF 0, HAND_MAIN 1)
    {
        const int forearmPart = hand == 0 ? PartOffForearm : PartMainForearm;
        glm::vec3 wrist, dir;
        if (avatar::forearm(hand, wrist, dir))
        {
            avatar::ForearmFrame f;
            const float          len = avatar::forearmFrame(hand, 1.f, f) && f.length > 1.f ? f.length : 10.f;
            out.pushBack({wrist - dir * len, wrist, 2.3f, forearmPart});
            out.pushBack({wrist + dir * 1.f, wrist + dir * 5.5f, 3.2f, forearmPart + 1});
        }
        else if (own[1 + hand])
        {
            const glm::vec3 c{own[1 + hand]->origin[0], own[1 + hand]->origin[1], own[1 + hand]->origin[2]};
            out.pushBack({c, c, 3.5f, forearmPart + 1});
        }
    }
    return out;
}

Capsules buildCopy(entity_t* const copy[3])
{
    Capsules        out;
    const glm::vec3 up{0.f, 0.f, 1.f};
    if (copy[0])
    {
        const glm::vec3 pelvis = geom::vec(copy[0]->origin);
        out.pushBack({pelvis - up * 4.f, pelvis + up * 24.f, 7.5f, PartTorso});
        out.pushBack({pelvis - up * 30.f, pelvis - up * 4.f, 6.f, PartLegs});
    }
    for (int hand = 0; hand < 2; hand++)
    {
        if (const entity_t* h = copy[1 + hand])
        {
            const int part = hand == 0 ? PartOffForearm : PartMainForearm;
            vec3_t    a{-h->angles[0], h->angles[1], h->angles[2]}, f, r, u;
            AngleVectors(a, f, r, u);
            const glm::vec3 c = geom::vec(h->origin), fwd = geom::vec(f);
            out.pushBack({c - fwd * 12.f, c - fwd * 2.f, 2.3f, part});
            out.pushBack({c - fwd * 2.f, c + fwd * 3.f, 3.2f, part + 1});
        }
    }
    return out;
}

Capsules currentImpl()
{
    entity_t* own[3]{};
    view::woundTargets(own);
    Capsules caps = build(own);
    // The torso's top under the chin (the wounds' reaches round the head: an enemy's hit there is painted on the
    // body): your own shot at your face meets the head below, not the torso.
    const float chin = r_refdef.vieworg[2] - chinUnderEyes;
    for (Capsule& c : caps)
    {
        if (c.part == PartTorso && c.b.z + c.r > chin)
        {
            c.b.z = za::max(c.a.z, chin - c.r);
        }
    }
    // The head (his note vrstart_2026-11-08_17-01-11: you could not shoot yourself in the head): an upright capsule round
    // the skull, its middle headBack behind the eyes along where they look (level) and headDown under them, from the chin
    // to the crown; its front just ahead of the eyes, so a gun aimed ahead from the face never meets it, a muzzle at the
    // temple, under the chin or at the forehead does. The wounds' capsules (build) have none: no wound is painted there.
    const float     m2u = units::metresToUnits();
    const float     yaw = glm::radians(r_refdef.viewangles[YAW]);
    const glm::vec3 look{za::cos(yaw), za::sin(yaw), 0.f};
    const glm::vec3 eyes{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 middle = eyes - look * (headBack * m2u) - glm::vec3{0.f, 0.f, headDown * m2u};
    const glm::vec3 halfUp{0.f, 0.f, headHalfHeight * m2u};
    caps.pushBack({middle - halfUp, middle + halfUp, headRadius * m2u, PartHead});
    return caps;
}


bool headsetOwnerImpl(int seat, int entity)
{
    if (seat < 0 || cls.state != ca_connected || cls.demoplayback)
        return false;
    const auto ctx = seat::currentCtx({});
    return ctx.index() == seat && ctx.viewEntity() == entity && !flatplay::active();
}
} // namespace qvr::selfshot
