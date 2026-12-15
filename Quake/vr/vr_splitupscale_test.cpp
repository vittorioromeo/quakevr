// vr_splitupscale_test.cpp -- splitdlss: DLSS and the upscalers in splitscreen's tiles (docs/vr-port/TEMPORAL.md 9a.9).
//
// vr_split_upscale_test <seats 2-4> <dlss|fsr> [frames] (in a local coop game, -flatscreenmode, or right before its map
// command; the script sets Upscaling first: DLSS, or FSR with a Render Scale under 1 and flat TAA): seats 2..n join by
// mock pads, each turned its own way (90 degrees apart: a history shared between tiles would restart every frame); once
// every seat has drawn a few frames, `frames` more of each, then for each seat: its tile's view went through its own
// TAA history or DLSS feature every frame (temporal::flatViewStats, dlss::viewStats), never restarted (no history
// bleeding in from another tile), at its tile's sizes: DLSS's output the tile's view and its render size the mode's; FSR
// resampling the tile's render size into the tile's view (upscale::flatResolveStats) and the TAA's history that render
// size. Verdict "split_upscale_test: N passed, M failed". Misc/quakevr/split_upscale_test.sh runs 2 and 4 seats each way.

#include "q_types.h"
#include "vid_rect.h"
#include "client_seat.h"
#include "vr_seat.hpp"
#include "vr_dlss.hpp"
#include "vr_temporal.hpp"
#include "vr_upscale.hpp"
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

#include "Zancle/Math/Abs.hpp"

#include <stdlib.h>
#include <string.h>

namespace qvr::splitupscale
{

namespace
{

enum class Step
{
    Off,
    WaitGame,
    WaitJoined,
    Settle,
    Run,
    Shot
};

constexpr int settleFrames = 20;   // each seat's first frames (DLSS's features made, the histories begun) not judged
constexpr int stepFrames   = 1200; // a step's give-up (host frames)

struct SplitupscaleTestTest
{
    Step                      step                    = Step::Off;
    int                       seats                   = 2;
    bool                      dlss                    = true;
    int                       frames                  = 60;
    int                       stepFrame               = 0;
    long                      drawnAt[seat::maxSeats] = {};
    temporal::FlatViewStats   taaAt[seat::maxSeats];
    dlss::ViewStats           dlssAt[seat::maxSeats];
    upscale::FlatResolveStats upAt[seat::maxSeats];
    testkit::Tally            tally;
};
SplitupscaleTestTest test; // seat-shared: the one test's (it drives every seat)

[[nodiscard]] bool signedOn(const int s)
{
    const clientseat_t* n = CL_SeatNetIfMade(s);
    return n && n->cstatic.state == ca_connected && n->cstatic.signon == SIGNONS;
}

void go(const Step s)
{
    test.step      = s;
    test.stepFrame = 0;
    for (int i = 0; i < seat::maxSeats; i++)
    {
        test.drawnAt[i] = V_SeatViewOf(i)->drawnframes;
        test.taaAt[i]   = temporal::flatViewStats(i);
        test.dlssAt[i]  = dlss::viewStats(i);
        test.upAt[i]    = upscale::flatResolveStats(i);
    }
}

[[nodiscard]] bool eachDrew(const int n)
{
    for (int s = 0; s < test.seats; s++)
    {
        if (V_SeatViewOf(s)->drawnframes - test.drawnAt[s] < n)
        {
            return false;
        }
    }
    return true;
}

void check(const bool ok, const char* what)
{
    test.tally.check(ok, "split_upscale_test", what);
}

void finish()
{
    for (int s = seat::maxSeats - 1; s >= 1; s--)
    {
        if (seat::plays(s))
        {
            Cbuf_AddText(va("seat_leave %d\n", s + 1));
        }
        IN_MockPad(s - 1, false);
    }
    test.step = Step::Off;
    test.tally.verdict("split_upscale_test");
}

[[nodiscard]] bool near(const int a, const float b, const int tolerance)
{
    return za::abs(a - static_cast<int>(b + 0.5f)) <= tolerance;
}

void judge()
{
    check(SCR_SeatsDrawn() == test.seats, va("%d tiles drawn (%d)", test.seats, SCR_SeatsDrawn()));
    const float    window = static_cast<float>(vid.width) * static_cast<float>(vid.height);
    const unsigned want   = static_cast<unsigned>(test.frames);
    for (int s = 0; s < test.seats; s++)
    {
        const vrect_t&                v        = V_SeatViewOf(s)->viewrect;
        const temporal::FlatViewStats t        = temporal::flatViewStats(s);
        const unsigned                resolves = t.resolves - test.taaAt[s].resolves;
        const unsigned                resets   = t.resets - test.taaAt[s].resets;
        Con_Printf("split_upscale_test: seat %d: view %dx%d (window %dx%d), %u resolves, %u restarts, history %dx%d\n",
                   s + 1,
                   v.width,
                   v.height,
                   vid.width,
                   vid.height,
                   resolves,
                   resets,
                   t.width,
                   t.height);
        check(static_cast<float>(v.width) * static_cast<float>(v.height) < 0.75f * window,
              va("seat %d: its view is a tile (%dx%d), not the window", s + 1, v.width, v.height));
        const bool taa = test.dlss ||
                         vr_flat_taa.value != 0.f; // (splitshadow: FSR without TAA, the scene upscaled directly)
        if (taa)
        {
            check(resolves >= want, va("seat %d: %u of %u frames through its own history", s + 1, resolves, want));
            check(resets == 0, va("seat %d: its history restarted %u times (another tile's in it?)", s + 1, resets));
        }
        if (test.dlss)
        {
            const dlss::ViewStats d     = dlss::viewStats(s);
            const unsigned        evals = d.evals - test.dlssAt[s].evals;
            const float           scale = dlss::scale();
            Con_Printf("split_upscale_test: seat %d: DLSS %u evaluations, %dx%d -> %dx%d (scale %.3f)\n",
                       s + 1,
                       evals,
                       d.renderWidth,
                       d.renderHeight,
                       d.outWidth,
                       d.outHeight,
                       static_cast<double>(scale));
            check(evals >= want, va("seat %d: %u of %u frames through its DLSS feature", s + 1, evals, want));
            check(d.outWidth == v.width && d.outHeight == v.height,
                  va("seat %d: DLSS's output %dx%d is not its tile's view %dx%d", s + 1, d.outWidth, d.outHeight, v.width, v.height));
            check(near(d.renderWidth, static_cast<float>(v.width) * scale, 2) &&
                      near(d.renderHeight, static_cast<float>(v.height) * scale, 2),
                  va("seat %d: DLSS's render size %dx%d is not the mode's of its tile", s + 1, d.renderWidth, d.renderHeight));
            check(t.width == d.renderWidth && t.height == d.renderHeight,
                  va("seat %d: its inputs %dx%d are not DLSS's render size", s + 1, t.width, t.height));
        }
        else
        {
            const upscale::FlatResolveStats u     = upscale::flatResolveStats(s);
            const unsigned                  count = u.count - test.upAt[s].count;
            const float                     scale = upscale::flatViewScale();
            Con_Printf("split_upscale_test: seat %d: upscaler %d, %u resamples, %dx%d -> %dx%d (scale %.3f)\n",
                       s + 1,
                       u.mode,
                       count,
                       u.srcWidth,
                       u.srcHeight,
                       u.dstWidth,
                       u.dstHeight,
                       static_cast<double>(scale));
            check(count >= want, va("seat %d: %u of %u frames upscaled", s + 1, count, want));
            check(u.mode == 1, va("seat %d: upscaled by mode %d, not FSR", s + 1, u.mode));
            check(u.dstWidth == v.width && u.dstHeight == v.height,
                  va("seat %d: upscaled into %dx%d, not its tile's view %dx%d", s + 1, u.dstWidth, u.dstHeight, v.width, v.height));
            check(near(u.srcWidth, static_cast<float>(v.width) * scale, 2) &&
                      near(u.srcHeight, static_cast<float>(v.height) * scale, 2),
                  va("seat %d: upscaled from %dx%d, not its tile's render size", s + 1, u.srcWidth, u.srcHeight));
            if (taa)
            {
                check(t.width == u.srcWidth && t.height == u.srcHeight,
                      va("seat %d: its TAA history %dx%d is not its tile's render size", s + 1, t.width, t.height));
            }
            // splitshadow (P-B): with nothing warping the view (no TAA here) the upscaler reads the scene's own image;
            // under flat TAA its resolved target, copied by the warp pass
            const unsigned direct = u.direct - test.upAt[s].direct;
            check(taa ? direct == 0 : direct == count,
                  va("seat %d: %u of %u upscales from the scene directly (want %s)", s + 1, direct, count, taa ? "none" : "all"));
            // audit_pc: the tile's upscaled view in a target of its own, not made again every frame (one shared by
            // the tiles was, twice a frame, with tiles of two sizes: scr_splitlayout 3)
            const unsigned made = u.targetsMade - test.upAt[s].targetsMade;
            Con_Printf("split_upscale_test: seat %d: upscaled view's target made %u times in %u frames\n", s + 1, made, count);
            check(made == 0, va("seat %d: its upscaled view's target made %u times in %u frames", s + 1, made, count));
        }
    }
}

void testFrame_()
{
    if (test.step == Step::Off)
    {
        return;
    }
    if (++test.stepFrame > stepFrames)
    {
        check(false, va("timed out (step %d)", static_cast<int>(test.step)));
        finish();
        return;
    }
    switch (test.step)
    {
        case Step::Off:
            return;
        case Step::WaitGame:
            if (!qvr::svstatus::local().supports(test.seats) || !signedOn(0) || cls.demoplayback)
            {
                return;
            }
            for (int s = 1; s < test.seats; s++)
            {
                IN_MockPad(s - 1, true);
                Cbuf_AddText(va("seat_join %d\n", s - 1));
            }
            go(Step::WaitJoined);
            return;
        case Step::WaitJoined:
            for (int s = 1; s < test.seats; s++)
            {
                if (!signedOn(s))
                {
                    return;
                }
            }
            if (SCR_SeatsDrawn() != test.seats)
            {
                return;
            }
            for (int s = 0; s < test.seats; s++) // (each its own way: a shared history would restart at every tile)
            {
                const seat::Scope in(seat::at(s));
                cl.viewangles[YAW]   = 90.f * static_cast<float>(s) + 30.f;
                cl.viewangles[PITCH] = 0.f;
            }
            go(Step::Settle);
            return;
        case Step::Settle:
            if (eachDrew(settleFrames))
            {
                if (test.dlss && !dlss::active())
                {
                    const char* why = dlss::unavailableReason();
                    check(false, va("DLSS not active in splitscreen (%s)", why ? why : "no reason"));
                    finish();
                    return;
                }
                go(Step::Run);
            }
            return;
        case Step::Run:
            if (eachDrew(test.frames))
            {
                judge();
                Cbuf_AddText("screenshot\n"); // (the tiles as upscaled, for his review: the script's -Out)
                go(Step::Shot);
            }
            return;
        case Step::Shot:
            if (test.stepFrame >= 2) // (the command buffer's next run takes it: then the verdict, which ends the run)
            {
                finish();
            }
            return;
    }
}

void splitupscaleTestTest_f()
{
    test        = SplitupscaleTestTest{};
    test.seats  = Cmd_Argc() > 1 ? atoi(Cmd_Argv(1)) : 2;
    test.seats  = test.seats < 2 ? 2 : test.seats > seat::maxSeats ? seat::maxSeats : test.seats;
    test.dlss   = Cmd_Argc() <= 2 || strcmp(Cmd_Argv(2), "fsr") != 0;
    test.frames = Cmd_Argc() > 3 ? q_max(8, atoi(Cmd_Argv(3))) : 60;
    Con_Printf("split_upscale_test: %d seats, %s, %d frames (vr_flat_upscale %g, vr_flat_render_scale %g, vr_flat_taa %g)\n",
               test.seats,
               test.dlss ? "DLSS" : "FSR",
               test.frames,
               static_cast<double>(vr_flat_upscale.value),
               static_cast<double>(vr_flat_render_scale.value),
               static_cast<double>(vr_flat_taa.value));
    go(Step::WaitGame);
}

} // namespace

void testFrame()
{
    testFrame_();
}

void registerCommands()
{
    Cmd_AddCommand("vr_split_upscale_test", splitupscaleTestTest_f);
}

} // namespace qvr::splitupscale
