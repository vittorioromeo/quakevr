#include "vr_srvrandom.hpp"
#include "vr_motion_stage.hpp"
#include "vr_api_progs.h"
#include "vr_progs.hpp"
#include "vr_hand.hpp"
#include "vr_geom.hpp"
#include "common.h"
#include "world.h"
#include <glm/geometric.hpp>
#include <cstdlib>
namespace qvr::motion::stage
{
void resetRandom()
{
    srvrandom::seedNow(1u);
}
bool ready(int seat)
{
    return progs::loopbackPlayer(seat) && progs::bindings().isVrProgs;
}
// The training dummies as the take's enemy now (QC VR_Dummy_RetypeAll: vr_dummy_type, just applied), before the take
// is placed against one: each stands as a new entity (its box and origin its enemy's).
void retypeDummies()
{
    const func_t fn = progs::bindings().Dummy_RetypeAll;
    if (!fn || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(qcvm->edicts);
    pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
    PR_ExecuteProgram(fn);
}
namespace
{
[[nodiscard]] edict_t* findTarget(const za::String& wanted, const za::String& recordedClass, const glm::vec3& from)
{
    if (!wanted.empty() && wanted[0] == '#')
    {
        const int n = atoi(wanted.cStr() + 1);
        if (n > 0 && n < qcvm->num_edicts && !EDICT_NUM(n)->free)
        {
            return EDICT_NUM(n);
        }
        return nullptr;
    }
    const auto nearestOf = [&](const za::String& className) -> edict_t*
    {
        edict_t* best     = nullptr;
        float    bestDist = 1e9f;
        progs::forEachEdict(1,
                            [&](edict_t* e)
        {
            if (className != progs::targetClass(e))
            {
                return;
            }
            const float d = glm::distance(geom::vec(e->v.origin), from);
            if (d < bestDist)
            {
                bestDist = d;
                best     = e;
            }
        });
        return best;
    };
    if (!wanted.empty())
    {
        return nearestOf(wanted);
    }
    if (!recordedClass.empty())
    {
        if (edict_t* e = nearestOf(recordedClass))
        {
            return e;
        }
    }
    return nearestOf("vr_dummy");
}


} // namespace
Subject subject(int seat, bool fixed, const za::String& wanted, const za::String& recorded)
{
    auto*   player = progs::loopbackPlayer(seat);
    Subject out;
    if (!player)
        return out;
    out.here = geom::vec(player->v.origin);
    if (!fixed)
    {
        if (auto* target = findTarget(wanted, recorded, out.here))
        {
            out.ent         = NUM_FOR_EDICT(target);
            out.targetClass = progs::targetClass(target);
            out.targetName  = PR_GetString(target->v.classname);
            out.origin      = geom::vec(target->v.origin);
            out.yaw         = target->v.angles[1];
        }
    }
    return out;
}
void place(int seat, glm::vec3& placeOrigin, int targetEnt, const glm::vec3* fixed, za::String& warnings, const glm::vec3* velocity)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return;
    if (targetEnt >= qcvm->num_edicts || (targetEnt > 0 && EDICT_NUM(targetEnt)->free))
        targetEnt = 0;
    // Where its box is free: a take recorded in noclip (setpos) may have the feet a little in the floor
    // (the server would put the player back where it was), or a step may be higher here.
    glm::vec3  at   = placeOrigin;
    bool       free = false;
    const auto fits = [&](const glm::vec3& p)
    {
        vec3_t o{p.x, p.y, p.z};
        return !SV_Move(o, player->v.mins, player->v.maxs, o, MOVE_NORMAL, player).startsolid;
    };
    // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
    for (float up = 0.f; up <= 18.f && !free; up += 0.25f)
    {
        if (fits(placeOrigin + glm::vec3{0.f, 0.f, up}))
        {
            free = true;
            at.z = placeOrigin.z + up;
            if (up > 0.f)
            {
                warnings += va("placed %.2f units higher (the take's spot is in the floor here); ", up);
            }
        }
    }
    // Into the target (a take recorded in noclip, or a synthetic take against a box turned another way):
    // stepped back from it until the boxes are apart (from a point given, `at`: from a wall there, as one stands).
    if (!free && (targetEnt > 0 || fixed))
    {
        const glm::vec3 t = fixed ? *fixed
                                  : glm::vec3{EDICT_NUM(targetEnt)->v.origin[0], EDICT_NUM(targetEnt)->v.origin[1], 0.f};
        glm::vec3 away{placeOrigin.x - t.x, placeOrigin.y - t.y, 0.f};
        away = glm::length(away) > 0.01f ? glm::normalize(away) : glm::vec3{1.f, 0.f, 0.f};
        // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
        for (float back = 0.5f; back <= 32.f && !free; back += 0.5f)
        {
            // NOLINTNEXTLINE(bugprone-float-loop-counter): exact: k/16 start and step, no drift
            for (float up = 0.f; up <= 2.f && !free; up += 0.25f)
            {
                const glm::vec3 p = placeOrigin + away * back + glm::vec3{0.f, 0.f, up};
                if (fits(p))
                {
                    free = true;
                    at   = p;
                    warnings += va("placed %.1f units further from the target (the boxes overlapped); ", back);
                }
            }
        }
    }
    if (!free && warnings.find("overlaps") == za::StringView::nPos)
    {
        warnings += "the player's box overlaps something where the take has it (recorded in noclip?); ";
    }
    placeOrigin         = at;
    player->v.origin[0] = placeOrigin.x;
    player->v.origin[1] = placeOrigin.y;
    player->v.origin[2] = placeOrigin.z;
    VectorCopy(player->v.origin, player->v.oldorigin); // (else a stuck check puts it back where it was)
    player->v.velocity[0] = player->v.velocity[1] = player->v.velocity[2] = 0.f;
    SV_LinkEdict(player, false);

    if (velocity)
    {
        player->v.velocity[0] = velocity->x;
        player->v.velocity[1] = velocity->y;
        player->v.velocity[2] = velocity->z;
        VR_FindRadius_MayMove(player);
    }
}
void equip(int seat, const int* wid, const int* flags, int overrideId)
{
    auto*        player = progs::loopbackPlayer(seat);
    const func_t fn     = progs::bindings().Motion_Equip;
    if (!fn || !player)
    {
        return;
    }
    constexpr int order[]{HAND_MAIN, HAND_OFF};
    for (const int h : order)
    {
        pr_global_struct->time  = qcvm->time;
        pr_global_struct->self  = EDICT_TO_PROG(player);
        pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
        G_FLOAT(OFS_PARM0)      = static_cast<float>(h);
        G_FLOAT(OFS_PARM1)      = static_cast<float>(h == HAND_MAIN && overrideId >= 0 ? overrideId : wid[h]);
        G_FLOAT(OFS_PARM2)      = static_cast<float>(flags[h]);
        PR_ExecuteProgram(fn);
    }
}

bool strike(int targetEnt, float what, float value)
{
    const progs::ServerVm vm;
    const func_t          fn     = progs::bindings().Dummy_Replay;
    edict_t*              target = targetEnt > 0 && targetEnt < qcvm->num_edicts ? EDICT_NUM(targetEnt) : nullptr;
    if (!fn || !target || target->free || !progs::isTrainingDummy(target))
    {
        return false;
    }
    pr_global_struct->time  = qcvm->time;
    pr_global_struct->self  = EDICT_TO_PROG(target);
    pr_global_struct->other = EDICT_TO_PROG(qcvm->edicts);
    G_FLOAT(OFS_PARM0)      = what;
    G_FLOAT(OFS_PARM1)      = value;
    PR_ExecuteProgram(fn);
    return true;
}
extern const Stage serverStage{ready, resetRandom, retypeDummies, subject, place, equip, strike};
} // namespace qvr::motion::stage
