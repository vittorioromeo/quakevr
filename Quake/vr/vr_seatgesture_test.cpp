// vr_seatgesture_test.cpp -- revseat (docs/vr-port/ROUND28.md "revseat"): vr_seat_gesture_test, what two local players do
// at once stays each one's own (REVIEW_NEXT_1212.md points 2 and 4).
//
// Run before `map e1m1` in a local coop game (maxplayers 2 or more; Misc/quakevr/seat_gesture_test.sh), with a sound
// device (SDL's dummy driver). In the mock headset seat 2 joins as the desk seat (vr_coop_flatseat) and the teleport is
// tested, then the drills; with -flatscreenmode seat 2 joins by a mock pad, the drills alone (no headset, no teleport).
// - The teleport (vr_teleport_enabled 1): seat 1 aims and lets go while seat 2 turns: the one teleport sent is seat 1's, to
//   where seat 1's own hand aims. Seat 2 aims and lets go: seat 2's alone. Both aim, seat 1 lets go first, then seat 2:
//   each lands where its own hand aims.
// - The drills: one in each player's main hand, both spun: each player's motor heard steadily (its flat-out loop's one
//   channel, kept, at its volume). Seat 1's put away: its loops stop, seat 2's go on. Seat 2 leaves: none is left.
// Each step waits on its condition or a counted number of frames of game time; a give-up fails. Verdict
// "seat_gesture_test: N passed, M failed".

#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "bspfile.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "q_sound.h"
#include "render.h"
#include "client.h"
#include "input.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "vr_drillsound.hpp"
#include "vr_geom.hpp"
#include "vr_hand.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_move.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "vr_teleport.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_t.hpp"

#include "Zancle/Math/MinMax.hpp"

namespace qvr::seat
{

namespace
{

constexpr const char* testName     = "seat_gesture_test";
constexpr int         giveUpFrames = 72 * 20; // a step's give-up (20 s of game time)
constexpr int         aimFrames    = 36;      // a teleport's aim held this long
constexpr int         sentFrames   = 12;      // ... its move looked for this long after the let-go
constexpr int         drawnFrames  = 36;      // the drills given and started, drawn in the hands
constexpr int         spinFrames   = 90;      // the bits spun up to full
constexpr int         heardFrames  = 36;      // the loops listened to
constexpr int quietFrames = 108; // player 2 gone: his loops go with his copy (kept a second: vr_mpavatar.cpp staleAfter)
constexpr float leastAhead   = 48.f;   // units: player 1 aims at least this far off
constexpr float aimSlack     = 6.f;    // units: a teleport lands this near its own hand's aim
constexpr int   steadyVolume = 60;     // of 255: a motor flat out, heard
constexpr float deskPitch    = 35.f;   // seat 2 looks down to the floor ahead of him
constexpr int   teleportBit  = 1 << 0; // (vrBits0: vr_client.cpp VRBITS0_TELEPORTING)
constexpr float deskTurn     = 2.f;    // degrees a frame: seat 2 turning under seat 1's aim

enum class Step
{
    Off,
    WaitGame,
    WaitJoin,
    Probe,    // the headset's off hand pitched till it aims at a floor some way off
    Aim,      // the seats of `who` hold +teleport
    Sent,     // the first let go
    SentBoth, // (both held) the second let go
    Give,
    Spin,
    Heard,
    PutAway,
    Heard2,
    Leave,
    Left,
};

// A player's main hand's drill's loops this frame, as the mixer has them.
struct Loops
{
    int playing{0}; // channels
    int loudest{0}; // the loudest's volume (0..255)
};

struct GestureTest
{
    testkit::Tally tally;
    Step           step{Step::Off};
    int            frames{0};
    bool           headset{false};
    int            pitch{56};   // the headset's off hand's (the mock's)
    int            round{0};    // the teleport's: 0 seat 1 aims, 1 seat 2 aims, 2 both
    int            sent[2]{};   // moves with a teleport the server had from each seat since the let-go
    glm::vec3      target[2]{}; // the last one's
    glm::vec3      aim[2]{};    // where each seat's own hand aims, at the let-go
    bool           valid[2]{};  // ... onto a floor
    int            heard[2]{};  // frames each player's motor was heard flat out
    int            most[2]{};   // the most channels its hand had at once
    int            ent[2]{};    // the seats' players
};
GestureTest test; // seat-shared: vr_seat_gesture_test's own state machine

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, testName, what))
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
    return ok;
}

void go(const Step s)
{
    test.step   = s;
    test.frames = 0;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS && n->cstate.viewentity > 0;
}

[[nodiscard]] edict_t* playerOf(const int s)
{
    const int slot = serverSlot(s);
    return sv.active && slot >= 0 && slot < svs.maxclients && svs.clients[slot].active ? svs.clients[slot].edict : nullptr;
}

// Where seat s's own off hand aims a teleport now (teleport::resolve by his hands as they are); false: onto no floor.
[[nodiscard]] bool ownAim(const int s, glm::vec3& spot)
{
    const Scope         in(at(s));
    const hands::State& hs = hands::current();
    if (!hs.valid)
    {
        return false;
    }
    const teleport::Aim a = teleport::resolve(hs.playerOrigin,
                                              hs.pos[HAND_OFF] + hands::forward(hs.rot[HAND_OFF]) * vr_teleport_range.value);
    spot = a.spot;
    return a.landing != teleport::Landing::None;
}

// The teleports the server has from each seat's moves, counted.
void countSent()
{
    for (int s = 0; s < 2; s++)
    {
        edict_t*      p = playerOf(s);
        const VrMove* m = p ? server::clientMove(p) : nullptr;
        if (m && (m->vrBits0 & teleportBit))
        {
            test.sent[s]++;
            test.target[s] = m->teleportTarget;
        }
    }
}

// Seat 2's view turned by `yaw` degrees, looking down to the floor (his hands go with it).
void turnDesk(const float yaw)
{
    const Scope in(at(1));
    cl.viewangles[PITCH] = deskPitch;
    cl.viewangles[YAW]   = anglemod(cl.viewangles[YAW] + yaw);
}

void letGo(const int s)
{
    test.valid[0] = ownAim(0, test.aim[0]);
    test.valid[1] = ownAim(1, test.aim[1]);
    test.sent[0] = test.sent[1] = 0;
    Cbuf_AddText(s == 0 ? "seat 1 -teleport\n" : "seat 2 -teleport\n");
}

// The let-go's one teleport was seat s's, to where his own hand aims.
void checkSent(const int s, const char* when)
{
    const float off   = test.sent[s] ? glm::distance(test.target[s], test.aim[s]) : -1.f;
    const float other = test.sent[s] ? glm::distance(test.target[s], test.aim[1 - s]) : -1.f;
    check(test.valid[s] && glm::distance(test.aim[0], test.aim[1]) > 4.f * aimSlack,
          va("%s: player %d's own hand aims at a floor, not at the other's spot (%.0f units between)",
             when,
             s + 1,
             static_cast<double>(glm::distance(test.aim[0], test.aim[1]))));
    check(test.sent[s] > 0 && off <= aimSlack,
          va("%s: player %d teleports to where his own hand aims (%d sent, %.1f units off; %.0f from the other's aim)",
             when,
             s + 1,
             test.sent[s],
             static_cast<double>(off),
             static_cast<double>(other)));
    check(test.sent[1 - s] == 0, va("%s: player %d does not teleport (%d sent)", when, 2 - s, test.sent[1 - s]));
}

[[nodiscard]] Loops loopsOf(const int ent)
{
    Loops l;
    for (int i = 0; i < NUM_AMBIENTS + MAX_DYNAMIC_CHANNELS; i++)
    {
        const channel_t& c = snd_channels[i];
        if (c.sfx && c.entnum == ent && drillsound::channelHand(c.entchannel) == HAND_MAIN)
        {
            l.playing++;
            l.loudest = za::max(l.loudest, c.master_vol);
        }
    }
    return l;
}

void listen()
{
    S_MixJoin(); // (the channels read on the main thread)
    for (int s = 0; s < 2; s++)
    {
        const Loops l = loopsOf(test.ent[s]);
        test.heard[s] += l.loudest >= steadyVolume ? 1 : 0;
        test.most[s] = za::max(test.most[s], l.playing);
    }
}

void listenAfresh()
{
    test.heard[0] = test.heard[1] = 0;
    test.most[0] = test.most[1] = 0;
}

void finish()
{
    Cbuf_AddText("seat 1 -teleport\nseat 1 -attack\nvr_mock_hand off\n");
    Cvar_SetQuick(&vr_teleport_enabled, "0");
    Cvar_SetQuick(&vr_coop_flatseat, "0");
    if (!test.headset)
    {
        IN_MockPad(0, false);
    }
    go(Step::Off);
    test.tally.verdict(testName);
}

void aimFrame()
{
    GestureTest& t = test;
    if (t.frames == 1)
    {
        if (t.round != 1)
        {
            Cbuf_AddText("seat 1 +teleport\n");
        }
        if (t.round != 0)
        {
            Cbuf_AddText("seat 2 +teleport\n");
        }
        t.sent[0] = t.sent[1] = 0;
    }
    // (turning while seat 1 aims alone; still at the let-go's own frames, so that the aim compared is the one sent)
    turnDesk(t.round == 0 && t.frames < aimFrames - 4 ? deskTurn : 0.f);
    countSent();
    if (t.frames < aimFrames)
    {
        return;
    }
    check(t.sent[0] + t.sent[1] == 0, va("round %d: no teleport while the aim is held", t.round + 1));
    letGo(t.round == 1 ? 1 : 0);
    go(Step::Sent);
}

void testFrame()
{
    GestureTest& t = test;
    if (++t.frames > giveUpFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(t.step)));
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!sv.active || !signedOn(0) || t.frames < 36)
            {
                return;
            }
            t.headset = vrActive();
            if (t.headset)
            {
                Cvar_SetQuick(&vr_coop_flatseat, "1");
            }
            else
            {
                IN_MockPad(0, true);
                check(joinPad(0) == 1, "seat 2 joins by a pad");
            }
            go(Step::WaitJoin);
            return;
        case Step::WaitJoin:
            if (!signedOn(1) || !playerOf(0) || !playerOf(1) || t.frames < 72)
            {
                return;
            }
            t.ent[0] = serverSlot(0) + 1;
            t.ent[1] = serverSlot(1) + 1;
            check(true, t.headset ? "the headset player and the desk player in" : "two flat-screen players in");
            Cbuf_AddText("god\nseat 2 god\nnotarget\nseat 2 notarget\n");
            Cvar_SetQuick(&vr_teleport_enabled, "1");
            go(t.headset ? Step::Probe : Step::Give);
            return;
        case Step::Probe:
        {
            // (a pitch every 6 frames: the hand's pose reached)
            if (t.frames % 6 == 1)
            {
                Cbuf_AddText(va("vr_mock_hand off -0.2 1.2 -0.3 %d 0 0\n", t.pitch));
            }
            glm::vec3 spot{0.f};
            if (t.frames % 6 != 0)
            {
                return;
            }
            if (ownAim(0, spot) && glm::distance(spot, geom::vec(playerOf(0)->v.origin)) > leastAhead)
            {
                go(Step::Aim);
            }
            else if (++t.pitch > 90)
            {
                check(false, "player 1's hand finds no floor to aim at");
                finish();
            }
            return;
        }
        case Step::Aim:
            aimFrame();
            return;
        case Step::Sent:
            countSent();
            if (t.round == 2)
            {
                turnDesk(0.f);
            }
            if (t.frames < sentFrames)
            {
                return;
            }
            checkSent(t.round == 1 ? 1 : 0,
                      t.round == 0   ? "player 1 lets go as player 2 turns"
                      : t.round == 1 ? "player 2 lets go"
                                     : "both aim, player 1 lets go");
            if (t.round == 2)
            {
                letGo(1);
                go(Step::SentBoth);
                return;
            }
            t.round++;
            go(Step::Aim);
            return;
        case Step::SentBoth:
            countSent();
            if (t.frames < sentFrames)
            {
                return;
            }
            checkSent(1, "then player 2 lets go");
            go(Step::Give);
            return;
        case Step::Give:
            if (t.frames == 1)
            {
                Cbuf_AddText(
                    "vr_mock_hand off\nvr_weapon_grip_mode 1\nvr_test_give_wid 14\nvr_test_give_flags 1\n"
                    "seat 1 impulse 149\nseat 2 impulse 149\n");
            }
            else if (t.frames == drawnFrames)
            {
                Cbuf_AddText("seat 1 impulse 230\nseat 2 impulse 230\n");
            }
            else if (t.frames == 2 * drawnFrames)
            {
                Cbuf_AddText("seat 1 +attack\nseat 2 +attack\n");
                go(Step::Spin);
            }
            return;
        case Step::Spin:
            if (t.frames < spinFrames)
            {
                return;
            }
            check(shm != nullptr, "a sound device (run.sh -Sound, SDL_AUDIODRIVER=dummy)");
            listenAfresh();
            go(Step::Heard);
            return;
        case Step::Heard:
            listen();
            if (t.frames < heardFrames)
            {
                return;
            }
            for (int s = 0; s < 2; s++)
            {
                check(t.heard[s] == heardFrames,
                      va("both drill: player %d's motor heard steadily (%d of %d frames)", s + 1, t.heard[s], heardFrames));
                check(t.most[s] > 0 && t.most[s] <= drillsound::LayerCount,
                      va("both drill: player %d's loops one channel each (%d at most)", s + 1, t.most[s]));
            }
            // (seat 1's main hand takes the shotgun: its drill gone from it)
            Cbuf_AddText("seat 1 -attack\nseat 1 impulse 154\n");
            go(Step::PutAway);
            return;
        case Step::PutAway:
            if (t.frames < drawnFrames)
            {
                return;
            }
            listenAfresh();
            go(Step::Heard2);
            return;
        case Step::Heard2:
            listen();
            if (t.frames < heardFrames)
            {
                return;
            }
            check(t.most[0] == 0, va("player 1's drill put away: its loops gone (%d left)", t.most[0]));
            check(t.heard[1] == heardFrames,
                  va("player 1's drill put away: player 2's goes on (%d of %d frames)", t.heard[1], heardFrames));
            if (t.headset)
            {
                Cvar_SetQuick(&vr_coop_flatseat, "0");
            }
            else
            {
                leaveSeat(1);
            }
            go(Step::Leave);
            return;
        case Step::Leave:
            if (!plays(1) && serverSlot(1) < 0)
            {
                go(Step::Left);
            }
            return;
        case Step::Left:
        {
            S_MixJoin();
            const int left = loopsOf(t.ent[1]).playing;
            if (left > 0 && t.frames < quietFrames)
            {
                return;
            }
            check(left == 0,
                  va("player 2 left with his drill running: its loops gone (%d left after %d frames)", left, t.frames));
            finish();
            return;
        }
    }
}

void gestureTest_f()
{
    test = GestureTest{};
    Con_Printf("%s: start\n", testName);
    go(Step::WaitGame);
}

} // namespace

void gestureTestFrame()
{
    if (test.step != Step::Off)
    {
        testFrame();
    }
}

void registerGestureCommands()
{
    Cmd_AddCommand("vr_seat_gesture_test", gestureTest_f);
}

} // namespace qvr::seat
