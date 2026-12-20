#include "vr_playerhit_geometry.hpp"
#include "vr_mpavatar_cal.hpp"
#include "vr_units.hpp"
#include "vr_avatar.hpp"
#include "vr_hand.hpp"
#include "vr_region_shared.h"
#include <glm/geometric.hpp>
#include "vr_mpavatar.hpp"
#include "client.h"
#include "vr_seat.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
namespace qvr::playerhit
{
bool drawnBodyImpl(int num, const Pose& p, const glm::vec3& origin, avatar::Skeleton& k, glm::vec3& shift)
{
    if (static_cast<int>(vr_hit_player_shape.value) == 2)
    {
        return false; // (2: the layout from his avatar alone, as a server that draws no bodies has it)
    }
    // Another player's body as some seat here draws it, carried from where it was placed to where the server has him
    // (a lag-compensated shot moves him; the drawn copy is the client's lerped place).
    if (glm::vec3 placed; mpavatar::drawnBodyAnySeat(num, k, placed))
    {
        shift = origin - placed;
        return true;
    }
    // This game's own player's body (single player, a listen host's own: no copy draws it), carried from the eyes it
    // was posed under to his eyes on the server. (Splitscreen: each seat's player is a copy in the others' views.)
    if (cls.state == ca_connected && !cls.demoplayback && seat::inPlay() == 1 && num == cl.viewentity &&
        avatar::skeleton(k))
    {
        shift = origin + p.head - k.head;
        return true;
    }
    return false;
}

bool clientShape(int num, Shape& out)
{
    if (num <= 0 || num >= cl.num_entities || vr_hit_player_shape.value == 0.f)
        return false;
    const auto* a   = mpavatar::of(num);
    const auto* cal = mpavatar::calibrationOf(num);
    if (!a || !a->valid || (cal && !cal->v[mpavatar::calibration::calBody]))
        return false;
    Pose p;
    p.head = a->head;
    p.yaw  = a->body.valid ? a->body.yaw : a->headAngles[1];
    for (int h = 0; h < 2; h++)
    {
        p.hasHand[h] = a->hands[h].flags != 0;
        p.hand[h]    = a->hands[h].handOrigin;
    }
    p.prone           = (a->moves & mpavatar::avatarLying) != 0;
    p.lean            = a->body.valid ? a->body.leanHold : 0.f;
    p.m2w             = units::perMetre * mpavatar::calibration::bodyScale(cal, a->flat);
    const entity_t& e = cl_entities[num];
    const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
    build(p, origin, out);
    applyTolerance(out);
    return true;
}

} // namespace qvr::playerhit
