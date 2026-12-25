#include "glm/geometric.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_progs.hpp"
#include "vr_trace_hosted.hpp"
#include "vr_hitmodel.hpp"
#include "vr_box3d.hpp"
#include "vr_api_content.h"
namespace qvr::worldtrace
{
za::Optional<trace_t> hostedMove(
    int              seat,
    const glm::vec3& start,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    const glm::vec3& end,
    int              type,
    int              pass)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return za::nullOpt;
    const progs::ServerVm vm;
    edict_t*              passEdict = pass > 0 && pass < qcvm->num_edicts ? EDICT_NUM(pass) : player;

    vec3_t  a{start.x, start.y, start.z};
    vec3_t  b{end.x, end.y, end.z};
    vec3_t  lo{mins.x, mins.y, mins.z};
    vec3_t  hi{maxs.x, maxs.y, maxs.z};
    trace_t tr;
    if (!(type & MOVE_PORTALS) || !VR_PortalReachMove(player, a, lo, hi, b, type & ~MOVE_PORTALS, &tr))
    {
        tr = SV_Move(a, lo, hi, b, type & ~MOVE_PORTALS, passEdict);
    }

    return za::makeOptional(tr);
}
bool hitNonPlayer(const trace_t& hit)
{
    return hit.ent && hit.ent != sv.qcvm.edicts && progs::clientSlot(hit.ent) < 0;
}
// What a hand's point (and a gun's line) goes through, though its box is solid: a monster (anything that bleeds, not a
// brush: below), and a thing a hand carries (doorgrab3: a crate went through as it bleeds; a broken door's piece, the
// first solid one that doesn't, stopped the hand at its entity box -- the bounds of a panel lying tilted, up to 20
// units off what is drawn -- so no fist ever reached its surface to take it. The fist meets such a thing as it is
// drawn: held::grabTouch for the grip, its Box3D body for the push and the keep-out).
bool handPasses(const trace_t& tr)
{
    return tr.fraction < 1.f && tr.ent && static_cast<int>(tr.ent->v.solid) != SOLID_BSP &&
           (tr.ent->v.takedamage != 0.f || progs::handCarried(tr.ent));
}

float bodyDistance(const trace_t& hit, const glm::vec3& org, const glm::vec3& dir, float most)
{
    const edict_t* e = hit.ent;
    if (hit.fraction >= 1.f || e == nullptr || e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) ||
        e->v.takedamage == 0.f)
    {
        return -1.f;
    }
    const glm::vec3 mid{(e->v.absmin[0] + e->v.absmax[0]) * 0.5f,
                        (e->v.absmin[1] + e->v.absmax[1]) * 0.5f,
                        (e->v.absmin[2] + e->v.absmax[2]) * 0.5f};
    return za::min(most, za::max(hit.fraction * most, glm::dot(mid - org, dir)));
}
void registerHost()
{
    attachHost({hostedShotLine, hostedMove, hitNonPlayer, handPasses, bodyDistance, box3d::propTrace, hitmodel::standStill});
}
} // namespace qvr::worldtrace
