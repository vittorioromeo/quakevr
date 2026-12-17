// vr_flathand.hpp -- flatscreen play: which hand is free to reach out for something (flathandpress; his words
// 2026-12-05: "any free hand should take onto that role (right hand should be the priority, but if the right hand is busy,
// then we can use the left as well), and if the player is holding a single weapon with 2H the off-hand should cleanly
// smoothly detach and become the pointing hand. Maybe use the same code path to find the free hand for these two
// interactions").
//
// One answer for every flat pose that reaches out with an empty hand: the world menu panels' pointing hand
// (vr_worldui.cpp flatPose), the hand that presses a wall button (vr_flatpress.cpp), E's force grab (vr_flatfgrab.cpp)
// and the throw's guiding hand (vr_flatgrenade.cpp); the swim strokes' open hands are the empty ones (flathand2, his
// answer 2026-12-05: "Yes, route them"). The main (right) hand when it is
// free, else the off (left) hand when it is, else the hand steadying the other hand's weapon on its two-handed grip: that
// hand lets go of the grip (flatplay::freeHandBusy, vr_flatsight.cpp, vr_twohand.cpp: as for E's force grab, smoothly over
// the grip's own ease), the weapon is held one-handed meanwhile, and it takes the grip again when its user lets it go.
//
// A user keeps the hand it took (hold) for as long as its pose is on, so a hand that let go of a grip (free by then) is
// not swapped for another mid-reach; two users never take the same hand. Never anything in a headset.
#pragma once

#include "Zancle/Base/IntTypes.hpp"

namespace qvr::flathand
{

// Who reaches out with a free hand.
enum class User : za::U8
{
    Panel,  // a world menu panel's pointing hand (vr_worldui.cpp)
    Button, // the hand that presses a wall button (vr_flatpress.cpp)
    Grab,   // E's force grab: the hand turned out (vr_flatfgrab.cpp press; flathand2)
    Guide,  // the hand guiding a throw's wind-up (vr_flatgrenade.cpp; flathand2)
    Count
};

// Why a hand was the one available.
enum class Why : za::U8
{
    None,    // no hand
    Free,    // empty and doing nothing
    TwoHand, // steadying the other hand's weapon on its two-handed grip: it lets go of it
    Kept     // its user had it already
};

struct Pick
{
    int hand{-1};
    Why why{Why::None};
};

// The rules of a pick: whether the off hand may be taken when the main one is busy, and a two-handed grip's hand.
struct Rules
{
    bool offHand{true};
    bool twoHand{true};
};

// Whether hand `h` is free: nothing in it (no weapon, prop, torch, ledge), on no grip, in no flat move of its own (a punch,
// a shove, a force grab, a reload trip, the quick grenade, the attach trip, the hands' swap). Outside flat play: false.
[[nodiscard]] bool free(int h);
// Personal gear may displace a supporting grip, but never a reach or another object.
[[nodiscard]] bool availableForGear(int h);

// Whether hand `h` holds nothing (no weapon, prop, torch, ledge): free's half about what is in it, whatever it does
// (flathand2: the swim strokes' open hands, vr_flatswim.cpp). Also outside flat play.
[[nodiscard]] bool empty(int h);

// Whether hand `h` is steadying the other hand's weapon on its two-handed grip (or going to it, or drawn on it).
[[nodiscard]] bool onGrip(int h);

// Whether hand `h` is available to `user` by `rules`: free, or (rules.twoHand) a two-handed grip's hand holding nothing
// and in no move (Why::TwoHand), never one another user holds. `available`'s test for one hand (flathand2: the throw's
// guiding hand, always the thrower's other one).
[[nodiscard]] Why takes(User user, int h, const Rules& rules);

// The hand available to `user` by `rules` (see the top), never one another user holds. `keep`: the hand `user` has now:
// it stays the answer (Why::Kept) while it is neither holding anything nor taken by another user.
[[nodiscard]] Pick available(User user, const Rules& rules, int keep = -1);

// `user` has hand `h` this frame (-1: none): it lets go of a two-handed grip for as long (busy). `returning`: the
// user's pose is easing out of it, handing it back: still its own (no other user takes it) but not busy, so a
// two-handed grip takes the hand again under the pose (flathandpress2).
void hold(User user, int h, bool returning = false);

// flathandpress2 (his flat note 2026-12-05: "when it needs to reattach to the weapon, it first goes down to the side
// and then back to the 2H grip hotspot (it takes the long route)"): whether a pose easing out of hand `h` holds its
// share where it is for now: the two-handed grip is taking the hand back under it (flatsight::regrip) and is not all
// the way there yet. Once it is, the pose's share falls and the hand goes straight from the pose onto the grip, never
// by the rest pose at the side. `starting`: the pose's first frame easing out (the grip's own answer is a frame
// behind). At most vr_flat_regrip_wait s each time (0: never waits).
[[nodiscard]] bool gripTakesBack(int h, bool starting = false);

// btnhand5 (his note vrfiringrange 2026-12-05 15:54: "when aiming down sights or zooming with a weapon, the hand
// preview on the button should go back to holding the weapon, even if it's close to a button. This also would apply to
// the other interactions, like with the world UI screens and the same code paths"): whether the aim takes a free hand's
// reach back now: the ironsight or a zoom asked for (flatsight::adsWanted) or still on its way out (adsShare). The wall
// button's hand (vr_flatpress.cpp) and a world panel's pointing hand (vr_worldui.cpp) let go while it does; E's force
// grab and the throw's guide are moves of their own and keep theirs. False outside flat play.
[[nodiscard]] bool aimTakesBack();

// The hand `user` holds (-1: none).
[[nodiscard]] int heldBy(User user);

// Whether some user holds hand `h` (flatplay::freeHandBusy: a grip's hand lets go). False outside flat play.
[[nodiscard]] bool busy(int h);

[[nodiscard]] inline const char* whyName(Why why)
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
[[nodiscard]] const char* userName(User user);

// vr_flathand_test, vr_flathand_report (vr_flathand_test.cpp): the commands, and the test's next step each frame.
void init();
void testFrame();

} // namespace qvr::flathand
