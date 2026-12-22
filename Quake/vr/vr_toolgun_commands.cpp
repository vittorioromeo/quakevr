// Local UI and diagnostic commands. Entity changes use the same tool actions as the panel.
#include "vr_body_queries.hpp"
#include "vr_toolgun_local.hpp"
#include "vr_toolgun_session.hpp"
#include "vr_map_authority.h"
#include "vr_toolgun_icons.hpp"
#include "vr_toolgun_brush.hpp"
#include "vr_box3d.hpp"
#include "vr_testkit.hpp"
#include "vr_hands.hpp"
#include "vr_geom.hpp"
#include "vr_beastarmour.hpp"
#include "strl_fn.h"
#include "cvars/vr_cvars_toolgun.hpp"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "render.h"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::toolgun
{
using namespace local;
int selectedSpawnable()
{
    return tg().sel.valid ? tg().sel.entry : -1;
}

void selectSpawnable(int i, bool say)
{
    auto& state        = tg();
    state.pendingArmed = false;
    buildChoice(i, state.sel);
    if (state.sel.valid)
    {
        state.picking = false;
        state.twoSet  = false;
    }
    if (say)
    {
        Con_Printf("toolgun: spawn %s\n", tg().sel.valid ? tg().sel.label : "nothing");
    }
}

namespace armed
{
bool chosen()
{
    return tg().sel.valid && tg().sel.armed;
}

void choose()
{
    auto& state = tg();
    refresh();
    state.pendingArmed = !VR_HostsWorld() && !generation() && heldHand() >= 0;
    if (state.pendingArmed)
    {
        state.sel = {};
        return;
    }
    if (armedChoose(state.sel))
        state.picking = false;
    Con_Printf("toolgun: spawn %s\n", tg().sel.valid ? tg().sel.label : "nothing");
}

} // namespace armed
bool beastChosen()
{
    return tg().sel.valid && !tg().sel.armed && beastarmour::kindNamed(tg().sel.model);
}

namespace
{
constexpr SpawnView observations{replicaLook, replicaModel, replicaScale, modelMatches, soundName};
}
void local::pollSpawnChecks()
{
    diagnostics().traceFrame(observations, activeSeat());
}
namespace
{
// vr_toolgun_select <n | label | clear>: the spawn list's entry n (the spawnables' order: 0 the Grunt), the entry with
// that label (any case, e.g. "Wall Torch"), or nothing.
void select_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_toolgun_select <0..%d | label | clear>\n", spawnableCount() - 1);
        return;
    }
    const char* const arg = Cmd_Argv(1);
    if (!q_strcasecmp(arg, "clear"))
    {
        toolgun::selectSpawnable(-1);
        return;
    }
    const char* const digits = arg[0] == '-' ? arg + 1 : arg;
    if (digits[0] >= '0' && digits[0] <= '9')
    {
        toolgun::selectSpawnable(Q_atoi(arg));
        return;
    }
    // A label, its words the arguments ("vr_toolgun_select Wall Torch"): test scripts stay right as entries are added.
    char label[128] = "";
    for (int a = 1; a < Cmd_Argc(); ++a)
    {
        if (a > 1)
        {
            q_strlcat(label, " ", sizeof(label));
        }
        q_strlcat(label, Cmd_Argv(a), sizeof(label));
    }
    for (int i = 0; i < spawnableCount(); ++i)
    {
        if (!q_strcasecmp(spawnableName(i), label))
        {
            toolgun::selectSpawnable(i);
            return;
        }
    }
    Con_Printf("vr_toolgun_select: no entry labelled \"%s\"\n", label);
}

// vr_toolgun_select_armed [<kind> [<weapon> [<weapon2>]]]: the Armed Humanoid page's choice (vr_toolgun_armed_kind,
// _weapon, _weapon2 set to those given first): the table's row, its right hand's "weapon" (0 random from the pool, -1
// unarmed, a weapon's code: vr_toolgun_armed_list), its left hand's (0 none).
void selectArmed_f()
{
    cvar_t* const cvars[3] = {&vr_toolgun_armed_kind, &vr_toolgun_armed_weapon, &vr_toolgun_armed_weapon2};
    for (int a = 1; a < Cmd_Argc() && a <= 3; a++)
    {
        Cvar_SetValueQuick(cvars[a - 1], Q_atof(Cmd_Argv(a)));
    }
    toolgun::armed::choose();
}

// vr_toolgun_armed_reset: the page's Reset: its choices to their defaults and the spawn's offsets and turn reset, the
// default armed humanoid the spawn tool's choice (no game running: the choices alone).
void armedReset_f()
{
    auto& state  = tg();
    state.offset = state.turn = glm::vec3{0.f};
    armed::refresh();
    state.pendingArmed = !VR_HostsWorld() && !armed::generation() && heldHand() >= 0;
    if (state.pendingArmed)
        state.sel = {};
    if (resetArmedChoice(state.sel))
        state.picking = false;
    Con_Printf("toolgun: armed humanoid reset (kind %g, right %g, left %g; offsets and turn reset)\n",
               vr_toolgun_armed_kind.value,
               vr_toolgun_armed_weapon.value,
               vr_toolgun_armed_weapon2.value);
}

// vr_toolgun_armed_clear: the page's Clear: its choices to their defaults, nothing to spawn.
void armedClear_f()
{
    tg().pendingArmed = false;
    clearArmedChoice(tg().sel);
    Con_Printf("toolgun: armed humanoid cleared (kind %g, right %g, left %g; spawn nothing)\n",
               vr_toolgun_armed_kind.value,
               vr_toolgun_armed_weapon.value,
               vr_toolgun_armed_weapon2.value);
}
} // namespace
const char* spawnableLabel(int i)
{
    if (i < 0 || i >= spawnableCount())
    {
        return "";
    }
    char (&text)[64] = tg().label;
    q_snprintf(text, sizeof(text), "%s%s", tg().sel.valid && tg().sel.entry == i ? "> " : "", spawnableName(i));
    return text;
}

int currentToolIndex()
{
    return static_cast<int>(currentTool());
}

void setJoint(int joint)
{
    if (firstSeat())
    {
        Cvar_SetValueQuick(&vr_toolgun_joint, static_cast<float>(joint));
    }
    tg().joint = joint;
}

const char* stateLine()
{
    char (&text)[192] = tg().state;
    switch (currentTool())
    {
        case Tool::Spawn:
            if (tg().picking)
            {
                q_snprintf(text, sizeof(text), "Spawn: shoot what to pick");
            }
            else
            {
                q_snprintf(text,
                           sizeof(text),
                           "Spawn: %s\noffset %.0f %.0f %.0f, turn %.0f %.0f %.0f",
                           tg().sel.valid ? tg().sel.label : "nothing chosen",
                           tg().offset.x,
                           tg().offset.y,
                           tg().offset.z,
                           tg().turn.x,
                           tg().turn.y,
                           tg().turn.z);
            }
            break;
        case Tool::Remove:
            q_snprintf(text, sizeof(text), "Remove");
            break;
        case Tool::Physgun:
            q_snprintf(text,
                       sizeof(text),
                       "Physgun%s",
                       tg().drag.num ? (tg().drag.prop ? ": holding (other trigger freezes)" : ": holding") : "");
            break;
        case Tool::Scale:
            q_snprintf(text, sizeof(text), "Scale: %s", vr_toolgun_scale_uniform.value != 0.f ? "proportional" : "per axis");
            break;
        case Tool::Joint:
            q_snprintf(text, sizeof(text), "Joint: %s%s", jointName(jointChoice()), tg().jointFirst ? " (shoot the second)" : "");
            break;
        case Tool::Brush:
            q_snprintf(text, sizeof(text), "%s", toolgun::brushtool::stateLine());
            break;
        case Tool::Liquid:
            q_snprintf(text, sizeof(text), "Liquid: %s", liquidName(tg().liquidKind));
            break;
        default:
            text[0] = '\0';
            break;
    }
    return text;
}

namespace
{
void pick_f()
{
    tg().picking = !tg().picking;
    if (firstSeat())
        Cvar_SetValueQuick(&vr_toolgun_tool, static_cast<float>(Tool::Spawn));
    tg().tool = static_cast<int>(Tool::Spawn);
    Con_Printf("toolgun: %s\n", tg().picking ? "the next shot picks what to spawn" : "picking off");
}


// vr_toolgun_test_trigger <1|0>: the current seat's toolgun trigger pressed or let go (as its hand's button).
void testTrigger_f()
{
    toolgun::testTrigger(Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0);
}

void reset_f()
{
    tg().offset = tg().turn = glm::vec3{0.f};
    Con_Printf("toolgun: offsets and turn reset\n");
}

// vr_toolgun_armed_icons_test: every kind the Armed Humanoid page lists has a preview (the kind's gunless model drawn
// as an icon, the tile's and the page's picture), AD's death guard and crossbow knight too (their models are made as
// they load). Ends on "toolgun armed icons test: N passed, M failed".
void armedIconsTest_f()
{
    int passed = 0, failed = 0;
    armed::refresh();
    if (!toolact::hosting() || armed::kindCount() < 1)
    {
        Con_Printf("toolgun armed icons test: FAIL: a game with the armed monsters' table\n");
        qvr::testkit::verdict("toolgun armed icons test", passed, 1);
        return;
    }
    for (int k = 0; k < armed::kindCount(); k++)
    {
        (void)toolgun::icons::get(armed::kindModel(k), 0, false); // (asked for: made below)
    }
    toolgun::icons::makePending(armed::kindCount() * 2);
    for (int k = 0; k < armed::kindCount(); k++)
    {
        if (!armed::listed(k))
        {
            continue; // (not offered now)
        }
        const bool ok = toolgun::icons::get(armed::kindModel(k), 0, false) != nullptr;
        Con_Printf("toolgun armed icons test: %s: %s (%s)\n", ok ? "PASS" : "FAIL", armed::kindName(k), armed::kindModel(k));
        (ok ? passed : failed)++;
    }
    qvr::testkit::verdict("toolgun armed icons test", passed, failed);
}

void menu_f()
{
    toolgun::panel::toggle();
}

// vr_toolgun_next [-1]: the next tool (as the gun's stick press), or the one before.
void next_f()
{
    const int step  = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) < 0 ? -1 : 1;
    const int count = static_cast<int>(Tool::Count);
    toolgun::setTool((static_cast<int>(currentTool()) + step + count) % count);
}

// (systool, sysaudit Toolgun 4) The panel's buttons as tool actions: the seat's own (served for its player; a remote
// client's sent, before: host-only code that did nothing there), or, with no toolgun in the seat's hand, the host's
// console's (trusted; not hosting: nothing).
toolact::Result submitOwn(const toolact::Action& a)
{
    return toolgun::heldHand() >= 0 || !toolact::hosting() ? toolact::submit(a) : toolact::submitHost(a);
}

// vr_toolgun_unfreeze_all: every frozen prop falls again, but those a player holds (UnfreezeAll).
void unfreezeAll_f()
{
    toolact::Action a;
    a.op = toolact::Op::UnfreezeAll;
    (void)submitOwn(a);
}

void unjoinAll_f()
{
    toolact::Action a;
    a.op  = toolact::Op::Unjoin;
    a.num = 0; // (every prop's)
    (void)submitOwn(a);
}

// vr_toolgun_scale_reset: the aimed prop (or the last scaled) back to its size (a Scale action of 1).
void scaleReset_f()
{
    const int num = tg().gizmo.num ? tg().gizmo.num : tg().aim.target;
    if (num <= 0)
    {
        Con_Printf("toolgun: no prop to reset\n");
        return;
    }
    toolact::Action a;
    a.op                    = toolact::Op::Scale;
    a.num                   = num;
    a.a                     = glm::vec3{1.f};
    const toolact::Result r = submitOwn(a);
    if (r.ok || r.sent)
    {
        Con_Printf("toolgun: %d back to its size%s\n", num, r.sent ? " (asked of the server)" : "");
    }
}

// vr_toolgun_status: the tool, the hand, the aim and what is held, pinned and joined (tests).
void toolgunStatus_f()
{
    const Aim& a = tg().aim;
    Con_Printf("toolgun: hand %d, tool %s, panel %s, adjust %d, screen \"%s\"\n",
               toolgun::heldHand(),
               toolName(currentToolIndex()),
               toolgun::panel::shown() ? "open" : "closed",
               tg().adjust ? 1 : 0,
               toolgun::screenText());
    if (tg().drag.num)
    {
        Con_Printf("toolgun: physgun holds %d, distance %.1f, turn %.1f %.1f %.1f\n",
                   tg().drag.num,
                   tg().drag.distance,
                   tg().drag.turn[0],
                   tg().drag.turn[1],
                   tg().drag.turn[2]);
    }
    if (a.valid)
    {
        Con_Printf("toolgun: aim from %.1f %.1f %.1f dir %.2f %.2f %.2f, world at %.0f, target %d %s at %.0f\n",
                   a.from.x,
                   a.from.y,
                   a.from.z,
                   a.dir.x,
                   a.dir.y,
                   a.dir.z,
                   a.worldDistance,
                   a.target,
                   !a.target ? "-"
                   : toolact::hosting()
                       ? queries().entityName(a.target)
                       // (toolsync3: a remote client has no server edicts -- EDICT_NUM was a Host_Error -- its model)
                       : replicaModel(a.target, "?"),
                   a.targetDistance);
    }
    if (a.valid && a.target && toolact::hosting()) // (the server's: a remote client has none)
    {
        EntityRead target{};
        if (queries().hostedEntity(a.target, target))
            Con_Printf("toolgun: target %d at %.1f %.1f %.1f, %s, %d joints\n",
                       a.target,
                       target.origin[0],
                       target.origin[1],
                       target.origin[2],
                       bodyview::local().isPinned(a.target) ? "pinned" : "loose",
                       bodyview::local().toolJointCount(a.target));
    }
    Con_Printf("toolgun: selection %s, ghost %s at %.0f %.0f %.0f yaw %.0f\n",
               tg().sel.valid ? tg().sel.label : "none",
               tg().ghost ? "shown" : "none",
               tg().ghostOrigin.x,
               tg().ghostOrigin.y,
               tg().ghostOrigin.z,
               tg().ghostAngles.y);
    if (tg().sel.valid && tg().sel.twoPoint)
    {
        Con_Printf("toolgun: two-point %s, first point %s at %.1f %.1f %.1f\n",
                   tg().sel.label,
                   tg().twoSet ? "set" : "none",
                   tg().twoAt.x,
                   tg().twoAt.y,
                   tg().twoAt.z);
    }
    if (currentTool() == Tool::Spawn)
    {
        Con_Printf("toolgun: ghost offsets %.1f %.1f %.1f, turn %.1f %.1f %.1f, held %s %s, %s\n",
                   tg().offset.x,
                   tg().offset.y,
                   tg().offset.z,
                   tg().turn.x,
                   tg().turn.y,
                   tg().turn.z,
                   gh().ghostHold.move >= 0 ? (gh().ghostHold.move == HAND_MAIN ? "move:main" : "move:off") : "move:none",
                   gh().ghostHold.turn >= 0 ? (gh().ghostHold.turn == HAND_MAIN ? "turn:main" : "turn:off") : "turn:none",
                   gh().ghostHold.fixed ? "fixed" : "following");
        if (tg().ghostEnt && tg().ghostLooked)
        {
            // (as the item will be once placed: its probe's, GhostLook)
            const GhostLook& l = gh().ghostLook;
            Con_Printf("toolgun: ghost drawn %s at %.1f %.1f %.1f, scale %.3f, offset %.1f %.1f %.1f (probed)\n",
                       l.model,
                       tg().ghostEnt->origin[0],
                       tg().ghostEnt->origin[1],
                       tg().ghostEnt->origin[2],
                       1.f + l.vr.scale.x,
                       l.vr.offset.x,
                       l.vr.offset.y,
                       l.vr.offset.z);
        }
        else if (tg().ghostEnt)
        {
            Con_Printf("toolgun: ghost drawn %s at %.1f %.1f %.1f\n",
                       tg().ghostEnt->model ? tg().ghostEnt->model->name : "?",
                       tg().ghostEnt->origin[0],
                       tg().ghostEnt->origin[1],
                       tg().ghostEnt->origin[2]);
        }
        for (int h = 0; h < 2; h++)
        {
            if (const entity_t* w = tg().ghostParts[h]; w && tg().ghostEnt)
            {
                // (an armed monster's held weapon: its place from the body's)
                Con_Printf("toolgun: ghost holds %s in its %s hand at %.1f %.1f %.1f from it, angles %.0f %.0f %.0f\n",
                           w->model ? w->model->name : "?",
                           h ? "left" : "right",
                           w->origin[0] - tg().ghostEnt->origin[0],
                           w->origin[1] - tg().ghostEnt->origin[1],
                           w->origin[2] - tg().ghostEnt->origin[2],
                           w->angles[0],
                           w->angles[1],
                           w->angles[2]);
            }
        }
        if (gh().ghostHold.move >= 0)
        {
            const glm::vec3& p = hands::current().pos[gh().ghostHold.move];
            const glm::vec3& v = hands::current().vel[gh().ghostHold.move];
            Con_Printf("toolgun: the holding hand at %.1f %.1f %.1f, moving %.1f %.1f %.1f, followed %.1f %.1f %.1f\n",
                       p.x,
                       p.y,
                       p.z,
                       v.x,
                       v.y,
                       v.z,
                       gh().ghostHold.seen.x,
                       gh().ghostHold.seen.y,
                       gh().ghostHold.seen.z);
        }
    }
    // (A remote client's hold read from his copy: EDICT_NUM there was a Host_Error, no server edicts: review H3's test.)
    EntityRead held;
    if (tg().drag.num && readEntity(tg().drag.num, held))
    {
        Con_Printf("toolgun: physgun holds %d at %.0f %.0f %.0f (distance %.0f), angles %.1f %.1f %.1f\n",
                   tg().drag.num,
                   held.origin.x,
                   held.origin.y,
                   held.origin.z,
                   tg().drag.distance,
                   held.angles.x,
                   held.angles.y,
                   held.angles.z);
        if (tg().drag.part >= 0 && toolact::hosting())
        {
            diagnostics().reportDrag(activeSeat(), tg().drag);
        }
    }
    if (tg().gizmo.num)
    {
        const glm::vec3 k = propScale(tg().gizmo.num);
        Con_Printf("toolgun: gizmo on %d, scale %.2f %.2f %.2f, handle %d (held %d), centre %.1f %.1f %.1f, half %.1f %.1f %.1f\n",
                   tg().gizmo.num,
                   k.x,
                   k.y,
                   k.z,
                   tg().gizmo.hover,
                   tg().gizmo.held,
                   tg().gizmo.centre.x,
                   tg().gizmo.centre.y,
                   tg().gizmo.centre.z,
                   tg().gizmo.half.x,
                   tg().gizmo.half.y,
                   tg().gizmo.half.z);
    }
    Con_Printf("toolgun: armed kinds %d selected %d ghost %s %s\n",
               armed::kindCount(),
               armed::chosen() ? 1 : 0,
               armed::ghostModel(0),
               armed::ghostModel(1));
    Con_Printf("toolgun: joints %d\n", bodyview::local().toolJointCount(0));
}

} // namespace
void registerViewCommands()
{
    toolact::attachLocalView(forgetLocal);
    Cmd_AddCommand("vr_toolgun_select", select_f);
    Cmd_AddCommand("vr_toolgun_select_armed", selectArmed_f);
    Cmd_AddCommand("vr_toolgun_armed_reset", armedReset_f);
    Cmd_AddCommand("vr_toolgun_armed_clear", armedClear_f);
    Cmd_AddCommand("vr_toolgun_spawn_test", [] { diagnostics().checkSpawns(observations); });
    Cmd_AddCommand("vr_toolgun_spawn_trace", [] { diagnostics().spawnTrace(observations, tg().sel.entry); });

    Cmd_AddCommand("vr_toolgun_armed_icons_test", armedIconsTest_f);
    Cmd_AddCommand("vr_toolgun_pick", pick_f);
    Cmd_AddCommand("vr_toolgun_reset", reset_f);
    Cmd_AddCommand("vr_toolgun_test_aim", testAim_f);
    Cmd_AddCommand("vr_toolgun_test_trigger", testTrigger_f);
    Cmd_AddCommand("vr_toolgun_seen", seen_f);
    Cmd_AddCommand("vr_toolgun_menu", menu_f);
    Cmd_AddCommand("vr_toolgun_next", next_f);
    Cmd_AddCommand("vr_toolgun_unfreeze_all", unfreezeAll_f);
    Cmd_AddCommand("vr_toolgun_unjoin_all", unjoinAll_f);
    Cmd_AddCommand("vr_toolgun_scale_reset", scaleReset_f);
    Cmd_AddCommand("vr_toolgun_status", toolgunStatus_f);
}
} // namespace qvr::toolgun
