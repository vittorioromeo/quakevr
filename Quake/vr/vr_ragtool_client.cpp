#include "vr_studio_world.hpp"
#include "vr_ragtool_session.hpp"
#include "vr_seat_observations.hpp"
#include "vr_ragtool.hpp"
#include "vr_avatar.hpp"
#include "vr_deathstudio.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_defs.h"
#include "sys.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "keys.h"
#include "glquake.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"

#include "vr_dirparryviz.hpp"
#include "vr_disarmviz.hpp"
#include "vr_flatkick.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_enemy.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "vr_tunables_api.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_meleeshow.hpp"
#include "vr_menu.hpp"
#include "vr_geom.hpp"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_client.h"

#include <stdio.h>

using namespace qvr;

namespace
{
namespace physics = qvr::ragtool::physics;

using geom::vec;
// The frames VR_RagtoolOverlay drew the debug lines over the flat view, and of them those with an armed humanoid's swing
// (Show Melee Arcs: meleeshow::foeDrawnFrames went on since the last): vr_flat_debug_lines_probe, flatdebuglines_test.sh.
struct FlatLines
{
    int frames{0};
    int swingFrames{0};
    int foeSeen{0};
};
FlatLines flatLines; // seat-shared: a test's probe (vr_flat_debug_lines_probe)

void flatLinesProbe_f()
{
    Con_Printf("flatdebuglines: frames %d swing %d\n", flatLines.frames, flatLines.swingFrames);
}


} // namespace
namespace qvr::ragtool
{
bool flagGiven()
{
    return COM_CheckParm("-ragtool") != 0;
}
void clientFrame()
{
    if (const auto* w = workbench(); w && w->panel->pendingLaunch)
        w->launch();
}
static void cycleBehaviour()
{
    const int row  = za::clamp(static_cast<int>(vr_ragtool_behaviour.value), 0, behaviourCount() - 1);
    const int next = (row + 1) % behaviourCount();
    Cvar_SetValueQuick(&vr_ragtool_behaviour, static_cast<float>(next));
    Con_Printf("ragtool: behaviour %s\n", behaviourLabel(next));
}
static void cycleModel()
{
    const int count = za::max(modelCount(), 1);
    const int row   = za::clamp(static_cast<int>(vr_ragtool_model.value), 0, count - 1);
    Cvar_SetValueQuick(&vr_ragtool_model, static_cast<float>((row + 1) % count));
    Cbuf_AddText("vr_ragtool_spawn\n");
}

void registerOverlay()
{
    Cmd_AddCommand("vr_ragtool",
                   []
    {
        if (const auto* w = workbench(); w && qvr::studio::canOpen("ragtool"))
            w->start();
    });
    Cmd_AddCommand("vr_flat_debug_lines_probe", flatLinesProbe_f); // the debug lines' frames over the flat view (tests)
}
void draw()
{
    if (owns(CL_SeatIndex()))
        workbench()->showSubject(CL_SeatIndex(), vrActive() ? 1.f : za::clamp(vr_ragtool_cam_dist.value / 40.f, 1.f, 12.f));
}
} // namespace qvr::ragtool
// ---- The engine's hooks (vr_api.h) ----

// V_CalcRefdef: the tool's camera over the player's view (nonzero: it was set).
extern "C" int VR_RagtoolView(float* origin, float* angles)
{

    glm::vec3   focus{};
    const auto* w = ragtool::workbench();
    if (!w || !w->cameraFocus(CL_SeatIndex(), focus))
        return 0;
    const glm::vec3 a{cl.viewangles[0], cl.viewangles[1], 0.f};
    vec3_t          fwd, right, up, av{a.x, a.y, a.z};
    AngleVectors(av, fwd, right, up);
    const float dist  = za::clamp(vr_ragtool_cam_dist.value, 16.f, 2000.f);
    const float shift = za::clamp(vr_ragtool_cam_shift.value, -1.f, 1.f) * dist;
    for (int i = 0; i < 3; i++)
    {
        origin[i] = focus[i] - fwd[i] * dist - right[i] * shift;
        angles[i] = a[i];
    }
    qvr::avatar::noteToolCamera(); // (his body seen from outside: with its head)
    return 1;
}

// V_RenderView: the queued debug lines (the subject's overlay, and any other debug draw's) over the flat view, x-ray,
// as a headset's eye draws them in its UI pass (vr_stereo.cpp drawUi).
extern "C" void VR_RagtoolOverlay(void)
{
    // (Show Disarm Volumes', Show Directional Parry's lines too; and Show Melee Arcs', Show Aim Cones' and Show Melee
    // Blades': queued by the view in flatscreen play as in a headset's, drawn by none, his report 2026-11-25.)
    const bool debugLines = ragtool::owns(CL_SeatIndex()) || qvr::deathstudio::linesOn() || disarmviz::on() ||
                            dirparryviz::on() || vr_enemy_melee_arc_show.value != 0.f ||
                            vr_enemy_aim_show.value != 0.f || vr_debug_melee_blades.value != 0.f ||
                            flatkick::spotShown(); // (kickspot: Show Front Kick Spot's)
    if (!debugLines || vrActive())
    {
        return;
    }
    lines::drawInEye(vec(r_refdef.vieworg));
    flatLines.frames++;
    const int foe = meleeshow::foeDrawnFrames();
    flatLines.swingFrames += foe != flatLines.foeSeen ? 1 : 0;
    flatLines.foeSeen = foe;
}
// Key_Event in the game: the tool's keys (nonzero: taken).
extern "C" int VR_RagtoolKey(int key, int down)
{
    if (!ragtool::owns(CL_SeatIndex()) || key_dest != key_game)
    {
        return 0;
    }
    const auto press = [&](void (*fn)())
    {
        if (down)
        {
            fn();
        }
        return 1;
    };
    const auto handBy = [&](float dx, float dy, float dz)
    {
        if (down)
        {
            vec3_t fwd, right, up, av{0.f, cl.viewangles[1], 0.f};
            AngleVectors(av, fwd, right, up);
            ragtool::workbench()->moveGoal(CL_SeatIndex(),
                                           glm::vec3{fwd[0], fwd[1], 0.f} * dy +
                                               glm::vec3{right[0], right[1], 0.f} * dx + glm::vec3{0.f, 0.f, dz});
        }
        return 1;
    };
    constexpr float handStep = 6.f;
    switch (key)
    {
        case K_TAB:
            return press([] { menu::jumpToRagtool(); });
        case K_SPACE:
            return press([] { Cbuf_AddText("vr_ragtool_play\n"); });
        case 'p':
            return press([] { Cbuf_AddText("vr_ragtool_pause\n"); });
        case '.':
            return press([] { Cbuf_AddText("vr_ragtool_step\n"); });
        case '[':
            return press([] { Cvar_SetValueQuick(&vr_ragtool_speed, za::max(vr_ragtool_speed.value / 1.5f, 0.05f)); });
        case ']':
            return press([] { Cvar_SetValueQuick(&vr_ragtool_speed, za::min(vr_ragtool_speed.value * 1.5f, 2.f)); });
        case 'r':
            return press([] { Cbuf_AddText("vr_ragtool_spawn\n"); });

        case 'b':
            return press(ragtool::cycleBehaviour);
        case 'm':
            return press(ragtool::cycleModel);
        case 'h':
            return press([]
            {
                Cvar_SetValueQuick(&vr_ragtool_hold,
                                   static_cast<float>((static_cast<int>(vr_ragtool_hold.value) + 1) %
                                                      static_cast<int>(physics::Hold::Count)));
                Con_Printf("ragtool: hold %s\n",
                           physics::holdName(static_cast<physics::Hold>(static_cast<int>(vr_ragtool_hold.value))));
            });
        case 'g':
            return press([] { Cbuf_AddText("vr_ragtool_grab\n"); });
        case 'l':
            return press([] { Cvar_SetValueQuick(&vr_ragtool_loop, vr_ragtool_loop.value != 0.f ? 0.f : 1.f); });
        case K_MWHEELUP:
            return press([]
            { Cvar_SetValueQuick(&vr_ragtool_cam_dist, za::max(vr_ragtool_cam_dist.value * 0.9f, 24.f)); });
        case K_MWHEELDOWN:
            return press([]
            { Cvar_SetValueQuick(&vr_ragtool_cam_dist, za::min(vr_ragtool_cam_dist.value * 1.1f, 1500.f)); });
        case K_UPARROW:
            return handBy(0.f, handStep, 0.f);
        case K_DOWNARROW:
            return handBy(0.f, -handStep, 0.f);
        case K_LEFTARROW:
            return handBy(-handStep, 0.f, 0.f);
        case K_RIGHTARROW:
            return handBy(handStep, 0.f, 0.f);
        case K_PGUP:
            return handBy(0.f, 0.f, handStep);
        case K_PGDN:
            return handBy(0.f, 0.f, -handStep);
        default:
            return 0;
    }
}
