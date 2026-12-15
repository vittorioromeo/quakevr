// vr_splitshadow_test.cpp -- splitshadow (archive/ROUND26.md "splitshadow"): the map lights' shadows of two splitscreen
// seats standing in different rooms (the perf audit's 4.P1a: the seats share the map-light shadow slots and their
// static atlas; only the first seat's pass had the frame's time step, so a light only the second seat wanted faded out
// in the first's pass, was freed, and was taken and its world depth drawn again in the second's, never fading in).
//
// vr_split_shadow_test (Misc/quakevr/split_shadow_test.sh): run right before `map e1m1` in a local coop game
// (maxplayers 2, -flatscreenmode): the test waits for the game. Seat 2 joins by a mock pad; both seats are made unseen
// and unhurt (notarget, god) and placed apart: seat 1 by the start's grunt room, seat 2 far in the north. After
// settleDraws draws of each seat, the counts (lighting::mapSlotStats) are reset and measureDraws more drawn; then, for
// each seat: its passes ran, no slot was freed and no world depth drawn again in them (the slots steady), it wants map
// lights and every one of them is at full strength for it. The seats' lights differ (the scene's precondition).
// Each step waits on its condition (the game, the seat signed on, the counted draws); a give-up after stepFrames frames
// fails. Verdict "split_shadow_test: N passed, M failed".

#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"

#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "input.h"
#include "vr_svstatus.hpp"
#include "vr_lighting.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Math/MinMax.hpp"

namespace qvr::splitshadow
{

namespace
{

constexpr int         stepFrames   = 72 * 40; // a step's give-up (fixed frames: 40 s of game time)
constexpr int         settleDraws  = 72 * 2; // each seat's draws after the move: the fades (0.4 s) and holds (1 s) done
constexpr int         measureDraws = 72 * 2; // each seat's draws counted
constexpr int         seats        = 2;
constexpr const char* spots[seats] = {"568 64 40 0 0 0", "-272 2928 -40 0 0 0"};

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    Measure,
    Shot,
    WaitLeft,
};

// seat-shared: vr_split_shadow_test's own state machine
struct ShadowTest
{
    testkit::Tally tally;
    Step           step   = Step::Off;
    int            frames = 0;
    int            drawnAt[seat::maxSeats]{};
} test;

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, "split_shadow_test", what))
    {
        Con_Printf("split_shadow_test: PASS %s\n", what);
    }
    return ok;
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
    for (int i = 0; i < seat::maxSeats; i++)
    {
        test.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
    }
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] bool drawn(const int n)
{
    for (int s = 0; s < seats; s++)
    {
        if (V_SeatViewOf(s)->drawnframes - test.drawnAt[s] < n)
        {
            return false;
        }
    }
    return true;
}

void report(const int s)
{
    const lighting::MapSlotStats st = lighting::mapSlotStats(s);
    Con_Printf("split_shadow_test: seat %d: %d passes, %d slots freed, %d world depths drawn, %d lights wanted (%d full):",
               s + 1,
               st.passes,
               st.freed,
               st.redrawn,
               st.wanted,
               st.full);
    for (int i = 0; i < za::min(st.wanted, 8); i++)
    {
        Con_Printf(" %d", st.lights[i]);
    }
    Con_Printf("\n");
}

void finish()
{
    if (seat::plays(1))
    {
        seat::leaveSeat(1);
    }
    IN_MockPad(0, false);
    go(Step::WaitLeft);
}

void testFrame()
{
    ShadowTest& t = test;
    t.frames++;
    if (t.frames > stepFrames && t.step != Step::WaitLeft)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        for (int s = 0; s < seats; s++)
        {
            report(s);
        }
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(qvr::svstatus::local().supports(seats) && signedOn(0) && !cls.demoplayback))
            {
                return;
            }
            IN_MockPad(0, true);
            check(seat::joinPad(0) == 1, "seat 2 joins by a pad");
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            if (!signedOn(1) || !seat::plays(1))
            {
                return;
            }
            Cbuf_AddText("seat 1 notarget\nseat 2 notarget\nseat 1 god\nseat 2 god\n");
            Cbuf_AddText(va("seat 1 setpos %s\nseat 2 setpos %s\n", spots[0], spots[1]));
            go(Step::Placed);
            return;
        case Step::Placed:
            if (!drawn(settleDraws))
            {
                return;
            }
            lighting::resetMapSlotStats();
            go(Step::Measure);
            return;
        case Step::Measure:
        {
            if (!drawn(measureDraws))
            {
                return;
            }
            lighting::MapSlotStats st[seats];
            for (int s = 0; s < seats; s++)
            {
                report(s);
                st[s] = lighting::mapSlotStats(s);
            }
            bool differ = st[0].wanted != st[1].wanted;
            for (int i = 0; i < za::min(st[0].wanted, 8) && !differ; i++)
            {
                bool shared = false;
                for (int j = 0; j < za::min(st[1].wanted, 8); j++)
                {
                    shared = shared || st[1].lights[j] == st[0].lights[i];
                }
                differ = !shared;
            }
            check(differ, "the seats' rooms have different map lights");
            for (int s = 0; s < seats; s++)
            {
                check(st[s].passes >= measureDraws, va("seat %d: a shadow pass each draw (%d)", s + 1, st[s].passes));
                check(st[s].freed == 0,
                      va("seat %d: no map-light slot freed while it stands still (%d)", s + 1, st[s].freed));
                check(st[s].redrawn == 0,
                      va("seat %d: no map light's world depth drawn again while it stands still (%d)", s + 1, st[s].redrawn));
                check(st[s].wanted > 0, va("seat %d: map lights chosen near it (%d)", s + 1, st[s].wanted));
                check(st[s].full == st[s].wanted,
                      va("seat %d: every chosen map light's shadow at full strength (%d of %d)",
                         s + 1,
                         st[s].full,
                         st[s].wanted));
            }
            Cbuf_AddText("screenshot\n"); // both seats' views, for the eye (run.sh -Out)
            go(Step::Shot);
            return;
        }
        case Step::Shot:
            if (drawn(2))
            {
                finish();
            }
            return;
        case Step::WaitLeft:
            if (seat::plays(1) && t.frames <= stepFrames)
            {
                return;
            }
            check(!seat::plays(1), "seat 2 left: one seat plays");
            t.step = Step::Off;
            t.tally.verdict("split_shadow_test");
            return;
    }
}

void shadowTest_f()
{
    test = ShadowTest{};
    go(Step::WaitGame);
    Con_Printf("split_shadow_test: started\n");
}

} // namespace

} // namespace qvr::splitshadow

namespace qvr::seat
{

void registerSplitShadowTest()
{
    Cmd_AddCommand("vr_split_shadow_test", splitshadow::shadowTest_f);
}

void splitShadowTestFrame()
{
    if (splitshadow::test.step != splitshadow::Step::Off)
    {
        splitshadow::testFrame();
    }
}

} // namespace qvr::seat
