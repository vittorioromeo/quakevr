#include "vr_pose_subject.hpp"
#include "vr_progs.hpp"
#include "vr_rigstudio.hpp"
#include "vr_geom.hpp"
#include "vr_toolgun_armed.hpp"
#include "vr_box3d.hpp"
#include "console.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::posestudio::pages::hosted
{
namespace A = toolgun::armed;
namespace
{
constexpr float dazzlePeriod = 3.f; // s: the Dazzle Shield's Live rise and fall (the Rig Studio's)

[[nodiscard]] edict_t* subjectEdict(int ent)
{
    if (!sv.active || ent <= svs.maxclients || ent >= qcvm->num_edicts)
    {
        return nullptr;
    }
    edict_t* e = EDICT_NUM(ent);
    return e->free ? nullptr : e;
}

int kindOf(const char* model)
{
    int kind = -1;
    for (int k = 0; k < A::kindCount(); ++k)
        if (!ZA_STRCMP(model, A::kindModel(k)))
            kind = k;
    return kind;
}
} // namespace
int previewKind(int ent)
{
    const progs::ServerVm vm;
    auto*                 e = subjectEdict(ent);
    if (!e)
        return -1;
    A::refresh();
    return kindOf(PR_GetString(e->v.model));
}
Sample sample(int ent)
{
    const progs::ServerVm vm;
    auto*                 e = subjectEdict(ent);
    if (!e)
        return {};
    const auto& f = progs::fields();
    return {geom::vec(e->v.origin),
            static_cast<int>(progs::fieldFloatOr(e, f.vr_ag_code, 0.f)),
            progs::fieldFloatOr(e, f.vr_rs_aimon, 0.f) != 0.f,
            true};
}
void seed(int ent, Choice& choice)
{
    const progs::ServerVm vm;
    edict_t*              e = subjectEdict(ent);
    if (!e)
    {
        return;
    }
    choice = Choice{ent, false, -1, -1, 0, choice.bayonet, 0, agarmor::allPieces, choice.piece, choice.respawns};
    const char* model = PR_GetString(e->v.model);
    choice.kind       = kindOf(model);
    // (its weapons: the right's code as QC kept it; the left's found by its model among the codes that pair with it)
    const progs::FieldOffsets& f = progs::fields();
    choice.weapon                = static_cast<int>(progs::fieldFloatOr(e, f.vr_ag_code, e->v.weapon));
    choice.weapon                = choice.weapon == 0 ? -1 : choice.weapon;
    choice.weapon2               = 0;
    const int prop2              = f.vr_ag_prop2 >= 0 ? progs::fieldInt(e, f.vr_ag_prop2) : 0;
    if (prop2 && choice.kind >= 0)
    {
        const char* m2 = PR_GetString(PROG_TO_EDICT(prop2)->v.model);
        for (int i = 0; i < A::weaponCount() && choice.weapon2 == 0; i++)
        {
            const int c = A::weaponCode(i);
            if (A::fits(choice.kind, c) && A::pairs(choice.kind, choice.weapon, c) && !ZA_STRCMP(m2, A::weaponModel(c)))
            {
                choice.weapon2 = c;
            }
        }
    }
    choice.armour    = za::clamp(static_cast<int>(progs::fieldFloatOr(e, progs::fields().vr_ar_type, 0.f)), 0, 3);
    const int pieces = agarmor::entityPieces(ent) & agarmor::allPieces;
    choice.pieces    = choice.armour > 0 ? pieces : agarmor::allPieces;
    Con_Printf("posestudio: subject %d: %s (%s, %s; kinds %d), weapons %d %d\n",
               ent,
               choice.kind >= 0 ? A::kindName(choice.kind) : "no armed kind",
               PR_GetString(e->v.classname),
               model,
               A::kindCount(),
               choice.weapon,
               choice.weapon2);
}


namespace
{
bool removeSubject(int seat, edict_t* e)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player || !e)
        return false;
    const func_t fn = progs::findFunction("VR_RigStudio_Remove");
    if (!fn)
        return false;
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(player);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
    // Check here. The next spawn may reuse this slot immediately during map startup.
    return e->free != 0;
}

edict_t* spawnSubject(int kind, int first, int second, const glm::vec3& at, float yaw)
{
    return box3d::spawnClass(A::kindSpawn(kind),
                             at,
                             glm::vec3{0.f, yaw, 0.f},
                             nullptr,
                             "weapon",
                             static_cast<float>(first),
                             false,
                             0.f,
                             "weapon2",
                             static_cast<float>(second));
}
} // namespace

int replace(int seat, int ent, const Choice& choice)
{
    const progs::ServerVm vm;
    auto*                 e = subjectEdict(ent);
    if (!e)
        return -1;
    const glm::vec3 at  = geom::vec(e->v.origin);
    const float     yaw = e->v.angles[1];
    if (!removeSubject(seat, e))
        return -1;
    auto* made = spawnSubject(choice.kind, choice.weapon, choice.weapon2, at, yaw);
    if (!made)
        return 0;
    return NUM_FOR_EDICT(made);
}

void removePreview(int seat, int ent)
{
    const progs::ServerVm vm;
    removeSubject(seat, subjectEdict(ent));
}

int addPreview(int kind, int first, int second, const glm::vec3& at, float yaw)
{
    const progs::ServerVm vm;
    auto*                 e = spawnSubject(kind, first, second, at, yaw);
    if (!e)
        return 0;
    e->v.takedamage = 0.f;
    return NUM_FOR_EDICT(e);
}

// Called synchronously by the server VM's pose query.
void holdPreview(int ent, float yaw, bool aimed, const glm::vec3& at)
{
    auto* e = subjectEdict(ent);
    if (!e)
        return;
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    e->v.angles[1]                                         = yaw;
    e->v.takedamage                                        = 0.f;
    const auto& f                                          = progs::fields();
    if (f.vr_rs_aim >= 0 && f.vr_rs_aimon >= 0)
    {
        progs::setFieldVec(e, f.vr_rs_aim, at);
        progs::setFieldFloat(e, f.vr_rs_aimon, aimed ? 1.f : 0.f);
    }
}
void stop(int aimedEnt, int dazzleEnt)
{
    if (sv.active && (aimedEnt || dazzleEnt))
    {
        const progs::ServerVm      vm;
        const progs::FieldOffsets& f = progs::fields();
        if (edict_t* e = subjectEdict(aimedEnt); e && f.vr_rs_aimon >= 0)
        {
            progs::setFieldFloat(e, f.vr_rs_aimon, 0.f);
        }
        if (edict_t* e = subjectEdict(dazzleEnt); e && f.vr_ag_dazzle_hold >= 0)
        {
            progs::setFieldFloat(e, f.vr_ag_dazzle_hold, 0.f);
        }
    }
}
void hold(int ent, bool aimed, bool dazzle, glm::vec3 at, int bayonet, int& aimedEnt, int& dazzleEnt)
{
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    edict_t*                   e = subjectEdict(ent);
    if (!e)
    {
        return;
    }
    // Where it aims (QC .vr_rs_aim, .vr_rs_aimon: as the Rig Studio's subject): the subject while Aim is on
    if (f.vr_rs_aim >= 0 && f.vr_rs_aimon >= 0 && (aimed || ent == aimedEnt))
    {
        if (aimed && aimedEnt != 0 && aimedEnt != ent)
        {
            if (edict_t* old = subjectEdict(aimedEnt))
            {
                progs::setFieldFloat(old, f.vr_rs_aimon, 0.f);
            }
        }
        progs::setFieldVec(e, f.vr_rs_aim, at);
        progs::setFieldFloat(e, f.vr_rs_aimon, aimed ? 1.f : 0.f);
        aimedEnt = aimed ? ent : 0;
    }
    // The Dazzle Shield's Live: the subject in the Dazzle pose shielding, rising and falling (QC .vr_ag_dazzle_hold)
    if (f.vr_ag_dazzle_hold >= 0 && (dazzle || ent == dazzleEnt))
    {
        float hold = 0.f;
        if (dazzle)
        {
            const double t  = sv.qcvm.time / static_cast<double>(dazzlePeriod);
            const float  ph = static_cast<float>(t - static_cast<double>(static_cast<long long>(t)));
            hold            = za::max(0.001f, 1.f - za::fabs(2.f * ph - 1.f));
        }
        progs::setFieldFloat(e, f.vr_ag_dazzle_hold, hold);
        dazzleEnt = dazzle ? ent : 0;
    }
    // The bayonet (Subject > Bayonet) kept on the subject's one gun
    if (bayonet != 0)
    {
        rigstudio::keepBayonet(e, bayonet);
    }
}

extern constexpr Subject subject{.previewKind   = previewKind,
                                 .removePreview = removePreview,
                                 .addPreview    = addPreview,
                                 .holdPreview   = holdPreview,
                                 .sample        = sample,
                                 .seed          = seed,
                                 .replace       = replace,
                                 .stop          = stop,
                                 .hold          = hold};
} // namespace qvr::posestudio::pages::hosted
