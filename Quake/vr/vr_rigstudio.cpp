// vr_rigstudio.cpp -- the Rig Studio: see vr_rigstudio.hpp (its mode, its scene, its camera's hook, the edits, undo and
// redo, saving, the commands). The viewport is vr_rigstudio_view.cpp's, the windows vr_rigstudio_ui.cpp's.

#include "q_types.h"
#include "cvar_type.h"
#include "keys_seat.h"
#include "vr_testkit.hpp"
#include "vr_rigstudio_internal.hpp"
#include "vr_aggrip.hpp"
#include "vr_agarms.hpp"
#include "vr_agarmor.hpp"
#include "vr_aglegs.hpp"
#include "vr_agpose.hpp"
#include "vr_attach.hpp"
#include "vr_box3d.hpp"
#include "vr_scenario.hpp"
#include "cvars/vr_cvars_agarms.hpp"
#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "q_defs.h"
#include "strl_fn.h"
#include "common.h"
#include "bspfile.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "keys.h"
#include "input.h"
#include "host.h"
#include "SDL_stdinc.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "vr_engine_draw.hpp"
#include "vr_posestudio.hpp"
#include "vr_rig2.hpp"
#include "vr_files.hpp"
#include "vr_imgui.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
#include "vr_rigdata.hpp"
#include "vr_rigpose.hpp"
#include "vr_rigseq.hpp"
#include "vr_seat.hpp"
#include "vr_weaponstudio.hpp"
#include "vr_weapons.hpp"
#include "vr_worldtext.hpp"
#include "vr_geom.hpp"


#include "Zancle/Algorithm/AnyOf.hpp"
#include "Zancle/Algorithm/Fill.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_host.h"
#include "vr_api_progs.h"
#include "vr_api_client.h"

#include "SDL_events.h"
#include "SDL_mouse.h"

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

#include <stdio.h>
#include <time.h>

extern "C" int VR_IsActive(void);
extern "C"
{
    extern cvar_t scr_viewsize;
    extern cvar_t r_drawviewmodel;
    extern cvar_t r_lerpmodels;
}

using namespace qvr;
using namespace qvr::rigstudio::detail;

namespace qvr::rigstudio::detail
{
Studio st;
} // namespace qvr::rigstudio::detail

namespace
{

using geom::deg;
constexpr float dazzleLivePeriod = 3.f;   // s: the Dazzle Shield's Live rise and fall (the Dazzle Studio's)
constexpr float stageAhead       = 160.f; // units: the subject this far ahead of the start

// The model's frame groups (made with its geometry).
struct Groups
{
    rigdata::AnimGroup g[maxGroups];
    int                n{0};
    const qmodel_t*    model{nullptr};
};
Groups groups;

[[nodiscard]] bool inGame()
{
    return sv.active && svs.maxclients >= 1 && cls.state == ca_connected && cls.signon == SIGNONS;
}

[[nodiscard]] edict_t* subjectEdict()
{
    if (st.subject <= 0 || st.subject >= sv.qcvm.num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(st.subject);
    return e->free ? nullptr : e;
}

void keepSettings()
{
    if (st.keptSettings)
    {
        return;
    }
    st.keepFreeze    = vr_agrunt_freeze.value;
    st.keepViewsize  = scr_viewsize.value;
    st.keepCrosshair = crosshair.value;
    st.keepViewmodel = r_drawviewmodel.value;
    st.keptSettings  = true;
    Cvar_SetValueQuick(&vr_agrunt_freeze, 1.f);
    Cvar_SetValue("viewsize", 120.f);
    Cvar_SetValue("crosshair", 0.f);
    Cvar_SetValue("r_drawviewmodel", 0.f);
}

void restoreSettings()
{
    if (!st.keptSettings)
    {
        return;
    }
    // (only while still frozen: a scene that set it and put it back, or a map change that ended the scene, unfroze them
    // first: putting the studio's value back then froze the next scene's humanoids; his note of 2026-11-23 23:03:39)
    if (vr_agrunt_freeze.value != 0.f)
    {
        Cvar_SetValueQuick(&vr_agrunt_freeze, st.keepFreeze);
    }
    Cvar_SetValue("viewsize", st.keepViewsize);
    Cvar_SetValue("crosshair", st.keepCrosshair);
    Cvar_SetValue("r_drawviewmodel", st.keepViewmodel);
    st.keptSettings = false;
    if (st.keptLayers)
    {
        Cvar_SetValueQuick(&vr_agrunt_ik, st.keepIk);
        Cvar_SetValueQuick(&vr_aglegs, st.keepLegs);
        Cvar_SetValueQuick(&vr_agrunt_upper, st.keepUpper);
        Cvar_SetValue("r_lerpmodels", st.keepLerp);
        Cvar_SetValueQuick(&vr_hit_react, st.keepKicks);
        st.keptLayers = false;
    }
}

// The default camera on a stage at `stage` (the player's start facing `yaw`): its focus and its eye.
constexpr float         stageCamYaw = 20.f, stageCamPitch = 10.f, stageCamDist = 90.f, stageCamUp = 24.f;
[[nodiscard]] glm::vec3 stageEye(const glm::vec3& stage, float yaw)
{
    const float     y = (yaw + stageCamYaw) * deg, p = stageCamPitch * deg;
    const glm::vec3 fwd{za::cos(p) * za::cos(y), za::cos(p) * za::sin(y), -za::sin(p)};
    return stage + glm::vec3{0.f, 0.f, stageCamUp} - fwd * stageCamDist;
}

[[nodiscard]] trace_t traceLine(const glm::vec3& a, const glm::vec3& b, edict_t* pass)
{
    vec3_t from{a.x, a.y, a.z}, to{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(from, zero, zero, to, MOVE_NOMONSTERS, pass);
}

// Whether a world text (a map's banner: vrtesthall's welcome boards stand between the start and the old stage) shows
// over the subject from the default camera: a text within textNear of the subject, any of it (1.5 times its half
// diagonal round its anchor: centred across, its first line's middle the anchor) within subjectConeDeg of the camera's
// line to the subject (all of a subject from the grunt to the death knight, its weapons, the Pickup's pelvis, at the
// camera's 90 units), not behind the camera nor behind a wall. (Farther boards are the room's back, small and behind.)
constexpr float    subjectConeDeg = 32.f, textNear = 320.f;
[[nodiscard]] bool textOverStage(const glm::vec3& eye, const glm::vec3& focus, edict_t* pass, glm::vec3* over = nullptr)
{
    const glm::vec3 line = glm::normalize(focus - eye);
    for (const worldtext::WorldText& t : worldtext::serverTextList())
    {
        if (t.text.empty() || glm::length(t.pos - focus) > textNear)
        {
            continue;
        }
        const glm::vec2 half = worldtext::halfSize(t);
        const float     r    = glm::length(half) * 1.5f;
        const glm::vec3 v    = t.pos - eye;
        const float     d    = glm::length(v);
        if (over)
        {
            *over = t.pos; // (the last one looked at: the one over it when true)
        }
        // (all of it behind the camera: its nearest corner's depth along the line, its board across (its yaw's right)
        // and down, each half 1.5 times over, as r)
        const float yaw   = t.angles[1] * deg;
        const float reach = 1.5f * (half.x * za::abs(za::sin(yaw) * line.x - za::cos(yaw) * line.y) +
                                    2.f * half.y * za::abs(line.z));
        if (glm::dot(v, line) + reach < 0.f)
        {
            continue;
        }
        const float off  = za::acos(za::clamp(glm::dot(v / d, line), -1.f, 1.f)) / deg;
        const float size = d <= r ? 90.f : za::asin(r / d) / deg; // (the camera in it: any way)
        if (off - size >= subjectConeDeg)
        {
            continue;
        }
        const trace_t tr = traceLine(eye, t.pos, pass);
        if (tr.fraction * d < d - 16.f)
        {
            continue; // (a wall between: not seen)
        }
        return true;
    }
    return false;
}

// Whether a box of the large hull's size (64 x 64 x 88: 32 units round) at `at` (its origin 24 over its feet) is free.
[[nodiscard]] bool roomAt(const glm::vec3& at, edict_t* p)
{
    vec3_t o{at.x, at.y, at.z}, mins{-32.f, -32.f, -24.f}, maxs{32.f, 32.f, 64.f};
    return SV_PointContents(o) == CONTENTS_EMPTY && !SV_Move(o, mins, maxs, o, MOVE_NOMONSTERS, p).startsolid;
}

// Stage `cand` (the height of `base`, the first stage's point before its floor), its floor found: 0 when it fits
// (reached from `base` without a wall, its floor within 24 units of `floorZ` and dry, room round the subject and round
// the default camera's eye (32 units: no wall filling the view), the eye seeing it, and no world text over it), else
// why not (1 a wall on the way, 2 its floor, 3 no room for the subject, 4 none for the camera, 5 a world text).
[[nodiscard]] int stageFits(const glm::vec3& base, const glm::vec3& cand, float floorZ, float yaw, edict_t* p, glm::vec3& out)
{
    if (traceLine(base, cand, p).fraction < 1.f)
    {
        return 1;
    }
    const trace_t down = traceLine(cand, cand - glm::vec3{0.f, 0.f, 256.f}, p);
    if (down.fraction >= 1.f || za::abs(down.endpos[2] - floorZ) > 24.f)
    {
        return 2;
    }
    const glm::vec3 stage{cand.x, cand.y, down.endpos[2]};
    if (!roomAt(stage + glm::vec3{0.f, 0.f, 25.f}, p))
    {
        return 3;
    }
    const glm::vec3 focus = stage + glm::vec3{0.f, 0.f, stageCamUp}, eye = stageEye(stage, yaw);
    if (!roomAt(eye, p) || traceLine(focus, eye, p).fraction < 1.f)
    {
        return 4;
    }
    if (textOverStage(eye, focus, p))
    {
        return 5;
    }
    out = stage;
    return 0;
}

// The stage: ahead of the player's start, on the floor; where a world text would show over the subject from the
// default camera, the nearest place clear of every one (forward and to the sides, 48 units a step, up to 288).
void findStage()
{
    edict_t* p          = EDICT_NUM(1);
    st.home             = geom::vec(p->v.origin);
    const float     yaw = p->v.angles[1];
    const glm::vec3 fwd{za::cos(yaw * deg), za::sin(yaw * deg), 0.f};
    vec3_t          start{st.home.x, st.home.y, st.home.z}, zero{0.f, 0.f, 0.f};
    const glm::vec3 ahead = st.home + fwd * stageAhead;
    vec3_t          end{ahead.x, ahead.y, ahead.z};
    trace_t         tr = SV_Move(start, zero, zero, end, MOVE_NOMONSTERS, p);
    const glm::vec3 at = tr.fraction < 1.f ? st.home + fwd * za::max(stageAhead * tr.fraction - 40.f, 48.f) : ahead;
    vec3_t          from{at.x, at.y, at.z}, down{at.x, at.y, at.z - 256.f};
    tr                   = SV_Move(from, zero, zero, down, MOVE_NOMONSTERS, p);
    st.stage             = glm::vec3{at.x, at.y, tr.fraction < 1.f ? tr.endpos[2] : at.z + p->v.mins[2]};
    const glm::vec3 eye0 = stageEye(st.stage, yaw);
    glm::vec3       over{0.f};
    if (textOverStage(eye0, st.stage + glm::vec3{0.f, 0.f, stageCamUp}, p, &over))
    {
        Con_Printf("rigstudio: the world text at %.0f %.0f %.0f shows over the stage at %.0f %.0f %.0f\n",
                   over.x,
                   over.y,
                   over.z,
                   st.stage.x,
                   st.stage.y,
                   st.stage.z);
        const glm::vec3 left{-fwd.y, fwd.x, 0.f};
        float           best  = 1e30f;
        glm::vec3       found = st.stage;
        int             bestF = 0, bestS = 0;
        for (int f = -2; f <= 6; f++)
        {
            for (int s = -6; s <= 6; s++)
            {
                // (forward, past what stands before it, before back towards the start, before the sides)
                const float cost = static_cast<float>((f < 0 ? 4 : 1) * f * f + s * s);
                glm::vec3   stage;
                if (!(f || s) || cost >= best)
                {
                    continue;
                }
                const int why = stageFits(at,
                                          at + (fwd * static_cast<float>(f) + left * static_cast<float>(s)) * 48.f,
                                          st.stage.z,
                                          yaw,
                                          p,
                                          stage);
                Con_DPrintf("rigstudio: stage %d forward %d left: %s\n",
                            f * 48,
                            s * 48,
                            why == 0   ? "fits"
                            : why == 1 ? "a wall on the way"
                            : why == 2 ? "its floor"
                            : why == 3 ? "no room"
                            : why == 4 ? "no room for the camera"
                                       : "a world text");
                if (why == 0)
                {
                    best  = cost;
                    found = stage;
                    bestF = f * 48;
                    bestS = s * 48;
                }
            }
        }
        Con_Printf("rigstudio: %s\n",
                   best < 1e30f ? va("the stage moved %d forward, %d left, clear of the world texts: %.0f %.0f %.0f",
                                     bestF,
                                     bestS,
                                     found.x,
                                     found.y,
                                     found.z)
                                : "no place near clear of the world texts: the stage kept");
        st.stage = found;
    }
    st.stageYaw  = yaw + 180.f;
    st.staged    = true;
    st.cam.focus = st.stage + glm::vec3{0.f, 0.f, stageCamUp};
    st.cam.yaw   = yaw + stageCamYaw;
    st.cam.pitch = stageCamPitch;
    st.cam.dist  = stageCamDist;
    if (!st.aim.placed)
    {
        st.aim.at     = aimDefault(); // (ahead of the subject, level; kept across its changes)
        st.aim.placed = true;
    }
}

// The subject's aim target as QC reads it (vr_rigseq.qc .vr_rs_aim, .vr_rs_aimon), the fields found once a progs.
struct AimFields
{
    const void* progs{nullptr};
    int         at{-1}, on{-1};
};
AimFields aimFields;

// The subject's bones as the game drew them last (vr_animsmooth's rows; rigstudio::drawn): Pose Keys' overlays.
struct DrawnPose
{
    int            frame{-1};
    int            ent{0};
    int            numBones{0};
    rigpose::Rigid F[maxBones];
};
DrawnPose drawnPose; // seat-shared: the Rig Studio's one subject (flat screen only)

void tellAim(edict_t* e)
{
    if (aimFields.progs != sv.qcvm.progs)
    {
        aimFields.progs = sv.qcvm.progs;
        aimFields.at    = progs::fields().vr_rs_aim;
        aimFields.on    = progs::fields().vr_rs_aimon;
    }
    progs::setFieldVec(e, aimFields.at, st.aim.at);
    progs::setFieldFloat(e, aimFields.on, st.aim.on ? 1.f : 0.f);
}

[[nodiscard]] bool armedClass(const char* spawn)
{
    return !ZA_STRNCMP(spawn, "monster_vr_", 11);
}

// The subject gone with everything it owns (its weapons and their records, a worn tank: QC VR_RigStudio_Remove), and
// the studio's own hold on it dropped (its edits kept: they are the model's, not the entity's).
void removeSubject()
{
    if (!sv.active)
    {
        st.subject = 0;
        return;
    }
    const progs::ServerVm vm;
    edict_t*              e  = subjectEdict();
    const func_t          fn = progs::findFunction("VR_RigStudio_Remove");
    if (e && fn && st.subject > svs.maxclients)
    {
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(progs::playerEdict());
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        PR_ExecuteProgram(fn);
        Con_Printf("rigstudio: subject %d removed\n", st.subject);
    }
    st.subject   = 0;
    st.note      = posestudio::Note{};
    st.noteFrame = -1;
}

void makeSubject()
{
    st.spawnAt = -1.0;
    removeSubject(); // (exactly one: a respawn asked twice before its spawn came)
    const glm::vec3        at = st.stage + glm::vec3{0.f, 0.f, 25.f};
    const glm::vec3        angles{0.f, st.stageYaw, 0.f};
    const progs::ToolSpawn plain; // (monster_army the plain rigged grunt: the armed ones are monster_vr_*)
    edict_t*               e = armedClass(st.choice.spawn)
                                   ? box3d::spawnClass(st.choice.spawn,
                                                       at,
                                                       angles,
                                                       nullptr,
                                                       "weapon",
                                                       static_cast<float>(st.choice.weapon),
                                                       false,
                                                       0.f,
                                                       "weapon2",
                                                       static_cast<float>(st.choice.weapon2))
                                   : box3d::spawnClass(st.choice.spawn, at, angles);
    if (!e)
    {
        say(va("%s could not be spawned here", st.choice.spawn));
        return;
    }
    st.subject      = NUM_FOR_EDICT(e);
    st.made         = st.choice;
    e->v.takedamage = 0.f;
    setArmour(st.choice.armour, st.choice.armourPieces); // (the studio's, not the skill's roll its spawn made)
    Con_Printf("rigstudio: %s spawned (entity %d)\n", st.choice.spawn, st.subject);
}

// The subject's bayonet (Subject > Bayonet, the Dazzle Studio's tick moved here; dazzlerig): on its one gun when asked
// and one fits it (weapons.txt att1_ok, as QC VR_AGR_MaybeBayonet's), taken off when asked off (a spawn's chance
// bayonet too), else as it spawned. Kept each frame (its weapon is made a few frames after it).
} // namespace

void qvr::rigstudio::keepBayonet(edict_t* subject, int mode)
{
    const progs::FieldOffsets& f = progs::fields();
    if (mode == 0 || f.vr_ag_prop < 0 || f.weaponinst < 0 || f.wi_attach < 0)
    {
        return;
    }
    edict_t*   p   = PROG_TO_EDICT(progs::fieldInt(subject, f.vr_ag_prop));
    const bool two = f.vr_ag_prop2 >= 0 && progs::fieldInt(subject, f.vr_ag_prop2) != 0;
    if (!progs::fieldInt(subject, f.vr_ag_prop) || p == sv.qcvm.edicts || two || !progs::fieldInt(p, f.weaponinst))
    {
        return;
    }
    edict_t*   rec  = PROG_TO_EDICT(progs::fieldInt(p, f.weaponinst));
    const bool fits = attach::mount(weapons::slotForName(PR_GetString(p->v.model)), attach::Bayonet).fits;
    float&     on   = progs::fieldFloat(rec, f.wi_attach);
    if (mode == 1 && fits)
    {
        on = static_cast<float>(attach::Bayonet);
    }
    else if (mode == 2 && on == static_cast<float>(attach::Bayonet))
    {
        on = 0.f;
    }
}

namespace
{

// The Dazzle Shield picked in the Pose Studio Data window (or the Pose Keys tool's pose): the subject shields its eyes.
bool dazzleShown()
{
    return st.open && (st.showPoseData || st.tool == Tool::PoseKeys) && st.pdPose == agpose::Dazzle;
}

// The subject held still where it stands (its AI frozen: vr_agrunt_freeze; any other monster's thinking stopped).
void holdSubject(edict_t* e)
{
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    e->v.angles[1]                                         = st.stageYaw;
    if (!armedClass(st.made.spawn))
    {
        e->v.nextthink = static_cast<float>(sv.qcvm.time) + 1.f; // (its own think never comes)
        e->v.movetype  = MOVETYPE_NONE;
        VR_EdictIndex_Thinks(e); // (SV_Physics's awake edicts)
    }
    e->v.takedamage = 0.f;
    tellAim(e);
    // The Dazzle Shield picked (the Pose Studio Data window or the Pose Keys tool): the subject held shielding its eyes
    // (QC's .vr_ag_dazzle_hold: at full, or Live: rising and falling, over and over); else not
    float hold = 0.f;
    if (dazzleShown())
    {
        hold = 1.f;
        if (st.dazzleLive)
        {
            const double t  = sv.qcvm.time / static_cast<double>(dazzleLivePeriod);
            const float  ph = static_cast<float>(t - static_cast<double>(static_cast<long long>(t)));
            hold            = za::max(0.001f, 1.f - za::abs(2.f * ph - 1.f));
        }
    }
    if (progs::fields().vr_ag_dazzle_hold >= 0)
    {
        progs::setFieldFloat(e, progs::fields().vr_ag_dazzle_hold, hold);
    }
    rigstudio::keepBayonet(e, st.choice.bayonet);
}

// The model to edit: the subject's (its data from the files, or empty).
void takeModel(const qmodel_t* model)
{
    if (model == st.model)
    {
        return;
    }
    st.model    = model;
    st.rig      = model ? ragdoll::rigFor(const_cast<qmodel_t*>(model)) : nullptr;
    st.numBones = st.rig ? st.rig->numBones : 0;
    st.doc      = rigdata::ModelData{};
    st.sharers.clear();
    if (st.rig)
    {
        if (const rigdata::ModelData* m = rigdata::of(model))
        {
            st.doc = *m;
        }
        else
        {
            char base[64];
            if (st.rig->authored)
            {
                rigdata::filesBase(model->name, base, sizeof(base), &st.doc.sharedFrom); // (shared poses: poses_from)
            }
            else
            {
                rigdata::baseName(model->name, base, sizeof(base));
            }
            st.doc.model = model->name;
            st.doc.base  = base;
        }
        if (st.rig->authored)
        {
            if (st.doc.sharedFrom.empty())
            {
                rigdata::poseSharers(model->name, st.sharers);
            }
            else
            {
                st.sharers.pushBack(st.doc.sharedFrom); // (and any other on the same files)
                za::Vector<za::String> more;
                rigdata::poseSharers(st.doc.sharedFrom.cStr(), more);
                for (const za::String& s : more)
                {
                    if (ZA_STRCMP(s.cStr(), model->name) != 0)
                    {
                        st.sharers.pushBack(s);
                    }
                }
            }
            for (const za::String& s : st.sharers)
            {
                Con_Printf("rigstudio: %s: poses shared with %s (files: %s)\n", model->name, s.cStr(), st.doc.base.cStr());
            }
        }
        st.doc.authored = st.rig->authored; // (the authored rig's bones and its own files)
        for (int b = 0; b < st.numBones; b++)
        {
            st.doc.boneName[b] = st.rig->bones[b].name;
        }
    }
    st.dirtyRig = false;
    st.dirtySeq.clear();
    st.dirtySeq.resize(st.doc.seqs.size(), 0);
    st.undo.clear();
    st.redo.clear();
    st.selBones = 0;
    st.active   = -1;
    st.hidden   = 0;
    st.solo     = -1;
    st.selKeys.clear();
    st.seq        = st.doc.seqs.empty() ? -1 : 0;
    st.source     = Source::Rest;
    st.frame      = 0.f;
    st.geomFor    = false;
    st.weightsGen = -1;
    st.docGen++;
    clearLive();
    groups.n     = 0;
    groups.model = model;
    if (const aliashdr_t* hdr = hdrOf())
    {
        groups.n = rigdata::animGroups(hdr, groups.g, maxGroups);
    }
    if (st.rig)
    {
        Con_Printf("rigstudio: editing %s: %d bones, %d vertices, %d animations, %d sequences\n",
                   model->name,
                   st.numBones,
                   st.rig->numVerts,
                   groups.n,
                   static_cast<int>(st.doc.seqs.size()));
    }
}

[[nodiscard]] rigpose::Rigid keyOf(int pose, int b)
{
    return rigpose::key(*st.rig, pose, b);
}

// ---- The commands ----

void open_f()
{
    if (seat::devToolRefused("rigstudio"))
    {
        return;
    }
    if (VR_IsActive())
    {
        Con_Printf(
            "The Rig Studio is flat-screen only: it does not open in a headset (start the game with -flatscreenmode).\n");
        return;
    }
    if (weaponstudio::active())
    {
        Con_Printf("rigstudio: close the Weapon Studio first (vr_weaponstudio_close)\n");
        return;
    }
    if (Cmd_Argc() > 1 && ZA_STRCMP(Cmd_Argv(1), "here") != 0)
    {
        q_strlcpy(st.choice.spawn, Cmd_Argv(1), sizeof(st.choice.spawn));
    }
    if (Cmd_Argc() > 2)
    {
        st.choice.weapon = Q_atoi(Cmd_Argv(2));
    }
    if (Cmd_Argc() > 3)
    {
        st.choice.weapon2 = Q_atoi(Cmd_Argv(3));
    }
    if (!imgui::ensure())
    {
        Con_Printf("rigstudio: ImGui could not start (no window?)\n");
        return;
    }
    const bool here = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "here");
    if (inGame())
    {
        removeSubject(); // (opened again while open: the last subject never left standing beside the new one)
    }
    st.open       = true;
    st.staged     = false;
    st.subject    = 0;
    st.spawnAt    = -1.0;
    st.model      = nullptr;
    st.aim.placed = false; // (ahead of the subject where it stands)
    keepSettings();
    imgui::setTheme(static_cast<int>(vr_rigstudio_theme.value));
    // cltidy6: a checklist scene already on the studio's room (`map vrtesthall`, then `cmd vr_rigstudio <kind>`) keeps
    // its fresh map: the reload ended the scene under -flatscreenmode ("a new game started meanwhile").
    const bool sceneOnRoom = scenario::active() && inGame() && !q_strcasecmp(sv.name, vr_rigstudio_map.string);
    if ((here || sceneOnRoom) && inGame())
    {
        st.wantMap = false;
    }
    else
    {
        st.wantMap = true;
        Cbuf_InsertText(va("map %s\n", vr_rigstudio_map.string));
    }
    key_dest = key_game;
    Con_Printf("rigstudio: open (%s, weapons %d %d)\n", st.choice.spawn, st.choice.weapon, st.choice.weapon2);
}

void close_f()
{
    close();
}

void select_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_rigstudio_select <bone> [add]\n");
        return;
    }
    const int b = boneByName(Cmd_Argv(1));
    if (b < 0)
    {
        Con_Printf("rigstudio: no bone %s\n", Cmd_Argv(1));
        return;
    }
    selectBone(b, Cmd_Argc() > 2);
    Con_Printf("rigstudio: selected %s\n", st.rig->bones[b].name);
}

// vr_rigstudio_rotate <x> <y> <z> [world]: the selected bones turned by the rotation vector (degrees; about their own
// axes, or the model's with "world"), as the rotate handle turns them.
void rotate_f()
{
    if (Cmd_Argc() < 4 || !st.rig || !st.selBones)
    {
        Con_Printf("usage: vr_rigstudio_rotate <x> <y> <z> [world] (degrees; a bone selected)\n");
        return;
    }
    pushUndo("rotate");
    const glm::vec3 rv{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    const bool      world = Cmd_Argc() > 4 && !ZA_STRCMP(Cmd_Argv(4), "world");
    for (int b = 0; b < st.numBones; b++)
    {
        const int p = st.rig->bones[b].parent;
        if (!(st.selBones & (1u << b)) || (p >= 0 && (st.selBones & (1u << p))))
        {
            continue;
        }
        evaluate(st.frame, st.F, st.P, true);
        const glm::quat q = world ? rigdata::toQuat(rv) : st.F[b].rot * rigdata::toQuat(rv) * glm::inverse(st.F[b].rot);
        const glm::vec3 c = rigpose::apply(st.F[b], st.pivots[b]);
        rigpose::Rigid  w;
        w.rot = q;
        w.pos = c - q * c;
        moveBone(b, w);
    }
    if (st.autoKey && st.source != Source::Rest)
    {
        keySelected();
    }
    publish();
    Con_Printf("rigstudio: rotated by %g %g %g\n", rv.x, rv.y, rv.z);
}

void move_f()
{
    if (Cmd_Argc() < 4 || !st.rig || !st.selBones)
    {
        Con_Printf("usage: vr_rigstudio_move <x> <y> <z> (units, the model's axes; a bone selected)\n");
        return;
    }
    pushUndo("move");
    rigpose::Rigid w;
    w.pos = glm::vec3{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
    for (int b = 0; b < st.numBones; b++)
    {
        const int p = st.rig->bones[b].parent;
        if ((st.selBones & (1u << b)) && !(p >= 0 && (st.selBones & (1u << p))))
        {
            moveBone(b, w);
        }
    }
    if (st.autoKey && st.source != Source::Rest)
    {
        keySelected();
    }
    publish();
}

void key_f()
{
    pushUndo("key");
    keySelected();
    publish();
}

void frame_f()
{
    if (Cmd_Argc() > 1)
    {
        setFrame(Q_atof(Cmd_Argv(1)));
    }
    Con_Printf("rigstudio: frame %g of %g\n", st.frame, timelineLength());
}

// vr_rigstudio_source rest | anim <group> | seq <name>
void source_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_rigstudio_source rest | anim <name> | seq <name>\n");
        return;
    }
    const char* what = Cmd_Argv(1);
    if (!ZA_STRCMP(what, "rest"))
    {
        st.source = Source::Rest;
    }
    else if (!ZA_STRCMP(what, "anim") && Cmd_Argc() > 2)
    {
        for (int i = 0; i < groups.n; i++)
        {
            if (!q_strcasecmp(groups.g[i].name, Cmd_Argv(2)))
            {
                st.source = Source::Anim;
                st.group  = i;
            }
        }
    }
    else if (!ZA_STRCMP(what, "seq") && Cmd_Argc() > 2)
    {
        for (za::SizeT i = 0; i < st.doc.seqs.size(); i++)
        {
            if (!q_strcasecmp(st.doc.seqs[i].name.cStr(), Cmd_Argv(2)))
            {
                st.source = Source::Seq;
                st.seq    = static_cast<int>(i);
            }
        }
    }
    clearLive();
    setFrame(0.f);
    Con_Printf("rigstudio: source %s\n",
               st.source == Source::Rest ? "rest"
               // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): Anim: group set with it, in range
               : st.source == Source::Anim ? groups.g[st.group].name
               : curSeq()                  ? curSeq()->name.cStr()
                                           : "?");
}

void seqNew_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_rigstudio_seq_new <name> [frames] [fps] [loop]\n");
        return;
    }
    // (a name that is there: that one dropped first, made afresh)
    for (za::SizeT i = 0; i < st.doc.seqs.size(); i++)
    {
        if (!q_strcasecmp(st.doc.seqs[i].name.cStr(), Cmd_Argv(1)))
        {
            pushUndo("replace sequence");
            st.doc.seqs.erase(st.doc.seqs.begin() + static_cast<za::PtrDiffT>(i));
            if (i < st.dirtySeq.size())
            {
                st.dirtySeq.erase(st.dirtySeq.begin() + static_cast<za::PtrDiffT>(i));
            }
            break;
        }
    }
    newSequence(Cmd_Argv(1),
                Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 10,
                Cmd_Argc() > 3 ? Q_atof(Cmd_Argv(3)) : 10.f,
                Cmd_Argc() > 4 && Q_atoi(Cmd_Argv(4)) != 0);
}

void seqEvent_f()
{
    rigdata::Sequence* s = curSeq();
    if (Cmd_Argc() < 3 || !s || st.source != Source::Seq)
    {
        Con_Printf("usage: vr_rigstudio_seq_event <frame> <name> (a sequence being edited)\n");
        return;
    }
    pushUndo("event");
    rigdata::Event e;
    e.frame      = Q_atoi(Cmd_Argv(1));
    e.name       = Cmd_Argv(2);
    za::SizeT at = 0;
    while (at < s->events.size() && s->events[at].frame <= e.frame)
    {
        at++;
    }
    s->events.insert(s->events.begin() + static_cast<za::PtrDiffT>(at), e);
    touchedSeq(st.seq);
}

void seqSet_f()
{
    // vr_rigstudio_seq_set <field> <value>: fps, length, loop, blendin, blendout, arms, hold, base
    rigdata::Sequence* s = curSeq();
    if (Cmd_Argc() < 3 || !s)
    {
        Con_Printf("usage: vr_rigstudio_seq_set fps|length|loop|blendin|blendout|arms|hold|base <value>\n");
        return;
    }
    pushUndo("sequence");
    const char* f = Cmd_Argv(1);
    const char* v = Cmd_Argv(2);
    if (!ZA_STRCMP(f, "fps"))
    {
        s->fps = za::clamp(static_cast<float>(Q_atof(v)), 0.1f, 240.f);
    }
    else if (!ZA_STRCMP(f, "length"))
    {
        s->length = za::max(Q_atoi(v), 1);
    }
    else if (!ZA_STRCMP(f, "loop"))
    {
        s->loop = Q_atoi(v) != 0;
    }
    else if (!ZA_STRCMP(f, "blendin"))
    {
        s->blendIn = za::max(static_cast<float>(Q_atof(v)), 0.f);
    }
    else if (!ZA_STRCMP(f, "blendout"))
    {
        s->blendOut = za::max(static_cast<float>(Q_atof(v)), 0.f);
    }
    else if (!ZA_STRCMP(f, "arms"))
    {
        s->arms = Q_atoi(v) != 0;
    }
    else if (!ZA_STRCMP(f, "hold"))
    {
        s->hold = Q_atoi(v) != 0;
    }
    else if (!ZA_STRCMP(f, "base"))
    {
        s->base = v;
    }
    touchedSeq(st.seq);
}

void save_f()
{
    save();
}

void revert_f()
{
    revert();
}

void undo_f()
{
    undo();
}

void redo_f()
{
    redo();
}

// The derived rig's own overrides (its bones' rests and limits, its weights: rigs/<model>.rig.txt) refused for an
// authored rig's subject: its rest, limits and weights are its rig2.txt's (the Range of Motion window edits them).
[[nodiscard]] bool overridesRefused()
{
    if (st.doc.authored)
    {
        Con_Printf("rigstudio: the authored rig's rest, limits and weights are its rig2.txt's (Range of Motion)\n");
        return true;
    }
    return false;
}

// vr_rigstudio_weight <vertex> <bone> <weight>: the vertex's weight on the bone set (the others scaled to make 1).
void weight_f()
{
    if (overridesRefused())
    {
        return;
    }
    if (Cmd_Argc() < 4 || !st.rig)
    {
        Con_Printf("usage: vr_rigstudio_weight <vertex> <bone> <weight>\n");
        return;
    }
    const int v = Q_atoi(Cmd_Argv(1));
    const int b = boneByName(Cmd_Argv(2));
    if (v < 0 || v >= st.rig->numVerts || b < 0)
    {
        Con_Printf("rigstudio: no such vertex or bone\n");
        return;
    }
    pushUndo("weight");
    setVertWeight(v, b, static_cast<float>(Q_atof(Cmd_Argv(3))));
    touchedRig();
}

// vr_rigstudio_vertex <vertex>: its weights and its place as posed now (model units).
void vertex_f()
{
    if (Cmd_Argc() < 2 || !st.rig)
    {
        Con_Printf("usage: vr_rigstudio_vertex <vertex>\n");
        return;
    }
    int v = Q_atoi(Cmd_Argv(1));
    if (!ZA_STRCMP(Cmd_Argv(1), "first") && Cmd_Argc() > 2)
    {
        // (the first vertex the bone owns)
        const int b = boneByName(Cmd_Argv(2));
        v           = -1;
        for (int i = 0; b >= 0 && i < st.rig->numVerts && v < 0; i++)
        {
            v = st.rig->vertBone[static_cast<za::SizeT>(i)] == b ? i : -1;
        }
    }
    ensureWeights();
    evaluate(st.frame, st.F, st.P, true);
    poseGeometry();
    if (v < 0 || v >= static_cast<int>(st.posedVerts.size()))
    {
        Con_Printf("rigstudio: no vertex %d\n", v);
        return;
    }
    const glm::vec3&            p = st.posedVerts[static_cast<za::SizeT>(v)];
    const glm::vec3&            r = st.restVerts[static_cast<za::SizeT>(v)];
    za::String                  w;
    const rigdata::VertWeights& vw = st.weights[static_cast<za::SizeT>(v)];
    for (int i = 0; i < vw.n; i++)
    {
        w += va(" %s %.3f", st.rig->bones[vw.bone[i]].name, vw.w[i]);
    }
    Con_Printf("rigstudio: vertex %d rest %.3f %.3f %.3f posed %.3f %.3f %.3f weights%s\n",
               v,
               r.x,
               r.y,
               r.z,
               p.x,
               p.y,
               p.z,
               w.cStr());
}

// vr_rigstudio_rest <bone> pivot|end <x> <y> <z> | cone|twist|lower|upper <deg> | reset
void rest_f()
{
    if (overridesRefused())
    {
        return;
    }
    if (Cmd_Argc() < 3 || !st.rig)
    {
        Con_Printf("usage: vr_rigstudio_rest <bone> pivot|end <x> <y> <z> | cone|twist|lower|upper <degrees> | reset\n");
        return;
    }
    const int b = boneByName(Cmd_Argv(1));
    if (b < 0)
    {
        return;
    }
    pushUndo("rest");
    rigdata::BoneEdit& e = st.doc.bones[b];
    const char*        f = Cmd_Argv(2);
    if (!ZA_STRCMP(f, "reset"))
    {
        e = rigdata::BoneEdit{};
        touchedRig();
        return;
    }
    if (!e.on)
    {
        const ragdoll::Bone& rb = st.rig->bones[b];
        e.on                    = true;
        e.pivot                 = rb.pivot;
        e.end                   = rb.end;
        e.cone                  = rb.cone / deg;
        e.twist                 = rb.twist / deg;
        e.lower                 = rb.lower / deg;
        e.upper                 = rb.upper / deg;
        e.hinge                 = rb.hinge;
    }
    const glm::vec3 v{Q_atof(Cmd_Argv(3)),
                      Cmd_Argc() > 4 ? Q_atof(Cmd_Argv(4)) : 0.f,
                      Cmd_Argc() > 5 ? Q_atof(Cmd_Argv(5)) : 0.f};
    if (!ZA_STRCMP(f, "pivot"))
    {
        e.pivot = v;
    }
    else if (!ZA_STRCMP(f, "end"))
    {
        e.end = v;
    }
    else if (!ZA_STRCMP(f, "cone"))
    {
        e.cone = v.x;
    }
    else if (!ZA_STRCMP(f, "twist"))
    {
        e.twist = v.x;
    }
    else if (!ZA_STRCMP(f, "lower"))
    {
        e.lower = v.x;
    }
    else if (!ZA_STRCMP(f, "upper"))
    {
        e.upper = v.x;
    }
    touchedRig();
}

// vr_rigstudio_panel <name> <0|1>: a window shown or hidden (outliner, properties, timeline, tools, posedata, help,
// prefs, sequence), for the screenshots; vr_rigstudio_view <mesh game|shaded|wire|xray> | <colors none|bone|heat> |
// <bones octa|stick|off> | <tool select|rotate|move|ik|rest|weights|paint> | <snap 1|3|7 [flip]> | frame
void panel_f()
{
    if (Cmd_Argc() < 3)
    {
        return;
    }
    const char* n       = Cmd_Argv(1);
    const bool  on      = Q_atoi(Cmd_Argv(2)) != 0;
    bool*       flags[] = {&st.showOutliner,
                           &st.showProps,
                           &st.showTimeline,
                           &st.showTools,
                           &st.showPoseData,
                           &st.showHelp,
                           &st.showPrefs,
                           &st.showSequence};
    const char* names[] = {"outliner", "properties", "timeline", "tools", "posedata", "help", "prefs", "sequence"};
    for (int i = 0; i < 8; i++)
    {
        if (!ZA_STRCMP(n, names[i]))
        {
            *flags[i] = on;
        }
    }
}

void view_f()
{
    if (Cmd_Argc() < 2)
    {
        return;
    }
    const char* w = Cmd_Argv(1);
    const char* v = Cmd_Argc() > 2 ? Cmd_Argv(2) : "";
    if (!ZA_STRCMP(w, "mesh"))
    {
        st.mesh = !ZA_STRCMP(v, "shaded") ? MeshMode::Shaded
                  : !ZA_STRCMP(v, "wire") ? MeshMode::Wire
                  : !ZA_STRCMP(v, "xray") ? MeshMode::Xray
                                          : MeshMode::Game;
    }
    else if (!ZA_STRCMP(w, "colors"))
    {
        st.colors = !ZA_STRCMP(v, "bone") ? Colors::ByBone : !ZA_STRCMP(v, "heat") ? Colors::Heat : Colors::None;
    }
    else if (!ZA_STRCMP(w, "bones"))
    {
        st.bones = !ZA_STRCMP(v, "stick") ? BoneLook::Stick
                   : !ZA_STRCMP(v, "off") ? BoneLook::Off
                                          : BoneLook::Octahedral;
    }
    else if (!ZA_STRCMP(w, "tool"))
    {
        const char* tools[toolCount] = {"select", "rotate", "move", "ik", "rest", "weights", "paint", "posekeys"};
        for (int i = 0; i < toolCount; i++)
        {
            if (!ZA_STRCMP(v, tools[i]))
            {
                st.tool = static_cast<Tool>(i);
            }
        }
    }
    else if (!ZA_STRCMP(w, "snap"))
    {
        snapView(Q_atoi(v), Cmd_Argc() > 3);
    }
    else if (!ZA_STRCMP(w, "frame"))
    {
        frameSelection();
    }
    else if (!ZA_STRCMP(w, "camera"))
    {
        // vr_rigstudio_view camera <distance> [yaw from its front] [pitch]: about the subject's middle
        st.cam.dist  = za::clamp(static_cast<float>(Q_atof(v)), 8.f, 4000.f);
        st.cam.focus = st.stage + glm::vec3{0.f, 0.f, 24.f};
        if (Cmd_Argc() > 3)
        {
            st.cam.yaw = st.stageYaw + 180.f + static_cast<float>(Q_atof(Cmd_Argv(3)));
        }
        if (Cmd_Argc() > 4)
        {
            st.cam.pitch = static_cast<float>(Q_atof(Cmd_Argv(4)));
        }
    }
    else if (!ZA_STRCMP(w, "orbit"))
    {
        // vr_rigstudio_view orbit <yaw from its front> [pitch] [distance]: about the focus as it is (after "frame": a
        // close look at the selection from any side)
        orbitView(static_cast<float>(Q_atof(v)));
        st.cam.pitch = Cmd_Argc() > 3 ? static_cast<float>(Q_atof(Cmd_Argv(3))) : st.cam.pitch;
        st.cam.dist  = Cmd_Argc() > 4 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(4))), 8.f, 4000.f) : st.cam.dist;
    }
    else if (!ZA_STRCMP(w, "onion"))
    {
        st.onion = Q_atoi(v) != 0;
    }
    else if (!ZA_STRCMP(w, "proxies"))
    {
        st.proxies = Q_atoi(v) != 0;
    }
}

void selverts_f()
{
    // vr_rigstudio_selverts bone <name> | grow | shrink | none | <v>...
    if (Cmd_Argc() < 2 || !st.rig)
    {
        return;
    }
    const char* w = Cmd_Argv(1);
    ensureWeights();
    if (!ZA_STRCMP(w, "bone") && Cmd_Argc() > 2)
    {
        selectByBone(boneByName(Cmd_Argv(2)), false);
    }
    else if (!ZA_STRCMP(w, "grow") || !ZA_STRCMP(w, "shrink"))
    {
        growSelection(!ZA_STRCMP(w, "grow"));
    }
    else if (!ZA_STRCMP(w, "none"))
    {
        za::fill(st.selVerts, static_cast<za::U8>(0));
    }
    else
    {
        for (int i = 1; i < Cmd_Argc(); i++)
        {
            const int v = Q_atoi(Cmd_Argv(i));
            if (v >= 0 && v < static_cast<int>(st.selVerts.size()))
            {
                st.selVerts[static_cast<za::SizeT>(v)] = 1;
            }
        }
    }
    int n = 0;
    for (const za::U8 s : st.selVerts)
    {
        n += s;
    }
    Con_Printf("rigstudio: %d vertices selected\n", n);
}

void assign_f()
{
    if (Cmd_Argc() < 2 || overridesRefused())
    {
        return;
    }
    pushUndo("assign");
    assignSelected(boneByName(Cmd_Argv(1)));
}

void pose_f()
{
    // vr_rigstudio_pose save <name> | load <name> [selected] | mirror | copy | paste
    if (Cmd_Argc() < 2 || !st.rig)
    {
        return;
    }
    const char* w = Cmd_Argv(1);
    if (!ZA_STRCMP(w, "save") && Cmd_Argc() > 2)
    {
        pushUndo("save pose");
        rigdata::NamedPose np;
        np.name = Cmd_Argv(2);
        np.pose = currentPose();
        st.doc.poses.pushBack(np);
        touchedRig();
    }
    else if (!ZA_STRCMP(w, "load") && Cmd_Argc() > 2)
    {
        for (const rigdata::NamedPose& np : st.doc.poses)
        {
            if (!q_strcasecmp(np.name.cStr(), Cmd_Argv(2)))
            {
                pushUndo("load pose");
                applyPose(np.pose, Cmd_Argc() > 3 ? st.selBones : 0xffffffffu);
                publish();
            }
        }
    }
    else if (!ZA_STRCMP(w, "mirror"))
    {
        pushUndo("mirror pose");
        mirrorPose();
        publish();
    }
}

void rigstudioStatus_f()
{
    Con_Printf("rigstudio: %s, subject %d (%s), model %s, source %s, frame %.2f/%g, %d bones selected, undo %d redo %d, %s\n",
               st.open ? "open" : "closed",
               st.subject,
               st.made.spawn,
               st.model ? st.model->name : "none",
               st.source == Source::Rest   ? "rest"
               : st.source == Source::Anim ? "animation"
                                           : "sequence",
               st.frame,
               timelineLength(),
               __builtin_popcount(st.selBones),
               static_cast<int>(st.undo.size()),
               static_cast<int>(st.redo.size()),
               st.dirtyRig || za::anyOf(st.dirtySeq.begin(), st.dirtySeq.end(), [](za::U8 d) { return d != 0; })
                   ? "unsaved changes"
                   : "saved");
}

// vr_rigstudio_count: the server's entities in use, and of them the monsters, the held weapons, the weapons' records and
// the worn tanks (the subject's changes leave exactly one subject and its own weapons: the tests).
// How far off the aim target the subject's right weapon points (degrees): as drawn (the arms' solve, relinkSkinned's
// note: its frame's forward against the way from it to the target) and as the server placed it (its entity's angles).
struct AimReading
{
    bool      drawnOk{false}, serverOk{false};
    float     drawn{0.f}, server{0.f};
    float     gunPitch{0.f}, wantPitch{0.f}; // the drawn gun's pitch and the target's from it (degrees, up)
    glm::vec3 gun{0.f};
    bool      barrelOk{false};
    float barrel{0.f}, barrelPitch{0.f}; // its barrel's line (butt to muzzle) against the way from the muzzle to the target
};

[[nodiscard]] AimReading readAim()
{
    AimReading r;
    if (st.noteFrame >= 0 && host_framecount - st.noteFrame <= 5 && st.note.ent == st.subject && st.note.placed.on[0])
    {
        const posestudio::Note& n  = st.note;
        const glm::quat         yq = glm::angleAxis(n.space.yawDeg * deg, glm::vec3{0.f, 0.f, 1.f});
        r.gun                      = n.space.origin + yq * (n.placed.weapon[0].pos * n.space.scale);
        const glm::vec3 fwd        = glm::normalize(yq * (n.placed.weapon[0].rot * glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 want       = glm::normalize(st.aim.at - r.gun);
        r.drawn                    = za::acos(za::clamp(glm::dot(fwd, want), -1.f, 1.f)) / deg;
        r.gunPitch                 = za::asin(za::clamp(fwd.z, -1.f, 1.f)) / deg;
        r.wantPitch                = za::asin(za::clamp(want.z, -1.f, 1.f)) / deg;
        r.drawnOk                  = true;
        // Its barrel: the drawn model's forward from its muzzle (the aim lines' reading), against the way from its muzzle
        // to the target (before 2026-10-27 the butt-to-muzzle line: a stock's heel sits below the barrel, 5-10 degrees off)
        AimLineReading line;
        if (readAimLine(0, line))
        {
            r.barrel      = line.total;
            r.barrelPitch = za::asin(za::clamp(line.barrel.z, -1.f, 1.f)) / deg;
            r.barrelOk    = true;
        }
    }
    if (sv.active && st.note.prop > 0 && st.note.prop < sv.qcvm.num_edicts)
    {
        const progs::ServerVm vm;
        const edict_t*        p = EDICT_NUM(st.note.prop);
        if (!p->free)
        {
            const float     pp = p->v.angles[0] * deg, py = p->v.angles[1] * deg; // (a model's pitch: up)
            const glm::vec3 fwd{za::cos(pp) * za::cos(py), za::cos(pp) * za::sin(py), za::sin(pp)};
            const glm::vec3 want = glm::normalize(st.aim.at - geom::vec(p->v.origin));
            r.server             = za::acos(za::clamp(glm::dot(fwd, want), -1.f, 1.f)) / deg;
            r.serverOk           = true;
        }
    }
    return r;
}

// vr_rigstudio_aim [on|show|camera 0|1 | reset | at <x y z> | rel <forward left up> | select]: the aim target (as its
// Tools section does; rel: from the subject's origin in its facing); no arguments: where it is, and how far off it
// the subject's weapon points (drawn, and as the server placed it).
void aim_f()
{
    const char* w = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const float v = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 1.f;
    if (!ZA_STRCMP(w, "on"))
    {
        st.aim.on = v != 0.f;
    }
    else if (!ZA_STRCMP(w, "show"))
    {
        st.aim.show = v != 0.f;
    }
    else if (!ZA_STRCMP(w, "camera"))
    {
        pushAimUndo();
        st.aim.atCamera = v != 0.f;
    }
    else if (!ZA_STRCMP(w, "select"))
    {
        st.aim.selected = v != 0.f;
    }
    else if (!ZA_STRCMP(w, "reset"))
    {
        resetAim();
    }
    else if ((!ZA_STRCMP(w, "at") || !ZA_STRCMP(w, "rel")) && Cmd_Argc() > 4)
    {
        const glm::vec3 a{Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
        pushAimUndo();
        st.aim.atCamera = false;
        st.aim.placed   = true;
        if (!ZA_STRCMP(w, "at"))
        {
            st.aim.at = a;
        }
        else
        {
            const float     y   = st.stageYaw * deg;
            const glm::vec3 org = st.stage + glm::vec3{0.f, 0.f, 25.f};
            st.aim.at           = org + glm::vec3{za::cos(y), za::sin(y), 0.f} * a.x +
                                  glm::vec3{-za::sin(y), za::cos(y), 0.f} * a.y + glm::vec3{0.f, 0.f, a.z};
        }
    }
    const AimReading r = readAim();
    Con_Printf(
        "rigstudio aim: %s, at %.1f %.1f %.1f%s; its weapon off it: drawn %s%.2f deg (gun pitch %.1f, to the target "
        "%.1f), server %s%.2f deg\n",
        st.aim.on ? "on" : "off",
        st.aim.at.x,
        st.aim.at.y,
        st.aim.at.z,
        st.aim.atCamera ? " (the camera)" : "",
        r.drawnOk ? "" : "(none) ",
        r.drawn,
        r.gunPitch,
        r.wantPitch,
        r.serverOk ? "" : "(none) ",
        r.server);
}

struct Census
{
    int used{0}, monsters{0}, weapons{0}, records{0}, tanks{0};
    int owned{0}; // the subject's: what it owns, and what those own
    int mineW{0}; // ... of them its held weapons
    int mineT{0}; // ... its worn tanks
    int mineR{0}; // the records its weapons hold
};

[[nodiscard]] Census census()
{
    Census                c;
    const progs::ServerVm vm;
    const int             instOfs   = progs::fields().weaponinst;
    const int             wearerOfs = progs::fields().vr_wp_wearer;
    const edict_t*        subj      = subjectEdict();
    const int             sp        = subj ? EDICT_TO_PROG(subj) : -1;
    for (int i = 1; i < sv.qcvm.num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free)
        {
            continue;
        }
        c.used++;
        const char* cn     = PR_GetString(e->v.classname);
        const bool  weapon = !ZA_STRCMP(cn, "vr_ag_weapon"), tank = !ZA_STRCMP(cn, "vr_fueltank_worn");
        c.monsters += (static_cast<int>(e->v.flags) & FL_MONSTER) != 0;
        c.weapons += weapon;
        c.records += !ZA_STRCMP(cn, "weapon_inst");
        c.tanks += tank;
        if (sp < 0 || e == subj)
        {
            continue;
        }
        const edict_t* o    = PROG_TO_EDICT(e->v.owner);
        const bool     mine = e->v.owner == sp || (e->v.owner != 0 && o->v.owner == sp && o != subj) ||
                              progs::fieldInt(e, wearerOfs) == sp; // (a worn pack or lift zone: tied by .vr_wp_wearer)
        c.owned += mine;
        c.mineW += mine && weapon;
        c.mineT += mine && tank;
        c.mineR += mine && weapon && instOfs >= 0 && progs::fieldInt(e, instOfs) != 0;
    }
    return c;
}

void count_f()
{
    if (!sv.active)
    {
        Con_Printf("rigstudio count: no server\n");
        return;
    }
    const Census c = census();
    Con_Printf(
        "rigstudio count: edicts %d, monsters %d, weapons %d, records %d, tanks %d, subject %d (%s), owned by it %d "
        "(weapons %d, tanks %d, records %d)\n",
        c.used,
        c.monsters,
        c.weapons,
        c.records,
        c.tanks,
        st.subject,
        st.made.spawn,
        c.owned,
        c.mineW,
        c.mineT,
        c.mineR);
}

// vr_rigstudio_test_subjects: the subject changed through every kind of change (its weapon, its left weapon, its kind,
// a rigged monster's), the map loaded again, the studio closed and opened again here, twice: after each, exactly one
// subject and its own weapons (its records, its tank), and the entities besides it the same as after the first. Each
// step waits for its subject to stand (a few frames for its weapons and tank to be made); the verdict line ends it.
struct SubjectStep
{
    const char* spawn; // nullptr: an action
    int         weapon, weapon2;
    int         expectW; // its held weapons
    int         action;  // 1 the map again, 2 close (no subject after), 3 open here
};
constexpr SubjectStep subjectSteps[] = {
    {"monster_vr_grunt", 4, 0, 1, 0},     // the shotgun
    {"monster_vr_grunt", 2, 0, 1, 0},     // the axe
    {"monster_vr_grunt", 4, 4, 2, 0},     // two shotguns
    {"monster_vr_grunt", 26, 0, 1, 0},    // the flamethrower (its tank on its back)
    {"monster_vr_enforcer", 16, 0, 1, 0}, // the enforcer's laser rifle
    {"monster_vr_enforcer", 4, 29, 2, 0}, // a shotgun and a nail pistol
    {"monster_army", 0, 0, 0, 0},         // a rigged monster, unarmed
    {"monster_vr_grunt", -1, 0, 0, 0},    // fists
    {"monster_ogre", 0, 0, 0, 0},
    {"monster_vr_grunt", 4, 0, 1, 0},
    {nullptr, 0, 0, 1, 1}, // the map loaded again (the subject staged again: the shotgun)
    {nullptr, 0, 0, 0, 2}, // closed
    {nullptr, 0, 0, 1, 3}, // opened again, here
    {nullptr, 0, 0, 1, 3}, // ... and again
};
constexpr int subjectStepCount = static_cast<int>(sizeof(subjectSteps) / sizeof(subjectSteps[0]));

struct SubjectTest
{
    int  step{-1};      // -1 not running
    int  waitFrames{0}; // frames since its subject stood
    int  passed{0}, failed{0};
    int  baseOther{-1}; // the entities besides the subject and its own (the first step's)
    int  baseMonsters{-1};
    bool started{false};
};
SubjectTest stest;

void subjectStepStart()
{
    const SubjectStep& s = subjectSteps[stest.step];
    stest.waitFrames     = 0;
    if (s.action == 1)
    {
        Cbuf_AddText(va("map %s\n", sv.name));
    }
    else if (s.action == 2)
    {
        close();
    }
    else if (s.action == 3)
    {
        Cbuf_AddText("vr_rigstudio here\n");
    }
    else
    {
        q_strlcpy(st.choice.spawn, s.spawn, sizeof(st.choice.spawn));
        st.choice.weapon  = s.weapon;
        st.choice.weapon2 = s.weapon2;
        respawn();
    }
}

void subjectTestTick()
{
    if (stest.step < 0 || !inGame())
    {
        return;
    }
    if (!stest.started)
    {
        if (st.open && st.staged && subjectEdict())
        {
            stest.started = true;
            subjectStepStart();
        }
        return;
    }
    const SubjectStep& s          = subjectSteps[stest.step];
    const bool         closedStep = s.action == 2;
    const bool ready = closedStep ? !st.open : (st.open && st.staged && st.spawnAt < 0.0 && subjectEdict() != nullptr);
    if (!ready || ++stest.waitFrames < 8) // (8 frames: its weapons' first thinks, its tank made on its back)
    {
        return;
    }
    const Census c             = census();
    const bool   subj          = subjectEdict() != nullptr;
    const int    other         = c.used - (subj ? 1 + c.owned + c.mineR : 0);
    const int    otherMonsters = c.monsters - (subj ? 1 : 0);
    if (stest.baseOther < 0 || s.action == 1) // (a map loaded again: its own count, the next steps' base)
    {
        stest.baseOther    = other;
        stest.baseMonsters = otherMonsters;
    }
    const bool tankOk = c.mineT == ((s.weapon == 26 || s.weapon == 27) && !s.action ? 1 : 0) || s.action;
    const bool ok     = (closedStep ? !subj : subj) && c.mineW == (closedStep ? 0 : s.expectW) && c.mineR == c.mineW &&
                        c.weapons == c.mineW && c.tanks == c.mineT && tankOk && other == stest.baseOther &&
                        otherMonsters == stest.baseMonsters;
    (ok ? stest.passed : stest.failed)++;
    Con_Printf(
        "rigstudio subjects %d: %s %s: edicts %d (besides it %d, first %d), monsters %d, its weapons %d of %d, "
        "records %d, tanks %d of %d: %s\n",
        stest.step + 1,
        s.action == 1   ? "map again"
        : s.action == 2 ? "closed"
        : s.action == 3 ? "opened here"
                        : s.spawn,
        s.action ? "" : va("%d %d", s.weapon, s.weapon2),
        c.used,
        other,
        stest.baseOther,
        c.monsters,
        c.mineW,
        c.weapons,
        c.mineR,
        c.mineT,
        c.tanks,
        ok ? "PASS" : "FAIL");
    stest.step++;
    if (stest.step >= subjectStepCount)
    {
        qvr::testkit::verdict("rigstudio subjects", stest.passed, stest.failed);
        stest.step = -1;
        return;
    }
    subjectStepStart();
}

// vr_rigstudio_test_armour: Subject > Armour. With the skill's roll certain (vr_agarmor_skill<skill> 1 meanwhile), an
// armed grunt spawned bare (the studio's None, not the roll); each piece toggled on in turn and off again adds or removes
// exactly its plate (agarmor::worn), All and None, then the choice (yellow, all) kept by the next subject (an enforcer).
struct ArmourTest
{
    int   step{-1}; // -1 not running; 0 the bare grunt standing, 1 the enforcer standing
    int   waitFrames{0};
    int   passed{0}, failed{0};
    float keepChance{0.f};
    char  chanceCvar[32]{};
};
ArmourTest armTest;

void armourCheck(bool ok, const char* what)
{
    (ok ? armTest.passed : armTest.failed)++;
    Con_Printf("rigstudio armour: %s: %s\n", what, ok ? "PASS" : "FAIL");
}

void armourTestTick()
{
    if (armTest.step < 0 || !inGame())
    {
        return;
    }
    const bool ready = st.open && st.staged && st.spawnAt < 0.0 && subjectEdict() != nullptr;
    if (!ready || ++armTest.waitFrames < 4) // (its spawn's own roll, its weapons' first thinks)
    {
        return;
    }
    armTest.waitFrames = 0;
    if (armTest.step == 0)
    {
        armourCheck(agarmor::entityPieces(st.subject) == 0,
                    va("%s spawned with the roll certain: bare (worn %d)", st.made.spawn, agarmor::entityPieces(st.subject)));
        int mask = 0;
        setArmour(3, mask);
        armourCheck(agarmor::entityPieces(st.subject) == 0, "red, no pieces: none worn");
        for (int i = 0; i < agarmor::NumPieces; i++)
        {
            mask ^= 1 << i;
            setArmour(3, mask);
            const int w = agarmor::entityPieces(st.subject);
            armourCheck(w == mask, va("piece %d on: worn %d, wanted %d", i, w, mask));
        }
        for (int i = 0; i < agarmor::NumPieces; i++)
        {
            mask ^= 1 << i;
            setArmour(3, mask);
            const int w = agarmor::entityPieces(st.subject);
            armourCheck(w == mask, va("piece %d off: worn %d, wanted %d", i, w, mask));
        }
        setArmour(2, agarmor::allPieces);
        armourCheck(agarmor::entityPieces(st.subject) == agarmor::allPieces, "yellow, All: all ten worn");
        setArmour(0, agarmor::allPieces);
        armourCheck(agarmor::entityPieces(st.subject) == 0, "None: none worn");
        setArmour(2, agarmor::allPieces);
        q_strlcpy(st.choice.spawn, "monster_vr_enforcer", sizeof(st.choice.spawn));
        st.choice.weapon  = 16;
        st.choice.weapon2 = 0;
        respawn();
        armTest.step = 1;
        return;
    }
    const int w = agarmor::entityPieces(st.subject);
    armourCheck(w == agarmor::allPieces && st.made.armour == 2,
                va("the next subject (%s) keeps yellow, All (worn %d)", st.made.spawn, w));
    setArmour(0, agarmor::allPieces);
    Cvar_SetValueQuick(Cvar_FindVar(armTest.chanceCvar), armTest.keepChance);
    qvr::testkit::verdict("rigstudio armour", armTest.passed, armTest.failed);
    armTest.step = -1;
}

// vr_rigstudio_posekey [kind <k> | class <c> | pose <p> | phase <n> | follow 0|1 | part <n> | swing 0|1 | swingspeed <x>]...:
// the Pose Studio Data window's key (as its combos do; the Pose Keys tool's part; its Swing); then its values printed.
void posekey_f()
{
    for (int i = 1; i + 1 < Cmd_Argc(); i += 2)
    {
        const char* w = Cmd_Argv(i);
        const int   v = Q_atoi(Cmd_Argv(i + 1));
        if (!ZA_STRCMP(w, "kind"))
        {
            st.pdKind = za::clamp(v, 0, agpose::numKinds - 1);
        }
        else if (!ZA_STRCMP(w, "class"))
        {
            st.pdClass = agpose::isClass(v) ? v : st.pdClass;
        }
        else if (!ZA_STRCMP(w, "pose"))
        {
            st.pdPose = za::clamp(v, 0, agpose::NumPoses - 1);
        }
        else if (!ZA_STRCMP(w, "phase"))
        {
            st.pdPhase = za::clamp(v, 0, agpose::maxStrikeKeys - 1);
            strikePark();
        } // (3..9: an in-between)
        else if (!ZA_STRCMP(w, "follow"))
        {
            st.pdFollow = v != 0;
        }
        else if (!ZA_STRCMP(w, "part"))
        {
            st.pdPart = v;
        }
        else if (!ZA_STRCMP(w, "swingspeed"))
        {
            st.swing.speed = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(i + 1))), strikeSpeedMin, strikeSpeedMax);
        }
        else if (!ZA_STRCMP(w, "swing"))
        {
            // (1: the data window's Swing pressed, its strike played from its start; 0: Stop Swing)
            if (v)
            {
                swingPlay();
            }
            else
            {
                st.swing.on = false;
            }
        }
        else if (!ZA_STRCMP(w, "offhand"))
        {
            // (the key's off-hand hold, agpose::OffMode: as the window's combo, undoable)
            const int c = agpose::code(st.pdKind, st.pdClass, st.pdPose, agpose::isStrike(st.pdPose) ? st.pdPhase : 0);
            agpose::Key k = agpose::value(c);
            pushPoseUndo(c);
            k.v[agpose::OffHand] = glm::vec3{static_cast<float>(za::clamp(v, 0, agpose::NumOffModes - 1)), 0.f, 0.f};
            agpose::set(c, k);
        }
    }
    const int code      = agpose::code(st.pdKind, st.pdClass, st.pdPose, agpose::isStrike(st.pdPose) ? st.pdPhase : 0);
    const agpose::Key k = agpose::value(code);
    Con_Printf(
        "rigstudio posekey %d (%s, %s, %s): R %.2f %.2f %.2f turn %.2f %.2f %.2f, L %.2f %.2f %.2f turn %.2f %.2f %.2f, "
        "elbows %.3f %.3f %.3f / %.3f %.3f %.3f, torso %.2f %.2f %.2f; subject %d %d\n",
        code,
        agpose::kindName(st.pdKind),
        agpose::className(st.pdClass),
        agpose::poseName(st.pdClass, st.pdPose),
        k.v[0].x,
        k.v[0].y,
        k.v[0].z,
        k.v[1].x,
        k.v[1].y,
        k.v[1].z,
        k.v[2].x,
        k.v[2].y,
        k.v[2].z,
        k.v[3].x,
        k.v[3].y,
        k.v[3].z,
        k.v[4].x,
        k.v[4].y,
        k.v[4].z,
        k.v[5].x,
        k.v[5].y,
        k.v[5].z,
        k.v[6].x,
        k.v[6].y,
        k.v[6].z,
        st.subjKind,
        st.subjClass);
    Con_Printf("rigstudio posekey %d: off hand %s, grip offset %.2f %.2f %.2f turn %.2f %.2f %.2f\n",
               code,
               agpose::offModeName(agpose::offModeOf(k.v[agpose::OffHand])),
               k.v[agpose::GripPos].x,
               k.v[agpose::GripPos].y,
               k.v[agpose::GripPos].z,
               k.v[agpose::GripTurn].x,
               k.v[agpose::GripTurn].y,
               k.v[agpose::GripTurn].z);
    if (st.subject > 0 && st.noteFrame >= 0 && host_framecount - st.noteFrame <= 5 && st.note.ent == st.subject)
    {
        // (the subject's off hand as drawn: its grip frame in the right weapon's frame; held on its second grip or not)
        const rigpose::Rigid& W  = st.note.placed.weapon[0];
        const rigpose::Rigid& H  = st.note.placed.hand[1];
        const glm::quat       iw = glm::inverse(glm::normalize(W.rot));
        const glm::vec3       p  = iw * (H.pos - W.pos);
        const glm::vec3       x  = iw * (glm::normalize(H.rot) * glm::vec3{1.f, 0.f, 0.f});
        const glm::vec3       z  = iw * (glm::normalize(H.rot) * glm::vec3{0.f, 0.f, 1.f});
        Con_Printf(
            "rigstudio posekey: off hand drawn in the gun's frame: at %.2f %.2f %.2f, x %.3f %.3f %.3f, z %.3f %.3f %.3f; "
            "second grip %s, cup %s\n",
            p.x,
            p.y,
            p.z,
            x.x,
            x.y,
            x.z,
            z.x,
            z.y,
            z.z,
            st.note.placed.held2 ? "held" : "not held",
            st.note.placed.cupped ? "on" : "off");
    }
    aglegs::Placed L;
    const bool     legs = st.subject > 0 && aglegs::placed(st.subject, L);
    Con_Printf("rigstudio posekey: the subject's legs %s (kneel %.2f, weight %.2f), legs layer %s\n",
               legs ? "placed" : "not placed",
               legs ? L.on : 0.f,
               legs ? L.w : 0.f,
               aglegs::enabled() ? "on" : "off");
}

// ---- Settling: the subject's drawn parts still for a few frames (the game's arms eased onto their targets) ----

struct Settle
{
    rigpose::Rigid last[5];
    bool           have{false};
    int            still{0};
    int            frames{0};
    bool           withOff{false}; // the off hand on its gun too (the Pose Keys test's grip offset steps)
};

constexpr int settleParts[5] = {0, 4, 6, 7, 12}; // the right weapon, the right elbow, the torso, the pelvis, the off hand on its gun

void settleReset(Settle& s)
{
    s = Settle{};
}

[[nodiscard]] bool noteNow()
{
    return st.subject > 0 && st.noteFrame >= 0 && host_framecount - st.noteFrame <= 5 && st.note.ent == st.subject;
}

// The angle between two turns, degrees: from their difference's axis part (atan2), not acos of their dot, which reads
// 0.056 degrees between a turn and itself when the dot rounds to 0.99999994 (the armed knight's shotgun in Pickup:
// never settled).
[[nodiscard]] float quatDeg(const glm::quat& a, const glm::quat& b)
{
    const glm::quat r = glm::inverse(glm::normalize(a)) * glm::normalize(b);
    return 2.f * za::atan2(glm::length(glm::vec3{r.x, r.y, r.z}), za::abs(r.w)) / deg;
}

// True once every shown part moved under 0.01 units and 0.05 degrees a frame for 8 frames (6 at least after the reset).
[[nodiscard]] bool settled(Settle& s)
{
    s.frames++;
    if (!noteNow())
    {
        s.have  = false;
        s.still = 0;
        return false;
    }
    bool still = s.have;
    for (int i = 0; i < (s.withOff ? 5 : 4); i++)
    {
        rigpose::Rigid f;
        if (!posePart(settleParts[i], f))
        {
            f = rigpose::Rigid{};
        }
        if (s.have)
        {
            const float d = glm::length(f.pos - s.last[i].pos);
            still         = still && d < 0.01f && quatDeg(f.rot, s.last[i].rot) < 0.05f;
        }
        s.last[i] = f;
    }
    s.have  = true;
    s.still = still ? s.still + 1 : 0;
    return s.frames >= 6 && s.still >= 8;
}

// vr_rigstudio_test_aim: the subject (the shotgun grunt) in its shoot animation, aiming off, then at a target level
// ahead (the default), high to its left and low to its right; each settled, its weapon's line against the way to the
// target measured (its barrel's line from butt to muzzle against the way from its muzzle to the target: within 8
// degrees; its entity's forward, drawn and as the server placed it, printed), a screenshot taken. The verdict ends it.
struct AimCase
{
    const char* name;
    bool        on;
    glm::vec3   rel; // forward, left, up from the subject's origin (all 0: Reset)
};
constexpr AimCase aimCases[] = {
    {"aim off (carried, as before)", false, {0.f, 0.f, 0.f}},
    {"level ahead (the default)", true, {0.f, 0.f, 0.f}},
    {"high left", true, {200.f, 70.f, 110.f}},
    {"low right", true, {200.f, -70.f, -45.f}},
};
constexpr int aimCaseCount = static_cast<int>(sizeof(aimCases) / sizeof(aimCases[0]));

struct AimTest
{
    int    step{-1};
    bool   ready{false}; // the subject standing, its animation picked, the camera placed
    char   anim[32]{"shoot"};
    float  frame{1.f};
    int    phase{0};
    int    passed{0}, failed{0};
    Settle settle;
    int    shotWait{0};
};
AimTest atest;

void aimCaseStart()
{
    const AimCase& c = aimCases[atest.step];
    st.aim.on        = c.on;
    if (c.rel == glm::vec3{0.f})
    {
        resetAim();
    }
    else
    {
        Cbuf_AddText(va("vr_rigstudio_aim rel %g %g %g\n", c.rel.x, c.rel.y, c.rel.z));
    }
    settleReset(atest.settle);
    atest.phase = 0;
}

void aimTestTick()
{
    if (atest.step < 0 || !st.open)
    {
        return;
    }
    if (!atest.ready)
    {
        if (!st.model || !noteNow())
        {
            return; // (the room and its subject still coming)
        }
        for (int i = 0; i < groups.n; i++)
        {
            if (!q_strcasecmp(groups.g[i].name, atest.anim))
            {
                st.source = Source::Anim;
                st.group  = i;
            }
        }
        st.playing = false;
        setFrame(atest.frame);
        // (the camera at its left side, a little in front, looking across at it and the way it aims)
        const float y = st.stageYaw * deg;
        st.cam.focus  = st.stage + glm::vec3{za::cos(y), za::sin(y), 0.f} * 80.f + glm::vec3{0.f, 0.f, 40.f};
        st.cam.yaw    = st.stageYaw + 118.f;
        st.cam.pitch  = 0.f;
        st.cam.dist   = 210.f;
        st.showTools = st.showOutliner = st.showProps = st.showTimeline = st.showSequence = st.showPoseData = false;
        atest.ready                                                                                         = true;
        aimCaseStart();
        return;
    }
    if (atest.phase == 0)
    {
        if (!settled(atest.settle))
        {
            if (atest.settle.frames > 600)
            {
                Con_Printf("rigstudio aim %d: FAIL timed out (never settled)\n", atest.step + 1);
                atest.failed++;
                atest.phase = 2;
            }
            return;
        }
        const AimCase&   c = aimCases[atest.step];
        const AimReading r = readAim();
        // (within 8 degrees: the game's own aim, the gun Aim key's turn and the arms' solve included; off: the carry)
        const bool ok = !c.on || (r.barrelOk && r.serverOk && r.barrel < 8.f);
        (ok ? atest.passed : atest.failed)++;
        Con_Printf(
            "rigstudio aim %d: %s: target %.1f %.1f %.1f; its barrel off it %.2f deg (barrel pitch %.1f, the "
            "target's %.1f); its entity's forward off it: drawn %.2f deg, server %.2f deg: %s\n",
            atest.step + 1,
            c.name,
            st.aim.at.x,
            st.aim.at.y,
            st.aim.at.z,
            r.barrel,
            r.barrelPitch,
            r.wantPitch,
            r.drawn,
            r.server,
            ok ? "PASS" : "FAIL");
        Cbuf_AddText("screenshot\n");
        atest.phase    = 1;
        atest.shotWait = 0;
        return;
    }
    if (atest.phase == 1 && ++atest.shotWait < 2)
    {
        return; // (the screenshot taken first, of this case)
    }
    atest.step++;
    if (atest.step >= aimCaseCount)
    {
        qvr::testkit::verdict("rigstudio aim", atest.passed, atest.failed);
        atest.step = -1;
        return;
    }
    aimCaseStart();
}

// vr_rigstudio_test_aim [animation] [frame] (default shoot 1): run once the studio is open (it waits for its subject).
void testAim_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio aim: the studio is not open\n");
        return;
    }
    atest      = AimTest{};
    atest.step = 0;
    if (Cmd_Argc() > 1)
    {
        q_strlcpy(atest.anim, Cmd_Argv(1), sizeof(atest.anim));
    }
    atest.frame = Cmd_Argc() > 2 ? Q_atof(Cmd_Argv(2)) : 1.f;
}

// vr_rigstudio_test_posekeys: the Pose Keys tool on the subject (the shotgun grunt, Aim): each part dragged by the mock
// mouse on its handle by a known amount (the right weapon along its key's x and round its z, the right elbow out, the
// torso round its z; in Pickup the pelvis down): the key's values changed by that (its space), the drawn part moved or
// turned by it, then undone: the key exactly as it was, the part back. Screenshots before and after the weapon's move.
struct PkStep
{
    const char* name;
    int         part;   // posestudio's numbers
    int         axis;   // 0..2 an arrow, 20..22 a ring
    float       amount; // units or degrees
    int         pose;   // agpose::Pose
};
constexpr PkStep pkSteps[] = {
    // (the off hand's first: the subject as it stands; a grip moved out of reach slides back, measured)
    {"left hand: grip offset, back 2 (the gun's -x: his Aim holds the fore-end at the arm's reach)", 12, 0, -2.f, agpose::Aim},
    {"left hand: grip offset, rolled 15 deg (the gun's x)", 12, 20, 15.f, agpose::Aim},
    {"right weapon, forward 4", 0, 0, 4.f, agpose::Aim},
    {"right weapon, turned 20 deg left (z)", 0, 22, 20.f, agpose::Aim},
    // (out, not down: Aim's elbow hangs at the bottom of its round about the shoulder-to-wrist line, so down only
    // lengthened its way and moved nothing; out to its right is along that round: ROUND26 "godfallout")
    {"right elbow, out 4 (its right)", 4, 1, -4.f, agpose::Aim},
    {"torso, turned 15 deg left (z)", 6, 22, 15.f, agpose::Aim},
    {"pelvis, down 3 (Pickup)", 7, 2, -3.f, agpose::Pickup},
};
constexpr int pkStepCount = static_cast<int>(sizeof(pkSteps) / sizeof(pkSteps[0]));

struct PkTest
{
    int            step{-1};
    int            phase{0};
    int            passed{0}, failed{0};
    Settle         settle;
    int            code{-1};
    agpose::Key    key0;
    rigpose::Rigid part0;
    rigpose::Rigid placed0, target0; // the right weapon as drawn and its target (model space) before
    float          slid0{0.f};       // the off hand slid back along its gun before (out of reach)
    int            wait{0};
};
PkTest ptest;

[[nodiscard]] glm::quat rotOf(const glm::vec3& r)
{
    const float a = glm::length(r);
    return a < 1e-5f ? glm::quat{1.f, 0.f, 0.f, 0.f} : glm::angleAxis(a * deg, r / a);
}

void pkFail(const char* why)
{
    Con_Printf("rigstudio posekeys %d: %s: FAIL %s\n", ptest.step + 1, pkSteps[ptest.step].name, why);
    ptest.failed++;
    ptest.phase = 9;
}

void pkTestTick()
{
    if (ptest.step < 0 || !st.open)
    {
        return;
    }
    if (ptest.phase == -1)
    {
        if (!st.model || !noteNow())
        {
            return; // (the room and its subject still coming)
        }
        // (the camera before it and to its left, near: the parts' handles clear of the windows)
        const float y = st.stageYaw * deg;
        st.cam.focus  = st.stage + glm::vec3{za::cos(y), za::sin(y), 0.f} * 4.f + glm::vec3{0.f, 0.f, 30.f};
        st.cam.yaw    = st.stageYaw + 180.f - 35.f;
        st.cam.pitch  = 12.f;
        st.cam.dist   = 85.f;
        st.showTools = st.showOutliner = st.showProps = st.showTimeline = st.showSequence = st.showPoseData = false;
        ptest.phase                                                                                         = 0;
        return;
    }
    const PkStep& s      = pkSteps[ptest.step];
    ptest.settle.withOff = s.part == 12;
    switch (ptest.phase)
    {
        case 0: // held in its pose, settled: the key and the part as they are
        {
            rigpose::Rigid shownNow;
            if (!posePart(s.part, shownNow))
            {
                // (its part not there yet: the pose's change still on its way, the Pickup's kneel coming)
                ptest.settle.still = 0;
                if (++ptest.settle.frames > 600)
                {
                    pkFail("its part never shown");
                }
                return;
            }
            if (!settled(ptest.settle))
            {
                if (ptest.settle.frames > 600)
                {
                    pkFail("timed out (never settled)");
                }
                return;
            }
            ptest.code = s.part == 7
                             ? agpose::legCode(st.pdKind, agpose::Pickup)
                             : agpose::code(st.pdKind, st.pdClass, st.pdPose, agpose::isStrike(st.pdPose) ? st.pdPhase : 0);
            ptest.key0 = agpose::value(ptest.code);
            if (!posePart(s.part, ptest.part0))
            {
                pkFail("its part not shown");
                return;
            }
            ptest.placed0 = st.note.placed.weapon[0];
            ptest.target0 = st.note.t.weapon[0];
            ptest.slid0   = st.note.placed.slid;
            if ((s.part == 0 || s.part == 12) && s.axis == 0)
            {
                Cbuf_AddText("screenshot\n"); // (before: the grip offset's, the weapon's move)
            }
            ptest.wait  = 0;
            ptest.phase = 1;
            return;
        }
        case 1: // the drag queued (a frame after the screenshot)
            if (++ptest.wait < 2)
            {
                return;
            }
            if (!mockDrag(2, s.part, s.axis, s.amount))
            {
                pkFail("no such handle shown");
                return;
            }
            ptest.wait  = 0;
            ptest.phase = 2;
            return;
        case 2: // the drag done: settled again
            if (mockBusy() || st.dragging)
            {
                if (++ptest.wait > 200)
                {
                    pkFail("the drag never ended");
                }
                return;
            }
            settleReset(ptest.settle);
            ptest.phase = 3;
            return;
        case 3:
        {
            if (!settled(ptest.settle))
            {
                if (ptest.settle.frames > 600)
                {
                    pkFail("timed out after the drag");
                }
                return;
            }
            const agpose::Key k = agpose::value(ptest.code);
            rigpose::Rigid    now;
            (void)posePart(s.part, now);
            const glm::quat body = bodyTurn();
            glm::vec3       axisB{0.f};
            axisB[s.axis % 20 % 3] = 1.f;
            bool ok                = true;
            char text[400];
            if (s.part == 0 && s.axis < 3)
            {
                // its place: the drag's move plus where it was drawn from its target (the mapping's: let go where it is)
                const glm::vec3 want  = axisB * s.amount + (ptest.placed0.pos - ptest.target0.pos);
                const glm::vec3 got   = k.v[agpose::RPos] - ptest.key0.v[agpose::RPos];
                const glm::vec3 moved = glm::inverse(body) * (now.pos - ptest.part0.pos);
                ok = glm::length(got - want) < 0.3f && za::abs(glm::dot(moved, axisB) - s.amount) < 1.f;
                q_snprintf(text,
                           sizeof(text),
                           "key RPos +%.2f %.2f %.2f (asked %.2f %.2f %.2f), drawn moved %.2f %.2f %.2f",
                           got.x,
                           got.y,
                           got.z,
                           want.x,
                           want.y,
                           want.z,
                           moved.x,
                           moved.y,
                           moved.z);
            }
            else if (s.part == 0)
            {
                const glm::quat R      = glm::angleAxis(s.amount * deg, axisB);
                const glm::quat want   = R * ptest.placed0.rot * glm::inverse(ptest.target0.rot) *
                                         rotOf(ptest.key0.v[agpose::RTurn]);
                const float     off    = quatDeg(rotOf(k.v[agpose::RTurn]), want);
                const float     turned = quatDeg(now.rot, ptest.part0.rot);
                ok                     = off < 0.5f && za::abs(turned - s.amount) < 3.f;
                q_snprintf(text,
                           sizeof(text),
                           "key RTurn %.2f %.2f %.2f (off the asked %.2f deg), drawn turned %.2f deg",
                           k.v[agpose::RTurn].x,
                           k.v[agpose::RTurn].y,
                           k.v[agpose::RTurn].z,
                           off,
                           turned);
            }
            else if (s.part == 4)
            {
                const glm::vec3 got   = k.v[agpose::ElbowR] - ptest.key0.v[agpose::ElbowR];
                const glm::vec3 moved = glm::inverse(body) * (now.pos - ptest.part0.pos);
                ok                    = glm::length(got) > 0.05f && glm::dot(moved, axisB) * s.amount > 0.5f;
                q_snprintf(text,
                           sizeof(text),
                           "key ElbowR +%.3f %.3f %.3f, drawn elbow moved %.2f %.2f %.2f",
                           got.x,
                           got.y,
                           got.z,
                           moved.x,
                           moved.y,
                           moved.z);
            }
            else if (s.part == 6)
            {
                const glm::vec3 got = k.v[agpose::Torso] - ptest.key0.v[agpose::Torso];
                const glm::vec3 f0 = ptest.part0.rot * glm::vec3{1.f, 0.f, 0.f}, f1 = now.rot * glm::vec3{1.f, 0.f, 0.f};
                const float yaw = (za::atan2(f1.y, f1.x) - za::atan2(f0.y, f0.x)) / deg;
                ok              = za::abs(got.x - s.amount) < 0.5f && za::abs(got.y) < 0.5f && za::abs(got.z) < 0.5f &&
                                  za::abs(yaw - s.amount) < 3.f;
                q_snprintf(text, sizeof(text), "key Torso +%.2f %.2f %.2f, drawn chest turned %.2f deg", got.x, got.y, got.z, yaw);
            }
            else if (s.part == 12)
            {
                // The off hand's grip offset (the gun's frame): the key's GripPos / GripTurn by the drag, the drawn off
                // hand's grip frame moved / turned by it in the gun's frame
                const glm::quat W      = glm::normalize(body * glm::normalize(ptest.placed0.rot));
                const glm::vec3 gp     = k.v[agpose::GripPos] - ptest.key0.v[agpose::GripPos];
                const glm::vec3 moved  = glm::inverse(W) * (now.pos - ptest.part0.pos);
                const glm::quat rel    = glm::normalize(glm::inverse(W) * now.rot * glm::inverse(ptest.part0.rot) * W);
                const float     turned = quatDeg(rel, glm::quat{1.f, 0.f, 0.f, 0.f});
                const glm::vec3 ax = glm::length(glm::vec3{rel.x, rel.y, rel.z}) > 1e-5f
                                         ? glm::normalize(glm::vec3{rel.x, rel.y, rel.z}) * (rel.w < 0.f ? -1.f : 1.f)
                                         : glm::vec3{0.f};
                // (a grip out of the arm's reach slides back along the gun, a unit at a time: that slide's change taken off)
                const float     slide = st.note.placed.slid - ptest.slid0;
                const glm::vec3 slideV{-slide, 0.f, 0.f};
                if (s.axis < 3)
                {
                    ok = glm::length(gp - axisB * s.amount) < 0.3f && glm::length(moved - (gp + slideV)) < 0.1f &&
                         turned < 0.5f;
                    q_snprintf(text,
                               sizeof(text),
                               "key GripPos +%.2f %.2f %.2f, drawn off hand moved %.2f %.2f %.2f (the gun's frame; slid back %.1f more), turned %.2f deg",
                               gp.x,
                               gp.y,
                               gp.z,
                               moved.x,
                               moved.y,
                               moved.z,
                               slide,
                               turned);
                }
                else
                {
                    const float off = quatDeg(rotOf(k.v[agpose::GripTurn]),
                                              glm::angleAxis(s.amount * deg, axisB) * rotOf(ptest.key0.v[agpose::GripTurn]));
                    ok = off < 0.5f && za::abs(turned - s.amount) < 1.f && glm::dot(ax, axisB) > 0.98f &&
                         glm::length(moved - slideV) < 0.25f;
                    q_snprintf(text,
                               sizeof(text),
                               "key GripTurn %.2f %.2f %.2f (off the asked %.2f deg), drawn off hand turned %.2f deg about %.2f %.2f %.2f (the gun's frame), moved %.2f (slid back %.1f more)",
                               k.v[agpose::GripTurn].x,
                               k.v[agpose::GripTurn].y,
                               k.v[agpose::GripTurn].z,
                               off,
                               turned,
                               ax.x,
                               ax.y,
                               ax.z,
                               glm::length(moved),
                               slide);
                }
            }
            else
            {
                const glm::vec3 got   = k.v[agpose::LegPelvis] - ptest.key0.v[agpose::LegPelvis];
                const glm::vec3 moved = glm::inverse(body) * (now.pos - ptest.part0.pos);
                ok = za::abs(got.z - s.amount) < 0.3f && za::abs(got.x) < 0.3f && za::abs(got.y) < 0.3f &&
                     za::abs(moved.z - s.amount) < 1.f;
                q_snprintf(text,
                           sizeof(text),
                           "key LegPelvis +%.2f %.2f %.2f, drawn pelvis moved %.2f %.2f %.2f",
                           got.x,
                           got.y,
                           got.z,
                           moved.x,
                           moved.y,
                           moved.z);
            }
            Con_Printf("rigstudio posekeys %d: %s: %s: %s\n", ptest.step + 1, s.name, text, ok ? "PASS" : "FAIL");
            (ok ? ptest.passed : ptest.failed)++;
            if ((s.part == 0 || s.part == 12) && s.axis == 0)
            {
                Cbuf_AddText("screenshot\n"); // (after: the grip offset's, the weapon's move)
            }
            ptest.wait  = 0;
            ptest.phase = 4;
            return;
        }
        case 4: // undone (a frame after the screenshot): the key exactly as it was, the part back
            if (++ptest.wait < 2)
            {
                return;
            }
            undo();
            settleReset(ptest.settle);
            ptest.phase = 5;
            return;
        case 5:
        {
            if (!settled(ptest.settle))
            {
                if (ptest.settle.frames > 600)
                {
                    pkFail("timed out after the undo");
                }
                return;
            }
            const agpose::Key k = agpose::value(ptest.code);
            rigpose::Rigid    now;
            (void)posePart(s.part, now);
            const bool  exact = !ZA_MEMCMP(&k, &ptest.key0, sizeof(k));
            const float back = glm::length(now.pos - ptest.part0.pos), turned = quatDeg(now.rot, ptest.part0.rot);
            const bool  ok = exact && back < 0.2f && turned < 0.5f;
            Con_Printf("rigstudio posekeys %d: %s: undone: the key %s, the part %.3f units, %.2f deg from before: %s\n",
                       ptest.step + 1,
                       s.name,
                       exact ? "exactly as it was" : "CHANGED",
                       back,
                       turned,
                       ok ? "PASS" : "FAIL");
            (ok ? ptest.passed : ptest.failed)++;
            ptest.phase = 9;
            return;
        }
        default:
            break;
    }
    // The next step
    ptest.step++;
    if (ptest.step >= pkStepCount)
    {
        qvr::testkit::verdict("rigstudio posekeys", ptest.passed, ptest.failed);
        ptest.step = -1;
        return;
    }
    st.pdPose = pkSteps[ptest.step].pose;
    settleReset(ptest.settle);
    ptest.phase = 0;
}

void testPoseKeys_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio posekeys: the studio is not open (flat-screen only: -flatscreenmode)\n");
        qvr::testkit::verdict("rigstudio posekeys", 0, 1); // (a verdict, so the run ends on it, not its timeout)
        return;
    }
    st.tool         = Tool::PoseKeys;
    st.pdFollow     = true;
    st.aim.selected = false;
    ptest           = PkTest{};
    ptest.step      = 0;
    ptest.phase     = -1; // (waits for its subject)
    st.pdPose       = pkSteps[0].pose;
    settleReset(ptest.settle);
}

// vr_rigstudio_test_offhand [mode]: the off hand's per-pose hold (agpose::OffHand) on the subject (a pistol; open the
// studio with one: vr_rigstudio monster_vr_grunt 29): its Run key's Off Hand set to `mode` (default 2 Free), held in
// Run, then Aim, then Run again: in Run free its off hand off the gun (not held, no cup, 4 units at least from where it
// holds it), in Aim on it; each change's off hand followed every frame in its chest's space: the time it moves (from
// the change to its last step over 0.02 units) and its largest step a frame (a snap: about the whole way in one frame).
// The key put back after (exactly). Screenshots in Run and in Aim. Ends on "rigstudio offhand: N passed, M failed".
struct OffTest
{
    int phase{-1}; // -1 off; 0 waits for the subject; 1 Run (settling); 2 Aim (followed); 3 Run (followed); 4 done
    int mode{agpose::OffFree};
    int code{-1};
    agpose::Key key0;
    int         frames{0}, still{0}, lastMove{0};
    bool        have{false};
    glm::vec3   last{0.f}, from{0.f};
    float       most{0.f};
    int         passed{0}, failed{0};
};
OffTest otest;

// The subject's off hand's grip point in its chest's space (model units), on the gun or not.
[[nodiscard]] glm::vec3 offHandInChest(bool& onGun)
{
    const rigpose::Rigid& C = st.note.placed.chest;
    onGun                   = st.note.placed.held2 || st.note.placed.cupped;
    return glm::inverse(glm::normalize(C.rot)) * (st.note.placed.hand[1].pos - C.pos);
}

// The off hand's distance from the gun's grip it would hold (its second grip as placed, else the cup under the right hand).
[[nodiscard]] float offHandFromGun()
{
    const rigpose::Rigid& W    = st.note.placed.weapon[0];
    const glm::vec3       grip = st.note.t.second && !st.note.placed.cupped ? rigpose::apply(W, st.note.t.secondAt.pos)
                                                                            : st.note.placed.hand[0].pos;
    return glm::length(st.note.placed.hand[1].pos - grip);
}

void otCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio offhand: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    (ok ? otest.passed : otest.failed)++;
}

void otFollowBegin(int pose)
{
    st.pdPose    = pose;
    otest.frames = otest.still = otest.lastMove = 0;
    otest.most                                  = 0.f;
    otest.have                                  = false;
}

// A change followed a frame; true once its off hand has been still for 12 frames (or timed out: 600 frames).
[[nodiscard]] bool otFollow(bool& onGun)
{
    otest.frames++;
    const glm::vec3 p = offHandInChest(onGun);
    if (otest.have)
    {
        const float step = glm::length(p - otest.last);
        otest.most       = za::max(otest.most, step);
        if (step > 0.02f)
        {
            otest.lastMove = otest.frames;
            otest.still    = 0;
        }
        else
        {
            otest.still++;
        }
    }
    else
    {
        otest.from = p;
    }
    otest.last = p;
    otest.have = true;
    return (otest.frames > 10 && otest.still >= 12) || otest.frames > 600;
}

void offTestTick()
{
    if (otest.phase < 0 || !st.open)
    {
        return;
    }
    if (otest.phase == 0)
    {
        if (!noteNow() || !agpose::isGunCategory(st.subjClass))
        {
            if (++otest.frames > 900)
            {
                otCheck("subject",
                        false,
                        "no single gun subject (open it with one: vr_rigstudio monster_vr_grunt 29, the nail pistol)");
                otest.phase = 4;
            }
            return;
        }
        if (st.tool != Tool::PoseKeys || st.lastTool != Tool::PoseKeys)
        {
            // (the tool taken first: entering it holds the subject in the pose it is in, Aim; Run asked after)
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            return;
        }
        otest.code           = agpose::code(st.subjKind, st.subjClass, agpose::Run, 0);
        otest.key0           = agpose::value(otest.code);
        agpose::Key k        = otest.key0;
        k.v[agpose::OffHand] = glm::vec3{static_cast<float>(otest.mode), 0.f, 0.f};
        agpose::set(otest.code, k);
        otFollowBegin(agpose::Run);
        otest.phase = 1;
        return;
    }
    bool onGun = false;
    if (!noteNow() || !otFollow(onGun))
    {
        return;
    }
    char        text[300];
    const float t   = static_cast<float>(otest.lastMove) / 72.f;
    const float way = glm::length(otest.last - otest.from);
    if (otest.phase == 1 || otest.phase == 3)
    {
        const float off  = offHandFromGun();
        const bool  free = otest.mode == agpose::OffFree;
        if (otest.phase == 3)
        {
            q_snprintf(text,
                       sizeof(text),
                       "moved %.2f units over %.3f s, its largest step %.3f units a frame (%.1f units/s)",
                       way,
                       t,
                       otest.most,
                       otest.most * 72.f);
            otCheck("Aim -> Run: the off hand eased off the gun",
                    !free || (t >= 0.15f && t <= 1.2f && otest.most <= za::max(0.5f, way / 5.f)),
                    text);
        }
        q_snprintf(text,
                   sizeof(text),
                   "second grip %s, cup %s, %.2f units from the grip",
                   st.note.placed.held2 ? "held" : "not held",
                   st.note.placed.cupped ? "on" : "off",
                   off);
        otCheck(otest.phase == 1 ? "Run: the off hand" : "Run again: the off hand",
                free                           ? (!onGun && off >= 4.f)
                : otest.mode == agpose::OffGun ? onGun
                                               : true,
                text);
        Cbuf_AddText("screenshot\n");
        if (otest.phase == 1)
        {
            otFollowBegin(agpose::Aim);
            otest.phase = 2;
            return;
        }
        agpose::set(otest.code, otest.key0);
        const agpose::Key k = agpose::value(otest.code);
        otCheck("the key put back", !ZA_MEMCMP(&k, &otest.key0, sizeof(k)), "Run's key as it was");
        qvr::testkit::verdict("rigstudio offhand", otest.passed, otest.failed);
        otest.phase = -1;
        return;
    }
    // (phase 2: Aim)
    q_snprintf(text,
               sizeof(text),
               "moved %.2f units over %.3f s, its largest step %.3f units a frame (%.1f units/s); second grip %s, cup %s",
               way,
               t,
               otest.most,
               otest.most * 72.f,
               st.note.placed.held2 ? "held" : "not held",
               st.note.placed.cupped ? "on" : "off");
    otCheck("Run -> Aim: the off hand eased onto the gun",
            onGun && (otest.mode != agpose::OffFree || (t >= 0.15f && t <= 1.2f && otest.most <= za::max(0.5f, way / 5.f))),
            text);
    Cbuf_AddText("screenshot\n");
    otFollowBegin(agpose::Run);
    otest.phase = 3;
}

// vr_rigstudio_test_offmodes (open the studio with a single gun: vr_rigstudio monster_vr_grunt 4, the shotgun): every
// held pose of the subject's class that decides the off hand (Carry, Aim, Run, Pickup, the Shove's push) with its key's
// Off Hand set to Auto, On the Gun, Free in turn, each settled (still 12 frames): On the Gun on it (its second grip
// held or cupping), Free off it (4 units at least from its grip, and 4 from where On the Gun held it). Then saved and
// reloaded: the keys' text (vr_agrunt_poses) with Carry's Free, then with Carry's On the Gun, each taken away (the keys
// as before the test) and read back: the mode read back and the hand again off (on) the gun. Every key and the text put
// back exactly. Ends on "rigstudio offmodes: N passed, M failed".
// vr_rigstudio_test_xbowelbow (xbowelbow; open the studio on AD's crossbow knight first: vr_rigstudio
// monster_vr_dcrossbow): its Aim key held, the right elbow's height over its shoulder on the chest's up measured once
// still (12 frames under 0.02 units, at most 600): with the key as shipped (his pole pushed down), with its right
// elbow pole cleared, with vr_agarms_arm_radius 0 (the radius as before: the elbow held up whatever the pole), and as
// shipped again. The elbow well below the shoulder and near its pole, lower than with no pole, higher with the old
// radius; the key and the setting put back exactly. Screenshots as shipped and with the old radius. Ends on
// "rigstudio xbowelbow: N passed, M failed".
struct ElbowTest
{
    int         phase{-1}; // -1 off; 0 waits for the subject; 1..4 the steps (settling); 5 done
    int         code{-1};
    agpose::Key key0;
    float       radius0{1.f};
    int         frames{0}, still{0};
    bool        have{false};
    glm::vec3   last{0.f};
    float       up[4]{}, off[4]{};
    int         passed{0}, failed{0};
};
ElbowTest etest; // seat-shared: a flat-screen studio test (the studio opens in no seat but the first)

// The subject's right elbow over its shoulder in its chest's space (model units).
[[nodiscard]] glm::vec3 rightElbowInChest()
{
    const agarms::Placed& P = st.note.placed;
    return glm::inverse(glm::normalize(P.chest.rot)) * (P.elbow[0] - P.shoulder[0]);
}

void etCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio xbowelbow: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    (ok ? etest.passed : etest.failed)++;
}

// Step `i`'s settings: 1 the key as shipped, 2 its right elbow pole cleared, 3 the old radius, 4 as shipped again.
void etBegin(int i)
{
    agpose::Key k = etest.key0;
    if (i == 2)
    {
        k.v[agpose::ElbowR] = glm::vec3{0.f};
    }
    agpose::set(etest.code, k);
    Cvar_SetValueQuick(&vr_agarms_arm_radius, i == 3 ? 0.f : etest.radius0);
    etest.phase  = i;
    etest.frames = etest.still = 0;
    etest.have                 = false;
}

void elbowTestTick()
{
    if (etest.phase < 0 || !st.open)
    {
        return;
    }
    if (etest.phase == 0)
    {
        if (!noteNow() || st.subjKind != agpose::adCrossbow || !agpose::isGunCategory(st.subjClass))
        {
            if (++etest.frames > 900)
            {
                etCheck("subject", false, "no crossbow knight with a gun (open it: vr_rigstudio monster_vr_dcrossbow)");
                qvr::testkit::verdict("rigstudio xbowelbow", etest.passed, etest.failed);
                etest.phase = -1;
            }
            return;
        }
        if (st.tool != Tool::PoseKeys || st.lastTool != Tool::PoseKeys || !st.aim.on)
        {
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.on       = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            return;
        }
        etest.code    = agpose::code(st.subjKind, st.subjClass, agpose::Aim, 0);
        etest.key0    = agpose::value(etest.code);
        etest.radius0 = vr_agarms_arm_radius.value;
        etBegin(1);
        return;
    }
    if (!noteNow())
    {
        return;
    }
    const glm::vec3 p = rightElbowInChest();
    etest.frames++;
    etest.still = etest.have && glm::length(p - etest.last) <= 0.02f ? etest.still + 1 : 0;
    etest.last  = p;
    etest.have  = true;
    if (etest.still < 12 && etest.frames <= 600)
    {
        return;
    }
    const int i  = etest.phase - 1;
    etest.up[i]  = p.z;
    etest.off[i] = st.note.placed.poleOff[0];
    char text[300];
    q_snprintf(text,
               sizeof(text),
               "right elbow %.2f units over its shoulder, %.0f deg off its pole, still after %d frames",
               etest.up[i],
               etest.off[i],
               etest.frames);
    const char* names[4] = {"as shipped", "no elbow pole", "the old radius (vr_agarms_arm_radius 0)", "as shipped again"};
    etCheck(names[i], etest.frames <= 600, text);
    if (etest.phase == 1 || etest.phase == 3)
    {
        Cbuf_AddText("screenshot\n");
    }
    if (etest.phase < 4)
    {
        etBegin(etest.phase + 1);
        return;
    }
    q_snprintf(text, sizeof(text), "%.2f units over it, %.0f deg off its pole", etest.up[0], etest.off[0]);
    etCheck("as shipped: the elbow well below the shoulder, near its pole", etest.up[0] < -4.f && etest.off[0] < 60.f, text);
    q_snprintf(text, sizeof(text), "%.2f with it, %.2f without", etest.up[0], etest.up[1]);
    etCheck("the key's pole brings the elbow down", etest.up[0] < etest.up[1] - 1.5f, text);
    q_snprintf(text, sizeof(text), "%.2f with the old radius, %.2f now", etest.up[2], etest.up[0]);
    etCheck("the old radius held it up (what was fixed)", etest.up[2] > etest.up[0] + 3.f, text);
    q_snprintf(text, sizeof(text), "%.2f then %.2f", etest.up[0], etest.up[3]);
    etCheck("as shipped again: where it was", za::abs(etest.up[3] - etest.up[0]) < 0.1f, text);
    agpose::set(etest.code, etest.key0);
    Cvar_SetValueQuick(&vr_agarms_arm_radius, etest.radius0);
    const agpose::Key k = agpose::value(etest.code);
    etCheck("the key and the setting put back",
            !ZA_MEMCMP(&k, &etest.key0, sizeof(k)) && vr_agarms_arm_radius.value == etest.radius0,
            "Aim's key and vr_agarms_arm_radius as they were");
    qvr::testkit::verdict("rigstudio xbowelbow", etest.passed, etest.failed);
    etest.phase = -1;
}

void testElbow_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio xbowelbow: the studio is not open (flat-screen only: -flatscreenmode)\n");
        qvr::testkit::verdict("rigstudio xbowelbow", 0, 1);
        return;
    }
    etest       = ElbowTest{};
    etest.phase = 0;
}

// vr_rigstudio_test_armradius (armradius; any armed subject: vr_rigstudio monster_vr_enforcer): what
// vr_agarms_arm_radius moves on the subject: held in its Aim key then its Carry key (those its class has), each with
// the setting 1 (AD's knights' upper arm radius corrected only) then 2 (every kind's: the default since armradius),
// both arms' elbows measured once still (12 frames under 0.02 units, at most 600): each elbow over its shoulder in the
// chest's space (x forward, y left, z up), off its pole, its hand's reach miss, the torso clearance and the IK stretch;
// a screenshot at each. Then each pose's change per arm (1 -> 2). The keys and the setting put back exactly. Ends on
// "rigstudio armradius: N passed, M failed". `vr_rigstudio_test_armradius <r>`: setting r only (Aim, Carry): the elbow
// keeps a cost for leaving its last place, so a change of setting with the pose held can leave it where it was; set
// vr_agarms_arm_radius before opening the studio and compare two runs for what each setting alone gives.
//
// vr_rigstudio_test_skinretry (skinretry) is the same with vr_agarms_skin_retry 0 (the natural solve's skin retry as
// before: its skin's cost lost) then 1 (it counts), `<v>` (0 or 1) that setting alone; each step also prints each
// arm's hand (chest space) and how many of its settling frames fired the retry and took its elbow; ends on
// "rigstudio skinretry: N passed, M failed".
struct ArmRadiusTest
{
    int         phase{-1}; // -1 off; 0 waits for the subject; 1 a step settling
    int         only{-1};  // (a setting's value: that alone; -1 both)
    const char* name{"armradius"};
    cvar_t*     var{&vr_agarms_arm_radius};
    int         val0{1}; // (the settings compared: val0 then val0 + 1)
    int         step{0}, steps{0};
    int         pose[4]{}, radius[4]{};
    glm::vec3   hand[4][2]{};
    int         fired[4][2]{}, taken[4][2]{};
    int         code[2]{-1, -1};
    agpose::Key key0[2];
    float       radius0{2.f};
    int         frames{0}, still{0};
    bool        have{false};
    glm::vec3   last[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3   elbow[4][2]{};
    float       pole[4][2]{};
    int         passed{0}, failed{0};
};
ArmRadiusTest artest; // seat-shared: a flat-screen studio test (the studio opens in no seat but the first)

void arCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio %s: %s: %s: %s\n", artest.name, what, text, ok ? "PASS" : "FAIL");
    (ok ? artest.passed : artest.failed)++;
}

void arVerdict()
{
    char tag[48];
    q_snprintf(tag, sizeof(tag), "rigstudio %s", artest.name);
    qvr::testkit::verdict(tag, artest.passed, artest.failed);
    artest.phase = -1;
}

[[nodiscard]] glm::vec3 elbowInChest(int s)
{
    const agarms::Placed& P = st.note.placed;
    return glm::inverse(glm::normalize(P.chest.rot)) * (P.elbow[s] - P.shoulder[s]);
}

void arBegin(int i)
{
    st.pdPose = artest.pose[i];
    Cvar_SetValueQuick(artest.var, static_cast<float>(artest.radius[i]));
    artest.step   = i;
    artest.phase  = 1;
    artest.frames = artest.still = 0;
    artest.have                  = false;
}

void armRadiusTestTick()
{
    if (artest.phase < 0 || !st.open)
    {
        return;
    }
    if (artest.phase == 0)
    {
        if (!noteNow() || st.subjKind < 0 || st.subjClass < 0)
        {
            if (++artest.frames > 900)
            {
                arCheck("subject", false, "no armed subject");
                arVerdict();
            }
            return;
        }
        if (st.tool != Tool::PoseKeys || st.lastTool != Tool::PoseKeys || !st.aim.on)
        {
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.on       = true;
            st.aim.selected = false;
            st.pdPose       = agpose::Aim;
            return;
        }
        int       poses[agpose::NumPoses];
        const int np      = agpose::posesOf(st.subjClass, poses, agpose::NumPoses);
        const int want[2] = {agpose::Aim, agpose::Carry};
        artest.steps      = 0;
        for (int w = 0; w < 2; w++)
        {
            bool has = false;
            for (int i = 0; i < np; i++)
            {
                has = has || poses[i] == want[w];
            }
            artest.code[w] = has ? agpose::code(st.subjKind, st.subjClass, want[w], 0) : -1;
            if (has)
            {
                artest.key0[w] = agpose::value(artest.code[w]);
                const int r0   = artest.only >= 0 ? artest.only : artest.val0;
                const int r1   = artest.only >= 0 ? artest.only : artest.val0 + 1;
                for (int r = r0; r <= r1; r++)
                {
                    artest.pose[artest.steps]   = want[w];
                    artest.radius[artest.steps] = r;
                    artest.steps++;
                }
            }
        }
        artest.radius0 = artest.var->value;
        Con_Printf("rigstudio %s: subject %s, %s\n", artest.name, agpose::kindName(st.subjKind), agpose::className(st.subjClass));
        Cbuf_AddText("vr_agarms_info\n");
        if (artest.steps == 0)
        {
            arCheck("poses", false, "its class has no Aim or Carry key");
            arVerdict();
            return;
        }
        arBegin(0);
        return;
    }
    if (!noteNow())
    {
        return;
    }
    const glm::vec3 p[2] = {elbowInChest(0), elbowInChest(1)};
    artest.frames++;
    for (int s = 0; s < 2; s++)
    {
        artest.fired[artest.step][s] += st.note.placed.skinRetry[s] > 0 ? 1 : 0;
        artest.taken[artest.step][s] += st.note.placed.skinRetry[s] == 2 ? 1 : 0;
    }
    const bool steady = artest.have && glm::length(p[0] - artest.last[0]) <= 0.02f &&
                        glm::length(p[1] - artest.last[1]) <= 0.02f;
    artest.still      = steady ? artest.still + 1 : 0;
    artest.last[0]    = p[0];
    artest.last[1]    = p[1];
    artest.have       = true;
    if (artest.still < 12 && artest.frames <= 600)
    {
        return;
    }
    const int             i = artest.step;
    const agarms::Placed& P = st.note.placed;
    for (int s = 0; s < 2; s++)
    {
        artest.elbow[i][s] = p[s];
        artest.pole[i][s]  = P.poleOff[s];
        artest.hand[i][s]  = glm::inverse(glm::normalize(P.chest.rot)) * (P.hand[s].pos - P.shoulder[s]);
    }
    if (artest.var != &vr_agarms_arm_radius)
    {
        Con_Printf(
            "rigstudio %s: %s, %s %d: R hand (%.2f %.2f %.2f) retry fired %d taken %d of %d frames, now %d | "
            "L hand (%.2f %.2f %.2f) fired %d taken %d, now %d\n",
            artest.name,
            artest.pose[i] == agpose::Aim ? "Aim" : "Carry",
            artest.var->name,
            artest.radius[i],
            artest.hand[i][0].x,
            artest.hand[i][0].y,
            artest.hand[i][0].z,
            artest.fired[i][0],
            artest.taken[i][0],
            artest.frames,
            P.skinRetry[0],
            artest.hand[i][1].x,
            artest.hand[i][1].y,
            artest.hand[i][1].z,
            artest.fired[i][1],
            artest.taken[i][1],
            P.skinRetry[1]);
    }
    char text[400];
    q_snprintf(text,
               sizeof(text),
               "R elbow (%.2f %.2f %.2f) %.0f deg off its pole, reach %.2f clear %.2f stretch %.3f | L elbow (%.2f %.2f %.2f) "
               "%.0f deg, reach %.2f clear %.2f stretch %.3f | still after %d frames",
               p[0].x,
               p[0].y,
               p[0].z,
               P.poleOff[0],
               P.reach[0],
               P.cleared[0],
               P.stretch[0],
               p[1].x,
               p[1].y,
               p[1].z,
               P.poleOff[1],
               P.reach[1],
               P.cleared[1],
               P.stretch[1],
               artest.frames);
    char       what[80];
    const bool radius = artest.var == &vr_agarms_arm_radius;
    q_snprintf(what,
               sizeof(what),
               "%s, %s %d",
               artest.pose[i] == agpose::Aim ? "Aim" : "Carry",
               radius ? "radius" : artest.var->name,
               artest.radius[i]);
    arCheck(what, artest.frames <= 600, text);
    Cbuf_AddText("screenshot\n");
    if (i + 1 < artest.steps)
    {
        arBegin(i + 1);
        return;
    }
    for (int j = 0; artest.only < 0 && j + 1 < artest.steps; j += 2)
    {
        for (int s = 0; s < 2; s++)
        {
            const glm::vec3 d = artest.elbow[j + 1][s] - artest.elbow[j][s];
            Con_Printf(
                "rigstudio %s: %s %s %s elbow %d -> %d: moved %.2f (x %+.2f y %+.2f z %+.2f), pole %.0f -> %.0f deg, "
                "hand moved %.2f\n",
                artest.name,
                agpose::kindName(st.subjKind),
                artest.pose[j] == agpose::Aim ? "Aim" : "Carry",
                s == 0 ? "right" : "left",
                artest.val0,
                artest.val0 + 1,
                glm::length(d),
                d.x,
                d.y,
                d.z,
                artest.pole[j][s],
                artest.pole[j + 1][s],
                glm::length(artest.hand[j + 1][s] - artest.hand[j][s]));
        }
    }
    Cvar_SetValueQuick(artest.var, artest.radius0);
    bool same = artest.var->value == artest.radius0;
    for (int w = 0; w < 2; w++)
    {
        if (artest.code[w] >= 0)
        {
            const agpose::Key k = agpose::value(artest.code[w]);
            same                = same && !ZA_MEMCMP(&k, &artest.key0[w], sizeof(k));
        }
    }
    char text2[120];
    q_snprintf(text2, sizeof(text2), "Aim's and Carry's keys and %s untouched", artest.var->name);
    arCheck("the keys and the setting as they were", same, text2);
    arVerdict();
}

// (armradius's and skinretry's: the studio open, `var` compared at val0 then val0 + 1, or `only` alone)
[[nodiscard]] bool settingTestBegin(const char* name, cvar_t* var, int val0, int only)
{
    artest      = ArmRadiusTest{};
    artest.name = name;
    if (!st.open)
    {
        Con_Printf("rigstudio %s: the studio is not open (flat-screen only: -flatscreenmode)\n", name);
        arVerdict();
        return false;
    }
    artest.var   = var;
    artest.val0  = val0;
    artest.only  = only;
    artest.phase = 0;
    return true;
}

void testArmRadius_f()
{
    const int only = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, 2) : 0;
    (void)settingTestBegin("armradius", &vr_agarms_arm_radius, 1, only == 0 ? -1 : only);
}

void testSkinRetry_f()
{
    const int only = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, 1) : -1;
    (void)settingTestBegin("skinretry", &vr_agarms_skin_retry, 0, only);
}

struct OffModesStep
{
    int pose;
    int phase;
    int mode;
};
inline constexpr OffModesStep omSteps[] = {
    // clang-format off
    {agpose::Carry, 0, agpose::OffAuto}, {agpose::Carry, 0, agpose::OffGun}, {agpose::Carry, 0, agpose::OffFree},
    {agpose::Aim, 0, agpose::OffAuto}, {agpose::Aim, 0, agpose::OffGun}, {agpose::Aim, 0, agpose::OffFree},
    {agpose::Run, 0, agpose::OffAuto}, {agpose::Run, 0, agpose::OffGun}, {agpose::Run, 0, agpose::OffFree},
    {agpose::Pickup, 0, agpose::OffAuto}, {agpose::Pickup, 0, agpose::OffGun}, {agpose::Pickup, 0, agpose::OffFree},
    {agpose::Shove, 1, agpose::OffAuto}, {agpose::Shove, 1, agpose::OffGun}, {agpose::Shove, 1, agpose::OffFree},
    // clang-format on
};
inline constexpr int omNumSteps = static_cast<int>(sizeof(omSteps) / sizeof(omSteps[0]));
inline constexpr int omMaxCodes = 8;

struct OffModesTest
{
    int  phase{-1}; // -1 off; 0 waits for the subject; 1 the steps; 2 reloaded with Carry Free; 3 with Carry On the Gun
    int  step{0};
    bool begun{false}; // (this step's key set)
    int  codes[omMaxCodes]{};
    agpose::Key keys0[omMaxCodes];
    int         numCodes{0};
    za::String  text0; // (vr_agrunt_poses before)
    za::String  saved; // (the text saved with this reload's key)
    int         frames{0}, still{0};
    bool        have{false};
    glm::vec3   last{0.f};
    float       gunOff{0.f}; // (this pose's On the Gun distance from its grip)
    float       reloadOff[2]{0.f, 0.f};
    int         passed{0}, failed{0};
};
OffModesTest omtest;

void omCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio offmodes: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    (ok ? omtest.passed : omtest.failed)++;
}

[[nodiscard]] int omCode(int pose, int phase)
{
    return agpose::code(st.subjKind, st.subjClass, pose, phase);
}

// Key `code` (one of the test's) as before the test with its Off Hand `mode`.
void omSetMode(int code, int mode)
{
    for (int i = 0; i < omtest.numCodes; i++)
    {
        if (omtest.codes[i] == code)
        {
            agpose::Key k        = omtest.keys0[i];
            k.v[agpose::OffHand] = glm::vec3{static_cast<float>(mode), 0.f, 0.f};
            agpose::set(code, k);
        }
    }
}

void omHold(int pose, int phase)
{
    st.pdPose     = pose;
    st.pdPhase    = phase;
    omtest.frames = omtest.still = 0;
    omtest.have                  = false;
}

// The off hand followed a frame: true once still 12 frames, or after two seconds (past every ease: the hand's, a
// quarter second, the gun's, under 1.2; a run's sway is never still).
inline constexpr int omSettleFrames = 144;
[[nodiscard]] bool   omSettled()
{
    bool            onGun = false;
    const glm::vec3 p     = offHandInChest(onGun);
    omtest.frames++;
    if (omtest.have)
    {
        omtest.still = glm::length(p - omtest.last) > 0.02f ? 0 : omtest.still + 1;
    }
    omtest.last = p;
    omtest.have = true;
    return (omtest.frames > 10 && omtest.still >= 12) || omtest.frames >= omSettleFrames;
}

// The keys' text saved with Carry's Off Hand `mode`, the keys then as before the test, then the text read back.
void omSaveReload(int mode)
{
    const int carry = omCode(agpose::Carry, 0);
    omSetMode(carry, mode);
    omtest.saved = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    Cvar_Set(vr_agrunt_poses.name, omtest.text0.cStr());
    const int before = agpose::offModeOf(agpose::value(carry).v[agpose::OffHand]);
    Cvar_Set(vr_agrunt_poses.name, omtest.saved.cStr());
    const int read = agpose::offModeOf(agpose::value(carry).v[agpose::OffHand]);
    char      text[200];
    q_snprintf(text,
               sizeof(text),
               "saved %s, taken away %s, read back %s",
               agpose::offModeName(mode),
               agpose::offModeName(before),
               agpose::offModeName(read));
    omCheck("Carry's Off Hand saved and reloaded",
            read == mode && before == agpose::offModeOf(omtest.keys0[0].v[agpose::OffHand]),
            text);
    omHold(agpose::Carry, 0);
}

void offModesTestTick()
{
    if (omtest.phase < 0 || !st.open)
    {
        return;
    }
    char text[300];
    if (omtest.phase == 0)
    {
        if (!noteNow() || !agpose::isGunCategory(st.subjClass))
        {
            if (++omtest.frames > 900)
            {
                omCheck("subject",
                        false,
                        "no single gun subject (open it with one: vr_rigstudio monster_vr_grunt 4, the shotgun)");
                qvr::testkit::verdict("rigstudio offmodes", omtest.passed, omtest.failed);
                omtest.phase = -1;
            }
            return;
        }
        if (st.tool != Tool::PoseKeys || st.lastTool != Tool::PoseKeys)
        {
            st.tool         = Tool::PoseKeys;
            st.pdFollow     = true;
            st.aim.selected = false;
            return;
        }
        omtest.text0    = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
        omtest.numCodes = 0;
        for (const OffModesStep& s : omSteps)
        {
            const int c     = omCode(s.pose, s.phase);
            bool      known = false;
            for (int i = 0; i < omtest.numCodes; i++)
            {
                known = known || omtest.codes[i] == c;
            }
            if (!known && omtest.numCodes < omMaxCodes)
            {
                omtest.codes[omtest.numCodes] = c;
                omtest.keys0[omtest.numCodes] = agpose::value(c);
                omtest.numCodes++;
            }
        }
        omtest.step  = 0;
        omtest.begun = false;
        omtest.phase = 1;
        return;
    }
    if (omtest.phase == 1)
    {
        const OffModesStep& s    = omSteps[omtest.step];
        const int           code = omCode(s.pose, s.phase);
        if (!omtest.begun)
        {
            omSetMode(code, s.mode);
            omHold(s.pose, s.phase);
            omtest.begun = true;
            return;
        }
        if (!noteNow() || !omSettled())
        {
            return;
        }
        bool onGun = false;
        (void)offHandInChest(onGun);
        const float off = offHandFromGun();
        q_snprintf(text,
                   sizeof(text),
                   "%s %s: second grip %s, cup %s, %.2f units from the grip%s",
                   agpose::poseName(st.subjClass, s.pose),
                   agpose::offModeName(s.mode),
                   st.note.placed.held2 ? "held" : "not held",
                   st.note.placed.cupped ? "on" : "off",
                   off,
                   omtest.frames >= omSettleFrames ? " (still moving)" : "");
        if (s.mode == agpose::OffGun)
        {
            omtest.gunOff = off;
            omCheck("On the Gun: on it", onGun, text);
        }
        else if (s.mode == agpose::OffFree)
        {
            omCheck("Free: off it", !onGun && off >= 4.f && off >= omtest.gunOff + 4.f, text);
        }
        else
        {
            omCheck("Auto", true, text);
        }
        for (int i = 0; i < omtest.numCodes; i++)
        {
            if (omtest.codes[i] == code)
            {
                agpose::set(code, omtest.keys0[i]); // (this pose's key as it was: the next pose's off hand its own)
            }
        }
        omtest.begun = false;
        if (++omtest.step < omNumSteps)
        {
            return;
        }
        omSaveReload(agpose::OffFree);
        omtest.phase = 2;
        return;
    }
    if (!noteNow() || !omSettled())
    {
        return;
    }
    bool onGun = false;
    (void)offHandInChest(onGun);
    const float off                = offHandFromGun();
    const bool  free               = omtest.phase == 2;
    omtest.reloadOff[free ? 0 : 1] = off;
    q_snprintf(text,
               sizeof(text),
               "Carry %s reloaded: second grip %s, cup %s, %.2f units from the grip",
               free ? "Free" : "On the Gun",
               st.note.placed.held2 ? "held" : "not held",
               st.note.placed.cupped ? "on" : "off",
               off);
    omCheck(free ? "reloaded Free: off the gun" : "reloaded On the Gun: on it",
            (free ? (!onGun && off >= 4.f) : (onGun && omtest.reloadOff[0] >= off + 4.f)),
            text);
    if (free)
    {
        omSaveReload(agpose::OffGun);
        omtest.phase = 3;
        return;
    }
    Cvar_Set(vr_agrunt_poses.name, omtest.text0.cStr());
    bool same = ZA_STRCMP(vr_agrunt_poses.string, omtest.text0.cStr()) == 0;
    for (int i = 0; i < omtest.numCodes; i++)
    {
        const agpose::Key k = agpose::value(omtest.codes[i]);
        same                = same && !ZA_MEMCMP(&k, &omtest.keys0[i], sizeof(k));
    }
    omCheck("the keys put back", same, "the text and every key as before");
    qvr::testkit::verdict("rigstudio offmodes", omtest.passed, omtest.failed);
    omtest.phase = -1;
}

// vr_rigstudio_test_stretch [factor] (open the studio with a gun: the shotgun grunt, vr_rigstudio monster_vr_grunt 4):
// the IK stretch (agpose::stretch) of the subject's kind and class: the subject held in Aim at 1 (none), then at
// `factor` (default 1.15): each settled (its off hand still 12 frames), its off hand's slide back along the gun, its
// grip held, the hands' reach short, the stretch used; the change from 1 to `factor` followed every frame (an ease, not
// a snap); the slider's undo (exactly back), the setting put back. Screenshots at 1 and at `factor`. Ends on "rigstudio
// stretch: N passed, M failed".
struct StretchTest
{
    int         phase{-1}; // -1 off; 0 waits for the subject; 1 at 1 (settling); 2 at the factor (followed); 3 done
    float       factor{1.15f};
    float       was{1.f}; // (the setting before)
    float       slid1{0.f}, off1{0.f}, reach1[2]{0.f, 0.f};
    bool        held1{false};
    float       push{0.f}; // (its Aim key's right weapon pushed this far forward meanwhile: out of the arm's reach)
    int         code{-1};
    agpose::Key key0;
    int         passed{0}, failed{0};
};
StretchTest sttest;

void stCheck(const char* what, bool ok, const char* text)
{
    Con_Printf("rigstudio stretch: %s: %s: %s\n", what, text, ok ? "PASS" : "FAIL");
    (ok ? sttest.passed : sttest.failed)++;
}

void stretchTestTick()
{
    if (sttest.phase < 0 || !st.open)
    {
        return;
    }
    if (sttest.phase == 0)
    {
        if (!noteNow() || !agpose::isGunCategory(st.subjClass))
        {
            if (++otest.frames > 900)
            {
                stCheck("subject",
                        false,
                        "no single gun subject (open it with one: vr_rigstudio monster_vr_grunt 4, the shotgun)");
                sttest.phase = -1;
                qvr::testkit::verdict("rigstudio stretch", sttest.passed, sttest.failed);
            }
            return;
        }
        if (st.tool != Tool::PoseKeys || st.lastTool != Tool::PoseKeys)
        {
            st.tool         = Tool::PoseKeys; // (held in the window's pose: Aim)
            st.pdFollow     = true;
            st.aim.selected = false;
            return;
        }
        sttest.was = agpose::stretch(st.subjKind, st.subjClass);
        agpose::setStretch(st.subjKind, st.subjClass, 1.f);
        sttest.code = agpose::code(st.subjKind, st.subjClass, agpose::Aim, 0);
        sttest.key0 = agpose::value(sttest.code);
        if (sttest.push != 0.f)
        {
            agpose::Key k = sttest.key0;
            k.v[agpose::RPos].x += sttest.push;
            agpose::set(sttest.code, k);
        }
        otFollowBegin(agpose::Aim);
        sttest.phase = 1;
        return;
    }
    bool onGun = false;
    if (!noteNow() || !otFollow(onGun))
    {
        return;
    }
    const agarms::Placed& P = st.note.placed;
    if (sttest.phase == 2 && za::abs(P.stretchMost - sttest.factor) > 0.002f && otest.frames < 600)
    {
        return; // (its most still easing in)
    }
    char text[300];
    if (sttest.phase == 1)
    {
        sttest.slid1     = P.slid;
        sttest.held1     = P.held2;
        sttest.off1      = offHandFromGun();
        sttest.reach1[0] = P.reach[0];
        sttest.reach1[1] = P.reach[1];
        q_snprintf(text,
                   sizeof(text),
                   "%s, slid back %.2f, %.2f units off the fore-end, reach short R %.2f L %.2f, stretch used %.3f %.3f",
                   P.held2 ? "held" : "not held",
                   P.slid,
                   sttest.off1,
                   P.reach[0],
                   P.reach[1],
                   P.stretch[0],
                   P.stretch[1]);
        stCheck("at 1: no stretch", P.stretch[0] == 1.f && P.stretch[1] == 1.f, text);
        Cbuf_AddText("screenshot\n");
        agpose::setStretch(st.subjKind, st.subjClass, sttest.factor);
        otFollowBegin(agpose::Aim);
        sttest.phase = 2;
        return;
    }
    // (phase 2: at the factor)
    const float t   = static_cast<float>(otest.lastMove) / 72.f;
    const float way = glm::length(otest.last - otest.from);
    const float off = offHandFromGun();
    q_snprintf(text,
               sizeof(text),
               "%s, slid back %.2f (at 1: %.2f), %.2f units off the fore-end (at 1: %.2f), reach short R %.2f L %.2f (at 1: %.2f %.2f), "
               "stretch used %.3f (R) %.3f (L), most %.3f",
               P.held2 ? "held" : "not held",
               P.slid,
               sttest.slid1,
               off,
               sttest.off1,
               P.reach[0],
               P.reach[1],
               sttest.reach1[0],
               sttest.reach1[1],
               P.stretch[0],
               P.stretch[1],
               P.stretchMost);
    if (sttest.push == 0.f)
    {
        stCheck("at the factor: the off hand on the fore-end",
                P.held2 && P.slid <= za::max(0.f, sttest.slid1 - 1.f) + 0.01f && P.reach[1] <= sttest.reach1[1] + 0.01f,
                text);
    }
    else
    {
        // (the weapon pushed out of reach: an arm stretches, its hand short by less or its grip taken now)
        stCheck("at the factor: an arm stretched to its goal",
                za::max(P.stretch[0], P.stretch[1]) > 1.01f &&
                    (P.reach[0] + P.reach[1] < sttest.reach1[0] + sttest.reach1[1] - 0.5f || (P.held2 && !sttest.held1)),
                text);
    }
    stCheck("the stretch used within the factor",
            P.stretch[0] >= 1.f && P.stretch[1] >= 1.f && P.stretch[0] <= sttest.factor + 1e-4f &&
                P.stretch[1] <= sttest.factor + 1e-4f && za::abs(P.stretchMost - sttest.factor) < 0.01f,
            text);
    q_snprintf(text,
               sizeof(text),
               "the off hand moved %.2f units over %.3f s, its largest step %.3f units a frame",
               way,
               t,
               otest.most);
    stCheck("1 -> the factor: eased", way < 0.05f || otest.most <= za::max(0.3f, way / 3.f), text);
    Cbuf_AddText("screenshot\n");
    // The slider's undo: one step, the value exactly as it was
    pushStretchUndo(st.subjKind, st.subjClass);
    agpose::setStretch(st.subjKind, st.subjClass, 1.3f);
    undo();
    const float back = agpose::stretch(st.subjKind, st.subjClass);
    q_snprintf(text, sizeof(text), "set 1.30, undone: %.3f", back);
    stCheck("undo", za::abs(back - sttest.factor) < 0.0051f, text);
    agpose::setStretch(st.subjKind, st.subjClass, sttest.was);
    if (sttest.push != 0.f)
    {
        agpose::set(sttest.code, sttest.key0);
        const agpose::Key k = agpose::value(sttest.code);
        stCheck("the Aim key put back", !ZA_MEMCMP(&k, &sttest.key0, sizeof(k)), "as it was");
    }
    q_snprintf(text, sizeof(text), "%.3f (was %.3f)", agpose::stretch(st.subjKind, st.subjClass), sttest.was);
    stCheck("the setting put back", za::abs(agpose::stretch(st.subjKind, st.subjClass) - sttest.was) < 0.0051f, text);
    qvr::testkit::verdict("rigstudio stretch", sttest.passed, sttest.failed);
    Cbuf_AddText("wait\necho rigstudio stretch: done\n"); // (after its last screenshot: a run's end)
    sttest.phase = -1;
}

void testStretch_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio stretch: the studio is not open\n");
        return;
    }
    sttest = StretchTest{};
    sttest.factor = Cmd_Argc() > 1 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(1))), 1.f, agpose::stretchMost) : 1.15f;
    sttest.push  = Cmd_Argc() > 2 ? static_cast<float>(Q_atof(Cmd_Argv(2))) : 0.f;
    otest.frames = 0;
    sttest.phase = 0;
}

void testOffHand_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio offhand: the studio is not open\n");
        return;
    }
    otest       = OffTest{};
    otest.mode  = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, agpose::NumOffModes - 1) : agpose::OffFree;
    otest.phase = 0;
}

void testOffModes_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio offmodes: the studio is not open\n");
        Con_Printf("rigstudio offmodes: 0 passed, 1 failed\n");
        return;
    }
    omtest       = OffModesTest{};
    omtest.phase = 0;
}

void testSubjects_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio subjects: the studio is not open\n");
        return;
    }
    stest         = SubjectTest{};
    stest.step    = 0;
    stest.started = false; // (its first change once the first subject stands)
}

void testArmour_f()
{
    if (!st.open)
    {
        Con_Printf("rigstudio armour: the studio is not open\n");
        return;
    }
    armTest = ArmourTest{};
    q_snprintf(armTest.chanceCvar,
               sizeof(armTest.chanceCvar),
               "vr_agarmor_skill%d",
               za::clamp(static_cast<int>(skill.value), 0, 3));
    const cvar_t* chance = Cvar_FindVar(armTest.chanceCvar);
    armTest.keepChance   = chance ? chance->value : 0.f;
    Cvar_Set(armTest.chanceCvar, "1"); // (every spawn's roll armours it: the studio's subject must not take it)
    setArmour(0, agarmor::allPieces);
    q_strlcpy(st.choice.spawn, "monster_vr_grunt", sizeof(st.choice.spawn));
    st.choice.weapon  = 4;
    st.choice.weapon2 = 0;
    respawn();
    armTest.step = 0;
}

// vr_rigstudio_armour [type 0 none, 1 green, 2 yellow, 3 red] [pieces: agarmor::Piece bits, 1023 all] | piece <i>: the
// subject's armour (Subject > Armour), put on it now and kept for the next subjects; `piece <i>` toggles plate i (0 the
// cuirass, 1 the helmet, 2..9 the limbs'). Printed.
void armour_f()
{
    if (Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(1), "piece"))
    {
        const int i = Q_atoi(Cmd_Argv(2));
        if (i >= 0 && i < agarmor::NumPieces)
        {
            setArmour(st.choice.armour, st.choice.armourPieces ^ (1 << i));
        }
    }
    else if (Cmd_Argc() > 1)
    {
        setArmour(Q_atoi(Cmd_Argv(1)), Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : st.choice.armourPieces);
    }
    Con_Printf("rigstudio armour: type %d, pieces %d (the subject wears %d)\n",
               st.choice.armour,
               st.choice.armourPieces,
               st.subject > 0 ? agarmor::entityPieces(st.subject) : 0);
}

void print_f()
{
    printDefaults();
}

void play_f()
{
    st.playing = Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) != 0 : !st.playing;
}

void respawn_f()
{
    if (Cmd_Argc() > 1)
    {
        q_strlcpy(st.choice.spawn, Cmd_Argv(1), sizeof(st.choice.spawn));
    }
    if (Cmd_Argc() > 2)
    {
        st.choice.weapon = Q_atoi(Cmd_Argv(2));
    }
    if (Cmd_Argc() > 3)
    {
        st.choice.weapon2 = Q_atoi(Cmd_Argv(3));
    }
    respawn();
}

} // namespace

namespace qvr::rigstudio::detail
{

const aliashdr_t* hdrOf()
{
    if (!st.model || st.model->type != mod_alias)
    {
        return nullptr;
    }
    return static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(st.model)));
}

void say(const char* text)
{
    q_strlcpy(st.status, text, sizeof(st.status));
    st.statusAt = realtime;
    Con_Printf("rigstudio: %s\n", text);
}

void pushUndo(const char* what)
{
    if (!st.rig)
    {
        return;
    }
    Snapshot s;
    s.m = st.doc;
    for (int b = 0; b < maxBones; b++)
    {
        s.live[b] = st.live[b];
    }
    s.seq  = st.seq;
    s.what = what;
    st.undo.pushBack(ZA_MOVE(s));
    if (st.undo.size() > static_cast<za::SizeT>(maxUndo))
    {
        st.undo.erase(st.undo.begin());
    }
    st.redo.clear();
}

void restoreSnapshot(Snapshot& s)
{
    const za::SizeT oldSeqs = st.doc.seqs.size();
    st.doc                  = s.m;
    for (int b = 0; b < maxBones; b++)
    {
        st.live[b] = s.live[b];
    }
    st.seq = st.doc.seqs.empty() ? -1 : za::clamp(s.seq, 0, static_cast<int>(st.doc.seqs.size()) - 1);
    if (st.doc.seqs.size() != oldSeqs)
    {
        st.dirtySeq.resize(st.doc.seqs.size(), 1);
    }
    for (za::U8& d : st.dirtySeq)
    {
        d = 1;
    }
    st.dirtyRig = true;
    st.selKeys.clear();
    st.docGen++;
    publish();
}

void keepPreEdit()
{
    st.preEdit.m = st.doc;
    for (int b = 0; b < maxBones; b++)
    {
        st.preEdit.live[b] = st.live[b];
    }
    st.preEdit.seq = st.seq;
}

void pushPreEditUndo(const char* what)
{
    if (!st.rig)
    {
        return;
    }
    Snapshot s = st.preEdit;
    s.what     = what;
    st.undo.pushBack(ZA_MOVE(s));
    if (st.undo.size() > static_cast<za::SizeT>(maxUndo))
    {
        st.undo.erase(st.undo.begin());
    }
    st.redo.clear();
}

// A Pose Studio key's or grip's entry: its value put back, the one now kept in `back` (the other stack's).
bool swapExternal(Snapshot& s, Snapshot& back)
{
    if (romSwap(s, back))
    {
        return true; // (the Range of Motion's joints and pose)
    }
    if (s.aimEntry)
    {
        back.aimEntry   = true;
        back.aimAt      = st.aim.at;
        back.what       = s.what;
        st.aim.at       = s.aimAt;
        st.aim.placed   = true;
        st.aim.atCamera = false; // (put back where it was: no longer on the camera)
        return true;
    }
    if (s.setEntry)
    {
        back.setEntry    = true;
        back.posesText   = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
        back.gripsText   = za::String{vr_agrunt_grips.string ? vr_agrunt_grips.string : ""};
        back.stretchText = za::String{vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : ""};
        back.what        = s.what;
        Cvar_SetQuick(&vr_agrunt_poses, s.posesText.cStr());
        Cvar_SetQuick(&vr_agrunt_grips, s.gripsText.cStr());
        Cvar_SetQuick(&vr_agrunt_ik_stretch, s.stretchText.cStr());
        return true;
    }
    if (s.posesEntry)
    {
        back.posesEntry = true;
        back.posesText  = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
        back.what       = s.what;
        Cvar_SetQuick(&vr_agrunt_poses, s.posesText.cStr());
        return true;
    }
    if (s.poseCode >= 0)
    {
        back.poseCode = s.poseCode;
        back.poseKey  = agpose::value(s.poseCode);
        back.what     = s.what;
        agpose::set(s.poseCode, s.poseKey);
        return true;
    }
    if (s.gripKind >= 0)
    {
        back.gripKind = s.gripKind;
        back.gripSlot = s.gripSlot;
        back.gripHand = s.gripHand;
        back.grip     = s.gripSlot == aggrip::allWeapons ? aggrip::global(s.gripKind, s.gripHand)
                                                         : aggrip::offset(s.gripKind, s.gripSlot, s.gripHand);
        back.what     = s.what;
        aggrip::set(s.gripKind, s.gripSlot, s.gripHand, s.grip);
        return true;
    }
    if (s.stretchKind >= 0)
    {
        back.stretchKind  = s.stretchKind;
        back.stretchClass = s.stretchClass;
        back.stretchBy    = agpose::stretch(s.stretchKind, s.stretchClass);
        back.what         = s.what;
        agpose::setStretch(s.stretchKind, s.stretchClass, s.stretchBy);
        return true;
    }
    return false;
}

void keepCurrent(Snapshot& back, const Snapshot& s)
{
    back.m = st.doc;
    for (int b = 0; b < maxBones; b++)
    {
        back.live[b] = st.live[b];
    }
    back.seq  = st.seq;
    back.what = s.what;
}

void undo()
{
    if (st.undo.empty())
    {
        say("nothing to undo");
        return;
    }
    Snapshot s = ZA_MOVE(st.undo.back());
    st.undo.popBack();
    Snapshot back;
    if (!swapExternal(s, back))
    {
        keepCurrent(back, s);
        restoreSnapshot(s);
    }
    st.redo.pushBack(ZA_MOVE(back));
    say(va("undone: %s", s.what.cStr()));
}

void redo()
{
    if (st.redo.empty())
    {
        say("nothing to redo");
        return;
    }
    Snapshot s = ZA_MOVE(st.redo.back());
    st.redo.popBack();
    Snapshot back;
    if (!swapExternal(s, back))
    {
        keepCurrent(back, s);
        restoreSnapshot(s);
    }
    st.undo.pushBack(ZA_MOVE(back));
    say(va("redone: %s", s.what.cStr()));
}

void pushPoseUndo(int code)
{
    Snapshot s;
    s.poseCode = code;
    s.poseKey  = agpose::value(code);
    s.what     = "pose key";
    st.undo.pushBack(ZA_MOVE(s));
    st.redo.clear();
}

void pushSetUndo(const char* what)
{
    Snapshot s;
    s.setEntry    = true;
    s.posesText   = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    s.gripsText   = za::String{vr_agrunt_grips.string ? vr_agrunt_grips.string : ""};
    s.stretchText = za::String{vr_agrunt_ik_stretch.string ? vr_agrunt_ik_stretch.string : ""};
    s.what        = what;
    st.undo.pushBack(ZA_MOVE(s));
    st.redo.clear();
}

bool drawnSkeleton(rigpose::Rigid* F)
{
    // An authored rig's model (the armed humanoids'): drawn by vr_rig2_game.cpp, its bones as drawn (the arms and legs laid on)
    rigpose::Rigid G[maxBones];
    bool           all = st.rig && st.rig->authored && st.subject > 0 && st.numBones > 0;
    for (int b = 0; b < st.numBones && all; b++)
    {
        all = rig2::drawnBone(st.subject, b, G[b].rot, G[b].pos);
    }
    for (int b = 0; b < st.numBones && all; b++)
    {
        F[b] = G[b];
    }
    if (all)
    {
        return true;
    }
    if (drawnPose.frame < 0 || host_framecount - drawnPose.frame > 2 || drawnPose.numBones != st.numBones || !st.rig ||
        !st.model || drawnPose.ent != st.subject)
    {
        return false;
    }
    for (int b = 0; b < st.numBones; b++)
    {
        F[b] = drawnPose.F[b];
        // (an armed humanoid's arm bones: as its arms were solved and skinned; the rows' ease as drawn)
        (void)agarms::drawnArmBone(st.subject, st.model, *st.rig, b, F[b].rot, F[b].pos);
    }
    return true;
}

void pushPosesUndo(const char* what)
{
    Snapshot s;
    s.posesEntry = true;
    s.posesText  = za::String{vr_agrunt_poses.string ? vr_agrunt_poses.string : ""};
    s.what       = what;
    st.undo.pushBack(ZA_MOVE(s));
    st.redo.clear();
}

void pushStretchUndo(int kind, int klass)
{
    Snapshot s;
    s.stretchKind  = kind;
    s.stretchClass = klass;
    s.stretchBy    = agpose::stretch(kind, klass);
    s.what         = "IK stretch";
    st.undo.pushBack(ZA_MOVE(s));
    st.redo.clear();
}

void pushGripUndo(int kind, int slot, int hand)
{
    Snapshot s;
    s.gripKind = kind;
    s.gripSlot = slot;
    s.gripHand = hand;
    s.grip     = slot == aggrip::allWeapons ? aggrip::global(kind, hand) : aggrip::offset(kind, slot, hand);
    s.what     = "grip";
    st.undo.pushBack(ZA_MOVE(s));
    st.redo.clear();
}

void pushAimUndo()
{
    Snapshot s;
    s.aimEntry = true;
    s.aimAt    = st.aim.at;
    s.what     = "aim target";
    st.undo.pushBack(ZA_MOVE(s));
    if (st.undo.size() > static_cast<za::SizeT>(maxUndo))
    {
        st.undo.erase(st.undo.begin());
    }
    st.redo.clear();
}

glm::vec3 aimDefault()
{
    const float yaw = st.stageYaw * deg;
    return st.stage + glm::vec3{0.f, 0.f, 25.f + aimHeight} + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * aimAhead;
}

void resetAim()
{
    pushAimUndo();
    st.aim.at       = aimDefault();
    st.aim.placed   = true;
    st.aim.atCamera = false;
}

void publish()
{
    if (st.model && st.rig)
    {
        rigdata::publish(st.model, st.doc);
    }
}

void touchedRig()
{
    st.dirtyRig = true;
    st.docGen++;
    publish();
}

void touchedSeq(int seq)
{
    if (seq >= 0 && seq < static_cast<int>(st.dirtySeq.size()))
    {
        st.dirtySeq[static_cast<za::SizeT>(seq)] = 1;
    }
    st.docGen++;
    publish();
}

void save()
{
    if (!st.rig || !st.model)
    {
        say("nothing to save");
        return;
    }
    char path[MAX_OSPATH], dir[MAX_OSPATH], root[MAX_OSPATH];
    rigdata::rootDir(root, sizeof(root));
    q_snprintf(dir, sizeof(dir), "%s/rigs", root);
    files::createDirectories(dir);
    const bool authored = st.rig->authored; // (the authored rig's files: rig2anim.txt, anim2.txt)
    rigdata::rigPath(st.doc.base.cStr(), path, sizeof(path), authored);
    za::String text;
    rigdata::writeRig(st.doc, *st.rig, text);
    int written = 0;
    if (files::writeText(path, text.toStringView()))
    {
        written++;
    }
    else
    {
        say(va("could not write %s", path));
    }
    rigdata::animDir(st.doc.base.cStr(), dir, sizeof(dir));
    files::createDirectories(dir);
    for (const rigdata::Sequence& s : st.doc.seqs)
    {
        rigdata::animPath(st.doc.base.cStr(), s.name.cStr(), path, sizeof(path), authored);
        rigdata::writeSequence(st.doc, s, *st.rig, text);
        if (files::writeText(path, text.toStringView()))
        {
            written++;
        }
        else
        {
            say(va("could not write %s", path));
        }
    }
    st.dirtyRig = false;
    for (za::U8& d : st.dirtySeq)
    {
        d = 0;
    }
    publish();
    say(va("saved %d files (%s)", written, st.doc.base.cStr()));
}

void revert()
{
    if (!st.model)
    {
        return;
    }
    pushUndo("revert");
    rigdata::reload(st.model);
    const rigdata::ModelData* m     = rigdata::of(st.model);
    const za::String          model = st.doc.model, base = st.doc.base, sharedFrom = st.doc.sharedFrom;
    st.doc            = m ? *m : rigdata::ModelData{};
    st.doc.model      = model;
    st.doc.base       = base;
    st.doc.sharedFrom = sharedFrom;
    st.doc.authored   = st.rig && st.rig->authored;
    for (int b = 0; b < st.numBones; b++)
    {
        st.doc.boneName[b] = st.rig->bones[b].name;
    }
    st.dirtyRig = false;
    st.dirtySeq.clear();
    st.dirtySeq.resize(st.doc.seqs.size(), 0);
    st.seq = st.doc.seqs.empty() ? -1 : za::clamp(st.seq, 0, static_cast<int>(st.doc.seqs.size()) - 1);
    if (st.source == Source::Seq && st.seq < 0)
    {
        st.source = Source::Rest;
    }
    st.selKeys.clear();
    st.docGen++;
    clearLive();
    publish();
    say("reverted to the files");
}

void printDefaults()
{
    if (!st.rig)
    {
        return;
    }
    za::String out;
    out += va("// Quake VR: the Rig Studio's overrides of %s as defaults (Print as Defaults).\n", st.doc.model.cStr());
    out += "// Bones: rows for its seed table (vr_ragdoll.cpp / vr_ad_rigs.inc: name, parent, joint, centre, pivot, end,\n";
    out += "// capsule, cone, twist, flex, hinge); the centre is the bone's middle, flex its upper limit plus its rest bend.\n";
    const char* joints[] = {"Root", "Ball", "Hinge", "Loose"};
    int         rows     = 0;
    for (int b = 0; b < st.numBones; b++)
    {
        const rigdata::BoneEdit& e = st.doc.bones[b];
        if (!e.on)
        {
            continue;
        }
        const ragdoll::Bone& rb   = st.rig->bones[b];
        const glm::vec3      c    = (e.pivot + e.end) * 0.5f;
        float                bend = 0.f;
        if (rb.joint == ragdoll::Joint::Hinge && rb.parent >= 0)
        {
            const glm::vec3 pp = st.doc.bones[rb.parent].on ? st.doc.bones[rb.parent].pivot : st.rig->bones[rb.parent].pivot;
            const glm::vec3 u = glm::normalize(e.pivot - pp), l = glm::normalize(e.end - e.pivot);
            bend = glm::degrees(za::acos(za::clamp(glm::dot(u, l), -1.f, 1.f)));
        }
        out += va("    {\"%s\", %d, Joint::%s, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff}, {%.1ff, %.1ff, %.1ff}, %.1ff, %.1ff, %.1ff, %.1ff, {%.2ff, %.2ff, %.2ff}},\n",
                  rb.name,
                  rb.parent,
                  joints[static_cast<int>(rb.joint)],
                  c.x,
                  c.y,
                  c.z,
                  e.pivot.x,
                  e.pivot.y,
                  e.pivot.z,
                  e.end.x,
                  e.end.y,
                  e.end.z,
                  rb.capsule,
                  e.cone,
                  e.twist,
                  rb.joint == ragdoll::Joint::Hinge ? e.upper + bend : 0.f,
                  e.hinge.x,
                  e.hinge.y,
                  e.hinge.z);
        rows++;
    }
    if (rows == 0)
    {
        out += "    // (no bone overrides)\n";
    }
    out += va("// Vertex weights (%d vertices; the engine has no table for them: they stay in the rig file, rigs/%s.rig.txt):\n",
              static_cast<int>(st.doc.weights.size()),
              st.doc.base.cStr());
    for (const rigdata::VertWeights& w : st.doc.weights)
    {
        out += va("//   {%d", w.v);
        for (int i = 0; i < w.n; i++)
        {
            out += va(", {\"%s\", %.3ff}", st.rig->bones[w.bone[i]].name, w.w[i]);
        }
        out += "},\n";
    }
    out += va("// Poses (%d; locals: rotation vector in degrees, offset in units):\n",
              static_cast<int>(st.doc.poses.size()));
    for (const rigdata::NamedPose& p : st.doc.poses)
    {
        out += va("//   pose %s:", p.name.cStr());
        for (int b = 0; b < st.numBones; b++)
        {
            if (p.pose.mask & (1u << b))
            {
                const rigdata::Local& l = p.pose.bone[b];
                out += va(" {\"%s\", {%.2f, %.2f, %.2f}, {%.2f, %.2f, %.2f}}",
                          st.rig->bones[b].name,
                          l.rot.x,
                          l.rot.y,
                          l.rot.z,
                          l.off.x,
                          l.off.y,
                          l.off.z);
            }
        }
        out += "\n";
    }
    Con_Printf("%s", out.cStr());
    const time_t     now = time(nullptr);
    const za::String dir = za::String{com_gamedir} + "/proposed_defaults";
    files::createDirectories(dir.cStr());
    za::String path = dir + "/rig_" + st.doc.base + "_" + files::timestamp(now) + ".txt";
    if (files::writeText(path.cStr(), out.toStringView()))
    {
        say(va("printed as defaults: %s", path.cStr()));
    }
}

void respawn()
{
    if (!inGame() || !st.staged)
    {
        return;
    }
    removeSubject();                         // (it and everything it owns: its weapons, their records, a worn tank)
    Cbuf_InsertText("vr_scene_clean all\n"); // (what it left about: gibs, shells, fires)
    st.spawnAt = sv.qcvm.time + 0.25;
}

void setArmour(int type, int pieces)
{
    st.choice.armour       = za::clamp(type, 0, 3);
    st.choice.armourPieces = pieces & agarmor::allPieces;
    st.made.armour         = st.choice.armour;
    st.made.armourPieces   = st.choice.armourPieces;
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm; // (a console command's or the menu's: EDICT_NUM needs the server's VM)
    if (st.subject > 0 && subjectEdict())
    {
        const bool armed = armedClass(st.made.spawn);
        (void)agarmor::give(st.subject, armed ? st.choice.armour : 0, armed ? st.choice.armourPieces : 0);
    }
}

void close()
{
    if (!st.open)
    {
        return;
    }
    st.open    = false;
    st.playing = false;
    if (st.dragging && (st.dragKind == 11 || st.dragKind == 12))
    {
        posestudio::deskEnd(true); // (a Pose Keys drag under way: kept, its preview never left on)
    }
    st.dragging = false;
    st.dragKind = 0;
    alignCancel(); // (an Align under way: its preview dropped, the key as it was)
    qolClose();    // (the grid gone, the views and any preview put back: rigqol)
    imgui::want(false);
    rigseq::setStudio(0, nullptr, 0, false);
    restoreSettings();
    SDL_SetRelativeMouseMode(SDL_FALSE);
    if (inGame())
    {
        removeSubject(); // (the studio's stand-in: never left in the map, unkillable, its AI let go)
        const progs::ServerVm vm;
        edict_t*              p = progs::playerEdict();
        p->v.flags              = static_cast<float>(static_cast<int>(p->v.flags) & ~(FL_GODMODE | FL_NOTARGET));
    }
    st.subject = 0;
    st.staged  = false;
    IN_Activate();
    Con_Printf("rigstudio: closed%s\n",
               st.dirtyRig || za::anyOf(st.dirtySeq.begin(), st.dirtySeq.end(), [](za::U8 d) { return d != 0; })
                   ? " (unsaved changes kept in this session: vr_rigstudio to go on)"
                   : "");
}

int groupCount()
{
    return groups.n;
}

const rigdata::AnimGroup& groupAt(int i)
{
    return groups.g[za::clamp(i, 0, za::max(groups.n - 1, 0))];
}

float timelineLength()
{
    switch (st.source)
    {
        case Source::Anim:
            return groups.n ? static_cast<float>(groupAt(st.group).count) : 1.f;
        case Source::Seq:
            return curSeq() ? static_cast<float>(curSeq()->length) : 1.f;
        default:
            return 1.f;
    }
}

rigdata::Sequence* curSeq()
{
    if (st.seq < 0 || st.seq >= static_cast<int>(st.doc.seqs.size()))
    {
        return nullptr;
    }
    return &st.doc.seqs[static_cast<za::SizeT>(st.seq)];
}

rigdata::AnimOverride* curOverride(bool make)
{
    if (st.source != Source::Anim || groups.n == 0)
    {
        return nullptr;
    }
    const char* name = groupAt(st.group).name;
    for (rigdata::AnimOverride& o : st.doc.overrides)
    {
        if (!q_strcasecmp(o.anim.cStr(), name))
        {
            return &o;
        }
    }
    if (!make)
    {
        return nullptr;
    }
    st.doc.overrides.pushBack(rigdata::AnimOverride{});
    st.doc.overrides.back().anim = name;
    return &st.doc.overrides.back();
}

za::Vector<rigdata::Track>* curTracks(bool make)
{
    if (st.source == Source::Seq)
    {
        rigdata::Sequence* s = curSeq();
        return s ? &s->tracks : nullptr;
    }
    rigdata::AnimOverride* o = curOverride(make);
    return o ? &o->tracks : nullptr;
}

rigdata::Track* trackOf(za::Vector<rigdata::Track>& tracks, int bone, bool make)
{
    for (rigdata::Track& t : tracks)
    {
        if (t.bone == bone)
        {
            return &t;
        }
    }
    if (!make)
    {
        return nullptr;
    }
    tracks.pushBack(rigdata::Track{});
    tracks.back().bone = bone;
    return &tracks.back();
}

void clearLive()
{
    for (int b = 0; b < maxBones; b++)
    {
        st.live[b] = rigdata::Local{};
    }
}

void setFrame(float f)
{
    const float len = timelineLength();
    if (st.source == Source::Rest)
    {
        st.frame = 0.f;
        return;
    }
    const bool loop = st.source == Source::Seq ? (curSeq() && curSeq()->loop) : st.loop;
    if (loop)
    {
        st.frame = f - za::floor(f / len) * len;
    }
    else
    {
        st.frame = za::clamp(f, 0.f, za::max(len - 1.f, 0.f));
    }
}

// The bone's key at the frame (its value with the live delta folded in), the delta cleared.
void keyBone(int b)
{
    za::Vector<rigdata::Track>* tracks = curTracks(true);
    if (!tracks || b < 0 || b >= st.numBones)
    {
        return;
    }
    rigdata::Track* t     = trackOf(*tracks, b, true);
    const float     frame = za::floor(st.frame + 0.5f);
    // Its value at the frame now (keys, or the frame's own for a sequence's new track), then the delta.
    rigpose::Rigid F[maxBones], P[maxBones];
    evaluate(frame, F, P, false);
    rigdata::Local base;
    rigdata::Local sampled;
    const bool     keyed = rigdata::sample(*t,
                                           frame,
                                           st.source == Source::Seq && curSeq() && curSeq()->loop
                                               ? static_cast<float>(curSeq()->length)
                                               : 0.f,
                                           sampled);
    if (st.source == Source::Seq)
    {
        if (keyed)
        {
            base = sampled;
        }
        else
        {
            const int            p = st.rig->bones[b].parent;
            const rigpose::Rigid L = (p >= 0 && p < b) ? rigdata::compose(rigdata::inverse(P[p]), P[b]) : P[b];
            base                   = rigdata::fromRigid(L, st.pivots[b]);
        }
    }
    else
    {
        base = keyed ? sampled : rigdata::Local{};
    }
    const rigpose::Rigid v = rigdata::compose(rigdata::toRigid(base, st.pivots[b]),
                                              rigdata::toRigid(st.live[b], st.pivots[b]));
    rigdata::Key         k;
    k.frame = frame;
    k.value = rigdata::fromRigid(v, st.pivots[b]);
    if (st.rig->authored)
    {
        // (the authored rig: the key held within its joint's limits, Range of Motion's; an override's laid on its
        // frame's own local there, a sequence's absolute)
        const int            p          = st.rig->bones[b].parent;
        const rigpose::Rigid frameLocal = st.source == Source::Seq ? rigpose::Rigid{}
                                          : (p >= 0 && p < b)      ? rigdata::compose(rigdata::inverse(P[p]), P[b])
                                                                   : P[b];
        if (rigdata::holdKey(*st.rig, b, frameLocal, k.value, st.pivots[b]))
        {
            say(va("%s: keyed within its joint's limits", st.rig->bones[b].name));
        }
    }
    bool replaced = false;
    for (rigdata::Key& old : t->keys)
    {
        if (old.frame == frame)
        {
            k.interp = old.interp;
            old      = k;
            replaced = true;
        }
    }
    if (!replaced)
    {
        za::SizeT at = 0;
        while (at < t->keys.size() && t->keys[at].frame < frame)
        {
            at++;
        }
        t->keys.insert(t->keys.begin() + static_cast<za::PtrDiffT>(at), k);
    }
    st.live[b] = rigdata::Local{};
}

void keySelected()
{
    if (st.source == Source::Rest)
    {
        say("the rest pose has no keys: pick an animation or a sequence in the timeline");
        return;
    }
    int n = 0;
    for (int b = 0; b < st.numBones; b++)
    {
        if (st.selBones & (1u << b))
        {
            keyBone(b);
            n++;
        }
    }
    if (st.source == Source::Seq)
    {
        touchedSeq(st.seq);
    }
    else
    {
        touchedRig();
    }
    if (n == 0)
    {
        say("select the bones to key");
    }
}

void newSequence(const char* name, int frames, float fps, bool loop)
{
    if (!st.rig)
    {
        return;
    }
    pushUndo("new sequence");
    rigdata::Sequence s;
    s.name   = name;
    s.length = za::max(frames, 1);
    s.fps    = za::clamp(fps, 0.1f, 240.f);
    s.loop   = loop;
    for (za::SizeT i = 0; i < st.doc.seqs.size(); i++)
    {
        if (!q_strcasecmp(st.doc.seqs[i].name.cStr(), name))
        {
            s.name = va("%s_%d", name, static_cast<int>(st.doc.seqs.size()) + 1);
        }
    }
    st.doc.seqs.pushBack(ZA_MOVE(s));
    st.dirtySeq.pushBack(1);
    st.seq    = static_cast<int>(st.doc.seqs.size()) - 1;
    st.source = Source::Seq;
    st.frame  = 0.f;
    clearLive();
    touchedSeq(st.seq);
    say(va("new sequence %s: %d frames at %g fps",
           st.doc.seqs.back().name.cStr(),
           st.doc.seqs.back().length,
           st.doc.seqs.back().fps));
}

void selectBone(int b, bool add)
{
    if (!add)
    {
        st.selBones = 0;
    }
    if (b >= 0 && b < st.numBones)
    {
        st.selBones |= 1u << b;
        st.active = b;
    }
    else if (!add)
    {
        st.active = -1;
    }
}

int boneByName(const char* name)
{
    for (int b = 0; st.rig && b < st.numBones; b++)
    {
        if (!q_strcasecmp(st.rig->bones[b].name, name))
        {
            return b;
        }
    }
    return -1;
}

int mirrorBone(int b)
{
    if (!st.rig || b < 0)
    {
        return b;
    }
    char name[16];
    q_strlcpy(name, st.rig->bones[b].name, sizeof(name));
    const za::SizeT n = ZA_STRLEN(name);
    if (n > 2 && name[n - 2] == '_' && (name[n - 1] == 'l' || name[n - 1] == 'r'))
    {
        name[n - 1] = name[n - 1] == 'l' ? 'r' : 'l';
        const int m = boneByName(name);
        return m >= 0 ? m : b;
    }
    return b;
}

void evaluate(float frame, rigpose::Rigid* F, rigpose::Rigid* P, bool withLive)
{
    const aliashdr_t* hdr = hdrOf();
    if (!st.rig || !hdr)
    {
        return;
    }
    const ragdoll::Rig& rig = *st.rig;
    rigdata::restOf(rig, &st.doc, st.pivots, st.ends);
    int   p1 = 0, p2 = 0;
    float bl = 0.f;
    if (st.source == Source::Anim && groups.n > 0)
    {
        const rigdata::AnimGroup& g  = groupAt(st.group);
        const int                 i1 = za::clamp(static_cast<int>(za::floor(frame)), 0, g.count - 1);
        const int                 i2 = st.loop ? (i1 + 1) % g.count : za::min(i1 + 1, g.count - 1);
        bl                           = za::clamp(frame - static_cast<float>(i1), 0.f, 1.f);
        p1                           = rigdata::poseOfFrame(hdr, g.first + i1);
        p2                           = rigdata::poseOfFrame(hdr, g.first + i2);
    }
    else if (st.source == Source::Seq && curSeq() && !curSeq()->base.empty())
    {
        const int f = rigdata::frameOfName(hdr, curSeq()->base.cStr());
        p1 = p2 = f >= 0 ? rigdata::poseOfFrame(hdr, f) : 0;
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        P[b] = rigdata::lerp(keyOf(p1, b), keyOf(p2, b), bl);
    }
    st.basePose1                   = p1;
    st.basePose2                   = p2;
    st.baseBlend                   = bl;
    const rigdata::Sequence*     s = st.source == Source::Seq ? curSeq() : nullptr;
    const rigdata::AnimOverride* o = st.source == Source::Anim ? curOverride(false) : nullptr;
    for (int b = 0; b < rig.numBones; b++)
    {
        const int      p = rig.bones[b].parent;
        rigpose::Rigid L = (p >= 0 && p < b) ? rigdata::compose(rigdata::inverse(P[p]), P[b]) : P[b];
        if (st.source == Source::Rest)
        {
            L = withLive ? rigdata::toRigid(st.live[b], st.pivots[b]) : rigpose::Rigid{};
        }
        else
        {
            const za::Vector<rigdata::Track>* tracks = s ? &s->tracks : o ? &o->tracks : nullptr;
            for (za::SizeT i = 0; tracks && i < tracks->size(); i++)
            {
                const rigdata::Track& t = (*tracks)[i];
                rigdata::Local        v;
                if (t.bone != b || !rigdata::sample(t, frame, s && s->loop ? static_cast<float>(s->length) : 0.f, v))
                {
                    continue;
                }
                L = s ? rigdata::toRigid(v, st.pivots[b]) : rigdata::compose(L, rigdata::toRigid(v, st.pivots[b]));
                (void)rigdata::holdLocal(rig, b, L, st.pivots[b]); // (the authored rig: between keys too, as the game)
            }
            if (withLive)
            {
                L = rigdata::compose(L, rigdata::toRigid(st.live[b], st.pivots[b]));
            }
        }
        F[b] = (p >= 0 && p < b) ? rigdata::compose(F[p], L) : L;
    }
}

rigdata::Pose currentPose()
{
    rigdata::Pose pose;
    if (!st.rig)
    {
        return pose;
    }
    rigpose::Rigid F[maxBones], P[maxBones];
    evaluate(st.frame, F, P, true);
    rigdata::localsOf(*st.rig, st.pivots, F, pose.bone);
    pose.mask = st.numBones >= 32 ? 0xffffffffu : (1u << st.numBones) - 1u;
    return pose;
}

void moveBone(int b, const rigpose::Rigid& world)
{
    if (!st.rig || b < 0 || b >= st.numBones)
    {
        return;
    }
    rigpose::Rigid F[maxBones], P[maxBones];
    evaluate(st.frame, F, P, true);
    // F_b = G D (D the live local or delta): D' = G^-1 W G D
    const rigpose::Rigid D  = rigdata::toRigid(st.live[b], st.pivots[b]);
    const rigpose::Rigid G  = rigdata::compose(F[b], rigdata::inverse(D));
    const rigpose::Rigid D2 = rigdata::compose(rigdata::inverse(G), rigdata::compose(world, F[b]));
    st.live[b]              = rigdata::fromRigid(D2, st.pivots[b]);
}

void applyPose(const rigdata::Pose& p, za::U32 bones)
{
    if (!st.rig)
    {
        return;
    }
    // The pose's locals (absolute): Rest takes them as they are; Anim and Seq as deltas over the frame's.
    rigpose::Rigid F[maxBones], P[maxBones];
    evaluate(st.frame, F, P, false);
    rigdata::Local cur[maxBones];
    rigdata::localsOf(*st.rig, st.pivots, F, cur);
    for (int b = 0; b < st.numBones; b++)
    {
        if (!(bones & p.mask & (1u << b)))
        {
            continue;
        }
        if (st.source == Source::Rest)
        {
            st.live[b] = p.bone[b];
        }
        else
        {
            const rigpose::Rigid d = rigdata::compose(rigdata::inverse(rigdata::toRigid(cur[b], st.pivots[b])),
                                                      rigdata::toRigid(p.bone[b], st.pivots[b]));
            st.live[b]             = rigdata::fromRigid(d, st.pivots[b]);
        }
    }
    if (st.autoKey && st.source != Source::Rest)
    {
        const za::U32 keep = st.selBones;
        st.selBones        = bones & p.mask;
        keySelected();
        st.selBones = keep;
    }
}

void mirrorPose()
{
    // Each bone's local mirrored across the model's y = 0 (left and right swapped): a rotation vector (x, y, z) becomes
    // (-x, y, -z), an offset (x, -y, z).
    rigdata::Pose cur = currentPose();
    rigdata::Pose m;
    m.mask = cur.mask;
    for (int b = 0; b < st.numBones; b++)
    {
        const int             o = mirrorBone(b);
        const rigdata::Local& l = cur.bone[o];
        m.bone[b].rot           = glm::vec3{-l.rot.x, l.rot.y, -l.rot.z};
        m.bone[b].off           = glm::vec3{l.off.x, -l.off.y, l.off.z};
    }
    applyPose(m, 0xffffffffu);
}

// ---- Weights ----

void ensureWeights()
{
    if (!st.rig)
    {
        return;
    }
    const int nv = st.rig->numVerts;
    if (st.weightsGen == st.docGen && static_cast<int>(st.weights.size()) == nv)
    {
        return;
    }
    st.weights.resize(static_cast<za::SizeT>(nv));
    for (int v = 0; v < nv; v++)
    {
        rigdata::VertWeights& w = st.weights[static_cast<za::SizeT>(v)];
        w                       = rigdata::VertWeights{};
        w.v                     = v;
        w.n                     = 1;
        w.bone[0]               = st.rig->vertBone[static_cast<za::SizeT>(v)];
        w.w[0]                  = 1.f;
    }
    for (const rigdata::VertWeights& o : st.doc.weights)
    {
        if (o.v >= 0 && o.v < nv)
        {
            st.weights[static_cast<za::SizeT>(o.v)] = o;
        }
    }
    if (static_cast<int>(st.selVerts.size()) != nv)
    {
        st.selVerts.clear();
        st.selVerts.resize(static_cast<za::SizeT>(nv), 0);
    }
    st.weightsGen = st.docGen;
}

rigdata::VertWeights& editWeights(int v)
{
    ensureWeights();
    za::SizeT at = 0;
    while (at < st.doc.weights.size() && st.doc.weights[at].v < v)
    {
        at++;
    }
    if (at == st.doc.weights.size() || st.doc.weights[at].v != v)
    {
        st.doc.weights.insert(st.doc.weights.begin() + static_cast<za::PtrDiffT>(at), st.weights[static_cast<za::SizeT>(v)]);
    }
    return st.doc.weights[at];
}

void normalizeVert(rigdata::VertWeights& w)
{
    // (the tiny dropped, the rest to make 1)
    int n = 0;
    for (int i = 0; i < w.n; i++)
    {
        if (w.w[i] > 0.001f)
        {
            w.bone[n] = w.bone[i];
            w.w[n]    = w.w[i];
            n++;
        }
    }
    w.n       = n;
    float sum = 0.f;
    for (int i = 0; i < w.n; i++)
    {
        sum += w.w[i];
    }
    if (sum <= 0.f)
    {
        w.n       = 1;
        w.bone[0] = st.rig->vertBone[static_cast<za::SizeT>(w.v)];
        w.w[0]    = 1.f;
        return;
    }
    for (int i = 0; i < w.n; i++)
    {
        w.w[i] /= sum;
    }
}

void setVertWeight(int v, int bone, float value)
{
    rigdata::VertWeights& w = editWeights(v);
    value                   = za::clamp(value, 0.f, 1.f);
    int at                  = -1;
    for (int i = 0; i < w.n; i++)
    {
        at = w.bone[i] == bone ? i : at;
    }
    if (at < 0)
    {
        if (w.n >= rigdata::maxWeights)
        {
            int least = 0;
            for (int i = 1; i < w.n; i++)
            {
                least = w.w[i] < w.w[least] ? i : least;
            }
            at = least;
        }
        else
        {
            at = w.n++;
        }
        w.bone[at] = bone;
        w.w[at]    = 0.f;
    }
    // The others share what is left, as they were among themselves.
    float others = 0.f;
    for (int i = 0; i < w.n; i++)
    {
        others += i == at ? 0.f : w.w[i];
    }
    for (int i = 0; i < w.n; i++)
    {
        if (i == at)
        {
            w.w[i] = value;
        }
        else
        {
            w.w[i] = others > 1e-6f ? w.w[i] / others * (1.f - value) : 0.f;
        }
    }
    if (others <= 1e-6f && value < 1.f && w.n == 1)
    {
        w.w[at] = 1.f; // (its only bone: kept whole)
    }
    normalizeVert(w);
    st.docGen++;
}

void assignSelected(int bone)
{
    if (!st.rig || bone < 0)
    {
        return;
    }
    ensureWeights();
    int n = 0;
    for (int v = 0; v < st.rig->numVerts; v++)
    {
        if (!st.selVerts[static_cast<za::SizeT>(v)])
        {
            continue;
        }
        rigdata::VertWeights& w = editWeights(v);
        w.n                     = 1;
        w.bone[0]               = bone;
        w.w[0]                  = 1.f;
        n++;
    }
    st.docGen++;
    touchedRig();
    say(va("%d vertices assigned to %s", n, st.rig->bones[bone].name));
}

void normalizeSelected()
{
    ensureWeights();
    for (int v = 0; st.rig && v < st.rig->numVerts; v++)
    {
        if (st.selVerts[static_cast<za::SizeT>(v)])
        {
            normalizeVert(editWeights(v));
        }
    }
    st.docGen++;
    touchedRig();
}

void selectByBone(int bone, bool add)
{
    ensureWeights();
    for (int v = 0; st.rig && v < st.rig->numVerts; v++)
    {
        const rigdata::VertWeights& w  = st.weights[static_cast<za::SizeT>(v)];
        bool                        on = false;
        for (int i = 0; i < w.n; i++)
        {
            on = on || (w.bone[i] == bone && w.w[i] > 0.f);
        }
        za::U8& s = st.selVerts[static_cast<za::SizeT>(v)];
        s         = on ? 1 : (add ? s : 0);
    }
}

void growSelection(bool grow)
{
    ensureWeights();
    if (st.nbrs.empty())
    {
        return;
    }
    za::Vector<za::U8> next = st.selVerts;
    for (za::SizeT v = 0; v < st.selVerts.size() && v < st.nbrs.size(); v++)
    {
        for (const int n : st.nbrs[v])
        {
            const za::U8 sn = st.selVerts[static_cast<za::SizeT>(n)];
            if (grow && sn)
            {
                next[v] = 1;
            }
            if (!grow && !sn)
            {
                next[v] = 0;
            }
        }
    }
    st.selVerts = next;
}

int mirrorVert(int v)
{
    if (st.restVerts.empty())
    {
        return -1;
    }
    const glm::vec3 p = st.restVerts[static_cast<za::SizeT>(v)];
    const glm::vec3 want{p.x, -p.y, p.z};
    int             best  = -1;
    float           bestD = 0.75f; // units
    for (za::SizeT i = 0; i < st.restVerts.size(); i++)
    {
        const float d = glm::length(st.restVerts[i] - want);
        if (d < bestD)
        {
            bestD = d;
            best  = static_cast<int>(i);
        }
    }
    return best;
}

void swingPlay()
{
    // (the subject held in the window's act, its timeline played from its start: Play, Space)
    Studio::Swing& sw = st.swing;
    sw.on             = timedPose(st.pdPose);
    sw.want           = sw.on;
    sw.pose           = st.pdPose;
    sw.kind           = st.pdKind;
    sw.klass          = st.pdClass;
    sw.t              = 0.f;
    sw.playing        = sw.on;
    sw.parked         = !sw.on;
}

} // namespace qvr::rigstudio::detail

namespace qvr::rigstudio
{

void init()
{
    Cmd_AddCommand("vr_rigstudio", open_f);
    Cmd_AddCommand("vr_rigstudio_close", close_f);
    Cmd_AddCommand("vr_rigstudio_select", select_f);
    Cmd_AddCommand("vr_rigstudio_rotate", rotate_f);
    Cmd_AddCommand("vr_rigstudio_move", move_f);
    Cmd_AddCommand("vr_rigstudio_key", key_f);
    Cmd_AddCommand("vr_rigstudio_frame", frame_f);
    Cmd_AddCommand("vr_rigstudio_source", source_f);
    Cmd_AddCommand("vr_rigstudio_seq_new", seqNew_f);
    Cmd_AddCommand("vr_rigstudio_seq_event", seqEvent_f);
    Cmd_AddCommand("vr_rigstudio_seq_set", seqSet_f);
    Cmd_AddCommand("vr_rigstudio_save", save_f);
    Cmd_AddCommand("vr_rigstudio_revert", revert_f);
    Cmd_AddCommand("vr_rigstudio_undo", undo_f);
    Cmd_AddCommand("vr_rigstudio_redo", redo_f);
    Cmd_AddCommand("vr_rigstudio_weight", weight_f);
    Cmd_AddCommand("vr_rigstudio_vertex", vertex_f);
    Cmd_AddCommand("vr_rigstudio_rest", rest_f);
    Cmd_AddCommand("vr_rigstudio_panel", panel_f);
    Cmd_AddCommand("vr_rigstudio_view", view_f);
    Cmd_AddCommand("vr_rigstudio_selverts", selverts_f);
    Cmd_AddCommand("vr_rigstudio_assign", assign_f);
    Cmd_AddCommand("vr_rigstudio_pose", pose_f);
    Cmd_AddCommand("vr_rigstudio_status", rigstudioStatus_f);
    Cmd_AddCommand("vr_rigstudio_count", count_f);
    Cmd_AddCommand("vr_rigstudio_test_subjects", testSubjects_f);
    Cmd_AddCommand("vr_rigstudio_test_aim", testAim_f);
    Cmd_AddCommand("vr_rigstudio_test_posekeys", testPoseKeys_f);
    Cmd_AddCommand("vr_rigstudio_test_offhand", testOffHand_f);
    Cmd_AddCommand("vr_rigstudio_test_xbowelbow", testElbow_f);
    Cmd_AddCommand("vr_rigstudio_test_armradius", testArmRadius_f);
    Cmd_AddCommand("vr_rigstudio_test_skinretry", testSkinRetry_f);
    Cmd_AddCommand("vr_rigstudio_test_offmodes", testOffModes_f);
    Cmd_AddCommand("vr_rigstudio_test_stretch", testStretch_f);
    Cmd_AddCommand("vr_rigstudio_test_typing", testTyping_f);
    Cmd_AddCommand("vr_rigstudio_test_rig2anim", testAnim_f);
    Cmd_AddCommand("vr_rigstudio_aim", aim_f);
    Cmd_AddCommand("vr_rigstudio_posekey", posekey_f);
    Cmd_AddCommand("vr_rigstudio_print", print_f);
    Cmd_AddCommand("vr_rigstudio_play", play_f);
    Cmd_AddCommand("vr_rigstudio_respawn", respawn_f);
    Cmd_AddCommand("vr_rigstudio_armour", armour_f);
    Cmd_AddCommand("vr_rigstudio_test_armour", testArmour_f);
    rigdata::registerCommands();
    rig2::init();  // the authored rig's commands (vr_rig2.cpp, vr_rig2_check.cpp)
    romInit();     // the Range of Motion's (vr_rigstudio_rom.cpp)
    aimLineInit(); // the aim lines' and Align's (vr_rigstudio_aimline.cpp)
    strikeInit();  // the strike timeline's and the ghosts' (vr_rigstudio_strike.cpp)
    qolInit();     // the posing helpers' (vr_rigstudio_qol.cpp)
    rigseq::registerCommands();
}

void shutdown()
{
    close();
    imgui::shutdown();
}

bool active()
{
    return st.open;
}

void beforeLoad()
{
    // (a map loading while open: its edicts cleared, the subject with them; staged again in the new one)
    st.staged     = false;
    st.subject    = 0;
    st.spawnAt    = -1.0;
    st.note       = posestudio::Note{};
    st.noteFrame  = -1;
    st.aim.placed = false; // (ahead of the new stage)
    qolBeforeLoad();
}

bool qcHold(int ent, int kind, int klass, glm::vec3& out)
{
    if (st.open && ent != st.subject && qolHold(ent, kind, klass, out))
    {
        return true; // (a Compare grid humanoid: held in the key; rigqol)
    }
    if (!st.open || ent != st.subject || st.subject <= 0)
    {
        return false;
    }
    st.subjKind             = kind;
    st.subjClass            = klass;
    Studio::Swing& sw       = st.swing;
    const bool     swinging = sw.on && sw.kind == kind && sw.klass == klass;
    if (swinging || (st.tool == Tool::PoseKeys && st.pdKind == kind && st.pdClass == klass))
    {
        // (the Pose Keys tool: held in the window's pose, a strike at its phase; Aim at the aim target. Swing: its
        // strike, played once from its start when its count changes, then held at the phase picked)
        // (played: the window's act when another of its kind and class is picked, so the timeline is the picked one's)
        const bool picked = timedPose(st.pdPose) && st.pdKind == kind && st.pdClass == klass;
        const int  pose   = swinging && !picked ? sw.pose : st.pdPose;
        if (sw.want && sw.seen)
        {
            sw.count++;
            sw.want = false;
        }
        sw.seen         = true;
        const int phase = agpose::isStrike(pose) && pose == st.pdPose ? st.pdPhase : 0;
        const int timed = timedPose(pose) ? pose : -1;
        if (timed != sw.heldPose)
        {
            // (another act held, or none: its timeline from its picked phase's key, paused)
            sw.heldPose = timed;
            sw.timed    = false;
            sw.parked   = sw.parked || !sw.playing;
        }
        sw.heldPhase = phase;
        out          = glm::vec3{static_cast<float>(pose), static_cast<float>(phase), static_cast<float>(sw.count)};
        if (pose == agpose::Dazzle)
        {
            // (the Dazzle Shield: QC never holds it; the shield is the subject's .vr_ag_dazzle_hold, holdSubject;
            // Subject Aims: its gun at the aim target as a dazzled enemy firing holds it)
            out = glm::vec3{st.aim.on ? static_cast<float>(agpose::Aim) : -1.f, 0.f, 0.f};
        }
        return true;
    }
    out         = glm::vec3{st.aim.on ? static_cast<float>(agpose::Aim) : -1.f, 0.f, 0.f};
    sw.seen     = st.aim.on;
    sw.heldPose = -1;
    sw.timed    = false;
    return true;
}

glm::vec3 strikeQuery(int ent)
{
    return detail::strikeQuery(ent);
}

void serverFrame()
{
    subjectTestTick();
    armourTestTick();
    if (!st.open || !inGame())
    {
        return;
    }
    if (st.wantMap && ZA_STRCMP(sv.name, vr_rigstudio_map.string) != 0)
    {
        return; // (the room not loaded yet)
    }
    st.wantMap = false;
    const progs::ServerVm vm;
    edict_t*              p = progs::playerEdict();
    p->v.flags              = static_cast<float>(static_cast<int>(p->v.flags) | FL_GODMODE | FL_NOTARGET);
    if (!st.staged)
    {
        findStage();
        st.spawnAt = sv.qcvm.time + 0.1;
        return;
    }
    if (st.spawnAt >= 0.0 && sv.qcvm.time >= st.spawnAt)
    {
        makeSubject();
    }
    if (edict_t* e = subjectEdict())
    {
        holdSubject(e);
    }
    qolServerFrame(); // (the Compare grid: rigqol)
    strikeServerFrame();
}

void clientFrame()
{
    if (!st.open)
    {
        return;
    }
    if (VR_IsActive())
    {
        close(); // (a headset session began: the studio is flat-screen only)
        return;
    }
    imgui::want(true);
    mockFeed(); // (the tests' mouse, before ImGui's frame takes its events)
    if (!imgui::beginFrame())
    {
        return;
    }
    // The Pose Keys tool: the window's key the subject's (its kind, its weapon's class; entered: the pose it is in, Aim
    // with the aim target on), unless Follow the Subject is off
    if (st.tool == Tool::PoseKeys && st.pdFollow && st.subjKind >= 0 && st.subjClass >= 0)
    {
        const bool entered = st.lastTool != Tool::PoseKeys;
        st.pdKind          = st.subjKind;
        st.pdClass         = st.subjClass;
        int       poses[agpose::NumPoses];
        const int np = agpose::posesOf(st.pdClass, poses, agpose::NumPoses);
        bool      ok = false;
        for (int i = 0; i < np; i++)
        {
            ok = ok || poses[i] == st.pdPose;
        }
        if (entered || !ok)
        {
            st.pdPose = st.aim.on ? agpose::Aim : agpose::Carry;
        }
    }
    if (st.tool != Tool::PoseKeys && st.lastTool == Tool::PoseKeys && st.dragging &&
        (st.dragKind == 11 || st.dragKind == 12))
    {
        posestudio::deskEnd(true);
        st.dragging = false;
        st.dragKind = 0;
    }
    st.lastTool = st.tool;
    // The mouse free and shown (the game's own look held: its input is the studio's)
    if (SDL_GetRelativeMouseMode())
    {
        SDL_SetRelativeMouseMode(SDL_FALSE);
    }
    if (SDL_ShowCursor(SDL_QUERY) != SDL_ENABLE)
    {
        SDL_ShowCursor(SDL_ENABLE);
    }
    // The subject's model
    if (inGame() && st.subject > 0 && st.subject < cl_max_edicts && cl_entities)
    {
        const entity_t& e = cl_entities[st.subject];
        if (e.model && e.model->type == mod_alias && !ZA_STRSTR(e.model->name, "#rig2")) // (not its authored rig's drawing)
        {
            takeModel(e.model);
        }
    }
    // The layers' cvars as the toggles have them
    if (!st.keptLayers)
    {
        st.keepIk      = vr_agrunt_ik.value;
        st.keepLegs    = vr_aglegs.value;
        st.keepUpper   = vr_agrunt_upper.value;
        st.keepLerp    = r_lerpmodels.value;
        st.keepKicks   = vr_hit_react.value;
        st.layerArms   = st.keepIk != 0.f;
        st.layerLegs   = st.keepLegs != 0.f;
        st.layerUpper  = st.keepUpper != 0.f;
        st.layerSmooth = st.keepLerp == 3.f;
        st.layerKicks  = st.keepKicks != 0.f;
        st.keptLayers  = true;
    }
    // Playback
    if (st.playing && st.source != Source::Rest)
    {
        const float fps = st.source == Source::Seq && curSeq() ? curSeq()->fps : 10.f;
        setFrame(st.frame + static_cast<float>(host_frametime) * fps * st.speed);
        if (st.source == Source::Seq && curSeq() && !curSeq()->loop && st.frame >= timelineLength() - 1.f && !st.loop)
        {
            st.playing = false;
        }
        if (st.source == Source::Anim && !st.loop && st.frame >= timelineLength() - 1.f)
        {
            st.playing = false;
        }
    }
    if (st.rig && hdrOf())
    {
        buildGeometry();
        ensureWeights();
        romFrame(); // (Range of Motion: its pose, the authored rig's drawing)
        evaluate(st.frame, st.F, st.P, true);
        bool armsTouched = false;
        for (int b = 0; b < st.numBones; b++)
        {
            armsTouched = armsTouched || st.live[b].rot != glm::vec3{0.f} || st.live[b].off != glm::vec3{0.f};
        }
        if (const rigdata::AnimOverride* o = st.source == Source::Anim ? curOverride(false) : nullptr)
        {
            for (const rigdata::Track& t : o->tracks)
            {
                armsTouched = armsTouched || (!t.keys.empty() && rigseq::armBone(*st.rig, t.bone));
            }
        }
        // (the game's arms on the pose's arm bones: the rest pose posed by hand, an animation's arm changes, a
        // sequence's Arms; else on the weapons as the game poses them)
        st.armsLayer = st.source == Source::Seq ? (curSeq() && curSeq()->arms) : (st.source == Source::Rest || armsTouched);
        poseGeometry();
        if (st.tool == Tool::PoseKeys)
        {
            rigseq::setStudio(0, nullptr, 0, false); // (Pose Keys: the game's own pose drawn, its frame and its arms)
        }
        else
        {
            rigseq::setStudio(st.subject, st.F, st.numBones, st.armsLayer);
        }
    }
    viewport();
    windows();
    aimTestTick(); // (the tests' steps: after the frame's note and drags)
    pkTestTick();
    offTestTick();
    elbowTestTick();
    armRadiusTestTick();
    offModesTestTick();
    stretchTestTick();
    typingTestTick();
    animTestTick();
    strikeTestTick();
    aimLineFrame(); // (Align to Target's steps and its test's)
    qolFrame();     // (the posing helpers: rigqol)
}

namespace
{
bool vrOn = false; // seat-shared: the VR Pose Studio's bone pages hold the document (vrBind; one flat studio)
}

bool vrBind(int ent)
{
    if (st.open || !cl_entities || ent <= 0 || ent >= cl_max_edicts || !inGame())
    {
        vrOn = false;
        return false;
    }
    const entity_t& e = cl_entities[ent];
    if (e.model && e.model->type == mod_alias && !ZA_STRSTR(e.model->name, "#rig2"))
    {
        takeModel(e.model); // (the same model: its document kept, edits and all)
        st.subject = ent;
    }
    vrOn = st.rig != nullptr && st.subject == ent;
    return vrOn;
}

bool vrBound()
{
    return vrOn && !st.open;
}

void vrFrame()
{
    if (!vrBound())
    {
        return;
    }
    if (st.playing && st.source != Source::Rest)
    {
        const float fps = st.source == Source::Seq && curSeq() ? curSeq()->fps : 10.f;
        setFrame(st.frame + static_cast<float>(host_frametime) * fps * st.speed);
        const bool loops = st.source == Source::Seq ? (curSeq() && curSeq()->loop) : st.loop;
        if (!loops && st.frame >= timelineLength() - 1.f)
        {
            st.playing = false;
        }
    }
    if (!st.rig || !hdrOf())
    {
        return;
    }
    buildGeometry();
    ensureWeights();
    evaluate(st.frame, st.F, st.P, true);
    bool armsTouched = false;
    for (int b = 0; b < st.numBones; b++)
    {
        armsTouched = armsTouched || st.live[b].rot != glm::vec3{0.f} || st.live[b].off != glm::vec3{0.f};
    }
    if (const rigdata::AnimOverride* o = st.source == Source::Anim ? curOverride(false) : nullptr)
    {
        for (const rigdata::Track& t : o->tracks)
        {
            armsTouched = armsTouched || (!t.keys.empty() && rigseq::armBone(*st.rig, t.bone));
        }
    }
    st.armsLayer = st.source == Source::Seq ? (curSeq() && curSeq()->arms) : (st.source == Source::Rest || armsTouched);
    poseGeometry();
    rigseq::setStudio(st.subject, st.F, st.numBones, st.armsLayer);
}

void vrUnbind()
{
    if (vrOn && !st.open)
    {
        rigseq::setStudio(0, nullptr, 0, false); // (the game's own pose drawn again)
        st.playing = false;
    }
    vrOn = false;
}

int vrUndoDepth()
{
    return static_cast<int>(st.undo.size());
}

void vrUndoTo(int depth)
{
    for (int i = 0; i<maxUndo&& static_cast<int>(st.undo.size())> depth; i++)
    {
        undo();
    }
    for (int i = 0; i < maxUndo && static_cast<int>(st.undo.size()) < depth && !st.redo.empty(); i++)
    {
        redo();
    }
}

bool pinned(const entity_t* e, const void* aliashdr, short* pose1, short* pose2, float* blend)
{
    if ((!st.open && !vrBound()) || st.subject <= 0 || !cl_entities || e != &cl_entities[st.subject] || !st.rig ||
        (st.open && st.tool == Tool::PoseKeys))
    {
        return false; // (Pose Keys: the frame the game holds it in: a run's stride, the pickup's kneel)
    }
    const auto* hdr = static_cast<const aliashdr_t*>(aliashdr);
    if (st.basePose1 >= hdr->numposes || st.basePose2 >= hdr->numposes)
    {
        return false;
    }
    *pose1 = static_cast<short>(st.basePose1);
    *pose2 = static_cast<short>(st.basePose2);
    *blend = st.baseBlend;
    return true;
}

bool wantsNotes()
{
    return st.open;
}

void note(const posestudio::Note& n)
{
    if (st.open && n.ent == st.subject)
    {
        st.note      = n;
        st.noteFrame = host_framecount;
        ghostNote();
    }
    else if (st.open)
    {
        qolNote(n); // (a Compare grid humanoid's arms: rigqol)
    }
}

bool wantsDrawn(const entity_t* e)
{
    return st.open && st.subject > 0 && cl_entities && e == &cl_entities[st.subject] && st.tool == Tool::PoseKeys;
}

void drawn(const entity_t* e, int numBones, const rigpose::Rigid* posed, const rigpose::Rigid* kick)
{
    if (!wantsDrawn(e) || numBones > maxBones)
    {
        return;
    }
    drawnPose.frame    = host_framecount;
    drawnPose.ent      = st.subject;
    drawnPose.numBones = numBones;
    for (int i = 0; i < numBones; i++)
    {
        // (as the rows draw it: p' = K (R p + t) + k)
        rigpose::Rigid d = posed[i];
        if (kick)
        {
            d.rot = glm::normalize(kick[i].rot * posed[i].rot);
            d.pos = kick[i].rot * posed[i].pos + kick[i].pos;
        }
        drawnPose.F[i] = d;
    }
}

float fov(float basefov)
{
    return qolFov(basefov);
}

} // namespace qvr::rigstudio

// V_CalcRefdef: the studio's camera over the view.
extern "C" int VR_RigStudioView(float* origin, float* angles)
{
    if (!st.open || !inGame() || !st.staged)
    {
        return 0;
    }
    cameraView(origin, angles);
    return 1;
}

extern "C" int VR_RigStudioHolds(void)
{
    return 0; // (the scene runs on: the subject's arms are the server's poses each frame; its AI is frozen)
}
