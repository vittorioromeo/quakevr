// vr_playerhit.cpp -- shots meet the other players' bodies as they are drawn: see vr_playerhit.hpp.

#include "vr_playerhit_geometry.hpp"
#include "cvars/vr_cvars_mp.hpp"
#include "vr_playerhit.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "common.h"
#include "mathlib.h"
#include "protocol.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "world.h"

#include "vr_avatar_skeleton.hpp"
#include "vr_shared_world.hpp"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_misc_h.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_hitmodel.hpp"
#include "vr_region_shared.h"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"


namespace qvr::playerhit
{

bool serverShape(edict_t* ent, Shape& out)
{
    if (vr_hit_player_shape.value == 0.f)
        return false;
    const int slot = progs::clientSlot(ent);
    if (slot < 0 || ent->free || ent->v.health <= 0.f || static_cast<int>(ent->v.solid) == SOLID_NOT)
        return false;
    const progs::ServerVm vm;
    Pose                  p;
    if (!server::avatarPose(slot, p))
    {
        return false;
    }
    const glm::vec3 origin{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    if (server::localContacts())
    {
        if (vr_mp_body.value == 0.f)
            return false;
        avatar::Skeleton k;
        glm::vec3        shift{0.f};
        if (drawnBody(slot + 1, p, origin, k, shift))
        {
            onSkeleton(k, shift, p, origin, out);
            applyTolerance(out);
            return true;
        }
    }
    build(p, origin, out);
    applyTolerance(out);
    return true;
}

} // namespace qvr::playerhit

using namespace qvr;

extern "C" int VR_PlayerShotClip(
    edict_t*     touch,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          hittype,
    float        hitmodel,
    int          hitgibs,
    trace_t*     trace)
{
    // (a shot's or a thrown thing's precise trace, a missile, what meets gibs: not melee's, nor the grappling hook's)
    const int  hitClass = (hittype >> MOVE_HITMODEL_CLASS_SHIFT) & 3;
    const bool shot = hitmodel >= 0.f ? (hitClass == static_cast<int>(hitmodel::Class::Guns) ||
                                         hitClass == static_cast<int>(hitmodel::Class::Thrown))
                                      : (hitgibs != 0 || (hittype & ~(MOVE_HITGIBS | MOVE_HITPASS)) == MOVE_MISSILE);
    if (!shot || !(static_cast<int>(touch->v.flags) & FL_CLIENT))
    {
        return -1;
    }
    playerhit::Shape s;
    if (!playerhit::serverShape(touch, s))
    {
        return -1;
    }
    // (the mover's own size: the largest sphere in its box; and the guns' tolerance, as a monster's model is grown)
    float radius = 0.f;
    for (int i = 0; i < 3; i++)
    {
        radius = i == 0 ? za::min(-mins[i], maxs[i]) : za::min(radius, za::min(-mins[i], maxs[i]));
    }
    radius      = za::max(0.f, radius) + hitmodel::tolerance(hitmodel::Class::Guns);
    float     t = 1.f;
    glm::vec3 point, normal;
    int       zone = 0;
    if (!playerhit::segment(s, glm::vec3{start[0], start[1], start[2]}, glm::vec3{end[0], end[1], end[2]}, radius, 1.f, t, point, normal, zone))
    {
        return 0;
    }
    ZA_MEMSET(trace, 0, sizeof(*trace));
    trace->fraction   = t;
    trace->allsolid   = false;
    trace->startsolid = t <= 0.f;
    trace->inopen     = true;
    for (int i = 0; i < 3; i++)
    {
        trace->endpos[i]       = point[i];
        trace->plane.normal[i] = normal[i];
    }
    trace->plane.dist = glm::dot(normal, point);
    trace->ent        = touch;
    return 1;
}

namespace
{

// playerbodypoint's last shape: points 0..6 make it, 16..22 read it again for the same player (QC VR_Lean_Scan's seven
// points with tracelines between them: one shape made, not seven; questopt2).
struct BodyPointKept
{
    const edict_t*        ent{nullptr};
    bool                  ok{false};
    qvr::playerhit::Shape shape;
};
seat::SharedWorld<BodyPointKept, seat::Replication::Authoritative> bodyPointCache{"player body points"};

} // namespace

void PF_playerbodypoint()
{
    edict_t* e   = G_EDICT(OFS_PARM0);
    int      i   = static_cast<int>(G_FLOAT(OFS_PARM1));
    float*   out = G_VECTOR(OFS_RETURN);
    out[0] = out[1] = out[2] = 0.f;
    auto&      bodyPointKept = bodyPointCache.get();
    const bool again         = i >= 16 && bodyPointKept.ent == e;
    i                        = i >= 16 ? i - 16 : i;
    if (!again)
    {
        bodyPointKept.ent = e;
        bodyPointKept.ok  = playerhit::serverShape(e, bodyPointKept.shape) && bodyPointKept.shape.n >= 8;
    }
    if (!bodyPointKept.ok)
    {
        return;
    }
    const playerhit::Shape& s = bodyPointKept.shape;
    // (build's order: 0 the head, 1 the torso neck..pelvis, then each side h its upper arm 2+4h, forearm 3+4h, legs)
    glm::vec3 p;
    switch (i)
    {
        case 0:
            p = s.c[0].a;
            break;
        case 1:
            p = s.c[1].a;
            break;
        case 2:
            p = (s.c[1].a + s.c[1].b) * 0.5f;
            break;
        case 3:
            p = s.c[2].a;
            break;
        case 4:
            p = s.c[6].a;
            break;
        case 5:
            p = s.c[3].b;
            break;
        case 6:
            p = s.c[7].b;
            break;
        default:
            return;
    }
    out[0] = p.x;
    out[1] = p.y;
    out[2] = p.z;
}

void PF_playerhitzone()
{
    edict_t*     e      = G_EDICT(OFS_PARM0);
    const float* p      = G_VECTOR(OFS_PARM1);
    const float* d      = G_VECTOR(OFS_PARM2);
    G_FLOAT(OFS_RETURN) = static_cast<float>(VR_REGION_NONE);
    playerhit::Shape s;
    const glm::vec3  dir{d[0], d[1], d[2]};
    if (glm::length(dir) < 1e-4f || !playerhit::serverShape(e, s))
    {
        return;
    }
    // (the shot's line through where it met him, from a little before it: the capsule it met first; none, his shape
    // missed -- a melee point on his box: his box decides)
    const glm::vec3 u    = glm::normalize(dir), at{p[0], p[1], p[2]};
    const float     back = 16.f;
    float           t    = 1.f;
    glm::vec3       point, normal;
    int             zone = 0;
    if (playerhit::segment(s, at - u * back, at + u * 48.f, hitmodel::tolerance(hitmodel::Class::Guns) + 0.5f, 1.f, t, point, normal, zone))
    {
        G_FLOAT(OFS_RETURN) = static_cast<float>(zone);
    }
}
