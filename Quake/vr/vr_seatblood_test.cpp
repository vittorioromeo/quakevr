// vr_seatblood_test.cpp -- sysseat (archive/ROUND26.md "Per-seat systems"): the blood on you for every splitscreen
// seat, in a mock splitscreen game (the systems audit's part A top 9 / Damage 9).
//
// vr_seat_blood_test (Misc/quakevr/seat_blood_test.sh): run right before `map e1m1` in a local coop game at skill 2
// (maxplayers 4, -flatscreenmode, vr_bench_seed 1): the test waits for the game. Seats 2-4 join by mock pads; seats 1,
// 3 and 4 are unseen and unhurt (notarget, god), seat 1 far away in the north; seat 2 stands right before the start's
// grunt (616 72, skill 2's), who shoots him (his health kept between 40 and 95: his wounds drip while he is hurt).
// - Hits on seat 2, as the server sends them (vr_wounds_test run as seat 2: a shot on him, a shot on the grunt beside
//   him), and the grunt's own shots for some seconds: seat 2's own player's wounds drip (playergore's part), the blood
//   of the grunt's hit is thrown onto him (wounds' per-seat spatters); then the grunt gibbed beside him (the gibs that
//   fly into him counted: they may miss). Seats 1, 3 and 4's gore states unchanged by all of it.
// - A hit on seat 1: its wounds drip; seat 2's unchanged.
// - The map again (`map e1m1`, the seats stay): every seat's own wounds forgotten, the game goes on.
// - Seat 4 leaves and joins again: a hit on it drips in its own part.
// Each step waits on its condition (the seats signed on, drawn, a state reached) or a counted number of frames the game
// logic needs (the grunt's shots, the gibs' flight); a give-up after stepFrames frames fails. Verdict
// "seat_blood_test: N passed, M failed".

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
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "host.h"
#include "vr_playergore.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::seatblood
{

namespace
{

constexpr int         stepFrames  = 72 * 40; // a step's give-up (fixed frames: 40 s of game time)
constexpr int         drawsWanted = 12;      // each seat's draws after a move before its state is read
constexpr int         shotFrames  = 72 * 4;  // the grunt's shots at seat 2 at least this long (game time)
constexpr int         gibFrames   = 72 * 3;  // the gibs' flight and fall
constexpr int         seats       = 4;
constexpr float       gruntAt[2]  = {616.f, 72.f};
constexpr const char* nearSpot    = "568 64 40 0 0 0"; // seat 2: right before the grunt, facing him
constexpr const char* farSpot     = "-272 2928 -40 0 0 0";

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Placed,
    Hits,
    Gibbed,
    Reverse,
    WaitMap,
    WaitLeft,
    WaitRejoined,
    Rejoined,
    WaitAllLeft,
};

// A seat's own gore state: its own player's wounds dripping, the spatters and gib strikes painted onto him.
struct Gore
{
    int wounds   = 0;
    int spatters = 0;
    int gibHits  = 0;
};

// seat-shared: vr_seat_blood_test's own state machine
struct BloodTest
{
    testkit::Tally tally;
    Step           step   = Step::Off;
    int            frames = 0;
    int            grunt  = 0; // the start's grunt's entity
    int            drawnAt[seat::maxSeats]{};
    Gore           base[seat::maxSeats]{};
} test;

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, "seat_blood_test", what))
    {
        Con_Printf("seat_blood_test: PASS %s\n", what);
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

[[nodiscard]] bool allIn()
{
    for (int s = 0; s < seats; s++)
    {
        if (!signedOn(s) || !seat::plays(s))
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] bool drawn(const int n)
{
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (seat::plays(s) && V_SeatViewOf(s)->drawnframes - test.drawnAt[s] < n)
        {
            return false;
        }
    }
    return true;
}

[[nodiscard]] Gore goreOf(const int s)
{
    Gore g;
    {
        const seat::Scope in(seat::at(s));
        g.wounds = playergore::ownWounds();
    }
    wounds::seatBloodCounts(s, g.spatters, g.gibHits);
    return g;
}

[[nodiscard]] bool same(const Gore& a, const Gore& b)
{
    return a.wounds == b.wounds && a.spatters == b.spatters && a.gibHits == b.gibHits;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    const int slot = seat::serverSlot(s);
    return sv.active && slot >= 0 && slot < svs.maxclients && svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
}

void setHealth(const int s, const float h)
{
    if (edict_t* p = playerOf(s))
    {
        p->v.health = h;
    }
}

// The start's grunt: the monster_army nearest its spot (0: none).
[[nodiscard]] int findGrunt()
{
    const progs::ServerVm vm;
    int                   best  = 0;
    float                 bestD = 128.f;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), "monster_army") != 0 || e->v.health <= 0.f)
        {
            continue;
        }
        const float dx = e->v.origin[0] - gruntAt[0], dy = e->v.origin[1] - gruntAt[1];
        const float d = dx * dx + dy * dy;
        if (d < bestD * bestD)
        {
            bestD = za::sqrt(d);
            best  = i;
        }
    }
    return best;
}

// The grunt gibbed where he stands (T_Damage from the world, as vr_hurt does a player).
void gibGrunt()
{
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!fn || test.grunt <= 0 || test.grunt >= qcvm->num_edicts || EDICT_NUM(test.grunt)->free)
    {
        return;
    }
    edict_t* g             = EDICT_NUM(test.grunt);
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(g);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(g);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(qcvm->edicts);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM3)     = 400.f;
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

void report(const int s, const char* when)
{
    const Gore g = goreOf(s);
    Con_Printf("seat_blood_test: %s: seat %d wounds %d spatters %d gib hits %d\n", when, s + 1, g.wounds, g.spatters, g.gibHits);
}

void finish()
{
    for (int s = seat::maxSeats - 1; s >= 1; s--)
    {
        if (seat::plays(s))
        {
            seat::leaveSeat(s);
        }
        IN_MockPad(s - 1, false);
    }
    go(Step::WaitAllLeft);
}

void testFrame()
{
    BloodTest& t = test;
    t.frames++;
    if (t.frames > stepFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        for (int s = 0; s < seats; s++)
        {
            report(s, "at the give-up");
        }
        finish();
        t.step = Step::Off;
        t.tally.verdict("seat_blood_test");
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(sv.active && svs.maxclients >= seats && signedOn(0) && !cls.demoplayback))
            {
                return;
            }
            for (int p = 0; p < seats - 1; p++)
            {
                IN_MockPad(p, true);
                check(seat::joinPad(p) == p + 1, va("seat %d joins by a pad", p + 2));
            }
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            if (!allIn())
            {
                return;
            }
            check(true, "four seats in the game");
            Cbuf_AddText("seat 1 notarget\nseat 3 notarget\nseat 4 notarget\nseat 1 god\nseat 3 god\nseat 4 god\n");
            Cbuf_AddText(va("seat 1 setpos %s\nseat 2 setpos %s\n", farSpot, nearSpot));
            go(Step::Placed);
            return;
        case Step::Placed:
            if (!drawn(drawsWanted))
            {
                return;
            }
            t.grunt = findGrunt();
            check(t.grunt > 0, va("the start's grunt is there (entity %d)", t.grunt));
            for (int s = 0; s < seats; s++)
            {
                t.base[s] = goreOf(s);
            }
            setHealth(1, 95.f);
            Cbuf_AddText("seat 2 vr_wounds_test self 1 20\n");
            if (t.grunt > 0)
            {
                Cbuf_AddText(va("seat 2 vr_wounds_test %d 1 20\n", t.grunt));
            }
            go(Step::Hits);
            return;
        case Step::Hits:
        {
            if (edict_t* p = playerOf(1); p && p->v.health < 40.f)
            {
                p->v.health = 95.f; // (kept hurt, never dead: the grunt goes on shooting)
            }
            const Gore g = goreOf(1);
            if (t.frames < shotFrames || g.wounds <= t.base[1].wounds || g.spatters <= t.base[1].spatters)
            {
                return;
            }
            report(1, "after the hits");
            check(true,
                  va("seat 2's own wounds drip (%d) and a hit's blood is thrown onto him (%d spatters)", g.wounds, g.spatters));
            gibGrunt();
            go(Step::Gibbed);
            return;
        }
        case Step::Gibbed:
        {
            if (edict_t* p = playerOf(1); p && p->v.health < 40.f)
            {
                p->v.health = 95.f;
            }
            if (t.frames < gibFrames)
            {
                return;
            }
            const Gore g = goreOf(1);
            report(1, "after the gibs");
            check(g.wounds > 0 && g.spatters > t.base[1].spatters, "seat 2's gore state has entries after the gibbing");
            Con_Printf("seat_blood_test: gibs that struck seat 2: %d (they may miss)\n", g.gibHits - t.base[1].gibHits);
            for (const int s : {0, 2, 3})
            {
                const Gore o = goreOf(s);
                check(same(o, t.base[s]),
                      va("seat %d's gore state unchanged by seat 2's hits (wounds %d -> %d, spatters %d -> %d, gibs %d -> %d)",
                         s + 1,
                         t.base[s].wounds,
                         o.wounds,
                         t.base[s].spatters,
                         o.spatters,
                         t.base[s].gibHits,
                         o.gibHits));
            }
            t.base[1] = g;
            t.base[0] = goreOf(0);
            setHealth(0, 95.f);
            Cbuf_AddText("vr_wounds_test self 1 20\n");
            go(Step::Reverse);
            return;
        }
        case Step::Reverse:
        {
            if (edict_t* p = playerOf(1); p && p->v.health < 40.f)
            {
                p->v.health = 95.f;
            }
            const Gore g0 = goreOf(0);
            if (g0.wounds <= t.base[0].wounds)
            {
                return;
            }
            const Gore g1 = goreOf(1);
            check(true, va("seat 1's own wounds drip after its hit (%d)", g0.wounds));
            check(g1.wounds == t.base[1].wounds && g1.spatters == t.base[1].spatters,
                  va("seat 2's gore state unchanged by seat 1's hit (wounds %d -> %d, spatters %d -> %d)",
                     t.base[1].wounds,
                     g1.wounds,
                     t.base[1].spatters,
                     g1.spatters));
            Cbuf_AddText("map e1m1\n");
            go(Step::WaitMap);
            return;
        }
        case Step::WaitMap:
        {
            if (t.frames < 2 || !allIn() || !drawn(drawsWanted))
            {
                return;
            }
            bool clean = true;
            for (int s = 0; s < seats; s++)
            {
                clean = clean && goreOf(s).wounds == 0;
            }
            check(clean, "the map again with four seats: every seat's own wounds forgotten");
            seat::leaveSeat(3);
            go(Step::WaitLeft);
            return;
        }
        case Step::WaitLeft:
            if (seat::plays(3) || seat::inPlay() != seats - 1)
            {
                return;
            }
            check(true, "seat 4 left");
            check(seat::joinPad(2) == 3, "seat 4 joins again by its pad");
            go(Step::WaitRejoined);
            return;
        case Step::WaitRejoined:
            if (!allIn() || !drawn(drawsWanted))
            {
                return;
            }
            t.base[3] = goreOf(3);
            t.base[0] = goreOf(0);
            setHealth(3, 95.f);
            Cbuf_AddText("seat 4 vr_wounds_test self 1 20\n");
            go(Step::Rejoined);
            return;
        case Step::Rejoined:
        {
            const Gore g3 = goreOf(3);
            if (g3.wounds <= t.base[3].wounds)
            {
                return;
            }
            check(true, va("seat 4 back: its own wounds drip after its hit (%d)", g3.wounds));
            check(goreOf(0).wounds == t.base[0].wounds, "seat 1's wounds unchanged by seat 4's hit");
            finish();
            return;
        }
        case Step::WaitAllLeft:
            if (seat::inPlay() > 1)
            {
                return;
            }
            check(true, "seats 2-4 left: one seat plays");
            t.step = Step::Off;
            t.tally.verdict("seat_blood_test");
            return;
    }
}

void bloodTest_f()
{
    test = BloodTest{};
    go(Step::WaitGame);
    Con_Printf("seat_blood_test: started\n");
}

} // namespace

} // namespace qvr::seatblood

namespace qvr::seat
{

void registerBloodTest()
{
    Cmd_AddCommand("vr_seat_blood_test", seatblood::bloodTest_f);
}

void bloodTestFrame()
{
    if (seatblood::test.step != seatblood::Step::Off)
    {
        seatblood::testFrame();
    }
}

} // namespace qvr::seat
