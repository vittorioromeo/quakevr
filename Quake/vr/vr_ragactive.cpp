// vr_ragactive.cpp -- active ragdolls (vr_ragactive.hpp; archive/ROUND22.md, "Active ragdolls: core and deaths").

#include "vr_ragactive.hpp"
#include <stdint.h>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "sys.h"
#include "common.h"
#include "console.h"
#include "gl_model.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Acos.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive_internal.hpp"

#include "cvars/vr_cvars_agrunt.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "tunables/vr_tunables_knockdown.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "tunables/vr_tunables_raggoals.hpp"
#include "vr_lines.hpp"
#include "vr_ragpose.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


#include "vr_ledges.hpp"

namespace qvr::ragactive
{

namespace
{

// The drive's cost (vr_ragdoll_active_list, the tests): seconds and frames since the last look.
struct Cost
{
    double seconds{0.0};
    int    frames{0};
    int    driven{0};
    double lastFrame{-1.0};
};
Cost cost;

constexpr float maxHertz   = 20.f;  // Hz: a joint's spring never stiffer (Box3D doesn't clamp joint springs)
constexpr float stepTime   = 0.32f; // s: a stumble's step
constexpr float strokeTime = 1.1f;  // s: a crawl's stroke (one arm reaching, then pulling)
constexpr float reachShare = 0.45f; // of a stroke: reaching (then pulling)
constexpr float crawlSpeed = 0.7f;  // m/s: a crawl's pull at most
constexpr float rollTime   = 1.6f;  // s: rolling onto his front to crawl, at most
constexpr float rollRate   = 4.f;   // rad/s: its turn
constexpr float rollFrom   = glm::radians(80.f); // its front this far round from its get-up's: it rolls over first
constexpr float rollSteep  = 1.7f;               // RollOver::TrunkLine: as steep as it lies, up to this (60 degrees)

[[nodiscard]] bool named(const char* name, const char* part)
{
    return ZA_STRSTR(name, part) != nullptr;
}

} // namespace

#ifndef QVR_NO_TESTS
void traceRiseBone(int                  num,
                   double               t,
                   const char*          phase,
                   const ragdoll::Bone& bone,
                   float                scale,
                   const glm::quat&     rot,
                   const glm::vec3&     origin)
{
    const glm::vec3 a = origin + rot * (bone.pivot * scale);
    const glm::vec3 b = origin + rot * (bone.end * scale);
    Con_Printf("risebone: %d %.5f %s %s %.3f %.3f %.3f %.3f %.3f %.3f %.5f %.5f %.5f %.5f\n",
               num,
               t,
               phase,
               bone.name,
               a.x,
               a.y,
               a.z,
               b.x,
               b.y,
               b.z,
               rot.w,
               rot.x,
               rot.y,
               rot.z);
}
#endif

namespace detail
{

// Its side by its name's end: 0 left (_l), 1 right (_r), -1 neither.
[[nodiscard]] int sideOf(const char* name)
{
    const za::SizeT n = ZA_STRLEN(name);
    if (n >= 2 && name[n - 2] == '_')
    {
        return name[n - 1] == 'l' ? 0 : name[n - 1] == 'r' ? 1 : -1;
    }
    return -1;
}

[[nodiscard]] za::U32 hash(za::U32 a, za::U32 b)
{
    za::U32 h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return h;
}

// A roll in [0, 1) from `seed` and what it is for.
[[nodiscard]] float roll(za::U32 seed, za::U32 what)
{
    return static_cast<float>(hash(seed, what) >> 8) / static_cast<float>(1u << 24);
}

[[nodiscard]] bool cut(const Parts& p, int b)
{
    return (p.cut & (1u << b)) != 0u;
}

// A drive's force `f` (N, world) on part `b` this frame: applied, and kept in `p.force` for the step's later pieces.
void pushPart(const Parts& p, int b, const glm::vec3& f)
{
    b3Body_ApplyForceToCenter(p.body[b], b3v(f), true);
    if (p.force)
    {
        p.force[b] += f;
    }
}

void torquePart(const Parts& p, int b, const glm::vec3& t)
{
    b3Body_ApplyTorque(p.body[b], b3v(t), true);
    if (p.torque)
        p.torque[b] += t;
}

// Its chest's part (its pelvis's if none, or cut off): every stage's one helper.
[[nodiscard]] int chestOf(const Parts& p)
{
    for (int b = 0; b < p.count; b++)
    {
        if (p.rig->bones[b].role == modelmeta::BoneRole::Chest && !cut(p, b))
        {
            return b;
        }
    }
    return 0;
}

// Whether bone `b` is `top` or on it.
[[nodiscard]] bool onBone(const ragdoll::Rig& rig, int b, int top)
{
    for (int x = b; x >= 0; x = rig.bones[x].parent)
    {
        if (x == top)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool drivable(const State& s, const Parts& p, int b)
{
    const ragdoll::Bone& bone = p.rig->bones[b];
    const b3JointId      j    = s.joint[static_cast<za::SizeT>(b)];
    return bone.parent >= 0 && (bone.joint == ragdoll::Joint::Ball || bone.joint == ragdoll::Joint::Hinge) &&
           !cut(p, b) && !cut(p, bone.parent) && (p.loose & (1u << b)) == 0u && B3_IS_NON_NULL(j) && b3Joint_IsValid(j);
}

[[nodiscard]] glm::quat bodyRot(const Parts& p, int b)
{
    return fromB3(b3Body_GetRotation(p.body[b]));
}

// Bone `b`'s rest-space point `rest` (units) in the world now (metres).
[[nodiscard]] glm::vec3 worldPoint(const Parts& p, int b, const glm::vec3& rest)
{
    return glmv(b3Body_GetWorldPoint(p.body[b], b3v(rest * p.k)));
}

} // namespace detail

namespace
{

// The clip's pose now: each bone's transform (rest -> pose, model space), and each joint's turn in its parent's rest
// space at the two frames it is between (the frame-to-frame turn: the speed fed forward), per second.
struct ClipPose
{
    bool                                    valid{false};
    za::Array<glm::quat, ragdoll::maxBones> rot{};
    za::Array<glm::vec3, ragdoll::maxBones> pos{};
    za::Array<glm::vec3, ragdoll::maxBones> spin{}; // rad/s, the parent's rest space
    float                                   framePos{0.f};
};

// The clip's frame position now (held at `start` until t0; backwards if first > last).
[[nodiscard]] float clipPosition(const Clip& c, double now)
{
    const int   lo = za::min(c.first, c.last), hi = za::max(c.first, c.last);
    const float run = static_cast<float>(za::max(now - c.t0, 0.0)) * c.fps;
    const float f   = c.first > c.last ? c.start - run : c.start + run;
    return za::clamp(f, static_cast<float>(lo), static_cast<float>(hi));
}

void clipPose(const State& s, const Parts& p, double now, ClipPose& out)
{
    const Clip&         c   = s.clip;
    const ragdoll::Rig& rig = *p.rig;
    if (c.first < 0 || c.last < 0 || !s.model)
    {
        out.valid = false;
        return;
    }
    const int   lo = za::min(c.first, c.last), hi = za::max(c.first, c.last);
    const float f      = clipPosition(c, now);
    const int   fa     = static_cast<int>(f);
    const float frac   = f - static_cast<float>(fa);
    const int   fb     = fa < hi ? fa + 1 : hi;
    const float way    = c.first > c.last ? -1.f : 1.f; // (backwards: the turn from fb to fa)
    const bool  moving = now >= c.t0 && c.fps > 0.f && f > static_cast<float>(lo) && f < static_cast<float>(hi);
    const int   pa = ragdoll::poseOfFrame(s.model, fa), pb = ragdoll::poseOfFrame(s.model, fb);
    za::Array<glm::quat, ragdoll::maxBones> ra{}, rb{};
    for (int b = 0; b < p.count; b++)
    {
        const auto i = static_cast<za::SizeT>(b);
        ragpose::bonePoseLerp(rig, pa, pb, frac, b, out.rot[i], out.pos[i], ra[i], rb[i]);
    }
    for (int b = 0; b < p.count; b++)
    {
        const int  parent = rig.bones[b].parent;
        const auto i      = static_cast<za::SizeT>(b);
        if (parent < 0 || pa == pb || !moving)
        {
            out.spin[i] = glm::vec3{0.f};
            continue;
        }
        const auto      pi   = static_cast<za::SizeT>(parent);
        const glm::quat relA = glm::inverse(ra[pi]) * ra[i], relB = glm::inverse(rb[pi]) * rb[i];
        out.spin[i] = ragpose::rotationVector(relB * glm::inverse(relA)) * (c.fps * way);
    }
    out.framePos = f;
    out.valid    = true;
}

// The parts a hand holds, each with its whole limb (up to the torso; the pelvis: all of them).
[[nodiscard]] za::U32 heldLimbs(const ragdoll::Rig& rig, int count, za::U32 held)
{
    za::U32 out = 0;
    for (int b = 0; b < count; b++)
    {
        if ((held & (1u << b)) == 0u)
        {
            continue;
        }
        int top = b;
        while (top > 0 && rig.bones[top].parent > 0 && rig.bones[rig.bones[top].parent].role != modelmeta::BoneRole::Chest)
        {
            top = rig.bones[top].parent;
        }
        for (int c = 0; c < count; c++)
        {
            out |= onBone(rig, c, top) ? (1u << c) : 0u;
        }
    }
    return out;
}

void setLimp(const State& s, const Parts& p, int b)
{
    const b3JointId j = s.joint[static_cast<za::SizeT>(b)];
    if (p.rig->bones[b].joint == ragdoll::Joint::Ball)
    {
        b3SphericalJoint_EnableSpring(j, s.limpHertz > 0.f);
        b3SphericalJoint_SetSpringHertz(j, s.limpHertz);
        b3SphericalJoint_SetSpringDampingRatio(j, 1.f);
        b3SphericalJoint_SetTargetRotation(j, b3Quat_identity);
        b3SphericalJoint_EnableMotor(j, s.friction > 0.f);
        b3SphericalJoint_SetMotorVelocity(j, b3Vec3_zero);
        b3SphericalJoint_SetMaxMotorTorque(j, s.friction);
    }
    else
    {
        b3RevoluteJoint_EnableSpring(j, s.limpHertz > 0.f);
        b3RevoluteJoint_SetSpringHertz(j, s.limpHertz);
        b3RevoluteJoint_SetSpringDampingRatio(j, 1.f);
        b3RevoluteJoint_SetTargetAngle(j, 0.f);
        b3RevoluteJoint_EnableMotor(j, s.friction > 0.f);
        b3RevoluteJoint_SetMotorSpeed(j, 0.f);
        b3RevoluteJoint_SetMaxMotorTorque(j, s.friction);
    }
}

} // namespace

namespace detail
{

void dropPin(Pin& pin)
{
    if (B3_IS_NON_NULL(pin.anchor) && b3Body_IsValid(pin.anchor))
    {
        b3DestroyBody(pin.anchor); // (its joint goes with it)
    }
    pin.anchor = b3_nullBodyId;
    pin.joint  = b3_nullJointId;
    pin.force  = 0.f;
}

// A limb's reach (two-bone IK) as its bones' targets: each their child's turn in its parent's rest space, from the
// parts as they are now (the upper bone turned the least way from where it is).
void reachTargets(const State& s, const Parts& p, int limb, za::Array<glm::quat, ragdoll::maxBones>& target)
{
    const Reach& r = s.reach[static_cast<za::SizeT>(limb)];
    const int    u = s.chain[static_cast<za::SizeT>(limb)][0], lo = s.chain[static_cast<za::SizeT>(limb)][1];
    if (r.weight <= 0.f || u < 0 || lo < 0 || !drivable(s, p, u) || !drivable(s, p, lo))
    {
        return;
    }
    const ragdoll::Bone& U  = p.rig->bones[u];
    const ragdoll::Bone& L  = p.rig->bones[lo];
    const glm::quat      qp = bodyRot(p, U.parent), qu = bodyRot(p, u);
    const glm::vec3      hip  = worldPoint(p, u, U.pivot);
    const glm::vec3      want = r.goal - hip;
    // (A staggering one's planted leg: its knee's bend for where its hip should be (Stagger::hipAt), not where it has
    // sagged to: the leg straightens against the sag and bears it, aimed at its foot from where the hip is.)
    const bool      fromHipAt = s.mode == Mode::Stagger && s.stagger.on && limb >= 2 &&
                                s.stagger.hipSet[static_cast<za::SizeT>(limb - 2)];
    const float     reach = glm::length(fromHipAt ? r.goal - s.stagger.hipAt[static_cast<za::SizeT>(limb - 2)] : want) /
                            za::max(p.k, 1e-6f);
    glm::quat       relL  = target[static_cast<za::SizeT>(lo)];
    const glm::vec3 tip   = r.endSet ? r.end : L.end;
    glm::vec3       v;
    if (L.joint == ragdoll::Joint::Hinge)
    {
        const glm::vec3 axis = glm::normalize(L.hinge);
        const float lo2 = s.lower[static_cast<za::SizeT>(lo)] * 0.98f, hi2 = s.upper[static_cast<za::SizeT>(lo)] * 0.98f;
        const float bend = ragpose::bendFor(U.pivot, L.pivot, tip, axis, za::min(lo2, hi2), za::max(lo2, hi2), reach, v);
        relL = glm::angleAxis(bend, axis);
    }
    else
    {
        v = (L.pivot - U.pivot) + relL * (tip - L.pivot);
    }
    const glm::quat qu2                = ragpose::between(qu * v, want) * qu;
    const glm::quat relU               = glm::normalize(glm::inverse(qp) * qu2);
    const float     w                  = za::clamp(r.weight, 0.f, 1.f);
    target[static_cast<za::SizeT>(u)]  = glm::slerp(target[static_cast<za::SizeT>(u)],
                                                    ragpose::nearTo(relU, target[static_cast<za::SizeT>(u)]),
                                                    w);
    target[static_cast<za::SizeT>(lo)] = glm::slerp(target[static_cast<za::SizeT>(lo)],
                                                    ragpose::nearTo(relL, target[static_cast<za::SizeT>(lo)]),
                                                    w);
}


// The end of a limb's lower bone (a hand, a foot) in the world now (metres).
[[nodiscard]] glm::vec3 limbEnd(const State& s, const Parts& p, int limb)
{
    const int lo = s.chain[static_cast<za::SizeT>(limb)][1];
    return lo >= 0 ? worldPoint(p, lo, p.rig->bones[lo].end) : glm::vec3{0.f};
}

[[nodiscard]] float limbLength(const State& s, const Parts& p, int limb)
{
    const int u = s.chain[static_cast<za::SizeT>(limb)][0], lo = s.chain[static_cast<za::SizeT>(limb)][1];
    if (u < 0 || lo < 0)
    {
        return 0.f;
    }
    const ragdoll::Bone& U = p.rig->bones[u];
    const ragdoll::Bone& L = p.rig->bones[lo];
    return (glm::length(L.pivot - U.pivot) + glm::length(L.end - L.pivot)) * p.k;
}

[[nodiscard]] bool limbWhole(const State& s, const Parts& p, int limb)
{
    const int u = s.chain[static_cast<za::SizeT>(limb)][0], lo = s.chain[static_cast<za::SizeT>(limb)][1];
    return u >= 0 && lo >= 0 && drivable(s, p, u) && drivable(s, p, lo);
}

[[nodiscard]] float floorAt(const Context& c, const glm::vec3& at, float above, float fallback)
{
    if (!c.floorBelow)
    {
        return fallback;
    }
    const float f = c.floorBelow(at + glm::vec3{0.f, 0.f, above}, above * 3.f);
    return f > -1e29f ? f : fallback;
}

// A step's end `to` (its z: the floor there plus `sole`) from `from`, its foot `clear` metres each way along its way:
// not on a lip's edge. Its heel over a higher floor (just past a lip going down): on, clear of the lip; its toe over a
// lower floor (on a lip's top at its edge): back, clear of it. A foot put down across the edge rested on its corner,
// its end over the floor below: a hanging foot (staggerbal, the step's gap), or one that slid off.
[[nodiscard]] glm::vec3 offTheLip(const Context& c, const glm::vec3& from, glm::vec3 to, float clear, float sole)
{
    const glm::vec3 way = glm::vec3{to.x - from.x, to.y - from.y, 0.f};
    const float     wl  = glm::length(way);
    if (!c.floorBelow || wl < 1e-3f || clear <= 0.f)
    {
        return to;
    }
    const glm::vec3 d     = way / wl;
    const float     above = za::max(from.z, to.z) - sole + 2.f * clear;
    const auto  floor = [&](const glm::vec3& at) { return c.floorBelow(glm::vec3{at.x, at.y, above}, 6.f * clear); };
    const float here = floor(to), heel = floor(to - d * clear), toe = floor(to + d * clear);
    const float step = 0.25f * clear; // (a lip: the floors this far apart)
    if (here < -1e29f)
    {
        return to;
    }
    glm::vec3 at = to;
    if (heel > here + step)
    {
        at += d * clear;
    }
    else if (toe > -1e29f && toe < here - step)
    {
        at -= d * za::min(clear, 0.9f * wl);
    }
    else
    {
        return to; // (no lip: as it was, exactly)
    }
    const float f = floor(at);
    return f > -1e29f ? glm::vec3{at.x, at.y, f + sole} : to;
}

} // namespace detail

namespace
{

// A frame of rolling over: the whole body turned as one at rollRate (`sign`) about `axis` (along its spine)
// through the edge it rolls over (on the floor, on the side going down: the floor holds that side up and takes the
// turn), eased: its parts' spin about it and their motion round it. `trunkEdge`: that edge its trunk's, not its limbs'
// (ogreup: an ogre's arm flung out with its weapon put the edge 30 units off, and the turn about it threw the body up).
void rollOver(const Parts&     p,
              const Context&   c,
              const glm::vec3& axis,
              float            sign,
              const glm::vec3& pelvis,
              float            floor,
              bool             trunkEdge = false)
{
    constexpr float rate = rollRate;
    const glm::vec3 up{0.f, 0.f, 1.f};
    b3Body_SetAwake(p.body[0], true);
    glm::vec3 side = glm::cross(up, axis);
    if (glm::dot(glm::cross(axis, side) * sign, up) > 0.f)
    {
        side = -side;
    }
    float width = 0.1f;
    for (int b = 0; b < p.count; b++)
    {
        const Channel ch = channelOf(p.rig->bones[b]);
        if (!cut(p, b) && p.rig->bones[b].joint != ragdoll::Joint::Loose &&
            (!trunkEdge || (ch != Channel::Arms && ch != Channel::Legs)))
        {
            width = za::max(width, glm::dot(glmv(b3Body_GetWorldCenter(p.body[b])) - pelvis, side));
        }
    }
    glm::vec3 pivot = pelvis + side * width;
    pivot.z         = floor;
    const float g   = 1.f - za::exp(-c.dt / 0.05f);
    // (Not a limb a hand holds: its own spin set towards the roll's every frame, against the hold's spring on a light
    // part, fed back on itself; a downed grunt rolling over, its sword arm held in a tug, flung its forearm to 8000 u/s
    // and the hold tore off. The held limb follows the rolling body through its joints.)
    const za::U32 held = heldLimbs(*p.rig, p.count, c.held);
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b) || p.rig->bones[b].joint == ragdoll::Joint::Loose || (held & (1u << b)) != 0u)
        {
            continue;
        }
        const glm::vec3 w   = glmv(b3Body_GetAngularVelocity(p.body[b]));
        const float     add = (sign * rate - glm::dot(w, axis)) * g;
        glm::vec3       arm = glmv(b3Body_GetWorldCenter(p.body[b])) - pivot;
        arm -= axis * glm::dot(arm, axis);
        b3Body_SetAngularVelocity(p.body[b], b3v(w + axis * add));
        b3Body_SetLinearVelocity(p.body[b], b3v(glmv(b3Body_GetLinearVelocity(p.body[b])) + glm::cross(axis * add, arm)));
    }
}

// ragfire2 (night): lying, firing at you on its off-hand side (its gun arm would cross its chest, or lies under it),
// it rolls onto its side to face you, its gun arm on top (his "they struggle too much to aim at the player"). Its
// chest's front turned about its spine (level) towards you, never the way that takes its gun shoulder down while that
// shoulder is not well up (on its back with you on its gun side the arm reaches out sideways: no roll), at a speed
// proportional to what is left (vr_raggoals_roll_gain), at most vr_raggoals_roll rad/s, eased with the aim; within
// 12 degrees, or you along its spine (at its feet or head), it holds still. Not held by its pelvis or chest, still
// lying near the floor. When held, a separate capped twist leaves the grabbed parts alone.
constexpr float rollRadius = 0.12f; // m: the body's reach round its spine (its turn's inertia: its weight at this)
constexpr float rollEase   = 0.12f; // s: the roll drive's spin brought to the speed wanted over this
constexpr float rollReach  = 0.25f; // m: the roll drive's torque at most its weight on this arm
constexpr float rollFree   = 0.5f;  // m: ... rolling off its own gun arm and gun (gunclear)

// ragfire4: lying with you over its head (its head's end of its spine within pivotFrom of the way to you, level), its
// gun arm cannot come round: its shoulder's cone stops it out to its side, and no roll turns its front up past its
// head (test 248: Quoth's defender and eliminator, behind its head, the arm 100 deg off you at its cone's edge, its
// motor at its cap). It swivels on the floor (its legs pushing) to put you out to its side, pivotTo off its spine, the
// short way: each part pushed round its weight's middle at the swivel's speed (vr_raggoals_pivot rad/s at most,
// vr_raggoals_roll_gain x the angle left), against the motion it has (eased: no overshoot), at most its weight times
// pivotGrip (the floor's hold to overcome). The roll (aimRoll) then faces it to you.
constexpr float pivotFrom = glm::radians(70.f); // its spine's head end within this of you: it swivels
constexpr float pivotTo   = glm::radians(95.f); // ... towards this
constexpr float pivotEase = 0.05f;              // s
constexpr float pivotGrip = 1.5f;               // x its weight: a part's push at most
void            swivel(const Parts& p, const Context& c, float rate);
void aimPivot(const Aim& a, const Parts& p, const Context& c, const glm::vec3& axis, const glm::vec3& mid, bool feet)
{
    const float most = za::clamp(vr_raggoals_pivot.value, 0.f, 6.f);
    glm::vec3   to   = a.target - mid;
    to.z             = 0.f;
    if (most <= 0.f || glm::length(to) < 0.3f)
    {
        return;
    }
    const glm::vec3 d     = glm::normalize(to);
    const float     off   = za::acos(za::clamp(glm::dot(axis, d), -1.f, 1.f));
    const float     limit = feet ? glm::radians(35.f) : pivotFrom;
    if (off >= limit)
    {
        return;
    }
    // (the short way: the head's end turned away from you; you straight along it: towards its gun side)
    const float cross = glm::cross(axis, d).z;
    float       sign  = cross > 0.f ? -1.f : 1.f;
    if (za::abs(cross) < 0.05f && a.arm >= 0 && a.arm <= 1)
    {
        sign = a.arm == 1 ? 1.f : -1.f;
    }
    const float rate = za::min(za::max(vr_raggoals_roll_gain.value, 0.f) * ((feet ? limit : pivotTo) - off), most) *
                       sign * a.weight;
    if (vr_debug_ragdoll.value >= 2.f)
    {
        Con_Printf("ragpivot: %d you %.0f deg off its spine, swivel %.2f rad/s\n", c.num, glm::degrees(off), rate);
    }
    swivel(p, c, rate);
}

// Its whole body turned on the floor about its weight's middle at `rate` (rad/s, about up), each part pushed as above.
void swivel(const Parts& p, const Context& c, float rate)
{
    if (za::abs(rate) < 0.01f)
    {
        return;
    }
    const float sign = rate > 0.f ? 1.f : -1.f;
    float       mass = 0.f;
    glm::vec3   com{0.f};
    for (int b = 0; b < p.count; b++)
    {
        if (!cut(p, b) && p.rig->bones[b].joint != ragdoll::Joint::Loose)
        {
            const float m = b3Body_GetMass(p.body[b]);
            com += glmv(b3Body_GetWorldCenter(p.body[b])) * m;
            mass += m;
        }
    }
    if (mass <= 0.f)
    {
        return;
    }
    com /= mass;
    const glm::vec3 up{0.f, 0.f, 1.f};
    b3Body_SetAwake(p.body[0], true);
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b) || p.rig->bones[b].joint == ragdoll::Joint::Loose)
        {
            continue;
        }
        glm::vec3 r = glmv(b3Body_GetWorldCenter(p.body[b])) - com;
        r.z         = 0.f;
        if (glm::length(r) < 0.02f)
        {
            continue;
        }
        const glm::vec3 t    = glm::normalize(glm::cross(up, r)) * sign;
        const float     want = za::abs(rate) * glm::length(r);
        const float     have = glm::dot(glmv(b3Body_GetLinearVelocity(p.body[b])), t);
        const float     m    = b3Body_GetMass(p.body[b]);
        const float f = za::clamp(m * (want - have) / pivotEase, -m * c.gravity * pivotGrip, m * c.gravity * pivotGrip);
        pushPart(p, b, t * f);
    }
}

void aimRoll(State& s, const Parts& p, const Context& c)
{
    const Aim&  a    = s.aim;
    const float most = za::clamp(vr_raggoals_roll.value, 0.f, 6.f);
    const auto  why  = [&](const char* what)
    {
        if (vr_debug_ragdoll.value >= 2.f && a.on)
        {
            Con_Printf("ragroll: %d none: %s (mode %d)\n", c.num, what, static_cast<int>(s.mode));
        }
    };
    // A lifted enemy can still be in the fall that precedes its struggle.
    const bool held = c.held != 0 && (s.struggle.on || s.mode == Mode::Falling);
    if (most <= 0.f || !a.on || a.arm < 0 || a.arm > 1 || !p.rig ||
        (!held && (s.struggle.on || (s.mode != Mode::Limp && s.mode != Mode::Falling))))
    {
        why("not lying limp, or no aim");
        return;
    }
    const int chest = chestOf(p);
    if (!held && (heldLimbs(*p.rig, p.count, c.held) & (1u | (1u << chest))) != 0u)
    {
        why("held");
        return;
    }
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 mid    = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const glm::vec2 level{mid - pelvis};
    // (ragfire3: lying by its spine, level, not by the floor found under its pelvis: an enforcer lying at your left was
    // "0.66 m up" by that probe (test 248's Quoth cases) and never rolled. The torque drive below needs no floor.)
    if (glm::length(mid - pelvis) < 0.05f ||
        (!held && (glm::length(level) < 0.1f || za::abs(mid.z - pelvis.z) > 0.6f * glm::length(mid - pelvis) ||
                   glm::length(glmv(b3Body_GetLinearVelocity(p.body[0]))) > 1.5f)))
    {
        why("upright, off the floor, or tumbling");
        if (vr_debug_ragdoll.value >= 2.f && a.on)
        {
            Con_Printf("ragroll: ... level %.2f m, chest %.2f m over its pelvis, %.2f m/s\n",
                       glm::length(level),
                       mid.z - pelvis.z,
                       glm::length(glmv(b3Body_GetLinearVelocity(p.body[0]))));
        }
        return; // (upright, off the floor, or still tumbling)
    }
    // A suspended body turns about its own spine. The floor pivot and gravity compensation
    // are for rolling on the floor only, never for pulling against a player's grip.
    const glm::vec3 axis = held ? glm::normalize(mid - pelvis) : glm::vec3{glm::normalize(level), 0.f};
    if (!held)
    {
        // Looking straight over its knees traps a long gun between the thighs. Pivot far enough
        // to open a shooting lane beside the legs, just as when looking past its head.
        const glm::vec2 toTarget = glm::vec2{a.target - mid};
        const bool      atFeet   = glm::dot(toTarget, glm::vec2{axis}) < 0.f;
        if (a.clear.turned)
        {
            // (gunclear: to where its gun can point at you past its own body: vr_ragclear.cpp)
            const float off = za::atan2(glm::cross(axis, a.clear.heading).z, glm::dot(axis, a.clear.heading));
            const float top = za::clamp(vr_raggoals_pivot.value, 0.f, 6.f);
            swivel(p, c, za::clamp(za::max(vr_raggoals_roll_gain.value, 0.f) * off, -top, top) * a.weight);
        }
        else
        {
            aimPivot(a, p, c, atFeet ? -axis : axis, mid, atFeet);
        }
    }
    const auto across = [&](const glm::vec3& v) { return v - axis * glm::dot(v, axis); };
    // Up close, face the shot itself: turning toward the eyes can put the muzzle past a nearby
    // chest. Farther away, lead the turn with the gaze so wrist corrections don't rock the body.
    const float     gaze  = 0.75f * smooth01((glm::length(a.target - mid) - 3.25f) / 2.f);
    const glm::vec3 focus = glm::length(a.look) > 0.001f ? glm::mix(a.target, a.look, gaze) : a.target;
    const glm::vec3 to    = across(focus - mid);
    const glm::vec3 front = across(bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f}); // (the rig's x: forward)
    // (gunclear: rolled to where its gun can point at you clear of its own body, whichever way you are.)
    const bool freed = !held && a.clear.turned && glm::length(front) >= 0.2f;
    if (!freed && (glm::length(to) < 0.25f * glm::length(focus - mid) || glm::length(front) < 0.2f))
    {
        why("you along its spine");
        return; // (you along its spine: at its feet or behind its head)
    }
    const int       u    = s.chain[static_cast<za::SizeT>(a.arm)][0];
    const glm::vec3 lat  = across(worldPoint(p, u, p.rig->bones[u].pivot) - mid);
    const glm::vec3 fu   = glm::normalize(front);
    const glm::vec3 tu   = freed ? glm::angleAxis(a.clear.front, axis) * up : glm::normalize(to);
    const float     e    = za::atan2(glm::dot(axis, glm::cross(fu, tu)), glm::dot(fu, tu)); // (signed, about axis)
    const float     lz   = glm::length(lat) > 1e-3f ? glm::normalize(lat).z : 0.f;
    const float     rise = (e > 0.f ? 1.f : -1.f) * glm::dot(glm::cross(axis, lat), up); // (its gun shoulder's lift)
    // (ragfire3: from 4 degrees, not 12: the drive below is damped, and it holds what it has turned against its weight)
    const bool  ok   = za::abs(e) > glm::radians(4.f) && (held || freed || rise >= 0.f || lz > 0.5f);
    const float rate = ok ? za::clamp(za::max(vr_raggoals_roll_gain.value, 0.f) * e, -most, most) * a.weight : 0.f;
    if (vr_debug_ragdoll.value >= 2.f)
    {
        Con_Printf("ragroll: %d off %.0f deg, gun shoulder up %.2f (%s), roll %.2f rad/s\n",
                   c.num,
                   glm::degrees(e),
                   lz,
                   rise >= 0.f ? "rises" : "sinks",
                   rate);
    }
    if (za::abs(rate) < 0.01f)
    {
        return;
    }
    // (ragfire3: a drive, not a push: it set every part's spin and motion to the roll's each frame, against its joints'
    // drives and the floor, and the body shook. Now a torque about its spine on its pelvis and torso, shared by their
    // weight: the way left at the roll's speed against the spin it has (damped: no overshoot), plus its weight's turn
    // about the edge it rolls over (the lift onto its side), at most its weight on a hand's width. Its limbs follow
    // through their joints, the floor takes the turn.)
    if (held)
    {
        for (const int b : {0, chest})
        {
            if ((c.held & (1u << b)) != 0u || cut(p, b))
            {
                continue;
            }
            const float spin    = glm::dot(glmv(b3Body_GetAngularVelocity(p.body[b])), axis);
            const float accel   = za::clamp((rate - spin) / rollEase, -24.f, 24.f);
            const float inertia = b3Body_GetMass(p.body[b]) * rollRadius * rollRadius;
            torquePart(p, b, axis * (inertia * accel * a.weight));
        }
        return;
    }
    glm::vec3 side = glm::cross(up, axis); // (the side going down, as rollOver's)
    if (glm::dot(glm::cross(axis, side) * (rate > 0.f ? 1.f : -1.f), up) > 0.f)
    {
        side = -side;
    }
    float     mass = 0.f, width = 0.1f;
    glm::vec3 com{0.f};
    for (int b = 0; b < p.count; b++)
    {
        if (!cut(p, b) && p.rig->bones[b].joint != ragdoll::Joint::Loose)
        {
            const glm::vec3 at = glmv(b3Body_GetWorldCenter(p.body[b]));
            const float     m  = b3Body_GetMass(p.body[b]);
            com += at * m;
            mass += m;
            width = za::max(width, glm::dot(at - pelvis, side));
        }
    }
    com                   = mass > 0.f ? com / mass : pelvis;
    const float lever     = za::max(0.f, width - glm::dot(com - pelvis, side)); // (its weight's arm about the edge)
    float       torsoMass = 0.f, spin = 0.f;
    for (int b = 0; b < p.count; b++)
    {
        if (!cut(p, b) && (b == 0 || channelOf(p.rig->bones[b]) == Channel::Torso))
        {
            const float m = b3Body_GetMass(p.body[b]);
            torsoMass += m;
            spin += m * glm::dot(glmv(b3Body_GetAngularVelocity(p.body[b])), axis);
        }
    }
    if (torsoMass <= 0.f)
    {
        return;
    }
    spin /= torsoMass;
    const float inertia = mass * rollRadius * rollRadius;
    const float most2   = mass * c.gravity * (freed ? rollFree : rollReach);
    const float tq = za::clamp(inertia * (rate - spin) / rollEase + (rate > 0.f ? 1.f : -1.f) * mass * c.gravity * lever,
                               -most2,
                               most2) *
                     a.weight;
    b3Body_SetAwake(p.body[0], true);
    for (int b = 0; b < p.count; b++)
    {
        if (!cut(p, b) && (b == 0 || channelOf(p.rig->bones[b]) == Channel::Torso))
        {
            torquePart(p, b, axis * (tq * b3Body_GetMass(p.body[b]) / torsoMass));
        }
    }
}

// ---- Deaths ----
// Each frame: where a stumble's step goes, the wounded part's hand, a crawl's strokes (and its pull on the torso); a
// crawl begins once he lies face down, low and nearly still after his death animation.
// A frame of a dying cockroach's flail (on his back, vr_ragdoll_active_crawl_back): his arms paw the air over his
// chest, his legs pedal over his hips, out of step and quicker at first, his chest twisting and his body rocking side
// to side (a capped turn about his spine, its way changing with the strokes), all weakening to nothing by its end (the
// fades: deathFrame), then limp.
void backFlail(State& s, const Parts& p, const Context& c, const glm::vec3& pelvis, int chest)
{
    Death& d = s.death;
    if (c.now >= d.flailUntil)
    {
        d.crawl = false;
        for (Reach& r : s.reach)
        {
            r.weight = 0.f;
        }
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d flailed on his back %.1f s, goes limp\n", c.num, d.flailUntil - d.flailFrom);
        }
        return;
    }
    const float     age  = static_cast<float>(c.now - d.flailFrom);
    const float     span = za::max(static_cast<float>(d.flailUntil - d.flailFrom), 0.1f);
    const float     left = 1.f - smooth01(age / span); // (its vigour: all at first, none at the end)
    const float     seed = static_cast<float>((c.num * 37) % 101) * 0.13f;
    const glm::quat qc = bodyRot(p, chest), qp = bodyRot(p, 0);
    const glm::vec3 front = qc * glm::vec3{1.f, 0.f, 0.f}, side = qc * glm::vec3{0.f, 1.f, 0.f},
                    spine  = qc * glm::vec3{0.f, 0.f, 1.f};
    const glm::vec3 pFront = qp * glm::vec3{1.f, 0.f, 0.f}, pSide = qp * glm::vec3{0.f, 1.f, 0.f},
                    pDown = qp * glm::vec3{0.f, 0.f, -1.f};
    const float     rate  = 6.2831853f * (1.3f + 0.9f * left); // rad/s: its strokes, slowing
    const float     ph    = age * rate;
    for (int limb = 0; limb < limbCount; limb++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(limb)];
        if (!limbWhole(s, p, limb))
        {
            r.weight = 0.f;
            continue;
        }
        const int       u    = s.chain[static_cast<za::SizeT>(limb)][0];
        const glm::vec3 root = worldPoint(p, u, p.rig->bones[u].pivot);
        const float     len  = limbLength(s, p, limb);
        const float     sgn  = (limb % 2) == 0 ? 1.f : -1.f;
        // (Each limb its own beat: out of step with its pair, a wobble of its own.)
        const float a   = ph * (limb < 2 ? 1.f : 0.8f) + static_cast<float>(limb) * 1.9f + seed;
        const float wob = za::sin(a * 0.37f + seed * 2.f);
        glm::vec3   goal;
        if (limb < 2)
        {
            // Pawing the air over his chest: up, in towards the middle and out, along his body and back.
            goal = root + (front * (0.6f + 0.25f * za::sin(a)) + side * (sgn * (0.15f + 0.3f * za::cos(a + wob))) +
                           spine * (0.25f * za::sin(a * 0.5f + wob))) *
                              len;
        }
        else
        {
            // Pedalling over his hips: knees drawn up and kicked out, down his line.
            goal = root + (pFront * (0.45f + 0.3f * za::sin(a)) + pDown * (0.45f + 0.3f * za::cos(a)) +
                           pSide * (sgn * 0.15f * wob)) *
                              len;
        }
        r.goal     = goal;
        r.weight   = za::min(1.f, 0.3f + left);
        r.strength = 0.9f * left + 0.1f;
    }
    // His chest twisting against his pelvis, his head tossed.
    for (int b = 1; b < p.count; b++)
    {
        const Channel ch = channelOf(p.rig->bones[b]);
        if (drivable(s, p, b) && (ch == Channel::Torso || ch == Channel::Head))
        {
            const float tw = (ch == Channel::Head ? 0.5f : 0.35f) * left * za::sin(ph * 0.5f + static_cast<float>(b) + seed);
            s.target[static_cast<za::SizeT>(b)] = glm::normalize(
                s.target[static_cast<za::SizeT>(b)] * glm::angleAxis(tw, glm::vec3{0.f, 0.f, 1.f}));
        }
    }
    // Rocking side to side about his spine (its flopping limbs' kick against the floor), never over: a turn that
    // eases towards a rock of a little, flat on his back.
    const glm::vec3 axis = glm::length(glm::vec2{spine}) > 1e-3f ? glm::vec3{glm::normalize(glm::vec2{spine}), 0.f} : pSide;
    // (Its turn about `axis` from face up: front turned by +a about it is -a's sine on this cross.)
    const float tilt = za::atan2(-glm::dot(glm::cross(front, glm::vec3{0.f, 0.f, 1.f}), axis), front.z);
    const float want = 0.35f * d.flailVigour * left * za::sin(ph * 0.45f + seed);
    const float most = 0.05f * s.totalMass * c.gravity * 0.3f * d.flailVigour; // N m
    for (const int part : {0, chest})
    {
        const float m    = b3Body_GetMass(p.body[part]);
        const float spin = glm::dot(glmv(b3Body_GetAngularVelocity(p.body[part])), axis);
        const float tq   = za::clamp(m * 0.0144f * ((want - tilt) * 4.f - spin) / 0.15f, -most, most);
        torquePart(p, part, axis * tq);
        if (part == chest)
        {
            break;
        }
    }
    (void)pelvis;
}

namespace
{

// deathFrame's working state, from phase to phase (deathFrame below: its phases in order).
struct DeathWork
{
    Death*    d{nullptr};
    glm::vec3 up{};
};

// A stumble: the leg behind steps along his motion, its foot lifted on the way.
void deathStumble(DeathWork& w, State& s, const Parts& p, const Context& c, float t)
{
    Death&     d  = *w.d;
    glm::vec3& up = w.up;
    if (d.stepLeg >= 0)
    {
        const auto leg = static_cast<za::SizeT>(d.stepLeg);
        if (!limbWhole(s, p, d.stepLeg))
        {
            d.stepLeg = -1;
        }
        else
        {
            const float len = limbLength(s, p, d.stepLeg);
            if (d.stepFrom == glm::vec3{0.f})
            {
                const glm::vec3 foot   = limbEnd(s, p, d.stepLeg);
                const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
                const float     speed  = glm::length(glm::vec2{d.walk});
                const glm::vec3 dir = speed > 1e-3f ? glm::vec3{d.walk.x, d.walk.y, 0.f} / speed : glm::vec3{1.f, 0.f, 0.f};
                const float stride = za::clamp(speed * 0.3f, 0.35f * len, 0.9f * len);
                // (Ahead of the pelvis, as far to its side as the foot is.)
                const glm::vec3 side = foot - pelvis - dir * glm::dot(foot - pelvis, dir);
                glm::vec3       to   = pelvis + dir * stride + glm::vec3{side.x, side.y, 0.f};
                to.z                 = floorAt(c, to, len, foot.z);
                d.stepFrom           = foot;
                d.stepTo             = to;
            }
            // (A procedural death's steps one after another (deathproc): each from `stepAt`, `stepDur` long.)
            const float dur = d.proc ? d.stepDur : stepTime;
            const float u   = za::clamp((t - d.stepAt) / dur, 0.f, 1.f);
            Reach&      r   = s.reach[leg];
            r.goal     = glm::mix(d.stepFrom, d.stepTo, smooth01(u)) + up * (0.15f * len * za::sin(3.14159265f * u));
            r.weight   = 1.f - smooth01((t - d.stepAt - dur - 0.25f) / 0.35f);
            r.strength = 0.9f;
            if (u >= 1.f && d.stepsLeft > 0)
            {
                // The other leg steps next (its foot from where it is), this one stays planted a moment.
                const int other = d.stepLeg == 2 ? 3 : 2;
                r.weight        = 0.6f;
                d.stepsLeft--;
                d.steps++;
                d.stepAt   = t;
                d.stepFrom = glm::vec3{0.f};
                if (limbWhole(s, p, other))
                {
                    s.reach[static_cast<za::SizeT>(other)].weight = 0.f;
                    d.stepLeg                                     = other;
                }
            }
            else if (r.weight <= 0.f)
            {
                d.stepLeg = -1;
            }
        }
    }
}

// Holding the wound: a hand to it (a little off its surface, outward), until the arms fade.
void deathWound(DeathWork& w, State& s, const Parts& p, float t)
{
    Death& d = *w.d;
    if (d.woundArm >= 0 && d.woundPart >= 0)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(d.woundArm)];
        if (!limbWhole(s, p, d.woundArm) || cut(p, d.woundPart) || d.crawlFrom >= 0.0)
        {
            r.weight   = 0.f;
            d.woundArm = -1;
        }
        else
        {
            const b3BodyId  body = p.body[d.woundPart];
            const glm::vec3 out  = fromB3(b3Body_GetRotation(body)) * d.woundOut;
            r.goal               = glmv(b3Body_GetWorldPoint(body, b3v(d.woundAt))) + out * (handThick / p.m2u);
            r.weight   = smooth01((t - 0.1f) / 0.35f) * (1.f - smooth01((t - 1.6f * d.length) / (0.6f * d.length)));
            r.strength = 0.8f;
            // (A light blow's procedural death: the other hand over it too, a hand's breadth up, a moment later.)
            if (d.woundArm2 >= 0)
            {
                Reach& r2 = s.reach[static_cast<za::SizeT>(d.woundArm2)];
                if (!limbWhole(s, p, d.woundArm2))
                {
                    r2.weight   = 0.f;
                    d.woundArm2 = -1;
                }
                else
                {
                    r2.goal     = r.goal + glm::vec3{0.f, 0.f, 3.f / p.m2u};
                    r2.weight   = r.weight * smooth01((t - 0.25f) / 0.3f);
                    r2.strength = 0.7f;
                }
            }
        }
    }
    else if (d.woundArm2 >= 0)
    {
        s.reach[static_cast<za::SizeT>(d.woundArm2)].weight = 0.f;
        d.woundArm2                                         = -1;
    }
}

// Crawling.
void deathCrawl(DeathWork& w, State& s, const Parts& p, const Context& c, float t)
{
    Death&     d  = *w.d;
    glm::vec3& up = w.up;
    if (!d.crawl)
    {
        return;
    }
    const int       chest  = chestOf(p);
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    // A hand on his pelvis or chest: no roll and no pull (his joints already go limp; these would drag him out of it).
    const bool grabbed = (heldLimbs(*p.rig, p.count, c.held) & (1u | (1u << chest))) != 0u;
    if (d.crawlFrom < 0.0)
    {
        if (t < 1.1f * d.length)
        {
            return;
        }
        const glm::vec3 front = bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f}; // (the rig's x: forward)
        const float     speed = glm::length(glmv(b3Body_GetLinearVelocity(p.body[0])));
        const float     floor = floorAt(c, pelvis, 0.6f, pelvis.z - 0.2f);
        const bool      prone = glm::dot(front, -up) > 0.35f;
        const bool      down  = speed < 0.6f && pelvis.z - floor < 0.45f;
        const glm::vec3 spine = glmv(b3Body_GetWorldCenter(p.body[chest])) - pelvis;
        // Lying on his back (vr_ragdoll_active_crawl_back): no roll onto his front (a glide, turned by no limb): he
        // flails there, a dying cockroach, then goes limp.
        if (d.flailFrom < 0.0 && d.rollFrom < 0.0 && !prone && down && vr_ragdoll_active_crawl_back.value != 0.f &&
            glm::dot(front, up) > 0.2f)
        {
            d.flailFrom      = c.now;
            d.flailUntil     = c.now + za::max(vr_ragdoll_active_crawl_time.value * deathGains().duration, 0.5f);
            const float end  = static_cast<float>(d.flailUntil - s.begun);
            const float from = static_cast<float>(c.now - s.begun);
            s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.9f, 0.f, from, end};
            s.fade[static_cast<za::SizeT>(Channel::Legs)]  = Fade{0.8f, 0.f, from, end};
            s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{0.5f, 0.f, from, end};
            s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.5f, 0.f, from, end};
            if (vr_debug_ragdoll.value)
            {
                Con_Printf("ragdoll: %d lies on his back (face up %.2f): flails %.1f s instead of rolling over to crawl\n",
                           c.num,
                           glm::dot(front, up),
                           d.flailUntil - d.flailFrom);
            }
        }
        if (d.flailFrom >= 0.0)
        {
            backFlail(s, p, c, pelvis, chest);
            return;
        }
        // Lying on his back or side, still: he rolls onto his front first (his torso turned about his spine, level,
        // at rollRate: the rest follows by the joints), then crawls. (Not one who lost a leg: turned as one, an ogre
        // was thrown his own length. He dies where he lies.)
        const bool legLost = (s.dismember.lost & 12u) != 0u;
        if (!prone && down && !legLost && d.rollFrom < 0.0 && glm::length(glm::vec2{spine}) > 1e-3f)
        {
            d.rollFrom = c.now;
            d.rollAxis = glm::vec3{glm::normalize(glm::vec2{spine}), 0.f};
            // (The way that takes his front down; flat on his back either way: towards his wound's side.)
            const float way = glm::dot(glm::cross(d.rollAxis, front), -up);
            d.rollSign      = za::abs(way) > 0.1f ? (way > 0.f ? 1.f : -1.f) : (d.woundArm == 1 ? -1.f : 1.f);
        }
        if (d.rollFrom >= 0.0 && !prone && c.now - d.rollFrom < rollTime)
        {
            // (The whole body turned as one about the line along his spine through his pelvis, eased: its parts' spin
            // about it and their motion round it.)
            if (vr_debug_ragdoll.value >= 2.f)
            {
                Con_Printf("ragdoll: %d rolling %.2f s: face down %.2f, spin %.2f rad/s about his spine (%s)\n",
                           c.num,
                           c.now - d.rollFrom,
                           glm::dot(front, -up),
                           glm::dot(glmv(b3Body_GetAngularVelocity(p.body[chest])), d.rollAxis),
                           b3Body_IsAwake(p.body[0]) ? "awake" : "asleep");
            }
            if (!grabbed)
            {
                rollOver(p, c, d.rollAxis, d.rollSign, pelvis, floor);
            }
            return;
        }
        if (prone && down && limbWhole(s, p, 0) && limbWhole(s, p, 1))
        {
            const glm::vec3 head = glmv(b3Body_GetWorldCenter(p.body[chest])) - pelvis;
            const glm::vec2 level{head.x, head.y};
            d.crawlDir      = glm::length(level) > 1e-3f ? glm::vec3{glm::normalize(level), 0.f}
                                                         : glm::vec3{front.x, front.y, 0.f};
            d.crawlFrom     = c.now;
            d.crawlUntil    = c.now + za::max(vr_ragdoll_active_crawl_time.value * deathGains().duration, 0.5f);
            d.crawlArm      = 0;
            d.strokeFrom    = c.now;
            d.pulling       = false;
            d.crawlStart    = pelvis;
            const float end = static_cast<float>(d.crawlUntil - s.begun);
            s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.9f, 0.f, end, end + 1.f};
            s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{0.45f, 0.f, end, end + 1.f};
            s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.5f, 0.f, end, end + 1.f};
            s.fade[static_cast<za::SizeT>(Channel::Legs)]  = Fade{0.1f, 0.f, end, end + 1.f};
        }
        else if (t > 1.1f * d.length + 1.5f + (d.rollFrom >= 0.0 ? rollTime + 0.5f : 0.f))
        {
            d.crawl = false; // (not face down: he dies where he lies)
            if (vr_debug_ragdoll.value)
            {
                Con_Printf("ragdoll: %d won't crawl: face down %.2f (0.35), %.2f m/s (0.6), %.2f m above the floor (0.45)\n",
                           c.num,
                           glm::dot(front, -up),
                           speed,
                           pelvis.z - floor);
            }
        }
        return;
    }
    for (Reach& r : s.reach)
    {
        r.weight = 0.f;
    }
    if (c.now > d.crawlUntil || !limbWhole(s, p, 0) || !limbWhole(s, p, 1))
    {
        d.crawl = false;
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragdoll: %d crawled %.1f units in %.1f s%s, goes limp\n",
                       c.num,
                       d.crawled * p.m2u,
                       c.now - d.crawlFrom,
                       d.rollFrom >= 0.0 ? " (rolled onto his front first)" : "");
        }
        return;
    }
    const float phase = static_cast<float>(c.now - d.strokeFrom) / strokeTime;
    if (phase >= 1.f)
    {
        d.crawlArm   = 1 - d.crawlArm;
        d.strokeFrom = c.now;
        d.pulling    = false;
    }
    const float     ph       = static_cast<float>(c.now - d.strokeFrom) / strokeTime;
    const int       arm      = d.crawlArm;
    const int       u        = s.chain[static_cast<za::SizeT>(arm)][0];
    const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
    const float     len      = limbLength(s, p, arm);
    Reach&          r        = s.reach[static_cast<za::SizeT>(arm)];
    r.strength               = 0.9f;
    r.weight                 = 1.f;
    if (ph < reachShare)
    {
        // Reaching ahead to the floor, the hand lifted on the way.
        const float k  = ph / reachShare;
        glm::vec3   to = shoulder + d.crawlDir * (0.8f * len);
        to.z           = floorAt(c, to, len, shoulder.z - 0.5f * len) + 0.02f;
        r.goal         = to + up * (0.25f * len * za::sin(3.14159265f * k));
    }
    else
    {
        // Put down: the hand held where it is, the arm drawn in; the torso pulled along (at most Crawl Force body
        // weights, to crawlSpeed).
        if (!d.pulling)
        {
            d.pulling = true;
            d.planted = limbEnd(s, p, arm);
        }
        r.goal                = d.planted;
        const glm::vec3 v     = glmv(b3Body_GetLinearVelocity(p.body[0]));
        const float     along = glm::dot(v, d.crawlDir);
        const float most = za::max(vr_ragdoll_active_crawl_force.value, 0.f) * deathGains().force * s.totalMass * c.gravity;
        // (Enough to drag him over the floor, most of his weight on it: its friction, then the rest to crawlSpeed.)
        const glm::vec3 palm       = limbEnd(s, p, arm);
        const float     floorZ     = floorAt(c, palm, 0.25f * len, palm.z - len);
        const bool      planted    = palm.z - floorZ <= 0.16f * len && glm::distance(palm, d.planted) < 0.45f * len;
        const bool      restrained = (heldLimbs(*p.rig, p.count, c.held) & (1u << u)) != 0u;
        const float f = grabbed || restrained || !planted || along >= crawlSpeed
                            ? 0.f
                            : za::clamp(0.9f * s.totalMass * c.gravity + s.totalMass * (crawlSpeed - along) / 0.2f, 0.f, most);
        const glm::vec3 force = d.crawlDir * (f * 0.5f);
        pushPart(p, 0, force);
        pushPart(p, chest, force);
        if (vr_debug_ragdoll.value >= 3.f)
        {
            Con_Printf("ragdoll: %d pulls %.0f N (most %.0f) at %.2f m/s along, the hand %.2f m off its hold\n",
                       c.num,
                       f,
                       most,
                       along,
                       glm::distance(limbEnd(s, p, arm), d.planted));
        }
    }
    d.crawled = glm::length(glm::vec2{pelvis - d.crawlStart});
}

} // namespace

void deathFrame(State& s, const Parts& p, const Context& c, float t)
{
    DeathWork w;
    w.d  = &s.death;
    w.up = glm::vec3{0.f, 0.f, 1.f};
    deathStumble(w, s, p, c, t);
    deathWound(w, s, p, t);
    deathCrawl(w, s, p, c, t);
    procFrame(s, p, c, t); // (the procedural reel's legs, the airborne flail, twitches, burning, poison: deathproc)
}

// ---- Staggers ----
// A shove's stagger: its pelvis pinned up and carried along the shove (easing out over `time`), its top pushed, its
// weight held up by its muscles (support), its feet planted where they stand (each leg's reach) and stepping after its
// pelvis (a capture step: the foot farthest from where it should stand under the pelvis a step's time on, lifted along an
// arc to there, one at a time, at most staggerStepsMost). Its middle leaning past vr_ragdoll_active_stagger_lean over its
// feet, or its pelvis sagging below staggerSag of its height: it falls. Done travelling and stepping, leaning little and
// nearly still (or after staggerMost s still up): it has recovered.
// Walked (archive/ROUND22.md "Stagger balance walk"): its pin let down (its knees bent), its
// planted feet reaching for and held where they were put down (no glide) until its hip is far from them, its feet
// stepping in turn and lifted high (vr_ragdoll_active_stagger_lift), its arms flailing out to its sides.
constexpr float staggerStepTime     = 0.22f; // s: a step
constexpr float staggerStepQuickest = 0.13f; // s: a fast backpedal's step
constexpr int   staggerCatchSteps   = 3;     // steps past its backpedal's to catch itself, still leaning
constexpr float staggerStride = 0.75f; // of a leg's length: a step lands at most this far (level) from its pelvis then
constexpr float staggerCatch  = 0.12f; // s: leaning past its limit three times this long, it falls
constexpr float staggerFar    = 0.1f;  // s: past twice its limit this long, it falls
constexpr float staggerStepAt = 0.2f; // of a leg's length: a foot this far from its stance under the capture point steps
constexpr float staggerSag    = 0.55f;      // of its pelvis's height: it gave way
constexpr float staggerSteady = 12.f;       // deg: leaning less, it is steady
constexpr float staggerHeldStepBack = 0.6f; // s: held by a limb in its place, a step it took is forgotten each this long
constexpr float staggerOwnLean = 8.f;       // deg: held by a limb, its stance's own lean past this counts for nothing
constexpr float staggerMost    = 1.2f;      // s: vr_ragdoll_active_stagger_settle_time at most
constexpr float staggerSettleShare = 0.9f; // of its carry: gone this far, it may recover (vr_ragdoll_active_stagger_settle)
constexpr float staggerAir = 0.06f;        // s: no floor under it this long (vr_ragdoll_active_stagger_drop), it falls
constexpr float staggerFloorOverFeet = 12.f; // units: the floor under its pelvis higher than its feet by more than this
                                             // is something it stands beside (a step, a crate), not its floor (the
                                             // ogre's feet's ends lie up to 8 units below their soles)
constexpr float staggerPlant = 0.6f; // a planted leg's reach to where its foot is: its knee bends as its hip comes down
                                     // (the clip's stand pose held them straight: tiptoeing on stilts)
constexpr float staggerReachStep = 0.45f; // of a leg's length: a planted foot this far (level) from its hip steps
constexpr float staggerHoldReach = 0.97f; // of a leg's length: a planted foot within this of its hip is held (no glide)
constexpr float staggerHoldTime  = 0.03f; // s: its level motion worked off over
constexpr float staggerLeftBehind = 0.15f; // of a leg's length: a backpedal over a ledge's foot this far behind its hip slides
// Its balance (staggerbal; docs/vr-port/RAGDOLL_GOALS.md, "Stagger balance"):
constexpr float staggerBearReach = 0.95f; // a planted leg's reach when it bears it (from where its hip should be)
constexpr float staggerRiseTime  = 0.04f; // s: its pin following the floor's rise under its feet, eased over
constexpr float staggerDropTime  = 0.05f; // s: its pin let down for a wide stride (its legs' reach), eased over
constexpr float staggerDropMost  = 0.3f;  // of its pelvis's height: let down that far at most for its stride
constexpr float staggerLandNear  = 0.15f; // of a leg's length: a step's foot this near its end is put down there
constexpr float staggerLandHang = 0.1f; // of a leg's length: a step's foot this far over the floor at its time is held on
constexpr float staggerLandWait = 0.15f; // s: ... at most this long past its time, going down
constexpr float staggerLipHeight = 0.15f; // of a leg's length: its feet this far apart in height stand on a lip (hipAt over the lower)
constexpr float staggerLipClear  = 0.2f; // of a leg's length: a step's end kept this far off a lip's edge (offTheLip)
constexpr float staggerGaitSpeed = 0.4f; // m/s: carried faster, it walks its gait (its feet in turn, keeping up)
constexpr float staggerGaitReach = 0.45f; // of a leg's length: its hip passes this far (level) each side of a planted foot
constexpr float  staggerGaitShare     = 0.9f;   // of the time its hip takes to pass over that: its step's time
constexpr float  staggerGaitQuickest  = 0.11f;  // s: its quickest step (a hard shove's first)
constexpr float  staggerCatchQuickest = 0.06f;  // s: ... struck again as it staggers, its feet left behind
constexpr float  staggerGaitLead      = 0.05f;  // of a leg's length: a step lands this much further on
constexpr float  staggerAnchorTime    = 0.03f;  // s: a planted foot pulled back onto its place over
constexpr float  staggerSwingTime     = 0.03f;  // s: a stepping foot pulled onto its way over
constexpr float  staggerAnchorMost    = 5.f;    // m/s: ... at most
constexpr float  staggerAnchorSkin    = 0.004f; // m: a planted foot's lowest point this near the floor is on it
constexpr float  staggerSwingMost     = 12.f;   // m/s: ... at most
constexpr float  staggerGoalHold      = 0.1f;   // s: its balance goals last past each frame's refresh (then fade out)
constexpr za::U8 staggerGoalKey       = 7;      // its balance goals' key (raggoals: not the aim's)
constexpr float staggerGripLoose = 0.1f; // its off hand lets go of a two-handed gun this much less steady than it regrips
constexpr float staggerGripCarry = 0.8f; // ... regripped, its gun arm's strength carrying the gun to its hand
constexpr float staggerGripReach = 0.9f; // how far its gun hand reaches from the shoulder, in arm lengths
// Leave a little more bend at the second grip so the off hand can follow as the shoulders twist.
constexpr float staggerSecondReach = 0.85f;
constexpr float staggerGripLow     = 0.45f; // ... both this many of their arms' lengths below their shoulders
constexpr float staggerGripFront = 0.5f; // ... its gun hand at least this many of its arm's lengths ahead of its shoulder
constexpr float staggerGripPitch     = 10.f;  // degrees: ... its gun's line raised this much from level
constexpr float staggerGripShiftTime = 0.12f; // s: its gun hand eased over by where its grip falls short of its place
constexpr float staggerGripShiftMost = 0.4f;  // ... at most this many arm's lengths
constexpr float staggerGripSettle    = 0.05f; // s after regripping before its hand's distance to the grip is measured
constexpr float staggerGripOn   = 0.08f;    // m: its off hand this near its grip is on it (its recovery waits for that)
constexpr float staggerGripWait = 0.4f;     // s: ... at most this long past when it would have recovered
constexpr float staggerGripWaitSway = 0.8f; // s: ... or this long while its torso still sways (stancefix)
constexpr float staggerGripSway     = 0.15f; // rad/s: its chest turning faster than this sways
constexpr float staggerGripFar      = 0.16f; // m: its off hand this far off the grip then: the gun's place picked again
constexpr float staggerWheel        = 1.7f;  // Hz: its arms wheeling for its balance (the other arm's a little quicker)
constexpr float staggerUpright     = 8.f; // rad/s per radian its pelvis is pitched off its stance's, steady (turnWhole)
constexpr float staggerUprightMost = 4.f; // rad/s
// A tug's body (vr_agrunt_tug_sway, vr_agrunt_tug_flail at 1; his note 2026-11-01 23:07: "move their torso a bit to
// simulate the tugging and flail the other arm a little bit ... very subtly"):
constexpr float tugEase     = 0.3f;  // s: its body's motion eased in as the tug begins (its lean out as it ends)
constexpr float tugPullEase = 0.15f; // s: the pull's share followed over (no jitter from frame to frame)
constexpr float tugLean     = 0.2f;  // rad: its torso leant back at its break force (11 deg), less for a lesser pull
constexpr float tugTwist    = 0.17f; // rad: its holding shoulder turned back at its break force (10 deg)
constexpr float tugRock     = 0.06f; // rad: its torso rocking with the struggle however hard you pull (3.5 deg)
constexpr float tugRockHz   = 0.9f;  // Hz: ... its pace (a second, quicker sway on it)
constexpr float tugFlail    = 0.45f; // of its arm's length: its free hand's flail about the weapon
constexpr float tugFlailHz  = 1.1f;  // Hz: ... its pace (noise: three sines out of step)

// The share of its travel its pin's anchor has gone at `t` (easing out: fast at first).
[[nodiscard]] float staggerShare(const Stagger& g, float t)
{
    const float u = za::clamp((t - g.from) / za::max(g.time - g.from, 0.05f), 0.f, 1.f);
    return 1.f - (1.f - u) * (1.f - u);
}

// How far its pin's anchor has carried it along its way at `t` (metres): no further than a wall stopped it (stopShare).
[[nodiscard]] float staggerCarry(const Stagger& g, float t)
{
    const float share = staggerShare(g, t);
    return g.travel * (g.stopShare >= 0.f ? za::min(share, g.stopShare) : share);
}

// Its pin's anchor's speed along its way at `t` (m/s; none once a wall stopped it).
[[nodiscard]] float staggerCarrySpeed(const Stagger& g, float t)
{
    const float span = za::max(g.time - g.from, 0.05f);
    const float u    = za::clamp((t - g.from) / span, 0.f, 1.f);
    return g.stopShare >= 0.f ? 0.f : 2.f * g.travel * (1.f - u) / span;
}

// Its pin let down at `t` (metres): its knees bent for its backpedal (vr_ragdoll_active_stagger_crouch), eased in at
// once and out as its carry ends.
[[nodiscard]] float staggerDip(const Stagger& g, float t)
{
    // (A parry's, up at its time: risen by then, not popping up as it is handed back.)
    const float end = g.recoverAt > 0.f ? za::min(g.time, g.recoverAt - 0.35f) : g.time;
    return za::clamp(vr_ragdoll_active_stagger_crouch.value, 0.f, 0.3f) * g.height * smooth01(t / 0.15f) *
           (1.f - smooth01((t - end) / 0.35f));
}

// Its shoulders' width (m, level; stancefix: its feet's spread is that times vr_ragdoll_active_stagger_spread): the
// middle one of its arms' roots' joints apart, its hips' apart times shoulderPerHip and its leg times shoulderPerLeg (a
// person's proportions; a rig's arm roots may be its clavicles' seeds by the neck: the death knight's 10 units).
constexpr float shoulderPerHip = 2.2f;
constexpr float shoulderPerLeg = 0.55f;
// ... and its feet at most this many of its legs' lengths apart however broad its shoulders (the enforcer's 24 units on
// 19-unit legs; a person's shoulders and a little are about 0.6 of a leg).
constexpr float spreadPerLeg = 1.f;
// ... and its carried gait's hip passing at most this much of its spread each side of a planted foot.
constexpr float spreadReach = 0.75f;
// ... and its feet this much past its spread make one step in (a little over: no steps for a unit or two).
constexpr float     spreadStepOver = 1.1f;
[[nodiscard]] float staggerShoulders(const State& s, const Parts& p)
{
    const auto rootAt = [&](int limb)
    {
        const int u = s.chain[static_cast<za::SizeT>(limb)][0];
        return worldPoint(p, u, p.rig->bones[u].pivot);
    };
    za::Array<float, 3> w{};
    int                 n = 0;
    if (limbWhole(s, p, 0) && limbWhole(s, p, 1))
    {
        w[static_cast<za::SizeT>(n++)] = glm::length(level(rootAt(0) - rootAt(1)));
    }
    w[static_cast<za::SizeT>(n++)] = shoulderPerHip * glm::length(level(rootAt(2) - rootAt(3)));
    const float leg                = za::max(limbLength(s, p, 2), limbLength(s, p, 3));
    w[static_cast<za::SizeT>(n++)] = shoulderPerLeg * leg;
    if (n == 2)
    {
        return za::max(w[0], w[1]);
    }
    const float lo = za::min(w[0], za::min(w[1], w[2])), hi = za::max(w[0], za::max(w[1], w[2]));
    return w[0] + w[1] + w[2] - lo - hi;
}

// A step's end kept within its spread of the planted foot (level; stancefix): drawn in towards that foot.
[[nodiscard]] glm::vec3 staggerWithinSpread(const Stagger& g, const glm::vec3& to, const glm::vec3& planted)
{
    const glm::vec3 off = level(to - planted);
    const float     l   = glm::length(off);
    if (g.spreadMost <= 1e-3f || l <= g.spreadMost)
    {
        return to;
    }
    return to - off * (1.f - g.spreadMost / l);
}

// Its walk measured a frame (Stagger's measures): the knees' bend, the planted feet's slide, the stepping foot's lift,
// the hands about the shoulders, its feet's spread.
void staggerMeasure(Stagger& g, const State& s, const Parts& p, float t)
{
    if (limbWhole(s, p, 2) && limbWhole(s, p, 3) && g.steps >= 1)
    {
        g.spreadSeen = za::max(g.spreadSeen, glm::length(level(limbEnd(s, p, 2) - limbEnd(s, p, 3))));
    }
    for (int limb = 0; limb < 4; limb++)
    {
        if (!limbWhole(s, p, limb))
        {
            continue;
        }
        const int       u = s.chain[static_cast<za::SizeT>(limb)][0], lo = s.chain[static_cast<za::SizeT>(limb)][1];
        const glm::vec3 root = worldPoint(p, u, p.rig->bones[u].pivot);
        const glm::vec3 end  = limbEnd(s, p, limb);
        if (limb < 2)
        {
            const auto i = static_cast<za::SizeT>(limb);
            // (Its motion about where it holds them, once thrown out: their spread, rms.)
            const glm::vec3 off = end - root;
            if (t > 0.2f)
            {
                g.handSum[i] += off;
                g.handSq[i] += off * off;
                g.handFrames += limb == 0 ? 1 : 0;
            }
            continue;
        }
        const auto      i    = static_cast<za::SizeT>(limb - 2);
        const glm::vec3 knee = worldPoint(p, lo, p.rig->bones[lo].pivot);
        const glm::vec3 a = knee - root, b = end - knee;
        if (glm::length(a) > 1e-4f && glm::length(b) > 1e-4f)
        {
            // (Its bend from its stand's: a rig's shin may run on to its toe.)
            const float raw = glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(a), glm::normalize(b)), -1.f, 1.f)));
            g.knee0[i]       = g.measured ? g.knee0[i] : raw;
            const float bend = raw - g.knee0[i];
            g.kneeLo         = za::min(g.kneeLo, bend);
            g.kneeHi         = za::max(g.kneeHi, bend);
            g.kneeSum += bend;
            g.kneeFrames++;
        }
        if (limb == g.stepLeg)
        {
            g.stepLift = za::max(g.stepLift, end.z - za::min(g.stepA.z, g.stepB.z));
        }
        else if (g.measured)
        {
            g.glide += glm::length(level(end - g.footWas[i]));
        }
        g.footWas[i] = end;
    }
    g.measured = true;
}

void staggerGaitLine(const Stagger& g, const State& s, const Parts& p, int num)
{
    const float m     = p.m2u;
    const float steps = static_cast<float>(za::max(g.steps, 1));
    float       arms  = 0.f;
    for (za::SizeT i = 0; i < 2; i++)
    {
        const float     n    = static_cast<float>(za::max(g.handFrames, 1));
        const glm::vec3 mean = g.handSum[i] / n;
        const glm::vec3 var  = g.handSq[i] / n - mean * mean;
        arms += 0.5f * za::sqrt(za::max(var.x + var.y + var.z, 0.f));
    }
    Con_Printf(
        "gait: %d steps %d, stride %.1f u, lift %.1f u (most %.1f), knee %.0f-%.0f deg (mean %.0f), glide %.1f u (%.1f a step), "
        "arms %.1f u, gap %.1f u (most %.1f), sole %.1f %.1f u, width %.1f u (most %.1f, stood %.1f)\n",
        num,
        g.steps,
        g.strideSum / steps * m,
        g.liftSum / steps * m,
        g.liftMost * m,
        g.kneeLo,
        g.kneeHi,
        g.kneeSum / static_cast<float>(za::max(g.kneeFrames, 1)),
        g.glide * m,
        g.glide / steps * m,
        arms * m,
        g.gapSum / static_cast<float>(za::max(g.gapFrames, 1)) * m,
        g.gapMost * m,
        g.sole[0] * m,
        g.sole[1] * m,
        g.widthSum / static_cast<float>(za::max(g.widthN, 1)) * m,
        g.widthMost * m,
        g.width0 * m);
    // (Its feet's spread (stancefix): the most they were apart, level, from its first step on, in its shoulders'
    // widths; its limit; as it stood. Its build: its arms' roots, its hips apart; its legs' length.)
    const auto rootAt = [&](int limb)
    {
        const int u = s.chain[static_cast<za::SizeT>(limb)][0];
        return worldPoint(p, u, p.rig->bones[u].pivot);
    };
    Con_Printf(
        "gaitspread: %d %.1f u, %.2f shoulders of %.1f u, limit %.1f u, stood %.1f u (arms' roots %.1f u, hips %.1f "
        "u, leg %.1f u)\n",
        num,
        g.spreadSeen * m,
        g.spreadSeen / za::max(g.shoulders, 1e-4f),
        g.shoulders * m,
        g.spreadMost * m,
        g.spread0 * m,
        glm::length(level(rootAt(0) - rootAt(1))) * m,
        glm::length(level(rootAt(2) - rootAt(3))) * m,
        limbLength(s, p, 2) * m);
    if (g.gripSeen)
    {
        // (A two-handed gun's off hand: when it let go and regripped (s; -1 not), its hand's end to the grip since.)
        Con_Printf("gait: %d grip: off at %.2f s, back at %.2f s, held %d, its hand %.1f u off the grip (mean %.1f, %d frames), the grip %.2f of its arm from its shoulder\n",
                   num,
                   g.gripOff,
                   g.gripBack,
                   g.gripHeld ? 1 : 0,
                   g.gripErrLast * m,
                   g.gripErrSum / static_cast<float>(za::max(g.gripFrames, 1)) * m,
                   g.gripFrames,
                   g.gripReach);
    }
}

namespace
{

// staggerFrame's working state, from phase to phase (staggerFrame below: its phases in order).
struct StaggerWork
{
    Stagger*  g{nullptr};
    glm::vec3 up{};
    glm::vec3 pelvis{};
    glm::vec3 comVel{};
    glm::vec3 com{};
    glm::vec3 support{};
    float     footZ{};
    float     dip{}; // m: its pin let down now (staggerDip)
};

// Held by a limb (raggrab): one foot this share of its pelvis's height over the other, `staggerHeldFootTime` s, it goes
// over (a leg yanked up, both lifted unevenly).
constexpr float staggerHeldFootUp   = 0.35f;
constexpr float staggerHeldFootTime = 0.12f;
constexpr float staggerHeldLift = 0.5f; // its pelvis raised this share of that foot's height over where it stood: lifted
// (foeshove s0) Held this firm (Stagger::heldFirm) or firmer, the foot of the leg a hand holds stays planted: the
// hand can't walk a mini boss's leg off the floor.
constexpr float staggerFirmFeet = 2.f;

// Its base: its feet where they stand, the one stepping where it goes down.
void staggerBase(StaggerWork& w, State& s, const Parts& p)
{
    Stagger&   g       = *w.g;
    glm::vec3& pelvis  = w.pelvis;
    glm::vec3& com     = w.com;
    glm::vec3& support = w.support;
    support            = glm::vec3{0.f};
    int    feet        = 0;
    float& footZ       = w.footZ;
    footZ              = 1e30f;
    for (int leg = s.quadruped ? 0 : 2; leg < 4; leg++)
    {
        if (!limbWhole(s, p, leg))
        {
            continue;
        }
        const glm::vec3 foot = leg == g.stepLeg ? g.stepB : limbEnd(s, p, leg);
        support += foot;
        footZ = za::min(footZ, leg == g.stepLeg ? za::min(g.stepA.z, g.stepB.z) : foot.z);
        feet++;
    }
    support       = feet > 0 ? support / static_cast<float>(feet) : pelvis;
    footZ         = feet > 0 ? footZ : pelvis.z - g.height;
    glm::vec3 off = level(com - support);
    if (g.hunch > 0.f)
    {
        // (A hunched body, the fiend: at rest its middle stands ahead of its hind feet, 27 degrees of "lean" by the
        // measure below with a limit of 28 held. Its lean is its middle's way off that place, along its pelvis's
        // facing.)
        const glm::vec3 ahead = level(
            worldPoint(p, 0, p.rig->bones[0].pivot + glm::vec3{1.f, 0.f, 0.f}) - worldPoint(p, 0, p.rig->bones[0].pivot));
        if (glm::length(ahead) > 1e-4f)
        {
            off -= glm::normalize(ahead) * (g.hunch * za::max(com.z - footZ, 0.05f));
        }
    }
    g.lean     = glm::degrees(za::atan2(glm::length(off), za::max(com.z - footZ, 0.05f)));
    g.leanMost = za::max(g.leanMost, g.lean);
    g.leanOwn  = g.leanOwn < 0.f ? g.lean : g.leanOwn;
}

// The farthest point on the way from `from` to `to` (level) with the floor still under it, about as high as under
// `from` (half a leg `len`, stairs' steps): `from` itself if the floor ends at once.
[[nodiscard]] glm::vec3 lastOnFloor(const Context& c, const glm::vec3& from, const glm::vec3& to, float len)
{
    if (!c.floorBelow)
    {
        return to;
    }
    constexpr int   samples = 8;
    const float     base    = floorAt(c, from, len, from.z);
    const glm::vec3 up{0.f, 0.f, 1.f};
    glm::vec3       last = from;
    for (int k = 1; k <= samples; k++)
    {
        const glm::vec3 q = glm::mix(from, to, static_cast<float>(k) / static_cast<float>(samples));
        const float     f = c.floorBelow(q + up * len, len * 3.f);
        if (f < -1e29f || za::abs(f - base) > 0.5f * len)
        {
            return last;
        }
        last = q;
    }
    return to;
}

// (Its pelvis over the floor under it, against how high it stood: its feet's ends may lie below their soles.)
// (A step or a crate under its pelvis, higher than its feet, is not its floor: else, stepping back off it on level
// ground read as a drop, "no floor under it", and a sag.)
bool staggerOutcome(StaggerWork& w, State& s, const Parts& p, const Context& c, float t)
{
    Stagger&    g        = *w.g;
    glm::vec3&  up       = w.up;
    glm::vec3&  pelvis   = w.pelvis;
    glm::vec3&  comVel   = w.comVel;
    glm::vec3&  com      = w.com;
    glm::vec3&  support  = w.support;
    float&      footZ    = w.footZ;
    const float rawBelow = c.floorBelow ? c.floorBelow(pelvis, 2.f) : -1e30f;
    const float below    = rawBelow > -1e29f ? za::min(rawBelow, footZ + staggerFloorOverFeet / p.m2u) : rawBelow;
    const float floor    = below > -1e29f ? below : footZ;
    if (g.overFloor <= 0.f)
    {
        g.overFloor = za::max(pelvis.z - floor, 0.1f);
    }
    g.sag = za::min(g.sag, (pelvis.z - floor + g.drop) / g.overFloor); // (its stride's let-down is meant: not a sag)
    if (vr_debug_ragdoll.value >= 2.f)
    {
        const glm::vec3 anchor = g.pelvis0 + g.dir * staggerCarry(g, t);
        const glm::vec3 po = (pelvis - anchor) * p.m2u, co = (com - support) * p.m2u;
        const glm::vec3 torso = glmv(b3Body_GetWorldCenter(p.body[chestOf(p)])) - pelvis, legs = pelvis - support;
        const auto      tilt = [](const glm::vec3& v)
        { return glm::degrees(za::atan2(glm::length(glm::vec2{v.x, v.y}), za::max(v.z, 1e-3f))); };
        const glm::vec3 ax = glm::degrees(ragpose::rotationVector(
            glm::normalize(s.turn * glm::quat{1.f, 0.f, 0.f, 0.f}) * glm::inverse(bodyRot(p, 0))));
        Con_Printf(
            "stagger: %d %.2f s lean %.0f (torso %.0f, legs %.0f), pelvis from its pin's %.1f along %.1f up, middle "
            "over its feet %.1f along %.1f up, step %d (%d done); pelvis turned %.0f %.0f %.0f from its standing yaw\n",
            c.num,
            t,
            g.lean,
            tilt(torso),
            tilt(legs),
            glm::dot(po, g.dir),
            po.z,
            glm::dot(co, g.dir),
            co.z,
            g.stepLeg,
            g.steps,
            ax.x,
            ax.y,
            ax.z);
    }
    // (foeshove3) Held by a limb, how unsteady it is counts from its own stance's lean (past staggerOwnLean of it): an
    // armed grunt's hunch reads 15 degrees standing, past staggerSteady from the first frame, so in a still hand it
    // stepped at any sway (9 steps in 2.4 s), its feet walking out from under a body the hand kept in place, and went
    // over by itself with its steps used up (measured: 2.4 to 2.7 s, an enforcer's 11 degrees never stepped).
    const float unsteady = g.grabbed && c.now < g.heldUntil ? g.lean - za::max(g.leanOwn - staggerOwnLean, 0.f) : g.lean;
    if (g.outcome == Outcome::Going)
    {
        // A step: the foot farthest from its stance under its middle's capture point (where its middle comes to rest
        // over a base: its level motion times the square root of its height over g, ahead of it). (Beaten, its steps
        // taken: no more, it gives way below. Steady, its backpedal's steps taken and still leaning: a few more to
        // catch itself.) (A backpedal over a ledge: as many as its way takes.) (Beaten and its travel over: none more
        // either, so it gives way as this step lands: a new step begun here, before that check below, kept it stepping
        // until it recovered mid-step, a short carry's (a stagger begun again in a loaded game: no push) never falling.)
        const int stepsCap = g.ledge            ? 1000
                             : g.giveAfter >= 0 ? (t > g.time ? g.steps : g.giveAfter)
                                                : g.stepsMost + (unsteady > staggerSteady ? staggerCatchSteps : 0) +
                                                      (staggerCarrySpeed(g, t) > staggerGaitSpeed ? 1000 : 0);
        // (foeshove4: held by a limb, meaning to stand, in a hand that has not led it off its place, it finds its
        // feet again: one step taken is forgotten every staggerHeldStepBack s, so its own sway under a still hand and
        // a hand that jostles it don't use its steps up. Measured at the defaults, 4 runs each: an enforcer in a still
        // hand was over by itself at 2.4 and 2.9 s in 2 of 4 (its 9 steps taken, sagging), in a hand moving 3 cm in 1
        // of 4; a grunt in a hand going 12 cm to and fro in 4 of 4 (3.3 s). A firm pull has its own rule (box3d
        // ragdollLimbHeld's `pull`); a hand that leads it away (heldPulled) takes its steps as before.)
        const bool inPlace = g.grabbed && c.now < g.heldUntil && g.giveAfter < 0 && !g.heldPulled;
        if (inPlace)
        {
            if (g.steps - g.stepsBack <= 0 || g.stepBackAt < 0.f)
            {
                g.stepBackAt = t;
            }
            else if (t - g.stepBackAt >= staggerHeldStepBack)
            {
                g.stepsBack++;
                g.stepBackAt = t;
            }
        }
        // (Struck again mid-step (stepAnew): the step under way was sized for the old carry's slowing end: too long and
        // too short for the new one's speed, its hip ran 19 units out over its planted foot before the other landed, and
        // a steady one sagged and fell within a step. Its foot goes on from where it is, to where the new speed asks.)
        const bool stepAnew = g.stepAnew && g.stepLeg >= 0;
        g.stepAnew          = false;
        if ((g.stepLeg < 0 || stepAnew) && g.steps - g.stepsBack < stepsCap)
        {
            const float h = za::max(com.z - footZ, 0.1f);
            // (Sized by the push (staggerbal): its middle's level motion, or its carry's own speed where that is the
            // faster along its way (its pin leads it: a step sized by the body alone fell short and was left behind).)
            glm::vec3 vel = level(comVel);
            // (foeshove3: held by a limb, its travel is the hand's: its body's own sway counts heldReach of itself,
            // the holding hands' motion the rest (the hand takes a sway's momentum, and leads it where it goes).
            // Measured: a grunt in a still hand swayed past staggerGaitSpeed 0.26 s in, walked its carried gait after
            // every sway, its feet out from under a body the hand kept in place, and was over by itself in 2.5 s with
            // its steps used up.)
            if (g.grabbed && c.now < g.heldUntil)
            {
                vel = vel * g.heldReach + level(g.handVel) * (1.f - g.heldReach);
            }
            const float along = glm::dot(vel, g.dir);
            const float carry = staggerCarrySpeed(g, t);
            vel += g.dir * za::max(carry - along, 0.f);
            const glm::vec3 then = level(com) + vel * za::sqrt(h / za::max(c.gravity, 1.f));
            // (Its stance widening as a steady one catches itself, with its steps: wider feet, a broader base.)
            // (Its steps' width: its stood stance aside of its hip line times Step Width, plus that widening; his
            // playtest, "they widen their leg spread a bit too much while stepping": 1 and 0.5 before.)
            const float width = za::clamp(vr_ragdoll_active_stagger_width.value, 0.2f, 1.5f);
            const float widen = g.giveAfter < 0
                                    ? za::clamp(vr_ragdoll_active_stagger_widen.value, 0.f, 1.f) *
                                          smooth01(static_cast<float>(g.steps) / static_cast<float>(za::max(g.stepsMost, 1)))
                                    : 0.f;
            // (Quicker steps the faster it goes, and the farther it leans: a backpedal's, a catch.)
            const float stepTime = za::clamp(staggerStepTime - 0.02f * glm::length(level(comVel)) -
                                                 0.004f * za::max(unsteady - staggerSteady, 0.f),
                                             staggerStepQuickest,
                                             staggerStepTime);
            // Carried (staggerbal: its pin's carry or its body faster than staggerGaitSpeed): a gait that keeps up with
            // it. Its feet in turn, the trailing one stepping as soon as the last step lands, each step's time sized
            // so its hip passes over the planted foot within its legs' reach (staggerGaitReach each side: the faster
            // the carry, the quicker the steps), the foot landing where its hip will be plus half the way its hip goes
            // over it while it is down (a capture step for a steady speed): its stride the carry's speed times its
            // step's time, at most its reach; the planted feet stay put (staggerFeet's anchor).
            const float speedNow = glm::length(vel);
            float       lenSum   = 0.f;
            int         legsN    = 0;
            for (int leg = 2; leg < 4; leg++)
            {
                lenSum += limbWhole(s, p, leg) ? limbLength(s, p, leg) : 0.f;
                legsN += limbWhole(s, p, leg) ? 1 : 0;
            }
            const float lenMean = legsN > 0 ? lenSum / static_cast<float>(legsN) : 0.f;
            // (Its hip passing at most half its feet's spread each side of a planted foot (stancefix): quicker, shorter
            // steps under it, its feet never wider apart than that.)
            const float reachLeg = staggerGaitReach * za::clamp(vr_ragdoll_active_stagger_stride.value, 0.3f, 1.6f) * lenMean;
            const float reach   = g.spreadMost > 1e-3f ? za::min(reachLeg, spreadReach * g.spreadMost) : reachLeg;
            const bool  carried = legsN == 2 && !g.ledge && !g.tug && speedNow > staggerGaitSpeed && reach > 1e-3f;
            if (carried)
            {
                // (The trailing foot: the one farthest behind its hip along its way; the other one if that one just
                // stepped and the other is behind its hip too.)
                za::Array<float, 2> behind{};
                for (int leg = 2; leg < 4; leg++)
                {
                    const auto      i   = static_cast<za::SizeT>(leg - 2);
                    const int       u0  = s.chain[static_cast<za::SizeT>(leg)][0];
                    const glm::vec3 hip = worldPoint(p, u0, p.rig->bones[u0].pivot);
                    behind[i]           = -glm::dot(level(g.planted[i] - hip), g.dir);
                }
                int leg = stepAnew ? g.stepLeg : behind[0] >= behind[1] ? 2 : 3;
                if (!stepAnew && leg == g.lastLeg && behind[static_cast<za::SizeT>(5 - leg - 2)] > 0.f)
                {
                    leg = 5 - leg;
                }
                const auto i = static_cast<za::SizeT>(leg - 2);
                // (Sized anew: as far through its step as it was (`done`), the rest of it at the new pace.)
                const float done = stepAnew
                                       ? za::clamp(static_cast<float>(c.now - g.stepFrom) / za::max(g.stepTime, 0.05f), 0.f, 0.7f)
                                       : 0.f;
                float stepT = za::clamp(staggerGaitShare * 2.f * reach / speedNow, staggerGaitQuickest, staggerStepTime);
                if (g.from > 0.f)
                {
                    // (Struck again: its hip already past its planted foot at the new speed: this step down before that
                    // foot is out of its reach, however quick, and the next ones until its feet have caught up.)
                    const float left = za::max(reach - behind[1 - i], 0.f) / speedNow;
                    stepT            = za::clamp(left / (1.f - done), staggerCatchQuickest, stepT);
                }
                const float     len     = limbLength(s, p, leg);
                const glm::vec3 side    = g.stance[i] - g.dir * glm::dot(g.stance[i], g.dir);
                const glm::vec3 hipThen = level(pelvis) + vel * (stepT * (1.f - done));
                const float     ahead   = za::min(0.5f * speedNow * stepT + staggerGaitLead * len, reach);
                glm::vec3       to      = hipThen + side * (width + widen) + (vel / speedNow) * ahead;
                to                      = staggerWithinSpread(g, to, g.planted[1 - i]);
                const glm::vec3 from    = g.planted[i];
                to.z = floorAt(c, glm::vec3{to.x, to.y, from.z}, len, from.z - g.sole[i]) + g.sole[i];
                to   = offTheLip(c, from, to, staggerLipClear * len, g.sole[i]);
                // (... its way's start put where the foot goes on from where it is.)
                const float gone = smooth01(done);
                g.stepA          = stepAnew ? (glm::mix(g.stepA, g.stepB, gone) - to * gone) / (1.f - gone) : from;
                g.stepLeg        = leg;
                g.stepFrom       = c.now - static_cast<double>(done * stepT);
                g.stepTime       = stepT;
                g.stepB          = to;
            }
            // (Its feet in turn, as a walk's: the other foot than the last step's when it is near as far off; and a planted
            // foot left far from its hip steps, however its middle goes: the legs carry it, not the pin dragging them.)
            int                 best  = -1;
            float               bestD = 0.f;
            za::Array<float, 2> need{};
            for (int leg = 2; leg < 4 && !carried && !stepAnew; leg++)
            {
                const auto i = static_cast<za::SizeT>(leg - 2);
                if (!limbWhole(s, p, leg))
                {
                    continue;
                }
                const float     len    = limbLength(s, p, leg);
                const float     d      = glm::length(level(g.planted[i] - (then + g.stance[i])));
                const float     atStep = staggerStepAt * (unsteady > staggerSteady ? 0.6f : 1.f) * len;
                const glm::vec3 hip    = worldPoint(p, s.chain[i + 2][0], p.rig->bones[s.chain[i + 2][0]].pivot);
                const float fromHip = glm::length(level(g.planted[i] - hip)) / za::max(staggerReachStep * len, 1e-3f);
                need[i]             = za::max(d / za::max(atStep, 1e-3f), fromHip);
                if (vr_debug_ragdoll.value >= 3.f)
                {
                    Con_Printf(
                        "stagger: %d stepneed %.2f s leg %d: off its stance %.2f, from its hip %.2f (speed %.2f m/s, "
                        "unsteady %.0f)\n",
                        c.num,
                        t,
                        leg,
                        d / za::max(atStep, 1e-3f),
                        fromHip,
                        glm::length(vel),
                        unsteady);
                }
                // (Its feet farther apart than its spread (stancefix): the one farther from where its middle comes to
                // rest steps in under it, a sidestep's trailing foot brought in.)
                if (g.spreadMost > 1e-3f && limbWhole(s, p, 5 - leg))
                {
                    const za::SizeT o     = 1 - i;
                    const float     apart = glm::length(level(g.planted[i] - g.planted[o]));
                    const float     dO    = glm::length(level(g.planted[o] - (then + g.stance[o])));
                    if (apart > spreadStepOver * g.spreadMost && d >= dO)
                    {
                        need[i] = za::max(need[i], apart / (spreadStepOver * g.spreadMost) + 0.01f);
                    }
                }
                const float score = need[i] > 1.f ? need[i] * (leg == g.lastLeg ? 0.7f : 1.f) : 0.f;
                if (score > bestD)
                {
                    bestD = score;
                    best  = leg;
                }
            }
            if (best >= 0 && need[static_cast<za::SizeT>(best - 2)] > 1.f)
            {
                const auto      i      = static_cast<za::SizeT>(best - 2);
                const float     len    = limbLength(s, p, best);
                const glm::vec3 side   = g.stance[i] - g.dir * glm::dot(g.stance[i], g.dir);
                const glm::vec3 stance = g.stance[i] + side * (width - 1.f + widen);
                const glm::vec3 way    = level(then - level(g.planted[i] - stance));
                const float     wl     = glm::length(way);
                glm::vec3       to     = level(then + stance) + (wl > 1e-3f ? way / wl : g.dir) * (0.06f * len);
                // (Within its leg's stride of where its pelvis will be as the foot lands: past it the leg can't reach
                // and the foot would hang in the air. The stride's reach: vr_ragdoll_active_stagger_stride.)
                const glm::vec3 hipThen = level(pelvis) + vel * stepTime;
                const glm::vec3 off     = to - hipThen;
                const float     offL    = glm::length(off);
                const float most = staggerStride * za::clamp(vr_ragdoll_active_stagger_stride.value, 0.3f, 1.6f) * len;
                if (offL > most)
                {
                    to = hipThen + off * (most / offL);
                }
                // (And within its spread of its other, planted foot (stancefix): no splits.)
                if (limbWhole(s, p, 5 - best))
                {
                    to = staggerWithinSpread(g, to, g.planted[1 - i]);
                }
                // (As high over the floor there as it is here: a foot's end may lie below its sole, the ogre's 8 units.)
                const glm::vec3 from = g.planted[i];
                // (A backpedal over a ledge: its foot down on the floor, at most to the lip, never on air; its pelvis
                // goes on over its heels. One already at the lip stays.)
                const glm::vec3 flat{to.x, to.y, from.z};
                const glm::vec3 reached = g.ledge ? lastOnFloor(c, from, flat, len) : flat;
                to.x                    = reached.x;
                to.y                    = reached.y;
                // (Its end that high over the floor where it lands as it stood (its sole): not as high as the foot it
                // rose from, which may have hung a little: each step kept that, and its feet floated.)
                to.z = floorAt(c, glm::vec3{to.x, to.y, from.z}, len, from.z - g.sole[i]) + g.sole[i];
                if (!g.ledge)
                {
                    to = offTheLip(c, from, to, staggerLipClear * len, g.sole[i]);
                }
                if (!g.ledge || glm::length(level(to - from)) > 0.1f * len)
                {
                    g.stepLeg  = best;
                    g.stepFrom = c.now;
                    g.stepTime = stepTime;
                    g.stepA    = g.planted[i];
                    g.stepB    = to;
                }
            }
        }
        const float limit = za::clamp(vr_ragdoll_active_stagger_lean.value, 5.f, 80.f) *
                            (g.grabbed && c.now < g.heldUntil ? za::clamp(g.heldLean, 0.2f, 1.f) : 1.f);
        const float speed = glm::length(level(glmv(b3Body_GetLinearVelocity(p.body[0]))));
        // (Past its lean a while, not stepping, or past twice it a moment: a step may still catch it; sagging, at once.)
        g.over            = g.lean > limit && g.stepLeg < 0 ? (g.over < 0.f ? t : g.over) : -1.f;
        g.farSince        = g.lean > 2.f * limit ? (g.farSince < 0.f ? t : g.farSince) : -1.f;
        const bool tooFar = g.farSince >= 0.f && t - g.farSince >= staggerFar;
        // Beaten: it gives way once its steps are taken (or its travel is over first), as a step lands.
        // (A dying one's (deaths2): by dieBy at the latest, mid-step or not.)
        const bool gives = (g.giveAfter >= 0 && g.stepLeg < 0 && (g.steps >= g.giveAfter || t > g.time)) ||
                           (g.dying && g.dieBy > 0.f && t > g.dieBy);
        // (Over on its lean only far past its limit, or a while past it: a beaten one goes on its steps' count, a
        // steady one takes catch steps; or sagging.)
        // (stillhand: held in its place its lean alone never takes it over, the hand bears it: a grunt held by its
        // pelvis in a still hand sways to 50 degrees and back, and went over by itself in 3 takes of 26. Sagging, it
        // does.)
        const bool tips0 = g.giveAfter >= 0 ? tooFar
                                            : !inPlace && ((g.over >= 0.f && t - g.over >= staggerCatch * 3.f) || tooFar);
        // (Held by a limb (raggrab): a foot the hold lifts off the floor (a leg's yank, a lift) a moment: it has lost
        // its footing.)
        bool footUp = false;
        if (g.grabbed && c.now < g.heldUntil && limbWhole(s, p, 2) && limbWhole(s, p, 3))
        {
            const float gap = za::abs(limbEnd(s, p, 2).z - limbEnd(s, p, 3).z);
            // (foeshove4: the higher foot in a step of its own is not lifted by the hold. Held by two players, one
            // hand on its thigh and one on its pelvis, an enforcer shuffling in place (13 steps) went over at 3.65 s
            // by this rule with both hands still.)
            const int high = limbEnd(s, p, 2).z > limbEnd(s, p, 3).z ? 2 : 3;
            // (foeshove5: and only a foot the hold has lifted: the hand on that leg gone up from where it took it
            // (heldLegsUp), or its pelvis raised over where it stood (staggerHeldLift). Held by two players, one
            // still hand on its thigh and one on its pelvis, an enforcer shuffling in place went over at 3.8 s by
            // this rule, 0.2 s before its shove, the held leg's foot up in its own step's attempt: 3 runs of
            // mp_test.py foeshove in 16, and 2 in 12 with only the pelvis's rise asked for.)
            // (Raised: by half that foot's height at least. A hand that took its pelvis 3 cm over where it was holds it
            // that much up: 1.05 of its height read as a lift and it still went over, 2 runs in 10.)
            const float raised = pelvis.z - floor - g.overFloor;
            const bool  lifted = raised > staggerHeldLift * staggerHeldFootUp * g.height;
            const bool  onLeg  = (g.heldLegsUp & (1 << high)) != 0;
            footUp             = gap > staggerHeldFootUp * g.height && g.stepLeg != high && (onLeg || lifted);
            if (footUp && g.footUpSince < 0.f && (vr_debug_ragdoll.value || vr_knockdown_debug.value))
            {
                Con_Printf(
                    "stagger: %d a held foot up at %.2f s: %.1f units over the other, a hand lifts that leg %d, its "
                    "pelvis raised %.1f units (a lift from %.1f)\n",
                    c.num,
                    t,
                    gap * p.m2u,
                    onLeg ? 1 : 0,
                    raised * p.m2u,
                    staggerHeldLift * staggerHeldFootUp * g.height * p.m2u);
            }
        }
        g.footUpSince = footUp ? (g.footUpSince < 0.f ? t : g.footUpSince) : -1.f;
        const bool footLost = g.footUpSince >= 0.f && t - g.footUpSince >= staggerHeldFootTime * za::max(g.heldFirm, 1.f);
        const bool pulledOff = g.grabbed && g.yanked;
        // (foeshove4: shoving its holder off (its wind-up and its push), its lean is its push's own and a foot may
        // leave the floor with its lunge: only a pull or a yank, a sag or no floor takes it over then. Held by two
        // players an enforcer went over 0.01 s before its push landed, leaning 55 of its 22 degrees: its own lunge
        // against two hands.)
        const bool shoving = c.now < g.shoveUntil && g.shoveWeight > 0.f;
        const bool tips    = pulledOff || (!shoving && (tips0 || footLost));
        // No floor under it (backpedalled off a ledge, the top of stairs; archive/ROUND22.md, "No backpedalling on
        // air"): the floor under its pelvis vr_ragdoll_active_stagger_drop lower than where it stood, a moment: it goes
        // over, sure- footed or not (its pin would carry it on level, its feet stepping on air).
        const float drop      = za::max(vr_ragdoll_active_stagger_drop.value, 0.f) / p.m2u;
        const bool  floorGone = drop > 0.f && c.floorBelow && (below < -1e29f || pelvis.z - below > g.overFloor + drop);
        g.noFloor             = floorGone ? (g.noFloor < 0.f ? t : g.noFloor) : -1.f;
        const bool offEdge    = g.noFloor >= 0.f && t - g.noFloor >= staggerAir;
        // (Sure-footed, a parry's on level ground: never over by itself.)
        if (offEdge || (!g.sure && (gives || tips || g.sag < staggerSag)))
        {
            g.outcome = Outcome::Fell;
            g.decided = c.now;
            if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
            {
                if (offEdge)
                {
                    Con_Printf(
                        "stagger: %d no floor at %.0f %.0f %.0f: pelvis %.1f units over %s, it stood %.1f over the "
                        "floor (drop %.0f)\n",
                        c.num,
                        pelvis.x * p.m2u,
                        pelvis.y * p.m2u,
                        pelvis.z * p.m2u,
                        below < -1e29f ? 0.f : (pelvis.z - below) * p.m2u,
                        below < -1e29f ? "nothing (none within 2 m)" : "the floor",
                        g.overFloor * p.m2u,
                        drop * p.m2u);
                }
                Con_Printf(
                    "stagger: %d fell at %.2f s%s: leaning %.0f deg (at most %.0f), its pelvis at %.0f%% of its height, "
                    "%d steps, moved %.0f units (its middle %.0f along the shove from its feet, %.0f aside)\n",
                    c.num,
                    t,
                    offEdge              ? " (no floor under it)"
                    : gives              ? " (gave way)"
                    : pulledOff          ? " (pulled off its feet)"
                    : footLost           ? " (a held foot off the floor)"
                    : g.sag < staggerSag ? " (sagged)"
                                         : "",
                    g.lean,
                    limit,
                    g.sag * 100.f,
                    g.steps,
                    glm::length(level(pelvis - g.pelvis0)) * p.m2u,
                    glm::dot(level(com - support), g.dir) * p.m2u,
                    glm::dot(level(com - support), glm::cross(up, g.dir)) * p.m2u);
                staggerGaitLine(g, s, p, c.num);
            }
            if (g.dying)
            {
                // (Dying: his death's collapse, no knockdown's fall: his legs give where his steps left him.)
                staggerDies(s, p, c, t, offEdge ? "no floor under him" : gives ? "his steps taken" : "tipped over");
                return false;
            }
            beginFall(s, p, g.dir, 0u, 0.f, false, c.now);
            return false;
        }
        // (A parry's: at its time, as the old pose's stagger was, however it stands. Else its carry near over (its pin's
        // anchor easing out: the last of it a glide), not mid-step, steady and slow (vr_ragdoll_active_stagger_settle),
        // or vr_ragdoll_active_stagger_settle_time past its carry however it moves: handed back then, no wait for it to
        // stand still (it froze, floating, a moment at its end).)
        // (An elite's pace (over 1): it catches itself sooner, less settled: its lean and speed allowed that much more,
        // not waiting for its step to end (the hand-back's blend takes it), its settle time that much shorter. Measured:
        // its shorter carry stopped leaves it leaning 15-20 degrees, stepping on, past an ordinary one's settle.)
        const bool  quick      = g.pace > 1.f;
        const float settle     = za::max(vr_ragdoll_active_stagger_settle.value, 0.f) * g.pace;
        const float settleMost = za::clamp(vr_ragdoll_active_stagger_settle_time.value, 0.f, staggerMost) / g.pace;
        const bool  settled    = staggerShare(g, t) >= staggerSettleShare && (g.stepLeg < 0 || quick) &&
                                 g.lean < staggerSteady * g.pace && speed < settle;
        // (A limb grab's (raggrab): never while a hand holds it; let go, by its own steadiness or at its recoverAt.)
        const bool held = g.grabbed && c.now < g.heldUntil;
        // A beaten stagger gives way when its next step lands or its travel ends. An elite's
        // short carry or a loaded stagger without travel can settle before that happens.
        const bool ready = !held && (g.recoverAt > 0.f ? t >= g.recoverAt
                                                       : g.giveAfter < 0 && (settled || t > g.time + settleMost));
        // (A two-handed gun's off hand going back for its grip (staggerGrip): handed back once it is on the grip, or
        // staggerGripWait past when it would have been: not with the hand still reaching (offhandreach).)
        g.readyAt           = ready ? (g.readyAt < 0.f ? t : g.readyAt) : -1.f;
        const bool reaching = g.recoverAt <= 0.f && g.gripSeen && g.gripHeld && g.gripBack >= 0.f &&
                              (g.gripFrames == 0 || g.gripErrLast > staggerGripOn);
        // (Its hand still far off the grip when its wait is up (stancefix: its narrower steps leave it standing
        // otherwise than the place it picked for the gun as it went back for it): the gun's place picked again from
        // where it stands now, once, and the hand's wait goes on to staggerGripWaitSway, or while its torso still
        // sways.)
        if (reaching && g.readyAt >= 0.f && t > g.readyAt + staggerGripWait && !g.gripRepicked &&
            g.gripErrLast > staggerGripFar)
        {
            g.gripRepicked = true;
            g.gripPlaced   = false;
            g.gripShift    = glm::vec3{0.f};
        }
        const float sway = glm::length(glmv(b3Body_GetAngularVelocity(p.body[chestOf(p)])));
        const float wait = g.gripRepicked || sway > staggerGripSway ? staggerGripWaitSway : staggerGripWait;
        const bool  due  = ready && (!reaching || t > g.readyAt + wait);
        if (due && !g.dying) // (a dying one never recovers: it gives way above)
        {
            g.outcome = Outcome::Recovered;
            g.decided = c.now;
            if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
            {
                Con_Printf(
                    "stagger: %d recovered at %.2f s: leaning %.0f deg (at most %.0f), its pelvis at least %.0f%% of its "
                    "height, %d steps, moved %.0f units\n",
                    c.num,
                    t,
                    g.lean,
                    g.leanMost,
                    g.sag * 100.f,
                    g.steps,
                    glm::length(level(pelvis - g.pelvis0)) * p.m2u);
                staggerGaitLine(g, s, p, c.num);
            }
        }
    }
    return true;
}

// (foeshove2) A held one shoving its holder off now (Stagger::shoveUntil, renewed by box3d ragdollLimbShove), and how
// far round from its facing its push goes at most (rad).
constexpr float shoveOffArc    = 1.2f;
constexpr float shoveOffAside  = 0.3f;  // (a hand's change sideways or up at most, of its arm's length)
constexpr float shoveOffSettle = 0.08f; // s: its body's place with the push (Stagger::shoveOffset) eased out after it
// (foeshove6) Shoving, it plants itself: its pin (drivePin) and its upright turn (staggerKeepUpright) this many times
// firmer more, by the shove's weight. Its pin eased for the hold drew its pelvis back 2.4 of the wind-up's 7.6 units
// in the first 0.25 s and its torso 4 of 15 degrees: nothing to see until the last 0.2 s before the push.
constexpr float    shoveOffFirm     = 2.f;
constexpr float    shoveOffBackMost = 0.2f; // m: its body drawn back for the wind-up at most (staggerArms)
[[nodiscard]] bool staggerShoving(const Stagger& g, const Context& c)
{
    return g.outcome == Outcome::Going && !g.dying && !g.tug && c.now < g.shoveUntil && g.shoveWeight > 0.f;
}
[[nodiscard]] float staggerShoveFirm(const Stagger& g, const Context& c)
{
    return staggerShoving(g, c) ? 1.f + shoveOffFirm * za::clamp(g.shoveWeight, 0.f, 1.f) : 1.f;
}

// Kept upright (as steady as its balance: the shove's pitch of its pelvis worked off), towards its stance.
void staggerKeepUpright(StaggerWork& w, State& s, const Parts& p, const Context& c, const ClipPose& pose)
{
    Stagger& g = *w.g;
    if (pose.valid)
    {
        // (A tug's lean and turn on it: staggerTugSway.)
        turnWhole(p,
                  c,
                  glm::normalize(g.shoveTurn * g.tugTurn * s.turn * pose.rot[0]), // (a shove-off's too: staggerArms)
                  staggerUpright * (0.5f + 0.5f * g.balance) * s.base * staggerShoveFirm(g, c),
                  staggerUprightMost,
                  1.f);
    }
}

// A smooth noise in about -1..1 at about `hz` (three sines out of step; `seed` sets them apart).
[[nodiscard]] float tugNoise(float t, float hz, float seed)
{
    const float a = 2.f * 3.14159265f * hz * t;
    return 0.55f * za::sin(a + seed) + 0.3f * za::sin(2.31f * a + 1.7f * seed) + 0.15f * za::sin(4.13f * a + 2.9f * seed);
}

// Its body in a tug (vr_agrunt_tug_sway): leant back away from the holding hand and its holding shoulder turned back,
// both by the pull's share of its break force (eased), rocking a little with the struggle: a turn of its upright
// (staggerKeepUpright's turn of the whole body about its pelvis, its feet planted). Not its spine's joints: its arms'
// pull on your hold bends its spine forward to their limits, and a lean there never showed.
void staggerTugSway(StaggerWork& w, const Context& c, float t)
{
    Stagger&    g    = *w.g;
    const float step = c.dt / tugEase;
    g.tugMix         = g.tug ? za::min(1.f, g.tugMix + step) : za::max(0.f, g.tugMix - step);
    g.tugPullEased += (za::clamp(g.tugPull, 0.f, 2.f) - g.tugPullEased) * (1.f - za::exp(-c.dt / tugPullEase));
    const float sway = za::clamp(vr_agrunt_tug_sway.value, 0.f, 3.f) * smooth01(g.tugMix);
    g.tugTurn        = glm::quat{1.f, 0.f, 0.f, 0.f};
    if (sway <= 0.f)
    {
        return;
    }
    const float seed   = static_cast<float>(c.num % 17);
    const float k      = g.tugPullEased;
    const float lean   = sway * (tugLean * k + tugRock * (0.7f * za::sin(2.f * 3.14159265f * tugRockHz * t + seed) +
                                                          0.3f * za::sin(2.f * 3.14159265f * 2.3f * tugRockHz * t)));
    const float side   = g.tugArm == 0 ? 1.f : g.tugArm == 1 ? -1.f : 0.f; // (Limb 0 the left arm: back is a turn left)
    const float twist  = sway * (tugTwist * k * side +
                                 0.5f * tugRock * za::sin(2.f * 3.14159265f * 0.7f * tugRockHz * t + 1.f + seed));
    const glm::vec3 up = w.up;
    const glm::vec3 way      = glm::length(level(g.tugWay)) > 1e-3f ? glm::normalize(level(g.tugWay)) : -g.dir;
    const glm::vec3 leanAxis = glm::cross(way, up); // (a turn about it takes its top away from your hand)
    g.tugTurn                = glm::angleAxis(twist, up) * glm::angleAxis(lean, leanAxis);
    if (vr_knockdown_debug.value >= 2 && static_cast<int>(t * 4.f) != static_cast<int>((t - c.dt) * 4.f))
    {
        Con_Printf("tug: %d its body: eased in %.2f, pull %.2f (eased %.2f): lean back %.1f deg, turn %.1f deg\n",
                   c.num,
                   g.tugMix,
                   g.tugPull,
                   k,
                   lean * 57.3f,
                   twist * 57.3f);
    }
}

// The arms thrown out to its sides against the shove and wheeling (its balance's), each at its own pace (not a
// mirror's), flapping a little; the more the less steady it is.
void staggerArms(StaggerWork& w, State& s, const Parts& p, const Context& c, float t)
{
    Stagger& g = *w.g;
    // (foeshove5: its body's place with a shove-off's push, eased out once the shove is over, a dying one's too.)
    const bool shoving = staggerShoving(g, c);
    if (!shoving)
    {
        g.shoveOffset *= za::exp(-c.dt / shoveOffSettle);
        g.shoveOn = false;
    }
    if (g.dying)
    {
        return; // (a dying one's arms are his death's: vr_ragactive_death.cpp's flail, a burning one's, a poisoned one's)
    }
    glm::vec3&      up    = w.up;
    const glm::vec3 ahead = -g.dir;
    const glm::vec3 left  = s.turn * glm::vec3{0.f, 1.f, 0.f};
    // (foeshove2: shoving its holder off. The push's way: level, towards the holder, no further round than
    // shoveOffArc from its facing (its arms don't reach behind it); its upright turned by the keys' torso about it.)
    glm::vec3 pushWay = s.turn * glm::vec3{1.f, 0.f, 0.f};
    g.shoveTurn       = glm::quat{1.f, 0.f, 0.f, 0.f};
    if (shoving)
    {
        const glm::vec3 face0 = level(bodyRot(p, 0) * glm::vec3{1.f, 0.f, 0.f});
        const glm::vec3 face  = glm::length(face0) > 1e-3f ? glm::normalize(face0) : pushWay;
        const glm::vec3 to0   = level(g.shoveAt - glmv(b3Body_GetPosition(p.body[0])));
        const glm::vec3 to    = glm::length(to0) > 1e-3f ? glm::normalize(to0) : face;
        const float     off   = za::atan2(glm::dot(glm::cross(face, to), up), glm::dot(face, to));
        pushWay               = glm::angleAxis(za::clamp(off, -shoveOffArc, shoveOffArc), up) * face;
        g.shoveTurn           = glm::angleAxis(g.shoveYaw * g.shoveWeight, up) *
                                glm::angleAxis(g.shovePitch * g.shoveWeight, glm::cross(up, pushWay));
        // (foeshove5: its whole body with the push: its pelvis's pin drawn back and let down through the wind-up,
        // thrown in with the push (driveReaches' pin offset). An armed grunt's arms stay about its gun and the
        // pushing one is behind its body from the side: its arms alone did not show.)
        if (!g.shoveOn)
        {
            g.shoveOn    = true;
            g.shoveBegan = t;
            g.shoveFrom  = glmv(b3Body_GetPosition(p.body[0])) - g.shoveOffset;
        }
        // (Drawn back shoveOffBackMost m at most: a hold slips past 30 cm (ragdoll grabs' slip), and a mini boss by
        // its own height drew itself 56 cm off the hand: slipped, no shove.)
        const float along = za::max(g.shoveLunge * g.height, -shoveOffBackMost);
        g.shoveOffset     = (pushWay * along - up * (g.shoveSink * g.height)) * g.shoveWeight;
    }
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm))
        {
            r.weight = 0.f;
            continue;
        }
        const int       u        = s.chain[static_cast<za::SizeT>(arm)][0];
        const float     len      = limbLength(s, p, arm);
        const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
        if (s.quadruped)
        {
            // A dog's forepaws reach for the ground below its shoulders. A hind step
            // lifts the diagonal forepaw with it. Leave a paw in the player's hand free.
            const bool held = c.now < g.heldUntil && (g.heldLegs & (1 << arm));
            r.weight        = held ? 0.f : staggerPlant;
            r.goal          = shoulder;
            r.goal.z        = floorAt(c, shoulder, len, shoulder.z - len);
            if (g.stepLeg == 3 - arm && !held)
            {
                const float u = za::clamp(static_cast<float>(c.now - g.stepFrom) / za::max(g.stepTime, 0.05f), 0.f, 1.f);
                r.goal.z += za::clamp(vr_ragdoll_active_stagger_lift.value, 0.f, 0.6f) * len * za::sin(3.14159265f * u);
                r.weight = 1.f;
            }
            continue;
        }
        if (shoving)
        {
            // (foeshove3: the arm a hand holds doesn't push: the free arm pushes; the held one is let go of by the
            // push. foeshove6: nor the arm whose gun the hand holds (Stagger::armHeldAt: the gun's piece rides on that
            // forearm or hand): pulling its hand in for the wind-up with the gun fast in the grip, it pulled its body
            // towards the holder and kept it from drawing back. The elbow 3 units apart was neither's: an armed
            // grunt's left gun against its own upper arm, box3d gunMeets.)
            const double lastHeld = g.armHeldAt[static_cast<za::SizeT>(arm)];
            const bool   heldArm  = lastHeld >= 0.0 && c.now - lastHeld < 0.2;
            if (heldArm)
            {
                r.weight = 0.f;
                continue;
            }
            // (Each hand from a guard before its chest, low and a little inward, by the key's change there; never
            // past its arm's reach.)
            const glm::vec3 side = glm::cross(up, pushWay);
            // (A key's change is from its stance's hand place, not this guard: sideways and up it counts for no
            // more than shoveOffAside of the arm, so the push stays a push.)
            const glm::vec3 d0    = g.shoveHand[static_cast<za::SizeT>(arm)] * (g.shoveByArm ? len : 1.f);
            const float     aside = shoveOffAside * len;
            const glm::vec3 d{d0.x, za::clamp(d0.y, -aside, aside), za::clamp(d0.z, -aside, aside)};
            const glm::vec3 guard = shoulder + pushWay * (0.35f * len) - up * (0.15f * len) +
                                    side * ((arm == 0 ? -0.1f : 0.1f) * len);
            const glm::vec3 want  = guard + pushWay * d.x + side * d.y + up * d.z - shoulder;
            const float     far   = glm::length(want);
            r.goal                = shoulder + (far > 0.97f * len ? want * (0.97f * len / far) : want);
            r.weight              = za::clamp(g.shoveWeight, 0.f, 1.f);
            r.strength            = za::clamp(g.shoveStrength, 0.f, 3.f);
            if (vr_knockdown_debug.value >= 3)
            {
                // (vr_knockdown_debug 3: the shove's pose each frame, units and degrees: its pelvis from where the
                // shove began along the push and up (its pin's change), its torso's pitch towards its holder (wanted:
                // the push's own), this free arm's hand ahead of its shoulder and over it (wanted).)
                const glm::vec3 pelvisAt = glmv(b3Body_GetPosition(p.body[0]));
                const glm::vec3 torso    = glmv(b3Body_GetWorldCenter(p.body[chestOf(p)])) - pelvisAt;
                const glm::vec3 moved    = (pelvisAt - g.shoveFrom) * p.m2u;
                const glm::vec3 hand     = (limbEnd(s, p, arm) - shoulder) * p.m2u;
                const glm::vec3 goal     = (r.goal - shoulder) * p.m2u;
                Con_Printf(
                    "shovepose: %d s %.3f weight %.2f body %.1f along (pin %.1f) %.1f up (pin %.1f) torso %.0f deg "
                    "(push %.0f) arm %d hand %.1f ahead (wanted %.1f) %.1f up (wanted %.1f) lean %.0f\n",
                    c.num,
                    t - g.shoveBegan,
                    g.shoveWeight,
                    glm::dot(moved, pushWay),
                    glm::dot(g.shoveOffset, pushWay) * p.m2u,
                    moved.z,
                    g.shoveOffset.z * p.m2u,
                    glm::degrees(za::atan2(glm::dot(torso, pushWay), za::max(torso.z, 1e-3f))),
                    glm::degrees(g.shovePitch * g.shoveWeight),
                    arm,
                    glm::dot(hand, pushWay),
                    glm::dot(goal, pushWay),
                    hand.z,
                    goal.z,
                    g.lean);
            }
            continue;
        }
        if (g.tug)
        {
            // (A tug over its weapon: the arm whose hand holds it pulls it in low before its chest, towards its middle;
            // the other hand reaches for the same hand, both on the weapon. No wheeling: it stands its ground.)
            const bool      holds = arm == g.tugArm;
            const glm::vec3 held  = g.tugArm >= 0 && limbWhole(s, p, g.tugArm) ? limbEnd(s, p, g.tugArm)
                                                                               : shoulder + ahead * (0.5f * len);
            r.goal = holds ? shoulder + ahead * (0.3f * len) - up * (0.3f * len) + left * ((arm == 0 ? -0.25f : 0.25f) * len)
                           : held;
            // (Its free hand flailing about the weapon, out to its side a little: vr_agrunt_tug_flail, eased in.)
            const float flail = holds || g.tugArm < 0
                                    ? 0.f
                                    : za::clamp(vr_agrunt_tug_flail.value, 0.f, 3.f) * smooth01(g.tugMix);
            if (flail > 0.f)
            {
                const float     seed = static_cast<float>(c.num % 13) + 3.f * static_cast<float>(arm);
                const glm::vec3 out  = left * (arm == 0 ? 1.f : -1.f);
                r.goal += (out * (0.35f + 0.65f * tugNoise(t, tugFlailHz, seed)) +
                           up * tugNoise(t, 0.8f * tugFlailHz, seed + 5.f) +
                           ahead * (0.5f * tugNoise(t, 1.3f * tugFlailHz, seed + 11.f))) *
                          (tugFlail * flail * len);
            }
            r.weight   = holds ? 1.f : 0.7f;
            r.strength = za::clamp(g.tugStrength * (holds ? 1.f : 0.7f), 0.f, 3.f);
            continue;
        }
        if (vr_raggoals.value > 0.f)
        {
            r.weight = 0.f; // (its free arms as goals: staggerBalance)
            continue;
        }
        const float     flail = za::clamp(vr_ragdoll_active_stagger_arms.value, 0.f, 2.f);
        const glm::vec3 side  = left * (arm == 0 ? 1.f : -1.f);
        const float     a = 2.f * 3.14159265f * staggerWheel * (arm == 0 ? 1.f : 1.27f) * t + (arm == 0 ? 0.f : 2.1f);
        r.goal = shoulder + side * (0.55f * len) + ahead * (0.3f * len) + up * (0.05f * len) +
                 ((ahead * za::cos(a) + up * za::sin(a)) * (0.3f * len) + side * (0.12f * len * za::sin(2.f * a))) * flail;
        r.weight   = smooth01(t / 0.1f) * (0.55f + 0.35f * (1.f - g.balance)) * za::min(flail, 1.f);
        r.strength = 0.8f;
    }
}

// A part's point `at` (world) moving now (its body's motion and turn), and the body's motion set so that point moves at
// `want` (its turn kept): a foot's end held or carried, not its shin's middle (the shin turning about the ankle as the
// hip passes over it slid the end).
[[nodiscard]] glm::vec3 endVelocity(const Parts& p, int b, const glm::vec3& at)
{
    const glm::vec3 w = glmv(b3Body_GetAngularVelocity(p.body[b]));
    return glmv(b3Body_GetLinearVelocity(p.body[b])) + glm::cross(w, at - glmv(b3Body_GetWorldCenter(p.body[b])));
}

void setEndVelocity(const Parts& p, int b, const glm::vec3& at, const glm::vec3& want)
{
    const glm::vec3 w = glmv(b3Body_GetAngularVelocity(p.body[b]));
    b3Body_SetLinearVelocity(p.body[b], b3v(want - glm::cross(w, at - glmv(b3Body_GetWorldCenter(p.body[b])))));
}

// The feet: planted, or the one stepping lifted along its way.
void staggerFeet(StaggerWork& w, State& s, const Parts& p, const Context& c)
{
    Stagger&   g  = *w.g;
    glm::vec3& up = w.up;
    for (int leg = 2; leg < 4; leg++)
    {
        Reach&     r = s.reach[static_cast<za::SizeT>(leg)];
        const auto i = static_cast<za::SizeT>(leg - 2);
        if (!limbWhole(s, p, leg))
        {
            r.weight = 0.f;
            continue;
        }
        // (A foot not stepping reaches, staggerPlant, to where it was put down: its knee bends as its pin lets its hip
        // down (staggerDip), and the foot holds its place against the pin's carry rather than gliding; the clip's
        // straight legs alone had it on stilts. Out of its leg's reach the reach is a straight leg, as the clip's.)
        // (Bearing it (staggerbal): a planted leg's reach from where its hip should be, Stagger::hipAt, at the stance's
        // strength (vr_ragdoll_active_stagger_legs) and nearly all of its reach: its knee straightens against a sag.)
        // (Not in a tug over its weapon: it stands its ground as it did, its grip's break force measured so.)
        const float bear = g.tug ? 0.f : za::clamp(vr_ragdoll_active_stagger_legs.value, 0.f, 3.f);
        g.hipSet[i]      = false;
        r.weight         = leg == g.stepLeg ? 1.f : bear > 0.f ? staggerBearReach : staggerPlant;
        r.strength       = za::max(1.f, bear);
        g.planted[i]     = leg == g.stepLeg ? g.planted[i] : limbEnd(s, p, leg);
        r.goal           = g.footAt[i];
        if (leg != g.stepLeg && bear > 0.f)
        {
            const int       u0  = s.chain[static_cast<za::SizeT>(leg)][0];
            const glm::vec3 hip = worldPoint(p, u0, p.rig->bones[u0].pivot);
            // (Over the lower stance as its pin follows it (rise): a foot still on a lip's top bends its knee, not
            // pushing its hips back up over the top against the pin. Only past a lip's height: lowered by every small
            // difference of its feet's heights, its stance gave in a tug over its weapon (agrunt 92).)
            const float lowZ  = g.feetZ0 + g.rise;
            const float lip   = staggerLipHeight * limbLength(s, p, leg);
            const float footZ = g.footAt[i].z - lowZ > lip && g.rise < -lip ? lowZ : g.footAt[i].z;
            g.hipAt[i]        = glm::vec3{hip.x, hip.y, footZ + g.hipOver[i] - w.dip - g.drop};
            g.hipSet[i]       = true;
        }
        // (Not the leg a hand holds (raggrab), nor any while both hands hold its torso: its foot anchored down onto
        // the floor, a leg's yank or a lift could never take it off.)
        if (leg != g.stepLeg && !(g.grabbed && c.now < g.heldUntil &&
                                  (((g.heldLegs & (1 << leg)) != 0 && g.heldFirm < staggerFirmFeet) || g.heldTorso)))
        {
            // (Its foot held where it was put down, its level motion worked off, while it is down and its leg reaches
            // it: the pin's carry swings the leg out over it till it steps (staggerReachStep), no glide. Past its
            // leg's reach, or lifted, it slides as before.)
            const int       lo  = s.chain[static_cast<za::SizeT>(leg)][1];
            const int       up0 = s.chain[static_cast<za::SizeT>(leg)][0];
            const float     len = limbLength(s, p, leg);
            const glm::vec3 hip = worldPoint(p, up0, p.rig->bones[up0].pivot);
            const glm::vec3 end = limbEnd(s, p, leg);
            // (A backpedal over a ledge: not one its hip has left behind: it would hold its pelvis back and sit it down.)
            const bool left = g.ledge && glm::dot(level(end - hip), g.dir) < -staggerLeftBehind * len;
            if (!left && bear > 0.f)
            {
                // (Anchored (staggerbal): the foot pulled back onto where it was put down, level and down onto the
                // floor (never pushed into it), until it lifts to step: its hip passes over it, the foot is not dragged
                // after its hip. The gait's steps come before its hip passes out of its reach.)
                const glm::vec3 v    = endVelocity(p, lo, end);
                const glm::vec3 back = (g.footAt[i] - end) / staggerAnchorTime;
                glm::vec3       want = level(back);
                const float     wl   = glm::length(want);
                want                 = wl > staggerAnchorMost ? want * (staggerAnchorMost / wl) : want;
                // (Down onto the floor: its lowest point over the floor under it (its shapes' box), never into it.)
                const float floorZ = c.floorBelow ? c.floorBelow(end + glm::vec3{0.f, 0.f, 0.5f * len}, 2.f * len) : -1e30f;
                const float lift = floorZ > -1e29f ? b3Body_ComputeAABB(p.body[lo]).lowerBound.z - floorZ : 0.f;
                want.z = lift > staggerAnchorSkin ? za::min(v.z, za::max(-lift / staggerAnchorTime, -staggerAnchorMost))
                                                  : v.z;
                setEndVelocity(p, lo, end, want);
            }
            else if (!left && glm::length(g.footAt[i] - hip) < staggerHoldReach * len && end.z - g.footAt[i].z < 0.08f * len)
            {
                const glm::vec3 v = glmv(b3Body_GetLinearVelocity(p.body[lo]));
                const float     k = 1.f - za::exp(-c.dt / staggerHoldTime);
                b3Body_SetLinearVelocity(p.body[lo], b3v(v - level(v) * k));
            }
        }
        if (leg == g.stepLeg)
        {
            const float len = limbLength(s, p, leg);
            const float u   = za::clamp(static_cast<float>(c.now - g.stepFrom) / za::max(g.stepTime, 0.05f), 0.f, 1.f);
            // (Lifted early and set down late: the knee up through the step, the foot planted at its end.)
            const float lift = za::clamp(vr_ragdoll_active_stagger_lift.value, 0.f, 0.6f);
            // (Its way's point kept within its stride of where its hip is now (staggerbal): bound for a point out of
            // its reach, the leg went straight at it, its foot dragged low along the floor and never lifted.)
            const int       uh   = s.chain[static_cast<za::SizeT>(leg)][0];
            const glm::vec3 hipN = worldPoint(p, uh, p.rig->bones[uh].pivot);
            const float     most = staggerStride * za::clamp(vr_ragdoll_active_stagger_stride.value, 0.3f, 1.6f) * len;
            // (Highest a little before mid-swing: a quick step's rise is slower than the legs could follow at its start.)
            const auto wayAt = [&](float k)
            {
                glm::vec3       at  = glm::mix(g.stepA, g.stepB, smooth01(k));
                const glm::vec3 off = level(at - hipN);
                if (glm::length(off) > most)
                {
                    at += off * (most / glm::length(off)) - off;
                }
                return at + up * (lift * len * za::sin(3.14159265f * 0.5f * (k + za::sqrt(k))));
            };
            r.goal = wayAt(u);
            if (bear > 0.f && u < 1.f)
            {
                // (Its foot carried along its way (staggerbal): the way's own speed and a pull back onto it; the
                // leg's joints alone lagged a quick step, its foot landing short and low.)
                const int       lo   = s.chain[static_cast<za::SizeT>(leg)][1];
                const float     du   = c.dt / za::max(g.stepTime, 0.05f);
                const glm::vec3 next = wayAt(za::min(u + du, 1.f));
                glm::vec3 want = (next - r.goal) / za::max(c.dt, 1e-4f) + (r.goal - limbEnd(s, p, leg)) / staggerSwingTime;
                const float wl = glm::length(want);
                want           = wl > staggerSwingMost ? want * (staggerSwingMost / wl) : want;
                setEndVelocity(p, lo, limbEnd(s, p, leg), want);
            }
            // (A step down a lip whose foot is still over the floor below as its time is up: held on its way down a
            // little longer (staggerLandWait), as its pin lets its hips down, not put down hanging there.)
            bool hangs = false;
            if (u >= 1.f && bear > 0.f && c.floorBelow && c.now - g.stepFrom < g.stepTime + staggerLandWait)
            {
                const int       lo  = s.chain[static_cast<za::SizeT>(leg)][1];
                const glm::vec3 end = limbEnd(s, p, leg);
                const float     f   = c.floorBelow(end + glm::vec3{0.f, 0.f, 0.5f * len}, 2.f * len);
                const float     gap = f > -1e29f ? b3Body_ComputeAABB(p.body[lo]).lowerBound.z - f : 0.f;
                hangs               = gap > staggerLandHang * len;
                if (hangs)
                {
                    setEndVelocity(p, lo, end, glm::vec3{0.f, 0.f, -za::min(gap / staggerSwingTime, staggerSwingMost)});
                }
            }
            if (u >= 1.f && !hangs)
            {
                // (Put down where it got to, on the floor there (its sole over it), not where it was bound: a foot
                // short of its step's end held a planted reach it could not make, its leg straight out, the foot
                // hanging off the floor and sliding (staggerbal: the floating, the glide).)
                const glm::vec3 end  = limbEnd(s, p, leg);
                const glm::vec3 near = glm::length(level(end - g.stepB)) < staggerLandNear * len
                                           ? g.stepB
                                           : glm::vec3{end.x, end.y, g.stepB.z};
                // (Its floor looked for from over its foot as well as its step's end: a step bound down a lip that
                // landed short, on its top, looked from under the top, found the floor below it: that foot then
                // "planted" in the air and its pin let down onto a stance it could not reach (the step's gap).)
                const glm::vec3 from{near.x, near.y, za::max(near.z, end.z)};
                g.footAt[i] = glm::vec3{near.x, near.y, floorAt(c, from, 0.5f * len, g.stepB.z - g.sole[i]) + g.sole[i]};
                g.stepB   = g.footAt[i];
                g.lastLeg = leg;
                {
                    // (Its feet apart aside of its way as it lands: the gait line's width.)
                    const glm::vec3 aside{-g.dir.y, g.dir.x, 0.f};
                    const float     w = za::abs(glm::dot(g.footAt[0] - g.footAt[1], aside));
                    g.widthSum += w;
                    g.widthMost = za::max(g.widthMost, w);
                    g.widthN++;
                }
                if (bear > 0.f)
                {
                    // (Stopped as it lands: carried on along its way a frame more, it slid off its spot.)
                    const int       lo = s.chain[static_cast<za::SizeT>(leg)][1];
                    const glm::vec3 v  = endVelocity(p, lo, end);
                    setEndVelocity(p, lo, end, glm::vec3{0.f, 0.f, za::min(v.z, 0.f)});
                }
                g.strideSum += glm::length(level(limbEnd(s, p, leg) - g.stepA));
                g.liftSum += g.stepLift;
                g.liftMost   = za::max(g.liftMost, g.stepLift);
                g.stepLift   = 0.f;
                g.planted[i] = g.stepB;
                g.stepLeg    = -1;
                g.steps++;
            }
        }
    }
}

// Its feet on the floor (staggerbal): its pin following the floor's rise under its planted feet (stairs, a slope:
// carried level, it hung over a floor going down and was dragged into one going up), and the planted foot's gap over
// the floor measured (the gait line's "gap").
void staggerGround(StaggerWork& w, State& s, const Parts& p, const Context& c)
{
    Stagger& g     = *w.g;
    float    feetZ = 1e30f, gap = 1e30f, drop = 1e30f;
    int      feet = 0;
    for (int leg = 2; leg < 4; leg++)
    {
        const auto i = static_cast<za::SizeT>(leg - 2);
        if (!limbWhole(s, p, leg))
        {
            continue;
        }
        feetZ = za::min(feetZ, g.footAt[i].z); // (the lower foot: a foot stepped down a stair lets it down, its other knee bends)
        if (leg == g.stepLeg && g.footAt[i].z - g.stepB.z > staggerLipHeight * limbLength(s, p, leg))
        {
            // (A step down a lip: its pin let down with the step, by its end there as it lands, not after: put down past
            // the lip with its hips still over the top, the foot hung over the floor below (staggerbal, the step's gap).)
            const float u = za::clamp(static_cast<float>(c.now - g.stepFrom) / za::max(g.stepTime, 0.05f), 0.f, 1.f);
            feetZ         = za::min(feetZ, glm::mix(g.footAt[i].z, g.stepB.z, smooth01(za::min(1.f, 2.f * u))));
        }
        feet++;
        const float len = limbLength(s, p, leg);
        if (leg != g.stepLeg)
        {
            // (How high its hip can be over this planted foot, the foot that far off level: its leg nearly straight.)
            const int       u0    = s.chain[static_cast<za::SizeT>(leg)][0];
            const glm::vec3 hip   = worldPoint(p, u0, p.rig->bones[u0].pivot);
            const float     off   = glm::length(level(g.footAt[i] - hip));
            const float     reach = staggerBearReach * len;
            const float     can   = za::sqrt(za::max(reach * reach - off * off, 0.25f * len * len));
            drop                  = za::min(drop, za::max(g.hipOver[i] - w.dip - can, 0.f));
        }
        if (leg != g.stepLeg && c.floorBelow)
        {
            const glm::vec3 end = limbEnd(s, p, leg);
            const float     f   = c.floorBelow(end + glm::vec3{0.f, 0.f, 0.5f * len}, 2.f * len);
            // (Its foot's lowest point (the lower leg's shapes) over the floor under its end: what touches the floor.)
            const int lo = s.chain[static_cast<za::SizeT>(leg)][1];
            gap          = f > -1e29f ? za::min(gap, b3Body_ComputeAABB(p.body[lo]).lowerBound.z - f) : gap;
        }
    }
    const float riseTo = feet > 0 ? feetZ - g.feetZ0 : g.rise;
    g.rise += (riseTo - g.rise) * (1.f - za::exp(-c.dt / staggerRiseTime));
    // (Its pin let down as far as its best-placed planted leg needs to reach its foot: a wide stride lowers its hips,
    // no hanging from its pin with its feet off the floor. Not lower than staggerDropMost of its height.)
    const float dropTo = drop < 1e29f && !g.tug && vr_ragdoll_active_stagger_legs.value > 0.f
                             ? za::min(drop, staggerDropMost * g.height)
                             : 0.f;
    g.drop += (dropTo - g.drop) * (1.f - za::exp(-c.dt / staggerDropTime));
    if (g.outcome == Outcome::Going && gap < 1e29f)
    {
        const float up = za::max(gap, 0.f);
        g.gapSum += up;
        g.gapMost = za::max(g.gapMost, up);
        g.gapFrames++;
    }
}

// A two-handed gun's off hand (Context::secondGrip, vr_ragdoll_active_stagger_regrip): the arm not holding it (-1: no
// such gun, or either arm cut), letting go over the regrip's unsteadiness plus staggerGripLoose, regripping under it;
// noted for the gait line.
int staggerGrip(Stagger& g, const State& s, const Parts& p, const Context& c, float t)
{
    const float steady = vr_ragdoll_active_stagger_regrip.value;
    if (!c.secondGrip || c.gunPart < 0 || steady <= 0.f)
    {
        return -1;
    }
    int gunArm = -1;
    for (int arm = 0; arm < 2; arm++)
    {
        const auto ch = s.chain[static_cast<za::SizeT>(arm)];
        if (ch[1] >= 0 && (c.gunPart == ch[1] || c.gunPart == ch[0] || p.rig->bones[c.gunPart].parent == ch[1]))
        {
            gunArm = arm;
        }
    }
    const int offArm = 1 - gunArm;
    if (gunArm < 0 || !limbWhole(s, p, gunArm) || !limbWhole(s, p, offArm))
    {
        return -1;
    }
    g.gripSeen = true;
    if (vr_knockdown_debug.value >= 3)
    {
        Con_Printf("gripstate: %d t %.2f held %d back %.2f unsteady %.2f lean %.1f steps %d leg %d give %d share %.2f ready %.2f\n",
                   c.num,
                   t,
                   g.gripHeld ? 1 : 0,
                   g.gripBack,
                   g.unsteady,
                   g.lean,
                   g.steps,
                   g.stepLeg,
                   g.giveAfter,
                   staggerShare(g, t),
                   g.readyAt);
    }
    // (Its backpedal's steps taken, not beaten: it goes back for the grip as soon as it is within the let-go margin, and
    // holds on from then; ready to recover (only its hand to wait for: staggerGripWait), it holds on too: a regrip's
    // own carry tips it a little (the grunt's lean 19 -> 35 degrees as it brings its gun in) and it let go again.)
    const bool stepsDone = g.giveAfter < 0 && g.steps >= g.stepsMost;
    const bool holdOn    = stepsDone || g.readyAt >= 0.f;
    if (g.gripHeld && !holdOn && g.unsteady > steady + staggerGripLoose)
    {
        g.gripHeld = false;
        g.gripOff  = g.gripOff < 0.f ? t : g.gripOff;
        g.gripBack = -1.f;
    }
    else if (!g.gripHeld && g.unsteady < steady + (holdOn ? staggerGripLoose : 0.f))
    {
        g.gripHeld   = true;
        g.gripBack   = t;
        g.gripShift  = glm::vec3{0.f};
        g.gripPlaced = false;
    }
    if (g.gripHeld && g.gripBack >= 0.f && t > g.gripBack + staggerGripSettle)
    {
        const float err = glm::distance(limbEnd(s, p, offArm), c.secondGripAt);
        g.gripErrSum += err;
        g.gripErrLast = err;
        g.gripReach   = glm::distance(worldPoint(p,
                                                 s.chain[static_cast<za::SizeT>(offArm)][0],
                                                 p.rig->bones[s.chain[static_cast<za::SizeT>(offArm)][0]].pivot),
                                      c.secondGripAt) /
                        za::max(limbLength(s, p, offArm), 1e-3f);
        g.gripFrames++;
    }
    return offArm;
}

// Where a staggered one brings its two-handed gun to regrip it, in its gun shoulder's frame (x ahead, y across to its
// off shoulder, z up; m; its off shoulder `sep` across and `zo` up): the gun's line from its gun hand to its second
// grip turned from ahead towards its off side as little as will do; its grip low ahead of its off shoulder, in towards
// its middle as far as its off arm reaches (not past the middle); its gun hand within its own arm's reach, ahead of its
// chest and not past its middle. A wide-shouldered one's (the enforcer's) gun comes in across its body; a long gun's
// (the crossbow's) lies out ahead, its gun hand back by its side. (The stance it stood in is no guide: its animation's
// off hand hangs off the grip, the enforcer's a whole arm from it.)
void staggerGripPlace(float sep, float zo, float len, float offLen, float apart, glm::vec3& hand, glm::vec3& grip)
{
    hand              = glm::vec3{staggerGripFront * len, 0.f, -staggerGripLow * len};
    grip              = hand + glm::vec3{apart, 0.f, 0.f};
    float       best  = 1e30f;
    const float pitch = glm::radians(staggerGripPitch);
    const float reach = staggerSecondReach * offLen;
    const float gz    = zo - staggerGripLow * offLen;
    for (int yaw = 0; yaw <= 9; yaw++)
    {
        const float     a = glm::radians(10.f * static_cast<float>(yaw));
        const glm::vec3 d{za::cos(a) * za::cos(pitch), za::sin(a) * za::cos(pitch), za::sin(pitch)};
        for (int k = 0; k <= 6; k++)
        {
            const float gx = (0.3f + 0.1f * static_cast<float>(k)) * offLen;
            const float in = reach * reach - gx * gx - (gz - zo) * (gz - zo);
            if (in < 0.f)
            {
                continue;
            }
            const glm::vec3 gp{gx, za::max(sep - za::sqrt(in), 0.45f * sep), gz};
            const glm::vec3 hp   = gp - d * apart;
            const float     over = za::max(glm::length(hp) - staggerGripReach * len, 0.f) +
                                   za::max(staggerGripFront * len - hp.x, 0.f) + za::max(hp.y - 0.5f * sep, 0.f);
            const float     cost = 10.f * over / za::max(len, 1e-3f) + a + 0.5f * za::abs(gx / offLen - 0.55f) +
                                   0.3f * hp.y / za::max(sep, 1e-3f);
            if (cost < best)
            {
                best = cost;
                hand = hp;
                grip = gp;
            }
        }
    }
}

// Where a staggered one brings the second grip of a gun fixed on its forearm (the armed grunt's; stancefix), in the
// same frame as staggerGripPlace: ahead of it, within its gun arm's reach to that grip (`near` to `far` from the gun
// shoulder, the elbow bent most and least: a long gun's grip lies far out along the forearm) and within
// staggerSecondReach of its off arm; of those, the one nearest low and midway between its shoulders. (staggerGripPlace's
// grip, a gun's length past the gun hand, lay 1.2 gun arms from the gun shoulder: its grip never got there.)
glm::vec3 staggerForeGrip(float sep, float zo, float near, float far, float offLen)
{
    const float     big = za::max(za::max(far, offLen), 1e-3f);
    const glm::vec3 off{0.f, sep, zo};
    const float     zLow = 0.5f * zo - staggerGripLow * offLen;
    glm::vec3       out{0.5f * big, 0.5f * sep, zLow};
    float           best = 1e30f;
    for (int i = 0; i <= 10; i++)
    {
        for (int j = 0; j <= 4; j++)
        {
            for (int k = -3; k <= 3; k++)
            {
                const glm::vec3 at{(0.1f + 0.1f * static_cast<float>(i)) * big,
                                   0.25f * static_cast<float>(j) * sep,
                                   zLow + 0.1f * static_cast<float>(k) * big};
                const float     dg   = glm::length(at);
                const float     over = za::max(1.1f * near - dg, 0.f) + za::max(dg - staggerSecondReach * far, 0.f) +
                                       za::max(glm::length(at - off) - staggerSecondReach * offLen, 0.f);
                const float     cost = 10.f * over / big + za::abs(at.z - zLow) / big +
                                       0.3f * za::abs(at.y / za::max(sep, 1e-3f) - 0.5f);
                if (cost < best)
                {
                    best = cost;
                    out  = at;
                }
            }
        }
    }
    return out;
}

// Its balance as goals (staggerbal; vr_raggoals 1): its torso leant against its way (the hips leading: its pin carries
// them), its free arms flung out and wheeling, its head held level, looking ahead; all by how unsteady it is (eased:
// fading as it catches itself). A goal each frame, held staggerGoalHold s: once it is handed back or falls, they fade.
void staggerBalance(StaggerWork& w, State& s, const Parts& p, const Context& c, float t)
{
    Stagger&    g     = *w.g;
    const float limit = za::clamp(vr_ragdoll_active_stagger_lean.value, 5.f, 80.f);
    const float want  = g.outcome == Outcome::Going
                            ? za::clamp(0.5f * g.lean / limit + 0.6f * (1.f - staggerShare(g, t)), 0.f, 1.f)
                            : 0.f;
    g.unsteady += (want - g.unsteady) * (1.f - za::exp(-c.dt / 0.12f));
    if (g.tug || staggerShoving(g, c)) // (foeshove2: shoving its holder off, its arms are the push's: staggerArms)
    {
        // (A tug over its weapon: its arms' balance goals dropped at once, not left to fade over the hold's start: its
        // regrip's carry and grip, or a wheeling arm, pulled the held hand from a player's hold, "torn away" (agrunt 92).)
        for (Goal& goal : s.goals.g)
        {
            if (goal.on && (goal.what == Effector::Hand || goal.what == Effector::Gun) &&
                (goal.key == staggerGoalKey || goal.key == staggerGoalKey + 1))
            {
                goal.on = false;
            }
        }
        return;
    }
    if (vr_raggoals.value <= 0.f || g.dying) // (a dying one: no counter-lean, level head or wheeling: his death's own)
    {
        return;
    }
    const glm::vec3 up{0.f, 0.f, 1.f};
    const glm::quat pr   = bodyRot(p, 0);
    const glm::vec3 fwd0 = level(pr * glm::vec3{1.f, 0.f, 0.f});
    const glm::vec3 fwd  = glm::length(fwd0) > 1e-3f ? glm::normalize(fwd0) : s.turn * glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 left = glm::cross(up, fwd);
    const float     u    = g.unsteady;
    // (Its torso: bent towards where the shove came from, by the share of its way that lies ahead or behind it; a
    // shove from its side bends it little, its arms do the work there.)
    const int chest = chestOf(p);
    if (chest > 0 && !cut(p, chest))
    {
        const float lean = glm::radians(za::clamp(vr_ragdoll_active_stagger_counterlean.value, 0.f, 45.f)) * u *
                           glm::dot(-g.dir, fwd);
        Goal        tg;
        tg.what      = Effector::Torso;
        tg.key       = staggerGoalKey;
        tg.priority  = 4;
        tg.look      = glmv(b3Body_GetWorldCenter(p.body[chest])) + pr * glm::vec3{za::cos(lean), 0.f, -za::sin(lean)};
        tg.angle     = za::abs(lean) + 0.05f;
        tg.duration  = 0.2f;
        tg.strength  = 0.4f + 0.4f * u;
        tg.gravity   = 0.5f;
        tg.tolerance = 0.08f;
        setGoal(s, tg, c.now, staggerGoalHold);
    }
    // (Its head: held level, looking ahead along its facing, steadying however its body tosses.)
    const float headK = za::clamp(vr_ragdoll_active_stagger_head.value, 0.f, 1.f);
    if (headK > 0.f && p.rig->head > 0 && p.rig->head < p.count && !cut(p, p.rig->head))
    {
        Goal hg;
        hg.what      = Effector::Head;
        hg.key       = staggerGoalKey;
        hg.priority  = 5;
        hg.look      = glmv(b3Body_GetWorldCenter(p.body[p.rig->head])) + fwd * 4.f;
        hg.duration  = 0.15f;
        hg.strength  = headK;
        hg.gravity   = 0.8f;
        hg.tolerance = 0.1f;
        setGoal(s, hg, c.now, staggerGoalHold);
    }
    // (A two-handed gun's off hand: on its second grip as it stood, flung off it while the stagger flails it, back on
    // it once steady, its gun arm bringing the gun in across its body to it.)
    const int offArm = staggerGrip(g, s, p, c, t);
    if (offArm >= 0 && g.gripHeld && g.gripBack >= 0.f)
    {
        const int       gunArm   = 1 - offArm;
        const int       sh       = s.chain[static_cast<za::SizeT>(gunArm)][0];
        const int       lo       = s.chain[static_cast<za::SizeT>(gunArm)][1];
        const int       offSh    = s.chain[static_cast<za::SizeT>(offArm)][0];
        const float     len      = limbLength(s, p, gunArm);
        const float     offLen   = limbLength(s, p, offArm);
        const glm::vec3 shoulder = worldPoint(p, sh, p.rig->bones[sh].pivot);
        const glm::vec3 offAt    = worldPoint(p, offSh, p.rig->bones[offSh].pivot);
        const glm::vec3 hand     = limbEnd(s, p, gunArm);
        const float     apart    = glm::distance(c.secondGripAt, hand);
        // (Its shoulders' own frame (its chest twists against its hips as it staggers): from its gun shoulder, ahead,
        // across to its off shoulder level, up.)
        const glm::vec3 across    = level(offAt - shoulder);
        const glm::vec3 toOff     = glm::length(across) > 1e-3f ? glm::normalize(across) : (offArm == 0 ? left : -left);
        const glm::vec3 ahead0    = glm::cross(up, toOff);
        const glm::vec3 ahead     = glm::dot(ahead0, fwd) >= 0.f ? ahead0 : -ahead0;
        const auto      fromFrame = [&](const glm::vec3& v) { return shoulder + ahead * v.x + toOff * v.y + up * v.z; };
        // (A gun on its hand bone (the enforcer's, the crossbow knight's): its wrist turns it onto its way (a Gun goal,
        // its line the hand's to its grip), its hand carried to its place. One on the forearm (the grunt's): its grip
        // itself carried to its place (a Hand goal on that point of the forearm: its reach to it), the arm swivelled
        // about it to turn the gun's line onto its way as far as it goes. (stancefix: its hand carried to its place
        // left the gun 40-90 degrees off its way, the line fixed ~110 degrees off the forearm's reach, the grip out of
        // the off hand's reach once the narrow stance's last step had twisted him: 13.7 units off it.)
        const bool           onHand = c.gunPart != lo && p.rig->bones[c.gunPart].parent == lo &&
                                      p.rig->bones[c.gunPart].joint == ragdoll::Joint::Ball && apart > 1e-3f;
        const bool           onFore = !onHand && apart > 1e-3f;
        const ragdoll::Bone& U      = p.rig->bones[sh];
        const ragdoll::Bone& L      = p.rig->bones[lo];
        const glm::vec3 point = onFore ? glmv(b3Body_GetLocalPoint(p.body[lo], b3v(c.secondGripAt))) / za::max(p.k, 1e-6f)
                                       : glm::vec3{0.f};
        const float reachTo = onFore ? p.k * (glm::length(L.pivot - U.pivot) + glm::length(point - L.pivot)) : len;
        // (Where it brings the gun, picked as it goes back for the grip and held in that frame: staggerGripPlace; a
        // forearm gun's grip where both arms reach it: staggerForeGrip, its line along the same way.)
        if (!g.gripPlaced)
        {
            g.gripPlaced = true;
            staggerGripPlace(glm::length(across), glm::dot(offAt - shoulder, up), len, offLen, apart, g.gripHand0, g.gripAt0);
            if (onFore)
            {
                // (Its gun shoulder to the grip, its elbow bent most and least: the band its gun arm brings the grip within.)
                float near = p.k * za::abs(glm::length(L.pivot - U.pivot) - glm::length(point - L.pivot)), far = reachTo;
                if (L.joint == ragdoll::Joint::Hinge)
                {
                    const glm::vec3 axis = glm::normalize(L.hinge);
                    const float     a    = s.lower[static_cast<za::SizeT>(lo)] * 0.98f,
                                    b    = s.upper[static_cast<za::SizeT>(lo)] * 0.98f;
                    glm::vec3       v;
                    (void)ragpose::bendFor(U.pivot, L.pivot, point, axis, za::min(a, b), za::max(a, b), 0.f, v);
                    near = glm::length(v) * p.k;
                    (void)ragpose::bendFor(U.pivot, L.pivot, point, axis, za::min(a, b), za::max(a, b), 1e6f, v);
                    far = glm::length(v) * p.k;
                }
                const glm::vec3 dir = glm::normalize(g.gripAt0 - g.gripHand0 + glm::vec3{0.f, 0.f, 1e-6f});
                g.gripAt0   = staggerForeGrip(glm::length(across), glm::dot(offAt - shoulder, up), near, far, offLen);
                g.gripHand0 = g.gripAt0 - dir * apart;
            }
        }
        const glm::vec3 handAt = fromFrame(g.gripHand0);
        const glm::vec3 gripAt = fromFrame(g.gripAt0);
        const glm::vec3 way    = gripAt - handAt;
        // (Its gun arm aimed (ragfire, the crossbow knight's as it staggers): the aim yields the arm to the regrip
        // until the stagger hands back (Aim::yield: its gun goal, priority 1, would hold the gun out along its aim at
        // 0.95 of its arm, the grip 0.55-0.75 m from its off hand); it aims again after. Whichever arm the aim has: its
        // arm is the hand nearest the gun's grip, so the off hand reaching the gun took it for a frame and was led off.)
        const bool aimed = s.aim.on && s.aim.arm == gunArm;
        s.aim.yield      = s.aim.yield || s.aim.on;
        // (Where its grip still falls short of its place (the wrist's range, a gun fixed on the forearm, the arm's
        // sag): its gun hand's place eased over by it, once its path is run.)
        const Goal* was = goalOf(s, Effector::Gun, static_cast<za::U8>(staggerGoalKey + gunArm));
        was             = was ? was : goalOf(s, Effector::Hand, static_cast<za::U8>(staggerGoalKey + gunArm));
        if (was && was->path >= 0.99f)
        {
            g.gripShift += (limbEnd(s, p, offArm) - c.secondGripAt) * za::min(1.f, c.dt / staggerGripShiftTime);
            const float most = staggerGripShiftMost * len;
            g.gripShift *= glm::length(g.gripShift) > most ? most / glm::length(g.gripShift) : 1.f;
        }
        Goal carry;
        carry.key              = static_cast<za::U8>(staggerGoalKey + gunArm);
        carry.priority         = 6;
        carry.arm              = gunArm;
        carry.onPoint          = onFore;
        carry.point            = point;
        carry.pos              = onFore ? gripAt + g.gripShift : handAt + g.gripShift;
        const glm::vec3 fromSh = carry.pos - shoulder;
        const float     limit  = (onFore ? staggerSecondReach : staggerGripReach) * reachTo;
        carry.pos              = shoulder + fromSh * za::min(1.f, limit / za::max(glm::length(fromSh), 1e-3f));
        carry.what             = onHand ? Effector::Gun : Effector::Hand;
        carry.local            = apart <= 1e-3f ? glm::vec3{0.f}
                                 : onHand ? glm::inverse(bodyRot(p, c.gunPart)) * ((c.secondGripAt - hand) / apart)
                                          : glm::inverse(bodyRot(p, lo)) * ((c.secondGripAt - hand) / apart);
        carry.grip             = onHand ? hand : glm::vec3{0.f};
        carry.look             = onHand ? hand + way : carry.pos + way;
        carry.duration         = 0.3f;
        carry.strength         = staggerGripCarry;
        carry.gravity          = 0.8f;
        carry.tolerance        = onHand ? 0.15f : 0.03f;
        setGoal(s, carry, c.now, staggerGoalHold);
        // (Its wheeling Hand goal on that arm dropped, not left to fade: on the same key and priority it kept the
        // arm's bones from the Gun goal while it lasted.)
        for (Goal& old : s.goals.g)
        {
            if (onHand && old.on && old.what == Effector::Hand && old.key == carry.key)
            {
                old.on = false;
            }
        }
        Goal grip;
        grip.what      = Effector::Hand;
        grip.key       = static_cast<za::U8>(staggerGoalKey + offArm);
        grip.priority  = 6;
        grip.arm       = offArm;
        grip.pos       = c.secondGripAt;
        grip.duration  = 0.25f;
        grip.strength  = 0.9f;
        grip.gravity   = 0.6f;
        grip.tolerance = 0.03f;
        setGoal(s, grip, c.now, staggerGoalHold);
        if (vr_knockdown_debug.value >= 3)
        {
            // (vr_knockdown_debug 3: the regrip each frame, metres: its gun hand off its goal, its grip off its place,
            // its off hand off the grip, how unsteady it is.)
            Con_Printf(
                "regrip: %d t %.2f aimed %d hand %.3f grip %.3f off %.3f unsteady %.2f onhand %d line %.0f "
                "offreach %.2f shift %.3f\n",
                c.num,
                t,
                aimed ? 1 : 0,
                glm::distance(onFore ? c.secondGripAt : hand, carry.pos),
                glm::distance(gripAt, c.secondGripAt),
                glm::distance(limbEnd(s, p, offArm), c.secondGripAt),
                g.unsteady,
                onHand ? 1 : 0,
                glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(c.secondGripAt - hand + glm::vec3{1e-6f}),
                                                         glm::normalize(way + glm::vec3{1e-6f})),
                                                -1.f,
                                                1.f))),
                glm::distance(offAt, c.secondGripAt) / za::max(offLen, 1e-3f),
                glm::length(g.gripShift));
            const Goal* og = goalOf(s, Effector::Hand, grip.key);
            if (og && vr_knockdown_debug.value >= 4)
            {
                Con_Printf("regripoff: err %.3f path %.2f weight %.2f bones %x gunbones %x gripreach %.2f\n",
                           og->err,
                           og->path,
                           og->weight,
                           og->bones,
                           goalOf(s, carry.what, carry.key) ? goalOf(s, carry.what, carry.key)->bones : 0u,
                           glm::distance(shoulder, gripAt) / za::max(len, 1e-3f));
            }
        }
    }
    // (Its free arms: flung out to its sides and ahead against the shove, wheeling each at its own pace, wider the less
    // steady it is. Its gun arm aimed (ragfire) is the aim's.)
    const float     flail = za::clamp(vr_ragdoll_active_stagger_arms.value, 0.f, 2.f);
    const glm::vec3 ahead = -g.dir;
    for (int arm = 0; arm < 2 && flail > 0.f; arm++)
    {
        if (!limbWhole(s, p, arm) || (s.aim.on && s.aim.arm == arm) || (offArm >= 0 && g.gripHeld && g.gripBack >= 0.f))
        {
            continue;
        }
        const int       sh       = s.chain[static_cast<za::SizeT>(arm)][0];
        const float     len      = limbLength(s, p, arm);
        const glm::vec3 shoulder = worldPoint(p, sh, p.rig->bones[sh].pivot);
        const glm::vec3 side     = left * (arm == 0 ? 1.f : -1.f);
        const float     a   = 2.f * 3.14159265f * staggerWheel * (arm == 0 ? 1.f : 1.27f) * t + (arm == 0 ? 0.f : 2.1f);
        const float     out = 0.35f + 0.45f * u;
        const float     wheel = (0.15f + 0.3f * u) * flail;
        Goal            hg;
        hg.what     = Effector::Hand;
        hg.key      = static_cast<za::U8>(staggerGoalKey + arm);
        hg.priority = 6;
        hg.arm      = arm;
        hg.pos = shoulder + side * (out * len) + ahead * ((0.2f + 0.25f * u) * len) + up * ((0.1f * u) * len) +
                 (ahead * za::cos(a) + up * za::sin(a)) * (wheel * len) + side * (0.1f * len * za::sin(2.f * a) * flail);
        hg.duration  = 0.25f;
        hg.strength  = za::min(1.f, (0.35f + 0.35f * u) * za::min(flail, 1.5f));
        hg.gravity   = 0.6f;
        hg.tolerance = 0.06f;
        setGoal(s, hg, c.now, staggerGoalHold);
    }
}

} // namespace

void staggerFrame(State& s, const Parts& p, const Context& c, float t, const ClipPose& pose)
{
    StaggerWork w;
    w.g        = &s.stagger;
    Stagger& g = *w.g;
    if (g.outcome == Outcome::Going)
    {
        staggerMeasure(g, s, p, t);
    }
    w.up              = glm::vec3{0.f, 0.f, 1.f};
    w.pelvis          = glmv(b3Body_GetWorldCenter(p.body[0]));
    glm::vec3& comVel = w.comVel;
    comVel            = glm::vec3{0.f};
    w.com             = massCentre(p, &comVel);
    w.dip             = staggerDip(g, t);
    staggerBase(w, s, p);
    staggerGround(w, s, p, c);
    if (!staggerOutcome(w, s, p, c, t))
    {
        return;
    }
    staggerTugSway(w, c, t);
    staggerKeepUpright(w, s, p, c, pose);
    staggerArms(w, s, p, c, t);
    if (!s.quadruped)
    {
        staggerBalance(w, s, p, c, t);
    }
    staggerFeet(w, s, p, c);
}

// ---- Falls ----
// Going over (a stagger past its lean, a shove's knockdown, a throw): the arms reach for the floor ahead the way it goes
// (each hand held where it touches it), the torso and head keep some tone (more for a throw: a curl), the legs give.
// Landed (its chest low, or a while on): a flinch (the torso and head tensed a moment, the arms letting go), then limp.
constexpr float fallReach   = 0.12f; // s: the arms out
constexpr float fallLongest = 1.4f;  // s: landed by then, whatever (its time airborne not counted)

// ---- Airborne flail (ragflail) ----
// Sent flying (launchFall) or off the floor (its lowest part airFloorGap over it): its arms windmill about its
// shoulders and its legs cycle about its hips (reaches in its torso's frame: up its spine, its front), the launch's at
// once and fading over its first moments, more the longer it is airborne (airFull s to the most), eased out as it lands
// into the landed flinch and limp. About to land head or arms first (its chest no higher than its pelvis, the floor
// within braceLead s of its fall): its arms brace as before.
constexpr float airFloorGap  = 0.16f; // m: its lowest part's middle over the floor: airborne
constexpr float airFull      = 0.9f;  // s airborne: the flail at its most
constexpr float launchLasts  = 0.45f; // s: the launch's flail held, then faded over as long again
constexpr float braceLead    = 0.22f; // s: the floor this near in its fall: the arms brace (head or arms first)
constexpr float armWheelHz   = 1.5f;
constexpr float legCycleHz   = 1.9f;
constexpr float flailLandOut = 0.3f; // s: eased out after landing

// The flail's strength now (0 none .. 1.5).
[[nodiscard]] float flailStrength(const Fall& f, float t)
{
    const float k = za::clamp(vr_ragdoll_active_air_flail.value, 0.f, 3.f);
    if (k <= 0.f)
    {
        return 0.f;
    }
    const float since  = t - f.since;
    const float launch = f.launched * (1.f - smooth01((since - launchLasts) / launchLasts));
    const float air    = f.air > 0.05f ? 0.45f + 0.55f * smooth01(f.air / airFull) : 0.f;
    const float landed = f.landed < 0.f ? 1.f : 1.f - smooth01((t - f.landed) / flailLandOut);
    return za::min(k * za::max(launch, air) * landed, 1.5f);
}

// Its limbs flailing at `k` (flailStrength): each limb's reach set (the arms' only where `arms`).
void flailLimbs(State& s, const Parts& p, float k, float since, bool arms, za::U32 held)
{
    const int       chest  = chestOf(p);
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 spine  = glmv(b3Body_GetWorldCenter(p.body[chest])) - pelvis;
    const glm::vec3 up     = glm::length(spine) > 1e-4f ? glm::normalize(spine) : glm::vec3{0.f, 0.f, 1.f};
    glm::vec3       front  = bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f};
    front -= up * glm::dot(front, up);
    front                = glm::length(front) > 1e-4f ? glm::normalize(front) : glm::vec3{1.f, 0.f, 0.f};
    const glm::vec3 left = glm::cross(up, front);
    const float     tau  = 2.f * 3.14159265f;
    for (int limb = 0; limb < 4; limb++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(limb)];
        if ((limb < 2 && !arms) || !limbWhole(s, p, limb))
        {
            continue;
        }
        const int u = s.chain[static_cast<za::SizeT>(limb)][0];
        if ((held & ((1u << u) | (1u << s.chain[static_cast<za::SizeT>(limb)][1]))) != 0u)
        {
            r.weight = 0.f; // (a limb a hand holds, or a throw's held one: not fought)
            continue;
        }
        const float     len  = limbLength(s, p, limb);
        const glm::vec3 root = worldPoint(p, u, p.rig->bones[u].pivot);
        const float     side = limb % 2 == 0 ? 1.f : -1.f;
        if (limb < 2)
        {
            // An arm wheeling about its shoulder (overhead, ahead, down, behind), the other half a turn on, a little apart.
            const float a = tau * armWheelHz * (limb == 0 ? 1.f : 1.13f) * since + (limb == 0 ? 0.f : 3.14159265f);
            r.goal        = root + left * (side * 0.3f * len) + (up * za::cos(a) + front * za::sin(a)) * (0.8f * len);
        }
        else
        {
            // A leg cycling about its hip (a running kick in the air: its knee up ahead, its foot down and back).
            const float b    = tau * legCycleHz * since + (limb == 2 ? 0.f : 3.14159265f);
            const float lift = za::max(za::cos(b), 0.f);
            r.goal           = root + left * (side * 0.12f * len) + up * (-(0.85f - 0.35f * lift) * len) +
                               front * (0.35f * len * za::sin(b));
        }
        r.weight   = za::min(k, 1.f);
        r.strength = 0.45f + 0.35f * za::min(k, 1.f);
    }
}
} // namespace

namespace detail
{
void deathBackFlail(State& s, const Parts& p, const Context& c)
{
    const int chest = chestOf(p);
    backFlail(s, p, c, glmv(b3Body_GetWorldCenter(p.body[0])), chest);
}

void deathFlailLimbs(State& s, const Parts& p, float k, float since)
{
    flailLimbs(s, p, k, since, true, 0u);
}
} // namespace detail

void launchFall(State& s, float strength)
{
    if (s.fall.on)
    {
        s.fall.launched = za::clamp(strength, 0.f, 1.f);
    }
}

namespace
{
void fallFrame(State& s, const Parts& p, const Context& c, float t)
{
    Fall&           f      = s.fall;
    const int       chest  = chestOf(p);
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 top    = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const float     floor  = floorAt(c, pelvis, 0.6f, pelvis.z - 1.f);
    if (f.height <= 0.f)
    {
        f.height = za::max(top.z - floor, 0.2f);
    }
    // Airborne: its lowest part's middle well over the floor below it (looked for 4 m down; none: airborne).
    float     lowest = 1e30f;
    glm::vec3 vel{0.f};
    for (int b = 0; b < p.count; b++)
    {
        lowest = cut(p, b) ? lowest : za::min(lowest, glmv(b3Body_GetWorldCenter(p.body[b])).z);
    }
    (void)massCentre(p, &vel);
    const float deep     = floorAt(c, pelvis, 2.f, pelvis.z - 5.f);
    const float gap      = lowest - deep;
    const bool  airborne = gap > airFloorGap;
    if (f.landed < 0.f && airborne)
    {
        f.air += c.dt;
    }
    f.dropMost = za::max(f.dropMost, gap);
    // Its way: its top's level motion, else the shove's.
    const glm::vec3 move = level(glmv(b3Body_GetLinearVelocity(p.body[chest])));
    const glm::vec3 way  = glm::length(move) > 0.4f ? glm::normalize(move) : f.dir;
    if (f.landed < 0.f &&
        ((!airborne && top.z - floor < za::max(0.3f, 0.35f * f.height)) || t - f.since - f.air > fallLongest))
    {
        f.landed                                       = t;
        const float k                                  = fadeAt(s.fade[static_cast<za::SizeT>(Channel::Torso)], t);
        s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{za::max(k, 0.7f), 0.f, t, t + 0.9f};
        s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.7f, 0.f, t, t + 1.f};
        s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.5f, 0.f, t + 0.2f, t + 0.8f};
        s.fade[static_cast<za::SizeT>(
            Channel::Legs)] = Fade{fadeAt(s.fade[static_cast<za::SizeT>(Channel::Legs)], t), 0.f, t, t + 0.3f};
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("fall: %d landed at %.2f s (%.2f s falling), hands down %d %d\n",
                       c.num,
                       t,
                       t - f.since,
                       f.put[0] ? 1 : 0,
                       f.put[1] ? 1 : 0);
        }
        if ((f.launched > 0.f || f.air > 0.05f) && (vr_debug_ragdoll.value || vr_knockdown_debug.value))
        {
            // (ragflail's numbers: how long it flew, how far it fell, how fast it turned, how much its limbs moved)
            Con_Printf(
                "flight: %d landed after %.2f s (%.2f s airborne), fell %.0f units, spin %.0f deg/s (most %.0f), "
                "flail %.2f, limbs %.0f units about its pelvis, launched %.2f\n",
                c.num,
                t - f.since,
                f.air,
                f.dropMost * p.m2u,
                f.spinN > 0 ? glm::degrees(f.spinSum / static_cast<float>(f.spinN)) : 0.f,
                glm::degrees(f.spinMost),
                f.flailMost,
                f.limbPath * p.m2u,
                f.launched);
        }
    }
    if (f.landed < 0.f)
    {
        // (its torso's turn: its pelvis's and chest's spin, the mean)
        const float w = 0.5f * (glm::length(glmv(b3Body_GetAngularVelocity(p.body[0]))) +
                                glm::length(glmv(b3Body_GetAngularVelocity(p.body[chest]))));
        f.spinMost    = za::max(f.spinMost, w);
        f.spinSum += w;
        f.spinN++;
    }
    // Flailing (sent flying, airborne): its limbs' reaches; its arms brace instead once about to land head or arms
    // first (its chest no higher than its pelvis, the floor within braceLead s at its speed down), or once landed.
    const float k = flailStrength(f, t);
    f.flail       = k;
    f.flailMost   = za::max(f.flailMost, k);
    if (k > 0.f)
    {
        const bool headFirst = top.z - pelvis.z < 0.1f * f.height;
        const bool soon      = gap < airFloorGap + za::max(-vel.z, 0.f) * braceLead;
        f.bracing            = f.landed >= 0.f || (headFirst && soon);
        flailLimbs(s, p, k, t - f.since, !f.bracing, c.held | (c.now < s.slackUntil ? s.slack : 0u));
        // (its limbs' path about its pelvis: the trace's)
        for (int limb = 0; limb < 4; limb++)
        {
            const glm::vec3 rel = limbWhole(s, p, limb) ? limbEnd(s, p, limb) - pelvis : glm::vec3{0.f};
            f.limbPath += f.limbSeen ? glm::distance(rel, f.limbWas[static_cast<za::SizeT>(limb)]) : 0.f;
            f.limbWas[static_cast<za::SizeT>(limb)] = rel;
        }
        f.limbSeen = true;
    }
    else
    {
        for (int leg = 2; leg < 4 && f.limbSeen; leg++)
        {
            s.reach[static_cast<za::SizeT>(leg)].weight = 0.f; // (the flail's over)
        }
        f.bracing = true;
    }
    // The arms braced: each hand to the floor ahead (its shoulder's way), held where it touches it.
    for (int arm = 0; arm < 2 && f.bracing; arm++)
    {
        Reach&     r = s.reach[static_cast<za::SizeT>(arm)];
        const auto i = static_cast<za::SizeT>(arm);
        if (!limbWhole(s, p, arm))
        {
            r.weight = 0.f;
            continue;
        }
        // (A hand grabbing another monster (fallEnv): its reach is the grab's.)
        const EnvHand& eh = s.env.hand[i];
        if (eh.mode == Grip::Grab)
        {
            r.goal     = eh.goal;
            r.weight   = za::min(1.f, r.weight + c.dt * 12.f); // (out to it at once)
            r.strength = eh.strength;
            continue;
        }
        const int       u        = s.chain[i][0];
        const float     len      = limbLength(s, p, arm);
        const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
        const glm::vec3 hand     = limbEnd(s, p, arm);
        if (!f.put[i] && t - f.since > fallReach && hand.z - floor < 0.06f)
        {
            f.put[i]  = true;
            f.hand[i] = glm::vec3{hand.x, hand.y, floor + 0.02f};
        }
        glm::vec3 goal = f.hand[i];
        if (!f.put[i])
        {
            goal   = shoulder + way * (0.55f * len);
            goal.z = floor + 0.03f;
            // (A wall the way it goes, within the arm's reach of its shoulder: the hand goes to it instead, a little
            // below the shoulder, and is held where it touches it.)
            glm::vec3 at{0.f}, normal{0.f};
            if (c.rayHit && c.rayHit(shoulder, shoulder + way * len, at, normal) < 1.f && za::abs(normal.z) < 0.5f)
            {
                goal = at + normal * 0.03f - glm::vec3{0.f, 0.f, 0.15f * len};
                if (glm::distance(hand, goal) < 0.06f && t - f.since > fallReach)
                {
                    f.put[i]  = true;
                    f.hand[i] = goal;
                }
            }
        }
        const float in  = smooth01((t - f.since) / fallReach);
        const float out = f.landed < 0.f ? 1.f : 1.f - smooth01((t - f.landed - 0.25f) / 0.4f);
        r.goal          = goal;
        r.weight        = in * out;
        r.strength      = 0.8f;
    }
    if (f.landed >= 0.f && t > f.landed + 1.2f)
    {
        f.on = false;
        setMode(s, Mode::Limp);
        for (Reach& r : s.reach)
        {
            r.weight = 0.f;
        }
    }
}

// ---- Get-ups ----
constexpr float riseTurnRate = 9.f; // rad/s per radian its pelvis is turned off the get-up's
constexpr float riseTurnMost = 4.f; // rad/s
constexpr float riseLost     = 1.f; // m: its pelvis this far off the get-up's once pulled in: it lets go
// Pulled into the get-up's first frame where it will stand (its pin's pull and its muscles rising over the
// preparation), then the get-up played by its body, its pelvis pinned to the clip's (risen by the pin, its weight held
// up), held at its last frame: done.
void riseCheckPrint(const State& s, const Parts& p, const Context& c, const char* how)
{
    const Rise& r = s.rise;
    Con_Printf(
        "risecheck: %d %s %s from its %s: over %.1f (its clip's %.1f) at %.2f, up %.0f pelvis %.0f, air %.2f, feet %.2f, upright %.2f "
        "(its clip's %.2f), took %.2f, turned over %d\n",
        c.num,
        s.model ? s.model->name : "?",
        how,
        za::abs(r.layFront) > za::abs(r.layFlat) ? (r.layFront > 0.f ? "back" : "front") : "side",
        r.over * p.m2u,
        r.clipOver * p.m2u,
        r.overAt,
        r.upMost * p.m2u,
        r.upPelvis * p.m2u,
        r.airMost,
        r.feetMost,
        r.upright,
        r.clipUpright,
        static_cast<float>(c.now - s.begun),
        r.rollAxis != glm::vec3{0.f} ? 1 : 0);
}

// The rise measured (Rise::over and on).
void riseCheck(State& s, const Parts& p, const Context& c)
{
    Rise&           r = s.rise;
    const float     t = static_cast<float>(c.now - s.begun);
    const glm::vec3 pivot{p.rig->bones[0].pivot};
    glm::quat       q;
    glm::vec3       at;
    ragdoll::bonePose(*p.rig, ragdoll::poseOfFrame(s.model, s.clip.last), 0, q, at);
    const float     stand  = r.standingZ;
    const glm::vec3 pelvis = worldPoint(p, 0, pivot);
    const float     floor  = floorAt(c, pelvis, 1.f, stand - 1.f);
    if (pelvis.z - stand > r.over)
    {
        r.over   = pelvis.z - stand;
        r.overAt = t;
    }
    glm::vec3 vel;
    (void)massCentre(p, &vel);
    r.upMost     = za::max(r.upMost, vel.z);
    r.upPelvis   = za::max(r.upPelvis, b3Body_GetLinearVelocity(p.body[0]).z);
    float lowest = 1e30f, legs = 1e30f;
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
            continue;
#ifndef QVR_NO_TESTS
        if (vr_knockdown_debug.value >= 4.f && c.now >= r.end - 0.4)
            traceRiseBone(c.num,
                          c.now,
                          "rise",
                          p.rig->bones[b],
                          p.k * p.m2u,
                          bodyRot(p, b),
                          glmv(b3Body_GetPosition(p.body[b])) * p.m2u);
#endif
        if (p.rig->bones[b].joint == ragdoll::Joint::Loose)
            continue;
        const float z = b3Body_ComputeAABB(p.body[b]).lowerBound.z;
        lowest        = za::min(lowest, z);
        legs          = b != 0 && channelOf(p.rig->bones[b]) == Channel::Legs ? za::min(legs, z) : legs;
    }
    // (Up: over three quarters of its standing height. Lying, the armed ogre's hips rest at 0.6 to 0.7 of it.)
    const bool  up  = pelvis.z - floor > 0.75f * (stand - floor);
    const float gap = 2.f / p.m2u;
    r.air           = lowest - floor > gap ? r.air + c.dt : 0.f;
    r.feet          = up && legs - floor > gap ? r.feet + c.dt : 0.f;
    r.airMost       = za::max(r.airMost, r.air);
    r.feetMost      = za::max(r.feetMost, r.feet);
    if (up || r.air > 0.f)
    {
        r.upright = za::min(r.upright, (bodyRot(p, 0) * glm::inverse(q) * glm::vec3{0.f, 0.f, 1.f}).z);
    }
}

void riseFrame(State& s, const Parts& p, const Context& c, const ClipPose& pose)
{
    Rise& r = s.rise;
    if (!r.done && (vr_debug_ragdoll.value || vr_knockdown_debug.value))
    {
        riseCheck(s, p, c);
    }
    if (c.now < r.rollUntil)
    {
        // Rolling over first, until its front is round (then the pin takes it).
        const glm::vec3 front  = bodyRot(p, chestOf(p)) * glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
        if (glm::dot(front, r.front) > 0.7f)
        {
            r.rollUntil = c.now;
        }
        else
        {
            // (Its trunk's line as it lies now.)
            if (r.rolls == RollOver::TrunkLine)
            {
                const glm::vec3 spine = glmv(b3Body_GetWorldCenter(p.body[chestOf(p)])) - pelvis;
                const glm::vec3 axis  = rollOverAxis(spine, r.rolls);
                r.rollAxis            = glm::dot(axis, r.rollAxis) > 0.f ? axis : r.rollAxis;
            }
            rollOver(p, c, r.rollAxis, r.rollSign, pelvis, floorAt(c, pelvis, 0.6f, pelvis.z - 0.2f), r.rolls != RollOver::Farthest);
            holdLevel(p, c, r.lay);
        }
    }
    // Rolled over: the whole body turned as one towards the get-up's turn of its pelvis (its parts' spin and their
    // motion about the pelvis eased towards a turn at riseTurnRate per radian off, at most riseTurnMost: the pin's own
    // turn is the pelvis's alone, too weak for the body on it, and the floor holds its feet).
    if (c.now >= r.rollUntil)
    {
        const float k = za::clamp(fadeAt(s.pin.fade, static_cast<float>(c.now - s.begun)), 0.f, 1.f);
        turnWhole(p, c, glm::normalize(s.turn * pose.rot[0]), riseTurnRate, riseTurnMost, k);
    }
    // (Each part's place against the clip's: its body's origin is its bone's transform's, as the pin's anchor.)
    const auto off = [&](int b)
    { return glmv(b3Body_GetPosition(p.body[b])) - (s.origin + s.turn * (pose.pos[static_cast<za::SizeT>(b)] * p.k)); };
    r.error = glm::length(off(0));
    {
        const glm::vec3 at = massCentre(p);
        r.path[c.now < r.rollUntil ? 0 : c.now < s.clip.t0 ? 1 : 2] += glm::length(level(at - r.last));
        r.most = za::max(r.most, glm::length(level(at - r.lay)));
        r.last = at;
    }
    r.errorMost = c.now > r.end - 0.3 ? za::max(r.errorMost, r.error) : r.errorMost; // (as it stands up)
    // (Pulled in and still far off its get-up (caught on something, knocked away): it lets go, and tries again later.)
    if (c.now > s.clip.t0 && r.error > riseLost)
    {
        if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
        {
            Con_Printf("getup: %d lost its get-up (its pelvis %.0f units off): it slumps\n", c.num, r.error * p.m2u);
            riseCheckPrint(s, p, c, "lost");
        }
        lapse(s, p, c.now);
        return;
    }
    if (vr_debug_ragdoll.value >= 2.f && static_cast<int>(c.now * 72.0 + 0.5) % 7 == 0)
    {
        const glm::vec3 e = off(0) * p.m2u;
        const glm::vec3 a = glm::degrees(
            ragpose::rotationVector(glm::normalize(s.turn * pose.rot[0]) * glm::inverse(bodyRot(p, 0))));
        const glm::vec3 moved = (r.last - r.lay) * p.m2u;
        Con_Printf(
            "getup: %d %.2f s %s frame %.1f: its pelvis off %.1f %.1f %.1f units, turned off %.0f %.0f %.0f deg; its "
            "mass centre %.1f %.1f from where it lay\n",
            c.num,
            static_cast<float>(c.now - s.begun),
            c.now < r.rollUntil ? "rolling"
            : c.now < s.clip.t0 ? "pulled in"
                                : "rising",
            pose.framePos,
            e.x,
            e.y,
            e.z,
            a.x,
            a.y,
            a.z,
            moved.x,
            moved.y);
    }
    if (!r.done && c.now >= r.end + 0.12)
    {
        r.done = true;
        if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
        {
            int   worst = 0;
            float most  = 0.f;
            for (int b = 0; b < p.count; b++)
            {
                const float e = cut(p, b) || p.rig->bones[b].joint == ragdoll::Joint::Loose ? 0.f : glm::length(off(b));
                worst         = e > most ? b : worst;
                most          = za::max(most, e);
            }
            const glm::vec3 pe     = off(0) * p.m2u;
            const auto      turned = [&](int b)
            {
                const glm::quat want = glm::normalize(s.turn * pose.rot[static_cast<za::SizeT>(b)]);
                return glm::degrees(2.f * za::acos(za::clamp(za::abs(glm::dot(want, bodyRot(p, b))), 0.f, 1.f)));
            };
            float turnMost  = 0.f;
            int   turnWorst = 0;
            for (int b = 0; b < p.count; b++)
            {
                const float e = cut(p, b) || p.rig->bones[b].joint == ragdoll::Joint::Loose ? 0.f : turned(b);
                turnWorst     = e > turnMost ? b : turnWorst;
                turnMost      = za::max(turnMost, e);
            }
            const glm::vec3 axis = glm::degrees(
                ragpose::rotationVector(glm::normalize(s.turn * pose.rot[0]) * glm::inverse(bodyRot(p, 0))));
            Con_Printf(
                "getup: %d risen at %.2f s: its pelvis %.1f units from the get-up's (%.1f up; at most %.1f as it stood "
                "up), turned %.0f deg off (%.0f %.0f %.0f); its parts at most %.1f units (%s), %.0f deg (%s)\n",
                c.num,
                static_cast<float>(c.now - s.begun),
                r.error * p.m2u,
                pe.z,
                r.errorMost * p.m2u,
                turned(0),
                axis.x,
                axis.y,
                axis.z,
                most * p.m2u,
                p.rig->bones[worst].name,
                turnMost,
                p.rig->bones[turnWorst].name);
            Con_Printf(
                "getup: %d level travel: its mass centre went %.1f units rolling, %.1f pulled in, %.1f rising; ends %.1f "
                "from where it lay (at most %.1f); the clip's own %.1f\n",
                c.num,
                r.path[0] * p.m2u,
                r.path[1] * p.m2u,
                r.path[2] * p.m2u,
                glm::length(level(r.last - r.lay)) * p.m2u,
                r.most * p.m2u,
                r.clipOwn * p.m2u);
            riseCheckPrint(s, p, c, "risen");
        }
    }
}

void trace(const State& s, const Parts& p, const Context& c, float t)
{
    za::Array<float, channelCount> err{}, str{};
    za::Array<int, channelCount>   n{};
    float                          ke = 0.f, spin = 0.f;
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
        {
            continue;
        }
        const b3BodyId  body = p.body[b];
        const glm::vec3 v = glmv(b3Body_GetLinearVelocity(body)), w = glmv(b3Body_GetAngularVelocity(body));
        const b3Matrix3 i  = b3Body_GetLocalRotationalInertia(body);
        const glm::vec3 wl = glm::inverse(bodyRot(p, b)) * w;
        ke += 0.5f * b3Body_GetMass(body) * glm::dot(v, v) +
              0.5f * (i.cx.x * wl.x * wl.x + i.cy.y * wl.y * wl.y + i.cz.z * wl.z * wl.z);
        spin = za::max(spin, glm::length(w));
        if (!drivable(s, p, b))
        {
            continue;
        }
        const auto      ch     = static_cast<za::SizeT>(channelOf(p.rig->bones[b]));
        const glm::quat actual = glm::inverse(bodyRot(p, p.rig->bones[b].parent)) * bodyRot(p, b);
        err[ch] += glm::degrees(
            glm::length(ragpose::rotationVector(actual * glm::inverse(s.animTarget[static_cast<za::SizeT>(b)]))));
        str[ch] += s.strength[static_cast<za::SizeT>(b)];
        n[ch]++;
    }
    for (int ch = 0; ch < channelCount; ch++)
    {
        const auto i = static_cast<za::SizeT>(ch);
        err[i] /= static_cast<float>(za::max(n[i], 1));
        str[i] /= static_cast<float>(za::max(n[i], 1));
    }
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0])) * p.m2u;
    const float     pin    = B3_IS_NON_NULL(s.pin.anchor) ? fadeAt(s.pin.fade, t) * s.pin.force : 0.f;
    const Death&    d      = s.death;
    // (Short: the console wraps long lines, and the tests read them whole.)
    Con_Printf("ragtrace %d %.3f p %.0f %.0f %.1f e %.0f %.0f %.0f %.0f s %.2f %.2f %.2f %.2f ke %.0f w %.1f pin %.2f f %d%d%d %.0f\n",
               c.num,
               t,
               pelvis.x,
               pelvis.y,
               pelvis.z,
               err[0],
               err[1],
               err[2],
               err[3],
               str[0],
               str[1],
               str[2],
               str[3],
               ke,
               spin,
               pin,
               d.stepLeg >= 0 ? 1 : 0,
               d.woundArm >= 0 && s.reach[static_cast<za::SizeT>(d.woundArm)].weight > 0.f ? 1 : 0,
               d.crawl && (d.crawlFrom >= 0.0 || d.rollFrom >= 0.0) ? 1 : 0,
               d.crawled * p.m2u);
}

// ---- Environment (vr_ragdoll_active_env; vr_ragactive.hpp, "What is round him") ----
// Sense: every envEvery frames a ray or two from the chest (along his fall; behind him, to his left, to his right in
// turn) against the world, the movers and the props, and while he falls the world's ledges near his hands. A goal per
// hand: catch (a surface he falls onto soon, ahead of him or beside him), lean or brace (a wall or a prop behind or
// beside him as he dies), ledge (a lip he falls past), curl (tumbling, nothing near). Act: the hand's reach (two-bone)
// over the clip's pose and the death's own reaches, its strength; a hold's capped motor joint from the world's (or a
// mover's) body to the hand; a weak pull of the pelvis to the wall he leans on.

constexpr int   envEvery   = 3;     // frames between a body's probes
constexpr float catchAhead = 0.4f;  // s: a surface he falls onto within this is reached for
constexpr float catchGive  = 0.35f; // s: a landed hand's push gives over this
constexpr float leanWithin = 1.f;   // s from his death: a wall found later is no lean (he is down)
constexpr float leanPull   = 1.5f;  // s: the pelvis drawn to the wall he leans on, fading over this
constexpr float leanSlide  = 0.45f; // m/s: a lean's hold slides down at most this fast
constexpr float slideTime = 1.8f; // s: his body's slide down the wall he leans on (vr_ragdoll_active_env_slide) fades over this
constexpr float slideSpeed = 0.5f;  // m/s: his pelvis and chest sink down it at most this fast (while it holds)
constexpr float slideGive  = 0.08f; // s: the slide's brake takes up a faster sinking over about this
constexpr float slideNear  = 0.7f; // (of its arm's length) his chest this near the wall's plane: against it (he slides)
constexpr float leanAway   = 2.5f; // m/s: blown away from the wall faster than this as he dies: no lean (slower: a body
                                   // slammed into it bouncing off, or pushed out of it, still leans)
constexpr float reachTime   = 1.f; // s: a hand not on its surface by then gives up
constexpr float handOff     = 1.5f;  // units: a hand's goal off its surface (its thickness)
constexpr float smallThing  = 8.f;   // kg: a loose thing lighter is nothing to brace on,
constexpr float smallHeight = 0.4f;  // m: or lower (a backpack, a dropped gun)
constexpr float ledgeReach  = 1.15f; // (of its arm's length) a lip this near a shoulder is grabbed (the hold pulls the
                                     // hand the rest of the way; a death knight toppling off falls with its shoulders
                                     // 31-34 units off the lip, out of its reach of 27: 1.4 had it reach in vain)
// A living one's climb ("Climbs", below).
constexpr float climbGrip = 2.f; // its hands' holds take this times a dying one's

// The ledges near a falling body (findLedge's list).
za::Vector<int> envNearby;

[[nodiscard]] const char* gripName(Grip g)
{
    switch (g)
    {
        case Grip::Catch:
            return "catch";
        case Grip::Brace:
            return "brace";
        case Grip::Lean:
            return "lean";
        case Grip::Ledge:
            return "ledge";
        case Grip::Curl:
            return "curl";
        case Grip::Grab:
            return "grab";
        default:
            return "none";
    }
}

} // namespace

namespace detail
{

[[nodiscard]] const char* armName(int arm)
{
    return arm == 0 ? "left" : "right";
}

} // namespace detail

namespace
{

// (ragenv's: a level unit direction; ragstagger's level() is the level part alone)
[[nodiscard]] glm::vec3 levelDir(const glm::vec3& v)
{
    const glm::vec2 h{v.x, v.y};
    const float     n = glm::length(h);
    return n > 1e-4f ? glm::vec3{h / n, 0.f} : glm::vec3{0.f};
}

// A probe's hit: the point, the surface's normal, its body (a loose one: a prop).
struct EnvRay
{
    bool      hit{false};
    glm::vec3 at{0.f}, n{0.f};
    b3BodyId  body{b3_nullBodyId};
    bool      loose{false};
    float     dist{0.f};
    int       num{0}; // its entity
};

EnvRay envCast(Env& e, const Parts& p, const Context& c, const glm::vec3& from, const glm::vec3& delta)
{
    EnvRay        r;
    b3QueryFilter filter  = b3DefaultQueryFilter();
    filter.maskBits       = c.envMask;
    const b3RayResult res = b3World_CastRayClosest(c.world, b3v(from), b3v(delta), filter);
    if (res.hit)
    {
        r.body  = b3Shape_GetBody(res.shapeId);
        r.loose = b3Body_GetType(r.body) == b3_dynamicBody;
        r.num = static_cast<int>(reinterpret_cast<intptr_t>(b3Shape_GetUserData(res.shapeId))); // (vr_box3d.cpp userOf)
        const b3AABB box = b3Shape_GetAABB(res.shapeId);
        r.hit            = !r.loose || (b3Body_GetMass(r.body) >= smallThing &&
                                        static_cast<float>(box.upperBound.z - box.lowerBound.z) >= smallHeight);
        r.hit            = r.hit && r.num != c.num; // (not his own)
        r.at             = glmv(res.point);
        r.n              = glmv(res.normal);
        r.dist           = glm::length(delta) * res.fraction;
    }
    if (e.probes < static_cast<int>(e.probe.size()))
    {
        e.probe[static_cast<za::SizeT>(e.probes++)] = EnvProbe{from, r.hit ? r.at : from + delta, r.hit};
    }
    if (vr_debug_ragdoll.value >= 2.f)
    {
        const glm::vec3 a = from * p.m2u, dd = delta * p.m2u;
        Con_Printf("ragenv: %d probe from %.0f %.0f %.0f by %.0f %.0f %.0f: %s\n",
                   c.num,
                   a.x,
                   a.y,
                   a.z,
                   dd.x,
                   dd.y,
                   dd.z,
                   res.hit ? va("%s %.0f units on, normal %.2f %.2f %.2f",
                                r.loose ? (r.hit ? "a prop" : "a small thing") : "met",
                                r.dist * p.m2u,
                                r.n.x,
                                r.n.y,
                                r.n.z)
                           : "nothing");
    }
    return r;
}

} // namespace

namespace detail
{

// A hand's hold gone (its joint destroyed), the hand free; `c` null: quietly (the ragdoll's end).
void letGo(State& s, int arm, const Context* c, const char* why)
{
    EnvHand&   h    = s.env.hand[static_cast<za::SizeT>(arm)];
    const bool held = B3_IS_NON_NULL(h.joint);
    if (held && b3Joint_IsValid(h.joint))
    {
        b3DestroyJoint(h.joint, true);
    }
    if (c && vr_debug_ragdoll.value && h.mode != Grip::None)
    {
        Con_Printf("ragenv: %d %s hand lets go (%s, %s) after %.2f s%s\n",
                   c->num,
                   armName(arm),
                   gripName(h.mode),
                   why,
                   c->now - h.since,
                   held ? va(", held %.2f s, load %.0f of %.0f N, slid %.2f m", c->now - h.touched, h.load, h.cap, h.slid)
                        : "");
    }
    h.joint     = b3_nullJointId;
    h.on        = b3_nullBodyId;
    h.mode      = Grip::None;
    h.want      = 0.f;
    h.touched   = -1.0;
    h.overSince = -1.0;
    h.struck    = false;
}

// The hand of `arm` held to its body `on` at `at` (world, metres): a ledge's a ball joint, a lean's a motor joint
// pulling the hand's end there with at most `cap` N; the hand turns freely.
void holdOn(State& s, const Parts& p, const Context& c, int arm, const glm::vec3& at, float cap)
{
    EnvHand&  h  = s.env.hand[static_cast<za::SizeT>(arm)];
    const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
    if (B3_IS_NULL(h.on) || !b3Body_IsValid(h.on))
    {
        return;
    }
    const b3Transform frameA{b3Body_GetLocalPoint(h.on, b3v(at)), b3Quat_identity};
    const b3Transform frameB{b3v(p.rig->bones[lo].end * p.k), b3Quat_identity};
    if (h.mode == Grip::Ledge)
    {
        // Hanging: a ball joint (no give: he hangs from it; let go when its load stays past the cap). The hand passes
        // into the lip a little rather than fight it.
        b3SphericalJointDef jd   = b3DefaultSphericalJointDef();
        jd.base.bodyIdA          = h.on;
        jd.base.bodyIdB          = p.body[lo];
        jd.base.localFrameA      = frameA;
        jd.base.localFrameB      = frameB;
        jd.base.collideConnected = false;
        h.joint                  = b3CreateSphericalJoint(c.world, &jd);
    }
    else
    {
        // Leaning: a motor joint pulling the hand there with at most the cap (the hand slides when he weighs more on
        // it), colliding with the wall (it rests on it).
        b3MotorJointDef jd       = b3DefaultMotorJointDef();
        jd.base.bodyIdA          = h.on;
        jd.base.bodyIdB          = p.body[lo];
        jd.base.localFrameA      = frameA;
        jd.base.localFrameB      = frameB;
        jd.base.collideConnected = true;
        jd.linearVelocity        = b3Vec3_zero;
        jd.angularVelocity       = b3Vec3_zero;
        jd.maxVelocityForce      = 0.f;
        jd.maxVelocityTorque     = 0.f;
        jd.linearHertz           = 15.f; // (the hand is light: a soft spring on it would barely pull)
        jd.linearDampingRatio    = 1.f;
        jd.angularHertz          = 0.f;
        jd.angularDampingRatio   = 0.f;
        jd.maxSpringForce        = cap;
        jd.maxSpringTorque       = 0.f;
        h.joint                  = b3CreateMotorJoint(c.world, &jd);
    }
    h.cap     = cap;
    h.touched = c.now;
    h.goal    = at;
    h.gap     = glm::distance(limbEnd(s, p, arm), at);
    s.env.holds++;
    if (vr_debug_ragdoll.value)
    {
        Con_Printf(
            "ragenv: %d %s hand holds on (%s) at %.0f %.0f %.0f, at most %.0f N (%.2f body weights) for %.2f s, the hand %.0f "
            "units off it, falling at %.1f m/s\n",
            c.num,
            armName(arm),
            gripName(h.mode),
            at.x * p.m2u,
            at.y * p.m2u,
            at.z * p.m2u,
            cap,
            cap / za::max(s.totalMass * c.gravity, 1.f),
            h.holdUntil - c.now,
            h.gap * p.m2u,
            -b3Body_GetLinearVelocity(p.body[0]).z);
    }
}

} // namespace detail

namespace
{

// A hand's goal on a surface (point `at`, normal `n`) from its shoulder: the nearest point of the surface's plane, led
// by `lead` (metres) along it, moved `side` metres along it towards its own side and `down` metres down it; within
// `most` metres of the shoulder (beyond, towards it); off the surface by the hand's thickness.
[[nodiscard]] glm::vec3 surfaceGoal(
    const Parts&     p,
    const glm::vec3& shoulder,
    const glm::vec3& at,
    const glm::vec3& n,
    const glm::vec3& lead,
    const glm::vec3& side,
    float            most)
{
    glm::vec3 g = shoulder - n * glm::dot(shoulder - at, n);
    g += lead - n * glm::dot(lead, n);
    g += side - n * glm::dot(side, n);
    const glm::vec3 off = g - shoulder;
    const float     len = glm::length(off);
    if (len > most && len > 1e-4f)
    {
        g = shoulder + off * (most / len);
    }
    return g + n * (handOff / p.m2u);
}

[[nodiscard]] float armLength(const State& s, const Parts& p)
{
    float sum = 0.f;
    int   n   = 0;
    for (int arm = 0; arm < 2; arm++)
    {
        if (limbWhole(s, p, arm))
        {
            sum += limbLength(s, p, arm);
            n++;
        }
    }
    return n ? sum / static_cast<float>(n) : 0.f;
}

} // namespace

namespace detail
{

[[nodiscard]] glm::vec3 shoulderOf(const State& s, const Parts& p, int arm)
{
    const int u = s.chain[static_cast<za::SizeT>(arm)][0];
    return worldPoint(p, u, p.rig->bones[u].pivot);
}

} // namespace detail

namespace
{

// The most a hand's hold takes: Grip body weights (a lean's a third), less for a heavy monster (an ogre slips sooner).
[[nodiscard]] float holdCap(const State& s, const Context& c, Grip g)
{
    const float heavy = za::clamp(za::sqrt(90.f / za::max(s.totalMass, 1.f)), 0.6f, 1.2f);
    const float alive = s.env.living ? climbGrip : 1.f; // (a living one climbing holds on harder)
    return za::max(vr_ragdoll_active_env_grip.value, 0.f) * (g == Grip::Ledge ? 1.f : 1.f / 3.f) * heavy * alive *
           s.totalMass * c.gravity;
}

// A surface he falls onto (ray `r` along his fall): the hands on its side out to it.
void startCatch(State&           s,
                const Parts&     p,
                const Context&   c,
                const EnvRay&    r,
                const glm::vec3& v,
                const glm::vec3& chestAt,
                const glm::vec3& left,
                float            L,
                float            speed)
{
    Env& e = s.env;
    // (A floor: both hands; a wall well to one side: that side's.)
    const float side = za::abs(r.n.z) >= 0.6f ? 0.f : glm::dot(r.at - chestAt, left);
    int         used = 0;
    for (int arm = 0; arm < 2; arm++)
    {
        EnvHand&    h    = e.hand[static_cast<za::SizeT>(arm)];
        const float sign = arm == 0 ? 1.f : -1.f;
        const bool busy = h.mode == Grip::Lean || h.mode == Grip::Ledge || h.mode == Grip::Brace || h.mode == Grip::Grab;
        if (!limbWhole(s, p, arm) || busy || (za::abs(side) > 0.35f * L && side * sign < 0.f))
        {
            continue;
        }
        const glm::vec3 shoulder = shoulderOf(s, p, arm);
        const glm::vec3 lead     = v * 0.12f;
        const glm::vec3 out      = left * (sign * 0.12f * L);
        h.mode                   = Grip::Catch;
        h.goal                   = surfaceGoal(p, shoulder, r.at, r.n, lead, out, 0.95f * L);
        h.normal                 = r.n;
        h.since                  = c.now;
        h.touched                = -1.0;
        h.want                   = 1.f;
        h.strength               = 0.9f;
        used |= 1 << arm;
    }
    if (!used)
    {
        return;
    }
    e.catches++;
    e.nextCatch = c.now + 0.6;
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragenv: %d catches %s %.0f units off along his fall (%.2f s at %.1f m/s): %s\n",
                   c.num,
                   r.loose ? "a prop" : (za::abs(r.n.z) < 0.6f ? "a wall" : "the floor"),
                   r.dist * p.m2u,
                   r.dist / za::max(speed, 0.1f),
                   speed,
                   used == 3 ? "both hands" : armName(used == 1 ? 0 : 1));
    }
}

// A wall (or a prop) round him as he dies (`which`: 0 behind, 1 on his left, 2 on his right, 3 his fall into it, 4
// before him): he leans on it, a hand braced on it (not always), his knees buckling slowly.
void startLean(State& s, const Parts& p, const Context& c, const EnvRay& r, int which, float L, float t)
{
    Env&         e = s.env;
    const Death& d = s.death;
    e.leaned       = true;
    // Blown away from it (the kill's push): no lean (he would hang back towards a wall going away from him).
    const float away = glm::dot(glmv(b3Body_GetLinearVelocity(p.body[0])), levelDir(r.n));
    if (away > leanAway)
    {
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragenv: %d no lean: blown away from the wall at %.1f m/s\n", c.num, away);
        }
        return;
    }
    e.lean     = !r.loose; // (a prop: braced on, not drawn to)
    e.leanFrom = c.now;
    e.wallAt   = r.at;
    e.wallN    = r.n;
    // The knees give slowly (they hold some of him as he slides).
    Fade& legs = s.fade[static_cast<za::SizeT>(Channel::Legs)];
    legs       = Fade{za::max(fadeAt(legs, t), 0.5f), 0.f, t, t + 1.6f};
    // The hand on the wall's side (the shoulder nearer it; square to it, either); not the one on his wound.
    const float dl = glm::dot(shoulderOf(s, p, 0) - r.at, r.n), dr = glm::dot(shoulderOf(s, p, 1) - r.at, r.n);
    int         arm = za::abs(dl - dr) > 0.02f ? (dl < dr ? 0 : 1) : (roll(e.seed, 22u) < 0.5f ? 0 : 1);
    if (arm == d.woundArm || !limbWhole(s, p, arm))
    {
        arm = 1 - arm;
    }
    const bool hand = roll(e.seed, 21u) >= 0.1f && limbWhole(s, p, arm) && arm != d.woundArm;
    // His back to it (behind him, or thrown back into it): often both hands go to it, one each side.
    const int other = 1 - arm;
    const bool both = hand && (which == 0 || which == 3) && !r.loose && roll(e.seed, 23u) < 0.6f && limbWhole(s, p, other) &&
                      other != d.woundArm && B3_IS_NULL(e.hand[static_cast<za::SizeT>(other)].joint) &&
                      (e.hand[static_cast<za::SizeT>(other)].mode == Grip::None ||
                       e.hand[static_cast<za::SizeT>(other)].mode == Grip::Curl);
    for (int k = 0; k < (both ? 2 : hand ? 1 : 0); k++)
    {
        const int       a        = k == 0 ? arm : other;
        EnvHand&        h        = e.hand[static_cast<za::SizeT>(a)];
        const glm::vec3 shoulder = shoulderOf(s, p, a);
        glm::vec3       sideDir  = shoulder - glmv(b3Body_GetWorldCenter(p.body[chestOf(p)]));
        sideDir -= r.n * glm::dot(sideDir, r.n);
        sideDir = glm::length(sideDir) > 1e-4f ? glm::normalize(sideDir) : glm::vec3{0.f};
        h.mode  = r.loose ? Grip::Brace : Grip::Lean;
        // (His back to it: the palm out to his side and lower, beside him on the wall, where it is seen; else at the
        // shoulder's height, a little to its side.)
        const bool back = which == 0 || which == 3;
        h.goal          = surfaceGoal(p,
                                      shoulder,
                                      r.at,
                                      r.n,
                                      glm::vec3{0.f, 0.f, (back ? -0.25f : -0.05f) * L},
                                      sideDir * ((back ? 0.6f : 0.3f) * L),
                                      0.95f * L);
        h.normal        = r.n;
        h.on            = r.body;
        h.since         = c.now;
        h.touched       = -1.0;
        h.want          = 1.f;
        h.strength      = 0.85f;
    }
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragenv: %d leans on %s %s, %.0f units off: %s\n",
                   c.num,
                   r.loose ? va("prop %d (%.0f kg, at %.0f %.0f %.0f)",
                                r.num,
                                b3Body_GetMass(r.body),
                                r.at.x * p.m2u,
                                r.at.y * p.m2u,
                                r.at.z * p.m2u)
                           : "the wall",
                   which == 0   ? "behind him"
                   : which <= 2 ? "beside him"
                   : which == 3 ? "he falls into"
                                : "in front of him",
                   r.dist * p.m2u,
                   both   ? "both hands on it"
                   : hand ? va("the %s hand on it", armName(arm))
                          : "no hand");
    }
}

// A ledge's lip near a hand as he falls past it: that hand (and the other, if it reaches the same lip) to its hold. The
// edge chosen (its index in the map; -1 none).
int findLedge(State& s, const Parts& p, const Context& c, const glm::vec3& pelvis, const glm::vec3& chestAt, float L)
{
    Env&               e   = s.env;
    const ledges::Map& map = *c.ledges;
    const float        u   = p.m2u;
    // (Its shoulders' reach in the box too, not its chest's middle alone: an enforcer's chest centre sits 10 units
    // behind its shoulders (its power pack), so falling upright 12 units off the wall its lip was out of the box while
    // still in its shoulders' reach: it never grabbed, 2026-11-12.)
    glm::vec3 lo = glm::min(pelvis, chestAt), hi = glm::max(pelvis, chestAt);
    for (int arm = 0; arm < 2; arm++)
    {
        if (limbWhole(s, p, arm))
        {
            const glm::vec3 sh = shoulderOf(s, p, arm);
            lo                 = glm::min(lo, sh);
            hi                 = glm::max(hi, sh);
        }
    }
    lo = (lo - glm::vec3{1.2f * L}) * u;
    hi = (hi + glm::vec3{1.2f * L}) * u;
    envNearby.clear();
    map.nearby(lo, hi, envNearby);
    int   bestArm = -1, bestEdge = -1;
    float best = 1e30f, bestT = 0.f;
    for (const int i : envNearby)
    {
        const ledges::Edge& E = map.edges[static_cast<za::SizeT>(i)];
        for (int arm = 0; arm < 2; arm++)
        {
            const EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
            if (!limbWhole(s, p, arm) || B3_IS_NON_NULL(h.joint) || c.now < h.noGrabUntil) // (knocked off: ledgebreak)
            {
                continue;
            }
            const glm::vec3 su = shoulderOf(s, p, arm) * u, hu = limbEnd(s, p, arm) * u;
            const float     tt = za::clamp(glm::dot(hu - E.a, E.dir), 0.f, E.len);
            const glm::vec3 q  = E.point(tt);
            if (ledges::carvedAway(map, q))
            {
                continue; // (geomodledge: a carve took it)
            }
            if (vr_debug_ragdoll.value >= 3.f)
            {
                Con_Printf(
                    "ragenv: %d ledge %d lip %.0f %.0f %.0f out %.2f %.2f: %s hand %.0f %.0f %.0f, shoulder %.0f %.0f %.0f "
                    "(%.0f off, reach %.0f), out over it %.2f\n",
                    c.num,
                    i,
                    q.x,
                    q.y,
                    q.z,
                    E.out.x,
                    E.out.y,
                    armName(arm),
                    hu.x,
                    hu.y,
                    hu.z,
                    su.x,
                    su.y,
                    su.z,
                    glm::distance(q, su),
                    ledgeReach * L * u,
                    glm::dot(levelDir(chestAt * u - q), E.out));
            }
            // (The hand not far over the lip, the shoulder fallen near it (not standing at the edge), the lip within
            // the arm's reach stretched (the hold pulls the hand the rest of the way), him out over its drop.)
            if (q.z < hu.z - 0.5f * L * u || q.z < su.z - 0.8f * L * u || q.z > su.z + 0.6f * L * u ||
                glm::distance(q, su) > ledgeReach * L * u || glm::dot(levelDir(chestAt * u - q), E.out) < 0.3f)
            {
                continue;
            }
            const float dd = glm::distance(q, hu);
            if (dd < best)
            {
                best     = dd;
                bestArm  = arm;
                bestEdge = i;
                bestT    = tt;
            }
        }
    }
    if (bestArm < 0)
    {
        return -1;
    }
    const ledges::Edge& E    = map.edges[static_cast<za::SizeT>(bestEdge)];
    const float         hold = 0.45f + 1.2f * roll(e.seed, 31u);
    const float         hang = za::max(vr_ragdoll_active_env_hang.value, 0.1f) * hold * deathGains().duration;
    for (const int arm : {bestArm, 1 - bestArm})
    {
        EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm) || B3_IS_NON_NULL(h.joint) || c.now < h.noGrabUntil)
        {
            continue;
        }
        // (The other hand: the same lip, a shoulder's width along it towards its own side.)
        float tt = bestT;
        if (arm != bestArm)
        {
            const glm::vec3 su = shoulderOf(s, p, arm) * u;
            tt                 = za::clamp(glm::dot(su - E.a, E.dir), 0.f, E.len);
            if (glm::distance(E.point(tt), su) > ledgeReach * L * u)
            {
                continue;
            }
        }
        const glm::vec3 q = E.point(tt) - E.out * ledges::holdInset + glm::vec3{0.f, 0.f, ledges::holdLift};
        // The body under the hold: the world's, or a mover's over it.
        const EnvRay top = envCast(e, p, c, q / u + glm::vec3{0.f, 0.f, 4.f / u}, glm::vec3{0.f, 0.f, -10.f / u});
        if (!top.hit || top.loose || top.n.z < 0.6f)
        {
            continue;
        }
        h.mode      = Grip::Ledge;
        h.goal      = q / u + glm::vec3{0.f, 0.f, handOff / u};
        h.normal    = glm::vec3{0.f, 0.f, 1.f};
        h.on        = top.body;
        h.since     = c.now;
        h.touched   = -1.0;
        h.want      = 1.f;
        h.strength  = 1.f;
        h.holdUntil = c.now + hang; // (from the grab: holdOn keeps it)
        e.hung      = true;
        if (vr_debug_ragdoll.value)
        {
            Con_Printf("ragenv: %d %s hand reaches for a ledge's lip at %.0f %.0f %.0f (%.0f units from it), to hang %.2f s\n",
                       c.num,
                       armName(arm),
                       q.x,
                       q.y,
                       q.z,
                       glm::distance(q, limbEnd(s, p, arm) * u),
                       hang);
        }
    }
    return e.hung ? bestEdge : -1;
}

// A hand on its way to a hold (Lean, Ledge) or holding: grabbing once there, its upkeep (slid down as he weakens, let
// go on its load, timer or at the floor).
void keepHold(State& s, const Parts& p, const Context& c, int arm, float L)
{
    EnvHand&        h     = s.env.hand[static_cast<za::SizeT>(arm)];
    const glm::vec3 hand  = limbEnd(s, p, arm);
    const bool      ledge = h.mode == Grip::Ledge;
    if (B3_IS_NULL(h.joint))
    {
        // Its target gone on the way (a mover or fixture destroyed since): it lets go, or it would reach for ever.
        if (B3_IS_NULL(h.on) || !b3Body_IsValid(h.on))
        {
            letGo(s, arm, &c, "its hold gone");
            return;
        }
        // On its way: grabs once near the goal, or near the surface near it (the hold pulls it the rest of the way). A
        // lean's hand that hasn't got there (an arm can't reach far behind him) goes straight to the wall from where
        // it is.
        const float     off   = glm::dot(hand - h.goal, h.normal);
        const glm::vec3 along = (hand - h.goal) - h.normal * off;
        if (!ledge && c.now - h.since > 0.15)
        {
            h.goal = hand - h.normal * off;
        }
        // (A ledge's lip falling past: grabbed farther off the faster it goes, a quarter of an arm per m/s, its hold
        // pulling the hand in. A wall's: a little farther off than it was, the hold slapping the hand onto it; he is
        // falling meanwhile.)
        const float within = ledge ? za::clamp(0.25f * glm::length(glmv(b3Body_GetLinearVelocity(p.body[0]))), 0.25f, 1.f)
                                   : 0.35f;
        if (glm::length(hand - h.goal) < within * L || (off < 0.3f * L && glm::length(along) < 0.6f * L))
        {
            const glm::vec3 at = hand - h.normal * off; // (on the goal's plane: already handOff off the surface)
            if (!ledge)
            {
                h.holdUntil = c.now + 1.1 + 0.9 * static_cast<double>(roll(s.env.seed, 41u + static_cast<za::U32>(arm)));
            }
            else
            {
                h.holdUntil += c.now - h.since; // (the hang counted from the grab)
            }
            holdOn(s, p, c, arm, at, holdCap(s, c, h.mode));
        }
        else if (c.now - h.since > reachTime)
        {
            letGo(s,
                  arm,
                  &c,
                  va("out of reach: %.0f units off it, %.0f from the surface",
                     glm::length(hand - h.goal) * p.m2u,
                     off * p.m2u));
        }
        return;
    }
    if (!b3Joint_IsValid(h.joint) || !b3Body_IsValid(h.on))
    {
        letGo(s, arm, &c, "its hold gone");
        return;
    }
    h.load         = glm::length(glmv(b3Joint_GetConstraintForce(h.joint)));
    h.overSince    = h.load >= 0.95f * h.cap ? (h.overSince < 0.0 ? c.now : h.overSince) : -1.0;
    b3Transform fa = b3Joint_GetLocalFrameA(h.joint);
    if (!ledge)
    {
        // Sliding down as he weakens: faster as the hold goes on.
        const float speed = leanSlide * smooth01(static_cast<float>(c.now - h.touched) / 1.2f);
        const float step  = speed * c.dt;
        if (step > 0.f)
        {
            const glm::vec3 down = glm::inverse(fromB3(b3Body_GetRotation(h.on))) * glm::vec3{0.f, 0.f, -step};
            fa.p                 = b3v(glmv(fa.p) + down);
            b3Joint_SetLocalFrameA(h.joint, fa);
            h.slid += step;
        }
    }
    h.goal = glmv(b3Body_GetWorldPoint(h.on, fa.p));
    // (A climber pulling itself up: its arms give, folding as its pin carries it up (stiff, they would hold it down).)
    const bool pulling = s.climb.on && s.climb.phase != ClimbPhase::Hang;
    h.strength         = ledge ? (pulling ? climbArms : 0.9f)
                               : 0.75f - 0.35f * smooth01(static_cast<float>(c.now - h.touched) / 1.5f);
    const float floor  = floorAt(c, h.goal, L, h.goal.z - 2.f * L);
    if (h.overSince >= 0.0 && c.now - h.overSince > slipTime)
    {
        letGo(s, arm, &c, "its load");
    }
    else if (c.now > h.holdUntil)
    {
        letGo(s, arm, &c, "its time");
    }
    else if (!ledge && h.goal.z - floor < 0.3f * L)
    {
        letGo(s, arm, &c, "the floor");
    }
    else if (glm::distance(hand, h.goal) > 0.6f * L + (ledge ? h.gap : 0.f))
    {
        letGo(s, arm, &c, va("pulled away: the hand %.0f units off its hold", glm::distance(hand, h.goal) * p.m2u));
    }
    // (A ledge's lip is grabbed up to an arm off at speed, its hold pulling the hand in (above): pulled away only that
    // much farther than the hand has come in to it. From 0.6 of an arm alone, a knight falling at 3.6 m/s, its left
    // hand grabbing 25 units off, let go 0.01 s after its grab; on its other hand alone it lost its hold, climb_test
    // seeds 7, 9, 10, 2026-11-26.)
    h.gap = za::min(h.gap, glm::distance(hand, h.goal));
}

// ---- Guarding the head (vr_ragdoll_active_guard; vr_ragactive.hpp, Guard) ----
// A living one (staggering, falling, down, getting up) a hand swings at (QC VR_Guard_Frame): each arm reaches up before
// its face, a little towards the blow and to its own side, the forearms across it, over what leads its arms (a
// stagger's wheeling, a fall's bracing, a get-up's frames), eased in over guardIn, held, eased out over guardOut.
constexpr float guardIn  = 0.12f; // s
constexpr float guardOut = 0.25f; // s

void guardFrame(State& s, const Parts& p, const Context& c)
{
    Guard&    g    = s.guard;
    const int head = p.rig->head;
    if (!g.on)
    {
        return;
    }
    if (c.now > g.until + guardOut || head < 0 || cut(p, head) || s.mode == Mode::Dying || s.mode == Mode::Climbing)
    {
        g.on = false;
        for (int arm = 0; arm < 2; arm++)
        {
            s.reach[static_cast<za::SizeT>(arm)].weight = 0.f;
        }
        return;
    }
    const float     w      = smooth01(static_cast<float>(c.now - g.from) / guardIn) *
                             (1.f - smooth01(static_cast<float>(c.now - g.until) / guardOut));
    const float     L      = armLength(s, p);
    const glm::vec3 at     = glmv(b3Body_GetWorldCenter(p.body[head]));
    const int       chest  = chestOf(p);
    const glm::vec3 left   = bodyRot(p, chest) * glm::vec3{0.f, 1.f, 0.f};
    const glm::vec3 front  = bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f};
    glm::vec3       toward = g.threat - at;
    toward                 = glm::length(toward) > 1e-3f ? glm::normalize(toward) : front;
    // (Mostly before its face: the blow's way bends it, half.)
    glm::vec3 shield = front + toward;
    shield           = glm::length(shield) > 1e-3f ? glm::normalize(shield) : front;
    for (int arm = 0; arm < 2; arm++)
    {
        Reach& r = s.reach[static_cast<za::SizeT>(arm)];
        if (!limbWhole(s, p, arm))
        {
            continue;
        }
        r.goal     = at + shield * (0.35f * L) + left * ((arm == 0 ? 0.12f : -0.12f) * L);
        r.weight   = za::max(r.weight * (1.f - w), w);
        r.strength = za::max(r.strength, 0.9f);
    }
}

// ---- An armed one's gun arm aimed (vr_agrunt_ragfire, a prototype; vr_ragactive.hpp, Aim; docs/vr-port/RAGFIRE.md)
// ---- A living armed one firing as a ragdoll (QC VR_AG_RagFire, asked every frame while it may fire): the arm whose
// hand is nearest the gun's grip reaches from its shoulder along the way to its target, nearly straight, over what
// leads its arms (a stagger's wheeling, a fall's bracing, a struggle's), eased in over aimIn and out over aimOut. A
// guard runs over it (its head before its gun).
constexpr float aimIn      = 0.2f; // s
constexpr float aimOut     = 0.3f; // s
constexpr float wristLearn = 10.f; // 1/s: the gun's line in its hand's axes, learnt this fast (Aim::local)
constexpr float aimArmDrive = 2.f; // the aimed arm's springs' and motors' cap times this (a struggle's arm drive, 1..2.5)

void aimFrame(State& s, const Parts& p, const Context& c)
{
    Aim& a = s.aim;
    if (!a.on)
    {
        return;
    }
    const auto drop = [&s, &a]
    {
        if (a.arm >= 0)
        {
            s.reach[static_cast<za::SizeT>(a.arm)].weight = 0.f;
        }
        a.arm      = -1;
        a.hand     = -1;
        a.weight   = 0.f;
        a.viaGoals = false;
    };
    if (c.now > a.until + aimOut || s.mode == Mode::Dying || s.mode == Mode::Climbing)
    {
        drop();
        a.on = false;
        return;
    }
    int   arm  = -1;
    float best = 1e30f;
    for (int i = 0; i < 2; i++)
    {
        if (!limbWhole(s, p, i))
        {
            continue;
        }
        // The hands can cross in a struggle. Stay with the hand carrying the gun.
        if (a.gunArm == i)
        {
            arm = i;
            break;
        }
        const float d = glm::length(limbEnd(s, p, i) - a.grip);
        if (d < best)
        {
            best = d;
            arm  = i;
        }
    }
    if (arm != a.arm)
    {
        drop();
    }
    if (arm < 0)
    {
        return;
    }
    a.arm                    = arm;
    const int       u        = s.chain[static_cast<za::SizeT>(arm)][0];
    const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
    glm::vec3       to       = a.target - shoulder;
    if (glm::length(to) < 1e-3f)
    {
        return;
    }
    to            = glm::normalize(to);
    const float w = smooth01(static_cast<float>(c.now - a.from) / aimIn) *
                    (1.f - smooth01(static_cast<float>(c.now - a.until) / aimOut));
    Reach&      r = s.reach[static_cast<za::SizeT>(arm)];
    a.weight      = w;
    // Its wrist: the hand bone on the forearm (a ball: the soldier's, the enforcer's hand_l/_r), given the gun's line.
    // (Before the arm's reach: the arm points so the gun's line, not the forearm, meets the target: aimArmWay.)
    a.hand       = -1;
    const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
    for (int b = 0; b < p.count && glm::length(a.barrel) > 0.5f; b++)
    {
        if (p.rig->bones[b].parent == lo && p.rig->bones[b].joint == ragdoll::Joint::Ball && drivable(s, p, b))
        {
            a.hand = b;
            break;
        }
    }
    if (a.hand >= 0)
    {
        // (The gun is fixed in its hand: its line in the hand's axes, eased against the drawn pose's frame lag.)
        const glm::vec3 now = glm::inverse(bodyRot(p, a.hand)) * a.barrel;
        if (vr_debug_ragdoll.value >= 2.f && glm::length(a.local) > 0.5f)
        {
            Con_Printf("ragdbg: local off the drawn gun %.1f deg; barrel pitch %.0f\n",
                       glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(now), a.local), -1.f, 1.f))),
                       glm::degrees(za::atan2(a.barrel.z, za::sqrt(a.barrel.x * a.barrel.x + a.barrel.y * a.barrel.y))));
        }
        a.local = glm::length(a.local) < 0.5f ? now
                                              : glm::normalize(glm::mix(a.local, now, za::min(1.f, wristLearn * c.dt)));
    }
    a.viaGoals = vr_raggoals.value > 0.f; // (raggoals: the arm, wrist, torso and head as goals: aimGoals, goalsSolve)
    if (!a.viaGoals)
    {
        r.goal     = shoulder + aimArmWay(s, p, arm, shoulder, to) * (0.95f * limbLength(s, p, arm));
        r.weight   = za::max(r.weight * (1.f - w), w);
        r.strength = za::max(r.strength, za::clamp(a.strength, 0.f, 1.f));
    }
    if (vr_debug_ragdoll.value >= 2.f)
    {
        const glm::vec3 arm2 = limbEnd(s, p, arm) - shoulder;
        const float     off  = glm::length(arm2) > 1e-3f
                                   ? glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(arm2), to), -1.f, 1.f)))
                                   : 0.f;
        Con_Printf(
            "ragaim: arm %d mode %d weight %.2f strength %.2f hand %.2f m from its goal (arm %.2f m, %.0f deg off, "
            "%.0f for its gun), joints %.2f %.2f wrist %.2f, base %.2f\n",
            arm,
            static_cast<int>(s.mode),
            r.weight,
            r.strength,
            glm::length(limbEnd(s, p, arm) - r.goal),
            limbLength(s, p, arm),
            off,
            glm::degrees(za::acos(za::clamp(glm::dot(aimArmWay(s, p, arm, shoulder, to), to), -1.f, 1.f))),
            s.strength[static_cast<za::SizeT>(u)],
            s.strength[static_cast<za::SizeT>(lo)],
            a.hand >= 0 ? s.strength[static_cast<za::SizeT>(a.hand)] : -1.f,
            s.base);
        // (3: its shoulder joint's state: the cone's limit, its spring's target, its motor against its cap.)
        const b3JointId ju = s.joint[static_cast<za::SizeT>(u)];
        if (vr_debug_ragdoll.value >= 3.f && p.rig->bones[u].joint == ragdoll::Joint::Ball && B3_IS_NON_NULL(ju) &&
            b3Joint_IsValid(ju))
        {
            const b3Quat tq = b3SphericalJoint_GetTargetRotation(ju);
            Con_Printf("ragaim2: cone %.0f limit %.0f twist %.0f (%.0f..%.0f) target %.0f, motor %.2f of %.2f, spring %.1f Hz\n",
                       glm::degrees(b3SphericalJoint_GetConeAngle(ju)),
                       glm::degrees(b3SphericalJoint_GetConeLimit(ju)),
                       glm::degrees(b3SphericalJoint_GetTwistAngle(ju)),
                       glm::degrees(b3SphericalJoint_GetLowerTwistLimit(ju)),
                       glm::degrees(b3SphericalJoint_GetUpperTwistLimit(ju)),
                       glm::degrees(2.f * za::acos(za::clamp(za::abs(tq.s), 0.f, 1.f))),
                       glm::length(glmv(b3SphericalJoint_GetMotorTorque(ju))),
                       b3SphericalJoint_GetMaxMotorTorque(ju),
                       b3SphericalJoint_GetSpringHertz(ju));
        }
    }
}

// The aimed arm's wrist (driveReaches, after the arm's reach): its hand bone's target turned so the gun's line (Aim::local)
// meets the way from its grip to the target, from the forearm as it is now, eased with the aim; the joint's range clamps it
// (driveJoints: the soldier's wrist swings 30 degrees), its strength the aim's (driveJoints): a struggling arm, not a turret.
void aimWrist(const State&                             s,
              const Parts&                             p,
              za::Array<glm::quat, ragdoll::maxBones>& target,
              za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    const Aim& a = s.aim;
    if (!a.on || a.hand < 0 || a.weight <= 0.f || glm::length(a.local) < 0.5f)
    {
        return;
    }
    const auto h      = static_cast<za::SizeT>(a.hand);
    const int  parent = p.rig->bones[a.hand].parent;
    glm::vec3  want   = a.target - a.grip;
    if (glm::length(want) < 1e-3f)
    {
        return;
    }
    want                = glm::normalize(want);
    const glm::quat qh  = bodyRot(p, a.hand);
    const glm::quat qh2 = ragpose::between(qh * a.local, want) * qh;
    const glm::quat rel = glm::normalize(glm::inverse(bodyRot(p, parent)) * qh2);
    const float     w   = za::clamp(a.weight, 0.f, 1.f);
    target[h]           = glm::slerp(target[h], ragpose::nearTo(rel, target[h]), w);
    spin[h] *= 1.f - w;
}

// ---- An armed one's torso and head turned to its target as it aims lying (ragfire3; his words 2026-11-28) ----
// "When the grunt is down on his back, make him raise the torso a bit and look at the player. When the grunt is down on
// his sides, also make him move the torso and neck a bit so that he can face the player." Every armed humanoid's rig:
// the bones from its pelvis up to its head (its spine and chest: the torso; above its chest: its neck and head). While
// it aims lying (Aim on, its pelvis flat: none upright, staggering), its torso bends (on its back: a crunch, its chest
// up off the floor; on its front: an arch) and twists towards its target by at most vr_agrunt_ragfire_lift, shared over
// its spine's bones, at vr_agrunt_ragfire_torso's strength (a struggling body: it sags, gravity wins some), and its
// neck and head turn the rest of the way to look at it (each from its parent as it is now: half the neck, all the rest
// the head), at vr_agrunt_ragfire_head's; the joints' ranges clamp it (driveJoints). Eased with the aim: it relaxes as
// the aim does. Not held (a struggle's own torso and look lead), not swimming.
constexpr float bodyFlatFrom = 0.85f; // its pelvis's up axis's height (world z of a unit): under this it starts to count as lying
constexpr float bodyFlatTo   = 0.55f; // ... under this it lies (full weight)
constexpr float aimBodyDrive = 2.f; // the torso's springs' and motors' cap times this (as the aimed arm's: aimArmDrive)
constexpr float bodyProneFrom = 0.35f; // its pelvis's front's depth (minus world z of a unit): over this its torso's turn fades
constexpr float bodyProneTo   = 0.7f; // ... gone (on its front: its head alone)
constexpr float bodySpinRate  = 4.f;  // 1/s: its joints' motors' speed towards their targets, per radian off
constexpr float bodySpinMost  = 3.f;  // rad/s: ... at most
constexpr int   bodyChainMost = 8;

} // namespace

namespace detail
{

// A way `d` (in a bone's rest axes: x its front, y its left, z up its spine) as the turn that brings its front onto it:
// {bend (rad, about y: + forward, - back), twist (rad, about z: + to its left)}, the turn angleAxis(bend, y) *
// angleAxis(twist, z). What is behind its front: less than a right angle's bend, none straight behind it (softened by
// bendSoft: no flip between a bend and an arch as it passes behind); `prone` (it lies on its front): never a bend
// forward (its face into the floor).
constexpr float         bendSoft = 0.3f;
[[nodiscard]] glm::vec2 bendTwistTo(const glm::vec3& d, bool prone)
{
    const float len = glm::length(d);
    if (len < 1e-4f)
    {
        return glm::vec2{0.f};
    }
    const glm::vec3 u    = d / len;
    float           bend = za::atan2(-u.z, za::max(u.x, 0.f) + bendSoft);
    bend                 = prone ? za::min(bend, 0.f) : bend;
    const float twist    = za::atan2(u.y, za::sqrt(u.x * u.x + u.z * u.z));
    return glm::vec2{bend, twist};
}

[[nodiscard]] glm::quat bendTwist(float bend, float twist)
{
    return glm::angleAxis(bend, glm::vec3{0.f, 1.f, 0.f}) * glm::angleAxis(twist, glm::vec3{0.f, 0.f, 1.f});
}

// Bone `b`'s turn `q` (in its parent's rest space) kept within its joint's range as driveJoints clamps its target (a
// ball's cone and twist): what its spring will go to, the motor driven there too (aimBody's turnTo: driven past it, the
// motor fought the spring at its cap). A hinge's as it is.
[[nodiscard]] glm::quat withinJoint(const State& s, const Parts& p, int b, const glm::quat& q)
{
    const ragdoll::Bone& bone = p.rig->bones[b];
    if (bone.joint != ragdoll::Joint::Ball)
    {
        return q;
    }
    const auto      i = static_cast<za::SizeT>(b);
    const glm::quat j = ragpose::clampSwingTwist(ragpose::toJoint(bone, q),
                                                 s.lower[i] * 0.95f,
                                                 s.upper[i] * 0.95f,
                                                 s.coneY[i] * 0.95f);
    return glm::normalize(ragpose::jointFrameA(bone) * j * glm::inverse(ragpose::jointFrameB(bone)));
}

// The way (unit, from its shoulder) the aimed arm reaches so its gun's line meets `want` (a unit way) with its wrist
// within half its cone of its range's middle: `want` turned by the gun's angle off the limb (as the arm is now) less
// that half (agrunt3fix2, 2026-12-01: his
// promoted grips, 985374ebe, turn the grunt's gun 88 degrees and the enforcer's 57 across the hand; an arm reaching
// along the way to its target left its wrist's 30 degrees short and it never fired again, test 246). The wrist
// (aimWrist, the goals' Gun) turns only what is left. An arm with no gun's line (or its limb folded on its shoulder):
// `want`. (A fixed point: the arm swung there, the gun at the wrist's middle meets `want` and the way stays.)
constexpr int   armWaySteps = 16;       // aimArmWay's steps at most
constexpr float armWayClose = 0.99985f; // ... done when the gun is within a degree of `want` (its cosine)
constexpr float armWaySwingCost = 0.1f; // ... a way's swing from the arm as it is, against the gun's angle off (rad/rad)
constexpr int   armWayAround = 48;      // ... ways all round looked at
constexpr float armWayFine   = 0.2f;    // rad: ... then a finer look about the best, halving from this
constexpr float armWayFinest = 0.02f;   // rad: ... to this
glm::vec3       aimArmWay(const State& s, const Parts& p, int arm, const glm::vec3& shoulder, const glm::vec3& want)
{
    const Aim& a = s.aim;
    if (arm < 0 || arm > 1 || a.hand < 0 || a.hand >= p.count || glm::length(a.local) < 0.5f)
    {
        return want;
    }
    const int       lo   = s.chain[static_cast<za::SizeT>(arm)][1];
    const glm::vec3 limb = limbEnd(s, p, arm) - shoulder;
    if (lo < 0 || p.rig->bones[a.hand].parent != lo || glm::length(limb) < 1e-3f)
    {
        return want;
    }
    const ragdoll::Bone& wrist = p.rig->bones[a.hand];
    const glm::quat middle = glm::normalize(ragpose::jointFrameA(wrist) * glm::inverse(ragpose::jointFrameB(wrist)));
    const glm::vec3 gun    = glm::normalize(bodyRot(p, lo) * (middle * a.local));
    const glm::vec3 now    = glm::normalize(limb);
    // The arm's reach swings its upper bone the least way from where it is (reachTargets), within its shoulder's range
    // (driveJoints: withinJoint); the forearm and the gun go with it. The upper bone's turn from now for a reach along `w`.
    const int       u       = s.chain[static_cast<za::SizeT>(arm)][0];
    const int       up      = u >= 0 ? p.rig->bones[u].parent : -1;
    const bool      ranged  = u >= 0 && up >= 0 && drivable(s, p, u);
    const glm::quat qp      = ranged ? bodyRot(p, up) : glm::quat{1.f, 0.f, 0.f, 0.f};
    const glm::quat qu      = u >= 0 ? bodyRot(p, u) : glm::quat{1.f, 0.f, 0.f, 0.f};
    const auto      swingTo = [&](const glm::vec3& w)
    {
        const glm::quat free = ragpose::between(now, w);
        return ranged ? glm::normalize(
                            qp * withinJoint(s, p, u, glm::normalize(glm::inverse(qp) * (free * qu))) * glm::inverse(qu))
                      : free;
    };
    // (Its cost: the gun's angle off `want`, and a little for the swing: of two as good, the nearer.)
    const auto cost = [&](const glm::vec3& w)
    {
        const glm::quat q = swingTo(w);
        return za::acos(za::clamp(glm::dot(glm::normalize(q * gun), want), -1.f, 1.f)) +
               armWaySwingCost * za::acos(za::clamp(glm::dot(glm::normalize(q * now), now), -1.f, 1.f));
    };
    // (The wrist keeps half its cone of it: a gun near the forearm's line leaves the arm on the target's way, as before.)
    const float off  = za::acos(za::clamp(glm::dot(glm::normalize(swingTo(want) * gun), want), -1.f, 1.f));
    const float keep = 0.5f * za::max(s.lower[static_cast<za::SizeT>(a.hand)], 0.f);
    if (off <= keep)
    {
        return want;
    }
    // The way whose swing carries the gun nearest `want` (agrunt239, 2026-12-01: the gun's turn onto `want` put on the
    // limb instead, its swing carried the gun elsewhere: on its back with the revolver the arm reached into the floor
    // or past its shoulder's range, its gun 55 degrees off, and it never fired). First the way that would carry it
    // there with no range (each step turns the way by what the gun still misses), then the best of it, `want`, the arm
    // as it is and ways all round, then a finer look about the best.
    glm::vec3 w = now;
    for (int i = 0; i < armWaySteps; i++)
    {
        const glm::vec3 g = glm::normalize(ragpose::between(now, w) * gun);
        if (glm::dot(g, want) > armWayClose)
        {
            break;
        }
        w = glm::normalize(ragpose::between(g, want) * w);
    }
    glm::vec3  best     = w;
    float      bestCost = cost(w);
    const auto consider = [&](const glm::vec3& c)
    {
        const float k = cost(c);
        if (k < bestCost)
        {
            bestCost = k;
            best     = c;
        }
    };
    consider(want);
    consider(now);
    for (int i = 0; i < armWayAround; i++) // (a Fibonacci sphere's ways)
    {
        const float z = 1.f - (2.f * static_cast<float>(i) + 1.f) / static_cast<float>(armWayAround);
        const float r = za::sqrt(za::max(0.f, 1.f - z * z));
        const float t = static_cast<float>(i) * 2.39996323f;
        consider(glm::vec3{r * za::cos(t), r * za::sin(t), z});
    }
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): a k/16 step: no drift that changes the count
    for (float step = armWayFine; step > armWayFinest; step *= 0.5f)
    {
        const glm::vec3 side  = glm::normalize(za::abs(best.z) < 0.9f ? glm::cross(best, glm::vec3{0.f, 0.f, 1.f})
                                                                      : glm::cross(best, glm::vec3{1.f, 0.f, 0.f}));
        const glm::vec3 side2 = glm::cross(best, side);
        const glm::vec3 at    = best;
        consider(glm::angleAxis(step, side) * at);
        consider(glm::angleAxis(-step, side) * at);
        consider(glm::angleAxis(step, side2) * at);
        consider(glm::angleAxis(-step, side2) * at);
    }
    // (The way the arm can take: the best's swing kept within the shoulder's range.)
    const glm::vec3 to     = glm::normalize(swingTo(best) * now);
    const float     across = za::acos(za::clamp(glm::dot(want, to), -1.f, 1.f));
    if (across < 1e-4f)
    {
        return want;
    }
    return glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, ragpose::between(want, to), (off - keep) / off) * want);
}

} // namespace detail

namespace
{

void aimBody(State&                                   s,
             const Parts&                             p,
             za::Array<glm::quat, ragdoll::maxBones>& target,
             za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    Aim& a       = s.aim;
    a.bodyWeight = a.torsoWeight = 0.f;
    a.bodyBones = a.neckBones = 0u;
    const float torsoK        = za::clamp(vr_agrunt_ragfire_torso.value, 0.f, 1.f);
    const float headK         = za::clamp(vr_agrunt_ragfire_head.value, 0.f, 1.f);
    const int   head          = p.rig->head;
    // (Lying: limp on the floor or its fall's; never a stagger's or a get-up's balance, a climb, a swim, a death.)
    if (!a.on || a.weight <= 0.f || s.struggle.on || (s.mode != Mode::Limp && s.mode != Mode::Falling) || head <= 0 ||
        head >= p.count || cut(p, head) || (torsoK <= 0.f && headK <= 0.f))
    {
        return;
    }
    const float upZ  = za::abs((bodyRot(p, 0) * glm::vec3{0.f, 0.f, 1.f}).z);
    const float flat = 1.f - smooth01((upZ - bodyFlatTo) / (bodyFlatFrom - bodyFlatTo));
    const float w    = za::clamp(a.weight, 0.f, 1.f) * flat;
    if (w < 0.01f)
    {
        return;
    }
    const glm::vec3 look = glm::length(a.look) > 1e-3f ? a.look : a.target;
    // Its joint's motor driven towards its target (measured: left at rest, the motor held each joint still at its cap
    // against its spring, Box3D's spring soft, and gravity won: its chest never left the floor at any strength); the
    // motor's cap (its strength, driveJoints) limits it: a body that struggles, not a crane.
    const auto turnTo = [&](int b, float weight)
    {
        const auto      bi    = static_cast<za::SizeT>(b);
        const glm::quat rel   = glm::normalize(glm::inverse(bodyRot(p, p.rig->bones[b].parent)) * bodyRot(p, b));
        glm::vec3       v     = ragpose::rotationVector(target[bi] * glm::inverse(rel)) * bodySpinRate;
        const float     speed = glm::length(v);
        v                     = speed > bodySpinMost ? v * (bodySpinMost / speed) : v;
        spin[bi]              = glm::mix(spin[bi], v, weight);
    };
    // Its chain, head first, down to (not) its pelvis; its chest's place in it (its torso from there down).
    za::Array<int, bodyChainMost> chain{};
    int                           n = 0, chestAt = -1;
    const int                     chest = chestOf(p);
    for (int b = head; b > 0 && n < bodyChainMost; b = p.rig->bones[b].parent)
    {
        chestAt                            = b == chest ? n : chestAt;
        chain[static_cast<za::SizeT>(n++)] = b;
    }
    const int neckEnd = chestAt >= 0 ? chestAt : 1; // (chain[0..neckEnd): the neck and head; the rest the torso)
    // The torso: its bend and twist towards the target from its pelvis, at most vr_agrunt_ragfire_lift, shared out.
    const float     most     = glm::radians(za::clamp(vr_agrunt_ragfire_lift.value, 0.f, 90.f));
    const glm::vec3 chestMid = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const float     frontZ   = (bodyRot(p, 0) * glm::vec3{1.f, 0.f, 0.f}).z; // (its pelvis's front: down on its front)
    const bool      prone    = frontZ < -0.5f;
    const glm::vec2 bt       = bendTwistTo(glm::inverse(bodyRot(p, 0)) * (look - chestMid), prone);
    int             torsoBones = 0;
    for (int i = neckEnd; i < n; i++)
    {
        torsoBones += drivable(s, p, chain[static_cast<za::SizeT>(i)]) ? 1 : 0;
    }
    // (On its front its torso lies still, its head alone lifts: measured, its torso's arch and twist there took its gun
    // arm, under it or behind it, further off its target: a staggered grunt's 70 degrees to 130.)
    const float torsoW = w * (1.f - smooth01((-frontZ - bodyProneFrom) / (bodyProneTo - bodyProneFrom)));
    a.torsoWeight      = 0.f;
    if (torsoK > 0.f && torsoBones > 0 && torsoW >= 0.01f)
    {
        a.torsoWeight = torsoW;
        // (From its pelvis up: each bone its share of what is left, within its joint's range, the rest to the next: the
        // grunt's chest's cone sits forward of its rest, its bend there a few degrees.)
        glm::vec2 left{za::clamp(bt.x, -most, most), za::clamp(bt.y, -most, most)};
        int       bonesLeft = torsoBones;
        for (int i = n - 1; i >= neckEnd; i--)
        {
            const int b = chain[static_cast<za::SizeT>(i)];
            if (!drivable(s, p, b))
            {
                continue;
            }
            const glm::vec2 want = left / static_cast<float>(za::max(bonesLeft--, 1));
            const glm::quat q    = withinJoint(s, p, b, bendTwist(want.x, want.y));
            const glm::vec3 f    = q * glm::vec3{1.f, 0.f, 0.f};
            left -= glm::vec2{za::atan2(-f.z, f.x), za::atan2(f.y, glm::length(glm::vec2{f.x, f.z}))};
            const auto bi = static_cast<za::SizeT>(b);
            target[bi]    = glm::normalize(glm::slerp(target[bi], ragpose::nearTo(q, target[bi]), torsoW));
            turnTo(b, torsoW);
            a.bodyBones |= 1u << b;
        }
    }
    // The neck and head: each turned from its parent as it is now towards the target (the neck half the way, the head
    // the rest), the joints' ranges clamping them.
    for (int i = neckEnd - 1; i >= 0 && headK > 0.f; i--)
    {
        const int b = chain[static_cast<za::SizeT>(i)];
        if (!drivable(s, p, b))
        {
            continue;
        }
        const ragdoll::Bone& bone = p.rig->bones[b];
        const glm::vec2 lt = bendTwistTo(glm::inverse(bodyRot(p, bone.parent)) * (look - worldPoint(p, b, bone.pivot)),
                                         prone);
        const float     part = i == 0 ? 1.f : 0.5f;
        const auto      bi   = static_cast<za::SizeT>(b);
        const glm::quat q    = withinJoint(s, p, b, bendTwist(lt.x * part, lt.y * part));
        target[bi]           = glm::normalize(glm::slerp(target[bi], ragpose::nearTo(q, target[bi]), w));
        turnTo(b, w);
        a.bodyBones |= 1u << b;
        a.neckBones |= 1u << b;
    }
    a.bodyWeight = w;
    if (vr_debug_ragdoll.value >= 2.f)
    {
        const glm::vec3 face = bodyRot(p, head) * glm::vec3{1.f, 0.f, 0.f};
        const glm::vec3 to   = look - glmv(b3Body_GetWorldCenter(p.body[head]));
        const float     off  = glm::length(to) > 1e-3f
                                   ? glm::degrees(za::acos(za::clamp(glm::dot(face, glm::normalize(to)), -1.f, 1.f)))
                                   : 0.f;
        Con_Printf(
            "ragbody: flat %.2f weight %.2f, its torso's bend %.0f twist %.0f deg wanted (%d bones), its face %.0f deg "
            "off its target\n",
            flat,
            w,
            glm::degrees(bt.x),
            glm::degrees(bt.y),
            torsoBones,
            off);
        // (3: each bone's turn from its parent now against its target (deg off), its strength.)
        for (int i = 0; i < n && vr_debug_ragdoll.value >= 3.f; i++)
        {
            const int       b   = chain[static_cast<za::SizeT>(i)];
            const auto      bi  = static_cast<za::SizeT>(b);
            const glm::quat rel = glm::inverse(bodyRot(p, p.rig->bones[b].parent)) * bodyRot(p, b);
            const float offT    = glm::degrees(2.f * za::acos(za::clamp(za::abs(glm::dot(rel, target[bi])), 0.f, 1.f)));
            const glm::vec3 f   = rel * glm::vec3{1.f, 0.f, 0.f};
            Con_Printf("ragbody2: %s now bend %.0f twist %.0f, target %.0f deg off, strength %.2f\n",
                       p.rig->bones[b].name,
                       glm::degrees(za::atan2(-f.z, f.x)),
                       glm::degrees(za::atan2(f.y, f.x)),
                       offT,
                       s.strength[bi]);
            const b3JointId j = s.joint[bi];
            if (p.rig->bones[b].joint == ragdoll::Joint::Ball && B3_IS_NON_NULL(j) && b3Joint_IsValid(j))
            {
                const b3Quat tq = b3SphericalJoint_GetTargetRotation(j);
                Con_Printf("ragbody3: %s cone %.0f limit %.0f twist %.0f (%.0f..%.0f) target %.0f, motor %.1f of %.1f, spring %.1f Hz\n",
                           p.rig->bones[b].name,
                           glm::degrees(b3SphericalJoint_GetConeAngle(j)),
                           glm::degrees(b3SphericalJoint_GetConeLimit(j)),
                           glm::degrees(b3SphericalJoint_GetTwistAngle(j)),
                           glm::degrees(b3SphericalJoint_GetLowerTwistLimit(j)),
                           glm::degrees(b3SphericalJoint_GetUpperTwistLimit(j)),
                           glm::degrees(2.f * za::acos(za::clamp(za::abs(tq.s), 0.f, 1.f))),
                           glm::length(glmv(b3SphericalJoint_GetMotorTorque(j))),
                           b3SphericalJoint_GetMaxMotorTorque(j),
                           b3SphericalJoint_GetSpringHertz(j));
            }
        }
    }
}

// A living one's fall (drive(): a shove's knockdown, a stagger gone over, a throw; fallFrame's arms bracing): another
// monster near a hand as it goes, the first second (by vr_ragdoll_active_grab's chance, rolled once a fall): it grabs
// at it (fallFrame takes that arm's reach from its hand), held a moment, let go once it lands. Its hands' other holds
// let go (envStandDown's).
void fallEnv(State& s, const Parts& p, const Context& c)
{
    Env&        e = s.env;
    const Fall& f = s.fall;
    const float L = armLength(s, p);
    if (!e.started)
    {
        e.started = true;
        e.living  = true;
        e.on      = false;
        e.seed    = hash(static_cast<za::U32>(c.num), static_cast<za::U32>(s.begun * 72.0)) ^
                    static_cast<za::U32>(za::max(vr_ragdoll_active_seed.value, 0.f)) * 2246822519u;
        e.baseAt  = s.base;
    }
    for (int arm = 0; arm < 2; arm++)
    {
        const EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
        if (h.mode == Grip::Grab && limbWhole(s, p, arm) && f.landed < 0.f && !h.struck)
        {
            keepGrab(s, p, c, arm, L);
        }
        else if (h.mode != Grip::None)
        {
            letGo(s,
                  arm,
                  &c,
                  !limbWhole(s, p, arm) ? "cut"
                  : h.struck            ? "hit"
                  : f.landed >= 0.f     ? "landed"
                                        : "falling");
        }
    }
    e.lean           = false;
    e.curl           = 0.f;
    e.reached        = 0;
    const float t    = static_cast<float>(c.now - s.begun);
    const bool  idle = e.hand[0].mode == Grip::None && e.hand[1].mode == Grip::None;
    if (!idle || e.grabs > 0 || f.landed >= 0.f || t - f.since > 1.f || L <= 0.f ||
        vr_ragdoll_active_env.value == 0.f || ++e.frame % envEvery != 1 ||
        (!c.grabSure && roll(e.seed ^ static_cast<za::U32>(f.since * 72.f), 62u) >= vr_ragdoll_active_grab.value))
    {
        return;
    }
    const int       chest   = chestOf(p);
    const glm::vec3 chestAt = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const glm::vec3 v       = glmv(b3Body_GetLinearVelocity(p.body[chest]));
    if (glm::length(v) > 0.8f && findGrab(s, p, c, chestAt, v, L))
    {
        e.on = true; // (its traces and debug lines)
    }
}

} // namespace

namespace detail
{

// Another machine leads from here: a struggle gives way.
void struggleGivesWay(State& s)
{
    s.struggle.on = false;
    if (s.mode == Mode::Struggle)
    {
        setMode(s, Mode::Limp);
    }
}

// A living one's fall (drive(): a shove's knockdown, a stagger gone over, a throw) past a lip near a hand: it grabs it,
// its fall over, a climb from here (vr_ragdoll_active_pullup above 0; Grab Ledges on). Once a fall.
void livingLedge(State& s, const Parts& p, const Context& c)
{
    Env& e = s.env;
    if (!c.ledges || c.carried || vr_ragdoll_active_pullup.value <= 0.f || vr_ragdoll_active_env.value == 0.f ||
        vr_ragdoll_active_env_ledge.value == 0.f || s.climb.on)
    {
        return;
    }
    const float L = armLength(s, p);
    if (L <= 0.f)
    {
        return;
    }
    if (!e.started)
    {
        e.started = true;
        e.living  = true;
        e.on      = false;
        e.seed    = hash(static_cast<za::U32>(c.num), static_cast<za::U32>(s.begun * 72.0)) ^
                    static_cast<za::U32>(za::max(vr_ragdoll_active_seed.value, 0.f)) * 2246822519u;
        e.baseAt  = s.base;
    }
    if (!e.living || e.hung || ++e.frame % envEvery != 1)
    {
        return;
    }
    const int       chest   = chestOf(p);
    const glm::vec3 pelvis  = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 chestAt = glmv(b3Body_GetWorldCenter(p.body[chest]));
    const float     m0 = b3Body_GetMass(p.body[0]), mc = b3Body_GetMass(p.body[chest]);
    const float     vz = (b3Body_GetLinearVelocity(p.body[0]).z * m0 + b3Body_GetLinearVelocity(p.body[chest]).z * mc) /
                         za::max(m0 + mc, 1e-3f);
    if (vz > -0.8f)
    {
        return;
    }
    e.probes       = 0;
    const int edge = findLedge(s, p, c, pelvis, chestAt, L);
    if (edge < 0)
    {
        return;
    }
    const ledges::Edge& E = c.ledges->edges[static_cast<za::SizeT>(edge)];
    Climb&              k = s.climb;
    k                     = Climb{};
    k.on                  = true;
    k.phase               = ClimbPhase::Hang;
    k.since = k.since0 = c.now;
    k.pulls            = roll(e.seed, 51u) < za::clamp(vr_ragdoll_active_pullup.value, 0.f, 1.f);
    k.out              = levelDir(E.out);
    glm::vec3 sum{0.f};
    int       n = 0;
    for (EnvHand& h : e.hand)
    {
        if (h.mode == Grip::Ledge)
        {
            sum += h.goal;
            n++;
            h.holdUntil = k.pulls ? c.now + 30.0 : h.holdUntil; // (pulling: held until it is over)
        }
    }
    k.lip  = sum / static_cast<float>(za::max(n, 1));
    k.edge = k.lip;
    k.top  = k.lip.z;
    e.on   = true;
    setMode(s, Mode::Climbing);
    // Its fall over; strong while it hangs and climbs (its arms most, its legs hanging), towards its standing frame
    // (the classes' first: stand1): straightened out, not hanging in the crouch or the pain it fell in.
    s.fall.on                                      = false;
    const float t                                  = static_cast<float>(c.now - s.begun);
    s.clip                                         = Clip{0, 0, 0.f, c.now, 10.f};
    s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.9f, 0.9f, t, t};
    s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{0.6f, 0.6f, t, t};
    s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.6f, 0.6f, t, t};
    s.fade[static_cast<za::SizeT>(Channel::Legs)]  = Fade{0.3f, 0.3f, t, t};
    for (Reach& r : s.reach)
    {
        r.weight = 0.f;
    }
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("climb: %d falling at %.1f m/s grabs a ledge's lip (%d hands) at %.0f %.0f %.0f: %s\n",
                   c.num,
                   -vz,
                   n,
                   k.lip.x * p.m2u,
                   k.lip.y * p.m2u,
                   k.lip.z * p.m2u,
                   k.pulls ? "to pull itself up" : "to hang, then drop");
    }
}

} // namespace detail

namespace
{

namespace
{

// envFrame's working state, from phase to phase (envFrame below: its phases in order).
struct EnvWork
{
    Env*         e{nullptr};
    const Death* d{nullptr};
    glm::vec3    up{};
    float        L{};
    int          chest{};
    glm::vec3    pelvis{};
    glm::vec3    chestAt{};
    float        m0{};
    float        mc{};
    glm::vec3    v{};
    float        speed{};
    glm::vec3    front{};
    glm::vec3    left{};
    bool         off{};
    bool         done{};
    bool         brace{};
    bool         lean{};
    bool         ledge{};
    bool         grab{};
    float        under{};
};

// Each hand's mode kept up, or let go.
void envHands(EnvWork& wk, State& s, const Parts& p, const Context& c)
{
    Env&         e       = *wk.e;
    const Death& d       = *wk.d;
    glm::vec3&   up      = wk.up;
    float&       L       = wk.L;
    int&         chest   = wk.chest;
    glm::vec3&   pelvis  = wk.pelvis;
    glm::vec3&   chestAt = wk.chestAt;
    float&       m0      = wk.m0;
    float&       mc      = wk.mc;
    bool&        off     = wk.off;
    bool&        done    = wk.done;
    for (int arm = 0; arm < 2; arm++)
    {
        EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
        if (h.mode == Grip::None)
        {
            continue;
        }
        const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
        if (!limbWhole(s, p, arm))
        {
            letGo(s, arm, &c, "cut");
        }
        else if (done)
        {
            letGo(s, arm, &c, off ? "off" : d.crawlFrom >= 0.0 || d.rollFrom >= 0.0 ? "crawling" : "blasted");
        }
        else if (s.partScale[static_cast<za::SizeT>(lo)] < 0.5f)
        {
            letGo(s, arm, &c, "taken by a hand");
        }
        else if (h.struck)
        {
            const bool      lip = h.mode == Grip::Ledge;
            const glm::vec3 way = h.hitWay;
            letGo(s, arm, &c, "hit");
            if (lip) // (ledgebreak: knocked off its lip: the hand jerks away from the hit, and grabs no lip a moment)
            {
                h.noGrabUntil      = c.now + za::max(vr_ragdoll_active_ledge_hit_cooldown.value, 0.f);
                const glm::vec3 to = glm::length(way) > 1e-4f ? glm::normalize(way) : glm::vec3{0.f, 0.f, -1.f};
                const float     m  = b3Body_GetMass(p.body[lo]);
                b3Body_ApplyLinearImpulseToCenter(p.body[lo],
                                                  b3v(to * (m * za::max(vr_ragdoll_active_ledge_hit_jerk.value, 0.f))),
                                                  true);
                e.knocked++;
                if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
                {
                    Con_Printf("ragenv: %d %s hand knocked off the ledge (%d hands knocked off), no grab for %.2f s\n",
                               c.num,
                               armName(arm),
                               e.knocked,
                               za::max(vr_ragdoll_active_ledge_hit_cooldown.value, 0.f));
                }
            }
        }
        else if (h.mode == Grip::Catch)
        {
            const glm::vec3 hand = limbEnd(s, p, arm);
            if (h.touched < 0.0)
            {
                // Reaching: landed once the hand is near the surface (or late).
                const float above = glm::dot(hand - h.goal, h.normal);
                if (above < 0.12f * L || c.now - h.since > 2.0 * catchAhead)
                {
                    h.touched = c.now;
                    h.goal    = hand - h.normal * za::max(above, 0.f);
                }
            }
            else
            {
                // Landed: the push gives (the arms' strength eased off), then the hand goes back to the death's way.
                const float k = static_cast<float>(c.now - h.touched) / catchGive;
                h.strength    = 0.8f * (1.f - smooth01(k)) + 0.1f;
                if (k > 1.6f)
                {
                    letGo(s, arm, &c, "landed");
                }
            }
        }
        else if (h.mode == Grip::Brace)
        {
            // A prop: pressed on, never held; the strength fades over a second. (Not there yet: straight to it from
            // where the hand is.)
            const float     k     = static_cast<float>(c.now - h.since);
            const glm::vec3 hand  = limbEnd(s, p, arm);
            const float     above = glm::dot(hand - h.goal, h.normal);
            if (k > 0.3f && above > 0.f)
            {
                h.goal = hand - h.normal * above;
            }
            h.strength = 0.8f - 0.6f * smooth01((k - 0.4f) / 0.8f);
            if (k > 1.4f)
            {
                letGo(s, arm, &c, "its time");
            }
        }
        else if (h.mode == Grip::Grab)
        {
            keepGrab(s, p, c, arm, L);
        }
        else if (h.mode == Grip::Lean || h.mode == Grip::Ledge)
        {
            keepHold(s, p, c, arm, L);
        }
    }
    // A living one hanging from its ledge: its climb.
    if (s.climb.on)
    {
        climbFrame(s, p, c, L);
    }
    // The lean: the pelvis drawn weakly to the wall (not a prop's), fading; his knees give (startLean).
    if (e.lean && !done && c.now - e.leanFrom < leanPull)
    {
        const float     gap = glm::dot(pelvis - e.wallAt, e.wallN);
        const glm::vec3 to  = -levelDir(e.wallN);
        if (gap > 0.2f * L && glm::length(to) > 0.f)
        {
            const float f = 0.25f * s.totalMass * c.gravity *
                            (1.f - smooth01(static_cast<float>(c.now - e.leanFrom) / leanPull));
            pushPart(p, 0, to * f);
        }
    }
    // The slide: his back (or side) against the wall, his fall slowed to a slide down it (its friction and his legs as
    // they give): his pelvis's and chest's sinking held to slideSpeed by at most vr_ragdoll_active_env_slide body
    // weights, fading. (Not once he has toppled off it: his chest away from the wall.)
    const float slideMost = za::max(vr_ragdoll_active_env_slide.value, 0.f);
    if (e.lean && !done && slideMost > 0.f && c.now - e.leanFrom < slideTime &&
        glm::dot(chestAt - e.wallAt, e.wallN) < slideNear * L)
    {
        const float fade = 1.f - smooth01(static_cast<float>(c.now - e.leanFrom) / slideTime);
        const float cap  = slideMost * s.totalMass * c.gravity * fade / za::max(m0 + mc, 1e-3f);
        for (const int b : {0, chest})
        {
            const float vz = b3Body_GetLinearVelocity(p.body[b]).z;
            const float m  = b3Body_GetMass(p.body[b]);
            if (vz < -slideSpeed)
            {
                pushPart(p, b, up * za::min(m * (-slideSpeed - vz) / slideGive, cap * m));
            }
        }
    }
}

// When a dying one's legs begin to give way (s since his death began): at once in his death animation; past a
// procedural death's stagger (staggerDies) or stumble (his legs' fade).
[[nodiscard]] float legsGiveAt(const State& s)
{
    const Death& d = s.death;
    if (!d.proc)
    {
        return 0.f;
    }
    return d.staggered ? static_cast<float>(za::max(d.gaveAt - s.begun, 0.0))
                       : s.fade[static_cast<za::SizeT>(Channel::Legs)].t0;
}

// The floor under his pelvis (one query a frame: the sense's and the tumble's below).
void envSense(EnvWork& wk, State& s, const Parts& p, const Context& c, float t)
{
    Env&       e       = *wk.e;
    glm::vec3& up      = wk.up;
    float&     L       = wk.L;
    glm::vec3& pelvis  = wk.pelvis;
    glm::vec3& chestAt = wk.chestAt;
    glm::vec3& v       = wk.v;
    float&     speed   = wk.speed;
    glm::vec3& front   = wk.front;
    glm::vec3& left    = wk.left;
    bool&      brace   = wk.brace;
    bool&      lean    = wk.lean;
    bool&      ledge   = wk.ledge;
    bool&      grab    = wk.grab;
    float&     under   = wk.under;
    under              = c.floorBelow ? c.floorBelow(pelvis, 3.f * L) : -1e30f;
    if (!e.floorSet && under > -1e29f)
    {
        e.floorSet = true;
        e.floorAt  = under;
    }
    // Sense: every few frames.
    if ((brace || lean || ledge || grab) && e.frame % envEvery == 1)
    {
        e.probes            = 0;
        const bool holding  = B3_IS_NON_NULL(e.hand[0].joint) || B3_IS_NON_NULL(e.hand[1].joint);
        const bool reaching = e.hand[0].mode == Grip::Catch || e.hand[1].mode == Grip::Catch;
        // (Still up, for a lean: his chest an arm's length over the floor at least, his pelvis not far over it: on his
        // feet, not falling past a wall. Or thrown up off the floor he stood on by the kill (a super shotgun's blast
        // slams him up against the wall): higher, over that same floor.)
        const bool sameFloor = e.floorSet && za::abs(under - e.floorAt) < 0.5f * L;
        const bool upright   = chestAt.z - under > 0.9f * L &&
                               (pelvis.z - under < 1.6f * L || (sameFloor && pelvis.z - under < 2.6f * L));
        // Another monster near a hand as he falls (the first second from his legs giving way): he grabs at it.
        if (grab && speed > 0.8f && !holding && !reaching && t - legsGiveAt(s) < 1.2f && findGrab(s, p, c, chestAt, v, L))
        {
            e.nextCatch = c.now + 0.6; // (no catch while it reaches)
        }
        // Along his fall: a surface he meets soon.
        if (speed > 0.8f && !holding && !reaching && c.now >= e.nextCatch)
        {
            const glm::vec3 dir = v / speed;
            const float     in  = 0.3f * L; // (from a little inside him)
            const float     len = za::clamp(speed * catchAhead + 0.5f * L, 0.5f * L, 8.f * L) + in;
            EnvRay          r   = envCast(e, p, c, chestAt - dir * in, dir * len);
            r.dist              = za::max(r.dist - in, 0.f);
            if (r.hit && glm::dot(r.n, dir) < -0.35f)
            {
                const bool wall = za::abs(r.n.z) < 0.6f;
                // (Ahead of him or beside him; the floor only falling forwards: not slumping, not on his back.)
                if (glm::dot(front, dir) > (wall ? -0.15f : 0.3f) && brace)
                {
                    startCatch(s, p, c, r, v, chestAt, left, L, speed); // (ahead of him or beside)
                }
                // (Thrown into it by the kill, his pelvis maybe off the floor: not falling down past it but across to it.)
                else if (wall && lean && (upright || (sameFloor && chestAt.z - under > 0.9f * L && v.z > -0.6f * speed)) &&
                         !e.leaned && t < leanWithin)
                {
                    startLean(s, p, c, r, 3, L, t); // (falling back into it)
                }
            }
        }
        // All round him, a sixth of the way round each time from behind him (a dying torso is often twisted from the
        // way he faced): a wall he dies against.
        if (lean && upright && !e.leaned && !holding && t < leanWithin)
        {
            const int k         = (e.frame / envEvery) % 6;
            glm::vec3 back      = -levelDir(front);
            back                = glm::length(back) > 0.f ? back : glm::vec3{1.f, 0.f, 0.f};
            const glm::vec3 dir = glm::angleAxis(static_cast<float>(k) * 1.0471976f, up) * back;
            // (From a little inside his body: his back against the wall, the chest's middle may be past its face.)
            const float in = 0.3f * L;
            const float len = 1.5f * L + in; // (the shoulder is beside the chest: an arm reaches that far from its middle)
            EnvRay r = envCast(e, p, c, chestAt - dir * in, dir * len);
            if (!r.hit)
            {
                // (Slammed into it by the kill, his chest may start inside the wall, where a ray meets nothing: from
                // his pelvis too.)
                r = envCast(e, p, c, pelvis - dir * in, dir * len);
            }
            if (r.hit && za::abs(r.n.z) < 0.5f && glm::dot(r.n, -dir) > 0.5f)
            {
                const float side = glm::dot(dir, levelDir(left));
                startLean(s,
                          p,
                          c,
                          r,
                          k == 0                      ? 0
                          : side > 0.5f               ? 1
                          : side < -0.5f              ? 2
                          : glm::dot(dir, back) > 0.f ? 0
                                                      : 4,
                          L,
                          t);
            }
        }
        // Falling past a ledge's lip near a hand.
        if (ledge && !e.hung && v.z < -0.8f)
        {
            findLedge(s, p, c, pelvis, chestAt, L);
        }
    }
}

// Tumbling (nothing to catch, nothing held): curled up, the arms in, the knees up.
void envTumble(EnvWork& wk, const Parts& p, const Context& c, float t)
{
    Env&            e      = *wk.e;
    float&          L      = wk.L;
    int&            chest  = wk.chest;
    glm::vec3&      pelvis = wk.pelvis;
    float&          speed  = wk.speed;
    bool&           brace  = wk.brace;
    float&          under  = wk.under;
    const glm::vec3 w      = glmv(b3Body_GetAngularVelocity(p.body[chest]));
    bool            busy   = false;
    for (const EnvHand& h : e.hand)
    {
        busy = busy || (h.mode != Grip::None && h.mode != Grip::Curl);
    }
    // (Off the floor: not the spin of a body settling or thrown down at its death.)
    const bool  airborne = pelvis.z - under > 0.8f * L;
    const float curlWant = brace && !busy && airborne && t > 0.3f && glm::length(w) > 5.f && speed > 2.f ? 0.8f : 0.f;
    e.curl += (curlWant - e.curl) * (1.f - za::exp(-c.dt / 0.15f));
    e.curl = e.curl < 0.01f && curlWant == 0.f ? 0.f : e.curl;
}

// The reaches: each hand's eased to what it wants, over the targets (the death's reach on that limb replaced).
void envReaches(EnvWork& wk, State& s, const Parts& p, const Context& c, za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    Env&         e       = *wk.e;
    const Death& d       = *wk.d;
    glm::vec3&   up      = wk.up;
    float&       L       = wk.L;
    glm::vec3&   pelvis  = wk.pelvis;
    glm::vec3&   chestAt = wk.chestAt;
    glm::vec3&   front   = wk.front;
    glm::vec3&   left    = wk.left;
    bool&        done    = wk.done;
    za::U8       reached = 0;
    const auto   apply   = [&](int limb, const glm::vec3& goal, float weight, float strength)
    {
        Reach& r   = s.reach[static_cast<za::SizeT>(limb)];
        r.goal     = goal;
        r.weight   = weight;
        r.strength = strength;
        reachTargets(s, p, limb, s.target);
        for (int j = 0; j < 2; j++)
        {
            const int b = s.chain[static_cast<za::SizeT>(limb)][static_cast<za::SizeT>(j)];
            if (b >= 0)
            {
                spin[static_cast<za::SizeT>(b)] *= 1.f - za::clamp(weight, 0.f, 1.f);
            }
        }
        reached |= static_cast<za::U8>(1u << limb);
    };
    for (int arm = 0; arm < 2; arm++)
    {
        EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
        // (Not once done (crawling, blasted): its hands let go each frame, it would curl them again: a "lets go" a frame.)
        if (e.curl > 0.f && !done && (h.mode == Grip::None || h.mode == Grip::Curl) && limbWhole(s, p, arm))
        {
            h.mode     = Grip::Curl;
            h.goal     = chestAt + front * (0.3f * L) + up * (0.2f * L) + left * ((arm == 0 ? 0.12f : -0.12f) * L);
            h.want     = e.curl;
            h.strength = 0.6f;
        }
        else if (h.mode == Grip::Curl)
        {
            h.mode = Grip::None;
            h.want = 0.f;
        }
        const float rate = h.want > h.weight ? 0.1f : 0.25f;
        h.weight += (h.want - h.weight) * (1.f - za::exp(-c.dt / rate));
        h.weight = h.want == 0.f && h.weight < 0.01f ? 0.f : h.weight;
        // (An armed one's aimed gun arm, vr_agrunt_ragfire: aimFrame's reach, not this one's.)
        if (h.weight > 0.f && limbWhole(s, p, arm) && !(s.aim.on && s.aim.arm == arm))
        {
            apply(arm, h.goal, h.weight, h.strength * za::max(vr_ragdoll_active_env_arms.value, 0.f));
        }
    }
    if (e.curl > 0.f)
    {
        const glm::vec3 spine = glm::length(chestAt - pelvis) > 1e-4f ? glm::normalize(chestAt - pelvis) : up;
        for (int leg = 2; leg < 4; leg++)
        {
            if (d.stepLeg != leg && limbWhole(s, p, leg))
            {
                const float len = limbLength(s, p, leg);
                apply(leg, pelvis + front * (0.35f * len) - spine * (0.45f * len), e.curl, 0.6f);
            }
        }
    }
    // A limb reached last frame and not now: its reach gone (unless the death's own: the wound's hand, a step, which
    // drive() left to this frame: applied here).
    for (int limb = 0; limb < limbCount; limb++)
    {
        const za::U8 bit = static_cast<za::U8>(1u << limb);
        if (!(e.reached & bit) || (reached & bit) || (s.aim.on && s.aim.arm == limb))
        {
            continue;
        }
        Reach& r = s.reach[static_cast<za::SizeT>(limb)];
        if (limb != d.woundArm && limb != d.stepLeg)
        {
            r.weight = 0.f;
        }
        else if (r.weight > 0.f)
        {
            apply(limb, r.goal, r.weight, r.strength);
            reached &= static_cast<za::U8>(~bit); // (the death's own again: not this one's)
        }
    }
    e.reached = reached;
}

} // namespace

// Each frame after the death's own reaches: the hands' modes kept up, the probes every few frames, the curl, and the
// hands' (and a curl's feet's) reaches applied over the targets.
void envFrame(State& s, const Parts& p, const Context& c, float t, za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    EnvWork wk;
    wk.e           = &s.env;
    Env& e         = *wk.e;
    wk.d           = &s.death;
    const Death& d = *wk.d;
    if (!e.started)
    {
        e.started  = true;
        e.floorSet = false;
        e.on       = vr_ragdoll_active_env.value != 0.f && d.on && !d.collapse && !d.limp && armLength(s, p) > 0.f;
        e.seed     = hash(static_cast<za::U32>(c.num), static_cast<za::U32>(s.begun * 72.0)) ^
                     static_cast<za::U32>(za::max(vr_ragdoll_active_seed.value, 0.f)) * 2246822519u;
        e.baseAt   = s.base;
    }
    if (!e.on)
    {
        return;
    }
    wk.up    = glm::vec3{0.f, 0.f, 1.f};
    float& L = wk.L;
    L        = armLength(s, p);
    e.frame++;
    int& chest   = wk.chest;
    chest        = chestOf(p);
    wk.pelvis    = glmv(b3Body_GetWorldCenter(p.body[0]));
    wk.chestAt   = glmv(b3Body_GetWorldCenter(p.body[chest]));
    float& m0    = wk.m0;
    m0           = b3Body_GetMass(p.body[0]);
    float& mc    = wk.mc;
    mc           = b3Body_GetMass(p.body[chest]);
    glm::vec3& v = wk.v;
    v        = (glmv(b3Body_GetLinearVelocity(p.body[0])) * m0 + glmv(b3Body_GetLinearVelocity(p.body[chest])) * mc) /
               za::max(m0 + mc, 1e-3f);
    wk.speed = glm::length(v);
    const glm::quat qc = bodyRot(p, chest);
    wk.front           = qc * glm::vec3{1.f, 0.f, 0.f};
    wk.left            = qc * glm::vec3{0.f, 1.f, 0.f};
    // Done with what is round him: env off, crawling or rolling over (his own way), blasted (weaken), nothing to reach.
    bool& off  = wk.off;
    off        = vr_ragdoll_active_env.value == 0.f || L <= 0.f;
    bool& done = wk.done;
    done       = off || d.crawlFrom >= 0.0 || d.rollFrom >= 0.0 || s.base < e.baseAt * 0.6f;
    // (A living one's: its ledge's holds and its climb alone: livingLedge grabbed it.)
    wk.brace = !done && !e.living && vr_ragdoll_active_env_brace.value != 0.f;
    wk.lean  = !done && !e.living && vr_ragdoll_active_env_lean.value != 0.f;
    wk.ledge = !done && !e.living && vr_ragdoll_active_env_ledge.value != 0.f && c.ledges;
    // (Another monster near a hand as he falls: by its chance, rolled once a death.)
    wk.grab = !done && !e.living && e.grabs == 0 && (c.grabSure || roll(e.seed, 61u) < vr_ragdoll_active_grab.value);
    envHands(wk, s, p, c);
    envSense(wk, s, p, c, t);
    envTumble(wk, p, c, t);
    envReaches(wk, s, p, c, spin);
}

void envEnd(State& s)
{
    for (int arm = 0; arm < 2; arm++)
    {
        letGo(s, arm, nullptr, nullptr);
    }
    s.env.lean = false;
}

// Integration (stages 2-4): what is round him stands down while something else leads the limbs (drive(): a swim, a
// stagger, a fall, a get-up; `why` for the traces). Each such frame: the hands' holds let go (their joints destroyed:
// nothing fights a stagger's pin or a get-up), no lean or curl, and the limbs it was reaching with let go (that one's
// reaches, written each frame, take them over); envFrame takes up again once it is over.
void envStandDown(State& s, const Context& c, const char* why)
{
    for (int arm = 0; arm < 2; arm++)
    {
        letGo(s, arm, &c, why);
    }
    if (s.climb.on) // (a climber fallen into a liquid, cut: its climb over)
    {
        s.climb.on    = false;
        s.climb.ended = why;
    }
    for (int limb = 0; limb < limbCount; limb++)
    {
        if (s.env.reached & (1u << limb))
        {
            s.reach[static_cast<za::SizeT>(limb)].weight = 0.f;
        }
    }
    s.env.lean    = false;
    s.env.curl    = 0.f;
    s.env.reached = 0;
}

// vr_ragdoll_active_trace's `ragenv` line: the pelvis, each hand's mode, hold, distance to its goal, load, slide; the
// curl.
void envTrace(const State& s, const Parts& p, const Context& c, float t)
{
    const Env& e = s.env;
    if (!e.on)
    {
        return;
    }
    const float         u      = p.m2u;
    const glm::vec3     pelvis = glmv(b3Body_GetWorldCenter(p.body[0])) * u;
    za::Array<float, 2> gap{};
    for (int arm = 0; arm < 2; arm++)
    {
        const EnvHand& h                 = e.hand[static_cast<za::SizeT>(arm)];
        gap[static_cast<za::SizeT>(arm)] = h.mode != Grip::None && limbWhole(s, p, arm)
                                               ? glm::distance(limbEnd(s, p, arm), h.goal) * u
                                               : -1.f;
    }
    const EnvHand& l = e.hand[0];
    const EnvHand& r = e.hand[1];
    // (vz: the pelvis's speed up, m/s; cap: each hold's, N; the grab's load against it: ld.)
    const float vz = b3Body_GetLinearVelocity(p.body[0]).z;
    Con_Printf("ragenv %d %.3f p %.0f %.0f %.1f m %d%d h %d%d g %.1f %.1f ld %.0f %.0f sl %.1f %.1f c %.2f vz %.2f cap %.0f %.0f\n",
               c.num,
               t,
               pelvis.x,
               pelvis.y,
               pelvis.z,
               static_cast<int>(l.mode),
               static_cast<int>(r.mode),
               B3_IS_NON_NULL(l.joint) ? 1 : 0,
               B3_IS_NON_NULL(r.joint) ? 1 : 0,
               gap[0],
               gap[1],
               l.load,
               r.load,
               l.slid * u,
               r.slid * u,
               e.curl,
               vz,
               l.cap,
               r.cap);
}

// vr_ragdoll_active_debug: the probes (cyan, orange where they met something), each hand's goal and hold (magenta), the
// wall leaned on (its normal, blue).
void envDraw(const State& s, const Parts& p)
{
    const Env& e = s.env;
    if (!e.on)
    {
        return;
    }
    const float     u = p.m2u;
    const glm::vec4 cyan{0.2f, 0.9f, 1.f, 0.8f}, orange{1.f, 0.55f, 0.1f, 1.f}, magenta{1.f, 0.2f, 0.9f, 1.f};
    for (int i = 0; i < e.probes; i++)
    {
        const EnvProbe& pr = e.probe[static_cast<za::SizeT>(i)];
        lines::line(pr.from * u, pr.to * u, 0.1f, cyan, pr.hit ? orange : cyan);
        if (pr.hit)
        {
            lines::point(pr.to * u, 0.8f, orange);
        }
    }
    for (int arm = 0; arm < 2; arm++)
    {
        const EnvHand& h = e.hand[static_cast<za::SizeT>(arm)];
        if (h.mode == Grip::None || !limbWhole(s, p, arm))
        {
            continue;
        }
        const bool held = B3_IS_NON_NULL(h.joint);
        lines::point(h.goal * u, held ? 1.6f : 1.f, magenta);
        lines::line(limbEnd(s, p, arm) * u, h.goal * u, held ? 0.3f : 0.12f, magenta, magenta);
    }
    if (e.lean)
    {
        const glm::vec4 blue{0.3f, 0.4f, 1.f, 1.f};
        lines::line(e.wallAt * u, (e.wallAt + e.wallN * 0.3f) * u, 0.15f, blue, blue);
    }
}

} // namespace

Channel channelOf(const ragdoll::Bone& bone)
{
    const char* n = bone.name;
    if (named(n, "thigh") || named(n, "shin") || named(n, "foot") || named(n, "leg"))
    {
        return Channel::Legs;
    }
    if (bone.role == modelmeta::BoneRole::Head || named(n, "head") || named(n, "jaw"))
    {
        return Channel::Head;
    }
    if (named(n, "arm") || named(n, "hand"))
    {
        return Channel::Arms;
    }
    return Channel::Torso;
}

float fadeAt(const Fade& f, float t)
{
    if (t <= f.t0)
    {
        return f.from;
    }
    if (t >= f.t1)
    {
        return f.to;
    }
    return f.from + (f.to - f.from) * smooth01((t - f.t0) / za::max(f.t1 - f.t0, 1e-4f));
}

DeathGains deathGains()
{
    DeathGains g;
    g.intensity  = za::clamp(vr_ragdoll_active_death_intensity.value, 0.f, 3.f);
    g.duration   = za::clamp(vr_ragdoll_active_death_duration.value, 0.2f, 5.f);
    g.force      = za::clamp(vr_ragdoll_active_death_force.value, 0.f, 4.f);
    g.channel[0] = za::clamp(vr_ragdoll_active_death_legs.value, 0.f, 3.f);
    g.channel[1] = za::clamp(vr_ragdoll_active_death_torso.value, 0.f, 3.f);
    g.channel[2] = za::clamp(vr_ragdoll_active_death_arms.value, 0.f, 3.f);
    g.channel[3] = za::clamp(vr_ragdoll_active_death_head.value, 0.f, 3.f);
    return g;
}

float deathChannel(const State& s, Channel ch, double now)
{
    if (!s.on || !s.death.on)
    {
        return 0.f;
    }
    const auto       i = static_cast<za::SizeT>(ch);
    const DeathGains g = deathGains();
    const float      t = static_cast<float>(now - s.begun);
    return za::clamp(s.base * fadeAt(s.fade[i], t) * g.intensity * g.channel[i] *
                         za::clamp(vr_ragdoll_active_strength.value, 0.f, 3.f),
                     0.f,
                     3.f);
}

void begin(State&           s,
           const Parts&     p,
           const qmodel_t*  model,
           const glm::vec3& originMetres,
           const b3JointId* joints,
           float            friction,
           float            limpHertz,
           double           now)
{
    end(s);
    s                       = State{};
    s.on                    = true;
    s.begun                 = now;
    s.model                 = model;
    s.origin                = originMetres;
    s.turn                  = p.turn;
    s.friction              = friction;
    s.limpHertz             = limpHertz;
    const ragdoll::Rig& rig = *p.rig;
    for (int b = 0; b < p.count; b++)
    {
        const auto i   = static_cast<za::SizeT>(b);
        s.joint[i]     = joints[b];
        s.partScale[i] = 1.f;
        s.target[i] = s.animTarget[i] = glm::quat{1.f, 0.f, 0.f, 0.f};
        if (!drivable(s, p, b))
        {
            continue;
        }
        if (rig.bones[b].joint == ragdoll::Joint::Hinge)
        {
            s.lower[i] = b3RevoluteJoint_GetLowerLimit(s.joint[i]);
            s.upper[i] = b3RevoluteJoint_GetUpperLimit(s.joint[i]);
        }
        else
        {
            s.lower[i] = b3SphericalJoint_GetConeLimit(s.joint[i]);
            s.coneY[i] = b3SphericalJoint_GetConeLimitY(s.joint[i]);
            s.upper[i] = b3SphericalJoint_GetUpperTwistLimit(s.joint[i]);
        }
    }
    // Each joint's motor's most at strength 1: the weight of what hangs on it (its bone and those on it) times its
    // lever (the joint to their middle), at 1 g.
    for (int b = 0; b < p.count; b++)
    {
        if (rig.bones[b].joint != ragdoll::Joint::Loose && !cut(p, b))
        {
            s.totalMass += b3Body_GetMass(p.body[b]);
        }
        if (!drivable(s, p, b))
        {
            continue;
        }
        float     m = 0.f;
        glm::vec3 com{0.f};
        for (int c = 0; c < p.count; c++)
        {
            if (rig.bones[c].joint == ragdoll::Joint::Loose || cut(p, c) || !onBone(rig, c, b))
            {
                continue;
            }
            const float mc = b3Body_GetMass(p.body[c]);
            m += mc;
            com += glmv(b3Body_GetWorldCenter(p.body[c])) * mc;
        }
        com /= za::max(m, 1e-6f);
        const float lever                = glm::length(com - worldPoint(p, b, rig.bones[b].pivot));
        s.cap[static_cast<za::SizeT>(b)] = 9.8f * m * za::max(lever, 0.05f);
    }
    // The limbs' chains, by their bones' names.
    for (auto& ch : s.chain)
    {
        ch[0] = ch[1] = -1;
    }
    for (int b = 0; b < p.count; b++)
    {
        const char* n     = rig.bones[b].name;
        const bool  front = ZA_STRNCMP(n, "upperleg_f", 10) == 0;
        const bool  hind  = ZA_STRNCMP(n, "thigh_b", 7) == 0;
        const int   side  = front || hind ? (n[ZA_STRLEN(n) - 1] == 'l' ? 0 : 1) : sideOf(n);
        if (side < 0)
        {
            continue;
        }
        const bool arm = ZA_STRNCMP(n, "upperarm_", 9) == 0 || ZA_STRNCMP(n, "arm_", 4) == 0;
        const bool leg = ZA_STRNCMP(n, "thigh_", 6) == 0;
        if (!arm && !leg && !front)
        {
            continue;
        }
        const int limb = (leg ? 2 : 0) + side;
        for (int c = 0; c < p.count; c++)
        {
            const char* cn    = rig.bones[c].name;
            const bool  lower = front ? ZA_STRNCMP(cn, "lowerleg_f", 10) == 0
                                : arm ? (ZA_STRNCMP(cn, "forearm_", 8) == 0 || ZA_STRNCMP(cn, "hand_", 5) == 0)
                                      : ZA_STRNCMP(cn, "shin_", 5) == 0;
            if (rig.bones[c].parent == b && lower)
            {
                s.quadruped                              = s.quadruped || front;
                s.chain[static_cast<za::SizeT>(limb)][0] = static_cast<za::I8>(b);
                s.chain[static_cast<za::SizeT>(limb)][1] = static_cast<za::I8>(c);
                break;
            }
        }
    }
    for (Fade& f : s.fade)
    {
        f = Fade{0.f, 0.f, 0.f, 0.f};
    }
}

void beginDeath(State& s, const Parts& p, const DeathInfo& di, double now)
{
    struggleGivesWay(s);
    const ragdoll::Rig& rig = *p.rig;
    if (di.death < 0 || di.death >= rig.deaths)
    {
        return;
    }
    Death& d = s.death;
    d        = Death{};
    d.on     = true;
    setMode(s, Mode::Dying);
    d.collapse             = di.collapse;
    const DeathGains g     = deathGains(); // (the Death Studio's multipliers: 1 each, as it was)
    const int        first = rig.deathFirst[di.death], last = rig.deathLast[di.death];
    const float      stretch = za::clamp(vr_ragdoll_active_fade.value, 0.1f, 5.f) * g.duration;
    if (g.force != 1.f) // (the blow's throw: his parts' motion as his drive begins)
    {
        for (int b = 0; b < p.count; b++)
        {
            if (!cut(p, b))
            {
                b3Body_SetLinearVelocity(p.body[b], b3MulSV(g.force, b3Body_GetLinearVelocity(p.body[b])));
            }
        }
    }
    d.length = za::max(static_cast<float>(last) - di.frame + 1.f, 2.f) * 0.1f * stretch;
    s.clip   = Clip{first, last, za::clamp(di.frame, static_cast<float>(first), static_cast<float>(last)), now, 10.f};
    // A procedural death (deathproc, vr_ragactive_death.cpp procBegin): his death animation's chance missed (or burnt
    // or poisoned to death): the frame he went limp in held, the reel from the blow its own. Blown up, never his death
    // animation: he flies limp (procBegin).
    const bool suffers = (di.blow == DeathBlow::Fire && vr_ragdoll_active_fire_death.value > 0.f) ||
                         (di.blow == DeathBlow::Poison && vr_ragdoll_active_poison_death.value > 0.f);
    d.proc             = !di.collapse &&
                         (di.baked >= 0 ? di.baked == 0 || suffers
                                        : suffers || di.blow == DeathBlow::Blast ||
                                              roll(di.seed, 3u) >= za::clamp(vr_ragdoll_active_baked.value, 0.f, 1.f));
    if (d.proc)
    {
        // (Its first frame: the most upright; the frame he went limp in is already falling his baked way.)
        s.clip = Clip{first, first, static_cast<float>(first), now, 10.f};
    }
    s.base = di.collapse ? za::clamp(vr_ragdoll_active_headshot.value, 0.f, 1.f) : 1.f;
    // Legs first (the knees give), then the torso, the arms and the head.
    const float D                                  = d.length;
    s.fade[static_cast<za::SizeT>(Channel::Legs)]  = Fade{1.f, 0.f, 0.f, 0.5f * D};
    s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{1.f, 0.f, 0.25f * D, 0.9f * D};
    s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{1.f, 0.f, 0.3f * D, 1.1f * D};
    s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{1.f, 0.f, 0.3f * D, 1.2f * D};
    if (di.collapse)
    {
        return; // (a headshot, beheaded: no pin, no stumble, no wound, no crawl)
    }
    const float pin     = za::max(di.noPin ? 0.f : vr_ragdoll_active_pin.value, 0.f) * g.force;
    const float pinTime = za::max(vr_ragdoll_active_pin_time.value, 0.05f) * g.duration;
    s.pin.force         = pin;
    s.pin.fade          = Fade{1.f, 0.f, 0.f, pinTime};
    // Dying on the move: carried on a moment (the pin, stronger and longer, its anchor going on with his motion), the
    // leg behind stepping ahead; his legs hold a little longer.
    const float speed = glm::length(glm::vec2{di.walk}) * p.m2u;
    if (vr_ragdoll_active_stumble.value > 0.f && speed >= vr_ragdoll_active_stumble.value)
    {
        d.stumble                                     = true;
        d.walk                                        = glm::vec3{di.walk.x, di.walk.y, 0.f};
        s.pin.force                                   = za::max(pin, 0.8f * g.force);
        s.pin.fade                                    = Fade{1.f, 0.f, 0.25f, 0.25f + za::max(pinTime, 0.4f)};
        s.fade[static_cast<za::SizeT>(Channel::Legs)] = Fade{1.f, 0.f, stepTime, stepTime + 0.5f * D};
        const glm::vec3 dir                           = glm::normalize(d.walk);
        float           behind                        = 1e30f;
        for (int leg = 2; leg < 4; leg++)
        {
            if (!limbWhole(s, p, leg))
            {
                continue;
            }
            const float along = glm::dot(limbEnd(s, p, leg), dir);
            if (along < behind)
            {
                behind    = along;
                d.stepLeg = leg;
            }
        }
    }
    // Hit in the body or a limb: the part hit and where (the nearest of its vertices), a free hand to hold it.
    if (di.wound && roll(di.seed, 1u) < (di.sureWound ? 1.f : vr_ragdoll_active_wound.value))
    {
        float     best = 1e30f;
        glm::vec3 bestLocal{0.f};
        for (int b = 0; b < p.count; b++)
        {
            const ragdoll::Bone& bone = rig.bones[b];
            if (cut(p, b) || bone.joint == ragdoll::Joint::Loose || bone.role == modelmeta::BoneRole::Head)
            {
                continue;
            }
            const glm::vec3 local = glmv(b3Body_GetLocalPoint(p.body[b], b3v(di.woundAt))) / p.k; // (rest units)
            for (const glm::vec3& v : bone.points)
            {
                const float dd = glm::distance(v, local);
                if (dd < best)
                {
                    best        = dd;
                    d.woundPart = b;
                    bestLocal   = v;
                }
            }
        }
        if (d.woundPart >= 0 && best < 16.f)
        {
            const ragdoll::Bone& bone = rig.bones[d.woundPart];
            glm::vec3            mid{0.f};
            for (const glm::vec3& v : bone.points)
            {
                mid += v;
            }
            mid /= static_cast<float>(za::max<za::SizeT>(bone.points.size(), 1));
            d.woundAt = bestLocal * p.k;
            d.woundOut = glm::length(bestLocal - mid) > 1e-3f ? glm::normalize(bestLocal - mid) : glm::vec3{1.f, 0.f, 0.f};
            // The hand on the wound's side, unless that arm is the one hit (or gone): the other.
            const int prefer = bestLocal.y >= 0.f ? 0 : 1;
            for (const int arm : {prefer, 1 - prefer})
            {
                const int top = s.chain[static_cast<za::SizeT>(arm)][0];
                if (limbWhole(s, p, arm) && !onBone(rig, d.woundPart, top))
                {
                    d.woundArm = arm;
                    break;
                }
            }
        }
        else
        {
            d.woundPart = -1;
        }
    }
    d.crawl = di.crawler && roll(di.seed, 2u) < (di.sureCrawl ? 1.f : vr_ragdoll_active_crawl.value) &&
              limbWhole(s, p, 0) && limbWhole(s, p, 1);
    procBegin(s, p, di, now); // (the reel, the twitches, a burning or poisoned death's struggle: over the above)
}

bool liquidPending(const State& s, double now)
{
    return liquidsOn() && s.death.on && !s.death.collapse && s.swim.from < 0.0 && now - s.begun <= liquidWindow;
}

// A monster held on a lip by its box's edge (a step's, a platform's), both its feet out over the floor below: its model
// stood in the air, and its stagger, pinned at that height, stepped on air and sagged as it came down
// (archive/ROUND25.md, "ragdoll_stagger"). Its feet over a floor more than staggerSetDownLeast and up to a stair
// (staggerSetDownMost) under where its box stood as its ragdoll was made from its model: every part set down by that
// before its stance is read. One foot over the lip's top: it stands there, as it is.
namespace
{
constexpr float staggerSetDownMost  = 18.f; // units: Quake's stair (STEPSIZE); lower, it is a ledge it goes over
constexpr float staggerSetDownLeast = 4.f;  // units: less, a hop off the floor (a blow's lift): it comes down by itself

void staggerSetDown(State& s, const Parts& p, const StaggerInfo& info)
{
    if (!info.floorBelow || info.boxFloor < -1e29f)
    {
        return;
    }
    const float boxFloor = info.boxFloor;
    const float most     = staggerSetDownMost / p.m2u;
    float       ground   = -1e30f;
    for (int leg = s.quadruped ? 0 : 2; leg < 4; leg++)
    {
        if (!limbWhole(s, p, leg))
        {
            continue;
        }
        const glm::vec3 foot = limbEnd(s, p, leg);
        // (From half a stair over its foot's end or its box's floor, the higher: a foot over the lip's top finds the top,
        // one out over the drop the floor below; a foot's end below its sole (the ogre's) never starts under the floor.)
        const float from = za::max(foot.z, boxFloor) + 0.5f * most;
        const float f    = info.floorBelow(glm::vec3{foot.x, foot.y, from}, from - (boxFloor - most));
        if (f < -1e29f)
        {
            return; // (nothing within a stair under a foot: a ledge, left to its stagger's own "no floor under it")
        }
        ground = za::max(ground, f);
    }
    const float hang = boxFloor - ground;
    if (vr_debug_ragdoll.value >= 2.f)
    {
        Con_Printf("stagger: its model's floor %.1f, the floor under its feet %.1f\n", boxFloor * p.m2u, ground * p.m2u);
    }
    if (ground < -1e29f || hang * p.m2u < staggerSetDownLeast || hang > most)
    {
        return;
    }
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
        {
            continue;
        }
        const b3WorldTransform xf = b3Body_GetTransform(p.body[b]);
        b3Body_SetTransform(p.body[b], b3v(glmv(xf.p) - glm::vec3{0.f, 0.f, hang}), xf.q);
    }
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
    {
        Con_Printf("stagger: set down %.1f units onto the floor below its feet (it stood on a lip by its box)\n",
                   hang * p.m2u);
    }
}
} // namespace

void beginStagger(State& s, const Parts& p, const StaggerInfo& info, double now)
{
    struggleGivesWay(s);
    const ragdoll::Rig& rig = *p.rig;
    const float         t   = static_cast<float>(now - s.begun);
    Stagger&            g   = s.stagger;
    g                       = Stagger{};
    g.on                    = true;
    setMode(s, Mode::Stagger);
    g.dir     = glm::length(level(info.dir)) > 1e-3f ? glm::normalize(level(info.dir)) : glm::vec3{1.f, 0.f, 0.f};
    g.balance = za::clamp(info.balance, 0.f, 1.f);
    const float hunch = glm::radians(za::clamp(info.hunch, 0.f, 60.f));
    g.hunch           = za::sin(hunch) / za::cos(hunch);
    g.travel          = za::max(info.travel, 0.f);
    // (Its travel slowing to none over its backpedal: 1 m over 0.7 s, 3.5 m (a grunt's slide) over 1.45 s, its first
    // speed 4.8 m/s.)
    g.time = info.time > 0.f ? info.time : za::clamp(0.4f + 0.3f * g.travel, 0.3f, 1.6f);
    // (An elite's pace: its time divided by it, its first speed too (the shove takes less of it), so it slows as hard as
    // any and is caught that much sooner, its carry shorter by the square: the same speed with a shorter carry stopped it
    // harder, leaning back and stepping on past its settle. Not a backpedal over a ledge: that goes on to the edge.)
    g.pace = info.ledge ? 1.f : za::clamp(info.pace, 0.25f, 4.f);
    g.travel /= g.pace * g.pace;
    g.time /= g.pace;
    // (A harder blow's (kickhit: the flat kick's vr_flat_kick_ragdoll_speed): faster over the same time, so farther.)
    const float speedMul = info.ledge ? 1.f : za::clamp(info.speed, 0.25f, 4.f);
    g.travel *= speedMul;
    g.ledge     = info.ledge;
    g.stepsMost = info.ledge ? 10 : za::clamp(static_cast<int>(vr_ragdoll_active_stagger_steps.value + 0.5f), 1, 10);
    // Beaten (its roll under its chance): it backpedals 3 or 4 steps (4 nearer the edge), then gives way.
    g.giveAfter = g.balance < 0.5f ? za::min(3 + static_cast<int>(g.balance * 4.f), g.stepsMost) : -1;
    g.recoverAt = info.recoverAt;
    g.sure      = info.sure;
    if (g.sure)
    {
        g.giveAfter = -1;
    }
    s.clip = Clip{info.first, info.last >= info.first ? info.last : info.first, static_cast<float>(info.first), now, 10.f};
    s.base = 1.f;
    // Its legs strong (planted, stepping), its torso by its balance, its arms and head with some give.
    s.fade[static_cast<za::SizeT>(Channel::Legs)] = Fade{1.f, 1.f, 0.f, 0.f};
    // (Held up well enough to backpedal whatever its balance: a beaten one gives way after its steps, staggerFrame.)
    const float hold                               = 0.7f + 0.3f * g.balance;
    s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{0.5f + 0.5f * g.balance, 0.5f + 0.5f * g.balance, 0.f, 0.f};
    s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.6f, 0.6f, 0.f, 0.f};
    s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.8f, 0.8f, 0.f, 0.f};
    s.support                                      = Fade{0.3f + 0.65f * hold, 0.3f + 0.65f * hold, 0.f, 0.f};
    s.pin.force = za::max(vr_ragdoll_active_stagger_pin.value, 0.f) * (0.1f + 0.9f * hold);
    s.pin.fade  = Fade{1.f, 1.f, 0.f, 0.f};
    // (A backpedal over a ledge goes on longer than its legs alone hold it up: stiffer, or it sits down on its way.)
    s.pin.hertz = info.ledge ? za::clamp(vr_knockdown_ledge_backpedal_hertz.value, 1.f, 30.f) : 5.f;
    staggerSetDown(s, p, info);
    // Where it stands: its pelvis over its feet (each foot's place and its stance from its middle, level).
    const glm::vec3 pelvis = glmv(b3Body_GetWorldCenter(p.body[0]));
    const glm::vec3 middle = massCentre(p);
    g.pelvis0              = pelvis;
    // (Its pin from where its pelvis is, not where its stand frame has it: a model's feet below its box's floor, a
    // flinch's pelvis, would have it pulled down or aside at once.)
    {
        glm::quat q;
        glm::vec3 pos0;
        ragdoll::bonePose(rig, ragdoll::poseOfFrame(s.model, info.first), 0, q, pos0);
        // (Its stance turned as its pelvis is now, about the vertical: a pain's frame may twist it, the ogre's 60
        // degrees; turning it back would wring its planted feet.)
        const glm::vec3 fwd = bodyRot(p, 0) * glm::inverse(q) * glm::vec3{1.f, 0.f, 0.f};
        if (glm::length(glm::vec2{fwd.x, fwd.y}) > 1e-3f)
        {
            s.turn = glm::angleAxis(za::atan2(fwd.y, fwd.x), glm::vec3{0.f, 0.f, 1.f});
        }
        g.lift = glmv(b3Body_GetPosition(p.body[0])) - (s.origin + s.turn * (pos0 * p.k));
    }
    float footZ  = 1e30f;
    float feetZ  = 1e30f;
    int   feet   = 0;
    g.width0     = za::abs(glm::dot(limbEnd(s, p, 2) - limbEnd(s, p, 3), glm::vec3{-g.dir.y, g.dir.x, 0.f}));
    g.shoulders  = staggerShoulders(s, p);
    g.spreadMost = vr_ragdoll_active_stagger_spread.value > 0.f
                       ? za::min(za::clamp(vr_ragdoll_active_stagger_spread.value, 0.f, 3.f) * g.shoulders,
                                 spreadPerLeg * za::max(limbLength(s, p, 2), limbLength(s, p, 3)))
                       : 0.f;
    g.spreadSeen = 0.f;
    g.spread0    = glm::length(level(limbEnd(s, p, 2) - limbEnd(s, p, 3)));
    for (int leg = 2; leg < 4; leg++)
    {
        const auto i = static_cast<za::SizeT>(leg - 2);
        g.planted[i] = limbWhole(s, p, leg) ? limbEnd(s, p, leg) : pelvis;
        g.footAt[i]  = g.planted[i];
        g.stance[i]  = level(g.planted[i] - middle);
        footZ        = limbWhole(s, p, leg) ? za::min(footZ, g.planted[i].z) : footZ;
        if (limbWhole(s, p, leg))
        {
            // (Its hip's height over this foot, and the foot's end over the floor: a rig's shin may end below its sole,
            // or above it, a few units; anything more is a foot off the floor, not its sole: up to a tenth of its leg.)
            const int   u   = s.chain[i + 2][0];
            const float len = limbLength(s, p, leg);
            g.hipOver[i]    = za::max(worldPoint(p, u, p.rig->bones[u].pivot).z - g.planted[i].z, 0.3f * len);
            const float f = info.floorBelow ? info.floorBelow(g.planted[i] + glm::vec3{0.f, 0.f, 0.5f * len}, 1.5f * len)
                                            : -1e30f;
            g.sole[i] = f > -1e29f ? za::clamp(g.planted[i].z - f, -0.3f * len, 0.25f * len) : 0.f;
            feetZ     = za::min(feetZ, g.planted[i].z);
            feet++;
        }
    }
    g.feetZ0 = feet > 0 ? feetZ : pelvis.z;
    g.height = footZ < 1e29f ? za::max(pelvis.z - footZ, 0.1f) : 0.5f;
    // The shove: its pelvis on at the pin's first speed, its top pushed harder (by its height: the feet none).
    const float v0 = 2.f * g.travel / g.time;
    // (An elite's top pushed less by its pace too, as its pelvis: else it leans back over its shorter carry, stepping.)
    const float extra = za::max(info.push, 0.f) * za::max(vr_ragdoll_active_stagger_push.value, 0.f) / g.pace * speedMul;
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
        {
            continue;
        }
        const float up    = glmv(b3Body_GetWorldCenter(p.body[b])).z - footZ;
        const float share = za::clamp(up / za::max(2.f * g.height, 0.1f), 0.f, 1.f); // (its pelvis about halfway)
        const float v     = v0 * smooth01(share * 2.f) + extra * share * share;
        b3Body_SetLinearVelocity(p.body[b], b3v(g.dir * v));
        b3Body_SetAngularVelocity(p.body[b], b3Vec3_zero);
        b3Body_SetAwake(p.body[b], true);
    }
    s.on = true;
    (void)t;
}

void restagger(State& s, const Parts& p, const glm::vec3& dir, float more, float push, float balance, double now)
{
    Stagger&        g = s.stagger;
    const float     t = static_cast<float>(now - s.begun);
    const glm::vec3 d = glm::length(level(dir)) > 1e-3f ? glm::normalize(level(dir)) : g.dir;
    // Where its pin's anchor is and how fast it goes along its way now (its carry easing out over from..time).
    const float     carried = staggerCarry(g, t);
    const float     span    = za::max(g.time - g.from, 0.05f);
    const float     u       = za::clamp((t - g.from) / span, 0.f, 1.f);
    const float     wasV    = g.stopShare >= 0.f ? 0.f : 2.f * g.travel * (1.f - u) / span;
    const glm::vec3 wasDir  = g.dir;
    const float     left    = g.stopShare >= 0.f ? 0.f : za::max(g.travel - carried, 0.f);
    const glm::vec3 way     = g.dir * left + d * za::max(more, 0.f);
    const float     whole   = glm::length(way);
    if (whole < 1e-4f)
    {
        return;
    }
    g.lift      = g.lift + g.dir * carried; // (its pin's anchor where it is now: the new carry from there)
    g.dir       = way / whole;
    g.travel    = whole;
    g.from      = t;
    g.time      = t + za::clamp(0.4f + 0.3f * whole * g.pace * g.pace, 0.3f, 1.6f) / g.pace;
    g.stopShare = -1.f;
    g.over      = -1.f;
    g.farSince  = -1.f;
    g.recoverAt = -1.f; // (a parry's time over: up again by its balance)
    g.stepAnew  = true; // (the step under way sized for the new speed)
    g.balance   = za::min(g.balance, za::clamp(balance, 0.f, 1.f));
    // (Steps enough for the new carry: a fresh stagger's from here; beaten, it gives way after a beaten one's.)
    const int fresh = za::clamp(static_cast<int>(vr_ragdoll_active_stagger_steps.value + 0.5f), 1, 10);
    g.stepsMost     = za::min(g.steps + fresh, 10);
    g.giveAfter = g.sure || g.balance >= 0.5f ? -1 : g.steps + za::min(3 + static_cast<int>(g.balance * 4.f), fresh);
    const float hold = 0.7f + 0.3f * g.balance;
    s.pin.force      = za::max(vr_ragdoll_active_stagger_pin.value, 0.f) * (0.1f + 0.9f * hold);
    // The blow: its pelvis on at the new carry's first speed (the old carry's speed along its way taken off), its top
    // pushed harder (by its height over its planted feet: the feet none), as beginStagger's.
    float footZ = 1e30f;
    for (int leg = 2; leg < 4; leg++)
    {
        footZ = limbWhole(s, p, leg) ? za::min(footZ, g.planted[static_cast<za::SizeT>(leg - 2)].z) : footZ;
    }
    footZ                 = footZ < 1e29f ? footZ : glmv(b3Body_GetWorldCenter(p.body[0])).z - g.height;
    const glm::vec3 dv    = g.dir * (2.f * g.travel / (g.time - t)) - wasDir * wasV;
    const float     extra = za::max(push, 0.f) * za::max(vr_ragdoll_active_stagger_push.value, 0.f) / g.pace;
    for (int b = 0; b < p.count; b++)
    {
        if (cut(p, b))
        {
            continue;
        }
        const float     up    = glmv(b3Body_GetWorldCenter(p.body[b])).z - footZ;
        const float     share = za::clamp(up / za::max(2.f * g.height, 0.1f), 0.f, 1.f);
        const glm::vec3 v     = glmv(b3Body_GetLinearVelocity(p.body[b])) + dv * smooth01(share * 2.f) +
                                d * (extra * share * share);
        b3Body_SetLinearVelocity(p.body[b], b3v(v));
        b3Body_SetAwake(p.body[b], true);
    }
}

void beginFall(State& s, const Parts& p, const glm::vec3& dir, za::U32 slack, float slackTime, bool curl, double now, float legsHold)
{
    struggleGivesWay(s);
    const float t = static_cast<float>(now - s.begun);
    Fall&       f = s.fall;
    f             = Fall{};
    f.on          = true;
    setMode(s, Mode::Falling);
    f.since  = t;
    f.height = -1.f;
    f.dir    = glm::length(level(dir)) > 1e-3f ? glm::normalize(level(dir)) : s.turn * glm::vec3{1.f, 0.f, 0.f};
    if (s.stagger.on)
    {
        s.stagger.on = false;
        if (s.stagger.outcome == Outcome::Going)
        {
            s.stagger.outcome = Outcome::Fell;
            s.stagger.decided = now;
        }
    }
    s.rise.on = false;
    // Its pin let go, its weight its own again; its legs give, its torso and head keep some tone, its arms brace.
    dropPin(s.pin);
    s.support        = Fade{fadeAt(s.support, t), 0.f, t, t + 0.15f};
    const float legs = fadeAt(s.fade[static_cast<za::SizeT>(Channel::Legs)], t);
    const float keep = za::max(legsHold, 0.f);
    s.fade[static_cast<za::SizeT>(Channel::Legs)] = Fade{keep > 0.f ? 0.6f : za::min(legs, 0.6f), 0.05f, t + keep, t + keep + 0.25f};
    const float torso                              = curl ? 0.7f : 0.5f;
    s.fade[static_cast<za::SizeT>(Channel::Torso)] = Fade{torso, torso, t, t};
    s.fade[static_cast<za::SizeT>(Channel::Head)]  = Fade{0.6f, 0.6f, t, t};
    s.fade[static_cast<za::SizeT>(Channel::Arms)]  = Fade{0.4f, 0.4f, t, t};
    for (int leg = 2; leg < 4; leg++)
    {
        s.reach[static_cast<za::SizeT>(leg)].weight = 0.f;
    }
    s.stagger.stepLeg = -1;
    s.slack           = slack;
    s.slackUntil      = now + static_cast<double>(za::max(slackTime, 0.f));
    s.base            = s.base > 0.f ? s.base : 1.f;
    s.on              = true;
    (void)p;
}

glm::vec3 rollOverAxis(const glm::vec3& spine, RollOver rolls)
{
    const glm::vec3 along = level(spine);
    const float     flat  = glm::length(along);
    if (flat <= 1e-3f)
    {
        return glm::vec3{0.f};
    }
    if (rolls != RollOver::TrunkLine)
    {
        return glm::normalize(along);
    }
    return glm::normalize(along / flat + glm::vec3{0.f, 0.f, za::clamp(spine.z / flat, -rollSteep, rollSteep)});
}

float rollOverAngle(const glm::vec3& front, const glm::vec3& spine, float wantedUp, RollOver rolls)
{
    const glm::vec3 axis = rollOverAxis(spine, rolls);
    if (za::abs(wantedUp) <= 0.35f || axis == glm::vec3{0.f})
    {
        return 0.f;
    }
    const glm::vec3 to    = glm::vec3{0.f, 0.f, wantedUp > 0.f ? 1.f : -1.f};
    const glm::vec3 from  = front - axis * glm::dot(front, axis);
    const float     angle = za::atan2(glm::dot(glm::cross(from, to), axis), glm::dot(from, to));
    // (Rolling about its trunk, from its side on: pulled straight round from there an ogre went over its head.)
    const bool over = rolls != RollOver::Farthest ? za::abs(angle) > rollFrom
                                                  : front.z * wantedUp < 0.f && za::abs(front.z) > 0.35f;
    return over ? angle : 0.f;
}

void beginRise(State& s, const Parts& p, const RiseInfo& info, double now)
{
    struggleGivesWay(s);
    const float t0   = static_cast<float>(now - s.begun);
    const float prep = za::max(info.prep, 0.1f);
    const float fps  = za::max(info.fps, 1.f);
    s.turn           = glm::angleAxis(info.yaw, glm::vec3{0.f, 0.f, 1.f});
    s.origin         = info.origin;
    // Lying the other way up (its chest's front, the rig's x, up where the frame has it down, or down where up): it
    // rolls over first, about its spine, the way that brings its front round.
    Rise& r               = s.rise;
    r                     = Rise{};
    const int       chest = chestOf(p);
    const glm::vec3 x{1.f, 0.f, 0.f};
    const glm::vec3 front = bodyRot(p, chest) * x;
    r.layFront            = front.z; // (measured: riseCheck)
    r.layFlat             = (bodyRot(p, chest) * glm::vec3{0.f, 1.f, 0.f}).z;
    glm::quat cq;
    glm::vec3 ct;
    ragdoll::bonePose(*p.rig, ragdoll::poseOfFrame(s.model, info.first), chest, cq, ct);
    r.front               = s.turn * (cq * x);
    const glm::vec3 spine = glmv(b3Body_GetWorldCenter(p.body[chest])) - glmv(b3Body_GetWorldCenter(p.body[0]));
    float           roll  = 0.f;
    if (const float turned = rollOverAngle(front, spine, r.front.z, info.rolls); turned != 0.f)
    {
        r.rollAxis        = rollOverAxis(spine, info.rolls);
        r.rollSign        = turned > 0.f ? 1.f : -1.f;
        const float angle = za::acos(za::clamp(glm::dot(front, r.front), -1.f, 1.f));
        roll              = za::min(angle / rollRate + 0.15f, rollTime);
        r.rollUntil       = now + static_cast<double>(roll);
    }
    if (vr_debug_ragdoll.value || vr_knockdown_debug.value) // (riseCheck's)
    {
        float      height = 0.f;
        const auto turnOf = [&](int f)
        {
            glm::quat q;
            glm::vec3 at;
            ragdoll::bonePose(*p.rig, ragdoll::poseOfFrame(s.model, f), 0, q, at);
            height = (q * glm::vec3{p.rig->bones[0].pivot} + at).z * p.k;
            return q;
        };
        const glm::quat stand  = glm::inverse(turnOf(info.last));
        const float     stands = height;
        for (int f = za::min(info.first, info.last); f <= za::max(info.first, info.last); f++)
        {
            r.clipUpright = za::min(r.clipUpright, (turnOf(f) * stand * glm::vec3{0.f, 0.f, 1.f}).z);
            r.clipOver    = za::max(r.clipOver, height - stands);
        }
    }
    const float t = t0 + roll; // (the rest after the roll)
    s.clip = Clip{info.first, info.last, static_cast<float>(info.first), now + static_cast<double>(roll + prep), fps};
    s.base = 1.f;
    s.death.on   = false;
    s.stagger.on = false;
    s.fall.on    = false;
    for (Fade& f : s.fade)
    {
        f = Fade{0.25f, 1.f, t, t + 0.5f * prep};
    }
    for (Reach& r : s.reach)
    {
        r.weight = 0.f;
    }
    // (Rolling over: no pin and no support yet, a little tone; then both rising over the preparation.)
    s.support   = Fade{0.f, 0.8f, t, t + prep};
    s.pin.force = za::max(vr_ragdoll_active_getup_pin.value, 0.f);
    s.pin.fade  = Fade{0.f, 1.f, t, t + 0.7f * prep};
    s.pin.hertz = 5.f;
    // (Its turn's spring is the pelvis's own, mass-normalised: stiff enough to turn the body hanging on it, capped.)
    s.pin.turnHertz = 12.f;
    s.pin.turnShare = 1.f;
    r.on            = true;
    r.rolls         = info.rolls;
    setMode(s, Mode::Rising);
    r.compact = info.compact;
    r.end     = now + static_cast<double>(roll + prep + static_cast<float>(za::abs(info.last - info.first)) / fps);
    r.polled  = now;
    r.lay     = massCentre(p);
    r.last    = r.lay;
    {
        glm::quat qa, qb;
        glm::vec3 ta, tb;
        ragdoll::bonePose(*p.rig, ragdoll::poseOfFrame(s.model, info.first), 0, qa, ta);
        ragdoll::bonePose(*p.rig, ragdoll::poseOfFrame(s.model, info.last), 0, qb, tb);
        r.clipOwn   = glm::length(level(s.turn * ((tb - ta) * p.k)));
        r.standingZ = s.origin.z + (s.turn * ((qb * p.rig->bones[0].pivot + tb) * p.k)).z;
    }
    s.on = true;
}

float clipFrame(const State& s, double now)
{
    return s.clip.first < 0 || s.clip.last < 0 ? -1.f : clipPosition(s.clip, now);
}

void lapse(State& s, const Parts& p, double now)
{
    if (!s.on)
    {
        return;
    }
    const glm::vec3 dir = s.stagger.on ? s.stagger.dir : glm::vec3{0.f};
    beginFall(s, p, dir, 0u, 0.f, false, now);
}

void weaken(State& s, float keep)
{
    s.base *= za::clamp(keep, 0.f, 1.f); // (a stagger's pin too: its balance goes with it)
}

void aim(State&           s,
         const glm::vec3& target,
         const glm::vec3& grip,
         double           now,
         float            hold,
         float            strength,
         const glm::vec3& barrel,
         const glm::vec3& look)
{
    Aim& a = s.aim;
    if (!a.on)
    {
        a.from     = now;
        a.arm      = -1;
        a.local    = glm::vec3{0.f};
        a.followOn = false;
    }
    a.on       = true;
    a.until    = now + static_cast<double>(za::max(hold, 0.f));
    a.target   = target;
    a.grip     = grip;
    a.strength = strength;
    a.barrel   = glm::length(barrel) > 1e-3f ? glm::normalize(barrel) : glm::vec3{0.f};
    a.look     = look;
}

void guard(State& s, const glm::vec3& threat, double now, float hold)
{
    Guard& g = s.guard;
    if (!g.on)
    {
        g.from = now;
    }
    g.on     = true;
    g.until  = now + static_cast<double>(za::max(hold, 0.f));
    g.threat = threat;
}

namespace
{

// A joint group's own share of the drive's spring rate, damping and motor force (vr_ragdoll_active_hertz_legs ... ;
// the ragdoll tool's Joint Groups): 1 each, the global settings alone.
struct GroupGains
{
    float hertz{1.f}, damping{1.f}, torque{1.f};
};
struct GroupGainCvars
{
    const Tunable* hertz; // (tuning constants: vr_tunables.inc, "Debug > Ragdoll Tool - Joint Groups")
    const Tunable* damping;
    const Tunable* torque;
};
const GroupGainCvars groupGainCvars[channelCount] = {
    {&vr_ragdoll_active_hertz_legs, &vr_ragdoll_active_damping_legs, &vr_ragdoll_active_torque_legs},
    {&vr_ragdoll_active_hertz_torso, &vr_ragdoll_active_damping_torso, &vr_ragdoll_active_torque_torso},
    {&vr_ragdoll_active_hertz_arms, &vr_ragdoll_active_damping_arms, &vr_ragdoll_active_torque_arms},
    {&vr_ragdoll_active_hertz_head, &vr_ragdoll_active_damping_head, &vr_ragdoll_active_torque_head},
};
// (Read once a drive, not a joint.)
struct GroupGainsNow
{
    za::Array<GroupGains, channelCount> of{};
    za::Array<float, channelCount>      death{1.f, 1.f, 1.f, 1.f}; // a dying channel's strength gain (deathGains)
};
GroupGainsNow groupGainsNow;

void readGroupGains()
{
    const DeathGains g = deathGains();
    for (int ch = 0; ch < channelCount; ch++)
    {
        groupGainsNow.death[static_cast<za::SizeT>(ch)] = g.intensity * g.channel[static_cast<za::SizeT>(ch)];
    }
    for (int ch = 0; ch < channelCount; ch++)
    {
        const GroupGainCvars& v                      = groupGainCvars[ch];
        groupGainsNow.of[static_cast<za::SizeT>(ch)] = GroupGains{za::clamp(v.hertz->value, 0.f, 4.f),
                                                                  za::clamp(v.damping->value, 0.f, 4.f),
                                                                  za::clamp(v.torque->value, 0.f, 4.f)};
    }
}

[[nodiscard]] const GroupGains& groupGains(Channel ch)
{
    return groupGainsNow.of[static_cast<za::SizeT>(ch)];
}
} // namespace

namespace
{

// drive's working state, from phase to phase (drive below: its phases in the order they run).
struct DriveWork
{
    double                                  t0{};
    const ragdoll::Rig*                     rig{nullptr};
    float                                   t{};
    ClipPose                                pose{};
    za::Array<glm::vec3, ragdoll::maxBones> spin{};
    bool                                    struggles{};
    bool                                    wideArms{};
    float                                   global{};
    bool                                    any{};
    double                                  aimSeconds{}; // (the aim's and the goals' solve this frame: aimMeasure)
};

// The clip's pose: each joint's target its turn there (none: as it is now).
void driveClipPose(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    const ragdoll::Rig& rig  = *w.rig;
    ClipPose&           pose = w.pose;
    clipPose(s, p, c.now, pose);
    za::Array<glm::vec3, ragdoll::maxBones>& spin = w.spin;
    for (int b = 0; b < p.count; b++)
    {
        const int  parent = rig.bones[b].parent;
        const auto i      = static_cast<za::SizeT>(b);
        if (parent < 0)
        {
            continue;
        }
        if (pose.valid)
        {
            s.animTarget[i] = glm::normalize(glm::inverse(pose.rot[static_cast<za::SizeT>(parent)]) * pose.rot[i]);
            spin[i]         = pose.spin[i];
        }
        else if (drivable(s, p, b))
        {
            s.animTarget[i] = glm::normalize(glm::inverse(bodyRot(p, parent)) * bodyRot(p, b));
        }
        s.target[i] = s.animTarget[i];
    }
}

// The machines by the mode (State::mode: who leads). A dismemberment is a death's (cutReaction needs one, and ends a
// dying stagger); should one be cut while a knockdown's machine still leads (not reached in the tests), the death leads:
// they end, so only the balance beat pins his pelvis. A swim leads a dismemberment too (it skips while he swims).
void driveFrames(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    float&                                   t    = w.t;
    ClipPose&                                pose = w.pose;
    za::Array<glm::vec3, ragdoll::maxBones>& spin = w.spin;
    if (s.dismember.on && knockdown(s.mode))
    {
        s.stagger.on = false;
        s.fall.on    = false;
        s.rise.on    = false;
        setMode(s, Mode::Dying);
    }
    if (s.dismember.on && s.mode != Mode::Swimming)
    {
        dismemberFrame(s, p, c, t); // (before deathFrame: it takes his hands and legs from the wound and the step)
        for (int b = 0; b < p.count; b++)
        {
            spin[static_cast<za::SizeT>(b)] += s.dismember.spin[static_cast<za::SizeT>(b)];
        }
    }
    if (s.death.on)
    {
        deathFrame(s, p, c, t);
    }
    // Who leads the limbs: a swim (a death in a liquid, a living one's, a lifted one's flail) leads every limb; else a
    // dismemberment (above), a stagger, a fall or a get-up; else what is round him (envFrame, below: a death's, a
    // climb's; it stands down for all of these). A struggle in a player's hands leads a lifted one's
    // flail (it stands for it: the mode stays Swimming), and stands down in a liquid (the box3d side stops wanting it
    // there). The guard runs over the stagger, the fall or the get-up (or a struggle on the floor), not in a swim.
    bool& struggles = w.struggles;
    struggles       = s.struggle.on && struggleFrame(s, p, c, t);
    if (!(struggles && s.mode == Mode::Swimming))
    {
        swimFrame(s, p, c, t); // (it begins one too)
    }
    if (s.mode == Mode::Stagger)
    {
        staggerFrame(s, p, c, t, pose);
    }
    if (s.mode == Mode::Falling)
    {
        livingLedge(s, p, c); // (past a lip: it grabs it, its fall over, a climb)
    }
    if (s.mode == Mode::Falling) // (still: not a climb now)
    {
        fallFrame(s, p, c, t);
    }
    // (A stagger regripping its two-handed gun this frame (staggerBalance, Aim::yield): its aim's gun goal waits,
    // whichever arm it has. Tried: aimFrame skipped too (its arm kept, no wrist): the crossbow knight's regrip ended
    // 10.7 u off against 5.8 (offhandreach round 3).)
    const bool aimYields = s.aim.yield;
    s.aim.yield          = false;
    if (s.aim.on && s.mode != Mode::Swimming)
    {
        const double a0 = Sys_DoubleTime();
        aimFrame(s, p, c); // (its gun arm at its target, vr_agrunt_ragfire: under the guard)
        for (Goal& gg : s.goals.g)
        {
            if (aimYields && gg.on && gg.key == 0 && gg.priority == 1 &&
                (gg.what == Effector::Gun || gg.what == Effector::Hand))
            {
                gg.on = false; // (aimGoals' gun goal: its key and priority)
            }
        }
        if (s.aim.viaGoals && !aimYields)
        {
            aimGoals(s, p, c); // (... as goals: raggoals, vr_raggoals 1)
        }
        aimRoll(s, p, c); // (lying, you on its off-hand side: it rolls to face you)
        w.aimSeconds += Sys_DoubleTime() - a0;
    }
    if (s.guard.on && s.mode != Mode::Swimming)
    {
        guardFrame(s, p, c); // (its arms up before its face, over the stagger's, the fall's or the get-up's)
    }
}

// The reaches over the clip's pose (and no speed fed forward where they lead). The limbs envFrame reached last frame
// are left to it when it leads (below): it applies their reaches itself, each arm solved once a frame (applied here
// too, last frame's goal first, its blend compounded).
void driveReaches(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    float&                                   t         = w.t;
    za::Array<glm::vec3, ragdoll::maxBones>& spin      = w.spin;
    bool&                                    struggles = w.struggles;
    const bool envLeads = (s.mode == Mode::Dying && !s.dismember.on) || s.mode == Mode::Climbing || s.mode == Mode::Limp;
    const za::U8 envOwns = envLeads ? s.env.reached : 0;
    for (int limb = 0; limb < limbCount; limb++)
    {
        const Reach& r = s.reach[static_cast<za::SizeT>(limb)];
        if (r.weight <= 0.f || (envOwns & (1u << limb)))
        {
            continue;
        }
        reachTargets(s, p, limb, s.target);
        for (int j = 0; j < 2; j++)
        {
            const int b = s.chain[static_cast<za::SizeT>(limb)][static_cast<za::SizeT>(j)];
            if (b >= 0)
            {
                spin[static_cast<za::SizeT>(b)] *= 1.f - za::clamp(r.weight, 0.f, 1.f);
            }
        }
    }
    if (!s.aim.viaGoals)
    {
        const double a0 = Sys_DoubleTime();
        aimWrist(s, p, s.target, spin); // (an armed one's aimed gun: its hand turned onto the target, ragfire2)
        w.aimSeconds += Sys_DoubleTime() - a0;
    }
    if (!envLeads && s.mode == Mode::Falling)
    {
        fallEnv(s, p, c); // (a living fall: a hand may grab another; its other holds let go)
    }
    else if (!envLeads)
    {
        // (what is round him waits, its holds let go)
        envStandDown(s,
                     c,
                     struggles                  ? "struggling"
                     : s.mode == Mode::Swimming ? "swimming"
                     : s.mode == Mode::Dying    ? "dismembered"
                     : s.mode == Mode::Rising   ? "getting up"
                     : s.mode == Mode::Falling  ? "falling"
                                                : "staggering");
    }
    else
    {
        envFrame(s, p, c, t, spin); // (what is round him: the hands' goals over the clip's and the death's)
    }
    // Its shoulders' reach (a struggle's hands over its head), before the targets are clamped to the joints' ranges.
    w.wideArms = shoulderReach(s, p, c.dt);
    // An armed one aiming lying: its torso and head turned to its target, over whatever leads them (ragfire3); or, as
    // goals (raggoals, vr_raggoals 1), its gun, torso and head, and any other goals, over the same.
    const double a0 = Sys_DoubleTime();
    if (s.aim.viaGoals)
    {
        s.aim.bodyWeight = s.aim.torsoWeight = 0.f;
        s.aim.bodyBones = s.aim.neckBones = 0u;
    }
    else
    {
        aimBody(s, p, s.target, spin);
    }
    goalsSolve(s, p, c, s.target, spin);
    holderLook(s, p, c);
    w.aimSeconds += Sys_DoubleTime() - a0;
}

// The strengths, and the joints set.
void driveJoints(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    const ragdoll::Rig&                      rig    = *w.rig;
    float&                                   t      = w.t;
    ClipPose&                                pose   = w.pose;
    za::Array<glm::vec3, ragdoll::maxBones>& spin   = w.spin;
    float&                                   global = w.global;
    global                                          = za::clamp(vr_ragdoll_active_strength.value, 0.f, 3.f);
    // The short get-up has to unfold the torso and arms in a fraction of a second. Keep
    // the tracking rate up throughout preparation within the usual joint and torque limits.
    const bool  shortRise = s.mode == Mode::Rising && s.rise.compact;
    const float hertzAt1  = za::clamp(vr_ragdoll_active_hertz.value * (shortRise ? 2.f : 1.f), 0.f, maxHertz);
    const float damping   = za::clamp(vr_ragdoll_active_damping.value, 0.f, 4.f);
    const float torque    = za::max(vr_ragdoll_active_torque.value, 0.f);
    readGroupGains();
    bool& any = w.any;
    any       = false;
    for (int b = 1; b < p.count; b++)
    {
        const auto i = static_cast<za::SizeT>(b);
        if (!drivable(s, p, b))
        {
            s.strength[i] = 0.f;
            continue;
        }
        const ragdoll::Bone& bone = rig.bones[b];
        float                k    = s.base * fadeAt(s.fade[static_cast<za::SizeT>(channelOf(bone))], t);
        for (int limb = 0; limb < limbCount; limb++)
        {
            const Reach& r  = s.reach[static_cast<za::SizeT>(limb)];
            const auto&  ch = s.chain[static_cast<za::SizeT>(limb)];
            if (r.weight > 0.f && (ch[0] == b || ch[1] == b))
            {
                k = za::max(k, r.strength * za::min(1.f, r.weight * 2.f));
            }
        }
        if (c.struggle && c.struggle->react && !s.struggle.on && rig.head == b)
            k = za::max(k, s.struggle.lookWeight * za::clamp(vr_struggle_look_strength.value, 0.f, 0.9f));
        const bool goalBone = (s.goals.owned & (1u << b)) != 0u; // (a goal's: raggoals, its strength and drive)
        if (goalBone)
        {
            k = za::max(k, s.goals.k[i]);
        }
        if (s.aim.on && s.aim.hand == b && !s.aim.viaGoals)
        {
            k = za::max(k, za::clamp(s.aim.strength, 0.f, 1.f) * za::min(1.f, s.aim.weight * 2.f)); // (its wrist, aimWrist)
        }
        if ((s.aim.bodyBones & (1u << b)) != 0u) // (its torso, neck and head turned to its target lying, aimBody)
        {
            const bool  neck = (s.aim.neckBones & (1u << b)) != 0u;
            const float bk   = neck ? vr_agrunt_ragfire_head.value : vr_agrunt_ragfire_torso.value;
            k = za::max(k, za::clamp(bk, 0.f, 1.f) * za::min(1.f, (neck ? s.aim.bodyWeight : s.aim.torsoWeight) * 2.f));
        }
        // (A landed fall's joint the concussed stirring moves is its: measured, the fading drive held it to a tenth.)
        // (Dying: the Death Studio's gains, its intensity and its channel's: 1 each, as it was.)
        const float dying = s.death.on ? groupGainsNow.death[static_cast<za::SizeT>(channelOf(bone))] : 1.f;
        k               = (s.yield & (1u << b)) != 0u ? 0.f : za::clamp(k * global * s.partScale[i] * dying, 0.f, 3.f);
        const float was = s.strength[i];
        s.strength[i]   = k;
        const b3JointId j = s.joint[i];
        if (k < 0.005f)
        {
            if (was >= 0.005f || t <= c.dt * 1.5f)
            {
                setLimp(s, p, b);
            }
            continue;
        }
        any = true;
        // (the joint's frames: ragpose::jointFrameA, jointFrameB; the authored rig's differ)
        const GroupGains& gg = groupGains(channelOf(bone)); // (vr_ragdoll_active_*_<group>: 1 each by default)
        // (Struggling, its class's arm drive: its arms' springs stiffer, their cap too: struggleFrame's arms.)
        float armDrive = s.struggle.on && channelOf(bone) == Channel::Arms ? s.struggle.arms : 1.f;
        // (An armed one's aimed gun arm and wrist, a struggle's arm drive too: lying, its arm lifts off the floor (ragfire2,
        // measured: at 1 its shoulder's motor held at its most, 15 degrees short of its goal); its motor's cap too.)
        const bool aimed = s.aim.on && !s.aim.viaGoals && s.aim.arm >= 0 &&
                           (b == s.chain[static_cast<za::SizeT>(s.aim.arm)][0] ||
                            b == s.chain[static_cast<za::SizeT>(s.aim.arm)][1] || b == s.aim.hand);
        armDrive         = aimed ? za::max(armDrive, aimArmDrive) : armDrive;
        // (Its torso, neck and head turned to its target lying, ragfire3: its spine lifts its chest off the floor and
        // its neck its head the same way (measured at 1: the enforcer's neck's motor at its cap, its head left on the
        // floor). Eased with its weight: none of it while it stands.)
        const bool  lifts     = (s.aim.bodyBones & (1u << b)) != 0u;
        const float bodyW     = (s.aim.neckBones & (1u << b)) != 0u ? s.aim.bodyWeight : s.aim.torsoWeight;
        const float liftDrive = lifts ? 1.f + (aimBodyDrive - 1.f) * za::clamp(bodyW, 0.f, 1.f) : 1.f;
        armDrive              = za::max(armDrive, liftDrive);
        const float goalDrive = goalBone ? za::max(s.goals.drive[i], 1.f) : 1.f;
        armDrive              = za::max(armDrive, goalDrive);
        const float most      = s.friction +
                                k * s.cap[i] * torque * gg.torque * za::max(aimed ? aimArmDrive : liftDrive, goalDrive);
        const float hertz     = za::min(hertzAt1 * gg.hertz * za::sqrt(k) * armDrive, maxHertz * armDrive);
        // (a goal's joint with its own felt damping ratio: raggoals' Goal::damping, the weight below it counted)
        if (goalBone && bone.parent >= 0)
        {
            glm::vec3   assist = s.goals.assist[i] * (global * s.partScale[i] * dying);
            const float length = glm::length(assist);
            if (length > 1e-4f)
            {
                assist *= za::min(1.f, (most - s.friction) / length);
                torquePart(p, b, assist);
                torquePart(p, bone.parent, -assist);
            }
        }
        const float jointDamping = goalBone && s.goals.zeta[i] > 0.f ? s.goals.zeta[i] : damping * gg.damping;
        if (bone.joint == ragdoll::Joint::Ball)
        {
            const glm::quat q = ragpose::clampSwingTwist(ragpose::toJoint(bone, s.target[i]),
                                                         s.lower[i] * 0.95f,
                                                         s.upper[i] * 0.95f,
                                                         s.coneY[i] * 0.95f);
            b3SphericalJoint_EnableSpring(j, true);
            b3SphericalJoint_SetSpringHertz(j, hertz);
            b3SphericalJoint_SetSpringDampingRatio(j, jointDamping);
            b3SphericalJoint_SetTargetRotation(j, toB3(q));
            b3SphericalJoint_EnableMotor(j, true);
            // (Box3D takes the motor's velocity in joint frame A since upstream #237, no longer the world's: spin[i]
            // is in the parent's (body A's) axes, so out of the frame's own turn; it was the parent's rotation times spin[i].)
            b3SphericalJoint_SetMotorVelocity(j, b3v(glm::inverse(ragpose::jointFrameA(bone)) * spin[i]));
            b3SphericalJoint_SetMaxMotorTorque(j, most);
        }
        else
        {
            const float lo = za::min(s.lower[i], s.upper[i]) * 0.98f, hi = za::max(s.lower[i], s.upper[i]) * 0.98f;
            const float angle = za::clamp(ragpose::twistZ(ragpose::toJoint(bone, s.target[i])), lo, hi);
            b3RevoluteJoint_EnableSpring(j, true);
            b3RevoluteJoint_SetSpringHertz(j, hertz);
            b3RevoluteJoint_SetSpringDampingRatio(j, jointDamping);
            b3RevoluteJoint_SetTargetAngle(j, angle);
            b3RevoluteJoint_EnableMotor(j, true);
            b3RevoluteJoint_SetMotorSpeed(j, glm::dot(spin[i], glm::normalize(bone.hinge)));
            b3RevoluteJoint_SetMaxMotorTorque(j, most);
        }
    }
    if (s.mode == Mode::Rising && pose.valid)
    {
        any = true;
        riseFrame(s, p, c, pose);
    }
}

// The pelvis pin: its anchor to the clip's pelvis (and a stumble's carried way), its pull fading.
void drivePin(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    float&    t      = w.t;
    ClipPose& pose   = w.pose;
    float&    global = w.global;
    bool&     any    = w.any;
    // (... times a shove-off's firmness: staggerShoveFirm, foeshove6.)
    const float firm   = s.mode == Mode::Stagger ? staggerShoveFirm(s.stagger, c) : 1.f;
    const float pinNow = s.pin.force > 0.f ? fadeAt(s.pin.fade, t) * s.pin.force * s.base * global * firm : 0.f;
    if (s.pin.force > 0.f && ((pinNow <= 1e-3f && t >= s.pin.fade.t1) || !pose.valid || cut(p, 0)))
    {
        dropPin(s.pin);
    }
    else if (s.pin.force > 0.f && pinNow > 1e-3f)
    {
        any = true;
        glm::vec3 offset{0.f};
        if (s.mode == Mode::Dying && s.death.stumble)
        {
            const float tau = s.death.proc ? s.death.carryTau : stumbleTau;
            offset          = s.death.walk * (tau * (1.f - za::exp(-t / tau)));
        }
        if (s.mode == Mode::Stagger)
        {
            // Held by a blade in it (ragdollTug what 12): what its pin must hold against, level, moves its pin that
            // way: the whole body comes along, its feet stepping after it; a body's mass over `ledGive` N for each m/s.
            Stagger& led = s.stagger;
            if (led.ledGive > 0.f && B3_IS_NON_NULL(s.pin.joint) && b3Joint_IsValid(s.pin.joint) &&
                B3_IS_NON_NULL(s.pin.anchor) && b3Body_IsValid(s.pin.anchor))
            {
                const glm::vec3 load = level(glmv(b3Joint_GetConstraintForce(s.pin.joint)));
                const glm::vec3 off = level(glmv(b3Body_GetPosition(p.body[0])) - glmv(b3Body_GetPosition(s.pin.anchor)));
                const float offLen = glm::length(off);
                if (offLen > 1e-5f)
                {
                    // (Its mass over the give: it was its mass times it, so more give stood its ground more. 2026-11-08.)
                    led.led += off * (glm::length(load) / za::max(s.totalMass / led.ledGive, 1.f) * c.dt / offLen);
                }
            }
            led.ledGive = 0.f;
            // Carried into a wall (wallglue; his note 2026-11-24: "shoved hard into a wall, they get stuck to it"): its
            // anchor went on through the wall, its pin pressing it against it at its most (body weights; the friction
            // of that held it up). Once the level pushes back against its way more than its weight, the anchor stops
            // where its pelvis has got to.
            if (led.stopShare < 0.f && c.levelPush && led.travel > 1e-3f)
            {
                float back = 0.f;
                for (int b = 0; b < p.count; b++)
                {
                    back += cut(p, b) ? 0.f : c.levelPush(p.body[b], led.dir, c.dt);
                }
                if (back > s.totalMass * c.gravity)
                {
                    const float gone = glm::dot(glmv(b3Body_GetPosition(p.body[0])) - led.pelvis0, led.dir);
                    led.stopShare    = za::clamp(gone / led.travel, 0.f, staggerShare(led, t));
                    if (vr_debug_ragdoll.value || vr_knockdown_debug.value)
                    {
                        Con_Printf(
                            "stagger: %d carried into a wall %.2f s in (it pushed back %.0f N): its carry stopped at %.0f of "
                            "%.0f units\n",
                            c.num,
                            t,
                            back,
                            led.stopShare * led.travel * p.m2u,
                            led.travel * p.m2u);
                    }
                }
            }
            // (Its anchor following the floor under its planted feet up or down (Stagger::rise, staggerGround).)
            // (... and with a shove-off's push: Stagger::shoveOffset, foeshove5.)
            offset = s.stagger.lift + s.stagger.dir * staggerCarry(s.stagger, t) + led.led + s.stagger.shoveOffset +
                     glm::vec3{0.f, 0.f, s.stagger.rise - s.stagger.drop - staggerDip(s.stagger, t)};
        }
        glm::vec3 at   = s.origin + s.turn * (pose.pos[0] * p.k) + offset;
        glm::quat turn = glm::normalize(s.turn * pose.rot[0]);
        if (s.mode == Mode::Rising)
        {
            // Let the legs take the last few centimetres of load. A reversed death can
            // otherwise pull the hips above standing height while the feet are folded.
            const float hip    = at.z + (turn * (p.rig->bones[0].pivot * p.k)).z;
            const float excess = hip - s.rise.standingZ;
            at.z -= za::max(excess, 0.f) + 0.03f * smooth01(1.f + excess / 0.16f);
        }
        // (A climb's pin holds its pelvis's middle (its way's point), not its body's origin: see below.)
        const bool atMiddle = s.mode == Mode::Climbing && s.climb.pinned;
        if (atMiddle) // (its way's point, turned to face the wall and pitched over)
        {
            turn = glm::normalize(glm::slerp(s.climb.rot0, glm::normalize(s.climb.tilt * turn), s.climb.turnBlend));
            at   = s.climb.pinAt;
        }
        const float weight = s.totalMass * c.gravity;
        if (B3_IS_NULL(s.pin.anchor) || !b3Body_IsValid(s.pin.anchor))
        {
            b3BodyDef def       = b3DefaultBodyDef();
            def.type            = b3_kinematicBody;
            def.position        = b3v(at);
            def.rotation        = toB3(turn);
            s.pin.anchor        = b3CreateBody(c.world, &def);
            b3MotorJointDef jd  = b3DefaultMotorJointDef();
            jd.base.bodyIdA     = s.pin.anchor;
            jd.base.bodyIdB     = p.body[0];
            jd.base.localFrameA = b3Transform{b3Vec3_zero, b3Quat_identity};
            jd.base.localFrameB = b3Transform{b3Vec3_zero, b3Quat_identity};
            if (atMiddle)
            {
                // (Its pelvis's middle on its way. Held by its origin, the anchor set off the way by its middle's
                // offset as the way turned it, its middle stayed wherever its pelvis's own turn left it: barely turned
                // (the pin's turn is weak, turnShare), a hell knight's pelvis (its middle well off its origin) hung
                // 16-19 units under its way over the lip with its origin 4 units off the anchor and the pin pulling a
                // tenth of what it could, "stuck at the lip", climb_test seed 8, 2026-11-27.)
                jd.base.localFrameB = b3Transform{b3Body_GetLocalCenter(p.body[0]), b3Quat_identity};
            }
            jd.base.collideConnected = false;
            jd.linearVelocity        = b3Vec3_zero;
            jd.angularVelocity       = b3Vec3_zero;
            jd.maxVelocityForce      = 0.f;
            jd.maxVelocityTorque     = 0.f;
            jd.linearHertz           = s.pin.hertz;
            jd.linearDampingRatio    = 1.f;
            jd.angularHertz          = s.pin.turnHertz > 0.f ? s.pin.turnHertz : s.pin.hertz;
            jd.angularDampingRatio   = 1.f;
            jd.maxSpringForce        = pinNow * weight;
            jd.maxSpringTorque       = pinNow * weight * s.pin.turnShare;
            s.pin.joint              = b3CreateMotorJoint(c.world, &jd);
        }
        else
        {
            b3Body_SetTargetTransform(s.pin.anchor, b3WorldTransform{b3v(at), toB3(turn)}, za::max(c.dt, 1e-4f), true);
            b3MotorJoint_SetMaxSpringForce(s.pin.joint, pinNow * weight);
            b3MotorJoint_SetMaxSpringTorque(s.pin.joint, pinNow * weight * s.pin.turnShare);
            b3MotorJoint_SetLinearHertz(s.pin.joint, s.pin.hertz); // (a limb grab's firm stance stiffens it: ragdollLimbHeld)
        }
    }
}

// Its weight held up by its muscles (a living one standing or rising): a force up on each part.
void driveWeight(DriveWork& w, State& s, const Parts& p, const Context& c)
{
    double& t0       = w.t0;
    float&  t        = w.t;
    bool&   wideArms = w.wideArms;
    bool&   any      = w.any;
    float   up       = fadeAt(s.support, t) * s.base;
    if (s.rise.on && s.rise.floorDrop > 0.f && c.dt > 0.f && c.gravity > 0.f)
    {
        // Let gravity catch the descending deck before supporting the rider's
        // weight again. Never pull the body down through another surface.
        const float gap = b3Body_GetLinearVelocity(p.body[0]).z + s.rise.floorDrop / c.dt;
        up -= za::max(gap, 0.f) / (c.gravity * c.dt);
    }
    if (up > 1e-3f)
    {
        any = true;
        for (int b = 0; b < p.count; b++)
        {
            if (!cut(p, b))
            {
                pushPart(p, b, glm::vec3{0.f, 0.f, b3Body_GetMass(p.body[b]) * c.gravity * up});
            }
        }
    }
    const bool crawlPending = (s.death.on && s.death.crawl) || knockdown(s.mode) || s.struggle.on || wideArms ||
                              deathPending(s, c.now); // (deathproc: its twitches to come, a burning one's roll)
    if (any || crawlPending)
    {
        b3Body_SetAwake(p.body[0], true);
    }
    if (c.trace)
    {
        trace(s, p, c, static_cast<float>(c.now - c.born));
        envTrace(s, p, c, static_cast<float>(c.now - c.born));
    }
    if (!any && !crawlPending && t > 0.25f)
    {
        end(s); // (all limp: today's ragdoll)
    }
    const double spent = Sys_DoubleTime() - t0;
    cost.seconds += spent;
    cost.driven++;
    if (cost.lastFrame != c.now)
    {
        cost.lastFrame = c.now;
        cost.frames++;
    }
}

} // namespace

void drive(State& s, const Parts& p, const Context& c)
{
    DriveWork w;
    if (!p.rig)
    {
        return;
    }
    if (!s.on && c.liquidAt && liquidPending(s, c.now)) // (limp now, falling into a liquid: a swim wakes it)
    {
        const Liquid l = enteredLiquid(p, c, swimParts(p));
        if (l != Liquid::None)
        {
            startSwim(s, p, c, l, static_cast<float>(c.now - s.begun));
        }
    }
    if (!s.on)
    {
        if (c.trace)
        {
            trace(s, p, c, static_cast<float>(c.now - c.born)); // (limp: its motion alone)
        }
        return;
    }
    w.t0                    = Sys_DoubleTime();
    w.rig                   = &*p.rig;
    const ragdoll::Rig& rig = *w.rig;
    w.t                     = static_cast<float>(c.now - s.begun);
    // A limb a hand holds: no strength (the hand's pull isn't fought), easing back over half a second once let go of.
    // (Struggling: only the held part and what hangs from it; the joints above it in its limb kept at a share.)
    za::U32       partly   = 0u;
    const za::U32 slackNow = c.held | (c.now < s.slackUntil ? s.slack : 0u);
    const za::U32 held = s.struggle.on ? struggleSlack(rig, p.count, slackNow, partly) : heldLimbs(rig, p.count, slackNow);
    const float share = za::clamp(vr_struggle_held_share.value, 0.f, 1.f);
    for (int b = 0; b < p.count; b++)
    {
        float& k = s.partScale[static_cast<za::SizeT>(b)];
        k        = (held & (1u << b))     ? 0.f
                   : (partly & (1u << b)) ? za::min(share, k + c.dt * 2.f)
                                          : za::min(1.f, k + c.dt * 2.f);
    }
    driveClipPose(w, s, p, c);
    driveFrames(w, s, p, c);
    driveReaches(w, s, p, c);
    driveJoints(w, s, p, c);
    drivePin(w, s, p, c);
    driveWeight(w, s, p, c);
    aimMeasure(s, p, c, w.aimSeconds); // (raggoals: the aim's jitter, errors and cost, both ways)
}

const char* modeName(Mode m)
{
    constexpr const char* names[] = {"limp", "struggle", "stagger", "falling", "rising", "dying", "climbing", "swimming"};
    const auto i = static_cast<za::SizeT>(m);
    return i < sizeof(names) / sizeof(names[0]) ? names[i] : "?";
}

void setMode(State& s, Mode to)
{
    s.mode = to;
}

void end(State& s)
{
    shoulderRestore(s); // (its shoulders' cones, widened by a struggle)
    envEnd(s);          // (its hands' holds)
    dropPin(s.pin);
    s.on = false;
    setMode(s, Mode::Limp);
}

void release(State& s, const Parts& p)
{
    if (s.on && p.rig)
    {
        for (int b = 1; b < p.count; b++)
        {
            if (drivable(s, p, b))
            {
                setLimp(s, p, b);
                s.strength[static_cast<za::SizeT>(b)] = 0.f;
            }
        }
    }
    end(s);
}

void debugDraw(const State& s, const Parts& p)
{
    if (!p.rig)
    {
        return;
    }
    const ragdoll::Rig& rig   = *p.rig;
    const float         u     = p.m2u;
    constexpr float     width = 0.2f;
    for (int b = 1; b < p.count; b++)
    {
        if (!drivable(s, p, b))
        {
            continue;
        }
        const ragdoll::Bone& bone   = rig.bones[b];
        const auto           i      = static_cast<za::SizeT>(b);
        const glm::vec3      joint  = worldPoint(p, b, bone.pivot) * u;
        const glm::vec3      end    = worldPoint(p, b, bone.end) * u;
        const glm::quat      qp     = bodyRot(p, bone.parent);
        const glm::vec3      target = joint + qp * (s.target[i] * ((bone.end - bone.pivot) * p.k)) * u;
        const float          k      = za::clamp(s.strength[i], 0.f, 1.f);
        const glm::vec4 colour = glm::mix(glm::vec4{0.55f, 0.55f, 0.55f, 0.6f}, glm::vec4{0.2f, 1.f, 0.3f, 1.f}, k);
        lines::line(joint, end, width * 0.5f, glm::vec4{1.f, 1.f, 1.f, 0.7f}, glm::vec4{1.f, 1.f, 1.f, 0.7f});
        lines::line(joint, target, width, colour, colour);
        lines::point(joint, 0.6f + 0.8f * k, colour);
    }
    if (B3_IS_NON_NULL(s.pin.anchor) && b3Body_IsValid(s.pin.anchor))
    {
        const glm::vec3 a = glmv(b3Body_GetPosition(s.pin.anchor)) * u, pelvis = glmv(b3Body_GetPosition(p.body[0])) * u;
        const glm::vec4 yellow{1.f, 0.9f, 0.1f, 1.f};
        lines::line(a, pelvis, width, yellow, yellow);
        lines::point(a, 1.2f, yellow);
    }
    for (int limb = 0; limb < limbCount; limb++)
    {
        const Reach& r = s.reach[static_cast<za::SizeT>(limb)];
        if (r.weight <= 0.f || s.chain[static_cast<za::SizeT>(limb)][1] < 0)
        {
            continue;
        }
        const glm::vec4 red{1.f, 0.15f, 0.1f, za::clamp(r.weight, 0.3f, 1.f)};
        lines::point(r.goal * u, 1.2f, red);
        lines::line(limbEnd(s, p, limb) * u, r.goal * u, width * 0.5f, red, red);
    }
    envDraw(s, p);
}

bool tracking(const State& s, const Parts& p, float& errorDegrees, float& strength)
{
    errorDegrees = strength = 0.f;
    if (!p.rig || !s.on)
    {
        return false;
    }
    int n = 0;
    for (int b = 1; b < p.count; b++)
    {
        const auto i = static_cast<za::SizeT>(b);
        if (!drivable(s, p, b) || s.strength[i] < 0.005f)
        {
            continue;
        }
        const ragdoll::Bone& bone   = p.rig->bones[b];
        const glm::vec3      joint  = worldPoint(p, b, bone.pivot);
        const glm::vec3      actual = worldPoint(p, b, bone.end) - joint;
        const glm::vec3      target = bodyRot(p, bone.parent) * (s.target[i] * ((bone.end - bone.pivot) * p.k));
        const float          la = glm::length(actual), lt = glm::length(target);
        if (la < 1e-5f || lt < 1e-5f)
        {
            continue;
        }
        errorDegrees += glm::degrees(za::acos(za::clamp(glm::dot(actual, target) / (la * lt), -1.f, 1.f)));
        strength += s.strength[i];
        n++;
    }
    if (n == 0)
    {
        return false;
    }
    errorDegrees /= static_cast<float>(n);
    strength /= static_cast<float>(n);
    return true;
}

void describe(const State& s, const Parts& p, int num, double now)
{
    const float                    t = static_cast<float>(now - s.begun);
    za::Array<float, channelCount> str{};
    za::Array<int, channelCount>   n{};
    for (int b = 1; b < p.count; b++)
    {
        if (drivable(s, p, b))
        {
            const auto ch = static_cast<za::SizeT>(channelOf(p.rig->bones[b]));
            str[ch] += s.strength[static_cast<za::SizeT>(b)];
            n[ch]++;
        }
    }
    for (int ch = 0; ch < channelCount; ch++)
    {
        str[static_cast<za::SizeT>(ch)] /= static_cast<float>(za::max(n[static_cast<za::SizeT>(ch)], 1));
    }
    int held = 0;
    for (int b = 0; b < p.count; b++)
    {
        held += s.partScale[static_cast<za::SizeT>(b)] < 0.5f ? 1 : 0;
    }
    const Death&   d      = s.death;
    const Stagger& g      = s.stagger;
    const char*    living = s.rise.on   ? (s.rise.done ? ", risen" : ", getting up")
                            : s.fall.on ? (s.fall.landed >= 0.f ? ", fallen" : ", falling")
                            : g.on      ? (g.outcome == Outcome::Recovered ? ", staggered: recovered" : ", staggering")
                                        : "";
    Con_Printf(
        "  %d: %s %.2f s, strength legs %.2f torso %.2f arms %.2f head %.2f (base %.2f), pin %s, %d parts held "
        "%s%s%s%s%s\n",
        num,
        s.on ? "driven" : "limp",
        t,
        str[0],
        str[1],
        str[2],
        str[3],
        s.base,
        B3_IS_NON_NULL(s.pin.anchor) ? "on" : "off",
        held,
        d.collapse ? ", collapse" : "",
        d.stumble ? ", stumbled" : "",
        d.woundArm >= 0 ? (d.woundArm == 0 ? ", left hand on the wound" : ", right hand on the wound") : "",
        d.crawl ? (d.crawlFrom >= 0.0 ? ", crawling" : ", to crawl") : "",
        living);
    if (g.on || g.outcome != Outcome::Going)
    {
        Con_Printf(
            "     stagger: leaning %.0f deg (at most %.0f), pelvis at %.0f%% of its height at least, %d steps, balance "
            "%.2f\n",
            g.lean,
            g.leanMost,
            g.sag * 100.f,
            g.steps,
            g.balance);
    }
    const Env& e = s.env;
    if (e.on)
    {
        Con_Printf("    round him: left hand %s%s, right hand %s%s, %s, %d catches, %d holds%s\n",
                   gripName(e.hand[0].mode),
                   B3_IS_NON_NULL(e.hand[0].joint) ? " (holding)" : "",
                   gripName(e.hand[1].mode),
                   B3_IS_NON_NULL(e.hand[1].joint) ? " (holding)" : "",
                   e.leaned ? "leaned" : "no lean",
                   e.catches,
                   e.holds,
                   e.curl > 0.f ? ", curled" : "");
    }
}

bool ledgeHand(const State& s, const Parts& p, int arm, glm::vec3& at)
{
    const EnvHand& h = s.env.hand[static_cast<za::SizeT>(arm & 1)];
    if (!s.on || !p.rig || h.mode != Grip::Ledge || B3_IS_NULL(h.joint) || s.chain[static_cast<za::SizeT>(arm & 1)][1] < 0)
    {
        return false;
    }
    at = limbEnd(s, p, arm & 1);
    return true;
}

namespace
{
// ledgebreak: whether a hit at `at` (world, metres) is on the hand of `arm` holding a lip: within
// vr_ragdoll_active_ledge_hit_radius of its forearm's outer half (from the middle of its forearm to the hand's end).
[[nodiscard]] bool onLedgeHand(const State& s, const Parts& p, int arm, const glm::vec3& at)
{
    const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
    if (lo < 0)
    {
        return false;
    }
    const glm::vec3 hand   = limbEnd(s, p, arm);
    const glm::vec3 elbow  = worldPoint(p, lo, p.rig->bones[lo].pivot);
    const glm::vec3 from   = 0.5f * (elbow + hand);
    const glm::vec3 d      = hand - from;
    const float     dd     = glm::dot(d, d);
    const float     t      = dd > 1e-8f ? za::clamp(glm::dot(at - from, d) / dd, 0.f, 1.f) : 1.f;
    const float     radius = za::max(vr_ragdoll_active_ledge_hit_radius.value, 0.f) / p.m2u;
    const float     off    = glm::distance(at, from + t * d);
    if (vr_debug_ragdoll.value)
    {
        Con_Printf("ragenv: a hit %.0f units off its %s hand on the lip (%.0f %.0f %.0f; the hit at %.0f %.0f %.0f): %s\n",
                   off * p.m2u,
                   armName(arm),
                   hand.x * p.m2u,
                   hand.y * p.m2u,
                   hand.z * p.m2u,
                   at.x * p.m2u,
                   at.y * p.m2u,
                   at.z * p.m2u,
                   off <= radius ? "on it" : "not on it");
    }
    return off <= radius;
}
} // namespace

void struck(State& s, const Parts& p, b3BodyId part, const glm::vec3& at, const glm::vec3& way, float impulse)
{
    if (!s.on || !p.rig)
    {
        return;
    }
    s.struggle.struck = s.struggle.on && B3_IS_NON_NULL(part); // (a struggle flinches: struggleFrame)
    if (vr_debug_ragdoll.value)
    {
        for (int b = 0; b < p.count; b++)
        {
            if (B3_ID_EQUALS(p.body[b], part))
            {
                Con_Printf("ragenv: struck on its %s\n", p.rig->bones[b].name);
            }
        }
    }
    for (int arm = 0; arm < 2; arm++)
    {
        EnvHand& h = s.env.hand[static_cast<za::SizeT>(arm)];
        if (h.mode == Grip::None)
        {
            continue;
        }
        // ledgebreak (his ask, 2026-12-04: "if the player stomps or shoots the hand or hits it with a melee attack, the
        // ragdoll loses their grip"): a lip's hand by where the hit landed, whichever part took it (push takes the part
        // whose box is nearest: a leg kicked up onto the lip beside the hand, the hand holding on); a hit on its upper
        // arm, its body, its legs holds on.
        if (h.mode == Grip::Ledge)
        {
            const bool strong = impulse < 0.f || impulse >= vr_ragdoll_active_ledge_hit_min.value;
            if (vr_ragdoll_active_ledge_hit.value != 0.f && strong && onLedgeHand(s, p, arm, at))
            {
                h.struck = true;
                h.hitWay = way;
            }
            continue;
        }
        // The arm's two parts, or a part on its lower one (a rig's own hand: the ogre's, the death knight's hand_l/_r,
        // which hold onto the lip and are what a hit there finds).
        const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
        for (int b = 0; b < p.count; b++)
        {
            const bool ofArm = b == s.chain[static_cast<za::SizeT>(arm)][0] || b == lo ||
                               (lo >= 0 && p.rig->bones[b].parent == lo);
            if (ofArm && B3_ID_EQUALS(p.body[b], part))
            {
                s.env.hand[static_cast<za::SizeT>(arm)].struck = true;
            }
        }
    }
}

void costSince(double& ms, int& frames, int& driven)
{
    ms     = cost.seconds * 1000.0;
    frames = cost.frames;
    driven = cost.driven;
    cost   = Cost{};
}

} // namespace qvr::ragactive
