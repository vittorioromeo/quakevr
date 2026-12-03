// vr_climbhands_test.cpp -- see vr_climbhands_test.hpp.
//
// vr_climbhands_test (climbhands, his flat note 2026-12-03): "1. When holding a single weapon with 2H, grabbing onto a
// rope/pole/chain/ladder should smoothly but quickly make the off-hand leave the weapon and grab the rope, 2H hold
// should be restored after leaving the rope/pole/chain/ladder. 2. Add an option (on by default) to require at least one
// empty hand to use a rope/pole/chain/ladder." Flat-screen play (-flatscreenmode) in a game you host, fast mode.
//
// On vrropes (a rope hung 96 ahead of 200 -300 24, facing north: vr_rope_spawn 0 480, as mp_ropeclimb):
//   0  the rocket launcher held in both hands, walked into the rope: taken (the server's flat rope), the main hand
//      keeps the launcher, the off hand drawn on the rope eased off the grip over vr_climb_2h_release_time (its drawn
//      share full no sooner than 0.8 of it, no later than it and 0.1 s), never more than stepMost units a frame off the
//      main hand as drawn; jump: off it, the launcher held in both hands again (the grip's transition full) within
//      vr_climb_2h_release_time and restoreSlack, the hand as smooth. (flatspear) Hanging, the drawn off hand within
//      onHoldMost of its palm's place on the hold.
//   1  a shotgun in each hand (vr_climb_free_hand 1, the default): walked into it, not taken; refused
//   (climb::noFreeHand). 2  the same with vr_climb_free_hand 0: taken (the hands keep their shotguns).
//   3  (flatspear) the spear (a pole weapon: the off hand on its shaft) as 0: the off hand off the pole onto the rope.
// On vrtesthall (its brush ladder, rungs on the platform's south face, from 464 270 24 facing north):
//   4  a shotgun in each hand: walked into it, not taken; refused.
//   5  the launcher in both hands: taken; the off hand off the grip onto its rung and back after the jump off, as 0.
// `vr_climbhands_test <case> shots`: a screenshot hanging on it (the two-handed cases).
// Every wait is on a condition or the counted frames a walk needs; 10 s a step at most (FAIL timed out). Prints
// "climbhands: N passed, M failed".

#include "vr_climbhands_test.hpp"
#include "q_defs.h"
#include "q_types.h"
#include "vr_climb.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_hand.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_testkit.hpp"
#include "vr_twohand.hpp"
#include "vr_view.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "world.h"

namespace qvr::climbhandstest
{
namespace
{

constexpr const char* tag          = "climbhands";
constexpr float       stepMost     = 4.f;  // units a frame the drawn off hand moves off the drawn main hand at most
constexpr float       restoreSlack = 0.5f; // seconds past vr_climb_2h_release_time the two-handed hold may take back
constexpr double      stepTimeout  = 10.0; // seconds a step may wait for its condition
constexpr int         walkFrames   = 150;  // frames a refused case walks forward (into the rope or ladder and on)
// (flatspear) units the drawn off hand may be from its palm's place on the hold, hanging (3.8 with the launcher; the
// spear's shaft grip pulled it back onto the pole, 17.4)
constexpr float onHoldMost = 8.f;

enum class Kind
{
    TwoHanded, // the launcher in both hands: taken, the off hand off the grip and back
    Dual,      // a shotgun in each hand: refused
    DualOff,   // the same with vr_climb_free_hand 0: taken
};

struct Case
{
    const char* name;
    bool        ladder; // vrtesthall's ladder (else vrropes' rope)
    Kind        kind;
    bool        spear{false}; // (flatrope) the spear (a pole weapon, its other hand on the pole), not the launcher
};

constexpr Case cases[] = {
    {"the launcher in both hands, the rope", false, Kind::TwoHanded},
    {"a shotgun in each hand, the rope (no free hand)", false, Kind::Dual},
    {"a shotgun in each hand, the rope, vr_climb_free_hand 0", false, Kind::DualOff},
    // (flatspear, his flat note 2026-12-04: "If I climb a rope while holding a spear/lance, the off-hand stays on the
    // spear instead of grabbing the rope")
    {"the spear in both hands, the rope", false, Kind::TwoHanded, true},
    {"a shotgun in each hand, the ladder (no free hand)", true, Kind::Dual},
    {"the launcher in both hands, the ladder", true, Kind::TwoHanded},
};
constexpr int caseCount       = static_cast<int>(sizeof(cases) / sizeof(cases[0]));
constexpr int firstLadderCase = 4; // (cases 0-3: vrropes' rope; 4 on: vrtesthall's ladder)

enum class Step
{
    Idle,
    Give,    // placed, the case's weapons given; waiting for them (and the rope hung)
    Walk,    // forward held into it
    Settle,  // on it: the off hand easing onto its hold
    Hang,    // hanging still a moment
    Jump,    // jumped off: waiting to be off it
    Restore, // off it: the two-handed hold coming back
};

struct State
{
    Step           step{Step::Idle};
    int            index{0};
    int            last{caseCount - 1};
    int            frames{0};
    double         stepAt{0.0};
    testkit::Tally tally;
    bool           ropeHung{false};
    int            climbs0{0};   // the server's rope (or ladder) climbs when the walk began
    int            refused0{0};  // and its refusals (climb::noFreeHand)
    double         heldAt{0.0};  // when the client first had the off hand on its hold (STAT_QVR_CLIMB)
    double         offAt{0.0};   // when it last let go of it
    double         backAt{-1.0}; // and when the drawn hand was back off its hold (its share 0)
    float          most{0.f};    // the drawn off hand's most a frame off the drawn main hand, this part
    glm::vec3      rel{0.f};
    bool           relKnown{false};
    char           freeHandWas[32]{}, staminaWas[32]{}; // the cvars the test sets, given back at its end
    bool           shots{false}; // (flatspear) `vr_climbhands_test <case> shots`: a screenshot hanging on it
};

State st; // seat-shared: a debug test of the first seat's player (the host's), one run at a time

[[nodiscard]] const Case& now()
{
    return cases[st.index];
}

void enter(Step s)
{
    st.step     = s;
    st.frames   = 0;
    st.stepAt   = cl.time;
    st.most     = 0.f;
    st.relKnown = false;
}

// The server's climbs of the case's kind, and whether it is on one now.
[[nodiscard]] int climbs(edict_t* pl, bool& on)
{
    return now().ladder ? climb::flatLadders(pl, on) : climb::flatRopes(pl, on);
}

// The drawn off hand off the drawn main hand: its step since the last frame into st.most.
void trackHands()
{
    glm::vec3 off, offRot, main, mainRot;
    if (!view::drawnHandPose(HAND_OFF, off, offRot) || !view::drawnHandPose(HAND_MAIN, main, mainRot))
    {
        st.relKnown = false;
        return;
    }
    const glm::vec3 rel = off - main;
    st.most             = st.relKnown ? za::max(st.most, glm::distance(rel, st.rel)) : st.most;
    st.rel              = rel;
    st.relKnown         = true;
}

void check(bool ok, const char* what)
{
    char line[256];
    q_snprintf(line, sizeof(line), "case %d (%s): %s", st.index, now().name, what);
    st.tally.check(ok, tag, line);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", tag, line);
    }
}

void finish()
{
    Cbuf_InsertText(
        va("-forward\n-jump\nvr_climb_free_hand \"%s\"\nvr_climb_stamina \"%s\"\n", st.freeHandWas, st.staminaWas));
    st.tally.verdict(tag);
    st.step = Step::Idle;
}

void nextCase()
{
    Cbuf_InsertText("-forward\n-jump\nvr_climb_free_hand 1\n");
    if (++st.index > st.last)
    {
        finish();
        return;
    }
    enter(Step::Give);
}

[[nodiscard]] bool twoHandsHeld()
{
    return twohand::transition(HAND_MAIN) >= 0.99f;
}

} // namespace

void frame()
{
    if (st.step == Step::Idle)
    {
        return;
    }
    progs::ServerVm vm;
    edict_t*        pl = progs::localPlayer();
    if (!pl || !sv.active)
    {
        return;
    }
    const Case& c        = now();
    const float release  = za::clamp(vr_climb_2h_release_time.value, 0.03f, 1.f);
    const auto  timedOut = [&]() { return cl.time - st.stepAt > stepTimeout; };
    bool        on       = false;
    const int   count    = climbs(pl, on);
    // (the view kept north, level: the walk's way)
    cl.viewangles[PITCH] = 0.f;
    cl.viewangles[YAW]   = 90.f;
    trackHands();
    st.frames++;
    switch (st.step)
    {
        case Step::Idle:
            break;
        case Step::Give:
            if (st.frames == 1)
            {
                // (placed, not setpos: it turns noclip on)
                pl->v.origin[0]   = c.ladder ? 464.f : 200.f;
                pl->v.origin[1]   = c.ladder ? 270.f : -300.f;
                pl->v.origin[2]   = 24.f;
                pl->v.velocity[0] = pl->v.velocity[1] = pl->v.velocity[2] = 0.f;
                SV_LinkEdict(pl, false);
                Cbuf_InsertText(c.spear ? "impulse 150; impulse 170; wait; wait; vr_test_give_wid 13; vr_test_give_flags "
                                          "11520; impulse 149\n"
                                : c.kind == Kind::TwoHanded
                                    ? "impulse 150; impulse 170; wait; wait; impulse 160\n"
                                    : "impulse 150; impulse 170; wait; wait; impulse 174; wait; wait; impulse 154\n");
                if (c.kind == Kind::DualOff)
                {
                    Cbuf_InsertText("vr_climb_free_hand 0\n");
                }
            }
            if (st.frames == 5 && !c.ladder && !st.ropeHung)
            {
                Cbuf_InsertText("vr_rope_spawn 0 480\n");
                st.ropeHung = true;
            }
            if (st.frames > 36 &&
                (c.kind == Kind::TwoHanded
                     ? twoHandsHeld()
                     : cl.stats[protocol::STAT_QVR_WEAPON] != 0 && cl.stats[protocol::STAT_QVR_WEAPON2] != 0))
            {
                st.climbs0  = count;
                st.refused0 = climb::noFreeHand(pl);
                Cbuf_InsertText("+forward\n");
                enter(Step::Walk);
            }
            else if (timedOut())
            {
                check(false, "timed out waiting for the weapons");
                nextCase();
            }
            break;
        case Step::Walk:
            if (c.kind == Kind::Dual)
            {
                if (count != st.climbs0 || on)
                {
                    Cbuf_InsertText("-forward\n");
                    check(false, "taken with no free hand");
                    nextCase();
                }
                else if (st.frames >= walkFrames)
                {
                    const int refused = climb::noFreeHand(pl) - st.refused0;
                    check(refused > 0, va("not taken, refused for want of a free hand (%d frames)", refused));
                    nextCase();
                }
                break;
            }
            if (count > st.climbs0 && on)
            {
                Cbuf_InsertText("-forward\n");
                check(true, "taken");
                if (c.kind == Kind::DualOff)
                {
                    Cbuf_InsertText("+jump\n");
                    enter(Step::Jump);
                    break;
                }
                check(cl.stats[protocol::STAT_QVR_WEAPON] != 0, "the main hand keeps its weapon on it");
                st.heldAt = -1.0;
                enter(Step::Settle);
            }
            else if (timedOut())
            {
                check(false,
                      va("timed out walking into it (at %.0f %.0f %.0f, forward move %.0f, refused %d)",
                         pl->v.origin[0],
                         pl->v.origin[1],
                         pl->v.origin[2],
                         svs.clients[0].cmd.forwardmove,
                         climb::noFreeHand(pl) - st.refused0));
                nextCase();
            }
            break;
        case Step::Settle:
            if (st.heldAt < 0.0 && climb::holding(HAND_OFF))
            {
                st.heldAt = cl.time;
            }
            if (st.heldAt >= 0.0 && climb::drawnShare(HAND_OFF) >= 0.999f)
            {
                const double took = cl.time - st.heldAt;
                check(took >= 0.8 * release - 0.02 && took <= release + 0.1,
                      va("the off hand off the grip onto its hold in %.3f s (vr_climb_2h_release_time %.2f)", took, release));
                check(st.most <= stepMost, va("and smoothly: at most %.2f units a frame (%.1f)", st.most, stepMost));
                enter(Step::Hang);
            }
            else if (timedOut())
            {
                check(false,
                      va("timed out: the off hand on its hold %d, drawn %.2f",
                         climb::holding(HAND_OFF) ? 1 : 0,
                         climb::drawnShare(HAND_OFF)));
                nextCase();
            }
            break;
        case Step::Hang:
            // (flatspear) the drawn off hand where climb drew it on its hold, not pulled back onto the weapon after
            if (st.frames == 18 && c.kind == Kind::TwoHanded)
            {
                glm::vec3   off, offRot, palm;
                const bool  posed = view::drawnHandPose(HAND_OFF, off, offRot);
                const bool  held  = climb::drawnPalm(HAND_OFF, palm);
                const float d     = posed && held ? glm::distance(off, palm) : -1.f;
                check(d >= 0.f && d <= onHoldMost,
                      va("the off hand drawn on its hold: %.1f units off its palm's place on it (at most %.0f; past its reach "
                         "%.1f, share %.2f, on the pole %.2f)",
                         d,
                         onHoldMost,
                         view::holdPulled(HAND_OFF),
                         climb::drawnShare(HAND_OFF),
                         flatsight::pinShare(HAND_OFF)));
                if (st.shots)
                {
                    Cbuf_InsertText("screenshot\n");
                }
            }
            if (st.frames >= 36)
            {
                Cbuf_InsertText("+jump\n");
                enter(Step::Jump);
                st.offAt  = -1.0;
                st.backAt = -1.0;
            }
            break;
        case Step::Jump:
            if (st.frames == 3)
            {
                Cbuf_InsertText("-jump\n");
            }
            // (the drawn hand's way back is measured from the press: its most a frame kept into Restore)
            if (st.offAt < 0.0 && !climb::holding(HAND_OFF))
            {
                st.offAt = cl.time;
            }
            if (!on && st.offAt >= 0.0 && st.frames > 3)
            {
                if (c.kind == Kind::DualOff)
                {
                    nextCase();
                    break;
                }
                const float most = st.most;
                enter(Step::Restore);
                st.most     = most;
                st.relKnown = true;
            }
            else if (timedOut())
            {
                check(false, "timed out jumping off");
                nextCase();
            }
            break;
        case Step::Restore:
            if (st.backAt < 0.0 && climb::drawnShare(HAND_OFF) <= 0.f)
            {
                st.backAt = cl.time;
            }
            if (st.backAt >= 0.0 && twoHandsHeld() && climb::drawnShare(HAND_OFF) <= 0.f)
            {
                const double took = cl.time - st.offAt;
                const double back = st.backAt - st.offAt;
                check(back >= 0.8 * release - 0.02 && back <= release + 0.05,
                      va("the off hand off its hold in %.3f s (vr_climb_2h_release_time %.2f)", back, release));
                check(took <= release + restoreSlack,
                      va("held in both hands again %.3f s after letting go, off the hold in %.3f (vr_climb_2h_release_time %.2f)",
                         took,
                         st.backAt - st.offAt,
                         release));
                check(st.most <= stepMost, va("and smoothly: at most %.2f units a frame (%.1f)", st.most, stepMost));
                nextCase();
            }
            else if (timedOut())
            {
                check(false,
                      va("timed out: two hands %.2f, the off hand drawn on its hold %.2f",
                         twohand::transition(HAND_MAIN),
                         climb::drawnShare(HAND_OFF)));
                nextCase();
            }
            break;
    }
}

namespace
{

QVR_DEBUG_CMD void test_f()
{
    const bool ropes = sv.active && !Q_strcmp(sv.name, "vrropes");
    const bool hall  = sv.active && !Q_strcmp(sv.name, "vrtesthall");
    if (!flatplay::active() || (!ropes && !hall))
    {
        Con_Printf(
            "vr_climbhands_test [case]: flat-screen play (-flatscreenmode) in a game you host, on map vrropes "
            "(cases 0-3: the rope) or vrtesthall (4-5: the ladder)\n");
        return;
    }
    st       = State{};
    st.index = hall ? firstLadderCase : 0;
    st.last  = hall ? caseCount - 1 : firstLadderCase - 1;
    q_strlcpy(st.freeHandWas, Cvar_VariableString("vr_climb_free_hand"), sizeof(st.freeHandWas));
    q_strlcpy(st.staminaWas, Cvar_VariableString("vr_climb_stamina"), sizeof(st.staminaWas));
    if (Cmd_Argc() > 1)
    {
        const int only = Q_atoi(Cmd_Argv(1));
        if (only < st.index || only > st.last)
        {
            Con_Printf("vr_climbhands_test: case %d is not on this map\n", only);
            return;
        }
        st.index = st.last = only;
    }
    st.shots = Cmd_Argc() > 2 && !Q_strcmp(Cmd_Argv(2), "shots");
    Cbuf_InsertText("vr_climb_stamina 0\nvr_climb_free_hand 1\n");
    enter(Step::Give);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_climbhands_test", test_f);
}

} // namespace qvr::climbhandstest
