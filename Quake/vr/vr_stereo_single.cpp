// vr_stereo_single.cpp -- see vr_stereo_single.hpp and docs/vr-port/STEREO.md.
//
// The frame is vr_stereo.cpp's (renderEyes): both eyes are set up, then become one r_view_t of two eyes, whose passes
// have two views (qvk_pass::views): a frustum that holds both, what either eye's leaf sees, light clusters for each.
// Not this frame: an eye a pass, for the reason that vr_stereo_single_info gives. A tiler gains most by it.

#include "vr_stereo_single.hpp"
#include "vr_stereo.hpp"
#include "q_types.h"

#include "cvars/vr_cvars_misc_m.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "mathlib.h"
#include "vr_testkit.hpp"
#include "vr_api_render.h"

#include "Zancle/Base/Memcpy.hpp"

namespace qvr::stereosingle
{
namespace
{

struct State
{
    bool            single  = false;   // this frame's eyes are one view
    const char*     reason  = "";      // why the last one's weren't
    int             frames  = 0;       // since vr_stereo_single_info's last line
    int             singles = 0;       // ... of them in one view
    const r_view_t* view    = nullptr; // the view of both eyes that is set up and drawn now
};
State stereoSingleState;

[[nodiscard]] bool supported()
{
    return qvk_device()->multiview;
}

void info_f()
{
    const State& s = stereoSingleState;
    Con_Printf("vr_stereo_single %g: multiview %s; %d of %d frames single-pass since the last time%s\n",
               static_cast<double>(vr_multiview.value),
               supported() ? "available" : "not available",
               s.singles,
               s.frames,
               s.singles < s.frames ? va(" (else: %s)", s.reason) : "");
    stereoSingleState.frames = stereoSingleState.singles = 0;
}

// vr_multiview_check: the programs need no other form for both eyes (each is built with gl_ViewIndex, 0 in a pass of
// one view), so what is left to ask is the device.
void multiviewCheck_f()
{
    if (!supported())
    {
        Con_Printf("vr_multiview_check: SKIP the device has no multiview\n");
        testkit::verdict("vr_multiview_check", 0, 0);
        return;
    }
    Con_Printf("vr_multiview_check: the device draws both eyes in one pass, with the programs that draw one\n");
    testkit::verdict("vr_multiview_check", 1, 0);
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_stereo_single_info", info_f);
    Cmd_AddCommand("vr_multiview_check", multiviewCheck_f);
}

bool wanted()
{
    stereoSingleState.frames++;
    stereoSingleState.single = vr_multiview.value != 0.f && supported();
    if (!stereoSingleState.single)
    {
        stereoSingleState.reason = vr_multiview.value == 0.f ? "off" : "no multiview";
    }
    return stereoSingleState.single;
}

void twoPass(const char* why)
{
    stereoSingleState.single = false;
    stereoSingleState.reason = why;
}

void drawn(const r_view_t* v)
{
    stereoSingleState.view = v;
}

void endFrame()
{
    stereoSingleState.view = nullptr;
    if (stereoSingleState.single)
    {
        stereoSingleState.singles++;
    }
    if ((vr_stereo_single_ran.value != 0.f) != stereoSingleState.single)
    {
        Cvar_SetROM(vr_stereo_single_ran.name, stereoSingleState.single ? "1" : "0"); // (read-only to the console)
    }
    stereoSingleState.single = false;
}

} // namespace qvr::stereosingle

using namespace qvr;

extern "C" int VR_StereoSinglePhase()
{
    return stereosingle::stereoSingleState.view ? 1 : 0;
}

extern "C" void VR_StereoSingleEyeOrigin(int eye, float out[3])
{
    if (!out)
    {
        return;
    }
    const auto* view = stereosingle::stereoSingleState.view;
    if (!view)
    {
        out[0] = out[1] = out[2] = 0.f;
        return;
    }
    ZA_MEMCPY(out, view->origin[eye & 1], 3 * sizeof(float));
}

extern "C" void VR_StereoSingleEyeMatrices(int eye, float proj[16], float view[16])
{
    stereo::eyeMatrices(eye & 1, proj, view);
}
