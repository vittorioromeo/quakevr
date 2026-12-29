// vr_seatopts_test.cpp -- splitopts (docs/vr-port/SPLITSCREEN.md section 41): vr_seat_opts_test <2-4>.
//
// His items 2 and 5 of 2026-11-29 (the game's own menus for every player; the player effects hue each player's), with N
// seats (seat 1 and N - 1 mock pads joined), flatscreen, coop e1m1:
//   - seat 2's Start opens the game's main menu as seat 2's (its tile, its keys; seat 1 plays); seat 2 opens the game's
//     Player Appearance page (menu_vr, run as seat 2) and its d-pad steps Body Build: seat 2's value changes, seat 1's
//     not; the Colours page's Player Effects Hue likewise; seat 1's Start meanwhile leaves seat 2's menu alone; a picture;
//   - every seat its own hue (and the laser crosshair, which follows it): each tile's view, read back as it is drawn
//     (SCR_SeatProbe), gains many pixels of its own seat's hue and few of the others' (over the same tiles before the
//     hues: the scene's own colours subtracted); in each seat's scope the effects'
//     hue (hue::of) is its own; a picture of the tiles.
// Verdict "seat_opts_test: N passed, M failed" (Misc/quakevr/seat_opts_test.sh runs N = 2, 3, 4).
#include "vr_seat_tests.hpp"
#include "keys_seat.h"
#include "vr_seat.hpp"

#include "cvars/vr_cvars_body.hpp"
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
#include "vr_hue.hpp"
#include "vr_engine_render.hpp"
#include "vr_menu.hpp"
#include "vr_testkit.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include "SDL_gamecontroller.h"

namespace qvr::seat
{

namespace
{

constexpr float testHues[maxSeats] = {300.f, 180.f, 150.f, 210.f}; // (clear of the seat markers' and e1m1's colours)
constexpr float hueWindow   = 12.f; // a pixel counts for a hue within this many degrees, saturated and bright enough
constexpr int   probeFrames = 12;   // the tiles drawn (and counted) with the hues set
constexpr int   stageFrames = 1440; // a stage's give-up (20 s of game time): a FAIL "timed out"
constexpr int   ownMin      = 100;  // a tile's pixels of its own hue over the probe, at least

struct OptsTest
{
    testkit::Tally tally;
    bool           on            = false;
    int            stage         = 0;
    int            frames        = 0;
    int            wait          = 0;
    int            seats         = 2;
    int            releasePad    = -1;
    int            releaseButton = -1;
    float          hue1 = 0.f, sat1 = 0.f, build1 = 0.f, cross1 = 0.f, crossSize1 = 0.f;
    int            draws = 0;
    bool           probe = false;
    int            phase = 0;                       // 0: the tiles before the hues (the scene's own), 1: with them
    int            counts[2][maxSeats][maxSeats]{}; // [phase][the tile's seat][a seat's hue]: its pixels of that hue
    int            probed[maxSeats]{};              // the tile's read-backs counted (with the hues)
    unsigned int   uploads0 = 0, swaps0 = 0;        // (splitprof) the sighted skins' uploads and swaps before the hues
} optsTest;                                         // seat-shared: the test's own state

bool ocheck(const bool ok, const char* what)
{
    if (optsTest.tally.check(ok, "seat_opts_test", what))
    {
        Con_Printf("seat_opts_test: PASS %s\n", what);
    }
    return ok;
}

void onext(const int wait = 0)
{
    optsTest.stage++;
    optsTest.frames = 0;
    optsTest.wait   = wait;
}

void opress(const int pad, const int button)
{
    IN_MockPadButton(pad, button, true);
    optsTest.releasePad    = pad;
    optsTest.releaseButton = button;
    optsTest.wait          = 4;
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

[[nodiscard]] keydest_t keysOf(const int s)
{
    const Scope in(at(s));
    return Key_SeatDest();
}

void closeTheMenu()
{
    if (key_dest == key_menu)
    {
        IN_Activate();
        key_dest = key_game;
        m_state  = m_none;
    }
}

void ofinish()
{
    OptsTest& t = optsTest;
    for (int p = 0; p < maxSeats - 1; p++)
    {
        for (int b = 0; b < SDL_CONTROLLER_BUTTON_MAX; b++)
        {
            IN_MockPadButton(p, b, false);
        }
    }
    t.probe = false;
    closeTheMenu();
    {
        const Scope in(at(0)); // (seat 1's own values back)
        Cvar_SetValueQuick(&vr_player_hue, t.hue1);
        Cvar_SetValueQuick(&vr_player_saturation, t.sat1);
        Cvar_SetValueQuick(&vr_crosshair, t.cross1);
        Cvar_SetValueQuick(&vr_crosshair_size, t.crossSize1);
    }
    for (int s = 1; s < maxSeats; s++)
    {
        Cbuf_AddText(va("seat_look_reset %d\n", s + 1));
        if (plays(s))
        {
            Cbuf_AddText(va("seat_leave %d\n", s + 1));
        }
    }
    for (int p = 0; p < maxSeats - 1; p++)
    {
        IN_MockPad(p, false);
    }
    t.on = false;
    t.tally.verdict("seat_opts_test");
}

void optsStage()
{
    OptsTest& t = optsTest;
    switch (t.stage)
    {
        case 0:
            if (!qvr::svstatus::local().active || !joined(0))
            {
                return;
            }
            t.hue1       = vr_player_hue.value;
            t.sat1       = vr_player_saturation.value;
            t.build1     = vr_body_build.value;
            t.cross1     = vr_crosshair.value;
            t.crossSize1 = vr_crosshair_size.value;
            for (int p = 0; p < t.seats - 1; p++)
            {
                IN_MockPad(p, true);
                Cbuf_AddText(va("seat_join %d\n", p));
            }
            onext();
            return;
        case 1:
            if (scr_con_current > 0.f)
            {
                return; // (the console of the map's start rolled up: the pictures clear)
            }
            for (int s = 1; s < t.seats; s++)
            {
                if (!joined(s))
                {
                    return;
                }
            }
            ocheck(inPlay() == t.seats, va("%d seats play", t.seats));
            opress(0, SDL_CONTROLLER_BUTTON_START); // (pad 1: seat 2's)
            onext();
            return;
        case 2:
            if (VR_MenuSeat() != 1)
            {
                return;
            }
            ocheck(m_state == m_main && keysOf(1) == key_menu && keysOf(0) == key_game,
                   "2: seat 2's Start opens the game's main menu, as seat 2's (its keys; seat 1's the game's)");
            {
                const Scope in(at(1)); // (its command runs as it: Cbuf's seat marker)
                Cbuf_AddText(va("menu_vr %d \"Body Build\"\n", menu::appearancePage()));
            }
            onext(3);
            return;
        case 3:
            ocheck(m_state == m_vr && VR_MenuSeat() == 1, "2: seat 2 opens the game's Player Appearance page, its own");
            t.draws = menuTileDraws();
            Cbuf_AddText("screenshot\n"); // (seat 2's tile with the real customization page: run.sh -Out composes it)
            onext(2);
            return;
        case 4:
            opress(0, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
            onext();
            return;
        case 5:
        {
            const float b2 = valueOf(1, vr_body_build), b1 = valueOf(0, vr_body_build);
            ocheck(b2 != t.build1 && b1 == t.build1,
                   va("2: seat 2's d-pad steps Body Build: seat 2's %.0f, seat 1's as it was (%.0f)",
                      static_cast<double>(b2),
                      static_cast<double>(b1)));
            ocheck(menuTileDraws() > t.draws, "2: the page drawn in seat 2's tile");
            {
                const Scope in(at(1));
                Cbuf_AddText(va("menu_vr %d \"Player Effects Hue\"\n", menu::coloursPage()));
            }
            onext(3);
            return;
        }
        case 6:
            opress(0, SDL_CONTROLLER_BUTTON_DPAD_RIGHT);
            onext();
            return;
        case 7:
        {
            const float h2 = valueOf(1, vr_player_hue), h1 = valueOf(0, vr_player_hue);
            ocheck(h2 != t.hue1 && h1 == t.hue1 && lookOwns(1, &vr_player_hue),
                   va("5: seat 2's Player Effects Hue its own (%.0f), seat 1's as it was (%.0f)",
                      static_cast<double>(h2),
                      static_cast<double>(h1)));
            {
                const Scope in(at(0));
                M_ToggleMenu_f(); // (seat 1's Start)
            }
            ocheck(VR_MenuSeat() == 1 && m_state == m_vr, "seat 1's Start leaves seat 2's menu alone (one menu at a time)");
            closeTheMenu();
            t.phase = 0; // (first the scene's own pixels of those hues, the laser off: subtracted)
            t.probe = true;
            onext(probeFrames);
            return;
        }
        case 8:
        {
            // every seat its own hue, the laser crosshair (it follows the hue) on
            for (int s = 0; s < t.seats; s++)
            {
                const Scope in(at(s));
                Cvar_SetValueQuick(&vr_player_hue, testHues[s]);
                Cvar_SetValueQuick(&vr_player_saturation, 1.f);
                Cvar_SetValueQuick(&vr_crosshair, 2.f);
                Cvar_SetValueQuick(&vr_crosshair_size, 3.f);
            }
            {
                int kept = 0, keyed = 0;
                TexMgr_VariantStats(&t.uploads0, &t.swaps0, &kept, &keyed);
            }
            t.phase = 1;
            onext(probeFrames);
            return;
        }
        case 9:
            t.probe = false;
            for (int s = 0; s < t.seats; s++)
            {
                int other = 0;
                for (int k = 0; k < t.seats; k++)
                {
                    other = k != s ? za::max(other, t.counts[1][s][k] - t.counts[0][s][k]) : other;
                }
                const int own = t.counts[1][s][s] - t.counts[0][s][s];
                Con_Printf("seat_opts_test: tile %d by hue: %d/%d %d/%d %d/%d %d/%d (before/with)\n",
                           s + 1,
                           t.counts[0][s][0],
                           t.counts[1][s][0],
                           t.counts[0][s][1],
                           t.counts[1][s][1],
                           t.counts[0][s][2],
                           t.counts[1][s][2],
                           t.counts[0][s][3],
                           t.counts[1][s][3]);
                Con_Printf("seat_opts_test: tile %d: %d more pixels of its hue %.0f, at most %d more of another's (%d read-backs)\n",
                           s + 1,
                           own,
                           static_cast<double>(testHues[s]),
                           other,
                           t.probed[s]);
                // (another seat's hue may show too: that player in view, his own effects; the matrix above says)
                ocheck(t.probed[s] > 0 && own >= ownMin,
                       va("5: seat %d's tile drawn in its own hue (%d pixels; another's at most %d)", s + 1, own, other));
                ocheck(za::fabs(valueOf(s, vr_player_hue) - testHues[s]) < 0.01f &&
                           [s]
                {
                    const Scope in(at(s));
                    return za::fabs(hue::of(vr_crosshair_hue) - testHues[s]) < 0.01f;
                }(),
                       va("5: in seat %d's scope the effects' hue is its own", s + 1));
            }
            {
                // splitprof: the sighted skins (each seat's sights in its own colour) uploaded once for each new
                // colour, then swapped back in at each seat's pass (gl_texmgr_variants.c), not uploaded at every pass
                unsigned int uploads = 0, swaps = 0;
                int          kept = 0, keyed = 0;
                TexMgr_VariantStats(&uploads, &swaps, &kept, &keyed);
                uploads -= t.uploads0;
                swaps -= t.swaps0;
                Con_Printf("seat_opts_test: sighted skins: %d keyed, %d kept aside; over the probe %u uploads, %u swaps\n",
                           keyed,
                           kept,
                           uploads,
                           swaps);
                ocheck(keyed > 0 && kept >= keyed * (t.seats - 1) / 2,
                       va("splitprof: each seat's sight colour kept (%d skins keyed, %d images kept)", keyed, kept));
                ocheck(uploads <= static_cast<unsigned int>((t.seats + 1) * keyed) &&
                           swaps >= static_cast<unsigned int>(probeFrames / 2 * keyed),
                       va("splitprof: the sighted skins swapped at each seat's pass, not uploaded (%u uploads, %u swaps, %d skins)",
                          uploads,
                          swaps,
                          keyed));
            }
            Cbuf_AddText("screenshot\n"); // (the tiles, each its own hue)
            onext(2);
            return;
        default:
            ofinish();
            return;
    }
}

void optsTest_f()
{
    seattest::start(optsTestFrame, [] { return optsTest.on; });
    optsTest       = OptsTest{};
    optsTest.seats = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 2, maxSeats) : 2;
    optsTest.on    = true;
    Con_Printf("seat_opts_test: started (%d seats)\n", optsTest.seats);
}

[[nodiscard]] float hueOf(const unsigned char* p, float& sat, float& val)
{
    const float r = p[0] / 255.f, g = p[1] / 255.f, b = p[2] / 255.f;
    const float mx = za::max(r, za::max(g, b)), mn = za::min(r, za::min(g, b)), d = mx - mn;
    val = mx;
    sat = mx > 0.f ? d / mx : 0.f;
    if (d <= 0.f)
    {
        return 0.f;
    }
    float h = mx == r ? (g - b) / d : mx == g ? 2.f + (b - r) / d : 4.f + (r - g) / d;
    h *= 60.f;
    return h < 0.f ? h + 360.f : h;
}

} // namespace

void optsTestFrame()
{
    OptsTest& t = optsTest;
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
        ocheck(false, va("timed out (stage %d)", t.stage));
        ofinish();
        return;
    }
    optsStage();
}

void registerOptsCommands()
{
    Cmd_AddCommand("vr_seat_opts_test", optsTest_f);
}

} // namespace qvr::seat

extern "C" int VR_SeatHueProbeOn()
{
    return qvr::seat::optsTest.probe ? 1 : 0;
}

extern "C" void VR_SeatHueProbe(const unsigned char* rgb, const int w, const int h)
{
    using namespace qvr::seat;
    OptsTest& t = optsTest;
    const int s = current().index;
    if (!t.probe || s < 0 || s >= t.seats)
    {
        return;
    }
    t.probed[s] += t.phase;
    for (int i = 0; i < w * h; i++)
    {
        float       sat = 0.f, val = 0.f;
        const float hue = hueOf(rgb + i * 3, sat, val);
        if (sat < 0.5f || val < 0.35f)
        {
            continue;
        }
        for (int k = 0; k < t.seats; k++)
        {
            float d = za::fabs(hue - testHues[k]);
            d       = za::min(d, 360.f - d);
            t.counts[t.phase][s][k] += d < hueWindow ? 1 : 0;
        }
    }
}
