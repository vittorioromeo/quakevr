// vr_viewtrace.cpp -- vr_debug_views: the scene views of the next frames, each with what it is for.
//
// R_RenderView (and single-pass stereo's multiview pass) report each view here once its frustum is set up
// (VR_DebugViewTrace). With vr_debug_views <frames> armed, each view is printed as it is drawn -- its purpose (the flat
// window, a splitscreen seat's tile, an eye, the spectator camera, the desk seat, a view through a teleporter and the
// view it is for), its origin and angles, its size and scale -- a view the frame already drew from the same origin,
// angles and size is marked "SAME AS #n", and each frame ends with its count:
//   vr_debug_views: frame <n>: <k> views (<d> the same as an earlier one)
// then "vr_debug_views: done" after the last (a test's end line). (ROUND26 "seatviews".)

#include "vr_viewtrace.hpp"
#include "vr_lighting.hpp"
#include "vr_portals.hpp"
#include "vr_stereo.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/vec3.hpp>

#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "screen.h"
#include "vr_api_render.h"

namespace qvr::viewtrace
{
namespace
{

constexpr int maxViews = 32;

struct TracedView
{
    float origin[3];
    float angles[3];
    int   width, height;
    bool  multiview;
};

struct TraceState
{
    int        framesLeft = 0;  // frames still to trace (0: off)
    int        frame      = -1; // host_framecount of the frame being traced
    int        views      = 0;  // its views so far
    int        same       = 0;  // ... drawn already from the same origin, angles and size
    int        shadows    = 0;  // its shadow-map passes (lighting::shadowPasses; shadowonce: one a seat)
    int        passesSeen = 0;  // lighting::shadowPasses() at the last view traced
    TracedView seen[maxViews];
    // vr_debug_views_test: the frame's own views (not through a gate) expected, and what it found
    bool           testing  = false;
    int            expected = 0;
    int            own      = 0; // the frame's views not through a gate (the multiview pass not counted)
    int            gates    = 0; // its views through a gate
    int            pending  = 0; // views through a gate whose camera's own view has not come yet
    glm::vec3      pendingCamera[maxViews];
    testkit::Tally tally;
};
TraceState state; // seat-shared: a debug trace of the whole frame, every seat's views

void check(bool ok, const char* what)
{
    state.tally.check(ok, "vr_debug_views_test", va("frame %d: %s", state.frame, what));
}

void purpose(char* out, int size, int multiview)
{
    if (multiview)
    {
        q_snprintf(out, size, "multiview pass (both eyes)");
        return;
    }
    char base[64];
    if (stereo::isSpectator())
    {
        q_snprintf(base, sizeof(base), "spectator camera");
    }
    else if (stereo::isRenderingEye())
    {
        q_snprintf(base,
                   sizeof(base),
                   "eye %s%s",
                   stereo::eye() ? "R" : "L",
                   VR_StereoSinglePhase() == 2 ? " (own view after multiview)" : "");
    }
    else if (SCR_SeatsDrawn() > 1)
    {
        q_snprintf(base, sizeof(base), "seat %d tile", CL_SeatIndex() + 1);
    }
    else if (CL_SeatDesk() > 0 && CL_SeatIndex() == CL_SeatDesk())
    {
        q_snprintf(base, sizeof(base), "desk seat (window)");
    }
    else
    {
        q_snprintf(base, sizeof(base), "flat window");
    }
    const int depth = portals::viewDepth();
    if (depth > 0)
    {
        q_snprintf(out, size, "teleporter view (depth %d) for %s", depth, base);
    }
    else
    {
        q_snprintf(out, size, "%s", base);
    }
}

void endFrame()
{
    Con_Printf("vr_debug_views: frame %d: %d views (%d the same as an earlier one), %d shadow-map passes\n",
               state.frame,
               state.views,
               state.same,
               state.shadows);
    if (state.testing)
    {
        const int seats = za::max(1, SCR_SeatsDrawn());
        check(state.own == state.expected, va("%d own views drawn, %d expected", state.own, state.expected));
        check(state.same == 0, va("%d views drawn again", state.same));
        check(state.pending == 0, va("%d views through a gate for a camera never drawn", state.pending));
        check(state.shadows <= seats, va("%d shadow-map passes for %d seat(s)", state.shadows, seats));
        Con_Printf("vr_debug_views_test: frame %d: %d own views, %d through gates, %d shadow-map passes\n",
                   state.frame,
                   state.own,
                   state.gates,
                   state.shadows);
    }
    state.views = state.same = state.own = state.gates = state.pending = state.shadows = 0;
    if (--state.framesLeft <= 0)
    {
        state.framesLeft = 0;
        state.frame      = -1;
        Con_Printf("vr_debug_views: done\n");
        if (state.testing)
        {
            state.testing = false;
            state.tally.verdict("vr_debug_views_test");
        }
    }
}

void arm(int frames)
{
    if (state.framesLeft > 0 && state.views > 0)
    {
        endFrame();
    }
    state.framesLeft = frames;
    state.frame      = -1;
    state.views = state.same = state.own = state.gates = state.pending = state.shadows = 0;
    state.passesSeen                                                                   = lighting::shadowPasses();
    Con_Printf("vr_debug_views: the views of the next %d frame(s)\n", state.framesLeft);
}

void debugViews_f()
{
    state.testing = false;
    arm(Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 1000) : 1);
}

// vr_debug_views_test <own views>: the next 3 frames traced; each must draw that many views of its own (the eyes, seats,
// spectator camera: not the multiview pass, nor views through gates), none twice, every view through a gate for a camera
// drawn after it, and portals::cameraOrigin() within a gate's view that camera's (the frame's once-a-frame work round it).
void debugViewsTest_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_debug_views_test <own views a frame>\n");
        return;
    }
    // (A trace still running ends its frame as it was, then this test's: not checked against this test, gemrev2.)
    const int expected = Q_atoi(Cmd_Argv(1));
    arm(3);
    state.testing  = true;
    state.expected = expected;
    state.tally.reset();
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_debug_views", debugViews_f);
    Cmd_AddCommand("vr_debug_views_test", debugViewsTest_f);
}

} // namespace qvr::viewtrace

using namespace qvr;

extern "C" void VR_DebugViewTrace(int multiview)
{
    viewtrace::TraceState& s = viewtrace::state;
    if (s.framesLeft <= 0)
    {
        return;
    }
    if (s.frame != host_framecount)
    {
        if (s.frame >= 0)
        {
            viewtrace::endFrame();
            if (s.framesLeft <= 0)
            {
                return;
            }
        }
        s.frame = host_framecount;
    }
    char what[128];
    viewtrace::purpose(what, sizeof(what), multiview);
    // The frame's own views and views through gates; a gate's view comes before its camera's own
    // (VR_RenderPortalForView), whose origin is the once-a-frame work's there (portals::cameraOrigin)
    const glm::vec3 org{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (!multiview && portals::viewing())
    {
        s.gates++;
        if (s.pending < viewtrace::maxViews)
        {
            s.pendingCamera[s.pending++] = portals::cameraOrigin();
        }
    }
    else if (!multiview)
    {
        s.own++;
        if (s.testing)
        {
            for (int i = 0; i < s.pending; ++i)
            {
                viewtrace::check(s.pendingCamera[i] == org, "a gate's view's camera origin is not its camera's");
            }
        }
        s.pending = 0;
    }
    int sameAs = -1;
    for (int i = 0; i < s.views && i < viewtrace::maxViews && sameAs < 0; ++i)
    {
        const viewtrace::TracedView& v = s.seen[i];
        // (single-pass stereo: the left eye's own view goes on from the multiview pass's, as designed)
        bool eq = !v.multiview && v.width == r_refdef.vrect.width && v.height == r_refdef.vrect.height;
        for (int k = 0; k < 3; ++k)
        {
            eq = eq && v.origin[k] == r_refdef.vieworg[k] && v.angles[k] == r_refdef.viewangles[k];
        }
        sameAs = eq ? i : -1;
    }
    if (s.views < viewtrace::maxViews)
    {
        viewtrace::TracedView& v = s.seen[s.views];
        for (int k = 0; k < 3; ++k)
        {
            v.origin[k] = r_refdef.vieworg[k];
            v.angles[k] = r_refdef.viewangles[k];
        }
        v.width     = r_refdef.vrect.width;
        v.height    = r_refdef.vrect.height;
        v.multiview = multiview != 0;
    }
    s.same += sameAs >= 0 ? 1 : 0;
    // (R_SetupView's shadow-map pass came before this report)
    const int  passes = lighting::shadowPasses();
    const bool built  = passes != s.passesSeen;
    s.shadows += passes - s.passesSeen;
    s.passesSeen = passes;
    Con_Printf("vr_debug_views: #%d %s: org %.1f %.1f %.1f ang %.1f %.1f %.1f, %dx%d scale %g%s%s\n",
               s.views,
               what,
               r_refdef.vieworg[0],
               r_refdef.vieworg[1],
               r_refdef.vieworg[2],
               r_refdef.viewangles[0],
               r_refdef.viewangles[1],
               r_refdef.viewangles[2],
               r_refdef.vrect.width,
               r_refdef.vrect.height,
               static_cast<double>(r_refdef.scale),
               sameAs >= 0 ? va(", SAME AS #%d", sameAs) : "",
               built ? ", shadow maps drawn" : "");
    ++s.views;
}
