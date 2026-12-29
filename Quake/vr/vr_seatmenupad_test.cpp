// vr_seatmenupad_test.cpp -- splitmenu2 (docs/vr-port/SPLITSCREEN.md section 42): vr_seat_menupad_test.
//
// His words (2026-11-30, item 3): "The new menu on other players works, but cursor navigation seems broken -- I can't seem
// to hover/select any of the shortcuts in the shortcut menu. I also can't seem to interact with widgets using the A button
// on the controller." Flatscreen, coop e1m1, seat 2 joined by mock pad 0; its Start opens the menu (its own, in its tile);
// it opens Options > HUD, Haptics and Sound and drives it with its pad alone, as a player does:
//   - its left stick steers the menu's cursor (the real input path: the pad's axes, VR_MenuPadStick, M_Mousemove) onto a
//     row: the row is selected, the cursor is drawn in seat 2's tile, and the menu's mouse is where the cursor is drawn
//     (the spot mapped through the canvas as the tile drew it); A clicks there: a switch flips, a choice steps (or opens
//     its list: B shuts it), the Player Effects Colour row opens its colour pop-up (colorrow), whose hue the d-pad steps
//     and A keeps (seat 2's own; seat 1's kept), a link opens its page (B back);
//   - the d-pad steps the rows (the cursor hidden) and A flips the row selected;
//   - the stick steers onto the corner's Options shortcut button: lit under it; A opens Options.
// Pictures (run.sh -Out composes them): the cursor on a row of seat 2's menu, then on the shortcut button.
// Verdict "seat_menupad_test: N passed, M failed" (Misc/quakevr/seat_menupad_test.sh).
#include "vr_seat_tests.hpp"
#include "q_types.h"
#include "vid_rect.h"
#include "keys_seat.h"
#include "vr_seat.hpp"

#include "cvars/vr_cvars_menu.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_player.hpp"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "vr_svstatus.hpp"
#include "console.h"
#include "screen.h"
#include "client.h"
#include "keys.h"
#include "input.h"
#include "menu.h"
#include "glquake.h"
#include "vr_menu.hpp"
#include "vr_menuui.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sqrt.hpp"


#include "SDL_gamecontroller.h"

extern "C" float m_mousex, m_mousey; // menu.c: the menus' mouse, in menu coordinates

namespace qvr::seat
{

namespace
{

constexpr int   seatPad     = 0;    // the mock pad that joins seat 2
constexpr int   stageFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"
constexpr float nearPixels  = 2.5f; // the menu's mouse and the drawn cursor this close (window pixels)
constexpr float nearGoal    = 1.5f; // the cursor this near its goal (window pixels) to count as there

struct MenuPadTest
{
    testkit::Tally tally;
    bool           on            = false;
    int            stage         = 0;
    int            frames        = 0;
    int            wait          = 0;
    int            releaseButton = -1;
    int            presses       = 0;
    int            row           = -1;  // the goal's row
    float          before        = 0.f; // seat 2's value of the goal's setting before A
    float          seat1         = 0.f; // ... seat 1's
    float markers1 = 0.f, hidden1 = 0.f, icons1 = 0.f, cross1 = 0.f, hue1 = 0.f; // seat 1's values as the test began
} menuPadTest;                                                                   // seat-shared: the test's own state

bool pcheck(const bool ok, const char* what)
{
    if (menuPadTest.tally.check(ok, "seat_menupad_test", what))
    {
        Con_Printf("seat_menupad_test: PASS %s\n", what);
    }
    else
    {
        Con_Printf(
            "seat_menupad_test: (menu %d, page %d, selected row %d, goal row %d, menu's mouse %.1f %.1f, menu seat %d, "
            "keys %d)\n",
            static_cast<int>(m_state),
            menu::currentPage(),
            menu::cursorRow(),
            menuPadTest.row,
            m_mousex,
            m_mousey,
            VR_MenuSeat(),
            static_cast<int>(Key_SeatDest()));
    }
    return ok;
}

void pnext(const int wait = -1)
{
    menuPadTest.stage++;
    menuPadTest.frames = 0;
    if (wait >= 0)
    {
        menuPadTest.wait = wait; // (else a press's own wait: its button let go during it)
    }
}

void ppress(const int button)
{
    IN_MockPadButton(seatPad, button, true);
    menuPadTest.releaseButton = button;
    menuPadTest.wait          = 4;
}

[[nodiscard]] bool joined(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] float valueOf(const int s, const cvar_t& var)
{
    const Scope in(at(s));
    return var.value;
}

// Seat s's Player Markers as its two settings are (menuopts): markers on/off and behind walls, in one number
[[nodiscard]] float markersOf(const int s)
{
    return valueOf(s, vr_coop_markers) * 2.f + valueOf(s, vr_coop_markers_hidden);
}

// The menus' window (seat 2's tile) for a look at their layout, as their input sees it
struct MenuWindow
{
    int      left = 0, top = 0;
    qboolean began = false;
    MenuWindow()
    {
        began = SCR_MenuWindowBegin(&left, &top);
    }
    ~MenuWindow()
    {
        SCR_MenuWindowEnd(began);
    }
    MenuWindow(const MenuWindow&)            = delete;
    MenuWindow& operator=(const MenuWindow&) = delete;
};

// The stick pushed toward a spot of the menu (menu x, y): true (the stick let go) once the cursor is there and `there`
void steer(const float cx, const float cy, const bool there, bool& arrived)
{
    float px = 0.f, py = 0.f, wx = 0.f, wy = 0.f;
    (void)menuui::padCursor(px, py);
    (void)menuToWindow(cx, cy, wx, wy);
    // (the menus' mouse goes by whole window pixels, M_Mousemove: there within one and a half)
    const bool near = za::fabs(wx - px) <= nearGoal && za::fabs(wy - py) <= nearGoal;
    if (there && near && menuPadTest.frames > 1)
    {
        IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
        arrived = true;
        return;
    }
    const float dx = wx - px, dy = wy - py, d = za::sqrt(dx * dx + dy * dy);
    if (menuPadTest.frames % 240 == 0)
    {
        Con_Printf(
            "seat_menupad_test: steering: cursor %.1f %.1f, goal %.1f %.1f (menu %.1f %.1f), menu's mouse %.1f %.1f, %s; "
            "seat 2's hue %.0f, mouse1 %s\n",
            px,
            py,
            wx,
            wy,
            cx,
            cy,
            m_mousex,
            m_mousey,
            there ? "on it" : "not on it",
            valueOf(1, vr_player_hue),
            Key_SeatOf(1)->down[K_MOUSE1] ? "down" : "up");
    }
    if (d < 0.01f)
    {
        IN_MockPadAxes(seatPad, 0.3f, 0.f, 0.f, 0.f); // (the first push shows it at the tile's middle)
        arrived = false;
        return;
    }
    const float tilt = za::clamp(d / 60.f, 0.32f, 1.f);
    IN_MockPadAxes(seatPad, dx / d * tilt, dy / d * tilt, 0.f, 0.f);
    arrived = false;
}

// The cursor drawn in seat 2's tile, where the menu's mouse is (the spot mapped as the tile drew the menu)
void cursorChecks(const char* what)
{
    float      px = 0.f, py = 0.f, wx = 0.f, wy = 0.f;
    const bool shown = menuui::padCursor(px, py);
    (void)menuToWindow(m_mousex, m_mousey, wx, wy);
    vrect_t tile;
    SCR_SeatRect(1, &tile);
    const bool  inTile = px >= static_cast<float>(glx + tile.x) && px < static_cast<float>(glx + tile.x + tile.width) &&
                         py >= static_cast<float>(gly + tile.y) && py < static_cast<float>(gly + tile.y + tile.height);
    const float gap    = za::sqrt((wx - px) * (wx - px) + (wy - py) * (wy - py));
    pcheck(shown && inTile && gap <= nearPixels,
           va("%s: the cursor shown in seat 2's tile (%.0f %.0f; tile %d %d %d x %d), the menu's mouse under it (%.1f px off)",
              what,
              px,
              py,
              tile.x,
              tile.y,
              tile.width,
              tile.height,
              gap));
}

void pfinish()
{
    MenuPadTest& t = menuPadTest;
    IN_MockPadAxes(seatPad, 0.f, 0.f, 0.f, 0.f);
    for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
    {
        IN_MockPadButton(seatPad, b, false);
    }
    if (key_dest == key_menu)
    {
        IN_Activate();
        key_dest = key_game;
        m_state  = m_none;
    }
    {
        const Scope in(at(0));
        Cvar_SetValueQuick(&vr_coop_markers, t.markers1);
        Cvar_SetValueQuick(&vr_coop_markers_hidden, t.hidden1);
        Cvar_SetValueQuick(&vr_coop_markers_icons, t.icons1);
        Cvar_SetValueQuick(&vr_crosshair, t.cross1);
        Cvar_SetValueQuick(&vr_player_hue, t.hue1);
    }
    Cbuf_AddText("seat_look_reset 2\n");
    if (plays(1))
    {
        Cbuf_AddText("seat_leave 2\n");
    }
    IN_MockPad(seatPad, false);
    t.on = false;
    t.tally.verdict("seat_menupad_test");
}

// A row of the HUD page steered to (at `frac` of a slider's track; elsewhere its value column's middle)
bool steerToRow(const cvar_t* var, const char* label, const float frac)
{
    bool             arrived = false;
    const MenuWindow w;
    float            cy = 0.f;
    if (!menu::rowPlace(var, label, menuPadTest.row, cy))
    {
        return false;
    }
    steer(menu::sliderX(frac), cy, menu::cursorRow() == menuPadTest.row, arrived);
    return arrived;
}

void stageStep()
{
    MenuPadTest& t = menuPadTest;
    switch (t.stage)
    {
        case 0:
            if (!qvr::svstatus::local().active || !joined(0))
            {
                return;
            }
            t.markers1 = vr_coop_markers.value;
            t.hidden1  = vr_coop_markers_hidden.value;
            t.icons1   = vr_coop_markers_icons.value;
            t.cross1   = vr_crosshair.value;
            t.hue1     = vr_player_hue.value;
            IN_MockPad(seatPad, true);
            Cbuf_AddText(va("vr_pad_cursor 1; seat_join %d\n", seatPad));
            pnext();
            return;
        case 1:
            if (!joined(1) || scr_con_current > 0.f)
            {
                return;
            }
            ppress(SDL_CONTROLLER_BUTTON_START);
            pnext();
            return;
        case 2:
            if (VR_MenuSeat() != 1)
            {
                return;
            }
            {
                const Scope in(at(1));
                Cbuf_AddText(va("menu_vr %d\n", menu::hudPage())); // (Options > HUD, Haptics and Sound, as seat 2)
            }
            pnext(4);
            return;
        case 3:
            pcheck(m_state == m_vr && menu::currentPage() == menu::hudPage() && VR_MenuSeat() == 1,
                   "seat 2's menu on Options > HUD, Haptics and Sound (its own, in its tile)");
            pnext();
            return;
        case 4: // the stick onto the marker icons' switch (Player Markers is a choice: menuopts)
            if (!steerToRow(&vr_coop_markers_icons, nullptr, 0.5f))
            {
                return;
            }
            cursorChecks("the stick onto a switch: its row selected");
            Cbuf_AddText("screenshot\n");
            t.before = valueOf(1, vr_coop_markers_icons);
            t.seat1  = valueOf(0, vr_coop_markers_icons);
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 5:
            pcheck(valueOf(1, vr_coop_markers_icons) != t.before && valueOf(0, vr_coop_markers_icons) == t.seat1,
                   va("A on the switch flips seat 2's Control Scheme Icons (%.0f -> %.0f), seat 1's kept (%.0f)",
                      t.before,
                      valueOf(1, vr_coop_markers_icons),
                      valueOf(0, vr_coop_markers_icons)));
            pnext();
            return;
        case 6: // a choice: Player Markers (menuopts: a wrapper over seat 2's own two settings; the flat screen's
                // Crosshair row is vr_menu_flat_crosshair's since optfix, so vr_crosshair's is not on this page)
            if (!steerToRow(&vr_menu_coop_markers, nullptr, 0.5f))
            {
                return;
            }
            cursorChecks("the stick onto a choice");
            t.before = markersOf(1);
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 7:
        {
            const bool list = menu::escapeLocal();
            pcheck(list || markersOf(1) != t.before, va("A on the choice %s", list ? "opens its list" : "steps it"));
            if (list)
            {
                ppress(SDL_CONTROLLER_BUTTON_B);
            }
            pnext();
            return;
        }
        case 8:
            pcheck(!menu::escapeLocal() && m_state == m_vr && VR_MenuSeat() == 1,
                   "the choice's list shut (B), the page still open");
            pnext();
            return;
        case 9: // the Player Effects Colour row (colorrow: one row, its pop-up)
            if (!steerToRow(&vr_player_hue, nullptr, 0.25f))
            {
                return;
            }
            cursorChecks("the stick onto the Player Effects Colour row");
            t.seat1   = valueOf(0, vr_player_hue);
            t.presses = 0;
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 10: // its pop-up: the d-pad steps the hue, A is OK
        {
            const cvar_t* opener;
            {
                const MenuWindow w;
                opener = menu::colourPopOpener();
            }
            if (t.presses == 0)
            {
                pcheck(opener == &vr_player_hue, "A on the row opens the colour pop-up in seat 2's menu");
                t.before = valueOf(1, vr_player_hue);
                ppress(t.before >= 350.f ? SDL_CONTROLLER_BUTTON_DPAD_LEFT : SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
                t.presses = 1;
                return;
            }
            if (t.presses == 1)
            {
                ppress(SDL_CONTROLLER_BUTTON_A);
                t.presses = 2;
                return;
            }
            const float h = valueOf(1, vr_player_hue);
            pcheck(!opener && h != t.before && za::fabs(h - t.before) <= 5.01f && valueOf(0, vr_player_hue) == t.seat1,
                   va("the d-pad steps seat 2's hue (%.0f -> %.0f), A keeps it and closes the pop-up, seat 1's kept (%.0f)",
                      t.before,
                      h,
                      valueOf(0, vr_player_hue)));
            pnext(4);
            return;
        }
        case 11: // a link
        {
            int   row = 0;
            float cy  = 0.f;
            bool  shown;
            {
                const MenuWindow w;
                shown = menu::rowPlace(nullptr, "Doom on the Wrist Gadget", row, cy);
            }
            if (!shown) // (the headset's only since optfix: hidden on the flat screen, so no link on this page here)
            {
                Con_Printf("seat_menupad_test: (no link shown on the HUD page on the flat screen: its stage skipped)\n");
                t.stage = 12;
                pnext();
                return;
            }
        }
            if (!steerToRow(nullptr, "Doom on the Wrist Gadget", 0.5f))
            {
                return;
            }
            cursorChecks("the stick onto a link");
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 12:
            pcheck(m_state == m_vr && menu::currentPage() == menu::doomPage(), "A on the link opens its page");
            ppress(SDL_CONTROLLER_BUTTON_B);
            pnext();
            return;
        case 13:
            pcheck(menu::currentPage() == menu::hudPage(), "B back to the HUD page");
            t.presses = 0;
            {
                const MenuWindow w;
                float            cy = 0.f;
                (void)menu::rowPlace(&vr_coop_markers_icons, nullptr, t.row, cy);
            }
            t.before = valueOf(1, vr_coop_markers_icons);
            pnext();
            return;
        case 14: // the d-pad onto the marker icons' switch, then A
            if (menu::cursorRow() != t.row && t.presses < 24)
            {
                ppress(menu::cursorRow() < t.row ? SDL_CONTROLLER_BUTTON_DPAD_DOWN : SDL_CONTROLLER_BUTTON_DPAD_UP);
                t.presses++;
                return;
            }
            {
                float px, py;
                pcheck(menu::cursorRow() == t.row && !menuui::padCursor(px, py),
                       va("the d-pad steps the rows to the marker icons' switch (%d presses), the cursor hidden",
                          t.presses));
            }
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 15:
            pcheck(valueOf(1, vr_coop_markers_icons) != t.before, "A (no cursor) flips the selected switch");
            pnext();
            return;
        case 16: // the corner's Options shortcut
        {
            bool arrived = false;
            {
                const MenuWindow w;
                float            cx = 0.f, cy = 0.f;
                if (!menuui::toolPlace("Options", cx, cy))
                {
                    if (t.frames > 30)
                    {
                        pcheck(false, "the corner's Options button shown in seat 2's menu");
                        pfinish();
                    }
                    return;
                }
                const char* under = menuui::toolUnderMouse();
                steer(cx, cy, under && !ZA_STRCMP(under, "Options"), arrived);
            }
            if (!arrived)
            {
                return;
            }
            cursorChecks("the stick onto the corner's Options shortcut");
            pnext(3); // (drawn lit, for the picture)
            return;
        }
        case 17:
            Cbuf_AddText("screenshot\n");
            ppress(SDL_CONTROLLER_BUTTON_A);
            pnext();
            return;
        case 18:
            pcheck(m_state == m_vr && menu::currentPage() == menu::settingsPage() && VR_MenuSeat() == 1,
                   "A on the shortcut opens Options in seat 2's menu");
            pfinish();
            return;
        default:
            pfinish();
            return;
    }
}

void menuPadTest_f()
{
    seattest::start(menuPadTestFrame, [] { return menuPadTest.on; });
    menuPadTest    = MenuPadTest{};
    menuPadTest.on = true;
    Con_Printf("seat_menupad_test: started (it runs once the map is up)\n");
}

} // namespace

void menuPadTestFrame()
{
    MenuPadTest& t = menuPadTest;
    if (t.wait > 0)
    {
        if (--t.wait == 2 && t.releaseButton >= 0)
        {
            IN_MockPadButton(seatPad, t.releaseButton, false);
            t.releaseButton = -1;
        }
        return;
    }
    if (++t.frames > stageFrames)
    {
        Cmd_ExecuteString("vr_menu_pad_report", src_command);
        pcheck(false, va("timed out (stage %d)", t.stage));
        pfinish();
        return;
    }
    stageStep();
}

void registerMenuPadCommands()
{
    Cmd_AddCommand("vr_seat_menupad_test", menuPadTest_f);
}

} // namespace qvr::seat
