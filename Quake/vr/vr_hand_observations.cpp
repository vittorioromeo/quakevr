#include "vr_gadgetlock.hpp"
#include "vr_carry2h.hpp"
#include "vr_hand_observations.hpp"
#include "vr_progs.hpp"
#include "vr_box3d.hpp"
#include "vr_physics.hpp"
#include "vr_edictindex.hpp"
#include "vr_geom.hpp"
namespace qvr::handobs
{
bool resting(int seat, int num, int hand)
{
    auto* player = progs::loopbackPlayer(seat);
    auto* weapon = progs::edictAt(num);
    if (!player || !weapon)
        return false;
    progs::ServerVm vm;
    return physics::weaponOnHandOnly(weapon, player, hand);
}
bool body(int seat, int hand, box3d::RagdollHold& hold)
{
    const int slot = progs::clientSlot(progs::loopbackPlayer(seat));
    return slot >= 0 && box3d::ragdollHold(slot + 1, hand, hold);
}
bool drag(int seat, int hand, box3d::PropDragHold& hold)
{
    const int slot = progs::clientSlot(progs::loopbackPlayer(seat));
    return slot >= 0 && box3d::propDragHold(slot + 1, hand, hold);
}
bool transform(int num, glm::vec3& origin, glm::vec3& angles)
{
    const auto* e = progs::edictAt(num);
    if (!e)
        return false;
    origin = geom::vec(e->v.origin);
    angles = geom::vec(e->v.angles);
    return true;
}
int tug(int seat, int hand, int limb, glm::vec3& point, glm::vec3& origin, glm::vec3& angles)
{
    const int slot    = progs::clientSlot(progs::loopbackPlayer(seat));
    auto*     subject = progs::edictAt(limb);
    if (slot < 0 || !subject)
        return 0;
    progs::ServerVm vm;
    const int       field = progs::fields().vr_ag_prop;
    if (field < 0)
        return 0;
    const int prop = NUM_FOR_EDICT(PROG_TO_EDICT(progs::fieldInt(subject, field)));
    return transform(prop, origin, angles) && box3d::ragdollHoldPoint(slot + 1, hand, point) ? prop : 0;
}
bool skewerPoint(int num, glm::vec3& point, glm::vec3& origin, glm::vec3& angles)
{
    if (!transform(num, origin, angles))
        return false;
    progs::ServerVm vm;
    const auto&     f = progs::fields();
    if (f.vr_skewer_gripd < 0 || f.vr_skewer_c < 0)
        return false;
    auto* ed = EDICT_NUM(num);
    point    = progs::fieldVec(ed, f.vr_skewer_c) + progs::fieldVec(ed, f.vr_skewer_gripd);
    return true;
}
[[nodiscard]] int skewerGripped(int seat, int hand)
{
    const int      on     = progs::fields().vr_skewer_p;
    const int      grip   = progs::fields().vr_skewer_grip;
    edict_t* const player = progs::loopbackPlayer(seat);
    if (on < 0 || grip < 0 || !player || !sv.active)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const int             mine = EDICT_TO_PROG(player);
    // (the gripped ones only: the edict index's .vr_skewer_grip, the edicts it is not 0 on)
    for (int i = edictindex::nextNonzero(svs.maxclients, grip); i > 0; i = edictindex::nextNonzero(i, grip))
    {
        edict_t* const e = EDICT_NUM(i);
        if (!e->free && progs::fieldInt(e, on) == mine && progs::fieldFloatOr(e, grip, 0.f) == static_cast<float>(hand + 1))
        {
            return i;
        }
    }
    return 0;
}
extern constexpr Queries queries{.sameHold        = gadgetlock::hostedHold,
                                 .pressOffset     = box3d::pressOffset,
                                 .resting         = resting,
                                 .body            = body,
                                 .drag            = drag,
                                 .transform       = transform,
                                 .tug             = tug,
                                 .skewerGripped   = skewerGripped,
                                 .skewerPoint     = skewerPoint,
                                 .reachesSkewered = carry2h::reachesSkewered};
} // namespace qvr::handobs
