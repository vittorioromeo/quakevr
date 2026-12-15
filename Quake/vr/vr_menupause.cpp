#include "keys.h"
#include "vr_svstatus.hpp"
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "client.h"
#include "host.h"
// vr_menupause.cpp -- vr_menupause_test (menupause, his notes 2026-12-03: "if I swing a melee weapon and I pause while
// the swing is active by opening the menu, the swing will continue in the background"; "if the player was swimming, the
// hands will continue swimming in the background of the menu, and I will hear swimming sounds"). Flat-screen play
// (-flatscreenmode), single player, vrtesthall, holding the axe (the script's impulse 152, 241):
//   swing   the axe's overhead swing started (vr_flat_punch main); a fifth of a second in the menu opens: for a second
//           its clock and the hand stand; the menu closed, it goes on
//   swim    in the pool moving forward (+forward) until a stroke's sound; the menu open two seconds: the stroke's cycle,
//           its sounds and the free hand stand; the menu closed, the strokes go on
// The rule (timescale::gamePaused): vr_gametime stands while the local game does, so every player-driven animation timed
// on it holds. Counted frames, each stage on its condition; a stage's give-up (600 frames) is a FAIL "timed out".

#include "vr_menupause.hpp"

#include "vr_flatplay.hpp"
#include "vr_flatswim.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Fabs.hpp"
#include <glm/geometric.hpp>

namespace qvr::menupause
{
namespace
{

constexpr const char* testName = "menupause_test";
constexpr int         giveUp   = 600; // frames a stage may wait on its condition

struct MenupauseTest
{
    int            stage{0};  // 0 off
    int            frames{0}; // in the stage
    int            held{0};   // frames the stage's wanted key_dest has held (the menu open, or closed)
    double         clock{0.0};
    float          phase{0.f};
    int            sounds{0};
    glm::vec3      hand{0.f};
    testkit::Tally tally;
};
MenupauseTest test; // seat-shared: the local game's

void next(int stage)
{
    test.stage  = stage;
    test.frames = 0;
    test.held   = 0;
}

void end()
{
    Cbuf_AddText("-forward\n");
    test.tally.verdict(testName);
    test.stage = 0;
}

void check(bool ok, const char* what)
{
    test.tally.check(ok, testName, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
}

[[nodiscard]] glm::vec3 handAt(int h)
{
    return hands::current().pos[h];
}

// The stage's wanted key_dest held this many frames (counted from when it first holds).
[[nodiscard]] int heldFor(bool wanted)
{
    test.held = wanted ? test.held + 1 : 0;
    return test.held;
}

void step()
{
    MenupauseTest& t = test;
    switch (t.stage)
    {
        case 1: // the swing started
            Cbuf_AddText("vr_flat_punch main\n");
            next(2);
            return;
        case 2: // a fifth of a second into it: the menu opened
            if (flatplay::punchClock(HAND_MAIN) >= 0.2)
            {
                Cbuf_AddText("togglemenu\n");
                next(3);
            }
            return;
        case 3: // the menu open: the swing stands
        {
            const int n = heldFor(key_dest == key_menu);
            if (n == 4)
            {
                t.clock = flatplay::punchClock(HAND_MAIN);
                t.hand  = handAt(HAND_MAIN);
            }
            else if (n == 4 + 72)
            {
                const double now   = flatplay::punchClock(HAND_MAIN);
                const float  moved = glm::distance(handAt(HAND_MAIN), t.hand);
                check(t.clock > 0.0 && za::fabs(now - t.clock) < 1e-6,
                      va("swing, the menu open a second: its clock stands (%.4f s, then %.4f s)", t.clock, now));
                check(moved < 0.01f, va("swing, the menu open a second: the hand stands (moved %.3f units)", moved));
                Cbuf_AddText("togglemenu\n");
                next(4);
            }
            return;
        }
        case 4: // the menu closed: the swing goes on, to its end
        {
            const int    n   = heldFor(key_dest == key_game);
            const double now = flatplay::punchClock(HAND_MAIN);
            if (n == 6)
            {
                check(now < 0.0 || now > t.clock + 0.02,
                      va("swing, the menu closed: it goes on (%.4f s, then %.4f s)", t.clock, now));
            }
            else if (n > 6 && now < 0.0)
            {
                Cbuf_AddText("setpos 384 -256 -64 0 90 0; noclip; +forward\n");
                next(5);
            }
            return;
        }
        case 5: // swimming forward until a stroke's sound
            if (t.frames == 1)
            {
                t.sounds = flatswim::strokeSoundCount();
            }
            else if (t.frames > 30 && flatswim::swimming() && flatswim::strokeSoundCount() > t.sounds)
            {
                Cbuf_AddText("togglemenu\n");
                next(6);
            }
            return;
        case 6: // the menu open: the strokes stand, no sound
        {
            const int n = heldFor(key_dest == key_menu);
            if (n == 4)
            {
                t.phase  = flatswim::strokePhase();
                t.sounds = flatswim::strokeSoundCount();
                t.hand   = handAt(HAND_OFF);
            }
            else if (n == 4 + 144)
            {
                const float phase = flatswim::strokePhase();
                const int   snd   = flatswim::strokeSoundCount();
                const float moved = glm::distance(handAt(HAND_OFF), t.hand);
                check(za::fabs(phase - t.phase) < 1e-5f,
                      va("swim, the menu open two seconds: the stroke stands (phase %.4f, then %.4f)", t.phase, phase));
                check(snd == t.sounds, va("swim, the menu open: no stroke sound (%d played)", snd - t.sounds));
                check(moved < 0.01f, va("swim, the menu open: the free hand stands (moved %.3f units)", moved));
                Cbuf_AddText("togglemenu\n");
                next(7);
            }
            return;
        }
        case 7: // the menu closed: the strokes go on
        {
            const int n = heldFor(key_dest == key_game);
            if (n == 72)
            {
                const float phase = flatswim::strokePhase();
                const float moved = glm::distance(handAt(HAND_OFF), t.hand);
                check(za::fabs(phase - t.phase) > 0.05f,
                      va("swim, the menu closed a second: the strokes go on (phase %.4f, then %.4f)", t.phase, phase));
                check(moved > 0.5f, va("swim, the menu closed: the free hand strokes (moved %.2f units)", moved));
                end();
            }
            return;
        }
        default:
            return;
    }
}

void menupauseTest_f()
{
    if (!qvr::svstatus::local().singlePlayer() || !flatplay::active() || cls.signon != SIGNONS)
    {
        Con_Printf(
            "%s: FAIL usage: vr_menupause_test in a single player game, -flatscreenmode, map vrtesthall, the axe "
            "held (impulse 152; impulse 241)\n",
            testName);
        testkit::verdict(testName, 0, 1);
        return;
    }
    test = MenupauseTest{};
    next(1);
    Con_Printf("%s: started\n", testName);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_menupause_test", menupauseTest_f);
}

void frame()
{
    if (test.stage == 0 || cls.signon != SIGNONS)
    {
        return;
    }
    test.frames++;
    if (test.frames > giveUp)
    {
        test.tally.check(false, testName, va("stage %d timed out", test.stage));
        end();
        return;
    }
    step();
}

} // namespace qvr::menupause
