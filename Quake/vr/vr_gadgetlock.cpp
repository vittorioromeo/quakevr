#include "vr_hand_observations.hpp"
#include "vr_pose_hosts.hpp"
#include "vr_netragdoll.hpp"
#include "vr_svstatus.hpp"
// vr_gadgetlock.cpp -- the wrist gadget locked while both hands hold one thing (vr_gadgetlock.hpp).

#include "vr_seat_dispatch.hpp"
#include "vr_gadgetlock.hpp"
#include "vr_hand.hpp"
#include "vr_axestick.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "progs.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "vr_foegrab.hpp"
#include "vr_protocol.hpp"
#include "vr_twohand.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::gadgetlock
{
namespace
{

struct GadgetlockState
{
    int         frame         = -1;      // host_framecount it was last worked out on
    bool        locked        = false;   // ... and the answer
    double      heldAt        = -1e9;    // realtime both hands last held one thing
    const char* what          = nullptr; // what (bothHold) on that frame
    const char* printed       = nullptr; // ... on the frame before (vr_debug_*: changes printed only)
    bool        printedLocked = false;   // ... and whether it was locked then
};
seat::PerSeat<GadgetlockState, seat::Lifetime::Client, seat::Replication::Local> locks{"gadget lock"};

[[nodiscard]] bool debugging()
{
    return vr_debug_bullettime.value != 0.f || vr_debug_gadget_button.value != 0.f;
}

} // namespace

const char* bothHold()
{
    using namespace protocol;
    for (int h = 0; h < 2; h++)
    {
        // (The other hand on a foregrip or another hotspot, a free grip, a blade grip, a cup: as it holds now, not
        // eased out as bullet time's twoHanded is; the grace is the lock's own.)
        if (twohand::helping(h))
        {
            return "one weapon two-handed";
        }
    }
    const auto& stats   = cl.stats;
    const int   carried = stats[STAT_QVR_CARRYMAIN];
    if (carried > 0 && carried == stats[STAT_QVR_CARRYOFF])
    {
        return "the same prop";
    }
    const int bladeMain = axestick::heldEnt(HAND_MAIN); // (the blade's entity: vr_axestick.cpp calcStats)
    if (bladeMain > 0 && bladeMain == axestick::heldEnt(HAND_OFF))
    {
        return "the same embedded blade";
    }
    const int seat = CL_SeatIndex();
    if (svstatus::local().active)
        return localpose::host().hands.sameHold(seat, foegrab::holding(0) && foegrab::holding(1));

    if (stats[STAT_QVR_FOEGRAB] & foeGrabSameEnemy)
        return "the same enemy";
    const int body = netrag::heldBody(seat, 0);
    return body > 0 && body == netrag::heldBody(seat, 1) ? "the same body" : nullptr;
}

bool locked()
{
    auto& state = locks.get(seat::currentCtx({}));
    if (state.frame == host_framecount)
    {
        return state.locked;
    }
    state.frame   = host_framecount;
    const bool on = cls.state == ca_connected && cls.signon == SIGNONS;
    state.what    = on ? bothHold() : nullptr;
    if (state.what)
    {
        state.heldAt = realtime;
    }
    const double grace = static_cast<double>(za::max(0.f, vr_gadget_lock_grace.value));
    state.locked       = on && (state.what || realtime - state.heldAt < grace);
    if (debugging())
    {
        if (state.what && state.what != state.printed)
        {
            Con_Printf("gadget lock: on (both hands hold %s)\n", state.what);
        }
        else if (!state.what && state.printed && state.locked)
        {
            Con_Printf("gadget lock: let go, %.2f s grace\n", grace);
        }
        else if (!state.locked && state.printedLocked)
        {
            Con_Printf("gadget lock: off\n");
        }
    }
    state.printed       = state.what;
    state.printedLocked = state.locked;
    return state.locked;
}

} // namespace qvr::gadgetlock
