#include "vr_selfshot_geometry.hpp"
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
#include "vr_view.hpp"

#include "vr_seat_dispatch.hpp"
namespace qvr::selfshot
{

Capsules build(entity_t* const own[3])
{
    Capsules out;
    if (own[0])
    {
        const glm::vec3 pelvis{own[0]->origin[0], own[0]->origin[1], own[0]->origin[2]};
        appendBody(out, pelvis);
    }
    for (int hand = 0; hand < 2; hand++) // (HAND_OFF 0, HAND_MAIN 1)
    {
        const int forearmPart = hand == 0 ? PartOffForearm : PartMainForearm;
        glm::vec3 wrist, dir;
        if (avatar::forearm(hand, wrist, dir))
        {
            avatar::ForearmFrame f;
            const float          len = avatar::forearmFrame(hand, 1.f, f) && f.length > 1.f ? f.length : 10.f;
            appendArm(out, hand, wrist, dir, len);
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
    Capsules out;
    if (copy[0])
    {
        const glm::vec3 pelvis = geom::vec(copy[0]->origin);
        appendBody(out, pelvis);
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
    appendHead(caps, geom::vec(r_refdef.vieworg), r_refdef.viewangles[YAW]);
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
