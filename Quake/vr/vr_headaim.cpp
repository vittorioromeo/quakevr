// vr_headaim.cpp -- a monster's head turned to its target while it fires (vr_headaim.hpp).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "console.h"
#include "cmd.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "Zancle/Base/SizeT.hpp"
#include "vr_geom.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_client.hpp"
#include "vr_headaim.hpp"
#include "cvars/vr_cvars_misc_m.hpp"

namespace qvr::headaim
{
namespace
{

// The models whose firing frames look away (vr_monster_head_aim_frames: each frame's head yaw from its body's
// forward), the frames (first, last: QC's $frame order) and the frames' look-away it turns back at most (degrees).
struct Aimed
{
    const char* model;
    int         first, last;
};
// soldier.mdl's shoot1..shoot9 (army_atk1..9: his head 6-13 degrees to his right of where he faces, his chest turned
// 40-65 away, as he fires).
const Aimed aimed[] = {
    {"progs/soldier.mdl", 81, 89},
    // enforcer.mdl's attack1..attack10 (enf_atk1..: his head 10-24 degrees to his right as he fires; the armed
    // humanoids are their own models)
    {"progs/enforcer.mdl", 31, 40},
};
constexpr float turnMost = 60.f; // degrees: at most this much turned back (a frame's own glance past it is its own)

[[nodiscard]] const Aimed* aimedOf(const qmodel_t* model)
{
    if (!model || model->type != mod_alias)
    {
        return nullptr;
    }
    for (const Aimed& a : aimed)
    {
        if (!q_strcasecmp(model->name, a.model))
        {
            return &a;
        }
    }
    return nullptr;
}

// Whether `pose` (the model's) is one of `a`'s firing frames'.
[[nodiscard]] bool firingPose(const aliashdr_t* hdr, const Aimed& a, int pose)
{
    for (int f = a.first; f <= a.last && f < hdr->numframes; f++)
    {
        const maliasframedesc_t& d = hdr->frames[f];
        if (pose >= d.firstpose && pose < d.firstpose + za::max(d.numposes, 1))
        {
            return true;
        }
    }
    return false;
}

// Its share now (0..1): its lerp's poses' (a firing frame 1), mixed by how far the lerp has gone.
[[nodiscard]] float shareOf(const entity_t* e, const Aimed& a)
{
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e->model));
    if (!hdr)
    {
        return 0.f;
    }
    const float from = firingPose(hdr, a, e->previouspose) ? 1.f : 0.f;
    const float to   = firingPose(hdr, a, e->currentpose) ? 1.f : 0.f;
    const float blend = e->lerptime > 0.f ? za::clamp(static_cast<float>(cl.time - e->lerpstart) / e->lerptime, 0.f, 1.f)
                                          : 1.f;
    return from + (to - from) * blend;
}

// The yaw (degrees) of where a bone turned by `rot` (rest -> pose) faces, from the model's forward (+x).
[[nodiscard]] float facingYaw(const glm::quat& rot)
{
    return geom::yawOf(rot * glm::vec3{1.f, 0.f, 0.f});
}

// vr_monster_head_aim_frames <model>: each frame's head, chest and pelvis yaw (degrees, + to its left) from its
// rig's rest, eight to a line; the frames turned back (aimed) marked *.
void frames_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_monster_head_aim_frames <model>: e.g. progs/soldier.mdl (a model this map loaded)\n");
        return;
    }
    qmodel_t* model = nullptr;
    for (int i = 1; i < MAX_MODELS && cl.model_precache[i]; i++)
    {
        if (!q_strcasecmp(cl.model_precache[i]->name, Cmd_Argv(1)))
        {
            model = cl.model_precache[i];
        }
    }
    const ragdoll::Rig* rig = model && model->type == mod_alias ? ragdoll::rigFor(model) : nullptr;
    if (!rig || rig->head < 0)
    {
        Con_Printf("headaim: %s: not loaded, not an alias model or no rig with a head\n", Cmd_Argv(1));
        return;
    }
    int chest = -1;
    for (int b = 0; b < rig->numBones; b++)
    {
        chest = chest < 0 && rig->bones[b].role == modelmeta::BoneRole::Chest ? b : chest;
    }
    const auto*  hdr = static_cast<const aliashdr_t*>(Mod_Extradata(model));
    const Aimed* a   = aimedOf(model);
    Con_Printf("headaim: %s: %d frames, head bone %d, chest %d (frame head/chest/pelvis yaw, degrees)\n",
               model->name,
               hdr->numframes,
               rig->head,
               chest);
    char line[512] = {};
    for (int f = 0; f < hdr->numframes; f++)
    {
        const int pose = ragdoll::poseOfFrame(model, f);
        if (pose < 0 || pose >= rig->numPoses)
        {
            continue;
        }
        const float head   = facingYaw(rigpose::key(*rig, pose, rig->head).rot);
        const float chestY = chest >= 0 ? facingYaw(rigpose::key(*rig, pose, chest).rot) : 0.f;
        const float root   = facingYaw(rigpose::key(*rig, pose, 0).rot);
        const bool  on     = a && f >= a->first && f <= a->last;
        char        one[64];
        q_snprintf(one, sizeof(one), " %s%s %.0f/%.0f/%.0f", hdr->frames[f].name, on ? "*" : "", head, chestY, root);
        q_strlcat(line, one, sizeof(line));
        if (f % 8 == 7 || f == hdr->numframes - 1)
        {
            Con_Printf("headaim:%s\n", line);
            line[0] = 0;
        }
    }
}

} // namespace

bool wanted(const entity_t* e)
{
    if (vr_monster_head_aim.value <= 0.f || !e || client::entityNumber(e) <= 0)
    {
        return false;
    }
    const Aimed* a = aimedOf(e->model);
    if (vr_monster_head_aim_debug.value >= 2.f && e->model)
    {
        Con_Printf("headaim: asked ent %d %s frame %d poses %d %d\n",
                   client::entityNumber(e),
                   e->model->name,
                   e->frame,
                   e->previouspose,
                   e->currentpose);
    }
    return a && shareOf(e, *a) > 0.f;
}

bool turn(const entity_t* e, const ragdoll::Rig& rig, const rigpose::Rigid* posed, rigpose::Rigid* out)
{
    const Aimed* a = aimedOf(e->model);
    if (!a || rig.head < 0 || rig.head >= rig.numBones)
    {
        return false;
    }
    const float share = shareOf(e, *a) * za::clamp(vr_monster_head_aim.value, 0.f, 1.f);
    if (share <= 0.f)
    {
        return false;
    }
    // Its head's yaw from its forward as drawn, turned back about its neck (the head's posed pivot), level.
    const rigpose::Rigid& h    = posed[rig.head];
    const float           back = -za::clamp(facingYaw(h.rot), -turnMost, turnMost) * share;
    const glm::vec3       neck = rigpose::apply(h, rig.bones[rig.head].pivot);
    if (vr_monster_head_aim_debug.value != 0.f)
    {
        Con_Printf("headaim: ent %d frame %d share %.2f, its head %.1f deg from its forward, turned back %.1f\n",
                   client::entityNumber(e),
                   e->frame,
                   share,
                   facingYaw(h.rot),
                   back);
    }
    rigpose::Rigid t;
    t.rot = glm::angleAxis(glm::radians(back), glm::vec3{0.f, 0.f, 1.f});
    t.pos = neck - t.rot * neck;
    for (int b = 0; b < rig.numBones; b++)
    {
        // (the head and every bone on it: a helmet, a jaw)
        int up = b;
        while (up >= 0 && up != rig.head)
        {
            up = rig.bones[up].parent;
        }
        if (up == rig.head)
        {
            const rigpose::Rigid o = out[b];
            out[b].rot             = o.rot * t.rot;
            out[b].pos             = o.rot * t.pos + o.pos;
        }
    }
    return true;
}

void registerCommands()
{
    Cmd_AddCommand("vr_monster_head_aim_frames", frames_f);
}

} // namespace qvr::headaim
