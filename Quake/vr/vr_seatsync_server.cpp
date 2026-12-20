#include "vr_seatsync_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_box3d.hpp"
#include "vr_geom.hpp"
#include "common.h"
#include "strl_fn.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include <glm/trigonometric.hpp>
namespace qvr::seatsync
{
// QC's VR_Decap_Arm on `num`: this frame's blow at its head beheads it (a sword's swing).
void armDecap(const int num)
{
    const progs::ServerVm vm;
    edict_t*              e  = num > 0 && sv.active && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    const func_t          fn = progs::findFunction("VR_Decap_Arm");
    edict_t*              by = progs::loopbackPlayer(0);
    if (!fn || !e || !by)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(by);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(by);
    for (int k = 0; k < 3; k++)
    {
        G_VECTOR(OFS_PARM2)[k] = e->v.origin[k] + (k == 2 ? e->v.maxs[2] - 4.f : 0.f);
        G_VECTOR(OFS_PARM3)[k] = k == 0 ? 300.f : 0.f;
    }
    G_FLOAT(OFS_PARM4) = 1.f; // (QVR_DECAP_SWING)
    PR_ExecuteProgram(fn);
}

// A grunt spawned `ahead` units in front of seat 1's player, `side` units to his right, facing him.
int spawnGrunt(const float ahead, const float side)
{
    const edict_t* p = progs::loopbackPlayer(0);
    if (!p)
    {
        return 0;
    }
    const progs::ServerVm vm;
    const float           yaw = glm::radians(p->v.angles[1]);
    const glm::vec3       fwd{za::cos(yaw), za::sin(yaw), 0.f}, right{za::sin(yaw), -za::cos(yaw), 0.f};
    const glm::vec3       at = glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]} + fwd * ahead + right * side;
    edict_t*              e  = box3d::spawnClass("monster_army", at, glm::vec3{0.f, p->v.angles[1] + 180.f, 0.f});
    return e ? NUM_FOR_EDICT(const_cast<edict_t*>(e)) : 0;
}

[[nodiscard]] static edict_t* serverEnt(const int num)
{
    const progs::ServerVm vm;
    return sv.active && num > 0 && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
}

// A grunt gibbed (its edict freed, or its model no longer the grunt's: its head) or still alive.
[[nodiscard]] bool gibbed(const int num)
{
    const edict_t*        e = serverEnt(num);
    const progs::ServerVm vm;
    return !e || e->free || !ZA_STRSTR(PR_GetString(e->v.model), "grunt");
}

[[nodiscard]] bool alive(const int num)
{
    const edict_t* e = serverEnt(num);
    return e && !e->free && e->v.health > 0.f;
}
// QC function `name`(e, by, at, vel, f4, f5) with `self` seat 1's player: its float result (0 none).
static float callQc(const char* name, const int num, const glm::vec3& at, const glm::vec3& vel, const float f4, const float f5)
{
    const progs::ServerVm vm;
    edict_t*              e  = num > 0 && sv.active && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    edict_t*              by = progs::loopbackPlayer(0);
    const func_t          fn = progs::findFunction(name);
    if (!fn || !e || e->free || !by)
    {
        return 0.f;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(by);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(by);
    for (int k = 0; k < 3; k++)
    {
        G_VECTOR(OFS_PARM2)[k] = at[k];
        G_VECTOR(OFS_PARM3)[k] = vel[k];
    }
    G_FLOAT(OFS_PARM4) = f4;
    G_FLOAT(OFS_PARM5) = f5;
    PR_ExecuteProgram(fn);
    return G_FLOAT(OFS_RETURN);
}

// VR_Limb_Arm on a leg of grunt `num` (a point at its thigh, by VR_Limb_At), a revolver slug's pop: this frame's lethal
// hit pops it off. False: no limb there.
bool armLimb(const int num)
{
    edict_t*              e = serverEnt(num);
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("VR_Limb_At");
    if (!e || e->free || !fn)
    {
        return false;
    }
    for (const float side : {6.f, -6.f, 0.f})
    {
        const glm::vec3 p{e->v.origin[0], e->v.origin[1] + side, e->v.origin[2] - 10.f};
        pr_global_struct->time = qcvm->time;
        G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
        for (int k = 0; k < 3; k++)
        {
            G_VECTOR(OFS_PARM1)[k] = p[k];
        }
        PR_ExecuteProgram(fn);
        const float joint = G_FLOAT(OFS_RETURN);
        if (joint >= 0.f)
        {
            return callQc("VR_Limb_Arm", num, p, glm::vec3{300.f, 0.f, 0.f}, 12.f /* QVR_DECAP_REVOLVER */, joint) != 0.f;
        }
    }
    return false;
}

void knockdown(int num)
{
    callQc("VR_Knockdown_Start", num, glm::vec3{0.f}, glm::vec3{0.f}, 0.f, 0.f);
}
// ---- armblast (armfloat, the coordinator's lead 1): seat 1's real rockets at armoured grunts
// --------------------------- Seat 1's main hand fires `fnName` (W_FireRocket, W_FireGrenade: the weapon's own missile,
// its touch and blast), as its trigger would.
void fireFrom(bool rocket)
{
    const char*           fnName = rocket ? "W_FireRocket" : "W_FireGrenade";
    edict_t*              p      = progs::loopbackPlayer(0);
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction(fnName);
    if (!fn || !p)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(p);
    G_FLOAT(OFS_PARM0)     = 1.f; // (HAND_MAIN)
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

// The server's armour mask on `num` (0 none, or freed).
[[nodiscard]] int serverMask(const int num)
{
    edict_t*                   e = serverEnt(num);
    const progs::ServerVm      vm;
    const progs::FieldOffsets& f = progs::fields();
    return e && !e->free && f.vr_ar_mask >= 0 ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_mask)) : 0;
}
// The bot's player slot entity (impulse 100's: a player edict no client has), 0 none.
[[nodiscard]] int botEnt()
{
    const progs::ServerVm vm; // (isBot reads the server's edicts)
    for (int slot = 0; sv.active && slot < svs.maxclients; slot++)
    {
        if (server::isBot(slot))
        {
            return slot + 1;
        }
    }
    return 0;
}

Info info(int num)
{
    Info                  out;
    const progs::ServerVm vm;
    auto*                 e = serverEnt(num);
    if (e && !e->free)
    {
        const auto& fields = progs::fields();
        q_strlcpy(out.name, PR_GetString(e->v.classname), sizeof(out.name));
        q_strlcpy(out.model, PR_GetString(e->v.model), sizeof(out.model));
        out.health = e->v.health;
        out.type   = progs::fieldFloatOr(e, fields.vr_ar_type, -1.f);
        out.mask   = progs::fieldFloatOr(e, fields.vr_ar_mask, -1.f);
    }
    return out;
}
static bool isDebris(const edict_t* e)
{
    return e && !e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "vr_ar_debris");
}
bool debrisAt(int num, glm::vec3& origin)
{
    const progs::ServerVm vm;
    const auto*           e = serverEnt(num);
    if (!isDebris(e))
        return false;
    origin = geom::vec(e->v.origin);
    return true;
}
int debris(int& cursor, Debris (&out)[maxDebrisSeen])
{
    if (!sv.active)
        return 0;
    const progs::ServerVm vm;
    int                   count = 0;
    while (cursor < qcvm->num_edicts && count < maxDebrisSeen)
    {
        const int   i = cursor++;
        const auto* e = EDICT_NUM(i);
        if (isDebris(e))
            out[count++] = {i, geom::vec(e->v.origin)};
    }
    return count;
}
int missile(int seat)
{
    auto* p = progs::loopbackPlayer(seat);
    if (!p)
        return 0;
    const progs::ServerVm vm;
    for (int num = 1; num < qcvm->num_edicts; ++num)
    {
        const auto* m = EDICT_NUM(num);
        if (!m->free && m->v.owner == EDICT_TO_PROG(p) && !ZA_STRCMP(PR_GetString(m->v.classname), "missile"))
            return num;
    }
    return 0;
}

constexpr Fixture serverFixture{.alive      = alive,
                                .armDecap   = armDecap,
                                .armLimb    = armLimb,
                                .botEnt     = botEnt,
                                .debris     = debris,
                                .debrisAt   = debrisAt,
                                .fireFrom   = fireFrom,
                                .gibbed     = gibbed,
                                .info       = info,
                                .knockdown  = knockdown,
                                .missile    = missile,
                                .serverMask = serverMask,
                                .spawnGrunt = spawnGrunt};
} // namespace qvr::seatsync
