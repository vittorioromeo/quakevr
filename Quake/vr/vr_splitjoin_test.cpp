// vr_splitjoin_test.cpp -- vr_splitjoin.cpp's tests (gemrev2: moved out of it as they were): vr_split_join_test
// and vr_split_menu_test (splitmenu3), and the join screen's commands' registration.
#include "q_types.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_seat.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_flatholster.hpp"
#include "vr_vkeyboard.hpp"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_k.hpp"
#include "vr_flatplay.hpp"
#include "vr_menuui.hpp"
#include "vr_menupaint.hpp"
#include "vr_api_client.h"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Math/Fmax.hpp"
#include "Zancle/Math/Fmin.hpp"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"
#include "net.h"
#include "cmd.h"
#include "server.h"
#include "console.h"
#include "screen.h"
#include "draw.h"
#include "q_sound.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "host.h"
#include "vr_api_host.h"
#include "vr_testkit.hpp"
#include "vr_scenario.hpp"
#include "pr_comp.h"
#include "progs.h"
#include "vr_progs.hpp"
#include "SDL_gamecontroller.h"
#include "vr_splitjoin_internal.hpp"

namespace qvr::seat
{

using namespace splitjoin;

// ---- the join screen's tests: vr_split_join_test ---------------------------------------------------------------------

namespace
{

// seat-shared: vr_split_join_test's own state machine
struct JoinTest
{
    testkit::Tally tally;
    bool           on            = false;
    int            seats         = 2;
    bool           dm            = false;
    int            stage         = 0;
    int            frames        = 0; // in this stage (its give-up)
    int            wait          = 0; // frames before the next stage (a press's down and up)
    int            pad           = 0; // the pad being joined
    int            releasePad    = -1;
    int            releaseButton = -1;
    int            releaseKey    = -1;    // a keyboard key let go after the wait
    int            slot          = -1;    // the leaving seat's server slot
    bool           wasGame       = false; // a game ran when the test started
    bool           scene         = false; // splitfix: the split_coop scene first (`scene`)
    float yaw = 0.f; // split11: the pad seat's yaw as its holster menu opened (the look stick moves the cursor)
} joinTest;

constexpr int stageFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"

bool jcheck(const bool ok, const char* what)
{
    if (joinTest.tally.check(ok, "split_join_test", what))
    {
        Con_Printf("split_join_test: PASS %s\n", what);
    }
    return ok;
}

void jpress(const int pad, const int button)
{
    IN_MockPadButton(pad, button, true);
    joinTest.releasePad    = pad;
    joinTest.releaseButton = button;
    joinTest.wait          = 4;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] int slotOfSeat(const int s)
{
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return i;
        }
    }
    return -1;
}

void jnext()
{
    joinTest.stage++;
    joinTest.frames = 0;
}

void jfinish()
{
    JoinTest& t = joinTest;
    for (int k = 0; k < 4; k++)
    {
        for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
        {
            IN_MockPadButton(k, b, false);
        }
    }
    for (int s = maxSeats - 1; s > 0; s--)
    {
        leaveSeat(s);
    }
    for (int k = 0; k < 4; k++)
    {
        IN_MockPad(k, false);
    }
    if (key_dest == key_menu)
    {
        backToGame();
    }
    t.on = false;
    t.tally.verdict("split_join_test");
}

void jstage()
{
    JoinTest& t       = joinTest;
    const int lastPad = t.seats - 2;
    switch (t.stage)
    {
        case 0: // no game: one seat; the Multiplayer menu's Splitscreen row opens the screen
            if (t.frames < 2)
            {
                return;
            }
            if (t.scene && !(scenario::active() && sv.active && signedOn(0)))
            {
                // splitfix: a coop test scene running first (his split_coop): its put-back of coop and deathmatch as
                // the new game began was the first splitscreen deathmatch's single spawn
                if (t.frames == 2)
                {
                    Cbuf_AddText("vr_scenario split_coop\n");
                }
                return;
            }
            t.wasGame = sv.active; // (the run may start in a map: then Start Game asks first)
            jcheck(inPlay() == 1, va("start: one seat (%s)", sv.active ? va("a game on %s", sv.name) : "no game"));
            for (int k = 0; k <= lastPad; k++)
            {
                IN_MockPad(k, true);
            }
            jcheck(M_Splitscreen_Shown(), "flatscreen: Multiplayer has the Splitscreen row");
            M_Menu_MultiPlayer_f();
            for (int i = 0; i < 3; i++) // (to the fourth row, from the first)
            {
                M_Keydown(K_DOWNARROW, false);
            }
            M_Keydown(K_ENTER, false);
            jnext();
            return;
        case 1:
            jcheck(M_Splitscreen_Open() && M_Splitscreen_OwnsPads(),
                   "Multiplayer > Splitscreen opens the join screen, which reads the pads");
            jpress(0, SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 2:
            jcheck(seatOfPad(0) == 1 && inPlay() == 2,
                   va("pad 1's A joins it as seat 2 (seat %d, %d in play)", seatOfPad(0) + 1, inPlay()));
            jcheck(M_Splitscreen_Open(), "the A reached no menu (the screen stays up)");
            jpress(0, SDL_CONTROLLER_BUTTON_B);
            jnext();
            return;
        case 3:
            jcheck(!plays(1) && inPlay() == 1 && M_Splitscreen_Open(), "its B leaves seat 2 (the screen stays up)");
            jpress(0, SDL_CONTROLLER_BUTTON_START);
            t.pad = 1;
            jnext();
            return;
        case 4: // the other pads join, one a stage
            if (t.pad == 1)
            {
                jcheck(seatOfPad(0) == 1, "pad 1's Start joins it again as seat 2");
            }
            else
            {
                jcheck(seatOfPad(t.pad - 1) == t.pad, va("pad %d's A joins it as seat %d", t.pad, t.pad + 1));
            }
            if (t.pad <= lastPad)
            {
                jpress(t.pad, SDL_CONTROLLER_BUTTON_A);
                t.pad++;
                return;
            }
            jcheck(inPlay() == t.seats, va("%d seats in play before any game (%d)", t.seats, inPlay()));
            jcheck(sv.active == t.wasGame && M_Splitscreen_Open(), "no game started yet, the screen up");
            if (t.dm)
            {
                jpress(lastPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT); // (the Game row: deathmatch, by a pad: split11)
            }
            jnext();
            return;
        case 5:
            jcheck(screen.dm == t.dm && isDmLevel(splitMapName()) == t.dm,
                   va("the game row: %s on %s", screen.dm ? "deathmatch" : "coop", splitMapName()));
            Cbuf_AddText("screenshot\n"); // (screenshots/: run.sh -Out composes them)
            t.wait = 2;
            jnext();
            return;
        case 6:          // a joined pad's Start starts the game
            if (t.scene) // (over the scene's running game a pad's Start goes back to it: the screen's Start row then)
            {
                screen.cursor = RowStart;
                activate();
                jnext();
                return;
            }
            jpress(lastPad, SDL_CONTROLLER_BUTTON_START);
            jnext();
            return;
        case 7:
        {
            if (m_state == m_confirm && key_dest == key_menu) // (a game ran: "End this game?", answered by the pad's A)
            {
                jcheck(t.wasGame && M_Splitscreen_Open() && M_Splitscreen_OwnsPads(),
                       "a game running: Start asks first, the pads still the screen's");
                jpress(lastPad, SDL_CONTROLLER_BUTTON_A);
                return;
            }
            bool all = sv.active && key_dest == key_game;
            if (t.wasGame) // (the game that ran: its seats signed on there until the new one is up)
            {
                all = all && !ZA_STRCMP(sv.name, splitMapName()) && sv.state == ss_active;
            }
            for (int s = 0; s < t.seats; s++)
            {
                all = all && signedOn(s);
            }
            if (!all)
            {
                return;
            }
            jcheck(!M_Splitscreen_Open(), "Start shut the screen");
            jcheck((deathmatch.value != 0.f) == t.dm && (coop.value != 0.f) == !t.dm && svs.maxclients == maxSeats,
                   va("the game: deathmatch %g, coop %g, maxplayers %d",
                      static_cast<double>(deathmatch.value),
                      static_cast<double>(coop.value),
                      svs.maxclients));
            jcheck(!ZA_STRCMP(sv.name, splitMapName()), va("on the chosen map (%s)", sv.name));
            bool slots = slotOfSeat(0) == 0;
            for (int s = 1; s < t.seats; s++)
            {
                slots = slots && slotOfSeat(s) > 0 && IN_PadSeat(s - 1) == s;
            }
            jcheck(slots, va("each of the %d seats signed on in its own slot, driven by its own pad", t.seats));
            if (t.dm && sv.active && sv.state == ss_active)
            {
                const progs::ServerVm vm; // (the client's frame: the server's edicts)
                // splitfix: each player at a spawn of his own (one spawn for all: the telefrags of his first try)
                float closest = 1e9f;
                bool  alive   = true;
                for (int a = 0; a < t.seats; a++)
                {
                    const int sa = slotOfSeat(a);
                    alive        = alive && sa >= 0 && EDICT_NUM(sa + 1)->v.health > 0.f;
                    for (int b = a + 1; b < t.seats && sa >= 0; b++)
                    {
                        const int sb = slotOfSeat(b);
                        if (sb >= 0)
                        {
                            vec3_t d;
                            VectorSubtract(EDICT_NUM(sa + 1)->v.origin, EDICT_NUM(sb + 1)->v.origin, d);
                            closest = q_min(closest, VectorLength(d));
                        }
                    }
                }
                jcheck(alive && closest > 64.f,
                       va("deathmatch: every player alive at a spawn of his own (the closest two %.0f units apart)",
                          static_cast<double>(closest)));
            }
            t.wait = 8; // (Start let go meanwhile: no seat menu from it)
            jnext();
            return;
        }
        case 8:
        {
            bool menus = key_dest == key_game;
            for (int s = 1; s < t.seats; s++)
            {
                const Scope in(at(s));
                menus = menus && Key_SeatDest() == key_game;
            }
            jcheck(menus, "the Start that began the game opened no menu");
            Cbuf_AddText("screenshot\n");
            t.wait = 2;
            jnext();
            return;
        }
        case 9: // drop out and in over the running game: the screen again
            M_Menu_Splitscreen_f();
            t.slot = slotOfSeat(lastPad + 1);
            jpress(lastPad, SDL_CONTROLLER_BUTTON_B);
            jnext();
            return;
        case 10:
            if (t.slot >= 0 && svs.clients[t.slot].active)
            {
                return;
            }
            jcheck(!plays(lastPad + 1) && inPlay() == t.seats - 1,
                   va("in the game: pad %d's B leaves seat %d, its slot freed", lastPad + 1, lastPad + 2));
            jpress(lastPad, SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 11:
            if (!signedOn(lastPad + 1))
            {
                return;
            }
            jcheck(seatOfPad(lastPad) == lastPad + 1 && slotOfSeat(lastPad + 1) > 0,
                   va("its A joins the running game again (seat %d, slot %d)", lastPad + 2, slotOfSeat(lastPad + 1)));
            jpress(lastPad, SDL_CONTROLLER_BUTTON_START);
            jnext();
            return;
        case 12:
        {
            jcheck(!M_Splitscreen_Open() && key_dest == key_game, "its Start goes back to the game");
            // split21: a controller seat's flat-play layout is next's padflat (its flat keys' gamepad buttons,
            // FLATPLAY.md "A gamepad"): the holster menu on L3, reload on X, as the seat reads them
            {
                const Scope in(at(lastPad + 1));
                const bool  menuL3  = flatplay::keyIs(vr_flat_key_holster_menu, K_LTHUMB);
                const bool  reloadX = flatplay::keyIs(vr_flat_key_reload, K_XBUTTON);
                jcheck(menuL3 && reloadX,
                       va("seat %d's pad has the holster menu (L3: %d) and reload (X: %d)",
                          lastPad + 2,
                          menuL3 ? 1 : 0,
                          reloadX ? 1 : 0));
            }
            // the holster menu (the weapon wheel) by the pad: L3 held, the look stick pushed right
            IN_MockPadButton(lastPad, SDL_CONTROLLER_BUTTON_LEFTSTICK, true);
            t.wait = 8;
            jnext();
            return;
        }
        case 13: // (the menu open: then the stick, so none of it turns the view before the menu has it)
        {
            {
                const Scope in(at(lastPad + 1));
                t.yaw = cl.viewangles[YAW];
            }
            IN_MockPadAxes(lastPad, 0.f, 0.f, 1.f, 0.f);
            t.wait = 16;
            jnext();
            return;
        }
        case 14:
        {
            {
                const Scope in(at(lastPad + 1));
                const float moved = flatholster::cursorFromMiddleX();
                jcheck(flatholster::open() && moved > 20.f && ZA_MATH_FABSF(cl.viewangles[YAW] - t.yaw) < 0.5f,
                       va("seat %d: L3, holster menu %d; look stick, cursor %.0f, view %.1f",
                          lastPad + 2,
                          flatholster::open() ? 1 : 0,
                          static_cast<double>(moved),
                          static_cast<double>(cl.viewangles[YAW] - t.yaw)));
            }
            IN_MockPadAxes(lastPad, 0.f, 0.f, 0.f, 0.f);
            IN_MockPadButton(lastPad, SDL_CONTROLLER_BUTTON_LEFTSTICK, false);
            t.wait = 8;
            jnext();
            return;
        }
        case 15:
            // drop out in the game (no screen), then in again by the pad alone: Start, then A
            t.slot = slotOfSeat(lastPad + 1);
            leaveSeat(lastPad + 1);
            jnext();
            return;
        case 16:
        case 19:
            if (t.slot >= 0 && svs.clients[t.slot].active)
            {
                return;
            }
            jcheck(!plays(lastPad + 1) && IN_PadSeat(lastPad) < 0,
                   va("seat %d left in the game: its pad drives no seat (not seat 1's: %d)",
                      lastPad + 2,
                      IN_PadSeat(lastPad) + 1));
            jpress(lastPad, t.stage == 16 ? SDL_CONTROLLER_BUTTON_START : SDL_CONTROLLER_BUTTON_A);
            jnext();
            return;
        case 17:
        case 20:
        {
            if (!signedOn(lastPad + 1))
            {
                return;
            }
            const bool splitjoinStart = t.stage == 17;
            jcheck(seatOfPad(lastPad) == lastPad + 1 && slotOfSeat(lastPad + 1) > 0 && !M_Splitscreen_Open() &&
                       key_dest == key_game,
                   va("its %s joins the running game directly (seat %d, slot %d, no screen)",
                      splitjoinStart ? "Start" : "A",
                      lastPad + 2,
                      slotOfSeat(lastPad + 1)));
            t.wait = 8; // (let go meanwhile: the press that joined is no press in the seat)
            jnext();
            return;
        }
        case 18:
        case 21:
        {
            const Scope in(at(lastPad + 1));
            jcheck(Key_SeatDest() == key_game && !Key_Seat()->down[K_ESCAPE] && !Key_Seat()->down[K_ABUTTON],
                   va("the %s that joined opened no seat menu, pressed nothing in the seat", t.stage == 18 ? "Start" : "A"));
            if (t.stage == 18)
            {
                t.slot = slotOfSeat(lastPad + 1);
                leaveSeat(lastPad + 1);
            }
            else
            {
                jfinish();
                return;
            }
            jnext();
            return;
        }
        default:
            jfinish();
            return;
    }
}

// vr_split_join_test <seats 2-4> <coop|dm>: run with no game (-flatscreenmode); it ends with its verdict.
void joinTest_f()
{
    joinTest       = JoinTest{};
    joinTest.seats = Cmd_Argc() > 1 ? CLAMP(2, Q_atoi(Cmd_Argv(1)), maxSeats) : 2;
    joinTest.dm    = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "dm");
    joinTest.scene = Cmd_Argc() > 3 && !ZA_STRCMP(Cmd_Argv(3), "scene");
    joinTest.on    = true;
    screen         = JoinScreen{};
    Con_Printf("split_join_test: started (%d seats, %s%s)\n",
               joinTest.seats,
               joinTest.dm ? "deathmatch" : "coop",
               joinTest.scene ? ", after the split_coop scene" : "");
}

// ---- splitmenu3: vr_split_menu_test [layout] ---------------------------------------------------------------------------
// The reworked screen at this window's size: no part over another, all inside the canvas ("layout": only that). Then a
// map picked by filtering the map list: Splitscreen's Map (Enter, "e1m3" typed by the pad on the on-screen keyboard: X,
// stick, A; menufix1205; the second seat's pad's A takes it) and a 2-seat game started on it; Multiplayer > New Game's
// Level (Enter, the title's "grisly" typed, Enter) and a listen game begun on e1m4. Verdict "split_menu_test: N passed,
// M failed". Run with no game (-flatscreenmode -noudp).
struct SplitMenuTest
{
    bool  on              = false;
    bool  layoutOnly      = false;
    int   stage           = 0;
    int   frames          = 0; // in this stage (its give-up: stageFrames)
    int   wait            = 0;
    int   passed          = 0;
    int   failed          = 0;
    int   releasePad      = -1;
    bool  shot            = false; // (a stage's screenshot asked for: the stage again once it is taken)
    int   padStep         = 0; // menufix1205: the pad typing the filter on the keyboard: its step, the letters typed
    int   typed           = 0;
    float keyboardFlatWas = 0.f; // bugs1207: vr_keyboard_flat before New Game's list's B steps (put back after)
};
SplitMenuTest splitMenuTest; // seat-shared: the one test running

bool splitMenuCheck(const bool ok, const char* what)
{
    ok ? splitMenuTest.passed++ : splitMenuTest.failed++;
    Con_Printf("split_menu_test: %s %s\n", ok ? "ok" : "FAIL", what);
    return ok;
}

void splitMenuFinish()
{
    splitMenuTest.on = false;
    if (splitMenuTest.releasePad >= 0)
    {
        IN_MockPadButton(splitMenuTest.releasePad, SDL_CONTROLLER_BUTTON_A, false);
    }
    testkit::verdict("split_menu_test", splitMenuTest.passed, splitMenuTest.failed);
}

void splitMenuNext(const int wait)
{
    splitMenuTest.stage++;
    splitMenuTest.frames = 0;
    splitMenuTest.wait   = wait;
}

// A screenshot of the screen as this stage finds it (not in the layout-only run): true while it is taken (the stage
// returns and runs again after).
bool splitMenuShot()
{
    if (splitMenuTest.layoutOnly || splitMenuTest.shot)
    {
        splitMenuTest.shot = false;
        return false;
    }
    Cbuf_AddText("screenshot\n");
    splitMenuTest.shot = true;
    splitMenuTest.wait = 3;
    return true;
}

void splitMenuType(const char* text)
{
    for (const char* c = text; *c; c++)
    {
        M_Charinput(*c);
    }
}

// menufix1205: seat 2's pad (mock pad 0) types `text` into the map list's filter as a player would: X shows the
// on-screen keyboard, the left stick steers the menu's cursor onto each key (closed loop: full tilt when far, gentler
// near), A presses it; X again hides it. One step a frame; true once done (its checks made).
bool splitMenuPadTypes(const char* text)
{
    SplitMenuTest& t = splitMenuTest;
    switch (t.padStep)
    {
        case 0:
            t.typed = 0;
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, true);
            t.padStep = 1;
            t.wait    = 2;
            return false;
        case 1:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, false);
            t.padStep = 2;
            t.wait    = 2;
            return false;
        case 2:
            // (in the headset the box's keyboard is the floating one, typed with the lasers: only X's toggle checked)
            splitMenuCheck(VR_ListFilterPadKeyboard() && (VR_IsActive() || qvr::vkeyboard::flatShown()),
                           "seat 2's pad's X shows the on-screen keyboard for the filter");
            if (qvr::vkeyboard::flatShown())
            {
                t.padStep = 3;
                return false;
            }
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, true);
            t.padStep = 5;
            t.wait    = 2;
            return false;
        case 3:
        {
            if (!text[t.typed])
            {
                IN_MockPadAxes(0, 0.f, 0.f, 0.f, 0.f);
                if (splitMenuShot()) // (the keyboard with the text typed)
                {
                    return false;
                }
                splitMenuCheck(!ZA_STRCMP(VR_ListFilterText(VR_LISTFILTER_LEVELS), text),
                               va("the pad typed \"%s\" on it (the box: \"%s\")",
                                  text,
                                  VR_ListFilterText(VR_LISTFILTER_LEVELS)));
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_B, true); // (bugs1207: B hides it, the list stays)
                t.padStep = 5;
                t.wait    = 2;
                return false;
            }
            float x0, y0, x1, y1, cx = 0.f, cy = 0.f;
            if (!qvr::vkeyboard::flatKeyRect(text[t.typed], x0, y0, x1, y1))
            {
                splitMenuCheck(false, va("the keyboard's '%c' key", text[t.typed]));
                t.padStep = 6;
                return false;
            }
            const bool  placed = qvr::menuui::padCursor(cx, cy);
            const float dx = (x0 + x1) * 0.5f - cx, dy = (y0 + y1) * 0.5f - cy;
            const float dist = za::sqrt(dx * dx + dy * dy);
            if (placed && za::fabs(dx) < (x1 - x0) * 0.3f && za::fabs(dy) < (y1 - y0) * 0.3f)
            {
                IN_MockPadAxes(0, 0.f, 0.f, 0.f, 0.f);
                IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true);
                t.padStep = 4;
                t.wait    = 2;
                return false;
            }
            const float tilt = !placed ? 0.5f : dist > 80.f ? 1.f : dist > 25.f ? 0.7f : 0.45f;
            IN_MockPadAxes(0, placed ? dx / dist * tilt : tilt, placed ? dy / dist * tilt : 0.f, 0.f, 0.f);
            return false;
        }
        case 4:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.typed++;
            t.padStep = 3;
            t.wait    = 2;
            return false;
        case 5:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_X, false);
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_B, false);
            t.padStep = 6;
            t.wait    = 2;
            return false;
        default:
            splitMenuCheck(!VR_ListFilterPadKeyboard() && !qvr::vkeyboard::flatShown() && M_Maps_Picking() &&
                               M_Splitscreen_OwnsPads() && !M_Splitscreen_Open(),
                           t.typed ? "B hides it (bugs1207), the map list still open" : "X again hides it");
            if (!VR_ListFilterText(VR_LISTFILTER_LEVELS)[0])
            {
                splitMenuType(text); // (the keyboard failed: the rest of the test goes on typed)
            }
            t.padStep = 0;
            return true;
    }
}

// bugs1207: B on New Game's map list (the menu's own keys, no Splitscreen) while the box's keyboard shows (flat:
// vr_keyboard_flat 2 for the test, X shows it): the keyboard hidden, the list still open; a second B goes back to New
// Game, whose Level's Enter opens the list again. In the headset (its floating keyboard always there) one B goes back.
// One step a frame; true once done (its checks made).
bool splitMenuListBack()
{
    SplitMenuTest& t    = splitMenuTest;
    const bool     flat = !VR_IsActive();
    switch (t.padStep)
    {
        case 0:
            t.keyboardFlatWas = vr_keyboard_flat.value;
            if (flat)
            {
                Cvar_SetValueQuick(&vr_keyboard_flat, 2.f);
                M_Keydown(K_XBUTTON, false);
            }
            t.padStep = 1;
            t.wait    = 2; // (the keyboard drawn: flatShown)
            return false;
        case 1:
            if (flat)
            {
                splitMenuCheck(qvr::vkeyboard::flatShown(), "New Game's map list: X shows the keyboard");
                M_Keydown(K_BBUTTON, false);
                splitMenuCheck(M_Maps_Picking() && !VR_ListFilterPadKeyboard(),
                               "B hides the keyboard, the map list still open (bugs1207)");
            }
            t.padStep = 2;
            t.wait    = 2;
            return false;
        case 2:
            splitMenuCheck(!qvr::vkeyboard::flatShown(), "no keyboard shown");
            M_Keydown(K_BBUTTON, false);
            splitMenuCheck(!M_Maps_Picking() && key_dest == key_menu && m_state == m_gameoptions,
                           flat ? "a second B goes back to New Game" : "B goes back to New Game (the headset's keyboard)");
            Cvar_SetValueQuick(&vr_keyboard_flat, t.keyboardFlatWas);
            gameoptions_cursor = 8; // (Level)
            M_Keydown(K_ENTER, false);
            t.padStep = 3;
            t.wait    = 2;
            return false;
        default:
            t.padStep = 0;
            return true;
    }
}

void splitMenuTestStage()
{
    SplitMenuTest& t = splitMenuTest;
    switch (t.stage)
    {
        case 0:
        {
            if (sv.active)
            {
                if (t.frames % 36 == 1)
                {
                    Cbuf_AddText("disconnect\n"); // (the game running ends first: the start's map may come late)
                }
                return;
            }
            if (!M_Splitscreen_Open())
            {
                M_Menu_Splitscreen_f();
                t.wait = 3; // (drawn first: the VR menu style's column known)
                return;
            }
            char      what[128];
            const int problems = splitLayoutProblems(what, sizeof(what));
            splitMenuCheck(problems == 0,
                           va("Splitscreen laid out in %dx%d (rows %.0f..%.0f, %s): %s",
                              vid.width,
                              vid.height,
                              static_cast<double>(splitLay.top),
                              static_cast<double>(splitLay.bottom),
                              splitLay.compact ? "compact" : "roomy",
                              problems ? what : "no part over another, all inside, the picture beside the seats' text"));
            if (t.layoutOnly)
            {
                Cbuf_AddText("screenshot\n"); // (the screen as checked; then the verdict)
                t.stage = 100;
                t.wait  = 3;
                return;
            }
            IN_MockPad(0, true);
            M_Menu_Splitscreen_f();
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true);
            t.releasePad = 0;
            splitMenuNext(6);
            return;
        }
        case 1:
            if (splitMenuShot())
            {
                return;
            }
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.releasePad = -1;
            splitMenuCheck(M_Splitscreen_Open() && inPlay() == 2, va("a pad's A joins: %d seats", inPlay()));
            screen.cursor = RowMode;
            M_Keydown(K_DOWNARROW, false);
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 2:
            if (t.padStep == 0)
            {
                splitMenuCheck(M_Maps_Picking() && M_Splitscreen_OwnsPads(),
                               "Map's Enter opens the map list as a picker, the pads its");
            }
            if (!splitMenuPadTypes("e1m3"))
            {
                return; // (each frame until typed)
            }
            splitMenuNext(2);
            return;
        case 3:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(M_Maps_ShownCount() >= 1 && !q_strcasecmp(M_Maps_CursorName(), "e1m3"),
                           va("\"e1m3\" typed: %d maps listed (near misses kept: menufix1205), %s the best, selected",
                              M_Maps_ShownCount(),
                              M_Maps_CursorName()));
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, true); // (seat 2's pad)
            t.releasePad = 0;
            splitMenuNext(6);
            return;
        case 4:
            IN_MockPadButton(0, SDL_CONTROLLER_BUTTON_A, false);
            t.releasePad = -1;
            splitMenuCheck(M_Splitscreen_Open() && !q_strcasecmp(splitMapName(), "e1m3") && screen.cursor == RowMap,
                           va("seat 2's pad's A takes it: Splitscreen again on Map, %s (%s)",
                              splitMapName(),
                              M_MapTitle(splitMapName())));
            for (int i = 0; i < 3; i++) // (Map to Start)
            {
                M_Keydown(K_DOWNARROW, false);
            }
            splitMenuCheck(screen.cursor == RowStart, "Down from Map: Skill, Layout, Start Game");
            M_Keydown(K_ENTER, false);
            splitMenuNext(0);
            return;
        case 5:
            if (!(sv.active && sv.state == ss_active && signedOn(0) && signedOn(1)))
            {
                return;
            }
            splitMenuCheck(!q_strcasecmp(sv.name, "e1m3") && inPlay() == 2,
                           va("a 2-seat game on %s (%d seats)", sv.name, inPlay()));
            leaveSeat(1);
            Cbuf_AddText("disconnect\n");
            splitMenuNext(4);
            return;
        case 6:
            if (sv.active)
            {
                return;
            }
            M_Menu_GameOptions_f();
            gameoptions_cursor = 8; // (Level)
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 7:
            if (t.padStep == 0)
            {
                splitMenuCheck(M_Maps_Picking() && !M_Splitscreen_OwnsPads(),
                               "Multiplayer > New Game's Level: Enter opens the map list");
            }
            if (!splitMenuListBack())
            {
                return; // (each frame until done)
            }
            splitMenuCheck(M_Maps_Picking(), "Level's Enter opens it again");
            splitMenuType("grisly");
            splitMenuNext(2);
            return;
        case 8:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(M_Maps_ShownCount() >= 1 && !q_strcasecmp(M_Maps_CursorName(), "e1m4"),
                           va("\"grisly\" typed (a title): %d maps listed (near misses kept), %s the best, selected",
                              M_Maps_ShownCount(),
                              M_Maps_CursorName()));
            M_Keydown(K_ENTER, false);
            splitMenuNext(2);
            return;
        case 9:
            if (splitMenuShot())
            {
                return;
            }
            splitMenuCheck(key_dest == key_menu && m_state == m_gameoptions && gameoptions_cursor == 8 &&
                               !q_strcasecmp(M_GameOptions_MapName(), "e1m4"),
                           va("Enter takes it: New Game again on Level, its map %s", M_GameOptions_MapName()));
            gameoptions_cursor = 0; // (Begin Game)
            M_Keydown(K_ENTER, false);
            splitMenuNext(0);
            return;
        case 10:
            if (!(sv.active && sv.state == ss_active && signedOn(0)))
            {
                return;
            }
            splitMenuCheck(!q_strcasecmp(sv.name, "e1m4") && svs.maxclients >= 2,
                           va("a listen game on %s (%d players)", sv.name, svs.maxclients));
            splitMenuFinish();
            return;
        default:
            splitMenuFinish();
            return;
    }
}

void splitMenuTest_f()
{
    splitMenuTest            = SplitMenuTest{};
    splitMenuTest.layoutOnly = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "layout");
    splitMenuTest.on         = true;
    screen                   = JoinScreen{};
    if (sv.active)
    {
        Cbuf_AddText("disconnect\n"); // (a game running: Start Game would ask first; stage 0 waits for none)
    }
    Con_Printf("split_menu_test: started%s\n", splitMenuTest.layoutOnly ? " (layout)" : "");
}

void splitMenuTestFrame()
{
    SplitMenuTest& t = splitMenuTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        return;
    }
    if (++t.frames > stageFrames)
    {
        splitMenuCheck(false, va("timed out (stage %d)", t.stage));
        splitMenuFinish();
        return;
    }
    splitMenuTestStage();
}

} // namespace

void registerJoinCommands()
{
    Cmd_AddCommand("menu_splitscreen", M_Menu_Splitscreen_f);
    Cmd_AddCommand("vr_split_join_test", joinTest_f);
    Cmd_AddCommand("vr_split_menu_test", splitMenuTest_f); // (splitmenu3)
    registerHotplugCommands();                             // (splitfix: vr_split_hotplug_test)
}

void joinTestFrame()
{
    splitMenuTestFrame(); // (splitmenu3: vr_split_menu_test's)
    JoinTest& t = joinTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        if (--t.wait == 2 && t.releasePad >= 0)
        {
            IN_MockPadButton(t.releasePad, t.releaseButton, false);
            t.releasePad = -1;
        }
        if (t.wait == 2 && t.releaseKey >= 0)
        {
            IN_MockKeyboardKey(t.releaseKey, false);
            t.releaseKey = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        jcheck(false, va("timed out (stage %d)", t.stage));
        jfinish();
        return;
    }
    jstage();
}

} // namespace qvr::seat
