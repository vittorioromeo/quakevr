// vr_flathand.cpp -- see vr_flathand.hpp.

#include "vr_seat_dispatch.hpp"
#include "vr_flathand.hpp"
#include "vr_hand.hpp"

#include "vr_fgfx.hpp"
#include "vr_flashlight.hpp"
#include "vr_lighter.hpp"
#include "vr_flatattach.hpp"
#include "vr_flatfgrab.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswap.hpp"
#include "vr_held.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"

#include "client.h"
#include "host.h"
#include "tunables/vr_tunables_flat.hpp"
#include "Zancle/Math/Clamp.hpp"

namespace
{

// Each user's hand (-1: none), as its pose last said (hold).
static_assert(static_cast<int>(qvr::flathand::User::Count) == 4, "a user's hand starts at -1: one entry each below");
struct FlatHandState
{
    int    hand[static_cast<int>(qvr::flathand::User::Count)]{-1, -1, -1, -1};
    bool   returning[static_cast<int>(qvr::flathand::User::Count)]{}; // ... easing out, handing it back (not busy)
    double waitFrom[2]{-1.0, -1.0}; // cl.time a pose easing out of each hand began waiting for its grip (gripTakesBack)
    double waitLast[2]{-1.0, -1.0}; // ... and last asked
    int    waitFrame[2]{-2, -2};    // ... the host frame it was last asked in (host_framecount)
};
qvr::seat::PerSeat<FlatHandState, qvr::seat::Lifetime::Client, qvr::seat::Replication::Local> handStates{"flat hand users"};
FlatHandState& state(double* now = nullptr)
{
    const auto ctx = qvr::seat::currentCtx({});
    if (now)
        *now = ctx.client().time;
    return handStates.get(ctx);
}

[[nodiscard]] bool takenByOther(qvr::flathand::User user, int h)
{
    auto& fh = state();
    for (int u = 0; u < static_cast<int>(qvr::flathand::User::Count); u++)
    {
        if (u != static_cast<int>(user) && fh.hand[u] == h)
        {
            return true;
        }
    }
    return false;
}

// A move of the flat mode's own that has hand `h` (it is not free, nor a grip's hand to take).
[[nodiscard]] bool inMove(int h)
{
    int       ent = 0, state = 0;
    glm::vec3 at{0.f};
    // (A force grab's object still flying to it: flathand2, as vr_flatfgrab.cpp's own pick had it.)
    const bool incoming = qvr::fgfx::handTarget(h, ent, state, at) && state == 3;
    return incoming || qvr::flatfgrab::busy(h) || qvr::flatfgrab::carryShare(h) > 0.f || qvr::flatplay::punching(h) ||
           qvr::flatplay::shoving(h) || qvr::flatgrenade::busy(h) || qvr::flatattach::busy(h) ||
           qvr::flatprocreload::busy(h) || qvr::flatswap::busy();
}

} // namespace

namespace qvr::flathand
{

bool onGrip(int h)
{
    if ((h != HAND_OFF && h != HAND_MAIN) || !flatplay::active())
    {
        return false;
    }
    const int other = 1 - h;
    return flatplay::heldIn(other) >= 0 &&
           (twohand::helping(h) || twohand::drawnHelping(h) || flatsight::adsHelper(h) ||
            flatsight::pinShare(h) > 0.f || flatsight::lookShare(h) > 0.f || view::onFlatPole(h));
}

bool availableForGear(int h)
{
    return empty(h) && !busy(h) && !inMove(h);
}

bool free(int h)
{
    if ((h != HAND_OFF && h != HAND_MAIN) || !flatplay::active())
    {
        return false;
    }
    return empty(h) && !inMove(h) && !onGrip(h);
}

bool empty(int h)
{
    return (h == HAND_OFF || h == HAND_MAIN) && held::handEmpty(h) && flatplay::heldIn(h) < 0 &&
           !flashlight::holds(h) && !lighter::held(h) && !flatplay::holdsThing(h);
}

Why takes(User user, int h, const Rules& rules)
{
    if (!flatplay::active() || takenByOther(user, h))
    {
        return Why::None;
    }
    if (free(h))
    {
        return Why::Free;
    }
    // The hand on the grip (the off hand when the main one holds the weapon, as a two-handed hold has it).
    return rules.twoHand && onGrip(h) && held::handEmpty(h) && !flatplay::holdsThing(h) && !inMove(h)
               ? Why::TwoHand
               : Why::None;
}

Pick available(User user, const Rules& rules, int keep)
{
    if (!flatplay::active())
    {
        return {};
    }
    // The hand it has stays its own while nothing else took it and it holds nothing (a hand that let go of a grip is
    // free by now: its reach goes on with it).
    if ((keep == HAND_OFF || keep == HAND_MAIN) && !takenByOther(user, keep) && empty(keep) && !inMove(keep))
    {
        return {keep, Why::Kept};
    }
    for (const int h : {HAND_MAIN, HAND_OFF})
    {
        if ((h == HAND_MAIN || rules.offHand) && takes(user, h, rules) == Why::Free)
        {
            return {h, Why::Free};
        }
    }
    // (A grip's hand only after both hands' free test: the off hand on the grip when the main one holds the weapon.)
    for (const int h : {HAND_OFF, HAND_MAIN})
    {
        if (takes(user, h, rules) == Why::TwoHand)
        {
            return {h, Why::TwoHand};
        }
    }
    return {};
}

void hold(User user, int h, bool returning)
{
    auto& fh                        = state();
    fh.hand[static_cast<int>(user)] = h == HAND_OFF || h == HAND_MAIN ? h : -1;
    // (vr_flat_regrip_wait below 0: the old way, the hand busy until its pose is all the way out: the side, then the grip.)
    fh.returning[static_cast<int>(user)] = returning && fh.hand[static_cast<int>(user)] >= 0 &&
                                           vr_flat_regrip_wait.value >= 0.f;
}

bool gripTakesBack(int h, bool starting)
{
    bool  wanted = false;
    float share = 0.f, target = 1.f;
    if ((h != HAND_OFF && h != HAND_MAIN) || !flatsight::regrip(h, wanted, share, target) || share >= target - 0.001f ||
        (!wanted && !starting))
    {
        return false;
    }
    // A wait at most vr_flat_regrip_wait long (a frame or more without asking: a new one). Counted in host frames, not
    // cl.time (gemrev: a frame over 50 ms, under 20 FPS, began a new wait each frame: the pose held until the grip came).
    double    now;
    auto&     fh    = state(&now);
    const int frame = host_framecount;
    if (fh.waitLast[h] < 0.0 || (fh.waitFrame[h] != frame && fh.waitFrame[h] != frame - 1) || now < fh.waitLast[h])
    {
        fh.waitFrom[h] = now;
    }
    fh.waitLast[h]  = now;
    fh.waitFrame[h] = frame;
    return now - fh.waitFrom[h] < static_cast<double>(za::clamp(vr_flat_regrip_wait.value, 0.f, 2.f));
}

bool aimTakesBack()
{
    return flatplay::active() && (flatsight::adsWanted() || flatsight::adsShare() > 0.f);
}

int heldBy(User user)
{
    auto& fh = state();
    return fh.hand[static_cast<int>(user)];
}

bool busy(int h)
{
    auto& fh = state();
    if (!flatplay::active())
    {
        return false;
    }
    // (A user handing its hand back is not: the grip takes the hand again under its pose, gripTakesBack.)
    for (int u = 0; u < static_cast<int>(User::Count); u++)
    {
        if (fh.hand[u] >= 0 && fh.hand[u] == h && !fh.returning[u])
        {
            return true;
        }
    }
    return false;
}

const char* whyName(Why why)
{
    switch (why)
    {
        case Why::Free:
            return "free";
        case Why::TwoHand:
            return "two-handed grip's hand";
        case Why::Kept:
            return "kept";
        case Why::None:
            break;
    }
    return "none";
}

const char* userName(User user)
{
    switch (user)
    {
        case User::Panel:
            return "panel";
        case User::Button:
            return "button";
        case User::Grab:
            return "force grab";
        case User::Guide:
            return "throw guide";
        case User::Count:
            break;
    }
    return "none";
}

} // namespace qvr::flathand
