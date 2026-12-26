// vr_box3d_limb.cpp -- a cut-off limb as a small ragdoll of its own (docs/vr-port/archive/ROUND29.md, "limbsys").
//
// The piece stays the one prop it always was (QC's vr_limb: carried, thrown, skewered, burnt, saved by the code every
// prop has): its entity is one part of it, the root (the entity's .frame says which: the cut end's as it is made, the
// one gripped once a hand has taken it, limbGrip), and that part's hull is the prop's body. Its other parts are bodies
// of this file's, hung from it by the ragdoll's own joints and limits (createRagdollJoints'). Held or skewered, the
// root goes where the hand or the blade has it and the others hang. Its pose is published as a ragdoll's (a co-op guest
// gets it as one), drawn from the entity's own place (ragdoll::swapModels).

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "cmd.h"
#include "host.h"
#include "vr_box3d.hpp"
#include "vr_box3d_internal.hpp"
#include "vr_geom.hpp"
#include "vr_grip.hpp"
#include "vr_gripfit.hpp"
#include "vr_held.hpp"
#include "vr_progs.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragpose.hpp"
#include "vr_ragdoll_server.hpp"
#include "vr_ragdoll_settings.hpp"
#include "vr_units.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "tunables/vr_tunables_misc_l.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace box3d::detail
{
namespace
{
constexpr float jointGapMost = 12.f; // units: a part this far off its joint before a step: the piece was moved by the QC
// Held or skewered: not its holder's other hand, body or props.
constexpr za::U64 hangMask = catWorld | catMover | catCorpse | catGripHand;

[[nodiscard]] const ragdoll::Rig* rigOf(edict_t* ent)
{
    return ent->free ? nullptr : ragdoll::limbRigFor(modelOf(ent));
}

[[nodiscard]] float scaleOf(edict_t* ent)
{
    return za::clamp(1.f + fieldVec(ent, fields().model_scale).x, 0.25f, 4.f);
}

[[nodiscard]] int rootOf(edict_t* ent, const ragdoll::Rig& rig)
{
    return za::clamp(static_cast<int>(ent->v.frame), 0, rig.numBones - 1);
}

[[nodiscard]] LimbPose entityPose(edict_t* ent)
{
    return {glm::normalize(glm::quat_cast(held::axesFromAngles(ent->v.angles, false))), vec(ent->v.origin)};
}

[[nodiscard]] LimbPose bodyPose(b3BodyId body)
{
    const b3WorldTransform x = b3Body_GetTransform(body);
    return {fromB3(x.q), world->toU(x.p)};
}

[[nodiscard]] LimbPose inPose(const LimbPose& of, const LimbPose& p) // p, given in `of`'s space, in the world's
{
    return {glm::normalize(of.rot * p.rot), of.rot * p.pos + of.pos};
}

[[nodiscard]] LimbPose from(const LimbPose& of, const LimbPose& p) // p, given in the world's space, in `of`'s
{
    const glm::quat back = glm::inverse(of.rot);
    return {glm::normalize(back * p.rot), back * (p.pos - of.pos)};
}

[[nodiscard]] Limb* limbOf(int num)
{
    if (world)
    {
        for (Limb& l : world->limbs)
        {
            if (l.num == num)
            {
                return &l;
            }
        }
    }
    return nullptr;
}

static_assert([]
{
    LimbUpdates updates;
    if (!updates.publish(false) || !updates.publish(false) || updates.publish(false))
        return false;
    const auto old = updates.serial;
    updates.edited();
    return updates.serial != old && updates.publish(false) && updates.publish(false) && !updates.publish(false);
}());

void destroyParts(Limb& l)
{
    for (int b = 0; b < maxLimbParts; b++)
    {
        b3BodyId& body = l.body[static_cast<za::SizeT>(b)];
        if (B3_IS_NON_NULL(body) && b3Body_IsValid(body))
        {
            b3DestroyBody(body);
        }
        body                               = b3_nullBodyId;
        l.joint[static_cast<za::SizeT>(b)] = b3_nullJointId;
    }
    l.base = b3_nullBodyId;
    l.made = false;
}

void destroyLimb(Limb& l)
{
    destroyParts(l);
    for (b3BodyId* const b : {&l.anchor, &l.pull, &l.fist})
    {
        if (B3_IS_NON_NULL(*b) && b3Body_IsValid(*b))
        {
            b3DestroyBody(*b);
        }
        *b = b3_nullBodyId;
    }
    ragdoll::server::unpublish(l.num);
}

// The saved bends (QC's .vr_limb_bend1..3: the first parts' turns in the root's space, as rotation vectors).
[[nodiscard]] int bendField(int i)
{
    const FieldOffsets& f = fields();
    return i == 0 ? f.vr_limb_bend1 : i == 1 ? f.vr_limb_bend2 : f.vr_limb_bend3;
}
constexpr int maxBends = 3;

// Each part's place in the root's space from its turn there: on its joints, outward from the root.
void settleOnJoints(Limb& l)
{
    const ragdoll::Rig& rig                 = *l.rig;
    za::U32             done                = 1u << l.root;
    l.local[static_cast<za::SizeT>(l.root)] = LimbPose{};
    for (int pass = 0; pass < rig.numBones; pass++)
    {
        for (int b = 1; b < rig.numBones; b++)
        {
            const int  p  = rig.bones[b].parent;
            const bool up = (done & (1u << p)) != 0, own = (done & (1u << b)) != 0;
            if (up == own)
            {
                continue;
            }
            const LimbPose& have  = l.local[static_cast<za::SizeT>(up ? p : b)];
            LimbPose&       other = l.local[static_cast<za::SizeT>(up ? b : p)];
            const glm::vec3 pivot = rig.bones[b].pivot * l.scale;
            other.pos             = have.rot * pivot + have.pos - other.rot * pivot;
            done |= 1u << (up ? b : p);
        }
    }
}

void readBends(Limb& l, edict_t* ent)
{
    int i = 0;
    for (int b = 0; b < l.rig->numBones; b++)
    {
        if (b == l.root)
        {
            continue;
        }
        glm::vec3 turn{0.f};
        if (i < maxBends && bendField(i) >= 0)
        {
            turn = fieldVec(ent, bendField(i));
        }
        i++;
        const float a = glm::length(turn);
        l.local[static_cast<za::SizeT>(b)].rot = a > 1e-4f ? glm::angleAxis(a, turn / a) : glm::quat{1.f, 0.f, 0.f, 0.f};
    }
    settleOnJoints(l);
}

void writeBends(const Limb& l, edict_t* ent)
{
    int i = 0;
    for (int b = 0; b < l.rig->numBones && i < maxBends; b++)
    {
        if (b == l.root)
        {
            continue;
        }
        glm::quat q = l.local[static_cast<za::SizeT>(b)].rot;
        q           = q.w < 0.f ? -q : q;
        const glm::vec3 im{q.x, q.y, q.z};
        const float     s = glm::length(im);
        if (bendField(i) >= 0)
        {
            setFieldVec(ent, bendField(i), s > 1e-5f ? im / s * (2.f * za::acos(za::clamp(q.w, 0.f, 1.f))) : glm::vec3{0.f});
        }
        i++;
    }
}

[[nodiscard]] Limb& ensureLimb(edict_t* ent, const ragdoll::Rig& rig)
{
    const int num = NUM_FOR_EDICT(ent);
    Limb*     l   = limbOf(num);
    if (l && (l->rig != &rig || ent->freetime > l->born))
    {
        destroyLimb(*l);
    }
    else if (l)
    {
        return *l;
    }
    if (!l)
    {
        world->limbs.emplaceBack();
        l = &world->limbs.back();
    }
    *l           = Limb{};
    l->num       = num;
    l->rig       = &rig;
    l->born      = static_cast<float>(world->limbsNow);
    l->order     = ++world->limbsMade;
    l->scale     = scaleOf(ent);
    l->root      = rootOf(ent, rig);
    float volume = 0.f;
    for (int b = 0; b < rig.numBones; b++)
    {
        float v = 0.f;
        if (b3HullData* hull = boneHull(rig.bones[b], l->scale / world->m2u, v))
        {
            b3DestroyHull(hull);
        }
        l->share[static_cast<za::SizeT>(b)] = za::max(v, 1e-7f);
        volume += l->share[static_cast<za::SizeT>(b)];
    }
    for (int b = 0; b < rig.numBones; b++)
    {
        l->share[static_cast<za::SizeT>(b)] /= volume;
    }
    readBends(*l, ent);
    return *l;
}

[[nodiscard]] float massOf(edict_t* ent)
{
    const float mass = massSetting(ent, modelOf(ent));
    return mass > 0.f ? mass : 3.f;
}

// Part `b`'s hull on `body`, at `at` in it (units): it weighs its share of the piece.
void addPart(const Limb& l, int b, float mass, b3ShapeDef def, b3BodyId body, const LimbPose& at)
{
    float       v    = 0.f;
    b3HullData* hull = boneHull(l.rig->bones[b], l.scale / world->m2u, v);
    if (!hull)
    {
        return;
    }
    def.density = mass * l.share[static_cast<za::SizeT>(b)] / za::max(hull->volume, 1e-7f);
    b3CreateTransformedHullShape(body, &def, hull, b3Transform{b3v(at.pos / world->m2u), toB3(at.rot)}, b3Vec3_one);
    b3DestroyHull(hull); // (the world keeps its own copy)
}

void makeParts(Limb& l, edict_t* ent, const LimbPose& root, const glm::vec3& vel, const glm::vec3& spin, float gravity)
{
    const float     mass   = massOf(ent);
    const glm::vec3 middle = root.pos;
    for (int b = 0; b < l.rig->numBones; b++)
    {
        if (b == l.root)
        {
            continue;
        }
        const LimbPose at  = inPose(root, l.local[static_cast<za::SizeT>(b)]);
        b3BodyDef      def = b3DefaultBodyDef();
        def.userData       = userOf(l.num);
        def.type           = b3_dynamicBody;
        def.position       = world->toM(at.pos);
        def.rotation       = toB3(at.rot);
        def.linearDamping  = 0.05f;
        def.angularDamping = za::max(qvr::box3d::detail::classSetting(PR_GetString(ent->v.classname),
                                                                      qvr::box3d::detail::Tune::Damping),
                                     0.f);
        def.gravityScale   = gravity;
        def.sleepThreshold = za::max(smallPropSleepThreshold, vr_box3d_gib_sleep.value); // (as the root's, a small gib)
        def.linearVelocity = world->toM(vel + glm::cross(spin, at.pos - middle));
        def.angularVelocity               = b3v(spin);
        def.isAwake                       = !l.asleep;
        const b3BodyId body               = b3CreateBody(world->id, &def);
        l.body[static_cast<za::SizeT>(b)] = body;
        b3ShapeDef sd                     = shapeDef(l.num, catProp, l.loose ? propMask | catReach : hangMask);
        sd.enableCustomFiltering          = true;
        sd.enablePreSolveEvents           = true;
        sd.enableContactEvents            = true;
        sd.enableHitEvents                = true;
        sd.baseMaterial.friction          = 0.8f;
        addPart(l, b, mass, sd, body, LimbPose{});
    }
    l.made = true;
    l.base = b3_nullBodyId;
}

[[nodiscard]] b3BodyId partBody(const Limb& l, int b)
{
    return b == l.root ? l.base : l.body[static_cast<za::SizeT>(b)];
}

// The parts' joints, the ragdoll's own (createRagdollJoints): made again whenever the root's body is another.
void joinParts(Limb& l, edict_t* ent, b3BodyId base)
{
    l.base             = base;
    const float limits = za::clamp(qvr::box3d::detail::classSetting(PR_GetString(ent->v.classname),
                                                                    qvr::box3d::detail::Tune::Limits),
                                   0.05f,
                                   3.f);
    const float heavy  = massOf(ent);
    const float k      = l.scale / world->m2u;
    for (int b = 1; b < l.rig->numBones; b++)
    {
        b3JointId& joint = l.joint[static_cast<za::SizeT>(b)];
        if (B3_IS_NON_NULL(joint) && b3Joint_IsValid(joint))
        {
            b3DestroyJoint(joint, false);
        }
        const ragdoll::Bone& bone = l.rig->bones[b];
        const float friction = heavy * l.share[static_cast<za::SizeT>(b)] * za::max(vr_limbs_joint_friction.value, 0.f);
        const auto  setBase  = [&](b3JointDef& def)
        {
            def.bodyIdA     = partBody(l, bone.parent);
            def.bodyIdB     = partBody(l, b);
            def.localFrameA = b3Transform{b3v(bone.pivot * k), toB3(ragpose::jointFrameA(bone))};
            def.localFrameB = b3Transform{b3v(bone.pivot * k), toB3(ragpose::jointFrameB(bone))};
        };
        // (A weak spring for its damping, as the ragdoll's joints have: without it a hanging foot went round inside its
        // limits without end, what held it still.)
        const auto damped = [](auto& jd, float rate)
        {
            constexpr float hertz = 0.5f;
            jd.enableSpring       = rate > 0.f;
            jd.hertz              = hertz;
            jd.dampingRatio       = rate / (4.f * glm::pi<float>() * hertz);
        };
        if (bone.joint == ragdoll::Joint::Hinge)
        {
            b3RevoluteJointDef jd = b3DefaultRevoluteJointDef();
            setBase(jd.base);
            jd.enableLimit    = true;
            jd.lowerAngle     = za::max(bone.lower * limits, -0.99f * glm::pi<float>());
            jd.upperAngle     = za::min(bone.upper * limits, 0.99f * glm::pi<float>());
            jd.enableMotor    = friction > 0.f;
            jd.maxMotorTorque = friction;
            damped(jd, vr_limbs_hinge_damping.value);
            joint = b3CreateRevoluteJoint(world->id, &jd);
        }
        else
        {
            b3SphericalJointDef jd = b3DefaultSphericalJointDef();
            setBase(jd.base);
            jd.enableConeLimit  = true;
            jd.coneAngle        = za::min(bone.cone * limits, glm::pi<float>());
            jd.coneAngleY       = bone.coneY > 0.f ? za::min(bone.coneY * limits, glm::pi<float>()) : 0.f;
            jd.enableTwistLimit = true;
            jd.lowerTwistAngle  = -za::min(bone.twist * limits, 0.99f * glm::pi<float>());
            jd.upperTwistAngle  = za::min(bone.twist * limits, 0.99f * glm::pi<float>());
            jd.enableMotor      = friction > 0.f;
            jd.maxMotorTorque   = friction;
            damped(jd, vr_limbs_ball_damping.value);
            joint = b3CreateSphericalJoint(world->id, &jd);
        }
    }
}

// The kinematic body the root is while the entity has none of its own (skewered on a blade).
[[nodiscard]] b3BodyId followAnchor(Limb& l, const LimbPose& at, float dt)
{
    const b3WorldTransform to{world->toM(at.pos), toB3(at.rot)};
    if (B3_IS_NULL(l.anchor) || !b3Body_IsValid(l.anchor))
    {
        b3BodyDef def = b3DefaultBodyDef();
        def.userData  = userOf(l.num);
        def.type      = b3_kinematicBody;
        def.position  = to.p;
        def.rotation  = to.q;
        l.anchor      = b3CreateBody(world->id, &def);
    }
    else if (glm::distance(bodyPose(l.anchor).pos, at.pos) > 64.f)
    {
        b3Body_SetTransform(l.anchor, to.p, to.q);
    }
    else
    {
        b3Body_SetTargetTransform(l.anchor, to, dt, true);
    }
    return l.anchor;
}

[[nodiscard]] float widestGap(const Limb& l)
{
    float most = 0.f;
    for (int b = 1; b < l.rig->numBones; b++)
    {
        const glm::vec3 pivot = l.rig->bones[b].pivot * l.scale;
        const LimbPose  p = bodyPose(partBody(l, l.rig->bones[b].parent)), c = bodyPose(partBody(l, b));
        most = za::max(most, glm::distance(p.rot * pivot + p.pos, c.rot * pivot + c.pos));
    }
    return most;
}

// More jointed pieces than vr_limbs_jointed_max: the oldest loose ones are one body each from here on, bent as they lie.
void capJointed()
{
    int       jointed = 0;
    const int most    = static_cast<int>(vr_limbs_jointed_max.value);
    for (const Limb& l : world->limbs)
    {
        jointed += l.stiff ? 0 : 1;
    }
    while (jointed > most)
    {
        Limb* oldest = nullptr;
        for (Limb& l : world->limbs)
        {
            if (!l.stiff && l.loose && (!oldest || l.order < oldest->order))
            {
                oldest = &l;
            }
        }
        if (!oldest)
        {
            return;
        }
        destroyParts(*oldest);
        oldest->stiff = true;
        destroyBody(slotOf(oldest->num)); // (made again with every part's hull: addLimbShapes)
        jointed--;
    }
}

// The hand that holds the piece, in the way of the parts that hang from the one held: the drawn hand (its palm and each
// finger a hull, half closed), where the piece has it. Without it a forearm swung through the fingers and the palm.
void syncGripHand(Limb& l, edict_t* ent, float dt)
{
    constexpr float     curl   = 1.5f;
    const FieldOffsets& f      = fields();
    const int           hand   = !l.loose && f.carry_player >= 0 ? grip::serverHand(l.num) : -1;
    const int           player = hand >= 0 ? NUM_FOR_EDICT(PROG_TO_EDICT(fieldInt(ent, f.carry_player))) : 0;
    const bool          alive  = B3_IS_NON_NULL(l.fist) && b3Body_IsValid(l.fist);
    const int           whose  = hand >= 0 && player > 0 ? player * 2 + hand : -1;
    grip::Place         held;
    if (whose < 0 || !grip::serverPlace(l.num, held))
    {
        if (alive)
        {
            b3DestroyBody(l.fist);
        }
        l.fist = b3_nullBodyId;
        return;
    }
    const glm::mat3        turn = glm::transpose(held.rot);
    const LimbPose         at   = inPose(entityPose(ent), {glm::normalize(glm::quat_cast(turn)), -(turn * held.pos)});
    const b3WorldTransform to{world->toM(at.pos), toB3(at.rot)};
    if (alive && l.fistOf == whose && l.fistRoot == l.root && glm::distance(bodyPose(l.fist).pos, at.pos) < 16.f)
    {
        b3Body_SetTargetTransform(l.fist, to, dt, true);
        return;
    }
    if (alive)
    {
        b3DestroyBody(l.fist);
    }
    l.fist = b3_nullBodyId;
    za::Vector<glm::vec3> points[1 + gripfit::rigFingers];
    if (!gripfit::handPoints(player, hand, curl, points))
    {
        return;
    }
    b3BodyDef def            = b3DefaultBodyDef();
    def.userData             = userOf(l.num);
    def.type                 = b3_kinematicBody;
    def.position             = to.p;
    def.rotation             = to.q;
    l.fist                   = b3CreateBody(world->id, &def);
    l.fistOf                 = whose;
    l.fistRoot               = l.root;
    b3ShapeDef sd            = shapeDef(l.num, catGripHand, catProp);
    sd.enableCustomFiltering = true;
    for (za::Vector<glm::vec3>& part : points)
    {
        za::Array<b3Vec3, 64> hullPoints{};
        int                   n = 0;
        for (const glm::vec3& p : part)
        {
            if (n < 64)
            {
                hullPoints[static_cast<za::SizeT>(n++)] = b3v(p / world->m2u);
            }
        }
        if (b3HullData* const hull = n >= 4 ? b3CreateHull(hullPoints.data(), n, 32) : nullptr)
        {
            b3CreateHullShape(l.fist, &sd, hull);
            b3DestroyHull(hull);
        }
    }
}

// The second hand's pull on the part it has hold of (limbPull), a soft joint to a body at the hand.
void syncPull(Limb& l, float dt)
{
    const bool on = l.pullPart >= 0 && l.pullPart != l.root && world->limbsNow - l.pulledAt < 0.1;
    if (!on)
    {
        if (B3_IS_NON_NULL(l.pull) && b3Body_IsValid(l.pull))
        {
            b3DestroyBody(l.pull);
        }
        l.pull = b3_nullBodyId;
        return;
    }
    const b3BodyId part = l.body[static_cast<za::SizeT>(l.pullPart)];
    if (B3_IS_NULL(l.pull) || !b3Body_IsValid(l.pull) || !B3_ID_EQUALS(l.pulled, part))
    {
        if (B3_IS_NON_NULL(l.pull) && b3Body_IsValid(l.pull))
        {
            b3DestroyBody(l.pull);
        }
        b3BodyDef def         = b3DefaultBodyDef();
        def.userData          = userOf(l.num);
        def.type              = b3_kinematicBody;
        def.position          = world->toM(l.pullTo);
        l.pull                = b3CreateBody(world->id, &def);
        l.pulled              = part;
        b3DistanceJointDef jd = b3DefaultDistanceJointDef();
        jd.base.bodyIdA       = l.pull;
        jd.base.bodyIdB       = part;
        jd.base.localFrameB   = b3Transform{b3v(l.pullAt / world->m2u), b3Quat_identity};
        jd.length             = 0.005f;
        jd.enableSpring       = true;
        jd.hertz              = 12.f;
        jd.dampingRatio       = 1.f;
        b3CreateDistanceJoint(world->id, &jd);
    }
    b3Body_SetTargetTransform(l.pull, b3WorldTransform{world->toM(l.pullTo), b3Quat_identity}, dt, true);
}
} // namespace

// A hanging part against the hand holding the piece (syncGripHand), but not where its joint is in the hand: it is in
// the hand there whichever way it bends.
bool limbMeetsHand(int num, b3ShapeId part, b3ShapeId hand)
{
    const Limb* l = limbOf(num);
    if (!l || !l->made)
    {
        return false;
    }
    const b3BodyId body = b3Shape_GetBody(part);
    int            p    = -1;
    for (int b = 0; b < l->rig->numBones; b++)
    {
        p = b != l->root && B3_ID_EQUALS(l->body[static_cast<za::SizeT>(b)], body) ? b : p;
    }
    if (p < 0)
    {
        return false;
    }
    int joint = p; // (the part whose joint with its parent leads from `p` to the root)
    for (int b = l->root; b >= 0; b = l->rig->bones[b].parent)
    {
        joint = l->rig->bones[b].parent == p ? b : joint;
    }
    const LimbPose  at    = bodyPose(body);
    const glm::vec3 pivot = at.rot * (l->rig->bones[joint].pivot * l->scale) + at.pos;
    const glm::vec3 near  = world->toU(b3Shape_GetClosestPoint(hand, world->toM(pivot)));
    return glm::distance(near, pivot) > 0.01f * qvr::units::metresToUnits();
}

const Limb* limbFor(int num)
{
    return limbOf(num);
}

// The shapes of a limb's prop body (addPropShapes): its root part's hull; stiff (over the cap), every part's as it is bent.
bool addLimbShapes(edict_t* ent, int num, b3BodyId body, bool held)
{
    const ragdoll::Rig* rig = rigOf(ent);
    if (!rig)
    {
        return false;
    }
    const Limb& l   = ensureLimb(ent, *rig);
    b3ShapeDef  def = shapeDef(num, held ? catHeld : catProp, held ? catProp | catCorpse : propMask | catReach);
    def.baseMaterial.restitution = 0.f;
    def.enableContactEvents      = !held;
    def.enableHitEvents          = !held;
    def.enablePreSolveEvents     = true;
    def.enableCustomFiltering    = true;
    const float mass             = massOf(ent);
    for (int b = 0; b < rig->numBones; b++)
    {
        if (b == l.root || l.stiff)
        {
            addPart(l, b, mass, def, body, l.local[static_cast<za::SizeT>(b)]);
        }
    }
    return true;
}

// How a piece's parts are damped, set as it changes. Loose and every part of it slow, until it lies still: its joints
// kept a heap of them creeping, all of it awake, longer than one rigid piece each did. Held or on a blade: what hangs
// from it, or a foot went round its ball joint's limit without end, the hand still.
void dampLimb(Limb& l, edict_t* ent)
{
    constexpr float slow = 0.4f, quick = 0.8f; // m/s
    float           most = 0.f;
    for (int b = 0; b < l.rig->numBones; b++)
    {
        most = za::max(most, b3Length(b3Body_GetLinearVelocity(partBody(l, b))));
    }
    const LimbDamp damp = !l.loose                                           ? LimbDamp::Hanging
                          : most < (l.damp == LimbDamp::Calm ? quick : slow) ? LimbDamp::Calm
                                                                             : LimbDamp::Free;
    if (damp == l.damp)
    {
        return;
    }
    l.damp            = damp;
    const float asGib = za::max(qvr::box3d::detail::classSetting(PR_GetString(ent->v.classname),
                                                                 qvr::box3d::detail::Tune::Damping),
                                0.f);
    for (int b = 0; b < l.rig->numBones; b++)
    {
        const b3BodyId body = partBody(l, b);
        const bool     root = b == l.root;
        const float    free = root ? za::max(vr_throw_spin_drag.value, 0.f) : asGib;
        b3Body_SetLinearDamping(body, damp == LimbDamp::Calm ? 2.f : root ? 0.f : 0.05f);
        b3Body_SetAngularDamping(body,
                                 damp == LimbDamp::Calm               ? 4.f
                                 : damp == LimbDamp::Hanging && !root ? za::max(asGib, vr_limbs_hang_damping.value)
                                                                      : free);
    }
}

// After the slots' (syncEntities): each piece's parts made, joined to the root's body as it is now, carried along when
// the QC moved the piece, let go of when it is gone.
// Taken, or laid otherwise in the hand (grip::serverTake, handOff), the piece goes there whole, bent as it was: only
// its root went, up to 20 cm and half a turn in a frame, and the rest came after it through the hand (an elbow of 65
// degrees at 134) and stayed in it.
static void carryParts(Limb& l, edict_t* ent, b3BodyId base, bool loose)
{
    grip::Place now;
    const bool  inHand = !loose && grip::serverPlace(l.num, now);
    const auto  rot    = inHand ? glm::normalize(glm::quat_cast(now.rot)) : l.handRot;
    // (Kept as the other hand let go, it comes onto this one as that moves: carried there, its joints free.)
    glm::vec3  slackPos;
    glm::quat  slackTurn;
    const bool slack = l.inHand && inHand && grip::handSlack(l.num, slackPos, slackTurn);
    const bool laid  = inHand && !slack &&
                       (!l.inHand || glm::distance(now.pos, l.handPos) > 0.2f ||
                        za::fabs(glm::dot(rot, l.handRot)) < 0.9998f); // (2 degrees)
    l.inHand         = inHand;
    if (!inHand)
    {
        return;
    }
    l.handPos = now.pos;
    l.handRot = rot;
    if (!laid)
    {
        return;
    }
    const LimbPose root  = entityPose(ent);
    const auto     place = [&](b3BodyId body, const LimbPose& at)
    {
        b3Body_SetTransform(body, world->toM(at.pos), toB3(at.rot));
        b3Body_SetLinearVelocity(body, b3Vec3_zero);
        b3Body_SetAngularVelocity(body, b3Vec3_zero);
        b3Body_SetAwake(body, true);
    };
    place(base, root);
    for (int b = 0; b < l.rig->numBones; b++)
    {
        if (b != l.root)
        {
            place(l.body[static_cast<za::SizeT>(b)], inPose(root, l.local[static_cast<za::SizeT>(b)]));
        }
    }
    l.asleep = false;
}

void syncLimbs(float dt, double now)
{
    world->limbsNow = now;
    if (!world->limbsScanned)
    {
        world->limbsScanned = true; // (a saved game's, on a blade: no slot's body makes them)
        qvr::progs::forEachEdict(svs.maxclients + 1,
                                 [](edict_t* ent)
        {
            if (const ragdoll::Rig* rig = rigOf(ent))
            {
                (void)ensureLimb(ent, *rig);
            }
        });
    }
    for (za::SizeT i = 0; i < world->limbs.size();)
    {
        Limb&    l   = world->limbs[i];
        edict_t* ent = EDICT_NUM(l.num);
        if (ent->free || ent->freetime > l.born || rigOf(ent) != l.rig)
        {
            destroyLimb(l);
            world->limbs[i] = world->limbs.back();
            world->limbs.popBack();
            continue;
        }
        i++;
    }
    capJointed();
    for (Limb& l : world->limbs)
    {
        edict_t* ent = EDICT_NUM(l.num);
        Slot&    s   = slotOf(l.num);
        const bool own = (s.kind == Kind::Prop || s.kind == Kind::Held) && B3_IS_NON_NULL(s.body) && b3Body_IsValid(s.body);
        const bool loose = own && s.kind == Kind::Prop;
        if (l.stiff)
        {
            l.loose = loose;
            continue;
        }
        const b3BodyId base = own ? s.body : followAnchor(l, entityPose(ent), dt);
        const float    g    = loose ? s.gravityScale : 1.f;
        if (!l.made)
        {
            l.loose  = loose;
            l.asleep = loose && s.asleep;
            l.updates.edited();
            makeParts(l, ent, bodyPose(base), vec(ent->v.velocity), loose ? s.spin : glm::vec3{0.f}, g);
        }
        else if (!B3_ID_EQUALS(base, l.base))
        {
            l.asleep = false;
        }
        if (!B3_ID_EQUALS(base, l.base))
        {
            joinParts(l, ent, base);
            l.damp = LimbDamp::Unset; // (another body the root: its own damping)
        }
        if (l.loose != loose)
        {
            l.loose = loose;
            for (int b = 0; b < l.rig->numBones; b++)
            {
                if (b == l.root)
                {
                    continue;
                }
                b3ShapeId shape = b3_nullShapeId;
                if (b3Body_GetShapes(l.body[static_cast<za::SizeT>(b)], &shape, 1) == 1)
                {
                    b3Filter filter = b3Shape_GetFilter(shape);
                    filter.maskBits = loose ? propMask | catReach : hangMask;
                    b3Shape_SetFilter(shape, filter, true);
                }
                b3Body_SetAwake(l.body[static_cast<za::SizeT>(b)], true);
            }
        }
        carryParts(l, ent, base, loose);
        if (widestGap(l) > jointGapMost * za::max(l.scale, 1.f))
        {
            // writeLimbs sampled the displaced bodies too. Keep their turns,
            // reconstruct the pivots and discard the separating velocity.
            settleOnJoints(l);
            l.updates.edited();
            const LimbPose root = bodyPose(base);
            for (int b = 0; b < l.rig->numBones; b++)
            {
                if (b != l.root)
                {
                    const LimbPose at   = inPose(root, l.local[static_cast<za::SizeT>(b)]);
                    const b3BodyId body = partBody(l, b);
                    b3Body_SetTransform(body, world->toM(at.pos), toB3(at.rot));
                    b3Body_SetLinearVelocity(body, b3Body_GetLinearVelocity(base));
                    b3Body_SetAngularVelocity(body, b3Body_GetAngularVelocity(base));
                    b3Body_SetAwake(body, true);
                }
            }
        }
        if (g != l.gravity)
        {
            l.gravity = g;
            for (int b = 0; b < l.rig->numBones; b++)
            {
                if (b != l.root)
                {
                    b3Body_SetGravityScale(l.body[static_cast<za::SizeT>(b)], g);
                }
            }
        }
        syncPull(l, dt);
        syncGripHand(l, ent, dt);
        if (!l.asleep)
        {
            dampLimb(l, ent);
        }
    }
}

// The QC knocked the piece (feedProp): its parts are knocked with it, not only its root.
void limbKnocked(int num, const glm::vec3& change)
{
    Limb* l = limbOf(num);
    for (int b = 0; l && l->made && b < l->rig->numBones; b++)
    {
        if (b != l->root)
        {
            const b3BodyId body = l->body[static_cast<za::SizeT>(b)];
            b3Body_SetAwake(body, true);
            b3Body_SetLinearVelocity(body, world->toM(world->toU(b3Body_GetLinearVelocity(body)) + change));
        }
    }
}

// Before each piece of the step (Box3D clears the forces): the parts in water lifted and slowed as the root's prop is.
void limbsInLiquids(float dt)
{
    for (const Limb& l : world->limbs)
    {
        if (!l.made || world->gravity <= 0.f)
        {
            continue;
        }
        edict_t* ent = EDICT_NUM(l.num);
        for (int b = 0; b < l.rig->numBones; b++)
        {
            const b3BodyId body = l.body[static_cast<za::SizeT>(b)];
            if (b == l.root || !b3Body_IsAwake(body))
            {
                continue;
            }
            const b3AABB box  = b3Body_ComputeAABB(body);
            const float  part = submerged(world->toU(b3Body_GetWorldCenter(body)),
                                          box.lowerBound.z * world->m2u,
                                          box.upperBound.z * world->m2u);
            if (part <= 0.f)
            {
                continue;
            }
            const float lift = b3Body_GetMass(body) * world->gravity * l.gravity * waterDensity(ent) * part / world->m2u;
            b3Body_ApplyForceToCenter(body, b3Vec3{0.f, 0.f, lift}, false);
            const float  slow = za::exp(-4.f * part * dt);
            const b3Vec3 v = b3Body_GetLinearVelocity(body), w = b3Body_GetAngularVelocity(body);
            b3Body_SetLinearVelocity(body, b3Vec3{v.x * slow, v.y * slow, v.z * slow});
            b3Body_SetAngularVelocity(body, b3Vec3{w.x * slow, w.y * slow, w.z * slow});
        }
    }
}

// After the step and the props' (writeProp): each piece's pose kept and published while it moves; at rest, nothing.
int limbNamedPart(const glm::vec3& from, const char* name, glm::vec3& out)
{
    int   best  = 0;
    float bestD = 1e30f;
    for (const Limb& l : world->limbs)
    {
        const LimbPose root = entityPose(EDICT_NUM(l.num));
        for (int b = 0; b < l.rig->numBones; b++)
        {
            const LimbPose& p = l.local[static_cast<za::SizeT>(b)];
            const glm::vec3 at = root.rot * (p.rot * (ragdoll::limbMiddle(*l.rig, 1u << b) * l.scale) + p.pos) + root.pos;
            const float d = glm::distance(at, from);
            if (d < bestD && !ZA_STRNCMP(l.rig->bones[b].name, name, ZA_STRLEN(name)))
            {
                best  = l.num;
                bestD = d;
                out   = at;
            }
        }
    }
    return best;
}

void writeLimbs(double messageTime)
{
    for (Limb& l : world->limbs)
    {
        edict_t* ent = EDICT_NUM(l.num);
        if (ent->free || (!l.made && !l.stiff) || (l.made && (B3_IS_NULL(l.base) || !b3Body_IsValid(l.base))))
        {
            continue;
        }
        bool awake = false;
        if (l.made)
        {
            awake = b3Body_IsAwake(l.base);
            for (int b = 0; b < l.rig->numBones; b++)
            {
                awake = awake || (b != l.root && b3Body_IsAwake(l.body[static_cast<za::SizeT>(b)]));
            }
        }
        l.asleep = !awake;
        if (!l.updates.publish(awake))
        {
            continue;
        }
        const LimbPose                     root = l.made ? bodyPose(l.base) : entityPose(ent);
        za::Array<glm::quat, maxLimbParts> rot{};
        za::Array<glm::vec3, maxLimbParts> pos{};
        for (int b = 0; b < l.rig->numBones; b++)
        {
            const auto i = static_cast<za::SizeT>(b);
            if (l.made && b != l.root)
            {
                l.local[i] = from(root, bodyPose(l.body[i]));
            }
            const LimbPose at = inPose(root, l.local[i]);
            rot[i]            = at.rot;
            pos[i]            = at.pos;
        }
        writeBends(l, ent);
        ragdoll::server::publish(l.num, l.rig, l.rig->numBones, rot.data(), pos.data(), l.scale, messageTime, 0, 0u, false, l.loose);
    }
}
} // namespace box3d::detail

namespace qvr::box3d
{
using namespace ::box3d::detail;

// The QC has made `ent` (its model, place and scale set) of what the cut at `bone` took off `from`: it is bent as that
// limb was on the body.
void limbMade(edict_t* ent, edict_t* from, int bone)
{
    const ragdoll::Rig* rig = world ? rigOf(ent) : nullptr;
    if (!rig)
    {
        return;
    }
    Limb& l = ensureLimb(ent, *rig);
    if (NUM_FOR_EDICT(from) <= svs.maxclients)
    {
        // (a test's, not off his own body: straight. With his bones' turns its elbow began at 176 degrees)
        const char* const own = PR_GetString(from->v.model);
        const za::SizeT   n   = ZA_STRLEN(own);
        const char* const its = PR_GetString(ent->v.model);
        if (n == 0 || ZA_STRNCMP(its, own, n) != 0 || its[n] != '#')
        {
            return;
        }
    }
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    for (int b = 0; b < rig->numBones; b++)
    {
        glm::quat q;
        if (!limbPartTurn(from, bone, rig->bones[b].source, q))
        {
            return;
        }
        turn                                   = b == 0 ? q : turn;
        l.local[static_cast<za::SizeT>(b)].rot = glm::normalize(glm::inverse(turn) * q);
    }
    settleOnJoints(l);
    writeBends(l, ent);
}

// A hand takes hold of piece `ent` at `hand` (before the QC notes where it holds it): the part nearest the hand is its
// root from now on, so that is what the hand holds and the rest hangs from it.
void limbGrip(edict_t* ent, const glm::vec3& hand)
{
    Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l || l->rig != rigOf(ent))
    {
        return;
    }
    limbRoot(ent, limbPartAt(ent, hand));
}

void limbGripStraight(edict_t* ent)
{
    Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l || l->rig != rigOf(ent))
    {
        return;
    }
    // The thinnest part a hand is no longer than; of parts as thin, the one furthest out.
    const float shortest = 0.08f * units::metresToUnits();
    int         part     = l->root;
    float       thinnest = 1e30f;
    for (int b = 0; b < l->rig->numBones; b++)
    {
        glm::vec3 lo{1e30f}, hi{-1e30f};
        for (const glm::vec3& v : l->rig->bones[b].points)
        {
            lo = glm::min(lo, v * l->scale);
            hi = glm::max(hi, v * l->scale);
        }
        const glm::vec3 size  = hi - lo;
        const float     most  = glm::max(size.x, glm::max(size.y, size.z));
        const float     least = glm::min(size.x, glm::min(size.y, size.z));
        const float     thick = size.x + size.y + size.z - most - least; // (the middle one)
        if (most >= shortest && thick <= thinnest)
        {
            thinnest = thick;
            part     = b;
        }
    }
    limbRoot(ent, part);
    for (LimbPose& p : l->local)
    {
        p = LimbPose{}; // (at rest every part is in the model's own space)
    }
    l->updates.edited();
    destroyParts(*l);
    if (l->stiff)
    {
        destroyBody(slotOf(l->num));
    }
    writeBends(*l, ent);
}

void limbRoot(edict_t* ent, int part)
{
    Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l || l->rig != rigOf(ent))
    {
        return;
    }
    const LimbPose root = entityPose(ent);
    if (part < 0 || part >= l->rig->numBones || part == l->root)
    {
        return;
    }
    const LimbPose next = l->local[static_cast<za::SizeT>(part)], at = inPose(root, next);
    for (int b = 0; b < l->rig->numBones; b++)
    {
        l->local[static_cast<za::SizeT>(b)] = from(next, l->local[static_cast<za::SizeT>(b)]);
    }
    destroyParts(*l);
    l->root = part;
    l->updates.edited();
    if (l->stiff)
    {
        destroyBody(slotOf(l->num));
    }
    ent->v.frame = static_cast<float>(part);
    held::anglesFromAxes(glm::mat3_cast(at.rot), ent->v.angles, false);
    for (int k = 0; k < 3; k++)
    {
        ent->v.origin[k] = at.pos[k];
    }
    writeBends(*l, ent);
    SV_LinkEdict(ent, false);
    if (vr_debug_box3d.value || developer.value)
    {
        Con_Printf("limb: %d held by its %s\n", l->num, l->rig->bones[part].name);
    }
}

int limbPartAt(edict_t* ent, const glm::vec3& at)
{
    const Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l)
    {
        return -1;
    }
    const LimbPose root = entityPose(ent);
    int            part = -1;
    float          best = 1e30f;
    for (int b = 0; b < l->rig->numBones; b++)
    {
        const LimbPose p = inPose(root, l->local[static_cast<za::SizeT>(b)]);
        for (const glm::vec3& v : l->rig->bones[b].points)
        {
            const float d = glm::distance(p.rot * (v * l->scale) + p.pos, at);
            if (d < best)
            {
                best = d;
                part = b;
            }
        }
    }
    return part;
}

// The second hand holding `ent` has part `part` at `local` (that part's space, units) and is at `to` now.
void limbPull(edict_t* ent, int part, const glm::vec3& local, const glm::vec3& to)
{
    if (Limb* l = limbOf(NUM_FOR_EDICT(ent)); l && part >= 0 && part < l->rig->numBones)
    {
        l->pullPart = part;
        l->pullAt   = local;
        l->pullTo   = to;
        l->pulledAt = world->limbsNow;
    }
}

bool limbFlesh(edict_t* ent, glm::vec3& at)
{
    const Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l)
    {
        return false;
    }
    const LimbPose root = entityPose(ent);
    at                  = root.rot * (ragdoll::limbMiddle(*l->rig, 1u << l->root) * l->scale) + root.pos;
    return true;
}

glm::vec3 limbMid(edict_t* ent)
{
    const Limb* l = limbOf(NUM_FOR_EDICT(ent));
    return l ? ragdoll::limbMiddle(*l->rig, 1u << l->root) * l->scale : (vec(ent->v.mins) + vec(ent->v.maxs)) * 0.5f;
}

bool limbPartPose(edict_t* ent, int part, glm::quat& rot, glm::vec3& pos, float* scale)
{
    const Limb* l = limbOf(NUM_FOR_EDICT(ent));
    if (!l || part < 0 || part >= l->rig->numBones)
    {
        return false;
    }
    const LimbPose p = l->local[static_cast<za::SizeT>(part)];
    rot              = p.rot;
    pos              = p.pos;
    if (scale)
    {
        *scale = l->scale;
    }
    return true;
}

za::U32 limbSerial(int num)
{
    const Limb* l = limbOf(num);
    return l ? l->updates.serial * 64u + static_cast<za::U32>(l->root) + 1u : 0u;
}

// The cut end `end` (the limb model's space) as it is now in the entity's own (another part its root, its joints bent).
glm::vec3 limbEnd(edict_t* ent, const glm::vec3& end)
{
    const Limb* l = limbOf(NUM_FOR_EDICT(ent));
    return l ? l->local[0].rot * end + l->local[0].pos / l->scale : end;
}

// Each jointed piece: its parts, awake, its joints' widest gap and each joint's bend from straight (degrees).
// Every gib lying loose thrown up at `speed` units/s, each its own way and turning (the cost scenes' pieces in the air).
void flingGibs(float speed)
{
    int flung = 0;
    qvr::progs::forEachEdict(svs.maxclients + 1,
                             [&](edict_t* ent)
    {
        Slot& s = world->slots[NUM_FOR_EDICT(ent)];
        if (s.kind != Kind::Prop || B3_IS_NULL(s.body) || !ZA_STRSTR(PR_GetString(ent->v.model), "#limb"))
        {
            return;
        }
        const float a = static_cast<float>(flung++) * 2.4f;
        store(glm::vec3{glm::cos(a) * 0.4f, glm::sin(a) * 0.4f, 1.f} * speed, ent->v.velocity);
        s.spin = glm::vec3{glm::sin(a), glm::cos(a), 0.5f} * 8.f;
        b3Body_SetAngularVelocity(s.body, b3Vec3{s.spin.x, s.spin.y, s.spin.z});
    });
    Con_Printf("vr_limb_list: %d flung up at %.0f units/s\n", flung, speed);
}

// vr_limb_list [fling <units/s> | quiet]
void limbList_f()
{
    if (!world)
    {
        return;
    }
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(1), "fling"))
    {
        const progs::ServerVm vm;
        flingGibs(static_cast<float>(Q_atof(Cmd_Argv(2))));
        return;
    }
    const progs::ServerVm vm;
    const bool            quiet = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "quiet"); // (the last line alone)
    int                   awake = 0, stiff = 0;
    for (const Limb& l : world->limbs)
    {
        awake += l.asleep ? 0 : 1;
        stiff += l.stiff ? 1 : 0;
        if (quiet)
        {
            continue;
        }
        Con_Printf("limb %d %s: %d parts, root %s, %s%s, gap %.2f;",
                   l.num,
                   l.rig->model->name,
                   l.rig->numBones,
                   l.rig->bones[l.root].name,
                   l.stiff   ? "stiff"
                   : l.loose ? "loose"
                             : "held",
                   l.asleep ? ", asleep" : "",
                   l.made && B3_IS_NON_NULL(l.base) ? widestGap(l) : 0.f);
        for (int b = 1; b < l.rig->numBones; b++)
        {
            const ragdoll::Bone& bone  = l.rig->bones[b];
            const glm::quat      q     = glm::inverse(l.local[static_cast<za::SizeT>(bone.parent)].rot) *
                                         l.local[static_cast<za::SizeT>(b)].rot;
            const float          angle = 2.f * za::acos(za::clamp(glm::abs(q.w), 0.f, 1.f));
            Con_Printf(" %s %.0f deg (%s %.0f..%.0f)",
                       bone.name,
                       glm::degrees(angle),
                       bone.joint == ragdoll::Joint::Hinge ? "hinge" : "ball",
                       glm::degrees(bone.joint == ragdoll::Joint::Hinge ? bone.lower : 0.f),
                       glm::degrees(bone.joint == ragdoll::Joint::Hinge ? bone.upper : za::max(bone.cone, bone.coneY)));
        }
        const LimbPose here = entityPose(EDICT_NUM(l.num));
        for (int b = 0; b < l.rig->numBones; b++)
        {
            const glm::vec3 at = inPose(here,
                                        inPose(l.local[static_cast<za::SizeT>(b)],
                                               {glm::quat{1.f, 0.f, 0.f, 0.f}, ragdoll::limbMiddle(*l.rig, 1u << b) * l.scale}))
                                     .pos;
            Con_Printf(" [%d at %.1f %.1f %.1f]", b, at.x, at.y, at.z);
        }
        if (B3_IS_NON_NULL(l.pull) && b3Body_IsValid(l.pull) && l.pullPart >= 0)
        {
            const LimbPose at = bodyPose(l.body[static_cast<za::SizeT>(l.pullPart)]);
            Con_Printf(" the other hand on its %s, %.1f units off its grip",
                       l.rig->bones[l.pullPart].name,
                       glm::distance(at.rot * l.pullAt + at.pos, l.pullTo));
        }
        Con_Printf("\n");
    }
    Con_Printf("vr_limb_list: %d jointed pieces, %d awake, %d stiff; Box3D %d bodies, %d awake\n",
               static_cast<int>(world->limbs.size()),
               awake,
               stiff,
               b3World_GetCounters(world->id).bodyCount,
               b3World_GetAwakeBodyCount(world->id));
}
} // namespace qvr::box3d
