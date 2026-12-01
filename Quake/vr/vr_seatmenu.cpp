// vr_seatmenu.cpp -- splitscreen: every seat's menus (phase 9; splitopts, docs/vr-port/SPLITSCREEN.md section 41).
//
// His words (2026-11-29, item 2): "Instead of a completely bespoke menu for other players, would it be possible to
// reuse the menu screens we already have, perhaps cropped? E.g. the player customization menu could be used as is". So
// there is no seat menu of its own any more: the menus are the game's, for any seat.
//   - The seat that opens the menu (its Start, or a command it runs: togglemenu, menu_*) owns it while it is open
//     (VR_MenuSeatNote after its key or command): Key_SeatDest is key_menu for it and key_game for the others, so its
//     pad alone drives the menu (its d-pad, its stick's cursor) and the others play on (or wait: scr_splitpause).
//   - A seat 2-4's menu is drawn in its tile (the seat's pass, VR_SeatMenuDraw: the window is the tile there, so the
//     menu is scaled to fit, the same look); seat 1's as ever, over the whole window.
//   - While it draws and takes keys its seat is current, so its own preferences are in the cvars (vr_seatlook.cpp,
//     CVAR_SEATPREF): Player Appearance, Colours, the HUD, Controls... change that player's alone; its bindings are its
//     own (Key_Seat: Controller Bindings, Key Setup).
//   - What is the machine's stays out of a seat 2-4's menu: Options' display, graphics, brightness, audio, mouse,
//     console and Reset All rows are greyed (menu.c M_Options_IsWindows); its Quit leaves its seat (asked first).
//   - One menu at a time: another seat's Start while a menu is open does nothing; seat 1's console stays his.
//   - scr_splitmenu (archived, default 0): 1 gives the menu to the whole window and any pad (as before phase 9).
//   - scr_splitpause (archived, default 1): an open menu holds the local game while more than one seat plays: 0 never,
//     1 in coop (deathmatch runs on), 2 in coop and deathmatch. Only a game of local players pauses.
// One seat in play: nothing here acts (Key_SeatDest is key_dest, no pause, the menu the window's).
//
// vr_seat_menu_test (Misc/quakevr/seat_menu_test.sh: coop and deathmatch) and vr_seat_opts_test (vr_seatopts_test.cpp)
// check it; verdicts "seat_menu_test: N passed, M failed", "seat_opts_test: ...".
#include "q_types.h"
#include "cvar_type.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_hand.hpp"
#include <stdio.h>
#include "vr_seat.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include "vr_bindpanel.hpp"
#include "vr_bindsetup.hpp"
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "net.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "screen.h"
#include "draw.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_gadget.hpp"
#include "vr_flatholster.hpp"
#include "vr_flatplay.hpp"
#include "vr_flatprocreload.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "vr_menu.hpp"
#include "vr_mpavatar.hpp"
#include "vr_testkit.hpp"
#include "vr_visor.hpp"
#include "vr_api_client.h"

#include "SDL_gamecontroller.h"

cvar_t scr_splitmenu = {"scr_splitmenu", "0", CVAR_ARCHIVE}; // 0: the menu its opener's (its tile, its pad); 1: the window's
cvar_t scr_splitpause = {"scr_splitpause", "1", CVAR_ARCHIVE}; // a menu holds the game: 0 never, 1 coop, 2 coop and dm

namespace qvr::seat
{

namespace
{

// The open menu's seat (one menu at a time).
struct MenuOwner
{
    int  seat      = 0;        // the seat that opened it (0-3)
    int  seen      = key_game; // key_dest when last noted (a change to key_menu: the current seat opened it)
    int  tileDraws = 0;        // the menu drawn in a seat 2-4's tile (vr_seat_menu_test, vr_seat_opts_test)
    bool inTile    = false;    // VR_SeatMenuDraw drawing it now (M_Draw: VR_MenuDrawHere)
};
MenuOwner owner; // seat-shared: the one menu's owner

// splitmenu2: the menu's canvas as last drawn in a seat 2-4's tile (vr_seat_menupad_test maps a spot of the menu to the
// window's pixels by it, as the seat sees it)
struct MenuDrawn
{
    bool            valid = false;
    float           left = 0.f, top = 0.f, width = 1.f, height = 1.f; // the canvas's viewport, window pixels top down
    drawtransform_t t{};
};
MenuDrawn menuDrawn; // seat-shared: the one menu's

[[nodiscard]] bool seatMenus()
{
    // (mixedseats phase 3: beside a desk seat the menu is always its opener's: the desk player's in the window, the
    // headset player's in the headset)
    return (scr_splitmenu.value == 0.f || ownKeyDest()) && inPlay() > 1;
}

} // namespace

void closeMenu(const int i)
{
    // a seat leaving (or coming in) with the menu open as its own: the menu shuts
    if (i > 0 && i < maxSeats && owner.seat == i)
    {
        if (key_dest == key_menu)
        {
            key_dest = key_game;
            m_state  = m_none;
        }
        owner.seat = 0;
        owner.seen = key_dest;
    }
}

int menuTileDraws()
{
    return owner.tileDraws;
}

bool menuToWindow(const float cx, const float cy, float& wx, float& wy)
{
    const MenuDrawn& d = menuDrawn;
    wx                 = (cx * d.t.scale[0] + d.t.offset[0] + 1.f) * 0.5f * d.width + d.left;
    wy                 = (1.f - (cy * d.t.scale[1] + d.t.offset[1])) * 0.5f * d.height + d.top;
    return d.valid;
}

} // namespace qvr::seat

extern "C" int VR_SeatMenusOn()
{
    return qvr::seat::seatMenus() ? 1 : 0;
}

extern "C" int VR_MenuSeatOwner()
{
    return qvr::seat::owner.seat;
}

extern "C" int VR_MenuSeat()
{
    using namespace qvr::seat;
    if (ownKeyDest()) // (mixedseats phase 3: key_dest is the current seat's: an open menu is its own)
    {
        return key_dest == key_menu ? current().index : 0;
    }
    return seatMenus() && key_dest == key_menu ? owner.seat : 0;
}

extern "C" int VR_MenuSeatMay()
{
    using namespace qvr::seat;
    if (!seatMenus())
    {
        return 1;
    }
    if (ownKeyDest())
    {
        // (mixedseats phase 3: key_dest is the seat's own; one menu still (m_state is one): not while the other's is open)
        return VR_SeatKeyDestElsewhere(key_menu) < 0 ? 1 : 0;
    }
    const int s = current().index;
    if (key_dest == key_menu)
    {
        return s == owner.seat ? 1 : 0;
    }
    return key_dest == key_console && s != 0 ? 0 : 1;
}

extern "C" void VR_MenuSeatNote()
{
    using namespace qvr::seat;
    if (key_dest == key_menu && owner.seen != key_menu)
    {
        owner.seat = current().index;
    }
    owner.seen = key_dest;
}

extern "C" int VR_MenuDrawHere()
{
    using namespace qvr::seat;
    return VR_MenuSeat() == 0 || owner.inTile ? 1 : 0;
}

extern "C" void VR_SeatMenuDraw()
{
    using namespace qvr::seat;
    const int s = current().index;
    const int m = VR_MenuSeat();
    if (m > 0 && s == m)
    {
        owner.inTile = true;
        owner.tileDraws++;
        M_Draw(); // (the window is the seat's tile in its pass: the menu scaled to fit)
        owner.inTile = false;
        // (as drawn: the tile, the flat panel's rect in it, the menu canvas's transform)
        vrect_t tile;
        SCR_SeatRect(s, &tile);
        int fx = 0, fy = 0, fw = glwidth, fh = glheight;
        (void)VR_MenuFlatViewport(&fx, &fy, &fw, &fh);
        menuDrawn.left   = static_cast<float>(tile.x + fx);
        menuDrawn.top    = static_cast<float>(tile.y + fy);
        menuDrawn.width  = static_cast<float>(fw);
        menuDrawn.height = static_cast<float>(fh);
        Draw_GetCanvasTransform(CANVAS_MENU, &menuDrawn.t);
        menuDrawn.valid = true;
        return;
    }
    if (VR_SeatMenusPause())
    {
        const int      h    = key_dest == key_menu ? owner.seat : -1;
        const char*    line = h >= 0 && h != s ? va("paused: player %d's menu", h + 1) : "paused";
        const qboolean was  = M_BeginMenuLook();
        GL_SetCanvas(CANVAS_MENU);
        M_PrintWhite(160 - 4 * static_cast<int>(ZA_STRLEN(line)), 8, line);
        M_EndMenuLook(was);
    }
}

extern "C" int VR_SeatMenusPause()
{
    using namespace qvr::seat;
    if (inPlay() < 2 || !sv.active || !svs.clients || svs.maxclients < 2)
    {
        return 0;
    }
    if (ownKeyDest())
    {
        return 0; // (mixedseats phase 3: each player has his own screen: the headset player plays on under the desk's menu)
    }
    const int mode = static_cast<int>(scr_splitpause.value);
    if (mode <= 0 || (deathmatch.value != 0.f && mode < 2))
    {
        return 0;
    }
    if (key_dest != key_menu)
    {
        return 0;
    }
    for (int i = 0; i < svs.maxclients; i++)
    {
        const client_t& c = svs.clients[i];
        if (c.active && c.netconnection && !NET_QSocketIsLocal(c.netconnection))
        {
            return 0; // (a network player in the game: it runs on for him)
        }
    }
    return 1;
}

// ---- vr_seat_menu_test ----------------------------------------------------------------------------------------------

namespace qvr::seat
{

namespace
{

// seat-shared: vr_seat_menu_test's own state machine
struct MenuTest
{
    testkit::Tally tally;
    bool           on            = false;
    int            stage         = 0;
    int            frames        = 0;  // in this stage (its give-up)
    int            wait          = 0;  // frames before the next stage (a press's down and up, a counted hold)
    int            releasePad    = -1; // the pad whose button lets go during the wait
    int            releaseButton = -1;
    double         svTime        = 0.0; // the server's time when a hold started
    vec3_t         origin{};            // seat 2's player where its stick was pushed
    bool           dm    = false;
    int            draws = 0; // the menu's draws in a tile when a stage began
} menuTest;

constexpr int seatPad     = 0;    // the mock pad that joins seat 2
constexpr int hostPad     = 1;    // the mock pad that drives seat 1 once seat 2 plays
constexpr int holdFrames  = 12;   // a counted hold for the pause's checks (the server's time held or not)
constexpr int stageFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"

bool mcheck(const bool ok, const char* what)
{
    if (menuTest.tally.check(ok, "seat_menu_test", what))
    {
        Con_Printf("seat_menu_test: PASS %s\n", what);
    }
    return ok;
}

void press(const int pad, const int button)
{
    IN_MockPadButton(pad, button, true);
    menuTest.releasePad    = pad;
    menuTest.releaseButton = button;
    menuTest.wait          = 4;
}

void hold(const int frames)
{
    menuTest.svTime = sv.qcvm.time;
    menuTest.wait   = frames;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] edict_t* seatPlayer(const int s)
{
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].netconnection && NET_QSocketLocalSeat(svs.clients[i].netconnection) == s)
        {
            return svs.clients[i].edict;
        }
    }
    return nullptr;
}

[[nodiscard]] keydest_t destOf(const int s)
{
    const Scope in(at(s));
    return Key_SeatDest();
}

void finish()
{
    MenuTest& t = menuTest;
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
        IN_MockPadButton(hostPad, b, false);
    }
    IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
    Cvar_Set("scr_splitmenu", "0");
    Cvar_Set("scr_splitpause", "1");
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    IN_MockPad(hostPad, false);
    if (key_dest == key_menu)
    {
        key_dest = key_game;
        m_state  = m_none;
    }
    t.on = false;
    t.tally.verdict("seat_menu_test");
}

void next()
{
    menuTest.stage++;
    menuTest.frames = 0;
}

[[nodiscard]] bool held()
{
    return sv.qcvm.time == menuTest.svTime;
}

void testStage()
{
    MenuTest& t = menuTest;
    switch (t.stage)
    {
        case 0: // the local game in play: one seat, pad 1's Start opens the menu as before
            if (!sv.active || !signedOn(0))
            {
                return;
            }
            t.dm = deathmatch.value != 0.f;
            IN_MockPad(seatPad, true);
            mcheck(IN_PadSeat(seatPad) == 0 && !VR_SeatMenusOn(), "one seat: pad 1 drives seat 1, no seat menus");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 1:
            mcheck(key_dest == key_menu && VR_MenuSeat() == 0 && !VR_SeatMenusPause(),
                   "one seat: its Start opens the menu over the window (no splitscreen pause)");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 2:
            mcheck(key_dest == key_game, "one seat: Start again shuts it");
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            next();
            return;
        case 3: // seat 2 in: its Start opens the game's menu, its own
            if (!signedOn(1))
            {
                return;
            }
            IN_MockPad(hostPad, true);
            mcheck(IN_PadSeat(seatPad) == 1 && IN_PadSeat(hostPad) == 0, "two seats: pad 1 drives seat 2, pad 2 seat 1");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 4:
            mcheck(key_dest == key_menu && m_state == m_main && VR_MenuSeat() == 1,
                   "seat 2's Start opens the game's main menu as seat 2's (no menu of its own)");
            mcheck(destOf(0) == key_game && destOf(1) == key_menu, "seat 1 plays, seat 2's keys go to the menu");
            hold(holdFrames);
            next();
            return;
        case 5:
        {
            if (t.dm)
            {
                mcheck(!held() && VR_SeatMenusPause() == 0,
                       va("deathmatch: the game runs on (server time +%.3f)", sv.qcvm.time - t.svTime));
            }
            else
            {
                mcheck(held() && VR_SeatMenusPause(), "coop: seat 2's menu pauses the game (server time held)");
            }
            edict_t* p = seatPlayer(1);
            if (p)
            {
                VectorCopy(p->v.origin, t.origin);
            }
            IN_MockPadAxes(seatPad, 0.f, -1.f, 0.f, 0.f); // (the stick forward while its menu is open)
            hold(holdFrames * 3);
            next();
            return;
        }
        case 6:
        {
            edict_t*    p = seatPlayer(1);
            const float d = p ? za::sqrt((p->v.origin[0] - t.origin[0]) * (p->v.origin[0] - t.origin[0]) +
                                         (p->v.origin[1] - t.origin[1]) * (p->v.origin[1] - t.origin[1]))
                              : -1.f;
            IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
            mcheck(p && d < 1.f,
                   va("seat 2's stick walks no one while its menu is open (%.1f units)", static_cast<double>(d)));
            press(hostPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        }
        case 7:
            mcheck(VR_MenuSeat() == 1 && m_state == m_main,
                   "seat 1's Start leaves seat 2's menu alone (one menu at a time)");
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            next();
            return;
        case 8:
            mcheck(key_dest == key_game && !VR_SeatMenusPause(), "seat 2's B shuts its menu: no pause");
            press(hostPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 9:
            mcheck(key_dest == key_menu && VR_MenuSeatOwner() == 0 && VR_MenuSeat() == 0,
                   "seat 1's pad opens the menu as seat 1's (over the whole window)");
            mcheck(destOf(1) == key_game, "seat 2's keys stay its game's meanwhile");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 10:
            mcheck(key_dest == key_menu && VR_MenuSeatOwner() == 0, "seat 2's Start leaves seat 1's menu alone");
            mcheck(VR_SeatMenusPause() == (t.dm ? 0 : 1),
                   t.dm ? "deathmatch: seat 1's menu doesn't pause" : "coop: seat 1's menu pauses");
            press(hostPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 11:
            mcheck(key_dest == key_game && !VR_SeatMenusPause(), "seat 1's Start shuts it: no pause");
            hold(holdFrames);
            next();
            return;
        case 12:
            mcheck(!held(), "the game runs again");
            {
                const Scope in(at(1));
                Con_ToggleConsole_f();
            }
            mcheck(key_dest == key_game, "the console stays seat 1's (seat 2's toggleconsole does nothing)");
            Cvar_Set("scr_splitpause", t.dm ? "2" : "0");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 13:
            mcheck(VR_MenuSeat() == 1, "seat 2's menu again");
            hold(holdFrames);
            next();
            return;
        case 14:
            if (t.dm)
            {
                mcheck(held() && VR_SeatMenusPause(), "scr_splitpause 2: deathmatch pauses too");
            }
            else
            {
                mcheck(!held() && !VR_SeatMenusPause(), "scr_splitpause 0: coop runs on");
            }
            Cvar_Set("scr_splitpause", "1");
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            next();
            return;
        case 15:
            mcheck(key_dest == key_game, "B shuts it");
            Cvar_Set("scr_splitmenu", "1");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 16:
            mcheck(key_dest == key_menu && VR_MenuSeat() == 0,
                   "scr_splitmenu 1: seat 2's Start opens the menu over the whole window (as before phase 9)");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 17:
            mcheck(key_dest == key_game, "and shuts it");
            Cvar_Set("scr_splitmenu", "0");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            next();
            return;
        case 18: // the picture: the game's menu in seat 2's tile
            mcheck(VR_MenuSeat() == 1, "seat 2's menu for the picture");
            t.draws = menuTileDraws();
            t.wait  = 3;
            next();
            return;
        case 19:
            mcheck(menuTileDraws() > t.draws, "the menu drawn in seat 2's tile (not over the window)");
            Cbuf_AddText("screenshot\n"); // (screenshots/: run.sh -Out composes it)
            {
                const Scope in(at(1));
                M_Menu_Quit_f(); // (its main menu's Quit)
            }
            t.wait = 3;
            next();
            return;
        case 20:
            mcheck(m_state == m_confirm && key_dest == key_menu && plays(1), "seat 2's Quit asks first: leave its seat?");
            press(seatPad, SDL_CONTROLLER_BUTTON_A); // (the dialog's Leave, its first button)
            next();
            return;
        case 21:
            if (plays(1))
            {
                return;
            }
            mcheck(IN_PadSeat(seatPad) < 0 && key_dest == key_game &&
                       !VR_SeatMenusOn(), // (split11: the pad that left drives no seat)
                   "Leave: seat 2 leaves, its pad drives no seat (its Start or A joins), no menu open");
            finish();
            return;
        default:
            finish();
            return;
    }
}

void registerTestCommand_f()
{
    menuTest    = MenuTest{};
    menuTest.on = true;
    Con_Printf("seat_menu_test: started\n");
}

} // namespace

void menuTestFrame()
{
    MenuTest& t = menuTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        if (t.wait == 2 && t.releasePad >= 0)
        {
            IN_MockPadButton(t.releasePad, t.releaseButton, false);
            t.releasePad = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        mcheck(false, va("timed out (stage %d)", t.stage));
        finish();
        return;
    }
    testStage();
}

// ---- vr_seat_bind_test (split20) ------------------------------------------------------------------------------------
//
// Each seat's own controller bindings: seat 2 joins by mock pad 1, opens its seat menu (Start), goes down to Controller
// Bindings and opens it (A): its own screen, its pad's picture; X picks the selected button, the d-pad moves, X swaps
// the two. Seat 2's two bindings swapped, seat 1's pad bindings unchanged, seat 2's bindings panel shows the swap; B
// back to the seat menu, B shuts it; then "writeconfig seatbind_test" (quakevr/seatbind_test.cfg). `vr_seat_bind_test
// check` (the next run, after "exec seatbind_test.cfg": a restart): the config's seat_bind lines read, seat 2 joins
// again and gets them: against a fresh join's copy (seat 3's), exactly two pad buttons differ, swapped. Verdict
// "seat_bind_test: N passed, M failed" (Misc/quakevr/seat_bind_test.sh runs both).

namespace
{

// seat-shared: vr_seat_bind_test's own state machine
struct BindTest
{
    testkit::Tally tally;
    bool           on            = false;
    bool           checkRun      = false; // the second run: the saved bindings read back
    int            stage         = 0;
    int            frames        = 0;
    int            wait          = 0;
    int            releaseButton = -1;
    int            keyA = -1, keyB = -1;
    za::String     bindA, bindB;
    za::String     host[MAX_KEYS];                  // seat 1's pad bindings as the test began
    za::String     panelBefore[bindpanel::maxRows]; // seat 2's panel rows before the swap
    int            panelCount = 0;
} bindTest;

bool bcheck(const bool ok, const char* what)
{
    if (bindTest.tally.check(ok, "seat_bind_test", what))
    {
        Con_Printf("seat_bind_test: PASS %s\n", what);
    }
    return ok;
}

void bpress(const int button)
{
    IN_MockPadButton(seatPad, button, true);
    bindTest.releaseButton = button;
    bindTest.wait          = 4;
}

[[nodiscard]] bool isPadKey(const int k)
{
    return (Key_GetDeviceMaskForKeynum(k) & KDM_GAMEPAD) != 0;
}

// What seat s's button k does as its Controller Bindings screen shows it (flatscreen play, padflat): the flat key that
// has it (the seat's own buttons: split21's seat_flatkey), else its bind.
[[nodiscard]] const char* bindOf(const int s, const int k)
{
    if (k < 0)
    {
        return "";
    }
    {
        const Scope as{at(s)};
        for (const cvar_t* c : flatplay::keyCvars())
        {
            if (flatplay::keyIs(*c, k))
            {
                return c->name;
            }
        }
    }
    const char* b = Key_SeatOf(s)->bindings[k];
    return b ? b : "";
}

void bfinish()
{
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
    }
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    bindTest.on = false;
    bindTest.tally.verdict("seat_bind_test");
}

void bnext()
{
    bindTest.stage++;
    bindTest.frames = 0;
}

// seat `s`'s bindings panel rows (its own pad's buttons and their actions), as "button=action" texts: how many
int panelRows(const int s, za::String (&out)[bindpanel::maxRows])
{
    const Scope          in(at(s));
    gadget::BindPanelRow r[bindpanel::maxRows];
    const int            n = bindpanel::rows(r, bindpanel::maxRows);
    for (int i = 0; i < n; i++)
    {
        out[i] = va("%s=%s", r[i].keys[0], r[i].action);
    }
    return n;
}

// seat 2's panel now against before the swap: the same rows but two, whose actions changed places
[[nodiscard]] bool panelSwapped()
{
    za::String now[bindpanel::maxRows];
    const int  n       = panelRows(1, now);
    int        diff[3] = {-1, -1, -1};
    int        d       = 0;
    for (int i = 0; i < n && n == bindTest.panelCount; i++)
    {
        if (!(now[i] == bindTest.panelBefore[i]))
        {
            diff[za::min(d, 2)] = i;
            d++;
        }
    }
    Con_Printf("seat_bind_test: panel %d rows (before %d), %d changed%s%s%s%s\n",
               n,
               bindTest.panelCount,
               d,
               d > 0 ? ": " : "",
               d > 0 ? now[diff[0]].cStr() : "",
               d > 1 ? ", " : "",
               d > 1 ? now[diff[1]].cStr() : "");
    return n > 0 && n == bindTest.panelCount && d == 2;
}

void bindEditStage()
{
    BindTest& t = bindTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0))
            {
                return;
            }
            for (int k = 0; k < MAX_KEYS; k++)
            {
                t.host[k] = isPadKey(k) ? bindOf(0, k) : "";
            }
            bcheck(!bindsSaved(1), "a fresh run: seat 2 has no saved bindings");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            bnext();
            return;
        case 1:
            if (!signedOn(1))
            {
                return;
            }
            bcheck(Key_SeatHasBindings(1), "seat 2 joined with its own bindings (seat 1's copied)");
            bpress(SDL_CONTROLLER_BUTTON_START);
            bnext();
            return;
        case 2:
            if (VR_MenuSeat() != 1)
            {
                return;
            }
            bcheck(m_state == m_main, "seat 2's Start: the game's menu, seat 2's");
            {
                const Scope in(at(1));
                Cbuf_AddText("menu_bindsetup\n"); // (Options > Controller Bindings, as seat 2: its command runs as it)
            }
            t.wait = 3;
            bnext();
            return;
        case 3:
        {
            const Scope in(at(1));
            bcheck(m_state == m_bindsetup && VR_MenuSeat() == 1 && destOf(0) == key_game,
                   "seat 2 opens the menu's Controller Bindings screen as its own (in its tile; seat 1 plays)");
            t.wait = 3; // (its tile draws it: the labels laid out)
            bnext();
            return;
        }
        case 4:
        {
            const Scope in(at(1));
            Cbuf_AddText("screenshot\n"); // (seat 2's screen in its tile: run.sh -Out composes it)
            t.keyA       = bindsetup::cursorKey();
            t.bindA      = bindOf(1, t.keyA);
            t.panelCount = panelRows(1, t.panelBefore);
            bpress(SDL_CONTROLLER_BUTTON_X);
            bnext();
            return;
        }
        case 5:
            bpress(SDL_CONTROLLER_BUTTON_DPAD_DOWN);
            bnext();
            return;
        case 6:
        {
            const Scope in(at(1));
            t.keyB  = bindsetup::cursorKey();
            t.bindB = bindOf(1, t.keyB);
            bcheck(t.keyA >= 0 && t.keyB >= 0 && t.keyA != t.keyB && !(t.bindA == t.bindB),
                   va("X picked %s (\"%s\"), the d-pad moved to %s (\"%s\")",
                      Key_KeynumToString(t.keyA),
                      t.bindA.cStr(),
                      t.keyB >= 0 ? Key_KeynumToString(t.keyB) : "-",
                      t.bindB.cStr()));
            bpress(SDL_CONTROLLER_BUTTON_X);
            bnext();
            return;
        }
        case 7:
        {
            bcheck(t.bindB == bindOf(1, t.keyA) && t.bindA == bindOf(1, t.keyB), "X again: seat 2's two bindings swapped");
            int changed = 0;
            for (int k = 0; k < MAX_KEYS; k++)
            {
                changed += isPadKey(k) && !(t.host[k] == bindOf(0, k)) ? 1 : 0;
            }
            bcheck(changed == 0, va("seat 1's pad bindings unchanged (%d differ)", changed));
            bcheck(bindsSaved(1), "seat 2's bindings now its own (saved)");
            bcheck(panelSwapped(), "seat 2's bindings panel (its pad's buttons) shows the swap");
            bpress(SDL_CONTROLLER_BUTTON_B);
            bnext();
            return;
        }
        case 8:
            bcheck(m_state != m_bindsetup && VR_MenuSeat() == 1, "B: back to the menu it came from");
            bpress(SDL_CONTROLLER_BUTTON_B);
            bnext();
            return;
        case 9:
            bcheck(key_dest == key_game, "B again shuts the menu");
            Cbuf_AddText("writeconfig seatbind_test\n");
            Con_Printf("seat_bind_test: swapped %s and %s, written to seatbind_test.cfg\n",
                       Key_KeynumToString(t.keyA),
                       Key_KeynumToString(t.keyB));
            t.wait = 2;
            bnext();
            return;
        default:
            bfinish();
            return;
    }
}

void bindCheckStage()
{
    BindTest& t = bindTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0))
            {
                return;
            }
            bcheck(bindsSaved(1) && !bindsSaved(2), "the restart read seat 2's saved bindings (and none for seat 3)");
            bcheck(!Key_SeatHasBindings(1), "seat 2 not yet joined: no bindings");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            bnext();
            return;
        case 1:
        {
            if (!signedOn(1))
            {
                return;
            }
            const bool seat3Had = Key_SeatHasBindings(2);
            Key_SeatCopyBindings(2, 0); // (a fresh join's copy: seat 3, never saved)
            int diff[3] = {-1, -1, -1};
            int n       = 0;
            for (int k = 0; k < MAX_KEYS; k++)
            {
                if (isPadKey(k) && ZA_STRCMP(bindOf(1, k), bindOf(2, k)) != 0)
                {
                    diff[za::min(n, 2)] = k;
                    n++;
                }
            }
            bcheck(n == 2 && !ZA_STRCMP(bindOf(1, diff[0]), bindOf(2, diff[1])) &&
                       !ZA_STRCMP(bindOf(1, diff[1]), bindOf(2, diff[0])),
                   va("seat 2 joined with its saved bindings: %d pad buttons differ from a fresh join's (%s, %s), swapped",
                      n,
                      diff[0] >= 0 ? Key_KeynumToString(diff[0]) : "-",
                      diff[1] >= 0 ? Key_KeynumToString(diff[1]) : "-"));
            if (!seat3Had)
            {
                const Scope in(at(2));
                for (int k = 0; k < MAX_KEYS; k++)
                {
                    Key_SetBinding(k, nullptr);
                }
            }
            bfinish();
            return;
        }
        default:
            bfinish();
            return;
    }
}

void bindTest_f()
{
    bindTest          = BindTest{};
    bindTest.on       = true;
    bindTest.checkRun = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "check");
    Con_Printf("seat_bind_test: started%s\n", bindTest.checkRun ? " (check)" : "");
}

} // namespace

void bindTestFrame()
{
    BindTest& t = bindTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        t.wait--;
        if (t.wait == 2 && t.releaseButton >= 0)
        {
            IN_MockPadButton(seatPad, t.releaseButton, false);
            t.releaseButton = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        bcheck(false, va("timed out (stage %d)", t.stage));
        bfinish();
        return;
    }
    if (t.checkRun)
    {
        bindCheckStage();
    }
    else
    {
        bindEditStage();
    }
}

// ---- split21: vr_seat_split21_test (Misc/quakevr/seat_split21_test.sh)
// ------------------------------------------------ The features of 11-27/28 each seat's own, flatscreen coop e1m1, seat
// 2 joined by a mock pad: its visor boots on its own (seat 1's stays up); both seats fire a shot and press R in the
// same frame: each its own procedural reload (its free hand, its trip counted once in its own state, a round seated in
// each); seat 2 takes a grenade from its back pouch into its off hand (vr_wheel_pick through its own connection): its
// hand holds it, seat 1's hands none. Verdict "seat_split21_test: N passed, M failed".
namespace
{
struct Split21Test
{
    testkit::Tally tally;
    bool           on     = false;
    int            stage  = 0;
    int            frames = 0;
    float shells[2] = {0.f, 0.f}; // each seat's player's shells as R went down (the pouch's rounds come out of them)
} split21Test;                    // seat-shared: a test's own state

[[nodiscard]] float shellsOf(const int s)
{
    const edict_t* e = seatPlayer(s);
    return e ? e->v.ammo_shells : -1.f;
}

bool scheck(const bool ok, const char* what)
{
    if (split21Test.tally.check(ok, "seat_split21_test", what))
    {
        Con_Printf("seat_split21_test: PASS %s\n", what);
    }
    return ok;
}

void snext()
{
    split21Test.stage++;
    split21Test.frames = 0;
}

void sfinish()
{
    Cbuf_AddText("seat 1 -attack; seat 2 -attack\n");
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    split21Test.on = false;
    split21Test.tally.verdict("seat_split21_test");
}

[[nodiscard]] bool bootedIn(const int s)
{
    const Scope in(at(s));
    return visor::active() && visor::booted();
}

[[nodiscard]] flatprocreload::Status reloadOf(const int s)
{
    const Scope in(at(s));
    return flatprocreload::status();
}

[[nodiscard]] bool freeHandBusy(const int s)
{
    const Scope in(at(s));
    return flatprocreload::busy(HAND_OFF);
}

[[nodiscard]] int grenadeIn(const int s, const int hand)
{
    const Scope in(at(s));
    return flatholster::handGrenade(hand);
}

constexpr int shotFrames = 36; // a shotgun's shot fired and its trigger let go (half a second at 72)

void split21Stage()
{
    Split21Test& t = split21Test;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0) || !bootedIn(0))
            {
                return; // (seat 1's visor up first)
            }
            Cbuf_AddText("vr_flat_holsters 0; vr_flat_autoreload 0; vr_flat_proc_reload 1; seat 1 god; seat 1 notarget\n");
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            snext();
            return;
        case 1:
            if (!signedOn(1))
            {
                return;
            }
            scheck(!bootedIn(1) && bootedIn(0), "seat 2 joined: its visor boots on its own, seat 1's stays up");
            Cbuf_AddText("seat 2 god; seat 2 notarget; seat 1 impulse 154; seat 2 impulse 154\n"); // (the shotguns)
            snext();
            return;
        case 2:
            if (!bootedIn(1))
            {
                return;
            }
            scheck(bootedIn(0), "seat 2's visor booted (seat 1's up all along)");
            Cbuf_AddText("seat 1 +attack; seat 2 +attack\n");
            snext();
            return;
        case 3:
            if (t.frames < shotFrames)
            {
                return;
            }
            t.shells[0] = shellsOf(0);
            t.shells[1] = shellsOf(1);
            Cbuf_AddText("seat 1 -attack; seat 2 -attack; seat 1 vr_mock_key r down; seat 2 vr_mock_key r down\n");
            snext();
            return;
        case 4:
            if (t.frames < 3)
            {
                return;
            }
            Cbuf_AddText("seat 1 vr_mock_key r up; seat 2 vr_mock_key r up\n");
            snext();
            return;
        case 5:
            if (!reloadOf(0).tripOn || !reloadOf(1).tripOn)
            {
                return;
            }
            scheck(freeHandBusy(0) && freeHandBusy(1), "both seats reload at once: each seat's off hand on its own trip");
            snext();
            return;
        case 6:
        {
            const flatprocreload::Status a = reloadOf(0), b = reloadOf(1);
            if (a.tripOn || b.tripOn)
            {
                return;
            }
            scheck(a.trips == 1 && b.trips == 1 && a.cancels == 0 && b.cancels == 0,
                   va("each seat counted its own trip, none cancelled (seat 1 %d/%d, seat 2 %d/%d)",
                      a.trips,
                      a.cancels,
                      b.trips,
                      b.cancels));
            const float took0 = t.shells[0] - shellsOf(0), took1 = t.shells[1] - shellsOf(1);
            scheck(took0 >= 1.f && took1 >= 1.f,
                   va("each seat's player took its own rounds from its pouch (seat 1 %.0f, seat 2 %.0f)",
                      static_cast<double>(took0),
                      static_cast<double>(took1)));
            Cbuf_AddText("seat 2 give r 10; seat 2 cmd vr_wheel_pick 0 -5\n"); // (BACK POUCH into seat 2's off hand)
            snext();
            return;
        }
        case 7:
            if (grenadeIn(1, HAND_OFF) <= 0)
            {
                return;
            }
            scheck(grenadeIn(0, HAND_OFF) == 0 && grenadeIn(0, HAND_MAIN) == 0,
                   va("seat 2 holds a grenade (kind %d), seat 1's hands none", grenadeIn(1, HAND_OFF)));
            sfinish();
            return;
        default:
            sfinish();
            return;
    }
}

void split21Test_f()
{
    split21Test    = Split21Test{};
    split21Test.on = true;
    Con_Printf("seat_split21_test: started (it runs once the map is up)\n");
}
} // namespace

void split21TestFrame()
{
    Split21Test& t = split21Test;
    if (!t.on)
    {
        return;
    }
    if (++t.frames > stageFrames)
    {
        for (int s = 0; s < 2; s++)
        {
            const flatprocreload::Status r = reloadOf(s);
            Con_Printf("seat_split21_test: seat %d: reload trips %d on %d seated %d cancels %d (%s); off hand grenade %d\n",
                       s + 1,
                       r.trips,
                       r.tripOn ? 1 : 0,
                       r.seated,
                       r.cancels,
                       r.lastCancel,
                       grenadeIn(s, HAND_OFF));
        }
        scheck(false, va("timed out (stage %d)", t.stage));
        sfinish();
        return;
    }
    split21Stage();
}

// ---- split21 labels: vr_seat_padlabels_test (Misc/quakevr/seat_padlabels_test.sh)
// ------------------------------------ The controller layout's labels show what each button really does
// (seat::padRows): the join screen's (a seat joining now) and seat 2's Controls page match padflat's layout (L3 the
// holster menu, the d-pad flashlight / grenade / throw / force grab, ...; Back the alt layer and its buttons); seat 2
// moves the flashlight onto the d-pad's Down in its Controller Bindings (the screen's pick, bindsetup::bindButton): its
// Controls page shows it there, seat 1's layout and the join screen's stay as they were. Pictures: the join screen's
// layout, seat 2's Controls page before and after. Verdict "seat_padlabels_test: N passed, M failed".
namespace
{
struct PadLabelsTest
{
    testkit::Tally tally;
    bool           on     = false;
    int            stage  = 0;
    int            frames = 0;
    int            wait   = 0;
} padLabelsTest; // seat-shared: a test's own state

bool lcheck(const bool ok, const char* what)
{
    if (padLabelsTest.tally.check(ok, "seat_padlabels_test", what))
    {
        Con_Printf("seat_padlabels_test: PASS %s\n", what);
    }
    return ok;
}

void lnext(const int wait = 0)
{
    padLabelsTest.stage++;
    padLabelsTest.frames = 0;
    padLabelsTest.wait   = wait;
}

// Seat s's layout rows (fresh: a joining seat's, the join screen's) as "button=action; ..." in one text
za::String layoutText(const int s, const bool fresh, const bool alt)
{
    const Scope in(at(s));
    PadRow      rows[16];
    const int   n = padRows(rows, 16, fresh, alt);
    za::String  out;
    for (int i = 0; i < n; i++)
    {
        out += va("%s%s=%s", i ? "; " : "", Key_KeynumToString(rows[i].key), rows[i].action);
    }
    return out;
}

// The action seat s's row for `key` shows ("" no row)
za::String actionOf(const int s, const bool fresh, const int key)
{
    const Scope in(at(s));
    PadRow      rows[16];
    const bool  alt = key >= K_LTHUMB_ALT && key <= K_RTRIGGER_ALT;
    const int   n   = padRows(rows, 16, fresh, alt);
    for (int i = 0; i < n; i++)
    {
        if (rows[i].key == key)
        {
            return za::String{rows[i].action};
        }
    }
    return za::String{};
}

// padflat's layout (FLATPLAY.md "A gamepad"), as the rows name it
constexpr struct
{
    int         key;
    const char* action;
} padflatLayout[] =
    {{K_BBUTTON, "Crouch / slide"},
     {K_XBUTTON, "Reload"},
     {K_YBUTTON, "Shove"},
     // clang-format off
    {K_RSHOULDER, "Cycle right hand"}, {K_LSHOULDER, "Cycle left hand"}, {K_DPAD_UP, "Flashlight"},
    {K_DPAD_DOWN, "Quick grenade"}, {K_DPAD_LEFT, "Throw / drop"}, {K_DPAD_RIGHT, "Force grab"}, {K_LTHUMB, "Holster menu"},
    {K_RTHUMB, "Punch"}, {K_BACK, "Alt layer"}, {K_ABUTTON_ALT, "Lie down"}, {K_YBUTTON_ALT, "Swap hands"},
    {K_XBUTTON_ALT, "Next ammo type"}, {K_BBUTTON_ALT, "Grab / pull"}, {K_RSHOULDER_ALT, "Bullet time"},
    {K_LSHOULDER_ALT, "Attach / detach"}};
// clang-format on

// Seat s's rows against padflat's layout: how many differ (each printed)
int layoutMisses(const int s, const bool fresh, const char* what)
{
    int miss = 0;
    for (const auto& l : padflatLayout)
    {
        const za::String a = actionOf(s, fresh, l.key);
        if (!(a == l.action))
        {
            Con_Printf("seat_padlabels_test: %s: %s shows \"%s\", padflat's \"%s\"\n",
                       what,
                       Key_KeynumToString(l.key),
                       a.cStr(),
                       l.action);
            miss++;
        }
    }
    return miss;
}

void lfinish()
{
    if (VR_MenuSeat() == 1)
    {
        key_dest = key_game;
        m_state  = m_none;
    }
    Cbuf_AddText("seat_unbindall 2\n"); // (seat 2's own buttons and binds the test made: none saved)
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    padLabelsTest.on = false;
    padLabelsTest.tally.verdict("seat_padlabels_test");
}

void padLabelsStage()
{
    PadLabelsTest& t = padLabelsTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0))
            {
                return;
            }
            {
                const int miss = layoutMisses(0, true, "join screen");
                lcheck(miss == 0,
                       va("the join screen's layout is padflat's (%d of %d differ)",
                          miss,
                          static_cast<int>(za::getArraySize(padflatLayout))));
            }
            Con_Printf("seat_padlabels_test: join screen: %s | Back held: %s\n",
                       layoutText(0, true, false).cStr(),
                       layoutText(0, true, true).cStr());
            M_Menu_Splitscreen_f();
            M_Splitscreen_Key(K_YBUTTON); // (the layout in the rows' place)
            lnext(4);
            return;
        case 1:
            Cbuf_AddText("screenshot\n"); // (the join screen's layout: run.sh -Out composes the pictures)
            lnext(2);
            return;
        case 2:
            M_Splitscreen_Key(K_YBUTTON);
            IN_Activate();
            key_dest = key_game;
            m_state  = m_none;
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            lnext();
            return;
        case 3:
        {
            if (!signedOn(1))
            {
                return;
            }
            const int miss = layoutMisses(1, false, "seat 2");
            lcheck(miss == 0, va("seat 2's Controls page is padflat's layout, the alt layer's too (%d differ)", miss));
            {
                const Scope in(at(1));
                Cbuf_AddText("menu_bindsetup\n"); // (seat 2's own Controller Bindings, the menu's screen)
            }
            lnext(2);
            return;
        }
        case 4:
            if (VR_MenuSeat() != 1 || m_state != m_bindsetup)
            {
                return;
            }
            lnext(4);
            return;
        case 5:
            Cbuf_AddText("screenshot\n"); // (seat 2's Controls page in its tile)
            lnext(2);
            return;
        case 6:
        {
            const za::String host = layoutText(0, false, false), join = layoutText(0, true, false);
            {
                const Scope in(at(1));
                bindsetup::bindButton(K_DPAD_DOWN, "vr_flat_key_flashlight"); // (seat 2's Controller Bindings' pick)
            }
            const za::String down = actionOf(1, false, K_DPAD_DOWN), up = actionOf(1, false, K_DPAD_UP);
            lcheck(down == "Flashlight" && !(up == "Flashlight"),
                   va("seat 2 moved the flashlight: its Controls page shows Down \"%s\", Up \"%s\"", down.cStr(), up.cStr()));
            lcheck(host == layoutText(0, false, false) && join == layoutText(0, true, false) &&
                       actionOf(0, false, K_DPAD_UP) == "Flashlight" && actionOf(0, false, K_DPAD_DOWN) == "Quick grenade",
                   "seat 1's layout and the join screen's unchanged (Up the flashlight, Down the grenade)");
            lnext(4);
            return;
        }
        case 7:
            Cbuf_AddText("screenshot\n"); // (seat 2's Controls page with its own button)
            lnext(2);
            return;
        default:
            lfinish();
            return;
    }
}

void padLabelsTest_f()
{
    padLabelsTest    = PadLabelsTest{};
    padLabelsTest.on = true;
    Con_Printf("seat_padlabels_test: started (it runs once the map is up)\n");
}
} // namespace

void padLabelsTestFrame()
{
    PadLabelsTest& t = padLabelsTest;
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
        lcheck(false, va("timed out (stage %d)", t.stage));
        lfinish();
        return;
    }
    padLabelsStage();
}

// ---- splitmenu: vr_seat_look_test (Misc/quakevr/seat_look_test.sh) --------------------------------------------------
// His items 4, 7, 8 and 11 (2026-11-28; SPLITSCREEN.md section 38), coop e1m1, seat 2 joined by mock pad 1:
//   4  a print the server sends seat 2's player shows in seat 2's tile only, seat 1's in his only, a broadcast in both,
//      a centre print sent to seat 2 is seat 2's alone;
//   7  seat 2's menu open: its d-pad moves its menu's cursor and reaches none of its game keys (the flashlight's d-pad up
//      not held for the game); shut, the same press is the game's;
//   8  its menu drawn in the menus' look (M_BeginMenuLook: the red);
//   11 "seat 2 name", "seat 2 color" and its Customize page's Body Build are seat 2's own: its server slot's name and
//      colours and its avatar calibration's build (as seat 1's client has it) change, seat 1's cvars and slot do not;
//      the config's seat_look lines carry them (writeconfig seatlook_test), seat 1's lines stay his.
// A picture of seat 2's Customize page. Verdict "seat_look_test: N passed, M failed".
namespace
{
struct LookTest
{
    testkit::Tally tally;
    bool           on     = false;
    int            stage  = 0;
    int            frames = 0;
    int            wait   = 0;
    char           name1[64]{};
    float          colour1 = 0.f;
    float          build1  = 0.f;
    float          build2  = 0.f;
    int            draws   = 0;
} lookTest; // seat-shared: a test's own state

constexpr const char* lookName2     = "Ranger Two";
constexpr int         lookColour2   = 4 * 16 + 11;
constexpr int         calBuildField = 13; // (vr_mpavatar.cpp calFields: "build")

bool kcheck(const bool ok, const char* what)
{
    if (lookTest.tally.check(ok, "seat_look_test", what))
    {
        Con_Printf("seat_look_test: PASS %s\n", what);
    }
    return ok;
}

void knext(const int wait = 0)
{
    lookTest.stage++;
    lookTest.frames = 0;
    lookTest.wait   = wait;
}

void kfinish()
{
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
    }
    if (VR_MenuSeat() == 1)
    {
        key_dest = key_game;
        m_state  = m_none;
    }
    Cbuf_AddText("seat_look_reset 2\n");
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    lookTest.on = false;
    lookTest.tally.verdict("seat_look_test");
}

[[nodiscard]] client_t* clientOfSeat(const int s)
{
    const edict_t* e = seatPlayer(s);
    for (int i = 0; e && i < svs.maxclients; i++)
    {
        if (svs.clients[i].edict == e)
        {
            return &svs.clients[i];
        }
    }
    return nullptr;
}

[[nodiscard]] bool notifyIn(const int s, const char* text)
{
    const Scope in(at(s));
    return Con_NotifyShown(text);
}

[[nodiscard]] bool flashKeyIn(const int s)
{
    const Scope in(at(s));
    return flatplay::keyHeld(vr_flat_key_flashlight);
}

[[nodiscard]] float valueIn(const int s, const cvar_t& var)
{
    const Scope in(at(s));
    return var.value;
}

void sendPrint(client_t* c, const int svc, const char* text)
{
    MSG_WriteByte(&c->message, svc);
    MSG_WriteString(&c->message, text);
}

void lookStage()
{
    LookTest& t = lookTest;
    switch (t.stage)
    {
        case 0:
            if (!sv.active || !signedOn(0))
            {
                return;
            }
            q_strlcpy(t.name1, cl_name.string, sizeof(t.name1));
            t.colour1 = cl_color.value;
            t.build1  = vr_body_build.value;
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("seat_join %d\n", seatPad));
            knext();
            return;
        case 1:
        {
            client_t* c0 = clientOfSeat(0);
            client_t* c1 = clientOfSeat(1);
            if (!signedOn(1) || !c0 || !c1 || !c1->spawned) // (spawned: the broadcast reaches it)
            {
                return;
            }
            sendPrint(c1, svc_print, "seatlook: seat 2 got the cells\n");
            sendPrint(c0, svc_print, "seatlook: seat 1 got the shells\n");
            sendPrint(c1, svc_centerprint, "seatlook centre 2");
            SV_BroadcastPrintf("seatlook: to everyone\n");
            knext();
            return;
        }
        case 2: // item 4
            if (!notifyIn(1, "seat 2 got the cells") || !notifyIn(0, "seat 1 got the shells"))
            {
                return;
            }
            kcheck(!notifyIn(0, "seat 2 got the cells"), "4: seat 2's pickup message shows in seat 2's tile, not seat 1's");
            kcheck(!notifyIn(1, "seat 1 got the shells"), "4: seat 1's pickup message shows in seat 1's tile, not seat 2's");
            kcheck(notifyIn(0, "to everyone") && notifyIn(1, "to everyone"),
                   va("4: a broadcast shows in both tiles (seat 1 %d, seat 2 %d)",
                      notifyIn(0, "to everyone") ? 1 : 0,
                      notifyIn(1, "to everyone") ? 1 : 0));
            kcheck(ZA_STRSTR(SCR_SeatHudOf(1)->centerstring, "seatlook centre 2") != nullptr &&
                       ZA_STRSTR(SCR_SeatHudOf(0)->centerstring, "seatlook centre 2") == nullptr,
                   "4: a centre print sent to seat 2 is seat 2's alone");
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            knext(4);
            return;
        case 3: // item 7: the menu has the d-pad
            if (VR_MenuSeat() != 1)
            {
                return;
            }
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, true);
            knext(4);
            return;
        case 4:
            kcheck(Key_SeatOf(1)->down[K_DPAD_UP] && !flashKeyIn(1),
                   "7: seat 2's menu open: its d-pad up held reaches no game key (the flashlight's)");
            kcheck(VR_MenuSeat() == 1 && m_state == m_main, "7: ... its menu (the game's, seat 2's) has it");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
            press(seatPad, SDL_CONTROLLER_BUTTON_B);
            knext(4);
            return;
        case 5:
            kcheck(key_dest == key_game, "7: B shuts seat 2's menu");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, true);
            knext(4);
            return;
        case 6:
            kcheck(flashKeyIn(1), "7: menu shut: seat 2's d-pad up is its game's (the flashlight's key held)");
            IN_MockPadButton(seatPad, SDL_CONTROLLER_BUTTON_DPAD_UP, false);
            Cbuf_AddText(va("seat 2 name \"%s\"; seat 2 color %d %d\n", lookName2, lookColour2 >> 4, lookColour2 & 15));
            press(seatPad, SDL_CONTROLLER_BUTTON_START);
            knext(4);
            return;
        case 7: // item 11 by the game's Player Appearance page: Body Build one step right
            if (VR_MenuSeat() != 1)
            {
                return;
            }
            {
                const Scope in(at(1));
                Cbuf_AddText(va("menu_vr %d \"Body Build\"\n", menu::appearancePage()));
            }
            knext(4);
            return;
        case 8:
            kcheck(m_state == m_vr && VR_MenuSeat() == 1,
                   "11: seat 2 on the game's Player Appearance page (its own, in its tile)");
            t.draws = menuTileDraws();
            press(seatPad, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
            knext(4);
            return;
        case 9:
            t.build2 = valueIn(1, vr_body_build);
            kcheck(t.build2 != t.build1 && valueIn(0, vr_body_build) == t.build1,
                   va("11: seat 2's Body Build its own (%.0f), seat 1's as it was (%.0f)",
                      static_cast<double>(t.build2),
                      static_cast<double>(valueIn(0, vr_body_build))));
            kcheck(menuTileDraws() > t.draws, "8: seat 2's menu drawn in its tile (the menus' own look)");
            Cbuf_AddText("screenshot\n");
            knext(2);
            return;
        case 10:
            key_dest = key_game; // (the menu holds coop: the server reads seat 2's commands once it is shut)
            m_state  = m_none;
            knext();
            return;
        case 11:
        {
            const client_t*              c0  = clientOfSeat(0);
            const client_t*              c1  = clientOfSeat(1);
            const mpavatar::Calibration* cal = c1 ? mpavatar::calibrationOf(static_cast<int>(c1 - svs.clients) + 1)
                                                  : nullptr; // (its player entity: its slot + 1)
            if (!c0 || !c1 || ZA_STRCMP(c1->name, lookName2) != 0 || c1->colors != lookColour2 || !cal ||
                static_cast<float>(cal->v[calBuildField]) != t.build2)
            {
                return; // (the commands and the calibration on their way)
            }
            kcheck(true, "11: seat 2's name, colours and build reached its server slot and seat 1's client");
            kcheck(!ZA_STRCMP(c0->name, t.name1) && static_cast<float>(c0->colors) == t.colour1,
                   va("11: seat 1's slot keeps his name and colours (%s, %d)", c0->name, c0->colors));
            kcheck(!ZA_STRCMP(cl_name.string, t.name1) && cl_color.value == t.colour1,
                   "11: seat 1's cvars (his config's) unchanged");
            {
                const Scope in(at(1));
                kcheck(!ZA_STRCMP(cl_name.string, lookName2), "11: in seat 2's scope cl_name is its own");
            }
            Cbuf_AddText("writeconfig seatlook_test\n");
            knext(4);
            return;
        }
        case 12:
        {
            char path[MAX_OSPATH];
            q_snprintf(path, sizeof(path), "%s/seatlook_test.cfg", com_gamedir);
            FILE*      f = Sys_fopen(path, "rb");
            za::String text;
            char       buf[4096];
            za::SizeT  n = 0;
            while (f && (n = fread(buf, 1, sizeof(buf), f)) > 0)
            {
                text.append(buf, n);
            }
            if (f)
            {
                fclose(f);
            }
            kcheck(ZA_STRSTR(text.cStr(), va("seat_look 2 _cl_name \"%s\"", lookName2)) != nullptr &&
                       ZA_STRSTR(text.cStr(), "seat_look 2 vr_body_build") != nullptr &&
                       ZA_STRSTR(text.cStr(), va("seat_look 2 _cl_color \"%d\"", lookColour2)) != nullptr,
                   "11: the config has seat 2's own look (seat_look lines)");
            kcheck(ZA_STRSTR(text.cStr(), va("_cl_name \"%s\"", t.name1)) != nullptr, "11: ... and seat 1's name as his");
            // the config's lines read back as a restart's exec does (seat_look), after seat_look_reset
            lookReset(1);
            kcheck(!lookOwns(1, &vr_body_build) && !ZA_STRCMP(lookString(1, &cl_name), t.name1),
                   "11: seat_look_reset 2: seat 2 follows seat 1's look again");
            Cmd_ExecuteString("seat_look 2 vr_body_build 3", src_command);
            kcheck(lookOwns(1, &vr_body_build) && !ZA_STRCMP(lookString(1, &vr_body_build), "3") &&
                       valueIn(1, vr_body_build) == 3.f && valueIn(0, vr_body_build) == t.build1,
                   "11: a config's seat_look line gives seat 2 its own value, seat 1's kept");
            kfinish();
            return;
        }
        default:
            kfinish();
            return;
    }
}

void lookTest_f()
{
    lookTest    = LookTest{};
    lookTest.on = true;
    Con_Printf("seat_look_test: started\n");
}
} // namespace

void lookTestFrame()
{
    LookTest& t = lookTest;
    if (!t.on)
    {
        return;
    }
    if (t.wait > 0)
    {
        if (--t.wait == 2 && menuTest.releasePad >= 0)
        {
            IN_MockPadButton(menuTest.releasePad, menuTest.releaseButton, false);
            menuTest.releasePad = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        for (int s = 0; s < 2; s++)
        {
            const Scope in(at(s));
            Con_Printf("seat_look_test: seat %d's notify lines:\n", s + 1);
            Cmd_ExecuteString("vr_notify_info", src_command);
        }
        kcheck(false, va("timed out (stage %d)", t.stage));
        kfinish();
        return;
    }
    lookStage();
}

void registerMenuCommands()
{
    Cmd_AddCommand("vr_seat_padlabels_test", padLabelsTest_f);
    Cmd_AddCommand("vr_seat_split21_test", split21Test_f);
    Cvar_RegisterVariable(&scr_splitmenu);
    Cvar_RegisterVariable(&scr_splitpause);
    Cmd_AddCommand("vr_seat_menu_test", registerTestCommand_f);
    Cmd_AddCommand("vr_seat_bind_test", bindTest_f);
    Cmd_AddCommand("vr_seat_look_test", lookTest_f);
}

} // namespace qvr::seat
