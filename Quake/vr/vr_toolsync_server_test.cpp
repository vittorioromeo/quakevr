#include "vr_toolsync_fixture.hpp"
#include "vr_progs.hpp"
#include "vr_hand.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_box3d.hpp"
#include "vr_grab.hpp"
#include "vr_ladders.hpp"
#include "vr_api_progs.h"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include <glm/geometric.hpp>
namespace qvr::toolfixture
{
[[nodiscard]] bool holdsToolgun(const int s)
{
    edict_t* const p = progs::loopbackPlayer(s);
    return p && static_cast<int>(p->v.weapon) == toolgun::weaponId;
}

// The crate on the server (false: gone, or another entity in its slot).
[[nodiscard]] bool crate(int n, glm::vec3& out)
{
    const progs::ServerVm vm;
    if (n <= 0 || n >= qcvm->num_edicts || EDICT_NUM(n)->free ||
        ZA_STRCMP(PR_GetString(EDICT_NUM(n)->v.classname), "vr_crate"))
    {
        return false;
    }
    out = glm::vec3{EDICT_NUM(n)->v.origin[0], EDICT_NUM(n)->v.origin[1], EDICT_NUM(n)->v.origin[2]};
    return true;
}

// The crate seat 2 spawned: a vr_crate near its beam's point that was not there before (0: none yet).
[[nodiscard]] int findCrate(glm::vec3 ahead)
{
    const progs::ServerVm vm;
    for (int n = svs.maxclients + 1; n < qcvm->num_edicts; n++)
    {
        edict_t* e = EDICT_NUM(n);
        if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "vr_crate") && e->v.spawnflags == 0.f &&
            glm::distance(glm::vec3{e->v.origin[0], e->v.origin[1], 0.f}, glm::vec3{ahead.x, ahead.y, 0.f}) < 48.f)
        {
            return n;
        }
    }
    return 0;
}

// sysaudit (byfist): an explosive box (carried, not force-grabbable) is taken by its drawn surface for both seats'
// players alike: a hand point just inside the middle of its drawn top is on it as a carried prop (grab::Kind::Prop:
// held::grabTouch, the fist or the hand's point against the drawn surface), one 8 units over it is not on it. Before,
// only the first player was tested by the drawn surface; the second by the hand's 5-unit box against the entity's box
// (Kind::Box: with a fist, on it with the hand visibly off it). Synchronous: a box spawned high over seat 1, each
// player's main hand point set for the query and put back, the box removed.
void grabCheck(bool (*check)(bool, const char*))
{
    const progs::ServerVm vm;
    const func_t          spawnFn = progs::findFunction("misc_explobox");
    const int             pos     = progs::handFields(HAND_MAIN).pos;
    edict_t* const        p1      = progs::loopbackPlayer(0);
    if (!spawnFn || pos < 0 || !p1)
    {
        check(false, "byfist: misc_explobox's spawn function, the hand field, seat 1's player");
        return;
    }
    edict_t* const box = ED_Alloc();
    box->v.classname   = PR_SetEngineString("misc_explobox");
    for (int k = 0; k < 3; k++)
    {
        box->v.origin[k] = p1->v.origin[k];
    }
    box->v.origin[2] += 256.f;
    pr_global_struct->self = EDICT_TO_PROG(box);
    pr_global_struct->time = qcvm->time;
    PR_ExecuteProgram(spawnFn);
    const qmodel_t* model = box->free ? nullptr : sv.models[static_cast<int>(box->v.modelindex)];
    if (!model)
    {
        check(false, "byfist: an explosive box spawned");
        return;
    }
    const glm::vec3 mid{box->v.origin[0] + 0.5f * (model->mins[0] + model->maxs[0]),
                        box->v.origin[1] + 0.5f * (model->mins[1] + model->maxs[1]),
                        0.f};
    const glm::vec3 above{mid.x, mid.y, box->v.origin[2] + model->maxs[2] + 8.f};
    const glm::vec3 on{mid.x, mid.y, box->v.origin[2] + model->maxs[2] - 1.f}; // (just inside its drawn top)
    for (int s = 0; s < 2; s++)
    {
        edict_t* const p = progs::loopbackPlayer(s);
        if (!p)
        {
            check(false, "missing local player");
            continue;
        }
        const glm::vec3 saved = progs::fieldVec(p, pos);
        progs::setFieldVec(p, pos, above);
        const bool offTaken = static_cast<bool>(grab::touch(box, p, HAND_MAIN));
        progs::setFieldVec(p, pos, on);
        const grab::Candidate onIt = grab::touch(box, p, HAND_MAIN);
        progs::setFieldVec(p, pos, saved);
        check(!offTaken && onIt && onIt.kind == grab::Kind::Prop,
              va("byfist: seat %d's player (entity %d): a hand 8 units over the explosive box's drawn top is %s; just "
                 "inside it %s, as a %s",
                 s + 1,
                 NUM_FOR_EDICT(p),
                 offTaken ? "on it" : "not on it",
                 onIt ? "on it" : "not on it",
                 grab::name(onIt.kind)));
    }
    ED_Free(box);
}

// Its rail: one of its brush entities (made with it or on the frames after).
int findRail(int ladder)
{
    const progs::ServerVm vm;
    for (int n = svs.maxclients + 1; ladder && n < qcvm->num_edicts; n++)
    {
        if (!EDICT_NUM(n)->free && n != ladder && ladders::ofBrushEntity(n) == ladder)
        {
            return n;
        }
    }
    return 0;
}

glm::vec3 aimAhead(int seat)
{
    const auto* p = progs::loopbackPlayer(seat);
    if (!p)
        return {};
    const float yaw = p->v.angles[1] * (3.14159265f / 180.f);
    return glm::vec3{p->v.origin[0], p->v.origin[1], p->v.origin[2]} +
           glm::vec3{za::cos(yaw) * 96.f, za::sin(yaw) * 96.f, -64.f};
}
void putAway(int seat)
{
    if (auto* p = progs::loopbackPlayer(seat))
        p->v.weapon = 0.f;
}
int heldBySeat(int s)
{
    const int slot = seat::serverSlot(s);
    if (slot < 0)
        return 0;
    const progs::ServerVm vm;
    return toolgun::serverHeld(slot);
}
bool pinned(int num)
{
    const progs::ServerVm vm;
    return box3d::isPinned(num);
}
} // namespace qvr::toolfixture
