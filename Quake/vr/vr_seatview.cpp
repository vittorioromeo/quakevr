// vr_seatview.cpp -- splitview (his splitscreen test round, 2026-11-28; docs/vr-port/SPLITSCREEN.md section 36): the lines
// between the seats' tiles, and the test of what each seat draws of the others.
//
// The lines (his item 12: "A visor-styled line separating the various sub-screens in the layout would be nice"): while
// seats are drawn in tiles, every edge two tiles share gets a line in the flat visor HUD's colours (gadget::visorColors:
// the panels' bright line on their dark face, a soft glow of the line's colour either side), its width from the
// window's height. scr_splitlines (archived, default 1): 0 none.
//
// vr_seat_view_test (Misc/quakevr/seat_view_test.sh; run in a local coop game on vrteleporters, maxplayers 4,
// -flatscreenmode, or right before its map command): seat 2 joins by a mock pad; then
//  - item 5: each seat's client has the other's calibration (each seat sends its own) and draws the other's copy at the
//    eye height the other's own copy of it has (the two copies alike);
//  - item 6: each seat's client receives the other's worn ammo pouch and draws it on his copy;
//  - item 2: seat 1 stands before a teleporter (its picture read: its probe grid), then seat 2 in the same place, turned
//    the same way: seat 2's picture is seat 1's (the view through the gate drawn for its tile too); a screenshot of each;
//  - item 12: side by side and stacked with 2 seats, one wide on top with 3, the grid with 4: the line's middle pixel
//    read back after it was drawn in the line's colour; a screenshot of each layout.
// Verdict "seat_view_test: N passed, M failed".
#include "q_types.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"

#include <glm/vec3.hpp>
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vid.h"
#include "screen.h"
#include "draw.h"
#include "client.h"
#include "input.h"
#include "glquake.h"
#include "host.h"
#include "vr_gadget.hpp"
#include "vr_move.hpp"
#include "vr_mpavatar.hpp"
#include "vr_portals.hpp"
#include "vr_server.hpp"
#include "vr_testkit.hpp"
#include "vr_view.hpp"
#include "vr_visor.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"

extern "C" cvar_t scr_splitlines, scr_seatmarkers;

namespace qvr::seat
{

namespace
{

// The lines' read-back (vr_seat_view_test): the first shared edge's middle pixel after the lines were drawn
struct LineProbe
{
    byte      px[3] = {};
    int       frame = -1; // host_framecount when read
    int       edges = 0;  // the edges drawn that frame
    glm::vec3 want{0.f};  // the line's colour drawn (0..255)
};
// seat-shared: the window's lines, drawn once a frame over every tile
LineProbe lineProbe;

// One line along a tile's edge, centred on it: (x, y) its start in window pixels from the top left, `along` its length,
// vertical or not; `core` the bright line's width in pixels. Canvas units are the window's gui units.
void drawLine(const int x, const int y, const int along, const bool vertical, const float core, const gadget::VisorColors& c)
{
    const float sx   = static_cast<float>(vid.guiwidth) / static_cast<float>(za::max(glwidth, 1));
    const float sy   = static_cast<float>(vid.guiheight) / static_cast<float>(za::max(glheight, 1));
    const auto  band = [&](const float half, const glm::vec3& rgb, const float alpha)
    {
        const float colour[3] = {rgb.r, rgb.g, rgb.b};
        if (vertical)
        {
            Draw_FillEx((static_cast<float>(x) - half) * sx,
                        static_cast<float>(y) * sy,
                        2.f * half * sx,
                        static_cast<float>(along) * sy,
                        colour,
                        alpha);
        }
        else
        {
            Draw_FillEx(static_cast<float>(x) * sx,
                        (static_cast<float>(y) - half) * sy,
                        static_cast<float>(along) * sx,
                        2.f * half * sy,
                        colour,
                        alpha);
        }
    };
    // the glow (the line's colour fading out), the panel's dark face, the bright line
    band(core * 4.5f, c.line, 0.08f);
    band(core * 3.f, c.line, 0.14f);
    band(core * 1.5f + 1.f, c.face, 0.92f);
    band(core * 0.5f, c.line, 1.f);
}

} // namespace

} // namespace qvr::seat

using namespace qvr;

// gl_screen.c's SCR_UpdateScreen, in the window's 2D pass after the seats' tiles (their views, HUDs and seat menus) and
// before the shared 2D (the console, the full menu): a line on every edge two tiles share (only the right and bottom
// edges inside the window: each shared edge once).
extern "C" void VR_SeatSeparators(void)
{
    if (scr_splitlines.value <= 0.f || SCR_SeatsDrawn() <= 1)
    {
        return;
    }
    vrect_t win;
    SCR_SeatWindow(&win);
    const gadget::VisorColors c    = gadget::visorColors();
    const float               core = za::max(2.f, static_cast<float>(win.height) / 360.f); // (3 pixels at 1080 lines)
    GL_SetCanvas(CANVAS_DEFAULT);
    int edges = 0, probeX = -1, probeY = -1;
    for (int s = 0; s < seat::maxSeats; s++)
    {
        if (!seat::plays(s))
        {
            continue;
        }
        vrect_t t;
        SCR_SeatRect(s, &t);
        if (t.x + t.width < win.width)
        {
            seat::drawLine(t.x + t.width, t.y, t.height, true, core, c);
            if (edges++ == 0)
            {
                probeX = t.x + t.width;
                probeY = t.y + t.height / 2;
            }
        }
        if (t.y + t.height < win.height)
        {
            seat::drawLine(t.x, t.y + t.height, t.width, false, core, c);
            if (edges++ == 0)
            {
                probeX = t.x + t.width / 2;
                probeY = t.y + t.height;
            }
        }
    }
    // (a 4-cell grid of 3 seats: the empty cell's edges are the seats' own, drawn above)
    if (scr_seatmarkers.value >= 2 && probeX >= 0) // (vr_seat_view_test: the line read back where it was drawn)
    {
        Draw_Flush();
        glPixelStorei(GL_PACK_ALIGNMENT, 1);
        glReadPixels(glx + probeX, gly + glheight - 1 - probeY, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, seat::lineProbe.px);
        glPixelStorei(GL_PACK_ALIGNMENT, 4);
        seat::lineProbe.frame = host_framecount;
        seat::lineProbe.edges = edges;
        seat::lineProbe.want  = c.line * 255.f;
    }
}

namespace qvr::seat
{

namespace
{

enum class Step
{
    Off,
    WaitGame,   // seat 1 in the game
    WaitJoined, // the seats wanted signed on
    Settle,     // each seat's client has the other's calibration and pouch (or the step's give-up)
    PortalA,    // seat 1 before the teleporter, seat 2 away: seat 1's picture read, a screenshot
    PortalB,    // seat 1 away, seat 2 where seat 1 was: seat 2's picture read and compared, a screenshot
    Lines,      // each layout: its line read back, a screenshot
    WaitLeft,   // the seats left
};

// The places (vrteleporters: Misc/quakevr/teleporters' tests): before a gate facing it, and two away from it.
constexpr const char* gateSpot = "-256 600 24 0 90 0";
// (PortalB: seat 1 before another gate meanwhile, its own view through it drawn first each frame into the targets the
// seats share: a seat 2 view through the gate drawn or read in the wrong place shows seat 1's, not a stale copy of its own)
constexpr const char* awaySpot[2] = {"-1560 560 24 0 180 0", "0 590 24 0 90 0"};

constexpr int   stepFrames  = 1440; // a step's give-up (20 s of game time): FAIL "timed out"
constexpr int   settleMost  = 720;  // Settle's wait for the calibrations and pouches (then checked as they are)
constexpr int   drawsWanted = 24;   // each seat drawn this many times after a move before its picture is read
constexpr float alikeMin    = 0.9f; // two pictures of one view (the probe grids' correlation)
constexpr float offMost     = 6.f;  // ... their blocks' mean luminance difference at most (the smear: 0.976, ~20 apart)
constexpr float acrossMin = 0.6f; // seat 2's rows' detail at least this share of seat 1's (the smear: 0.976, ~20 apart)
constexpr float eyeTolerance  = 0.5f; // units: the two copies' eye heights
constexpr int   lineTolerance = 24;   // the line's pixel from its colour (0..255)

// The layouts read (item 12): 2 seats side by side and stacked, 3 one wide on top, 4 the grid.
struct LayoutCase
{
    int         seats;
    int         layout;
    const char* name;
};
constexpr LayoutCase layouts[] = {{2, 1, "side by side"}, {2, 2, "stacked"}, {3, 3, "one wide on top"}, {4, 4, "grid"}};
constexpr int        layoutCount = static_cast<int>(sizeof(layouts) / sizeof(layouts[0]));

// seat-shared: vr_seat_view_test's own state machine
struct ViewTest
{
    testkit::Tally tally;
    Step           step              = Step::Off;
    int            frames            = 0;
    int            drawnAt[maxSeats] = {};
    int            phase             = 0; // within a step (Lines: the layout read; Portal*: moved, settled, shot)
    int            layoutAt          = 0;
    float          notifyTime        = 3.f;
    byte           picture[SEAT_PROBEGRID * SEAT_PROBEGRID] = {}; // seat 1's before the gate
} viewTest;

bool check(const bool ok, const char* what)
{
    if (viewTest.tally.check(ok, "seat_view_test", what))
    {
        Con_Printf("seat_view_test: PASS %s\n", what);
    }
    return ok;
}

void go(const Step s)
{
    viewTest.step   = s;
    viewTest.frames = 0;
    viewTest.phase  = 0;
    for (int i = 0; i < maxSeats; i++)
    {
        viewTest.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
    }
}

// Every seat in play drawn `n` times since the step (or its phase) began.
[[nodiscard]] bool drawn(const int n)
{
    for (int s = 0; s < maxSeats; s++)
    {
        if (plays(s) && V_SeatViewOf(s)->drawnframes - viewTest.drawnAt[s] < n)
        {
            return false;
        }
    }
    return true;
}

void restart()
{
    for (int i = 0; i < maxSeats; i++)
    {
        viewTest.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
    }
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

[[nodiscard]] int playerOf(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n ? n->cstate.viewentity : 0;
}

[[nodiscard]] bool booted(const int s)
{
    const Scope in(at(s));
    return !visor::active() || visor::booted();
}

// How alike two probe grids are (vr_seatrender.cpp's pictureCorrelation: the inner blocks' luminance, -1..1).
// The inner blocks' mean luminance difference (0..255).
[[nodiscard]] float meanDifference(const byte* a, const byte* b)
{
    constexpr int g   = SEAT_PROBEGRID;
    int           sum = 0, n = 0;
    for (int y = 1; y < g - 1; y++)
    {
        for (int x = 1; x < g - 1; x++)
        {
            sum += za::abs(static_cast<int>(a[y * g + x]) - static_cast<int>(b[y * g + x]));
            n++;
        }
    }
    return static_cast<float>(sum) / static_cast<float>(n);
}

// The detail along the inner rows: the mean luminance step from a block to the next in its row.
[[nodiscard]] float acrossRows(const byte* a)
{
    constexpr int g   = SEAT_PROBEGRID;
    int           sum = 0, n = 0;
    for (int y = 1; y < g - 1; y++)
    {
        for (int x = 1; x < g - 2; x++)
        {
            sum += za::abs(static_cast<int>(a[y * g + x + 1]) - static_cast<int>(a[y * g + x]));
            n++;
        }
    }
    return static_cast<float>(sum) / static_cast<float>(n);
}

[[nodiscard]] float correlation(const byte* a, const byte* b)
{
    constexpr int g  = SEAT_PROBEGRID;
    double        ma = 0.0, mb = 0.0;
    int           n = 0;
    for (int y = 1; y < g - 1; y++)
    {
        for (int x = 1; x < g - 1; x++)
        {
            ma += a[y * g + x];
            mb += b[y * g + x];
            n++;
        }
    }
    ma /= n;
    mb /= n;
    double sab = 0.0, saa = 0.0, sbb = 0.0;
    for (int y = 1; y < g - 1; y++)
    {
        for (int x = 1; x < g - 1; x++)
        {
            const double da = a[y * g + x] - ma, db = b[y * g + x] - mb;
            sab += da * db;
            saa += da * da;
            sbb += db * db;
        }
    }
    return saa > 0.0 && sbb > 0.0 ? static_cast<float>(sab / za::sqrt(saa * sbb)) : 0.f;
}

void finish()
{
    for (int s = maxSeats - 1; s >= 1; s--)
    {
        if (plays(s))
        {
            leaveSeat(s);
        }
        IN_MockPad(s - 1, false);
    }
    Cvar_Set("scr_seatmarkers", "0");
    Cvar_SetValue("con_notifytime", viewTest.notifyTime);
    go(Step::WaitLeft);
}

// Items 5 and 6: each seat's client against the other's player.
void checkOthers()
{
    {
        // (the server's side: what each seat's moves said it wears)
        PR_SwitchQCVM(&sv.qcvm);
        for (int i = 0; i < 2 && i < svs.maxclients; i++)
        {
            const client_t& c = svs.clients[i];
            const VrMove*   m = c.active && c.spawned && c.edict ? server::clientMove(c.edict) : nullptr;
            Con_Printf("seat_view_test: the server's move of player %d: %s, its gear %04x\n",
                       i + 1,
                       m ? "got" : "none",
                       m ? m->gear.shown : 0);
        }
        PR_SwitchQCVM(nullptr);
    }
    float eye[2] = {};
    for (int s = 0; s < 2; s++)
    {
        const int                    other = playerOf(1 - s);
        const Scope                  in(at(s));
        const mpavatar::Calibration* c = mpavatar::calibrationOf(other);
        check(c != nullptr, va("seat %d's client has seat %d's calibration (player %d)", s + 1, 2 - s, other));
        if (c)
        {
            check(mpavatar::ownCalibrationIs(*c),
                  va("seat %d's calibration of seat %d is his own settings' (one game's settings)", s + 1, 2 - s));
        }
        eye[s]            = mpavatar::copyEyeUnits(other);
        const int   pouch = mpavatar::gearSeen(other, VrDrawnGear::ammoPouch);
        VrDrawnGear own;
        view::netGear(own);
        Con_Printf("seat_view_test: seat %d: its own pouch %s, seat %d's received %d drawn %d, his copy's eye %.2f units\n",
                   s + 1,
                   (own.shown & (1 << VrDrawnGear::ammoPouch)) ? "shown" : "hidden",
                   2 - s,
                   pouch & 1,
                   (pouch >> 1) & 1,
                   static_cast<double>(eye[s]));
        check((own.shown & (1 << VrDrawnGear::ammoPouch)) != 0, va("seat %d wears its own ammo pouch (sent up)", s + 1));
        check(pouch == 3,
              va("seat %d's client draws seat %d's ammo pouch (received %d, drawn %d)",
                 s + 1,
                 2 - s,
                 pouch & 1,
                 (pouch >> 1) & 1));
    }
    check(eye[0] > 0.f && eye[1] > 0.f && za::abs(eye[0] - eye[1]) <= eyeTolerance,
          va("each seat draws the other at one eye height (seat 2 seen by seat 1 %.2f, seat 1 seen by seat 2 %.2f units)",
             static_cast<double>(eye[0]),
             static_cast<double>(eye[1])));
}

void testFrame()
{
    ViewTest& t = viewTest;
    t.frames++;
    if (t.frames > stepFrames && t.step != Step::WaitLeft)
    {
        check(false, va("timed out (step %d, phase %d)", static_cast<int>(t.step), t.phase));
        finish();
        return;
    }
    switch (t.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!(sv.active && svs.maxclients >= 4 && signedOn(0) && !cls.demoplayback))
            {
                return;
            }
            Cvar_Set("scr_seatmarkers", "2");
            Cvar_Set("scr_splitlayout", "1");
            t.notifyTime = Cvar_VariableValue("con_notifytime");
            Cvar_Set("con_notifytime", "0");
            IN_MockPad(0, true);
            check(joinPad(0) == 1, "seat 2 joins by a pad");
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            if (!signedOn(1))
            {
                return;
            }
            go(Step::Settle);
            return;
        case Step::Settle:
        {
            bool ready = drawn(drawsWanted) && booted(0) && booted(1);
            for (int s = 0; s < 2 && ready; s++)
            {
                const int   other = playerOf(1 - s);
                const Scope in(at(s));
                ready = mpavatar::calibrationOf(other) && mpavatar::gearSeen(other, VrDrawnGear::ammoPouch) == 3 &&
                        mpavatar::copyEyeUnits(other) > 0.f;
            }
            if (!ready && t.frames < settleMost)
            {
                return;
            }
            checkOthers();
            go(Step::PortalA);
            return;
        }
        case Step::PortalA:
        case Step::PortalB:
        {
            const bool a = t.step == Step::PortalA;
            if (t.phase == 0)
            {
                // (the one who stands away first: never both in one place)
                Cbuf_AddText(va("seat %d setpos %s\n", a ? 2 : 1, awaySpot[a ? 0 : 1]));
                Cbuf_AddText(va("seat %d setpos %s\n", a ? 1 : 2, gateSpot));
                t.phase = 1;
                restart();
                return;
            }
            if (t.phase == 1)
            {
                if (!drawn(drawsWanted))
                {
                    return;
                }
                const seatview_t* v = V_SeatViewOf(a ? 0 : 1);
                {
                    // (a gate in this seat's view there: the views through gates its camera would draw)
                    const Scope in(at(a ? 0 : 1));
                    portals::update(r_refdef.vieworg, r_refdef.viewangles, 0);
                    check(portals::viewCount(0) > 0,
                          va("seat %d before the gate sees it (%d views through gates)", a ? 1 : 2, portals::viewCount(0)));
                }
                if (!a)
                {
                    const Scope in(at(0));
                    portals::update(r_refdef.vieworg, r_refdef.viewangles, 0);
                    check(portals::viewCount(0) > 0,
                          va("seat 1 meanwhile before another gate (%d views through gates)", portals::viewCount(0)));
                }
                if (a)
                {
                    for (int i = 0; i < SEAT_PROBEGRID * SEAT_PROBEGRID; i++)
                    {
                        t.picture[i] = v->probegrid[i];
                    }
                    Con_Printf("seat_view_test: seat 1 before the gate at %.0f %.0f %.0f\n",
                               static_cast<double>(v->drawnorg[0]),
                               static_cast<double>(v->drawnorg[1]),
                               static_cast<double>(v->drawnorg[2]));
                }
                else
                {
                    const float alike   = correlation(t.picture, v->probegrid);
                    const float off     = meanDifference(t.picture, v->probegrid);
                    const float across1 = acrossRows(t.picture), across2 = acrossRows(v->probegrid);
                    check(alike >= alikeMin && off <= offMost,
                          va("seat 2 before the gate sees seat 1's picture there (the view through it drawn in its tile: "
                             "%.3f alike, %.1f apart, at %.0f %.0f %.0f)",
                             static_cast<double>(alike),
                             static_cast<double>(off),
                             static_cast<double>(v->drawnorg[0]),
                             static_cast<double>(v->drawnorg[1]),
                             static_cast<double>(v->drawnorg[2])));
                    // (the bug's smear: each row of the gate one colour, its picture's rows alike still)
                    check(across2 >= acrossMin * across1,
                          va("seat 2's view through the gate not smeared (the rows' detail "
                             "%.1f, seat 1's %.1f)",
                             static_cast<double>(across2),
                             static_cast<double>(across1)));
                }
                Cbuf_AddText("screenshot\n");
                t.phase = 2;
                restart();
                return;
            }
            if (drawn(2))
            {
                go(a ? Step::PortalB : Step::Lines);
            }
            return;
        }
        case Step::Lines:
        {
            const LayoutCase& lc = layouts[t.layoutAt];
            if (t.phase == 0)
            {
                for (int s = 1; s < lc.seats; s++)
                {
                    if (!plays(s))
                    {
                        IN_MockPad(s - 1, true);
                        joinPad(s - 1);
                    }
                }
                Cvar_SetValue("scr_splitlayout", static_cast<float>(lc.layout));
                t.phase = 1;
                return;
            }
            if (t.phase == 1)
            {
                for (int s = 0; s < lc.seats; s++)
                {
                    if (!signedOn(s) || !booted(s))
                    {
                        return;
                    }
                }
                t.phase = 2;
                restart();
                return;
            }
            if (t.phase == 2)
            {
                if (!drawn(drawsWanted) || lineProbe.frame < host_framecount - 1)
                {
                    return;
                }
                const LineProbe& p           = lineProbe;
                const bool       near        = za::abs(p.px[0] - static_cast<int>(p.want.r + 0.5f)) <= lineTolerance &&
                                               za::abs(p.px[1] - static_cast<int>(p.want.g + 0.5f)) <= lineTolerance &&
                                               za::abs(p.px[2] - static_cast<int>(p.want.b + 0.5f)) <= lineTolerance;
                const int        edgesWanted = lc.layout == 4  ? 4
                                               : lc.seats == 3 ? 2
                                                               : 1; // (the grid: two halves of each middle line)
                check(SCR_SplitLayout() == lc.layout && SCR_SeatsDrawn() == lc.seats,
                      va("%d seats %s (layout %d)", lc.seats, lc.name, SCR_SplitLayout()));
                check(p.edges == edgesWanted, va("%s: %d shared edges lined (%d wanted)", lc.name, p.edges, edgesWanted));
                check(near,
                      va("%s: the line drawn in the visor's line colour (%d %d %d, wanted %.0f %.0f %.0f)",
                         lc.name,
                         p.px[0],
                         p.px[1],
                         p.px[2],
                         static_cast<double>(p.want.r),
                         static_cast<double>(p.want.g),
                         static_cast<double>(p.want.b)));
                Cbuf_AddText("screenshot\n");
                t.phase = 3;
                restart();
                return;
            }
            if (!drawn(2))
            {
                return;
            }
            if (++t.layoutAt < layoutCount)
            {
                t.phase = 0;
                return;
            }
            finish();
            return;
        }
        case Step::WaitLeft:
            if (inPlay() > 1 && t.frames < stepFrames)
            {
                return;
            }
            check(inPlay() == 1, "the seats left: one seat plays");
            t.step = Step::Off;
            t.tally.verdict("seat_view_test");
            return;
    }
}

// vr_seat_view_test: run in a local coop game on vrteleporters (maxplayers 4, -flatscreenmode), or right before its map
// command: the test waits for the game.
void viewTest_f()
{
    viewTest = ViewTest{};
    go(Step::WaitGame);
    Con_Printf("seat_view_test: started\n");
}

} // namespace

void registerViewCommands()
{
    Cmd_AddCommand("vr_seat_view_test", viewTest_f);
}

void viewTestFrame()
{
    if (viewTest.step != Step::Off)
    {
        testFrame();
    }
}

} // namespace qvr::seat
