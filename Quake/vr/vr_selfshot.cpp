// vr_selfshot.cpp -- see vr_selfshot.hpp.

#include "vr_selfshot_geometry.hpp"
#include "vr_gripfit.hpp"
#include "vr_handrig.hpp"
#include "vr_heldpose.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_playerhit.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "render.h"
#include "world.h"
#include "vr_geom_closest.hpp"
#include "vr_progs.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_api_progs.h"

namespace qvr::selfshot
{

namespace
{

// The last segment's meeting (selfhit_info 0) and the precise wounds painted (1..3): one record, the tests read it.
struct Record
{
    int   lastPart{-1};
    int   preciseWounds{0};
    float preciseOff{-1.f};
    int   precisePart{-1};
};
Record record;

} // namespace

bool isLocalPlayer(const edict_t* ent)
{

    if (!ent || !sv.active)
        return false;
    return headsetOwner(progs::loopbackSeat(ent), NUM_FOR_EDICT(const_cast<edict_t*>(ent)));
}

// The same authoritative shoulder, wrist and head geometry used for player hits.
static Capsules shotBody(edict_t* ent)
{
    if (isLocalPlayer(ent))
        return current();
    Capsules        caps;
    const int       slot = ent ? progs::clientSlot(ent) : -1;
    playerhit::Pose pose;
    if (slot < 0 || progs::fieldFloatOr(ent, progs::fields().vr_flatscreen, 0.f) != 0.f)
        return caps;
    const auto* move = server::clientMove(ent);
    if (!move || !server::avatarPose(slot, pose, true))
        return caps;

    const auto origin = geom::vec(ent->v.origin);
    // The hand model is centred near the fingers. Use the same wrist joint
    // as the drawn forearm, transformed by this player's calibrated grip.
    for (int h = 0; h < 2; ++h)
    {
        if (!pose.hasHand[h])
            continue;
        const auto rig = gripfit::playerRig(slot, h);
        if (rig.valid)
        {
            const auto local = glm::vec3{rig.rigToHand * glm::vec4{geom::vec(handrig::data::wrist), 1.f}};
            pose.hand[h]     = heldpose::toWorld(ent, h, local) - origin;
        }
    }
    playerhit::Shape shape;
    playerhit::build(pose, origin, shape);
    appendBody(caps, shape.c[1].b); // torso ends at the pelvis
    for (int h = 0; h < 2; ++h)
    {
        if (!pose.hasHand[h])
            continue;
        const auto& arm    = shape.c[3 + 4 * h];
        const float length = glm::distance(arm.b, arm.a);
        if (length > 1.f)
            appendArm(caps, h, arm.b, (arm.b - arm.a) / length, length);
        else
            caps.pushBack({arm.b, arm.b, 3.5f, h ? PartMainHand : PartOffHand});
    }
    appendHead(caps, origin + pose.head, move->headAngles[YAW]);
    return caps;
}

void notePreciseWound(float off, int part)
{
    record.preciseWounds++;
    record.preciseOff  = off;
    record.precisePart = part;
}

// float selfhit_segment(entity pl, vector a, vector b, float radius, float skip): the segment a..b (a sphere of
// `radius` swept along it) against the shooter's tracked body. Return the first fraction outside the
// skip mask (1 << QVR_SS_PART_*), zero when starting inside, or -1 for no hit.
// Its part: selfhit_info(0).
void PF_selfhit_segment()
{
    G_FLOAT(OFS_RETURN) = -1.f;
    record.lastPart     = -1;
    edict_t* pl         = G_EDICT(OFS_PARM0);
    Hit      hit;
    if (segment(shotBody(pl),
                geom::vec(G_VECTOR(OFS_PARM1)),
                geom::vec(G_VECTOR(OFS_PARM2)),
                za::max(0.f, G_FLOAT(OFS_PARM3)),
                static_cast<int>(G_FLOAT(OFS_PARM4)),
                hit))
    {
        G_FLOAT(OFS_RETURN) = hit.fraction;
        record.lastPart     = hit.part;
    }
}

// float selfhit_info(float what): 0 the part the last selfhit_segment or missile met (-1 none); 1 the precise wounds
// painted on you so far (a self-hit's, at its point); 2 how far the last one landed from its point; 3 its part; 4 the
// capsules drawn now.
void PF_selfhit_info()
{
    const int what = static_cast<int>(G_FLOAT(OFS_PARM0));
    float     v    = -1.f;
    switch (what)
    {
        case 0:
            v = static_cast<float>(record.lastPart);
            break;
        case 1:
            v = static_cast<float>(record.preciseWounds);
            break;
        case 2:
            v = record.preciseOff;
            break;
        case 3:
            v = static_cast<float>(record.precisePart);
            break;
        case 4:
            v = static_cast<float>(current().size());
            break;
        default:
            break;
    }
    G_FLOAT(OFS_RETURN) = v;
}

// vector selfhit_point(float part, float along): the point `along` the axis of the drawn capsule of `part` (0 its
// first end, 1 its second: a forearm's elbow and wrist, a hand's wrist and fingers, the torso's and the legs' bottom
// and top), '0 0 0' if it is not drawn (the tests' aim).
void PF_selfhit_point()
{
    const int   part  = static_cast<int>(G_FLOAT(OFS_PARM0));
    const float along = G_FLOAT(OFS_PARM1);
    glm::vec3   p{0.f};
    for (const Capsule& c : current())
    {
        if (c.part == part)
        {
            p = c.a + (c.b - c.a) * along;
        }
    }
    float* out = G_VECTOR(OFS_RETURN);
    out[0]     = p.x;
    out[1]     = p.y;
    out[2]     = p.z;
}

} // namespace qvr::selfshot

// SV_PushEntity: a hand's missile (.vr_ss_skip, set by QC VR_ShotLaunched) meets its shooter's own drawn body and
// hands before what its move met: it stops there, struck (.vr_ss_struck, its time: its touch meets him, QC
// VR_OwnerSpared), and never again (.vr_ss_skip 0). Started inside one (a muzzle against your forearm): there.
extern "C" void VR_SelfShotMove(edict_t* missile, trace_t* trace, const float end[3])
{
    using namespace qvr;
    const progs::FieldOffsets& f = progs::fields();
    if (f.vr_ss_skip < 0 || f.vr_ss_struck < 0 || progs::fieldFloat(missile, f.vr_ss_skip) < 64.f || !missile->v.owner)
    {
        return;
    }
    edict_t*        owner  = PROG_TO_EDICT(missile->v.owner);
    const int       skip   = static_cast<int>(progs::fieldFloat(missile, f.vr_ss_skip)) - 64;
    const glm::vec3 a      = geom::vec(missile->v.origin);
    const glm::vec3 b      = geom::vec(end);
    const float     radius = za::min(4.f, za::max(0.f, (missile->v.maxs[0] - missile->v.mins[0]) * 0.5f));
    selfshot::Hit   hit;
    if (!selfshot::segment(selfshot::shotBody(owner), a, b, radius, skip, hit) || hit.fraction > trace->fraction)
    {
        return;
    }
    selfshot::record.lastPart = hit.part;
    const float len           = glm::length(b - a);
    const float back          = len > 0.01f ? za::min(hit.fraction, 0.1f / len) : 0.f; // (just before its surface)
    trace->fraction           = hit.fraction - back;
    const glm::vec3 at        = a + (b - a) * trace->fraction;
    for (int i = 0; i < 3; i++)
    {
        trace->endpos[i]       = at[i];
        trace->plane.normal[i] = hit.normal[i];
    }
    trace->plane.dist = glm::dot(hit.normal, at);
    trace->allsolid = trace->startsolid        = false;
    trace->ent                                 = owner;
    progs::fieldFloat(missile, f.vr_ss_skip)   = 0.f;
    progs::fieldFloat(missile, f.vr_ss_struck) = static_cast<float>(qcvm->time);
}
