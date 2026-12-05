// vr_flathand.cpp -- see vr_flathand.hpp.

#include "vr_flathand.hpp"
#include "vr_hand.hpp"

#include "vr_fgfx.hpp"
#include "vr_flashlight.hpp"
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

namespace
{

// Each user's hand (-1: none), as its pose last said (hold).
static_assert(static_cast<int>(qvr::flathand::User::Count) == 4, "a user's hand starts at -1: one entry each below");
struct FlatHandState
{
    int hand[static_cast<int>(qvr::flathand::User::Count)]{-1, -1, -1, -1};
};
FlatHandState fh; // seat-shared: flat play is seat 1's alone (the keyboard and mouse)

[[nodiscard]] bool takenByOther(qvr::flathand::User user, int h)
{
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
           !flashlight::holds(h) && !flatplay::holdsThing(h);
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

void hold(User user, int h)
{
    fh.hand[static_cast<int>(user)] = h == HAND_OFF || h == HAND_MAIN ? h : -1;
}

int heldBy(User user)
{
    return fh.hand[static_cast<int>(user)];
}

bool busy(int h)
{
    if (!flatplay::active())
    {
        return false;
    }
    for (const int held : fh.hand)
    {
        if (held >= 0 && held == h)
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
