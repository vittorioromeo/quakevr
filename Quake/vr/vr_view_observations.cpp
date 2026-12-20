#include "vr_axestick.hpp"
#include "vr_bodycontact.hpp"
#include "vr_view_observations.hpp"
#include "vr_foegrab.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "vr_box3d.hpp"
#include "Zancle/Base/Strcmp.hpp"
namespace qvr::view::observations
{
float reach(int seat, int hand)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return -1.f;
    const progs::ServerVm vm;
    return box3d::ragdollHandReach(player, hand);
}
void weapons(za::FunctionRef<void(const Weapon&)> show)
{
    const progs::ServerVm vm;
    progs::forEachEdict(1,
                        [&](edict_t* ed)
    {
        if (!ed->v.modelindex || ZA_STRCMP(PR_GetString(ed->v.classname), "vr_ag_weapon") != 0)
            return;
        show(Weapon{NUM_FOR_EDICT(ed),
                    NUM_FOR_EDICT(PROG_TO_EDICT(ed->v.owner)),
                    PR_GetString(ed->v.model),
                    geom::vec(ed->v.origin),
                    geom::vec(ed->v.angles)});
    });
}
void contactDebug(const glm::vec3& eye, const glm::vec3& angles)
{
    axestick::debugDraw(eye, angles);
    bodycontact::meleeArcDraw(eye);
    bodycontact::aimConeDraw(eye);
    foegrab::neckDebugDraw(eye);
    foegrab::grabDebugDraw(eye);
}
extern constexpr Host operations{.reach = reach, .weapons = weapons, .contactDebug = contactDebug};
} // namespace qvr::view::observations
