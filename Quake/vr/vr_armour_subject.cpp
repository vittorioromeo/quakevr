#include "vr_armour_subject.hpp"
#include "vr_progs.hpp"
#include "vr_agarmor.hpp"
#include "vr_agarmor_plate.hpp"
#include "cvars/vr_cvars_armourstudio.hpp"

#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "cvar.h"

#include "gl_model.h"
#include "world.h"

#include "host.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"


namespace qvr::armourstudio::hosted
{
namespace
{
constexpr float subjectAhead = 72.f; // units in front of you

// The model's animations read again (a new model).
void readAnims(Anims& anims, const qmodel_t* m)
{
    anims.model = m;
    anims.count = 0;
    anims.group = -1;
    const auto* hdr = m && m->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(const_cast<qmodel_t*>(m)))
                                                : nullptr;
    // (the generated vr models' frames have no names: the Quake model they were made from names them, frame for frame)
    constexpr const char* sources[][2] = {{"progs/vrgrunt.mdl", "progs/soldier.mdl"},
                                          {"progs/vrenforcer.mdl", "progs/enforcer.mdl"},
                                          {"progs/vrknight.mdl", "progs/knight.mdl"},
                                          {"progs/vrhknight.mdl", "progs/hknight.mdl"}};
    const aliashdr_t*     named        = hdr;
    for (const auto& s : sources)
    {
        const bool unnamed = hdr && hdr->numframes > 0 &&
                             (!hdr->frames[0].name[0] || !ZA_STRNCMP(hdr->frames[0].name, "frame", 5));
        qmodel_t*  src     = unnamed && !ZA_STRCMP(m->name, s[0]) ? Mod_ForName(s[1], false) : nullptr;
        named              = src && src->type == mod_alias ? static_cast<const aliashdr_t*>(Mod_Extradata(src)) : named;
    }
    char lastKey[16]{};
    for (int i = 0; hdr && i < hdr->numframes; i++)
    {
        char name[16];
        q_strlcpy(name, named && i < named->numframes ? named->frames[i].name : hdr->frames[i].name, sizeof(name));
        za::SizeT n = ZA_STRLEN(name);
        while (n > 0 && ((name[n - 1] >= '0' && name[n - 1] <= '9') || name[n - 1] == '_'))
        {
            name[--n] = '\0';
        }
        Anim* last = anims.count > 0 ? &anims.list[anims.count - 1] : nullptr;
        if (last && !ZA_STRCMP(lastKey, name))
        {
            last->frames++;
            continue;
        }
        q_strlcpy(lastKey, name, sizeof(lastKey));
        if (anims.count >= maxAnims)
        {
            break;
        }
        Anim& a = anims.list[anims.count++];
        q_strlcpy(a.name, name[0] ? name : "frame", sizeof(a.name));
        a.first  = i;
        a.frames = 1;
    }
}

// The subject's frame while vr_armourstudio_anim plays (the QC holds its stand frame otherwise: vr_armedgrunt_pose.qc):
// the animation picked, played at 10 frames a second times its speed, or paused on vr_armourstudio_anim_frame.
void playAnim(edict_t* e, Anims& anims)
{
    const int       mi = static_cast<int>(e->v.modelindex);
    const qmodel_t* m  = mi > 0 && mi < MAX_MODELS ? sv.models[mi] : nullptr;
    if (m != anims.model)
    {
        readAnims(anims, m);
    }
    if (!vr_armourstudio_anim.value || anims.count == 0)
    {
        anims.group = -1;
        return;
    }
    const int   group = za::clamp(static_cast<int>(vr_armourstudio_anim_group.value), 0, anims.count - 1);
    const Anim& a     = anims.list[group];
    if (group != anims.group)
    {
        anims.group = group;
        anims.pos   = 0.0;
        Cvar_SetValueQuick(&vr_armourstudio_anim_frame, 0.f);
    }
    if (vr_armourstudio_anim_play.value)
    {
        anims.pos += host_frametime * 10.0 * static_cast<double>(vr_armourstudio_anim_speed.value);
        anims.pos -= static_cast<double>(a.frames) * ZA_MATH_FLOOR(anims.pos / static_cast<double>(a.frames));
        const int shown = za::clamp(static_cast<int>(anims.pos), 0, a.frames - 1);
        if (static_cast<int>(vr_armourstudio_anim_frame.value) != shown)
        {
            Cvar_SetValueQuick(&vr_armourstudio_anim_frame, static_cast<float>(shown));
        }
    }
    else
    {
        anims.pos = za::clamp(static_cast<double>(static_cast<int>(vr_armourstudio_anim_frame.value)),
                              0.0,
                              static_cast<double>(a.frames - 1));
    }
    e->v.frame = static_cast<float>(a.first + za::clamp(static_cast<int>(anims.pos), 0, a.frames - 1));
}


} // namespace
void clear(int seat)
{
    if (sv.active)
    {
        const progs::ServerVm vm;
        const func_t          fn     = progs::findFunction("VR_ArmourStudio_Spawn");
        edict_t*              player = progs::loopbackPlayer(seat);
        if (fn && player)
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(player);
            G_FLOAT(OFS_PARM0)     = -1.f;
            G_FLOAT(OFS_PARM1)     = 0.f;
            PR_ExecuteProgram(fn);
        }
    }
}
int spawn(int seat, int qcKind, int beast, Placement& st)
{
    int num = 0;
    {
        const progs::ServerVm vm;
        // (a beast: by its model, VR_ArmourStudio_SpawnBeast; a humanoid: its row)
        const func_t fn     = progs::findFunction(beast >= 0 ? "VR_ArmourStudio_SpawnBeast" : "VR_ArmourStudio_Spawn");
        edict_t*     player = progs::loopbackPlayer(seat);
        if (fn && player)
        {
            pr_global_struct->time = qcvm->time;
            pr_global_struct->self = EDICT_TO_PROG(player);
            if (beast >= 0)
            {
                G_INT(OFS_PARM0) = PR_SetEngineString(beastarmour::kindModel(beast)); // (kept for good: vr_beastarmour.cpp)
            }
            else
            {
                G_FLOAT(OFS_PARM0) = static_cast<float>(qcKind);
            }
            G_FLOAT(OFS_PARM1) = subjectAhead;
            PR_ExecuteProgram(fn);
            edict_t* made = PROG_TO_EDICT(G_INT(OFS_RETURN));
            num           = made && made != sv.qcvm.edicts ? NUM_FOR_EDICT(made) : 0;
        }
    }

    if (num)
    {
        const progs::ServerVm vm;
        const edict_t*        e      = progs::edictAt(num);
        const edict_t*        player = progs::loopbackPlayer(seat);
        if (e && player)
        {
            float       dx = e->v.origin[0] - player->v.origin[0], dy = e->v.origin[1] - player->v.origin[1];
            const float len = za::sqrt(dx * dx + dy * dy);
            dx              = len > 1e-3f ? dx / len : 1.f;
            dy              = len > 1e-3f ? dy / len : 0.f;
            st.placedFwd[0] = dx;
            st.placedFwd[1] = dy;
            for (int c = 0; c < 3; c++)
            {
                st.placed[c] = e->v.origin[c];
            }
        }
    }

    return num;
}
void pose(int seat, int subject, const Placement& st, Anims& anims)
{
    const progs::ServerVm vm;
    edict_t*              e      = progs::edictAt(subject);
    const edict_t*        player = progs::loopbackPlayer(seat);
    if (e && player)
    {
        // Its place: where it was put, moved by the Subject's position rows (away from you, to your left, up; a
        // better look from another angle, his note 2026-11-27); never written to armour.txt.
        const float fx = st.placedFwd[0], fy = st.placedFwd[1];
        const float ax = vr_armourstudio_subject_x.value, ay = vr_armourstudio_subject_y.value,
                    az      = vr_armourstudio_subject_z.value;
        const float want[3] = {st.placed[0] + fx * ax - fy * ay, st.placed[1] + fy * ax + fx * ay, st.placed[2] + az};
        if (want[0] != e->v.origin[0] || want[1] != e->v.origin[1] || want[2] != e->v.origin[2])
        {
            for (int c = 0; c < 3; c++)
            {
                e->v.origin[c] = want[c];
            }
            SV_LinkEdict(e, false);
        }
        const float dx = player->v.origin[0] - e->v.origin[0], dy = player->v.origin[1] - e->v.origin[1];
        e->v.angles[1]  = za::atan2(dy, dx) * (180.f / 3.14159265f) + vr_armourstudio_turn.value;
        e->v.angles[0]  = vr_armourstudio_subject_pitch.value; // (tipped and rolled: its tops and undersides in view)
        e->v.angles[2]  = vr_armourstudio_subject_roll.value;
        e->v.takedamage = DAMAGE_NO; // (its start, a few frames after its spawn, makes it take damage)
        playAnim(e, anims);
    }
}
void kill(int seat, int subject)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    if (!e)
        return;
    const func_t fn     = progs::findFunction("Killed");
    edict_t*     player = progs::loopbackPlayer(seat);
    if (fn && player)
    {
        e->v.takedamage        = DAMAGE_AIM;
        e->v.health            = -10.f; // (not gibbed: below -35)
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(player);
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        G_INT(OFS_PARM1)       = EDICT_TO_PROG(player);
        PR_ExecuteProgram(fn);
    }
}
bool valid(int subject)
{
    const progs::ServerVm vm;
    return subject > 0 && sv.active && progs::edictAt(subject) != nullptr;
}
int frame(int subject)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    return e ? static_cast<int>(e->v.frame) : -1;
}
const char* model(int subject)
{
    const progs::ServerVm vm;
    const edict_t*        e  = progs::edictAt(subject);
    const int             mi = e ? static_cast<int>(e->v.modelindex) : 0;
    return mi > 0 && mi < MAX_MODELS && sv.models[mi] ? sv.models[mi]->name : "";
}
beastarmour::JunctionCheck checkJunction(int subject, int slot, int pieces)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    return e ? beastarmour::checkJunction(e, slot, pieces) : beastarmour::JunctionCheck{};
}
int cuirassGroup(int subject)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    return e ? beastarmour::cuirassGroup(e) : 0;
}
bool partFrame(int subject, int pieces, int part, glm::vec3& centre, glm::mat3& parent)
{
    const progs::ServerVm vm;
    auto*                 e = progs::edictAt(subject);
    return e && beastarmour::partFrame(e, pieces, part, centre, parent);
}
void plateWhere(int subject, int code, int what, float* out)
{
    const progs::ServerVm vm;
    if (auto* e = progs::edictAt(subject))
        beastarmour::plateWhere(e, code, what, out);
}
extern constexpr Subject
    subject{.give          = agarmor::detail::giveHosted,
            .pieces        = agarmor::entityPieces,
            .debug         = agarmor::detail::debugHosted,
            .armourFrame   = agarmor::detail::partFrameHosted,
            .spawn         = spawn,
            .clear         = clear,
            .pose          = pose,
            .frame         = frame,
            .model         = model,
            .valid         = valid,
            .kill          = kill,
            .checkJunction = checkJunction,
            .plateWhere    = plateWhere,
            .partFrame     = partFrame,
            .cuirassGroup  = cuirassGroup};
} // namespace qvr::armourstudio::hosted
