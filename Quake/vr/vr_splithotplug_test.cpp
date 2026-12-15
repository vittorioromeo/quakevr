// vr_splithotplug_test.cpp -- splitfix (his flat-screen session of 2026-12-04: a second USB controller plugged in during
// a splitscreen game froze the window's picture, the sound and the menus going on). vr_split_hotplug_test: in a local
// coop game of 4 slots (-flatscreenmode; his settings: DLSS, frame generation, Reflex, the grid), SDL virtual
// controllers plugged in through SDL's own hotplug path (SDL_JoystickAttachVirtualEx: the device-added events the
// game reads as a real controller's), each joining as the next seat (the first by seat_join, as his join screen did;
// the others by their A, the drop-in): the frames keep coming, the window's Direct3D 12 present and DLSS never fail
// (a seat's tile resized under DLSS removed the device: vr_dlss.cpp's ensureTargets). Then: the grid's empty fourth tile
// with three seats drawn (black, the join hint); one unplugged (the frames go on); a controller whose device-added event
// was lost found by the rescan (IN_RescanPads: his second controller, dead until plugged in again); the bridge failed
// on purpose: it lets the window go (d3dbridge::letGo) and the frames go on. Ends with "split_hotplug_test: N passed,
// M failed". Misc/quakevr/split_hotplug_test.sh runs it.

#include "q_types.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"
#include "vr_dlss.hpp"
#include "vr_d3dbridge.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "vr_svstatus.hpp"
#include "console.h"
#include "screen.h"
#include "render.h"
#include "client.h"
#include "input.h"
#include "glquake.h"
#include "host.h"

#include "SDL.h"

extern "C" int scr_gaptiles; // gl_screen_drawsbar.c: the grid's empty tile drawn (frames)

namespace qvr::seat
{

namespace
{

constexpr int kPads       = 3;    // the virtual controllers plugged in (seats 2-4)
constexpr int kStepFrames = 2880; // a step's give-up (40 s of game time): a FAIL "timed out"
constexpr int kRunFrames  = 60;   // the frames every seat draws after a change, the present and DLSS watched

enum class Step
{
    Off,
    WaitGame,
    Plug,
    WaitPad,
    WaitSeat,
    Run,
    Shot,
    Unplug,
    AfterUnplug,
    Lost,
    WaitRescan,
    Fail,
    AfterFail,
    Fill,
    AfterFill,
    AfterUnfill,
};

// seat-shared: vr_split_hotplug_test's own state machine
struct HotplugTest
{
    testkit::Tally tally;
    Step           step      = Step::Off;
    int            stepFrame = 0;
    bool           dlss      = false; // DLSS asked for (vr_flat_upscale 4): its views watched
    bool           bridge    = false; // the window presented through the D3D12 bridge as the test began
    int            plugged   = 0;     // virtual controllers plugged in so far
    SDL_JoystickID ids[kPads + 1]{};  // theirs (the last: the rescan's)
    SDL_Joystick*  handles[kPads + 1]{};
    bool           hadPad[4]{};    // the pads open before the last plug
    int            pad       = -1; // the pad the last one opened as
    int            drawnAt   = 0;  // seat 1's drawn frames at the step's start
    int            gapAt     = 0;
    int            rescansAt = 0;
} hotplug;

void check(const bool ok, const char* what)
{
    if (hotplug.tally.check(ok, "split_hotplug_test", what))
    {
        Con_Printf("split_hotplug_test: PASS %s\n", what);
    }
}

void go(const Step s)
{
    hotplug.step      = s;
    hotplug.stepFrame = 0;
    hotplug.drawnAt   = V_SeatViewOf(0)->drawnframes;
}

[[nodiscard]] int drawn()
{
    return V_SeatViewOf(0)->drawnframes - hotplug.drawnAt;
}

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

// A virtual game controller plugged in (SDL's hotplug: its device-added events queued as a real one's)
[[nodiscard]] bool plug(const int i)
{
    for (int k = 0; k < 4; k++)
    {
        hotplug.hadPad[k] = IN_PadName(k) != nullptr;
    }
    SDL_VirtualJoystickDesc desc{};
    desc.version    = SDL_VIRTUAL_JOYSTICK_DESC_VERSION;
    desc.type       = SDL_JOYSTICK_TYPE_GAMECONTROLLER;
    desc.naxes      = SDL_CONTROLLER_AXIS_MAX;
    desc.nbuttons   = SDL_CONTROLLER_BUTTON_MAX;
    desc.name       = "split_hotplug_test pad";
    const int index = SDL_JoystickAttachVirtualEx(&desc);
    if (index < 0)
    {
        Con_Printf("split_hotplug_test: SDL_JoystickAttachVirtualEx: %s\n", SDL_GetError());
        return false;
    }
    hotplug.ids[i]     = SDL_JoystickGetDeviceInstanceID(index);
    hotplug.handles[i] = SDL_JoystickOpen(index); // (its buttons set through it)
    hotplug.plugged    = q_max(hotplug.plugged, i + 1);
    return hotplug.handles[i] != nullptr;
}

void unplug(const int i)
{
    if (!hotplug.handles[i])
    {
        return;
    }
    const int index = [&]
    {
        for (int d = 0; d < SDL_NumJoysticks(); d++)
        {
            if (SDL_JoystickGetDeviceInstanceID(d) == hotplug.ids[i])
            {
                return d;
            }
        }
        return -1;
    }();
    SDL_JoystickClose(hotplug.handles[i]);
    hotplug.handles[i] = nullptr;
    if (index >= 0)
    {
        SDL_JoystickDetachVirtual(index);
    }
}

// The pad the last plug opened as (-1: none yet)
[[nodiscard]] int newPad()
{
    for (int k = 0; k < 4; k++)
    {
        if (!hotplug.hadPad[k] && IN_PadName(k))
        {
            return k;
        }
    }
    return -1;
}

void finish()
{
    for (int i = 0; i <= kPads; i++)
    {
        unplug(i);
    }
    for (int s = maxSeats - 1; s > 0; s--)
    {
        leaveSeat(s);
    }
    hotplug.step = Step::Off;
    hotplug.tally.verdict("split_hotplug_test");
}

// After a change: every seat's frames drawn, the present and DLSS still working
void judgeRun(const char* when)
{
    check(drawn() >= kRunFrames, va("%s: the frames keep coming (%d drawn)", when, drawn()));
    if (hotplug.bridge)
    {
        const char* why = d3dbridge::failure();
        check(d3dbridge::running(), va("%s: the window's Direct3D 12 present runs (%s)", when, why ? why : "no failure"));
    }
    if (hotplug.dlss)
    {
        const char* why = dlss::unavailableReason();
        check(!why,
              va("%s: DLSS still works (%s; %u resizes waited for)", when, why ? why : "no failure", dlss::resizeIdles()));
        bool each = true;
        for (int s = 0; s < inPlay(); s++)
        {
            each = each && dlss::viewStats(s).evals > 0;
        }
        check(each, va("%s: each seat's view through DLSS", when));
    }
}

void stepFrame()
{
    switch (hotplug.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!qvr::svstatus::local().active || !signedOn(0) || drawn() < 30)
            {
                return;
            }
            if (hotplug.dlss && dlss::viewStats(0).evals == 0)
            {
                return; // (NGX starts a few seconds after the game: then each frame's view through DLSS)
            }
            hotplug.bridge = d3dbridge::running();
            Con_Printf("split_hotplug_test: the game runs (DLSS %s, the D3D12 present %s, frame generation %g, layout %d)\n",
                       hotplug.dlss ? "on" : "off",
                       hotplug.bridge ? "on" : "off",
                       static_cast<double>(vr_flat_dlss_fg.value),
                       SCR_SplitLayout());
            go(Step::Plug);
            return;
        case Step::Plug:
            check(plug(hotplug.plugged), va("virtual controller %d plugged in", hotplug.plugged + 1));
            go(Step::WaitPad);
            return;
        case Step::WaitPad:
            hotplug.pad = newPad();
            if (hotplug.pad < 0)
            {
                return;
            }
            check(true, va("controller %d opened as pad %d (the device-added event)", hotplug.plugged, hotplug.pad + 1));
            if (IN_PadSeat(hotplug.pad) == 0) // (the first: pad 0, seat 1's spare: joined as his join screen did)
            {
                Cbuf_AddText(va("seat_join %d\n", hotplug.pad));
            }
            else
            {
                SDL_JoystickSetVirtualButton(hotplug.handles[hotplug.plugged - 1], SDL_CONTROLLER_BUTTON_A, 1);
            }
            go(Step::WaitSeat);
            return;
        case Step::WaitSeat:
        {
            if (hotplug.stepFrame == 4)
            {
                SDL_JoystickSetVirtualButton(hotplug.handles[hotplug.plugged - 1], SDL_CONTROLLER_BUTTON_A, 0);
            }
            const int s = seatOfPad(hotplug.pad);
            if (s < 1 || !signedOn(s) || SCR_SeatsDrawn() != inPlay())
            {
                return;
            }
            check(true, va("pad %d plays as seat %d (%d in play)", hotplug.pad + 1, s + 1, inPlay()));
            hotplug.gapAt = scr_gaptiles;
            go(Step::Run);
            return;
        }
        case Step::Run:
            if (drawn() < kRunFrames)
            {
                return;
            }
            judgeRun(va("%d seats", inPlay()));
            if (inPlay() == 3 && SCR_SplitLayout() == 4)
            {
                check(scr_gaptiles - hotplug.gapAt >= kRunFrames,
                      va("3 seats in the grid: the empty fourth tile drawn (%d frames)", scr_gaptiles - hotplug.gapAt));
            }
            if (inPlay() >= 3)
            {
                Cbuf_AddText("screenshot\n"); // (3 and 4 players, for review/splitfix: the script's -Out)
            }
            go(Step::Shot);
            return;
        case Step::Shot:
            if (hotplug.stepFrame < 2) // (the command buffer's next run takes the picture)
            {
                return;
            }
            go(hotplug.plugged < kPads ? Step::Plug : Step::Unplug);
            return;
        case Step::Unplug:
            unplug(kPads - 1);
            go(Step::AfterUnplug);
            return;
        case Step::AfterUnplug:
            if (drawn() < kRunFrames)
            {
                return;
            }
            check(IN_PadName(hotplug.pad) == nullptr, va("the last controller unplugged: pad %d closed", hotplug.pad + 1));
            judgeRun(va("unplugged (%d seats in play)", inPlay()));
            go(Step::Lost);
            return;
        case Step::Lost:
        {
            // a controller SDL has whose device-added events the game never read: the rescan finds it
            hotplug.rescansAt  = IN_PadRescans();
            const bool plugged = plug(kPads);
            SDL_FlushEvents(SDL_JOYDEVICEADDED, SDL_CONTROLLERDEVICEREMAPPED);
            check(plugged, "a controller plugged in, its device-added events dropped");
            IN_RescanPadsNow();
            go(Step::WaitRescan);
            return;
        }
        case Step::WaitRescan:
            if (newPad() < 0 || IN_PadRescans() == hotplug.rescansAt)
            {
                return;
            }
            check(true, va("the rescan opened it as pad %d", newPad() + 1));
            go(Step::Fail);
            return;
        case Step::Fail:
            if (!hotplug.bridge)
            {
                Con_Printf("split_hotplug_test: SKIP the failed present (the window wasn't presented through D3D12)\n");
                go(Step::Fill);
                return;
            }
            d3dbridge::failForTest();
            go(Step::AfterFail);
            return;
        case Step::AfterFail:
            if (drawn() < kRunFrames)
            {
                return;
            }
            check(d3dbridge::letGone() && !d3dbridge::running(),
                  "the D3D12 present failed: it let the window go (GL presents it again)");
            check(d3dbridge::windowReplaced(), "GL presents into a new window (the old one held a flip swapchain)");
            check(drawn() >= kRunFrames, va("after the failure the frames keep coming (%d drawn)", drawn()));
            go(Step::Fill);
            return;
        case Step::Fill: // seat_fill: pretend controllers in place of the real ones (his "without all four controllers")
            if (hotplug.stepFrame == 1)
            {
                for (int i = 0; i <= kPads; i++)
                {
                    unplug(i);
                }
                for (int s = maxSeats - 1; s > 0; s--)
                {
                    leaveSeat(s);
                }
                return;
            }
            for (int k = 0; k < 4; k++)
            {
                if (IN_PadName(k)) // (closed as their device-removed events are read)
                {
                    return;
                }
            }
            Cbuf_AddText("seat_fill 4\n");
            go(Step::AfterFill);
            return;
        case Step::AfterFill:
        {
            bool all = inPlay() == 4 && SCR_SeatsDrawn() == 4;
            for (int s = 0; s < 4 && all; s++)
            {
                all = signedOn(s) && V_SeatViewOf(s)->drawnframes > 0;
            }
            if (!all || drawn() < kRunFrames)
            {
                return;
            }
            check(true, "seat_fill 4: four players, four tiles drawn (pretend controllers)");
            Cbuf_AddText("screenshot\nseat_fill 1\n"); // (the pretend four, for review/splitfix)
            go(Step::AfterUnfill);
            return;
        }
        case Step::AfterUnfill:
            if (inPlay() != 1 || drawn() < 8)
            {
                return;
            }
            check(IN_PadName(0) == nullptr && IN_PadName(3) == nullptr,
                  "seat_fill 1: the pretend ones gone, their pads off");
            finish();
            return;
    }
}

// vr_split_hotplug_test: in a local coop or deathmatch game of 4 slots, flatscreen (the script's map starts it).
void hotplugTest_f()
{
    if (hotplug.step != Step::Off)
    {
        finish(); // (one running: ended first)
    }
    hotplug      = HotplugTest{};
    hotplug.dlss = static_cast<int>(vr_flat_upscale.value) == 4;
    Con_Printf("split_hotplug_test: started (DLSS %s)\n", hotplug.dlss ? "asked for" : "off");
    go(Step::WaitGame);
}

} // namespace

void registerHotplugCommands()
{
    Cmd_AddCommand("vr_split_hotplug_test", hotplugTest_f);
}

void hotplugTestFrame()
{
    if (hotplug.step == Step::Off)
    {
        return;
    }
    if (++hotplug.stepFrame > kStepFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(hotplug.step)));
        finish();
        return;
    }
    stepFrame();
}

} // namespace qvr::seat
