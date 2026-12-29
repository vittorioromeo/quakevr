#ifndef QVR_NO_TESTS
namespace qvr
{
class SeatCtx;
}
namespace qvr::toolgun::local
{
bool checkMapReset(const SeatCtx& ctx);
}
#endif
// vr_seat.cpp -- splitscreen seats (vr_seat.hpp; docs/vr-port/SPLITSCREEN.md): the seats, the current one, the
// `seat` command, and vr_seat_test (two seats' state kept apart).
#include "vr_hand_seat_test.hpp"
#include "vr_seat.hpp"
#include "vr_local_motion.hpp"
#include "vr_svstatus.hpp"
#include "sys.h"
#include "vr_seat_dispatch.hpp"
#include "vr_players_iter.hpp"
#include "q_types.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_impulsequeue.h"
#include "keys_seat.h"
#include "menu.h"
#include <stdio.h>
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/String/String.hpp"

#include "vr_avatar.hpp"
#include "vr_bindsetup.hpp"
#include "vr_clientstamp.hpp"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "view.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"
#include "vr_flatholster.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatsight.hpp"
#include "vr_grip.hpp"
#include "vr_hands.hpp"
#include "vr_main.hpp"
#include "vr_handsource.hpp"
#include "vr_netsnap_client.hpp"
#include "vr_ownvolume_wire.hpp"
#include "vr_particles.hpp"
#include "vr_predict_client.hpp"
#include "vr_testkit.hpp"
#include "vr_throw.hpp"
#include "vr_visor.hpp"
#include "vr_playergore.hpp"
#include "vr_pouchitems.hpp"
#include "vr_view.hpp"
#include "edict.h"
#include "q_sound.h"
#include "vr_api_content.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_2.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "cvars/vr_cvars_toolgun.hpp"


#include "SDL_gamecontroller.h"

const clientseat_t* qvr::SeatCtx::sample(const seat::Seat& owner, const refdef_t* activeView, glm::vec3& eye)
{
    const auto* net = seat::netIfMade(owner.index);
    if (!net || net->cstatic.signon != SIGNONS || !net->cstate.worldmodel || !net->entities ||
        net->cstate.viewentity <= 0 || net->cstate.viewentity >= net->cstate.num_entities)
        return nullptr;
    // Before the first view switch a split seat can still see the previous player's view.
    if (!owner.refdefSet && (!activeView || seat::inPlay() > 1))
    {
        const auto& org = net->entities[net->cstate.viewentity].origin;
        eye             = {org[0], org[1], org[2] + net->cstate.viewheight};
    }
    else
    {
        const auto& org = (activeView ? *activeView : owner.refdef).vieworg;
        eye             = {org[0], org[1], org[2]};
    }
    return net;
}

bool qvr::SeatCtx::isRemoteClient() const
{
    return !svstatus::local().active && net_.cstatic.netcon && !net_.cstatic.demoplayback;
}

namespace qvr::seat
{
[[noreturn]] void invalidSeatIndex(int index)
{
    Sys_Error("Invalid local seat %d (expected 0 to %d)", index, maxSeats - 1);
}


namespace
{

// The seats themselves (each seat's state is its own; this is their owner), which one is current and how many play.
struct Seats
{
    Seat     all[maxSeats] = {{0}, {1}, {2}, {3}};
    Seat*    cur           = &all[0];
    unsigned playing       = 1u;               // the seats in play, a bit each (seat 0's always)
    int      pad[maxSeats] = {-1, -1, -1, -1}; // the pad driving each seat 1-3 (-1: none; phase 6's joins)
    int desk = -1; // mixedseats: the seat 1-3 that joined as the desk seat (the desktop's flat player beside a headset; -1: none)
    clientseat_t                net0{};         // seat 0's client: the game's (CL_Init's, Host_Init's), as before
    int                         clockRuns{0};   // the seats' runs of cl.time so far (vr_clientstamp.hpp)
    za::UniquePtr<clientseat_t> nets[maxSeats]; // seats 1-3's, made on first use (~3 MB each: the entity tables)
} seats;                                        // seat-shared: the seats' owner

// Makes a seat current: its input, keys, view... and its client (cl_seat: client.h's cl, cls and entity tables).
// Phase 7: the body posed for the seat leaving parked in its part, the next seat's brought in (vr_avatar.cpp's globals
// are the current seat's body; one seat: never switched, as before).
void makeCurrent(Seat& s)
{
    if (seats.cur != &s)
    {
        // split12: r_refdef is the current seat's (Seat::refdef): the one leaving keeps its own, the one coming in has
        // its own back (a seat never drawn yet takes the one there is)
        auto& view           = r_refdef;
        seats.cur->refdef    = view;
        seats.cur->refdefSet = true;
        if (s.refdefSet)
        {
            view = s.refdef;
        }
        // mixedseats phase 3: with a desk seat, key_dest is the seat's own (the desk player's menu or console is his,
        // the headset player's game runs on under it; every key_dest check answers for the seat it runs for)
        if (seats.desk > 0)
        {
            seats.cur->keyDest = key_dest;
            key_dest           = s.keyDest;
        }
    }
    seats.cur = &s;
    cl_seat   = &netOf(s);
    lookSwitched(s.index); // (splitmenu: the seat's own look in the cvars, vr_seatlook.cpp)
}

// seat <1-4> <command>: runs a command as that seat (its bindings: "seat 2 bind YBUTTON +jump"; its buttons)
void seat_f()
{
    if (Cmd_Argc() < 3)
    {
        Con_Printf("seat <1-%d> <command> : runs a command as that seat (seat 1: the keyboard and mouse)\n", maxSeats);
        return;
    }
    const int n = Q_atoi(Cmd_Argv(1));
    if (n < 1 || n > maxSeats)
    {
        Con_Printf("seat: %d isn't a seat (1-%d)\n", n, maxSeats);
        return;
    }
    // the command line after the seat's number, as typed
    const char* rest = Cmd_Args();
    while (*rest == ' ' || *rest == '\t')
    {
        rest++;
    }
    while (*rest && *rest != ' ' && *rest != '\t')
    {
        rest++;
    }
    const Scope in(at(n - 1));
    Cmd_ExecuteString(rest, src_command);
}

// vr_seat_test's state across its two steps (the queued binds run between them), and +seattest's log
// seat-shared: vr_seat_test's own
struct SeatTest
{
    testkit::Tally tally;
    struct Entry
    {
        int seat, sign, key;
    } log[32]{};
    int       logged  = 0;
    keydest_t keyDest = key_game;
    char      saved[3][256]{};
    bool      had[3]{};
} test; // seat-shared: vr_seat_test's own

constexpr int testKeys[3] = {K_YBUTTON, K_XBUTTON, K_F11};

// +seattest / -seattest <key>: what ran, as which seat
void seattest_f(const int sign)
{
    if (test.logged < static_cast<int>(sizeof(test.log) / sizeof(test.log[0])))
    {
        test.log[test.logged++] = {CL_SeatIndex(), sign, Q_atoi(Cmd_Argv(1))};
    }
}

void seattestDown_f()
{
    seattest_f(1);
}

void seattestUp_f()
{
    seattest_f(-1);
}

bool check(const bool ok, const char* what)
{
    if (test.tally.check(ok, "seat_test", what))
    {
        Con_DPrintf("seat_test: PASS %s\n", what);
    }
    return ok;
}

bool held(const kbutton_t& b)
{
    return (b.state & 1) != 0;
}

void run(const char* text)
{
    Cmd_ExecuteString(text, src_command);
}

// Phase 1: in seat 1 (a Scope), the +commands and the impulse land in seat 1's buttons and none of seat 0's, and the
// reverse; the menu's release (CL_ReleaseMoveButtons) lets go of the current seat's only; scopes nest.
void testButtons()
{
    Seat&     s0       = at(0);
    Seat&     s1       = at(1);
    const int waiting0 = s0.input.impulses.count;

    PerSeat<int, seat::Lifetime::Client, seat::Replication::Local> resetProbe{"seat reset probe"};
    const auto                                                     firstView = currentCtx();
    resetProbe.get(firstView)                                                = 11;
    PerSeat<int, Lifetime::Managed, seat::Replication::Local> isolated;
    isolated.get(firstView) = 17;
    check(&current() == &s0 && CL_SeatInput() == &s0.input, "seat 0 is current outside a seat loop");
    check(&s0.input != &s1.input && s1.index == 1, "seats 0 and 1 have their own input");
    {
        const Scope in1(s1);
        const auto  secondView = currentCtx();
#ifndef QVR_NO_TESTS
        check(toolgun::local::checkMapReset(secondView), "seat 2 client reset clears tool references and pending drags");
        check(flatpress::checkReaches(firstView, secondView), "local button reach and network timeout are seat-local");
        check(lootbeams::checkSeats(firstView, secondView), "each view builds and tracks its own loot beams");
        check(playersteps::checkSeatSteps(firstView, secondView),
              "a local touchdown only suppresses that seat’s duplicate step");
        check(modelcollide::checkSeatMotion(firstView, secondView), "each view has its own hand collision offset");
        check(ragdoll::checkSeatLead(firstView, secondView),
              "only the holding seat leads a body, even when both seats grab it");
        check(foegrab::checkSeatPins(firstView, secondView), "each view has its own enemy grab pins");
#endif
        resetProbe.get(secondView) = 12;
        for (auto* hook = mem::Reset::first(); hook; hook = hook->next())
            if (!ZA_STRCMP(hook->system(), "seat reset probe"))
                hook->run(-1, &secondView);
        check(resetProbe.get(firstView) == 11 && resetProbe.get(secondView) == 0, "a client reset clears only its seat");
        isolated.get(secondView) = 23;
        check(firstView.index() == 0 && secondView.index() == 1 && isolated.get(firstView) == 17 &&
                  isolated.get(secondView) == 23,
              "PerSeat follows the passed view even in a different scope");
        check(&current() == &s1 && CL_SeatInput() == &s1.input, "a scope makes seat 1 current");
        run("+forward 200");
        run("+attack 201");
        run("impulse 7");
        run("impulse 98");
        check(held(s1.input.forward) && !held(s0.input.forward), "+forward in seat 1: seat 1's held, seat 0's not");
        check(held(s1.input.attack) && !held(s0.input.attack), "+attack in seat 1: seat 1's held, seat 0's not");
        qvr_impulsequeue_t& waiting = s1.input.impulses;
        check(waiting.count == 2 && s0.input.impulses.count == waiting0, "two impulses in seat 1: seat 0's unchanged");
        check(QVR_ImpulseTake(&waiting) == 7 && QVR_ImpulseTake(&waiting) == 98 && QVR_ImpulseTake(&waiting) == 0,
              "two impulses in one frame: both kept, taken in order, once");
        for (int i = 1; i <= QVR_IMPULSES_MAX + 2; i++)
        {
            QVR_ImpulseAdd(&waiting, i);
        }
        check(waiting.count == QVR_IMPULSES_MAX && waiting.waiting[0] == 3 &&
                  waiting.waiting[QVR_IMPULSES_MAX - 1] == QVR_IMPULSES_MAX + 2,
              "more impulses than fit: the oldest go");
        QVR_ImpulseKeepNewest(&waiting);
        check(QVR_ImpulseTake(&waiting) == QVR_IMPULSES_MAX + 2 && waiting.count == 0, "only the newest kept");
        check(CL_KeyState(&s1.input.forward) == 0.5f && CL_KeyState(&s0.input.forward) == 0.f,
              "CL_KeyState: seat 1 pressed this frame, seat 0 up");
        {
            const Scope in2(at(2));
            check(&current() == &at(2), "a nested scope makes seat 2 current");
        }
        check(&current() == &s1, "the nested scope gives seat 1 back");
    }
    check(&current() == &s0, "the scope gives seat 0 back");
    run("+back 202");
    check(held(s0.input.back) && !held(s1.input.back), "+back in seat 0: seat 0's held, seat 1's not");
    check(held(s1.input.forward), "seat 1's +forward still held from seat 0");
    {
        const Scope in1(s1);
        check(CL_MoveButtonsHeld() == 1, "seat 1 holds one movement button (its own count)");
        CL_ReleaseMoveButtons();
        check(!held(s1.input.forward) && held(s0.input.back), "the release in seat 1: seat 1's let go, seat 0's held");
        run("-attack 201");
        check(!held(s1.input.attack), "-attack in seat 1 lets go of seat 1's");
    }
    run("-back 202");
    check(!held(s0.input.back) && CL_MoveButtonsHeld() == 0, "-back in seat 0: nothing held");
}

// Phase 2, at once: bindings per seat (bind as seat 2 through `seat`; a copy of seat 0's is the seat's own); the
// `seat` command runs as its seat.
void testBindings()
{
    seatkeys_t* k0 = Key_SeatOf(0);
    seatkeys_t* k1 = Key_SeatOf(1);
    seatkeys_t* k2 = Key_SeatOf(2);
    check(Key_Seat() == k0 && k0 != k1, "seat 0's keys are the current ones; seats have their own");
    for (int i = 0; i < 3; i++)
    {
        const char* b = k0->bindings[testKeys[i]];
        test.had[i]   = b != nullptr;
        q_strlcpy(test.saved[i], b ? b : "", sizeof(test.saved[i]));
    }
    run("seat 2 bind YBUTTON \"+seattest\"");
    check(k1->bindings[K_YBUTTON] && !ZA_STRCMP(k1->bindings[K_YBUTTON], "+seattest") &&
              (test.had[0] ? !ZA_STRCMP(k0->bindings[K_YBUTTON], test.saved[0]) : !k0->bindings[K_YBUTTON]),
          "seat 2 bind YBUTTON: seat 1's binding set, seat 0's as it was");
    run("bind YBUTTON \"+seattest\"");
    run("bind XBUTTON \"+seattest\"");
    run("bind F11 \"+seattest\"");
    run("seat 2 bind F11 \"+seattest\"");
    check(!k1->bindings[K_XBUTTON], "bind XBUTTON as seat 1 (index 0): seat 2's XBUTTON still unbound");

    Key_SeatCopyBindings(2, 0);
    check(Key_SeatHasBindings(2) && k2->bindings[K_XBUTTON] && k2->bindings[K_XBUTTON] != k0->bindings[K_XBUTTON] &&
              !ZA_STRCMP(k2->bindings[K_XBUTTON], k0->bindings[K_XBUTTON]),
          "a copy of seat 0's bindings: the same text, seat 2's own strings");
    run("seat 3 unbind XBUTTON");
    check(!k2->bindings[K_XBUTTON] && k0->bindings[K_XBUTTON], "unbind as seat 3: seat 0's binding kept");
    run("seat 3 unbindall");
    check(!Key_SeatHasBindings(2) && k0->bindings[K_XBUTTON], "unbindall as seat 3: seat 3 has none, seat 0's kept");

    test.logged = 0;
    run("seat 2 +seattest 999");
    check(test.logged == 1 && test.log[0].seat == 1 && test.log[0].key == 999 && &current() == &at(0),
          "seat 2 +seattest: ran as seat index 1, seat 0 current after");
    test.logged = 0;
}

// Phase 2, the devices: with two seats in play, pad 0 drives seat 1 and pad 1 seat 0 (the keyboard player's pad);
// each pad's buttons are its seat's keys, the keyboard's (a real SDL event, handled with seat 1 current) seat 0's;
// each pad's stick moves its seat only, the mouse only seat 0; back to one seat, pad 0 lets go in seat 1 and drives
// seat 0, pad 1 none. Their binds are queued (Key_Event): they run before step 2, which reads +seattest's log.
void testDevices()
{
    seatkeys_t* k0      = Key_SeatOf(0);
    seatkeys_t* k1      = Key_SeatOf(1);
    const int   queued0 = Cbuf_Pending();
    test.keyDest        = key_dest;
    key_dest            = key_game; // (the binds run in the game: restored in step 2)

    setInPlay(2);
    IN_MockPad(0, true);
    IN_MockPad(1, true);
    check(IN_PadSeat(0) == 1 && IN_PadSeat(1) == 0 && IN_PadSeat(2) == -1, "two seats: pad 0 drives seat 1, pad 1 seat 0");

    IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_Y, true);
    IN_Commands();
    check(k1->down[K_YBUTTON] && !k0->down[K_YBUTTON], "pad 0's Y: seat 1's key held, seat 0's not");
    IN_MockPadButton(1, SDL_CONTROLLER_BUTTON_X, true);
    IN_Commands();
    check(k0->down[K_XBUTTON] && !k1->down[K_XBUTTON], "pad 1's X: seat 0's key held, seat 1's not");
    {
        const Scope in1(at(1));
        IN_MockKeyboardKey(K_F11, true);
        check(&current() == &at(1), "the keyboard's event leaves seat 1 current");
    }
    check(k0->down[K_F11] && !k1->down[K_F11], "the keyboard's F11 (seat 1 current): seat 0's key held, seat 1's not");

    // the sticks: pad 0's left stick forward, pad 1's at rest; the mouse moved
    IN_MockPadAxes(0, 0.f, -1.f, 0.f, 0.f);
    IN_Commands();
    k0->mouse_dx = 5;
    usercmd_t cmd0{}, cmd1{};
    {
        const Scope in1(at(1));
        IN_JoyMove(&cmd1);
        IN_MouseMove(&cmd1);
    }
    IN_JoyMove(&cmd0);
    check(cmd1.forwardmove > 0.f && cmd0.forwardmove == 0.f, "pad 0's stick moves seat 1 forward, seat 0 not");
    check(k0->mouse_dx == 5 && k1->mouse_dx == 0, "seat 1's move leaves the mouse's motion to seat 0");
    k0->mouse_dx = 0;
    IN_MockPadAxes(0, 0.f, 0.f, 0.f, 0.f);

    setInPlay(1);
    IN_Commands();
    check(IN_PadSeat(0) == 0 && IN_PadSeat(1) == -1, "one seat: pad 0 drives seat 0 (as before), pad 1 none");
    check(!k1->down[K_YBUTTON] && k0->down[K_YBUTTON] && !k0->down[K_XBUTTON],
          "one seat: pad 0's Y let go in seat 1, held in seat 0; pad 1's X let go in seat 0");

    IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_Y, false);
    IN_MockPadButton(1, SDL_CONTROLLER_BUTTON_X, false);
    IN_Commands();
    IN_MockKeyboardKey(K_F11, false);
    check(!k0->down[K_YBUTTON] && !k0->down[K_F11], "let go: nothing held in seat 0");
    {
        const Scope in1(at(1));
        Cbuf_AddText("+seattest 300\n"); // the queued text ends as seat 1's: step 2 must still run as seat 0
    }
    IN_MockPad(0, false);
    IN_MockPad(1, false);

    // step 2 after the queued binds (vr_mock_key's way: the tail moved to run next)
    const int queued = Cbuf_Pending() - queued0;
    Cbuf_InsertText("vr_seat_test 2");
    Cbuf_TailToFront(queued);
}

// step 2: the binds ran as the seats that pressed them
void testQueued()
{
    struct Want
    {
        int seat, sign, key;
    };
    constexpr Want want[] = {{1, 1, K_YBUTTON},
                             {0, 1, K_XBUTTON},
                             {0, 1, K_F11},
                             {1, -1, K_YBUTTON},
                             {0, 1, K_YBUTTON},
                             {0, -1, K_XBUTTON},
                             {0, -1, K_YBUTTON},
                             {0, -1, K_F11},
                             {1, 1, 300}};
    constexpr int  wanted = static_cast<int>(sizeof(want) / sizeof(want[0]));
    bool           same   = test.logged == wanted;
    for (int i = 0; same && i < wanted; i++)
    {
        same = test.log[i].seat == want[i].seat && test.log[i].sign == want[i].sign && test.log[i].key == want[i].key;
    }
    if (!same)
    {
        for (int i = 0; i < test.logged; i++)
        {
            Con_Printf("seat_test: ran %c%d as seat %d\n",
                       test.log[i].sign > 0 ? '+' : '-',
                       test.log[i].key,
                       test.log[i].seat);
        }
    }
    check(same, "the queued binds ran as the seats that pressed them, in order (pad 0's in seat 1 then 0)");
    check(&current() == &at(0), "step 2 runs as seat 0 after a queue ending in seat 1's");

    // restore: seat 0's three bindings, the other seats' none, key_dest
    for (int i = 0; i < 3; i++)
    {
        Key_SetBinding(testKeys[i], test.had[i] ? test.saved[i] : nullptr);
    }
    for (int s = 1; s < maxSeats; s++)
    {
        const Scope in(at(s));
        run("unbindall");
    }
    key_dest    = test.keyDest;
    test.logged = 0;
    test.tally.verdict("seat_test");
}

// Phase 3: the view and the HUD. As seat 1 (a Scope): a centre print, +showscores, v_cshift, a hit on the visor and
// the lean command land in seat 1's and leave seat 0's as they were, and the reverse for seat 0's; each seat's window
// area is the whole window (no layout yet); a fresh seat's view starts as Quake's (the contents tint). Every seat's
// state is put back after.
void testViewHud()
{
    Seat&            s0    = at(0);
    Seat&            s1    = at(1);
    const seatview_t view0 = s0.view, view1 = s1.view;
    const seathud_t  hud0 = s0.hud, hud1 = s1.hud;

    check(V_SeatView() == &s0.view && SCR_SeatHud() == &s0.hud && V_SeatViewOf(1) == &s1.view &&
              SCR_SeatHudOf(1) == &s1.hud && &s0.view != &s1.view,
          "the view and HUD accessors: seat 0's current, each seat its own");
    check(at(3).view.contents.destcolor[0] == 130 && at(3).view.contents.destcolor[2] == 50 &&
              at(3).view.contents.percent == 0,
          "a fresh seat's contents tint is Quake's (130 80 50, 0)");
    {
        const Scope in1(s1);
        SCR_CenterPrint("seat two\nsays hello");
        check(ZA_STRCMP(s1.hud.centerstring, "seat two\nsays hello") == 0 && s1.hud.center_lines == 2 &&
                  ZA_STRCMP(s0.hud.centerstring, hud0.centerstring) == 0 && s0.hud.center_lines == hud0.center_lines,
              "a centre print in seat 1: seat 1's text and lines, seat 0's unchanged");
        check(s1.hud.centertime_off > 0.f && s0.hud.centertime_off == hud0.centertime_off, "its time is seat 1's alone");
        SCR_ClearCenterString();
        check(s1.hud.centertime_off == 0.f, "the clear in seat 1 clears seat 1's");
        run("+showscores");
        check(s1.hud.showscores && !s0.hud.showscores, "+showscores in seat 1: seat 1's scores shown, seat 0's not");
        run("-showscores");
        run("vr_comfort_fade 2");
        check(s1.view.comfort.fadeEnd - s1.view.comfort.fadeStart > 1.999 &&
                  s1.view.comfort.fadeEnd - s1.view.comfort.fadeStart < 2.001 &&
                  s0.view.comfort.fadeEnd == view0.comfort.fadeEnd,
              "a scripted teleport darkens only the receiving seat");
        run("v_cshift 10 20 30 40");
        check(s1.view.contents.destcolor[1] == 20 && s1.view.contents.percent == 40 &&
                  s0.view.contents.destcolor[1] == view0.contents.destcolor[1] &&
                  s0.view.contents.percent == view0.contents.percent,
              "v_cshift in seat 1: seat 1's contents tint, seat 0's unchanged");
        const int pending0 = [&]
        {
            const Scope back0(s0);
            return visor::damagePending();
        }();
        const int pending1 = visor::damagePending();
        visor::onDamage(3, 4);
        const int after0 = [&]
        {
            const Scope back0(s0);
            return visor::damagePending();
        }();
        check(visor::damagePending() == pending1 + 7 && after0 == pending0, "a hit on seat 1's visor: seat 0's has none");
        run("+flatleanright");
        check(flatmove::leanCommand() == 1, "+flatleanright in seat 1: seat 1 leans");
    }
    check(flatmove::leanCommand() == 0, "seat 0 does not lean with seat 1");
    run("+flatleanleft");
    check(flatmove::leanCommand() == -1 &&
              [&]
    {
        const Scope in1(s1);
        return flatmove::leanCommand() == 1;
    }(),
          "+flatleanleft in seat 0: seat 0's, seat 1's still right");
    run("-flatleanleft");
    {
        const Scope in1(s1);
        run("-flatleanright");
        V_ResetEffects();
        check(s1.view.contents.percent == 0 && s0.view.contents.percent == view0.contents.percent,
              "V_ResetEffects in seat 1 resets seat 1's view only");
    }
    vrect_t r0{}, r1{};
    SCR_SeatRect(0, &r0);
    SCR_SeatRect(1, &r1);
    check(r0.x == 0 && r0.y == 0 && r1.x == r0.x && r1.y == r0.y && r1.width == r0.width && r1.height == r0.height,
          "every seat's window area is the whole window (layouts undecided)");
    // (seat 1's visor keeps its 7 pending: its frame runs only for a seat in play)
    s0.view = view0;
    s1.view = view1;
    s0.hud  = hud0;
    s1.hud  = hud1;
}

bool noneMadeFrom(Seat& s, const Part first)
{
    bool none = true;
    for (int p = static_cast<int>(first); p < static_cast<int>(Part::Count); ++p)
    {
        const bool made = s.parts[p].get() != nullptr;
        if (made)
        {
            Con_Printf("seat_test: seat %d has part %d (vr_seat.hpp's Part) made\n", s.index + 1, p);
        }
        none = none && !made;
    }
    return none;
}

// Phase 4a: flat play. A fresh seat's flat play starts as the mode's defaults; as seat 1 (a Scope) +flatcrouch,
// +flatholsters and the ironsight's base field of view land in seat 1's and leave seat 0's as they were; seat 1
// letting go leaves seat 0's held; each seat its own parts, made only where its code ran. Seat 0's left as it was.
void testFlat()
{
    Seat&       s0      = at(0);
    Seat&       s1      = at(1);
    const auto  slot    = [](Seat& s, const Part p) { return s.parts[static_cast<int>(p)].get(); };
    const float fov0    = flatsight::hipFov();
    const bool  crouch0 = flatplay::crouchCommand(), holster0 = flatholster::holdCommand();
    {
        const Scope in2(at(2));
        check(!flatplay::crouchCommand() && !flatholster::holdCommand() && flatsight::hipFov() == 90.f &&
                  flatplay::crouchRatio() == 0.f && flatplay::proneRatio() == 0.f,
              "a fresh seat's flat play: no crouch or holster command, the sight's base FOV 90, standing");
    }
    {
        const Scope in1(s1);
        run("+flatcrouch");
        run("+flatholsters");
        (void)flatsight::fov(55.f);
        check(flatplay::crouchCommand() && flatholster::holdCommand() && flatsight::hipFov() == 55.f,
              "as seat 1: +flatcrouch, +flatholsters and the sight's base FOV are seat 1's");
    }
    check(flatplay::crouchCommand() == crouch0 && flatholster::holdCommand() == holster0 && flatsight::hipFov() == fov0,
          "seat 0's crouch and holster commands and its sight unchanged by seat 1's");
    run("+flatcrouch");
    {
        const Scope in1(s1);
        run("-flatcrouch");
        run("-flatholsters");
        check(!flatplay::crouchCommand() && !flatholster::holdCommand(), "seat 1 lets go of its own");
    }
    check(flatplay::crouchCommand(), "seat 0's +flatcrouch still held after seat 1's -flatcrouch");
    run("-flatcrouch");
    check(flatplay::crouchCommand() == crouch0, "seat 0 lets go of its own");
    bool apart = true;
    for (const Part p : {Part::FlatPlay, Part::FlatHolster, Part::FlatSight})
    {
        apart = apart && slot(s0, p) != nullptr && slot(s1, p) != nullptr && slot(s0, p) != slot(s1, p);
    }
    check(apart, "flat play, the holsters and the sight: each seat's own part");
    check(noneMadeFrom(at(3), Part::FlatPlay), "seat 3 has none of flat play's parts made (no code of it ran as seat 3)");
}

// Phase 4b: the hands. As seat 1 (a Scope) the play space's turn (the rig), a hand's source this frame, its measured
// frame (the grip's) and a throw's motion sample land in seat 1's and leave seat 0's as they were; each seat its own
// parts, made only where its code ran.
void testHands()
{
    Seat&                    s0      = at(0);
    Seat&                    s1      = at(1);
    const auto               slot    = [](Seat& s, const Part p) { return s.parts[static_cast<int>(p)].get(); };
    constexpr int            hand    = 1;
    const float              yaw0    = hands::playSpaceYaw();
    const handsource::Source source0 = handsource::source(hand);
    const float              radius0 = grip::ownFrame(hand).channelRadius;
    const double             thrown0 = throwing::latestTime(hand);
    {
        const Scope in1(s1);
        check(hands::playSpaceYaw() == 0.f && handsource::source(hand) == handsource::Source::Tracked &&
                  grip::ownFrame(hand).channelRadius == 0.f && throwing::latestTime(hand) == 0.0,
              "a fresh seat's hands: no turn, tracked, no measured frame, no throw's samples");
        hands::setPlaySpaceYaw(10.f);
        handsource::mark(hand, handsource::Source::Action, "seat test");
        grip::HandFrame f = grip::ownFrame(hand);
        f.channelRadius   = radius0 + 7.f;
        grip::setHandFrame(hand, f);
        throwing::sample(hand, thrown0 + 12345.0, throwing::Motion{}, throwing::Motion{});
        check(hands::playSpaceYaw() == 10.f && handsource::source(hand) == handsource::Source::Action &&
                  grip::ownFrame(hand).channelRadius == radius0 + 7.f && throwing::latestTime(hand) == thrown0 + 12345.0,
              "as seat 1: the play space's turn, the hand's source, its frame and a throw's sample are seat 1's");
    }
    check(hands::playSpaceYaw() == yaw0 && handsource::source(hand) == source0 &&
              grip::ownFrame(hand).channelRadius == radius0 && throwing::latestTime(hand) == thrown0,
          "seat 0's turn, hand source, frame and throw samples unchanged by seat 1's");
    bool apart = true;
    for (const Part p : {Part::Hands, Part::HandSource, Part::Grip, Part::Throw})
    {
        apart = apart && slot(s0, p) != nullptr && slot(s1, p) != nullptr && slot(s0, p) != slot(s1, p);
    }
    check(apart, "the rig, the hands' sources, frames and throws: each seat's own part");
    check(noneMadeFrom(at(3), Part::Hands), "seat 3 has none of the hands' parts made (no code of them ran as seat 3)");
}

// Phase 5: each seat its own client. cl, cls and the entity tables follow the current seat (cl_seat: a scope, C's
// CL_SeatSet); a fresh seat's is disconnected, its message buffer its own, its client world empty; what seat 1 writes
// leaves seat 0's as it was; the VR client's parts (the prediction's totals, the snapshots' interpolation) each seat's.
void testNet()
{
    Seat&               s0        = at(0);
    Seat&               s1        = at(1);
    const auto          slot      = [](Seat& s, const Part p) { return s.parts[static_cast<int>(p)].get(); };
    clientseat_t* const n0        = &netOf(s0);
    const auto          currentIs = [](const clientseat_t* net) { return cl_seat == net; };
    // A kept moment of the client's clock (vr_clientstamp.hpp): a map change at 600 s must not hold a button shut till 600.
    ClientStamp pressed;
    check(!pressed.set() && !pressed.within(1e6), "a stamp never marked is long ago");
    pressed.mark();
    check(pressed.set() && pressed.age() == 0.0 && pressed.within(0.25), "a stamp just marked is within any time");
    check(currentIs(n0) && &cl == &n0->cstate && &cls == &n0->cstatic, "seat 0's client is the current one");
    const cactive_t state0  = cls.state;
    const int       msg0    = cls.message.cursize;
    const double    time0   = cl.time;
    const int       vis0    = cl_numvisedicts;
    const float     radius0 = cl_dlights[0].radius;
    entity_t* const ents0   = cl_entities;
    za::U64         n       = 0;
    double          sum     = 0.0;
    predict::correctionTotals(n, sum);
    // Reading the draw clock must leave lazy interpolation storage alone.
    // The snapshot diagnostic below materializes it for the ownership check.
    const auto* before = slot(s0, Part::NetSnapInterp);
    (void)netsnap::interpActive();
    check(slot(s0, Part::NetSnapInterp) == before, "seat 0's draw clock leaves interpolation storage unchanged");
    (void)netsnap::interpNewest();
    {
        const Scope         in1(s1);
        clientseat_t* const n1 = &netOf(s1);
        check(!pressed.set(), "... and long ago by seat 1's clock");
        check(currentIs(n1) && n1 != n0 && &cl == &n1->cstate && &cl_dlights[0] == &n1->dlights[0],
              "a scope makes seat 1's client current");
        check(cls.state == ca_disconnected && cls.demonum == -1 && cls.message.data == n1->messagebuf &&
                  cls.message.maxsize == static_cast<int>(sizeof(n1->messagebuf)) && !cls.netcon && cls.signon == 0,
              "a fresh seat's client: disconnected, out of the demo loop, its own message buffer");
        check(cl_entities == nullptr && cl_numvisedicts == 0 && cl.time == 0.0 && cl.worldmodel == nullptr,
              "a fresh seat's client world: empty");
        cl.time              = time0 + 123.0;
        cl_numvisedicts      = vis0 + 5;
        cl_dlights[0].radius = radius0 + 9.f;
        MSG_WriteByte(&cls.message, clc_nop);
        za::U64 n1c = 1;
        double  s1c = 1.0;
        predict::correctionTotals(n1c, s1c);
        const auto* other = slot(s1, Part::NetSnapInterp);
        check(n1c == 0 && s1c == 0.0 && !netsnap::interpActive(),
              "seat 1's prediction totals and interpolation: its own, empty");
        check(slot(s1, Part::NetSnapInterp) == other, "seat 1's draw clock leaves interpolation storage unchanged");
        (void)netsnap::interpNewest();
        const int was = CL_SeatSet(0);
        check(currentIs(n0) && cl.time == time0, "CL_SeatSet(0) makes seat 0's client current (C's way)");
        CL_SeatSet(was);
        check(currentIs(n1) && cl.time == time0 + 123.0 && cls.message.cursize == 1, "... and seat 1's again after");
        cl.time              = 0.0; // (seat 1's left fresh: the test runs again the same)
        cl_numvisedicts      = 0;
        cl_dlights[0].radius = 0.f;
        SZ_Clear(&cls.message);
    }
    check(pressed.set(), "seat 0's stamp is its own again");
    CL_ClockRestarted();
    check(!pressed.set() && !pressed.within(0.25), "a new map: the last map's stamp is long ago, whatever its time was");
    pressed.mark();
    check(pressed.within(0.25), "... and marks again");
    check(currentIs(n0) && cls.state == state0 && cls.message.cursize == msg0 && cl.time == time0 &&
              cl_numvisedicts == vis0 && cl_dlights[0].radius == radius0 && cl_entities == ents0,
          "seat 0's client unchanged by seat 1's writes (state, message, time, visible entities, lights, entities)");
    bool apart = true;
    for (const Part p : {Part::PredictTotals, Part::NetSnapInterp})
    {
        apart = apart && slot(s0, p) != nullptr && slot(s1, p) != nullptr && slot(s0, p) != slot(s1, p);
    }
    check(apart, "the prediction's totals and the snapshots' interpolation: each seat's own part");
}

// sysseat (the systems audit's per-seat items): the player settings each seat's own (vr_2h_mode, the toolgun's, the
// grips': the splitopts overlay), the ammo pouch's wobble springs, the blood on you and the arms' let-go each seat's
// own parts, the server's map from a player to his local seat.
void testSysseat()
{
    Seat& s0 = at(0);
    Seat& s1 = at(1);
    check(lookVar(&vr_2h_mode) && lookVar(&vr_toolgun_snap) && lookVar(&vr_toolgun_armed_armor) &&
              lookVar(&vr_toolgun_brush_grid) && lookVar(&vr_weapon_anygrip_mode) && lookVar(&vr_flat_1h_axe),
          "the grips' and the toolgun's settings are each seat's own (CVAR_SEATPREF)");
    const float mode0 = vr_2h_mode.value;
    const char* other = mode0 == 0.f ? "1" : "0";
    {
        const Scope in1(s1);
        Cvar_Set("vr_2h_mode", other);
        check(vr_2h_mode.value == Q_atof(other), "vr_2h_mode set as seat 1: seat 1's value while it is current");
    }
    check(vr_2h_mode.value == mode0 && Q_atof(lookString(1, &vr_2h_mode)) == Q_atof(other),
          "seat 0's vr_2h_mode unchanged; seat 1 keeps its own");
    {
        const Scope in1(s1);
        Cvar_SetValue("vr_2h_mode", mode0); // (seat 1's back as seat 0's: the test runs again the same)
    }

    // The fight sounds' own volumes (vr_ownvolume.cpp): one mixer, so seat 0's, whichever seat reads the sound.
    const float headshot0 = vr_headshot_sound.value;
    sfx_t       headshot{};
    q_strlcpy(headshot.name, "vr/headshot.wav", sizeof(headshot.name));
    const auto played = [&headshot]
    {
        int   volume      = 255;
        float attenuation = 1.f + ownvolume::mark;
        return VR_SndOwnVolume(&headshot, &volume, &attenuation) ? volume : 0;
    };
    const int volume0 = played();
    {
        const Scope in1(s1);
        Cvar_SetValue("vr_headshot_sound", headshot0 > 0.5f ? 0.f : 1.f);
        check(played() == volume0, "a headshot read by seat 1: at seat 0's volume, not its own");
        Cvar_SetValue("vr_headshot_sound", headshot0);
    }

    // The pouch: seat 1's moved (its client's clock on), seat 0's springs as they were.
    const glm::vec3 wobble0 = pouchitems::wobble();
    {
        const Scope     in1(s1);
        const double    time1 = cl.time;
        const glm::mat3 axes{1.f};
        for (int i = 0; i < 4; i++)
        {
            cl.time = 100.0 + i / 72.0;
            pouchitems::wobbleStep(glm::vec3{static_cast<float>(i * i) * 2.f, 0.f, 0.f}, axes, 1.f);
        }
        check(glm::length(pouchitems::wobble()) > 0.f, "seat 1's pouch moved: its rounds wobble");
        cl.time = time1;
    }
    check(pouchitems::wobble() == wobble0, "seat 0's pouch's wobble unchanged by seat 1's");

    const auto slot  = [](Seat& s, const Part p) { return s.parts[static_cast<int>(p)].get(); };
    bool       apart = true;
    for (const Part p : {Part::PouchWobble})
    {
        apart = apart && slot(s0, p) != nullptr && slot(s1, p) != nullptr && slot(s0, p) != slot(s1, p);
    }
    {
        const Scope in1(s1);
        check(playergore::ownWounds() == 0, "a fresh seat's own player has no wounds dripping");
    }
    (void)playergore::ownWounds();
    apart = apart && slot(s0, Part::PlayerGore) && slot(s1, Part::PlayerGore) &&
            slot(s0, Part::PlayerGore) != slot(s1, Part::PlayerGore);
    check(apart, "the pouch's springs and the own player's wounds: each seat's own part");
    check(&view::drawnWeaponOf(1, 1) != &view::drawnWeaponOf(0, 1) && avatar::embedArmGapCmOf(1, 1) == 0.f &&
              avatar::embedArmGapCmOf(current().index, 1) == avatar::embedArmGapCm(1),
          "the stab's drawn weapon and the arms' gap read for a seat's own (seat 1's: none drawn, none solved)");
    if (const int entity = localmotion::host().activeEntity(0))
    {
        check(localSeatOf(entity) == 0 && localSeatOf(svstatus::local().capacity + 1) == -1,
              "the host's own player is seat 0's (localSeatOf), no player past the slots");
    }
    else
    {
        check(localSeatOf(1) == -1, "no server: no player is a local seat's (localSeatOf)");
    }
}

// vr_seat_test [2]: phase 1's buttons, phase 2's bindings and devices; then (2, queued by the first) the queued binds'
// seats and the verdict "seat_test: N passed, M failed". No map needed.
void seatTest_f()
{
    if (Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) == 2)
    {
        testQueued();
        return;
    }
    test.tally.reset();
    testButtons();
    testBindings();
    testDevices();
    testViewHud();
    testFlat();
    testHands();
    testNet();
    testSysseat();
}

} // namespace

const refdef_t& projection()
{
    return r_refdef;
}

Seat& current()
{
    return *seats.cur;
}

Seat& at(const int i)
{
    return seats.all[i < 0 ? 0 : i >= maxSeats ? maxSeats - 1 : i];
}

int inPlay()
{
    int n = 0;
    for (int i = 0; i < maxSeats; i++)
    {
        n += plays(i) ? 1 : 0;
    }
    return n;
}

void setInPlay(const int n)
{
    const int k   = n < 1 ? 1 : n > maxSeats ? maxSeats : n;
    seats.playing = (1u << k) - 1u;
    for (int i = 0; i < maxSeats; i++)
    {
        seats.pad[i] = i > 0 && i < k ? i - 1 : -1;
    }
}

bool plays(const int i)
{
    return i >= 0 && i < maxSeats && (seats.playing & (1u << i)) != 0;
}

int padOf(const int i)
{
    return i > 0 && i < maxSeats ? seats.pad[i] : -1;
}

void setPlays(const int i, const bool on, const int pad)
{
    if (i <= 0 || i >= maxSeats)
    {
        return; // (seat 0, the keyboard and mouse, always plays)
    }
    seats.playing = on ? seats.playing | (1u << i) : seats.playing & ~(1u << i);
    seats.pad[i]  = on ? pad : -1;
    if (seats.desk == i)
    {
        endOwnKeyDest(); // (mixedseats: a desk seat comes in again only by setDesk)
    }
    closeMenu(i); // (phase 9: a seat comes in or goes out with its menu shut)
}

void endOwnKeyDest()
{
    // mixedseats phase 3: the desk seat out: key_dest is the one there is again, seat 0's (the headset player's menu or
    // console stays as it was); the desk seat's menu, open as it went, shut (one menu: m_state is the desk's then)
    const int d = seats.desk;
    if (d <= 0)
    {
        return;
    }
    const keydest_t deskDest = seats.cur->index == d ? key_dest : seats.all[d].keyDest;
    if (seats.cur->index != 0)
    {
        key_dest = seats.all[0].keyDest;
    }
    seats.desk = -1;
    for (Seat& s : seats.all)
    {
        s.keyDest = key_game;
    }
    if (deskDest == key_menu && key_dest != key_menu)
    {
        m_state = m_none;
    }
}

void setDesk(const int i)
{
    const int d = i > 0 && i < maxSeats && plays(i) ? i : -1;
    if (d == seats.desk)
    {
        return;
    }
    endOwnKeyDest();
    for (Seat& s : seats.all)
    {
        s.keyDest = key_game; // (phase 3: the seats' own key_dest from now; the current seat's is the live one)
    }
    seats.desk = d;
}

bool ownKeyDest()
{
    return seats.desk > 0;
}

keydest_t keyDestOf(const int i)
{
    const Seat& s = at(i);
    return !ownKeyDest() || &s == seats.cur ? key_dest : s.keyDest;
}

int deskJoined()
{
    return seats.desk > 0 && plays(seats.desk) ? seats.desk : -1;
}

int deskSeat()
{
    const int d = deskJoined();
    return d > 0 && headsetUp() ? d : 0;
}

bool currentIsDesk()
{
    // (asked by vrActive, often: the cheap test first)
    return seats.desk > 0 && seats.cur->index == seats.desk && plays(seats.desk);
}

bool devToolRefused(const char* const tool)
{
    const int s = seats.cur->index;
    if (s == 0)
    {
        return false;
    }
    Con_Printf("%s: a tool of seat 1's player (the headset's in mixed seats); it does not open for seat %d\n", tool, s + 1);
    return true;
}

clientseat_t* netIfMade(const int i)
{
    return i == 0 ? &seats.net0 : i > 0 && i < maxSeats ? seats.all[i].net : nullptr;
}

clientseat_t& netOf(Seat& s)
{
    if (!s.net)
    {
        if (s.index == 0)
        {
            s.net = &seats.net0;
        }
        else
        {
            seats.nets[s.index] = za::makeUnique<clientseat_t>();
            s.net               = seats.nets[s.index].get();
            CL_SeatNetReady(s.net);
        }
    }
    return *s.net;
}

Scope::Scope(int index) : Scope(at(index))
{
}

Scope::Scope(Seat& s) : prev_(seats.cur)
{
    makeCurrent(s);
}

Scope::~Scope()
{
    makeCurrent(*prev_);
}

void registerCommands()
{
    Cmd_AddCommand("seat", seat_f);
    Cmd_AddCommand("vr_seat_test", seatTest_f);
#ifndef QVR_NO_TESTS
    Cmd_AddCommand("vr_seat_matrix", seatMatrix_f);
#endif
    Cmd_AddCommand("+seattest", seattestDown_f);
    Cmd_AddCommand("-seattest", seattestUp_f);
    registerBindCommands();
    registerLookCommands();    // (splitmenu: seat_look, seat_look_reset)
    registerOptsCommands();    // (splitopts: vr_seat_opts_test)
    registerMenuPadCommands(); // (splitmenu2: vr_seat_menupad_test)
}

} // namespace qvr::seat

extern "C" seatinput_t* CL_SeatInput()
{
    return &qvr::seat::current().input;
}

extern "C" seatinput_t* CL_SeatInputOf(const int seat)
{
    return &qvr::seat::at(seat).input;
}

extern "C" seatview_t* V_SeatView()
{
    return &qvr::seat::current().view;
}

extern "C" seatview_t* V_SeatViewOf(const int seat)
{
    return &qvr::seat::at(seat).view;
}

extern "C" seathud_t* SCR_SeatHud()
{
    return &qvr::seat::current().hud;
}

extern "C" seathud_t* SCR_SeatHudOf(const int seat)
{
    return &qvr::seat::at(seat).hud;
}

// The runs of the seats' clocks (vr_clientstamp.hpp), numbered together: one seat's moment is long ago by another's clock.
extern "C" void CL_ClockRestarted(void)
{
    cl_seat->clockrun = ++qvr::seat::seats.clockRuns;
}

extern "C" void CL_ClockMark(double* at, int* run)
{
    clientseat_t& net = *cl_seat;
    if (net.clockrun == 0)
    {
        net.clockrun = ++qvr::seat::seats.clockRuns; // (before its first map: the menus)
    }
    *at  = net.cstate.time;
    *run = net.clockrun;
}

// The seconds since; below 0: from another run of the clock, or never marked (run 0).
extern "C" double CL_ClockAge(double at, int run)
{
    const clientseat_t& net = *cl_seat;
    return run != 0 && run == net.clockrun ? net.cstate.time - at : -1.0;
}

extern "C" int CL_SeatIndex()
{
    return qvr::seat::current().index;
}

extern "C" int CL_SeatSet(const int seat)
{
    const int was = CL_SeatIndex();
    qvr::seat::makeCurrent(qvr::seat::at(seat));
    return was;
}

extern "C" clientseat_t* CL_SeatNetOf(const int seat)
{
    return &qvr::seat::netOf(qvr::seat::at(seat));
}

// The current seat's client (client.h's cl, cls, entity tables): seat 0's until a scope moves it (constant-initialized:
// the game's C code reads it from its first frame).
extern "C" clientseat_t* cl_seat = &qvr::seat::seats.net0; // seat-shared: which seat's client is current

extern "C" int CL_SeatCount()
{
    return qvr::seat::maxSeats;
}

extern "C" int CL_SeatsInPlay()
{
    return qvr::seat::inPlay();
}

extern "C" int CL_SeatPlays(const int seat)
{
    return qvr::seat::plays(seat) ? 1 : 0;
}

extern "C" int CL_SeatDesk()
{
    return qvr::seat::deskSeat();
}

extern "C" int VR_SeatOwnKeyDest()
{
    return qvr::seat::ownKeyDest() ? 1 : 0;
}

extern "C" int VR_SeatKeyDestElsewhere(const int dest)
{
    using namespace qvr::seat;
    if (!ownKeyDest())
    {
        return -1;
    }
    for (int i = 0; i < maxSeats; i++)
    {
        if (i != current().index && plays(i) && keyDestOf(i) == static_cast<keydest_t>(dest))
        {
            return i;
        }
    }
    return -1;
}

extern "C" int CL_SeatPad(const int seat)
{
    return qvr::seat::padOf(seat);
}

extern "C" qboolean CL_SeatHeadless()
{
    return qvr::seat::current().index != 0;
}

extern "C" qboolean CL_SeatDrawn()
{
    // (mixedseats: the desk seat beside a headset is drawn in the window: SCR_DrawDeskSeat)
    return qvr::seat::current().index == 0 || SCR_SeatsDrawn() > 1 || qvr::seat::current().index == CL_SeatDesk();
}

namespace
{
// The events the seats fed to the shared effects this frame (CL_SeatEffectFirst; with tiles drawn only).
struct EffectFed
{
    int kind = -1, key = 0, seat = 0, frame = -1;
    int org[3] = {};
};
constexpr int effectsRemembered = 512;
struct EffectsFed
{
    EffectFed    ring[effectsRemembered];
    unsigned int trailFrame[MAX_EDICTS]{};
    int          next = 0;
    int          lost = 0; // those of this frame forgotten for newer ones: a later view may show them twice
} effectsFed;              // seat-shared: the shared effects' feed, across the seats
} // namespace

extern "C" qboolean CL_SeatEffectFirst(const int kind, const int key, const float* org)
{
    if (!CL_SeatDrawn())
    {
        return false;
    }
    if (SCR_ViewsDrawn() <= 1)
    {
        return true;
    }
    const int seat = qvr::seat::current().index;
    // Continuous trails have exactly one owner per entity and frame.
    if (kind == SEATFX_DEBRIS && !org && key > 0 && key < MAX_EDICTS)
    {
        const auto stamp = static_cast<unsigned int>(host_framecount) + 1u;
        if (effectsFed.trailFrame[key] == stamp)
            return false;
        effectsFed.trailFrame[key] = stamp;
        return true;
    }
    int at[3] = {};
    for (int i = 0; org && i < 3; i++)
    {
        at[i] = static_cast<int>(org[i] < 0.f ? org[i] - 0.5f : org[i] + 0.5f);
    }
    for (const EffectFed& e : effectsFed.ring)
    {
        if (e.frame == host_framecount && e.kind == kind && e.key == key && e.seat != seat && e.org[0] == at[0] &&
            e.org[1] == at[1] && e.org[2] == at[2])
        {
            return false;
        }
    }
    EffectFed& slot = effectsFed.ring[effectsFed.next];
    effectsFed.next = (effectsFed.next + 1) % effectsRemembered;
    if (slot.frame == host_framecount && effectsFed.lost++ % effectsRemembered == 0)
    {
        Con_DPrintf("split screen: over %d effects in a frame (%d forgotten so far)\n", effectsRemembered, effectsFed.lost);
    }
    slot = EffectFed{kind, key, seat, host_framecount, {at[0], at[1], at[2]}};
    return true;
}

namespace
{
// The server events (their bytes) the drawn seats fed this frame, with their lengths (phase 8: CL_SeatFxBegin looks
// ahead for one of them).
struct EventFed
{
    int  frame = -1, seat = 0, length = 0;
    int  command = -1;
    byte payload[128]{};
};
constexpr int eventsRemembered = 256;
struct EventsFed
{
    EventFed ring[eventsRemembered];
    int      next   = 0;
    int      repeat = 0; // the parse under way: a repeat's length (CL_SeatFxRepeat)
} eventsFed;             // seat-shared: the events' feed, across the seats

// The bytes [from, to) of the message (FNV-1a): the event, the same in every seat's client that reads it.
[[nodiscard]] unsigned int eventHash(const int from, const int to)
{
    unsigned int h = 2166136261u;
    for (int i = from; i < to; i++)
    {
        h = (h ^ net_message.data[i]) * 16777619u;
    }
    return h;
}
} // namespace

extern "C" void CL_SeatFxBegin(seatfxmark_t* mark, const int readcount)
{
    mark->on          = SCR_ViewsDrawn() > 1 && CL_SeatDrawn() ? 1 : 0;
    mark->readcount   = readcount;
    mark->vrparticles = mark->on ? qvr::particles::liveCount() : 0;
    mark->particles   = mark->on ? R_ParticleCount() : 0;
    mark->prevrepeat  = eventsFed.repeat;
    mark->repeat      = 0;
    if (mark->on && readcount >= 0)
    {
        // A repeat: the message goes on with the bytes of an event another drawn seat fed this frame (the parse reads
        // as many: the same bytes, the same fields).
        const int seat = qvr::seat::current().index;
        for (const EventFed& e : eventsFed.ring)
        {
            if (e.frame == host_framecount && e.seat != seat && e.length > 0 &&
                e.command == (readcount ? net_message.data[readcount - 1] : -1) &&
                e.length <= net_message.cursize - readcount &&
                ZA_MEMCMP(e.payload, net_message.data + readcount, static_cast<za::SizeT>(e.length)) == 0)
            {
                mark->repeat = e.length;
                break;
            }
        }
    }
    eventsFed.repeat = mark->repeat;
}

extern "C" int CL_SeatFxRepeat()
{
    return eventsFed.repeat;
}

extern "C" void CL_SeatFxEnd(const seatfxmark_t* mark)
{
    eventsFed.repeat = mark->prevrepeat;
    if (!mark->on || mark->readcount < 0 || msg_readcount <= mark->readcount || msg_readcount > net_message.cursize)
    {
        return;
    }
    const int          command = mark->readcount ? net_message.data[mark->readcount - 1] : -1;
    const unsigned int h       = eventHash(mark->readcount, msg_readcount) ^ static_cast<unsigned int>(command);
    if (!CL_SeatEffectFirst(SEATFX_VR, static_cast<int>(h), nullptr))
    {
        qvr::particles::truncate(mark->vrparticles);
        R_ParticleTruncate(mark->particles);
    }
    else if (!mark->repeat && msg_readcount - mark->readcount <= static_cast<int>(sizeof(eventsFed.ring[0].payload)))
    {
        EventFed& slot = eventsFed.ring[eventsFed.next];
        eventsFed.next = (eventsFed.next + 1) % eventsRemembered;
        slot.frame     = host_framecount;
        slot.seat      = qvr::seat::current().index;
        slot.command   = command;
        slot.length    = msg_readcount - mark->readcount;
        ZA_MEMCPY(slot.payload, net_message.data + mark->readcount, static_cast<za::SizeT>(slot.length));
    }
}

extern "C" int CL_SeatListeners(vec3_t org[MAX_SPLITSEATS],
                                vec3_t right[MAX_SPLITSEATS],
                                int    ent[MAX_SPLITSEATS],
                                int    seat[MAX_SPLITSEATS])
{
    if (SCR_SeatsDrawn() <= 1)
    {
        return 0;
    }
    int n = 0;
    for (int s = 0; s < qvr::seat::maxSeats && n < MAX_SPLITSEATS; s++)
    {
        const clientseat_t* c = qvr::seat::plays(s) ? qvr::seat::netIfMade(s) : nullptr;
        const seatview_t*   v = V_SeatViewOf(s);
        if (!c || c->cstatic.signon != SIGNONS || v->drawnframes <= 0)
        {
            continue;
        }
        VectorCopy(v->drawnorg, org[n]);
        VectorCopy(v->drawnright, right[n]);
        ent[n]  = c->cstate.viewentity;
        seat[n] = s; // (seatlocal: whose pad its sounds rumble)
        n++;
    }
    return n;
}

extern "C" int CL_DeskListener(vec3_t org, vec3_t right, int* ent)
{
    const int s = qvr::seat::deskSeat();
    if (s <= 0 || !qvr::seat::plays(s))
    {
        return 0;
    }
    const clientseat_t* c = qvr::seat::netIfMade(s);
    const seatview_t*   v = V_SeatViewOf(s);
    if (!c || c->cstatic.signon != SIGNONS || v->drawnframes <= 0)
    {
        return 0;
    }
    VectorCopy(v->drawnorg, org);
    VectorCopy(v->drawnright, right);
    *ent = c->cstate.viewentity;
    return 1;
}

// Shared posing decisions must be the same whichever view relinks the entity first.
bool qvr::seat::nearView(const glm::vec3& point, float range)
{
    if (range <= 0.f)
        return false;
    const auto nearEye = [&](const float* eye)
    {
        const glm::vec3 d = point - glm::vec3{eye[0], eye[1], eye[2]};
        return glm::dot(d, d) < range * range;
    };
    if (SCR_ViewsDrawn() <= 1)
        return nearEye(projection().vieworg);
    for (int i = 0; i < maxSeats; ++i)
    {
        const clientseat_t* c    = plays(i) ? netIfMade(i) : nullptr;
        const seatview_t*   view = V_SeatViewOf(i);
        if (c && c->cstatic.signon == SIGNONS && view->drawnframes > 0 && nearEye(view->drawnorg))
            return true;
    }
    return false;
}

int qvr::seat::seatOfPlayer(const int ent)
{
    if (ent <= 0 || SCR_ViewsDrawn() <= 1)
    {
        return -1;
    }
    for (int s = 0; s < maxSeats; s++)
    {
        const clientseat_t* c = plays(s) ? netIfMade(s) : nullptr;
        if (c && c->cstatic.signon == SIGNONS && c->cstate.viewentity == ent)
        {
            return s;
        }
    }
    return -1;
}

extern "C" clientseat_t* CL_SeatNetIfMade(const int seat)
{
    return qvr::seat::netIfMade(seat);
}

extern "C" seatkeys_t* Key_Seat()
{
    return &qvr::seat::current().keys;
}

extern "C" seatkeys_t* Key_SeatOf(const int seat)
{
    return &qvr::seat::at(seat).keys;
}

extern "C" qboolean Key_SeatHasBindings(const int seat)
{
    for (const char* b : Key_SeatOf(seat)->bindings)
    {
        if (b)
        {
            return true;
        }
    }
    return false;
}

namespace
{
// split11: a controller seat's own binds for flat play: the buttons no flat key has. The gamepad keys are the VR
// controllers' too (quakevr/vr_bindings.cfg): a button seat 1's copy has unbound or as default.cfg's binding, `stock`,
// takes the flat command; a button he bound himself keeps his. (split21 labels: the rest of split11's table went:
// next's padflat gives those buttons flat keys, vr_flat_key_*, which win over any bind in flat play: B crouch, X
// reload, Y shove, the shoulders the weapon wheels, the d-pad flashlight / grenade / throw / force grab, L3 the holster
// menu, R3 punch, and Back + a button the alt layer. The screens read each button's real action: padRows.)
constexpr qvr::seat::PadAction padDefaults[] = {
    {K_RTRIGGER, "+attack", nullptr, "Fire (right)"},           // (the left mouse button)
    {K_LTRIGGER, "+offhandattack", "+jump", "Off-hand attack"}, // (the right mouse button; default.cfg's +jump)
    {K_ABUTTON, "+jump", nullptr, "Jump"},
    // (Back is the alt layer's +altmodifier, fillPadDefaults' bind; Start the seat's menu: Ironwail maps it, no binding)
};

// split21 labels: the buttons the layout lists (the join screen, the seat menu's Controls page), in order; and the alt
// layer's (Back held), each with its button.
constexpr int padButtons[] =
    {K_RTRIGGER,
     K_LTRIGGER,
     K_ABUTTON,
     K_BBUTTON,
     K_XBUTTON,
     K_YBUTTON,
     K_RSHOULDER,
     K_LSHOULDER,
     K_DPAD_UP,
     K_DPAD_DOWN,
     K_DPAD_LEFT,
     K_DPAD_RIGHT,
     K_LTHUMB,
     K_RTHUMB,
     K_BACK};
constexpr struct
{
    int key, base;
} padAltButtons[] =
    {{K_RTRIGGER_ALT, K_RTRIGGER},
     {K_LTRIGGER_ALT, K_LTRIGGER},
     {K_ABUTTON_ALT, K_ABUTTON},
     // clang-format off
    {K_BBUTTON_ALT, K_BBUTTON}, {K_XBUTTON_ALT, K_XBUTTON}, {K_YBUTTON_ALT, K_YBUTTON}, {K_RSHOULDER_ALT, K_RSHOULDER},
    {K_LSHOULDER_ALT, K_LSHOULDER}, {K_DPAD_UP_ALT, K_DPAD_UP}, {K_DPAD_DOWN_ALT, K_DPAD_DOWN},
    {K_DPAD_LEFT_ALT, K_DPAD_LEFT}, {K_DPAD_RIGHT_ALT, K_DPAD_RIGHT}, {K_LTHUMB_ALT, K_LTHUMB}, {K_RTHUMB_ALT, K_RTHUMB}};
// clang-format on

// The bind a seat joining now gets on `key` (applyPadDefaults on the current seat's): padDefaults' command where it
// applies, else nullptr (the current seat's own).
[[nodiscard]] const char* freshBind(int key)
{
    for (const qvr::seat::PadAction& d : padDefaults)
    {
        const char* b = Key_Seat()->bindings[key];
        if (d.key == key && (!b || !b[0] || (d.stock && !ZA_STRCMP(b, d.stock))))
        {
            return d.command;
        }
    }
    return nullptr;
}

// A button's name as the layout prints it: the d-pad's Up, Down, Left, Right without "DPAD "
[[nodiscard]] const char* padName(int key)
{
    const char* name = Key_KeynumToFriendlyString(key);
    return name + (!ZA_STRNCMP(name, "DPAD ", 5) ? 5 : 0);
}

// The current seat's bindings: the controller layout where a button is unbound or stock.
void applyPadDefaults()
{
    for (const qvr::seat::PadAction& d : padDefaults)
    {
        const char* b = Key_Seat()->bindings[d.key];
        if (!b || !b[0] || (d.stock && !ZA_STRCMP(b, d.stock)))
        {
            Key_SetBinding(d.key, d.command);
        }
    }
}
} // namespace

const qvr::seat::PadAction* qvr::seat::padLayout(int& count)
{
    count = static_cast<int>(za::getArraySize(padDefaults));
    return padDefaults;
}

int qvr::seat::padRows(PadRow* out, int max, bool fresh, bool alt)
{
    const Scope in(at(fresh ? 0 : current().index)); // (fresh: seat 1's flat keys and binds, as a join copies them)
    int         n   = 0;
    auto        add = [&](int key, int base, bool isAlt)
    {
        const char* action = qvr::bindsetup::padButtonAction(key, fresh ? freshBind(key) : nullptr);
        const char* b      = Key_Seat()->bindings[key];
        if (key == K_BACK && b && !ZA_STRCMP(b, "+altmodifier"))
        {
            action = "Alt layer";
        }
        if (n >= max || (isAlt && !action[0]))
        {
            return; // (the alt layer: only its buttons that do something)
        }
        PadRow& r = out[n++];
        r.key     = key;
        r.action  = action[0] ? action : "-";
        q_strlcpy(r.name, padName(base), sizeof(r.name));
    };
    if (alt)
    {
        for (const auto& a : padAltButtons)
        {
            add(a.key, a.base, true);
        }
        return n;
    }
    for (const int k : padButtons)
    {
        add(k, k, false);
    }
    return n;
}

void           applySavedBinds(int s);              // split20 (below)
extern "C" int Key_StringToKeynum(const char* str); // keys.c

extern "C" void Key_SeatCopyBindings(const int to, const int from)
{
    if (Key_SeatOf(to) == Key_SeatOf(from))
    {
        return;
    }
    const int prev = CL_SeatSet(to);
    for (int k = 0; k < MAX_KEYS; k++)
    {
        Key_SetBinding(k, Key_SeatOf(from)->bindings[k]); // (Key_SetBinding: the current seat's, its own copy)
    }
    if (to > 0)
    {
        applyPadDefaults();  // (a controller's seat: split11's layout where seat 1's leaves a button free)
        applySavedBinds(to); // (split20: the buttons its player rebound, as saved)
    }
    CL_SeatSet(prev);
}

// ---- split20: each seat's own controller bindings, saved per seat ----------------------------------------------------
//
// A seat 2-4's pad has its own bind table (seatkeys_t bindings: seat 1's copied at its join, then split11's layout). Once
// its player changes it (its Controller Bindings screen, from its seat menu: bindsEdited), its pad's buttons are that
// seat's for good: the config saves them (Key_WriteBindings: "seat_unbindall 2", then "seat_bind 2 KEY command" for each
// bound pad button) and a later join, in this run or the next, gets them over the copy (Key_SeatCopyBindings). Per seat,
// not per controller: two pads of one model share SDL's GUID, and the seat ("Player 2") is what the screens name.
// Keyboard and mouse keys stay seat 1's (the config's binds, Key Setup).

namespace
{
struct SavedBinds
{
    bool       has{false};       // edited by its player or read from the config: saved, and laid over a join's copy
    za::String bind[MAX_KEYS]{}; // the pad buttons' (the others unused); "" unbound
};
SavedBinds savedBinds[qvr::seat::maxSeats]; // seat-shared: the config's saved bindings by seat number (preferences)

[[nodiscard]] bool padKey(const int k)
{
    return (Key_GetDeviceMaskForKeynum(k) & KDM_GAMEPAD) != 0;
}

void snapshotBinds(const int s)
{
    SavedBinds& sb = savedBinds[s];
    sb.has         = true;
    for (int k = 0; k < MAX_KEYS; k++)
    {
        const char* b = Key_SeatOf(s)->bindings[k];
        sb.bind[k]    = padKey(k) && b ? b : "";
    }
}

[[nodiscard]] int seatArg(const int i)
{
    const int s = Cmd_Argc() > i ? Q_atoi(Cmd_Argv(i)) - 1 : -1;
    return s >= 1 && s < qvr::seat::maxSeats ? s : -1;
}

// seat_unbindall <2-4>: that seat's saved pad bindings emptied (the config's line before its seat_bind lines)
void seatUnbindall_f()
{
    const int s = seatArg(1);
    if (s < 0)
    {
        Con_Printf("seat_unbindall <2-%d> : that seat's saved controller bindings emptied\n", qvr::seat::maxSeats);
        return;
    }
    savedBinds[s]     = SavedBinds{};
    savedBinds[s].has = true;
    qvr::flatplay::seatPadKeysClear(s); // (split21: its flat keys' buttons the cvars' again, until its seat_flatkey lines)
    if (Key_SeatHasBindings(s))
    {
        const int prev = CL_SeatSet(s);
        for (int k = 0; k < MAX_KEYS; k++)
        {
            if (padKey(k))
            {
                Key_SetBinding(k, nullptr);
            }
        }
        CL_SeatSet(prev);
    }
}

// seat_bind <2-4> <key> <command>: a seat's pad button bound (saved; and at once if the seat has its bindings)
void seatBind_f()
{
    const int s = seatArg(1);
    const int k = Cmd_Argc() > 2 ? Key_StringToKeynum(Cmd_Argv(2)) : -1;
    if (s < 0 || k < 0 || !padKey(k))
    {
        Con_Printf("seat_bind <2-%d> <controller key> [command] : that seat's own binding of its pad's button\n",
                   qvr::seat::maxSeats);
        return;
    }
    const char* command   = Cmd_Argc() > 3 ? Cmd_Argv(3) : "";
    savedBinds[s].has     = true;
    savedBinds[s].bind[k] = command;
    if (Key_SeatHasBindings(s))
    {
        const int prev = CL_SeatSet(s);
        Key_SetBinding(k, command[0] ? command : nullptr);
        CL_SeatSet(prev);
    }
}
} // namespace

void applySavedBinds(const int s)
{
    if (s <= 0 || s >= qvr::seat::maxSeats || !savedBinds[s].has)
    {
        return;
    }
    const int prev = CL_SeatSet(s);
    for (int k = 0; k < MAX_KEYS; k++)
    {
        if (padKey(k))
        {
            const za::String& b = savedBinds[s].bind[k];
            Key_SetBinding(k, b.empty() ? nullptr : b.cStr());
        }
    }
    CL_SeatSet(prev);
}

void qvr::seat::bindsEdited()
{
    const int s = current().index;
    if (s > 0 && s < maxSeats)
    {
        snapshotBinds(s);
    }
}

bool qvr::seat::bindsSaved(const int s)
{
    return s > 0 && s < maxSeats && savedBinds[s].has;
}

void qvr::seat::registerBindCommands()
{
    Cmd_AddCommand("seat_bind", seatBind_f);
    Cmd_AddCommand("seat_unbindall", seatUnbindall_f);
    Cmd_AddCommand("seat_flatkey", qvr::flatplay::seatFlatKey_f); // (split21: a seat's own flat keys' buttons)
}

extern "C" void Key_SeatWriteBindings(cfgtext_t* f)
{
    for (int s = 1; s < qvr::seat::maxSeats; s++)
    {
        if (!savedBinds[s].has)
        {
            continue;
        }
        if (Key_SeatHasBindings(s))
        {
            snapshotBinds(s); // (the live table: what the seat plays with now)
        }
        CfgText_Printf(f, "seat_unbindall %d\n", s + 1);
        for (int k = 0; k < MAX_KEYS; k++)
        {
            if (padKey(k) && !savedBinds[s].bind[k].empty())
            {
                CfgText_Printf(f, "seat_bind %d \"%s\" \"%s\"\n", s + 1, Key_KeynumToString(k), savedBinds[s].bind[k].cStr());
            }
        }
        qvr::flatplay::writeSeatPadKeys(f, s); // (split21: its own flat keys' buttons, when it has them)
    }
}
