// vr_box3d_legs.cpp -- a player's tracked legs as bodies: the boots, shins and thighs as his client drew them
// (VrMove::legs), pushing the loose props, the corpses and the ragdolls they meet. Kinematic, as the held weapons' bodies,
// and with their mask: never the player himself, his hands or what he holds.
// The shared declarations are in vr_box3d_internal.hpp.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "vr_progs.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_move.hpp"
#include "vr_motion.hpp"
#include "vr_motion_capture.hpp"
#include "vr_server.hpp"
#include "vr_trace_server.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "tunables/vr_tunables_misc_b.hpp"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{
namespace
{
constexpr float legSink = 0.01f; // m: what is sunk deeper in a leg as its body is made, the leg passes through until clear

using LegCorners = za::Array<glm::vec3, VrLegs::corners>;

// The part's corners in its own frame, units: the left leg's as sent, the right's their mirror image. Drawn longer (Leg
// IK Stretch), only its end is further on: the ring it shares with the next part.
[[nodiscard]] LegCorners cornersOf(const VrLegs& legs, int side, int part)
{
    float end = 0.f;
    for (const glm::vec3& c : legs.shape[part])
    {
        end = za::min(end, c.z);
    }
    const float further = (legs.part[side][part].length - 1.f) * end;
    LegCorners  out{};
    for (int i = 0; i < VrLegs::corners; i++)
    {
        const glm::vec3& c             = legs.shape[part][i];
        out[static_cast<za::SizeT>(i)] = glm::vec3{c.x, side ? -c.y : c.y, c.z < 0.8f * end ? c.z + further : c.z};
    }
    return out;
}

[[nodiscard]] b3HullData* legHull(const VrLegs& legs, int side, int part)
{
    const LegCorners                   corners = cornersOf(legs, side, part);
    za::Array<b3Vec3, VrLegs::corners> points{};
    for (za::SizeT i = 0; i < corners.size(); i++)
    {
        points[i] = world->toM(corners[i]);
    }
    return b3CreateHull(points.data(), VrLegs::corners, VrLegs::corners);
}

// Where the part's joint is, as far as the level lets it: round where the player is now (the client drew it round where
// he was a frame ago).
[[nodiscard]] glm::vec3 placeOf(edict_t* player, const VrLegs& legs, int side, int part)
{
    const glm::vec3 org  = vec(player->v.origin);
    const glm::vec3 pos  = org + legs.part[side][part].at;
    const auto      wall = qvr::worldtrace::serverLine(org, pos, player);
    return wall.startsolid || wall.fraction < 1.f ? glm::vec3{vec(wall.endpos)} : pos;
}

[[nodiscard]] bool sameShape(const World::LegBody& leg, const VrLegs& legs, int side, int part)
{
    if (za::abs(leg.length - legs.part[side][part].length) > 0.01f)
    {
        return false;
    }
    for (int i = 0; i < VrLegs::corners; i++)
    {
        const glm::vec3 d = glm::abs(leg.corner[static_cast<za::SizeT>(i)] - legs.shape[part][i]);
        if (za::max(d.x, za::max(d.y, d.z)) > 0.05f)
        {
            return false;
        }
    }
    return true;
}

void keepShape(World::LegBody& leg, const VrLegs& legs, int side, int part)
{
    leg.length = legs.part[side][part].length;
    for (int i = 0; i < VrLegs::corners; i++)
    {
        leg.corner[static_cast<za::SizeT>(i)] = legs.shape[part][i];
    }
}

// The things sunk in the leg deeper than `sink`.
void insideLeg(const World::LegBody& leg, float sink, za::Vector<int>& out)
{
    out.clear();
    b3QueryFilter filter = b3DefaultQueryFilter();
    filter.categoryBits  = catReachWeapon;
    filter.maskBits      = catProp | catCorpse;
    overlapShrunk(leg.body,
                  sink,
                  filter,
                  [](b3ShapeId shape, void* raw)
    {
        auto&     nums = *static_cast<za::Vector<int>*>(raw);
        const int num  = numOf(shape);
        if (num > 0 && za::find(nums.begin(), nums.end(), num) == nums.end())
        {
            nums.pushBack(num);
        }
        return true;
    },
                  &out);
}

void dropLeg(World::LegBody& leg)
{
    if (B3_IS_NON_NULL(leg.body))
    {
        b3DestroyBody(leg.body);
    }
    leg.body    = b3_nullBodyId;
    leg.shape   = b3_nullShapeId;
    leg.contact = 0;
    leg.ignore.clear();
}

// What it touches first, for the recorder's takes and vr_flatplay_debug.
void noteContact(World::LegBody& leg, edict_t* player, int side, int part, float speed, const glm::vec3& at)
{
    const bool recording = qvr::motion::wantsEvents() && progs::loopbackSeat(player) == 0;
    if (!recording && !vr_flatplay_debug.value)
    {
        leg.contact = 0;
        return;
    }
    static constexpr const char* names[]  = {"thigh", "shin", "foot"};
    static constexpr const char* events[] = {"thigh", "shin", "sole"};
    b3ContactData                cd{};
    int                          other = 0;
    if (b3Body_GetContactData(leg.body, &cd, 1) > 0 && cd.manifoldCount)
    {
        other = numOf(B3_ID_EQUALS(b3Shape_GetBody(cd.shapeIdA), leg.body) ? cd.shapeIdB : cd.shapeIdA);
    }
    if (other > 0 && other < static_cast<int>(world->slots.size()) && other != leg.contact)
    {
        edict_t* target = EDICT_NUM(other);
        if (vr_flatplay_debug.value)
        {
            Con_Printf("flatkick: %s contact %s at %.1f u/s\n", names[part], PR_GetString(target->v.classname), speed);
        }
        if (recording)
        {
            qvr::motion::qcEvent(events[part], side ? "right" : "left", -1, speed, &at.x, target, "contact");
        }
    }
    leg.contact = other;
}

void syncLeg(World::LegBody& leg, edict_t* player, int num, const VrLegs* legs, int side, int part, float dt)
{
    if (!legs || !legs->has(side, part) || dt <= 0.f)
    {
        dropLeg(leg);
        return;
    }
    const glm::vec3 pos = placeOf(player, *legs, side, part);
    const glm::quat rot = legs->part[side][part].rot;
    if (B3_IS_NULL(leg.body))
    {
        b3HullData* hull = legHull(*legs, side, part);
        if (!hull)
        {
            return;
        }
        b3BodyDef def              = b3DefaultBodyDef();
        def.type                   = b3_kinematicBody;
        def.position               = world->toM(pos);
        def.rotation               = toB3(rot);
        def.userData               = userOf(num);
        leg.body                   = b3CreateBody(world->id, &def);
        b3ShapeDef shape           = shapeDef(num, catReachWeapon, catProp | catCorpse);
        shape.enablePreSolveEvents = true; // (preSolve: not what it was made around)
        leg.shape                  = b3CreateHullShape(leg.body, &shape, hull);
        b3DestroyHull(hull);
        keepShape(leg, *legs, side, part);
        insideLeg(leg, legSink, leg.ignore);
        return;
    }
    if (!sameShape(leg, *legs, side, part)) // (stretched further, another build or world scale)
    {
        if (b3HullData* hull = legHull(*legs, side, part))
        {
            b3Shape_SetHull(leg.shape, hull);
            b3DestroyHull(hull);
        }
        keepShape(leg, *legs, side, part);
    }
    if (!leg.ignore.empty())
    {
        za::Vector<int>& now = world->legsInside;
        insideLeg(leg, 0.f, now);
        za::vectorEraseIf(leg.ignore, [&](int n) { return za::find(now.begin(), now.end(), n) == now.end(); });
    }
    const b3WorldTransform xf   = b3Body_GetTransform(leg.body);
    const glm::vec3        from = world->toU(xf.p);
    if (glm::distance(pos, from) > 0.5f * world->m2u)
    {
        b3Body_SetTransform(leg.body, world->toM(pos), toB3(rot));
        b3Body_SetLinearVelocity(leg.body, b3Vec3_zero);
        b3Body_SetAngularVelocity(leg.body, b3Vec3_zero);
        insideLeg(leg, legSink, leg.ignore);
        return;
    }
    // No faster than a hand shoves, at its joint or at its far corner (a shin swings about the knee).
    const glm::quat was = fromB3(xf.q);
    float           far = glm::distance(pos, from);
    for (const glm::vec3& c : leg.corner)
    {
        const glm::vec3 at{c.x, side ? -c.y : c.y, c.z * leg.length};
        far = za::max(far, glm::distance(pos + rot * at, from + was * at));
    }
    const float     limit = za::max(0.1f, vr_box3d_hand_push_speed.value) * world->m2u * dt;
    const float     share = far > limit ? limit / far : 1.f;
    const glm::vec3 to    = glm::mix(from, pos, share);
    b3Body_SetTargetTransform(leg.body,
                              b3WorldTransform{world->toM(to), toB3(glm::normalize(glm::slerp(was, rot, share)))},
                              dt,
                              true);
    noteContact(leg, player, side, part, za::min(far, limit) / dt, from);
}
} // namespace

void syncLegs(edict_t* player, int num, float dt)
{
    const bool  playing = !player->free && svs.clients[num - 1].active && player->v.health > 0.f;
    const auto* move    = playing ? qvr::server::clientMove(player) : nullptr;
    if (move && (move->legs.shown & VrLegs::striking))
    {
        move = nullptr; // (the strike's own blow pushes)
    }
    auto& bodies = world->legs[static_cast<za::SizeT>(num)];
    for (int i = 0; i < 2 * VrLegs::parts; i++)
    {
        World::LegBody& leg = bodies[static_cast<za::SizeT>(i)];
        if (B3_IS_NON_NULL(leg.body) || (move && move->legs.shown))
        {
            syncLeg(leg, player, num, move ? &move->legs : nullptr, i / VrLegs::parts, i % VrLegs::parts, dt);
        }
    }
}

const World::LegBody* legOf(b3BodyId body, int player)
{
    if (player < 1 || player >= static_cast<int>(world->legs.size()))
    {
        return nullptr;
    }
    for (const World::LegBody& leg : world->legs[static_cast<za::SizeT>(player)])
    {
        if (B3_IS_NON_NULL(leg.body) && B3_ID_EQUALS(leg.body, body))
        {
            return &leg;
        }
    }
    return nullptr;
}

bool legSkips(const World::LegBody& leg, int player, int num)
{
    return za::find(leg.ignore.begin(), leg.ignore.end(), num) != leg.ignore.end() || graced(player, num) ||
           smallGibSpared(num);
}
} // namespace box3d::detail

namespace qvr::box3d
{
bool legGap(int player, int side, int part, const glm::vec3& at, float& gap)
{
    if (!world || player < 1 || player >= static_cast<int>(world->legs.size()))
    {
        return false;
    }
    const World::LegBody& leg = world->legs[static_cast<za::SizeT>(player)][static_cast<za::SizeT>(side * VrLegs::parts + part)];
    if (B3_IS_NULL(leg.body))
    {
        return false;
    }
    const b3WorldTransform xf    = b3Body_GetTransform(leg.body);
    const glm::vec3        p     = glm::inverse(fromB3(xf.q)) * glmv(b3Sub(world->toM(at), xf.p));
    const b3HullData*      hull  = b3Shape_GetHull(leg.shape);
    const b3Plane*         side0 = b3GetHullPlanes(hull);
    float                  most  = -1e9f;
    for (int i = 0; i < hull->faceCount; i++)
    {
        most = za::max(most,
                       glm::dot(glm::vec3{side0[i].normal.x, side0[i].normal.y, side0[i].normal.z}, p) - side0[i].offset);
    }
    gap = most * world->m2u;
    return true;
}

int legCorners(int player, int side, int part, glm::vec3* out, int most)
{
    float unused = 0.f;
    if (!legGap(player, side, part, glm::vec3{0.f}, unused))
    {
        return 0;
    }
    const World::LegBody& leg = world->legs[static_cast<za::SizeT>(player)][static_cast<za::SizeT>(side * VrLegs::parts + part)];
    const b3WorldTransform xf     = b3Body_GetTransform(leg.body);
    const b3HullData*      hull   = b3Shape_GetHull(leg.shape);
    const b3Vec3*          points = b3GetHullPoints(hull);
    const int              count  = za::min(hull->vertexCount, most);
    for (int i = 0; i < count; i++)
    {
        out[i] = world->toU(b3TransformPoint(xf, points[i]));
    }
    return count;
}

float bootGap(edict_t* player, int side, const glm::vec3& lo, const glm::vec3& hi)
{
    constexpr int boot = VrLegs::parts - 1;
    const auto*   move = world ? server::clientMove(player) : nullptr;
    if (!move || !move->legs.own(side))
    {
        return -1.f;
    }
    const LegCorners                   corners = cornersOf(move->legs, side, boot);
    const glm::vec3                    at      = placeOf(player, move->legs, side, boot) - lo;
    const glm::quat                    rot     = move->legs.part[side][boot].rot;
    za::Array<b3Vec3, VrLegs::corners> foot{};
    for (za::SizeT i = 0; i < corners.size(); i++)
    {
        foot[i] = world->toM(at + rot * corners[i]);
    }
    za::Array<b3Vec3, 8> box{};
    for (za::SizeT i = 0; i < box.size(); i++)
    {
        box[i] = world->toM((hi - lo) * glm::vec3{(i & 1) != 0, (i & 2) != 0, (i & 4) != 0});
    }
    b3DistanceInput in{};
    in.proxyA    = {foot.data(), static_cast<int>(foot.size()), 0.f};
    in.proxyB    = {box.data(), static_cast<int>(box.size()), 0.f};
    in.transform = b3Transform_identity;
    b3SimplexCache cache{};
    return b3ShapeDistance(&in, &cache, nullptr, 0).distance * world->m2u;
}
} // namespace qvr::box3d
