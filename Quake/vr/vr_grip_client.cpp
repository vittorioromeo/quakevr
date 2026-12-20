#include "vr_local_pose.hpp"
#include "vr_grip.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_svstatus.hpp"
#include "vr_held_hosted.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_handrig.hpp"
#include "vr_seat.hpp"
#include "vr_clientprefs.hpp"
#include "vr_view.hpp"
#include "console.h"

namespace qvr::grip
{
namespace
{
// A seat's hands' frames as its client measured them (phase 4b)
struct GripSeat
{
    HandFrame                  frames[2];
    gripfit::PlayerRig         rigs[2];
    za::Vector<glm::vec4>      points;
    za::Vector<view::HandPart> parts;
};

// splitscreen (SPLITSCREEN.md, phase 4b): the current seat's (seat::Part::Grip)
[[nodiscard]] GripSeat& gs()
{
    return seat::part<GripSeat>(seat::current(), seat::Part::Grip);
}

} // namespace
void setHandFrame(int hand, const HandFrame& f)
{
    if (hand == 0 || hand == 1)
    {
        gs().frames[hand] = f;
        if (const int own = clientprefs::ownSlot(); own >= 0)
        {
            clientprefs::localReceiver().frame(own, hand, f); // (hosting: into its own player's slot, as a remote player's message does)
        }
    }
}

HandFrame ownFrame(int hand)
{
    return hand == 0 || hand == 1 ? gs().frames[hand] : HandFrame{};
}

HandFrame handFrame(int hand, bool left, bool local)
{
    if (local && (hand == 0 || hand == 1) && gs().frames[hand].measured)
    {
        return gs().frames[hand];
    }
    return defaultFrame(left);
}

} // namespace qvr::grip

namespace qvr::gripfit
{
static_assert(rigFingers == handrig::FingerCount);
void setHandRig(int hand, const glm::mat4* rigToHand, const handrig::Pose& pose)
{
    if (hand != 0 && hand != 1)
        return;
    auto& rig = grip::gs().rigs[hand];
    rig.valid = rigToHand != nullptr;
    if (rig.valid)
    {
        rig.rigToHand = *rigToHand;
        for (int i = 0; i < rigFingers; ++i)
            rig.shift[i] = pose.shift[i];
    }
    else
        rig = PlayerRig{};
    if (const int own = clientprefs::ownSlot(); own >= 0)
        clientprefs::localReceiver().rig(own, hand, rig);
}
PlayerRig ownRig(int hand)
{
    return hand == 0 || hand == 1 ? grip::gs().rigs[hand] : PlayerRig{};
}
bool drawnOverlap(int hand, DrawnOverlap& out)
{
    out           = {};
    const int num = held::heldEntity(hand);
    auto&     d   = grip::gs();
    return num > 0 && svstatus::local().active && view::drawnHandSurface(hand, d.points, &d.parts) &&
           localpose::host().carry.overlap(num, d.points, d.parts, out);
}
void drawn_f()
{
    for (int hand = 1; hand >= 0; hand--)
    {
        DrawnOverlap o;
        if (!drawnOverlap(hand, o))
        {
            continue;
        }
        const auto line = [](const char* what, const DrawnOverlap::Part& p)
        {
            Con_Printf("  %s: %d of %d points in, deepest %.2f cm, total %.1f cm\n", what, p.inside, p.points, p.deepest, p.sum);
        };
        Con_Printf("vr_grip_fit_drawn: %s hand, entity %d, the drawn hand in its shape (hulls out to the model):\n",
                   hand ? "main" : "off",
                   o.num);
        line("hand (palm, back, knuckles)", o.body);
        line("fingers and thumb", o.fingers);
    }
}

} // namespace qvr::gripfit
