#include "vr_box3d.hpp"
#include "vr_climbrope.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "vr_flatmove_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_climb.hpp"
#include "vr_playerhit.hpp"
#include "vr_trace_server.hpp"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_flat.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include <glm/geometric.hpp>
#include "world.h"
namespace qvr::flatmove
{
namespace
{
using slide::playerEdictNumber;
constexpr float leanMinHit = 6.f; // units the head must stand off his box's middle before the leant body is boxed

bool leanHitOff = false; // seat-shared: a test's own (one at a time); vr_flatlean_test: the same shot with his box alone

} // namespace
namespace probe
{
// The floor's height under (x, y), from `from` down.
[[nodiscard]] float floorAt(int seat, float x, float y, float from)
{
    const progs::ServerVm vm;
    auto*                 pl = progs::loopbackPlayer(seat);
    vec3_t                a{x, y, from}, b{x, y, from - 400.f};
    const trace_t         tr = SV_Move(a, vec3_origin, vec3_origin, b, MOVE_NOMONSTERS, pl);
    return tr.endpos[2];
}

bool spawnRope(glm::vec3 at)
{
    const progs::ServerVm vm;
    auto*                 e = box3d::spawnClass("vr_rope", at, glm::vec3{0.f});
    if (!e)
        return false;
    climbrope::toolgunPlaced(e, at, 180.f);
    return true;
}
void steadyRope(glm::vec3 at)
{
    const progs::ServerVm vm;
    (void)climbrope::hangStillNear(at, 32.f);
}
Player sample(int seat)
{
    const progs::ServerVm vm;
    auto*                 pl  = progs::loopbackPlayer(seat);
    const int             num = slide::playerEdictNumber(pl);
    if (num < 0)
        return {};
    Player p;
    p.valid      = true;
    p.seat       = seat;
    p.origin     = geom::vec(pl->v.origin);
    p.velocity   = geom::vec(pl->v.velocity);
    p.mins       = geom::vec(pl->v.mins);
    p.maxs       = geom::vec(pl->v.maxs);
    p.forward    = svs.clients[num - 1].cmd.forwardmove;
    p.waterlevel = pl->v.waterlevel;
    p.ground     = (static_cast<int>(pl->v.flags) & FL_ONGROUND) != 0;
    p.crouched   = hull::isCrouched(pl);
    p.held       = hull::flatCrouchHeld(pl);
    p.prone      = hull::isProne(pl);
    p.stamina    = progs::staminaLeft(pl);
    p.part       = slide::slideStaminaPart();
    p.slide      = slide::state(num);
    p.ladders    = climb::flatLadders(pl, p.climbing);
    p.mantles    = climb::flatMantles(pl, p.mantling);
    p.ropes      = climb::flatRopes(pl, p.onRope);
    p.ropeHands  = climb::ropeHands(pl);
    p.refused    = climb::noFreeHand(pl);
    p.attached   = climb::climbing(pl);
    p.freeHands  = (climb::handFree(pl, 0, false) ? 1 : 0) | (climb::handFree(pl, 1, false) ? 2 : 0);
    return p;
}
bool grip(int seat, int hand, glm::vec3& at)
{
    const progs::ServerVm vm;
    auto*                 pl = progs::loopbackPlayer(seat);
    return pl && climb::gripHold(pl, hand, at);
}
void place(int seat, glm::vec3 at, bool remember, bool water)
{
    const progs::ServerVm vm;
    auto*                 pl = progs::loopbackPlayer(seat);
    if (!pl)
        return;
    for (int k = 0; k < 3; ++k)
    {
        pl->v.origin[k] = at[k];
        if (remember)
            pl->v.oldorigin[k] = at[k];
        pl->v.velocity[k] = 0.f;
    }
    if (water)
    {
        pl->v.angles[1] = 0.f;
        pl->v.flags     = static_cast<float>(static_cast<int>(pl->v.flags) & ~FL_WATERJUMP);
    }
    SV_LinkEdict(pl, false);
}
void boost(int seat, float x)
{
    const progs::ServerVm vm;
    if (auto* pl = progs::loopbackPlayer(seat))
    {
        pl->v.velocity[0] = x;
        pl->v.velocity[1] = 0.f;
    }
}
int find(const char* klass, float aheadX, float laneY)
{
    const progs::ServerVm vm;
    int                   result = 0;
    float                 best   = 96.f;
    progs::forEachEdict(1,
                        [&](edict_t* e)
    {
        const float d = glm::length(glm::vec2{e->v.origin[0] - aheadX, e->v.origin[1] - laneY});
        if (!ZA_STRCMP(PR_GetString(e->v.classname), klass) && d < best)
        {
            best   = d;
            result = NUM_FOR_EDICT(e);
        }
    });


    return result;
}
Target target(int num)
{
    const progs::ServerVm vm;
    if (num <= 0 || num >= qcvm->num_edicts)
        return {};
    auto* e = EDICT_NUM(num);
    if (e->free)
        return {};
    return {geom::vec(e->v.origin), progs::fieldFloatOr(e, progs::fields().vr_knockdown, 0.f), true};
}
void lean(int seat, glm::vec3 r, glm::vec3 f, float full, float headZ, bool& hit, bool& missStraight)
{
    const progs::ServerVm vm;
    auto*                 e = progs::loopbackPlayer(seat);
    if (!e)
        return;
    const glm::vec3 o{e->v.origin[0], e->v.origin[1], e->v.origin[2]};

    const glm::vec3 at = o + r * (full + 4.f) + glm::vec3{0.f, 0.f, headZ - o.z - 2.f};
    // (as a bullet traces, weapons.qc FireBullets: since hitzones/playerhitpose a shot meets his body
    // as drawn, leant as he leans (vr_playerhit.cpp), and the lean boxes are only its fallback; the box
    // alone, a plain line with the lean boxes off: the hit zones are for shots only)
    const trace_t tr = worldtrace::serverLine(at + f * 64.f, at - f * 64.f, nullptr, MOVE_NORMAL | MOVE_HITGIBS | MOVE_HITMODEL);
    hit               = tr.ent == e;
    leanHitOff        = true;
    const trace_t tr2 = worldtrace::serverLine(at + f * 64.f, at - f * 64.f, nullptr, MOVE_NORMAL);
    leanHitOff        = false;
    missStraight      = tr2.ent != e;
}
Sweep sweep(int seat, const float* from, const float* to, bool movers)
{
    const progs::ServerVm vm;
    auto*                 pl = progs::loopbackPlayer(seat);
    if (!pl)
        return {};
    vec3_t a, b;
    VectorCopy(from, a);
    VectorCopy(to, b);
    const auto tr = SV_Move(a, pl->v.mins, pl->v.maxs, b, movers ? MOVE_NORMAL : MOVE_NOMONSTERS, pl);
    return {tr.fraction,
            tr.endpos[2],
            tr.plane.normal[2],
            bool(tr.startsolid || tr.allsolid),
            tr.ent && tr.ent != EDICT_NUM(0) && static_cast<int>(tr.ent->v.movetype) == MOVETYPE_PUSH};
}
extern const Fixture serverFixture{sample, floorAt, spawnRope, steadyRope, place, boost, find, target, lean, sweep, grip};
} // namespace probe
} // namespace qvr::flatmove
using namespace qvr;
extern "C" int VR_LeanHitBoxes(edict_t* touch, float (*boxes)[6])
{
    if (vr_flat_lean_hit.value == 0.f || flatmove::leanHitOff || flatmove::playerEdictNumber(touch) < 0 ||
        !hull::isFlat(touch) || touch->v.health <= 0.f || static_cast<int>(touch->v.solid) == SOLID_NOT)
    {
        return 0;
    }
    if (playerhit::Shape s; playerhit::serverShape(touch, s))
    {
        return 0; // (hitzones: his body as drawn, leant as he leans, is what shots meet: vr_playerhit.cpp)
    }
    const int ofs = progs::fields().headpos;
    if (ofs < 0)
    {
        return 0;
    }
    const glm::vec3 head = progs::fieldVec(touch, ofs);
    const glm::vec3 o{touch->v.origin[0], touch->v.origin[1], touch->v.origin[2]};
    if (head == glm::vec3{0.f} || glm::length(glm::vec2{head - o}) < flatmove::leanMinHit)
    {
        return 0;
    }
    // The head, and the chest half way down from it to the hips (his origin: the middle of his box).
    const glm::vec3 centres[2] = {head + glm::vec3{0.f, 0.f, -2.f}, o + (head - o) * 0.55f};
    const glm::vec3 halves[2]  = {glm::vec3{7.f, 7.f, 8.f}, glm::vec3{8.f, 8.f, 10.f}};
    for (int i = 0; i < 2; i++)
    {
        for (int k = 0; k < 3; k++)
        {
            boxes[i][k]     = centres[i][k] - halves[i][k];
            boxes[i][k + 3] = centres[i][k] + halves[i][k];
        }
    }
    return 2;
}
