// vr_flathand_test.cpp -- flathand2 (his answer 2026-12-05: "Yes, route them"): vr_flathand_report and vr_flathand_test.
//
// The test (vrtesthall, flat play): E's force grab, the quick grenade's guiding hand and the swim strokes, each with the
// main hand free (a fist), busy (the axe: one-handed), and the shotgun in both hands. Each case prints the hand each used
// and why, the grip's state before, during and after, and the drawn off hand's most in a frame off the head across the
// whole case (a hand that jumps off or onto a grip moves 10 units and more in a frame): a two-handed grip's hand lets go
// smoothly and takes the grip again after. In a headset (the VR mock): no hand is ever picked.

#include "vr_flathand.hpp"
#include "vr_hand.hpp"

#include "vr_api_host.h"
#include "common.h"
#include "tunables/vr_tunables_flat.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "cvar.h"
#include "cmd.h"
#include "edict.h"
#include "vr_svstatus.hpp"
#include "console.h"
#include "client.h"
#include "vr_flatfgrab.hpp"
#include "vr_flatgrenade.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_flatswim.hpp"
#include "vr_hands.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "vr_weapon_ids.h"

#include "Zancle/Math/MinMax.hpp"

using namespace qvr;

namespace
{

enum Who : int
{
    Grab,
    Guide,
    Swim,
    WhoCount
};

constexpr const char* whoNames[WhoCount] = {"force grab", "throw guide", "swim"};
constexpr const char* caseNames[3]       = {"main free (fist)", "main busy (axe)", "shotgun in both hands"};
constexpr const char* testName           = "flathand_test";
constexpr const char* land               = "setpos 0 300 25 0 90 0; noclip\n"; // (setpos turns noclip on)
constexpr const char* pool               = "setpos 384 -256 -64 0 90 0; noclip\n";
constexpr float       snapMost           = 6.f; // units a frame: more is a jump (a grip's hand snapping off it is 10+)
constexpr int         frameMost          = 1500;

struct HandTest
{
    int            step{-1};
    int            frames{0};
    int            total{0};
    int            who{Grab};
    int            kase{0};  // 0 main free, 1 main busy, 2 two-handed
    int            sub{0};   // the action's own steps
    int            used{-1}; // the hand the action took
    int            thrower{-1};
    bool           letGo{false}; // the off hand off its grip at some point
    bool           guided{false};
    glm::vec3      lastRel{0.f};
    bool           known{false};
    int            skip{0}; // frames not measured (a setpos)
    float          most{0.f};
    testkit::Tally tally;
};
HandTest ht; // seat-shared: flat play is seat 1's alone

void testEnd()
{
    Cbuf_AddText("-attack\n-offhandattack\n");
    ht.tally.verdict(testName);
    ht.step = -1;
}

void next()
{
    ht.step++;
    ht.frames = 0;
}

// The drawn off hand off the head, its most in a frame (a snap shows here).
void measure()
{
    glm::vec3 pos, rot;
    if (ht.skip > 0 || !view::drawnHandPose(HAND_OFF, pos, rot))
    {
        ht.skip  = za::max(0, ht.skip - 1);
        ht.known = false;
        return;
    }
    const glm::vec3 rel = pos - hands::current().head;
    if (ht.known)
    {
        ht.most = za::max(ht.most, glm::distance(rel, ht.lastRel));
    }
    ht.lastRel = rel;
    ht.known   = true;
}

[[nodiscard]] const char* handName(int h)
{
    return h == HAND_MAIN ? "main" : h == HAND_OFF ? "off" : "none";
}

// Hand `h`'s state, what flathand reads (a failure's line).
[[nodiscard]] const char* handState(int h)
{
    return va("%s: free %d empty %d grip %d (helping %d drawn %d ads %d pin %.2f look %.2f) user %d grenade %d punch %d",
              handName(h),
              flathand::free(h) ? 1 : 0,
              flathand::empty(h) ? 1 : 0,
              flathand::onGrip(h) ? 1 : 0,
              twohand::helping(h) ? 1 : 0,
              twohand::drawnHelping(h) ? 1 : 0,
              flatsight::adsHelper(h) ? 1 : 0,
              flatsight::pinShare(h),
              flatsight::lookShare(h),
              flathand::busy(h) ? 1 : 0,
              flatgrenade::busy(h) ? 1 : 0,
              flatplay::punching(h) ? 1 : 0);
}

[[nodiscard]] bool ready()
{
    const bool fist = flatplay::heldIn(HAND_MAIN) < 0;
    return ht.kase == 0   ? fist && flathand::free(HAND_MAIN)
           : ht.kase == 1 ? !fist && !flathand::onGrip(HAND_OFF) && flathand::free(HAND_OFF)
                          : !fist && flathand::onGrip(HAND_OFF);
}

// The case over: the hands back as they were, then the next case (or the next action, or the end).
void caseDone()
{
    ht.tally.check(ht.most < snapMost,
                   testName,
                   va("%s, %s: the off hand moved smoothly (most %.2f units a frame)",
                      whoNames[ht.who],
                      caseNames[ht.kase],
                      ht.most));
    Con_Printf("%s: %s, %s: back%s; the drawn off hand's most %.2f units a frame\n",
               testName,
               whoNames[ht.who],
               caseNames[ht.kase],
               ht.kase == 2 ? ", the off hand on the shotgun's grip again" : "",
               ht.most);
    if (++ht.kase >= 3)
    {
        ht.kase = 0;
        if (++ht.who >= WhoCount)
        {
            testEnd();
            return;
        }
    }
    ht.step   = 1;
    ht.frames = 0;
}

void stepGrab()
{
    const int busyHand = flatfgrab::busy(HAND_MAIN) ? HAND_MAIN : flatfgrab::busy(HAND_OFF) ? HAND_OFF : -1;
    if (busyHand >= 0 && ht.used < 0)
    {
        ht.used        = busyHand;
        const int want = ht.kase == 0 ? HAND_MAIN : HAND_OFF;
        Con_Printf("%s: force grab, %s: the %s hand turns out (flathand holds %s), off on its grip %d\n",
                   testName,
                   caseNames[ht.kase],
                   handName(busyHand),
                   handName(flathand::heldBy(flathand::User::Grab)),
                   flathand::onGrip(HAND_OFF) ? 1 : 0);
        ht.tally.check(busyHand == want,
                       testName,
                       va("force grab, %s: the %s hand (wanted %s)", caseNames[ht.kase], handName(busyHand), handName(want)));
        ht.tally.check(flathand::heldBy(flathand::User::Grab) == busyHand,
                       testName,
                       "force grab: flathand's Grab user holds it");
        Cbuf_AddText("screenshot\n");
    }
    ht.letGo = ht.letGo || (busyHand == HAND_OFF && !flathand::onGrip(HAND_OFF) && !twohand::helping(HAND_OFF));
    if (ht.used >= 0 && busyHand < 0 && (ht.kase != 2 || flathand::onGrip(HAND_OFF)) && ht.frames >= 24)
    {
        if (ht.kase == 2)
        {
            ht.tally.check(ht.letGo, testName, "force grab, shotgun: the off hand let go of the grip while it grabbed");
        }
        ht.tally.check(flathand::heldBy(flathand::User::Grab) < 0, testName, "force grab: no hand held after it");
        caseDone();
    }
    else if (ht.frames > 600)
    {
        ht.tally.check(false,
                       testName,
                       va("force grab, %s: a hand turns out and comes back (used %s, off on its grip %d)",
                          caseNames[ht.kase],
                          handName(ht.used),
                          flathand::onGrip(HAND_OFF) ? 1 : 0));
        testEnd();
    }
}

void stepGuide()
{
    switch (ht.sub)
    {
        case 0:
            // The grenade fetched and in a hand: its fire button pressed (armed: QC VR_FlatGrenade_Fire), let go,
            // pressed again and held (the wind-up).
            if (flatgrenade::heldHand() >= 0 && ht.frames >= 30)
            {
                ht.thrower = flatgrenade::heldHand();
                Cbuf_AddText(ht.thrower == HAND_MAIN ? "+attack\n" : "+offhandattack\n");
                ht.sub    = -1;
                ht.frames = 0;
            }
            else if (ht.frames > 400)
            {
                ht.tally.check(false, testName, va("throw guide, %s: the quick grenade in a hand", caseNames[ht.kase]));
                testEnd();
            }
            return;
        case -1:
        case -2:
            // (Each press and release a few frames: the server's frame reads it.)
            if (ht.frames >= 6)
            {
                const bool up = ht.sub == -1;
                Cbuf_AddText(ht.thrower == HAND_MAIN ? (up ? "-attack\n" : "+attack\n")
                                                     : (up ? "-offhandattack\n" : "+offhandattack\n"));
                ht.sub    = up ? -2 : 1;
                ht.frames = 0;
            }
            return;
        case 1:
        {
            // The wind-up's time and a little: the other hand guides when flathand gives it.
            const int   other = 1 - ht.thrower;
            const float wind  = za::max(0.05f, vr_flat_throw_wind_time.value);
            if (ht.frames >= static_cast<int>(wind * 72.f) + 12)
            {
                ht.guided       = flatgrenade::guideShare(other) > 0.5f;
                const bool want = flathand::empty(other); // (the fist's other hand; never a weapon's)
                Con_Printf(
                    "%s: throw guide, %s: the grenade in the %s hand, the %s hand guides %d (share %.2f, flathand "
                    "holds %s), off on its grip %d\n",
                    testName,
                    caseNames[ht.kase],
                    handName(ht.thrower),
                    handName(other),
                    ht.guided ? 1 : 0,
                    flatgrenade::guideShare(other),
                    handName(flathand::heldBy(flathand::User::Guide)),
                    flathand::onGrip(HAND_OFF) ? 1 : 0);
                Con_Printf("%s:   %s\n", testName, handState(other));
                ht.tally.check(ht.guided == want,
                               testName,
                               va("throw guide, %s: the %s hand guides %d (wanted %d)",
                                  caseNames[ht.kase],
                                  handName(other),
                                  ht.guided ? 1 : 0,
                                  want ? 1 : 0));
                ht.tally.check(flathand::heldBy(flathand::User::Guide) == (ht.guided ? other : -1),
                               testName,
                               "throw guide: flathand's Guide user holds the guiding hand");
                Cbuf_AddText(ht.thrower == HAND_MAIN ? "screenshot\n-attack\n" : "screenshot\n-offhandattack\n");
                ht.sub    = 2;
                ht.frames = 0;
            }
            return;
        }
        default:
            // Thrown: everything back (the shotgun's grip taken again).
            if (!flatgrenade::busy(HAND_OFF) && !flatgrenade::busy(HAND_MAIN) &&
                flatgrenade::guideShare(HAND_OFF) <= 0.f && flatgrenade::guideShare(HAND_MAIN) <= 0.f &&
                (ht.kase != 2 || flathand::onGrip(HAND_OFF)) && ht.frames >= 24)
            {
                ht.tally.check(flathand::heldBy(flathand::User::Guide) < 0, testName, "throw guide: no hand held after it");
                caseDone();
            }
            else if (ht.frames > 600)
            {
                ht.tally.check(false,
                               testName,
                               va("throw guide, %s: back after the throw (off on its grip %d)",
                                  caseNames[ht.kase],
                                  flathand::onGrip(HAND_OFF) ? 1 : 0));
                testEnd();
            }
            return;
    }
}

void stepSwim()
{
    if (ht.sub == 0)
    {
        // In the pool: the empty hands stroke, a weapon's hand only moves with them; the shotgun's grip let go.
        const bool both   = ht.kase == 0;
        const bool offOn  = flatswim::openShare(HAND_OFF) >= 0.99f;
        const bool mainOk = both ? flatswim::openShare(HAND_MAIN) >= 0.99f : flatswim::openShare(HAND_MAIN) <= 0.f;
        ht.letGo          = ht.letGo || !flathand::onGrip(HAND_OFF);
        if (flatswim::swimming() && offOn && mainOk && (ht.kase != 2 || !flathand::onGrip(HAND_OFF)) && ht.frames >= 24)
        {
            Con_Printf("%s: swim, %s: strokes off %.2f main %.2f (empty off %d main %d), off on its grip %d\n",
                       testName,
                       caseNames[ht.kase],
                       flatswim::openShare(HAND_OFF),
                       flatswim::openShare(HAND_MAIN),
                       flathand::empty(HAND_OFF) ? 1 : 0,
                       flathand::empty(HAND_MAIN) ? 1 : 0,
                       flathand::onGrip(HAND_OFF) ? 1 : 0);
            Con_Printf("%s:   %s\n", testName, handState(HAND_OFF));
            ht.tally.check(true, testName, va("swim, %s: the empty hands stroke", caseNames[ht.kase]));
            if (ht.kase == 2)
            {
                ht.tally.check(ht.letGo && !twohand::helping(HAND_OFF),
                               testName,
                               "swim, shotgun: the off hand let go of the grip");
            }
            Cbuf_AddText("screenshot\n");
            Cbuf_AddText(land);
            ht.skip   = 4;
            ht.sub    = 1;
            ht.frames = 0;
        }
        else if (ht.frames > 400)
        {
            ht.tally.check(false,
                           testName,
                           va("swim, %s: the strokes (swimming %d, off %.2f, main %.2f, off on its grip %d)",
                              caseNames[ht.kase],
                              flatswim::swimming() ? 1 : 0,
                              flatswim::openShare(HAND_OFF),
                              flatswim::openShare(HAND_MAIN),
                              flathand::onGrip(HAND_OFF) ? 1 : 0));
            testEnd();
        }
        return;
    }
    // On land again: the strokes gone, the shotgun's grip taken again.
    if (!flatswim::swimming() && flatswim::share(HAND_OFF) <= 0.f && flatswim::share(HAND_MAIN) <= 0.f &&
        (ht.kase != 2 || flathand::onGrip(HAND_OFF)) && ht.frames >= 24)
    {
        caseDone();
    }
    else if (ht.frames > 400)
    {
        ht.tally.check(false,
                       testName,
                       va("swim, %s: back on land (off on its grip %d)",
                          caseNames[ht.kase],
                          flathand::onGrip(HAND_OFF) ? 1 : 0));
        testEnd();
    }
}

void test_f()
{
    ht      = HandTest{};
    ht.step = 0;
    Con_Printf("%s: started (%s)\n", testName, qvr::svstatus::local().mapName);
}

void report_f()
{
    for (const int h : {HAND_OFF, HAND_MAIN})
    {
        Con_Printf("flathand: %s hand: free %d, empty %d, on a grip %d, held by a user %d\n",
                   handName(h),
                   flathand::free(h) ? 1 : 0,
                   flathand::empty(h) ? 1 : 0,
                   flathand::onGrip(h) ? 1 : 0,
                   flathand::busy(h) ? 1 : 0);
    }
    for (int u = 0; u < static_cast<int>(flathand::User::Count); u++)
    {
        const auto           user = static_cast<flathand::User>(u);
        const flathand::Pick pick = flathand::available(user, flathand::Rules{}, flathand::heldBy(user));
        Con_Printf("flathand: %s: holds %s; would be given %s (%s)\n",
                   flathand::userName(user),
                   handName(flathand::heldBy(user)),
                   handName(pick.hand),
                   flathand::whyName(pick.why));
    }
}

} // namespace

namespace qvr::flathand
{

void init()
{
    Cmd_AddCommand("vr_flathand_report", report_f);
    Cmd_AddCommand("vr_flathand_test", test_f);
}

void testFrame()
{
    if (ht.step < 0 || !qvr::svstatus::local().active || cls.signon != SIGNONS)
    {
        return;
    }
    ht.frames++;
    if (++ht.total > frameMost * 9)
    {
        ht.tally.check(false, testName, va("step %d: timed out", ht.step));
        testEnd();
        return;
    }
    if (!flatplay::active())
    {
        // A headset: nothing is ever picked.
        if (ht.frames >= 12)
        {
            bool none = true;
            for (int u = 0; u < static_cast<int>(User::Count); u++)
            {
                none = none && available(static_cast<User>(u), Rules{}).hand < 0;
            }
            ht.tally.check(none && !busy(HAND_OFF) && !busy(HAND_MAIN) && !free(HAND_MAIN),
                           testName,
                           "a headset: no hand picked");
            testEnd();
        }
        return;
    }
    measure();
    switch (ht.step)
    {
        case 0:
            Cbuf_AddText("god\nnotarget\nimpulse 9\n");
            Cbuf_AddText(land);
            next();
            return;
        case 1:
        {
            const int wid = ht.kase == 0 ? WID_FIST : ht.kase == 1 ? WID_AXE : WID_SHOTGUN;
            Cbuf_AddText(va("impulse %d\n", 150 + wid));
            ht.sub     = 0;
            ht.used    = -1;
            ht.thrower = -1;
            ht.letGo   = false;
            ht.guided  = false;
            next();
            return;
        }
        case 2:
            if (ready() && ht.frames >= 36)
            {
                // What flathand gives each user now, before the action.
                const Pick grab = available(User::Grab, Rules{});
                Con_Printf("%s: %s, %s: flathand gives the %s hand (%s); free main %d off %d, off on its grip %d\n",
                           testName,
                           whoNames[ht.who],
                           caseNames[ht.kase],
                           handName(grab.hand),
                           whyName(grab.why),
                           free(HAND_MAIN) ? 1 : 0,
                           free(HAND_OFF) ? 1 : 0,
                           onGrip(HAND_OFF) ? 1 : 0);
                if (ht.who == Grab && ht.kase == 0)
                {
                    // A hand another user holds is never given (the panels' pointing hand: the grab takes the other).
                    const int was = heldBy(User::Panel);
                    hold(User::Panel, HAND_MAIN);
                    const Pick other = available(User::Grab, Rules{});
                    hold(User::Panel, was);
                    ht.tally.check(other.hand == HAND_OFF,
                                   testName,
                                   va("the panels holding the main hand: the grab is given the %s hand (wanted off)",
                                      handName(other.hand)));
                }
                ht.most  = 0.f;
                ht.known = false;
                switch (ht.who)
                {
                    case Grab:
                        Cbuf_AddText("vr_flat_fg_press\n");
                        break;
                    case Guide:
                        Cbuf_AddText("impulse 57\n");
                        break;
                    default:
                        Cbuf_AddText(pool);
                        ht.skip = 4;
                        break;
                }
                next();
            }
            else if (ht.frames > 400)
            {
                ht.tally.check(false,
                               testName,
                               va("%s: the hands set (main held %d, off on its grip %d, off free %d)",
                                  caseNames[ht.kase],
                                  flatplay::heldIn(HAND_MAIN),
                                  onGrip(HAND_OFF) ? 1 : 0,
                                  free(HAND_OFF) ? 1 : 0));
                testEnd();
            }
            return;
        default:
            ht.who == Grab ? stepGrab() : ht.who == Guide ? stepGuide() : stepSwim();
            return;
    }
}

} // namespace qvr::flathand
