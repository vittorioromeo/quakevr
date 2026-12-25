// vr_ragclear.cpp -- gunclear (docs/vr-port/GUN_CLEARANCE.md): a downed gunner's arm planned round its own body. Each frame
// a few poses of its gun arm (the way from its shoulder to its hand, how far out, where its elbow points) are posed as its
// joints allow, its wrist turned at you, and its gun measured against its hips, legs, belly, head and other arm where they are
// now. The one kept points at you, clear of them; it is left only for a better one, and the arm eases from one to the next.
// Written for this port; the idea (few samples a frame round the pose kept, a cost for each) is that of sampling planners.

#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include "q_defs.h"
#include "console.h"
#include "vr_b3glm.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragactive_internal.hpp"
#include "vr_ragpose.hpp"

#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_raggoals.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"

namespace qvr::ragactive
{
namespace
{

constexpr int   obstacleMost        = 40;
constexpr int   reachCount          = 4;
constexpr float reaches[reachCount] = {0.95f, 0.8f, 0.64f, 0.48f}; // (of its arm's length)
constexpr float planMargin          = 0.03f; // m: the gun this far off its body, at least, costs nothing
constexpr float armMargin           = 0.01f; // m: ... its arm
constexpr float planLine            = 0.06f; // rad: its line this near you is as good as on you
constexpr float planKeep            = 0.06f; // a new pose's cost at least this much lower to be taken
constexpr float stuckCost           = 0.8f;  // its best pose this bad (its gun or arm in its body),
constexpr int   turnLooks           = 48;    // its body's turns looked at a frame while it is stuck
constexpr float turnTilt            = 1.9f;  // rad: ... its front at most this far from up (on its back or a side)
constexpr float turnYaw             = 0.25f; // ... a cost for each radian swivelled
constexpr float turnRoll            = 0.12f; // ... and rolled
constexpr float turnBad             = 0.9f;  // ... one kept is left when this bad
constexpr float turnGain            = 0.25f; // ... one is gone to when this much better than as it lies
constexpr int   viaLooks            = 64;    // poses to go through first looked at, blocked
constexpr float viaTurn             = 0.15f; // ... a cost for each radian of the way
constexpr float viaNear             = 0.35f; // rad: ... there
constexpr float viaMost             = 0.8f;  // s: ... or given up
constexpr float stuckOff            = 0.26f; // rad: its best pose this far off you, or its gun
constexpr float stuckLine           = 0.5f;  // rad: ... this far, is stuck
constexpr float heldOff             = 0.35f; // rad: its hand this far off the way it is led to is blocked
constexpr float turnAfter           = 0.2f;  // ... this much of stuckTime: its body turns
constexpr float stuckTime           = 0.5f;  // s: ... for this long: its body helps
constexpr int   gunAlong            = 7;     // points along the gun
constexpr int   shotAlong           = 3;     // ... and along the shot before its muzzle

struct Obstacle
{
    b3WorldTransform  at{};
    const b3HullData* hull{nullptr};
    b3Capsule         capsule{};
    glm::vec3         mid{0.f}; // world: its bounds' middle
    float             radius{0.f};
};

// How far (m) world point `w` is outside obstacle `o` (negative: in it). A hull's by its planes: at most its distance.
[[nodiscard]] float gapTo(const Obstacle& o, const glm::vec3& w)
{
    const b3Vec3 p = b3InvTransformWorldPoint(o.at, b3v(w));
    if (o.hull)
    {
        const b3Plane* planes = b3GetHullPlanes(o.hull);
        float          most   = -1e30f;
        for (int i = 0; i < o.hull->faceCount; i++)
        {
            most = za::max(most, b3Dot(planes[i].normal, p) - planes[i].offset);
        }
        return most;
    }
    const b3Vec3 d  = b3Sub(o.capsule.center2, o.capsule.center1);
    const float  dd = b3Dot(d, d);
    const float  t  = dd > 0.f ? za::clamp(b3Dot(b3Sub(p, o.capsule.center1), d) / dd, 0.f, 1.f) : 0.f;
    return b3Length(b3Sub(p, b3MulAdd(o.capsule.center1, t, d))) - o.capsule.radius;
}

// Half how thick limb part `b` is (m): its shape's least way from its middle to its skin.
[[nodiscard]] float thickOf(const Parts& p, int b)
{
    b3ShapeId shape{};
    if (b3Body_GetShapes(p.body[b], &shape, 1) < 1)
    {
        return 0.f;
    }
    if (b3Shape_GetType(shape) == b3_capsuleShape)
    {
        return b3Shape_GetCapsule(shape).radius;
    }
    if (b3Shape_GetType(shape) != b3_hullShape)
    {
        return 0.f;
    }
    const b3HullData* hull   = b3Shape_GetHull(shape);
    const b3Plane*    planes = b3GetHullPlanes(hull);
    float             least  = 0.1f;
    for (int i = 0; i < hull->faceCount; i++)
    {
        least = za::min(least, planes[i].offset - b3Dot(planes[i].normal, hull->center));
    }
    return za::max(least, 0.f);
}

struct Bend
{
    glm::quat rel{1.f, 0.f, 0.f, 0.f}; // the forearm on the upper arm
    glm::vec3 v{0.f};                  // the shoulder to the hand, the upper arm's axes (rest units)
};

struct Scene
{
    const State*                s{nullptr};
    const Parts*                p{nullptr};
    int                         u{-1}, lo{-1}, hand{-1};
    glm::quat                   chest{1.f, 0.f, 0.f, 0.f}; // the shoulder's parent's turn
    glm::vec3                   shoulder{0.f}, target{0.f}, now{0.f}, line{0.f};
    za::Array<Bend, reachCount> bend{};
    glm::quat                   wrist{1.f, 0.f, 0.f, 0.f}; // the hand on the forearm now
    glm::vec3                   gunOff{0.f}, gunHalf{0.f}; // its box's middle from its wrist, the hand's axes (m)
    glm::quat                   gunTurn{1.f, 0.f, 0.f, 0.f};
    float                       thickU{0.f}, thickL{0.f}; // its upper arm's and forearm's (m)
    float                       floor{-1e30f};
    float                       swing{0.f};                  // the cost of each radian its arm has to swing
    glm::vec3                   up{0.f, 0.f, 1.f}, mid{0.f}; // (its body turned about `mid`: up as it is for it then)
    za::Array<Obstacle, obstacleMost> body{};
    int                               n{0};
};

struct Pose
{
    glm::vec3 way{1.f, 0.f, 0.f}, pole{0.f, 0.f, 1.f};
    int       reach{0};
};

struct Judged
{
    float     cost{1e30f}, off{0.f}, gap{1e30f};
    glm::vec3 way{0.f};                  // the way as its shoulder's range leaves it
    glm::quat upper{1.f, 0.f, 0.f, 0.f}; // its upper arm's turn (world)
    float     met{0.f};                  // the part of its cost that is its gun and arm in its body or the floor
};

[[nodiscard]] glm::vec3 across(const glm::vec3& v, const glm::vec3& axis)
{
    return v - axis * glm::dot(v, axis);
}

[[nodiscard]] glm::vec3 unit(const glm::vec3& v, const glm::vec3& other)
{
    const float l = glm::length(v);
    return l > 1e-5f ? v / l : other;
}

[[nodiscard]] float angle(const glm::vec3& a, const glm::vec3& b)
{
    return za::acos(za::clamp(glm::dot(a, b), -1.f, 1.f));
}

// Pose `x`: its gun's line's angle off `at` and its least gap to its body (`at`: where the line is turned to).
[[nodiscard]] Judged judge(const Scene& k, const Pose& x, const glm::vec3& at)
{
    const State&         s = *k.s;
    const Parts&         p = *k.p;
    const ragdoll::Bone &U = p.rig->bones[k.u], &L = p.rig->bones[k.lo], &H = p.rig->bones[k.hand];
    const Bend&          b     = k.bend[static_cast<za::SizeT>(x.reach)];
    const glm::vec3      upper = L.pivot - U.pivot;
    glm::quat            qu    = ragpose::between(b.v, x.way);
    const glm::vec3      e     = across(qu * upper, x.way);
    const glm::vec3      o     = across(x.pole, x.way);
    if (glm::length(e) > 1e-3f && glm::length(o) > 1e-3f)
    {
        qu = glm::angleAxis(za::atan2(glm::dot(x.way, glm::cross(e, o)), glm::dot(e, o)), x.way) * qu;
    }
    qu                 = glm::normalize(k.chest * withinJoint(s, p, k.u, glm::normalize(glm::inverse(k.chest) * qu)));
    const glm::quat ql = qu * b.rel;
    const glm::vec3 elbow = k.shoulder + qu * upper * p.k;
    const glm::vec3 wrist = elbow + ql * (H.pivot - L.pivot) * p.k;
    const glm::vec3 to    = unit(at - wrist, x.way);
    const glm::quat q0    = ql * k.wrist;
    const glm::quat aimed = ragpose::between(q0 * s.aim.local, to) * q0;
    const glm::quat qh    = glm::normalize(ql * withinJoint(s, p, k.hand, glm::normalize(glm::inverse(ql) * aimed)));

    const auto over = [&](const glm::vec3& at) { return k.mid.z + glm::dot(at - k.mid, k.up); };
    Judged     j;
    j.way                = unit(qu * b.v, x.way);
    j.upper              = qu;
    const glm::vec3 line = qh * s.aim.local;
    const glm::quat turn = qh * k.gunTurn;
    const glm::vec3 mid  = wrist + qh * k.gunOff;
    j.off                = angle(line, unit(at - mid, to));

    // Its box as two rows of balls along it (its height is mostly more than its breadth), then the shot's first way.
    const bool  tall   = k.gunHalf.z >= k.gunHalf.y;
    const float thin   = tall ? k.gunHalf.y : k.gunHalf.z;
    const float spread = (tall ? k.gunHalf.z : k.gunHalf.y) - thin;
    const float reach  = glm::length(k.gunHalf) + planMargin;
    float       worst = 0.f, sum = 0.f;
    const auto  add = [&](float gap, float weight)
    {
        const float in = za::clamp((planMargin - gap) / planMargin, 0.f, 4.f);
        worst          = za::max(worst, in * in * weight);
        sum += in * in * weight;
    };
    for (int r = 0; r < (spread > 0.01f ? 2 : 1); r++)
    {
        const float     side = spread > 0.01f ? (r == 0 ? spread : -spread) : 0.f;
        const glm::vec3 row  = mid + turn * (tall ? glm::vec3{0.f, 0.f, side} : glm::vec3{0.f, side, 0.f});
        for (int i = 0; i < gunAlong; i++)
        {
            const float     f    = -1.f + 2.f * static_cast<float>(i) / static_cast<float>(gunAlong - 1);
            const glm::vec3 ball = row + turn * glm::vec3{f * za::max(k.gunHalf.x - thin, 0.f), 0.f, 0.f};
            float           gap  = over(ball) - thin - k.floor;
            for (int q = 0; q < k.n; q++)
            {
                const Obstacle& c = k.body[static_cast<za::SizeT>(q)];
                if (glm::length(c.mid - mid) > c.radius + reach)
                {
                    continue;
                }
                gap = za::min(gap, gapTo(c, ball) - thin);
            }
            j.gap = za::min(j.gap, gap);
            add(gap, 1.f);
        }
    }
    const glm::vec3 muzzle = mid + line * k.gunHalf.x;
    for (int i = 1; i <= shotAlong; i++)
    {
        const glm::vec3 ball = muzzle + line * (0.12f * static_cast<float>(i));
        float           gap  = 1e30f;
        for (int q = 0; q < k.n; q++)
        {
            gap = za::min(gap, gapTo(k.body[static_cast<za::SizeT>(q)], ball));
        }
        add(gap, 0.5f);
    }
    // Its arm, as thick as it is, out of its trunk, legs and head and over the floor: it can't go where its body is
    // (planned folded into its chest, it lay against it 45 degrees short, its gun as far off you).
    float      arm  = 0.f;
    const auto limb = [&](const glm::vec3& ball, float thick, bool upper)
    {
        float gap = over(ball) - k.floor - thick;
        for (int q = 0; q < k.n; q++)
        {
            const Obstacle& c = k.body[static_cast<za::SizeT>(q)];
            if (glm::length(c.mid - ball) < c.radius + thick + planMargin)
            {
                gap = za::min(gap, gapTo(c, ball) - thick);
            }
        }
        const float in = za::clamp((armMargin - gap) / planMargin, 0.f, 4.f);
        arm += in * in * (upper ? 0.5f : 1.f);
    };
    limb(k.shoulder + (elbow - k.shoulder) * 0.65f, k.thickU, true);
    limb(elbow, k.thickL, false);
    limb(elbow + (wrist - elbow) * 0.5f, k.thickL, false);
    limb(wrist, k.thickL, false);
    j.met  = 0.5f * worst + 0.05f * sum + 0.35f * arm;
    j.cost = 1.2f * za::max(0.f, j.off - planLine) + j.met + k.swing * angle(j.way, k.now);
    return j;
}

// `n`'s place in a sequence that fills 0..1 evenly (base 2, 3, 5).
[[nodiscard]] float halton(za::U32 n, za::U32 base)
{
    float f = 1.f, r = 0.f;
    for (; n > 0u; n /= base)
    {
        f /= static_cast<float>(base);
        r += f * static_cast<float>(n % base);
    }
    return r;
}

// A pose from anywhere in its reach (`n`: the next of a sequence that fills it evenly), its pole from `near` about it.
[[nodiscard]] Pose anywhere(za::U32 n, const glm::vec3& near)
{
    const float     z = 1.f - 2.f * halton(n, 2u), a = glm::two_pi<float>() * halton(n, 3u);
    const float     r = za::sqrt(za::max(0.f, 1.f - z * z));
    const glm::vec3 way{r * za::cos(a), r * za::sin(a), z};
    const float     turn = glm::two_pi<float>() * halton(n, 5u);
    const glm::vec3 e = unit(across(za::abs(way.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}, way), near);
    return Pose{way, e * za::cos(turn) + glm::cross(way, e) * za::sin(turn), static_cast<int>(n % reachCount)};
}

// The arm, its gun and its body as they are now. False: no such arm (its wrist gone, its gun not on its hand).
[[nodiscard]] bool look(Scene& k, const State& s, const Parts& p, const Context& c, const glm::vec3& target)
{
    const Aim& a = s.aim;
    k.s          = &s;
    k.p          = &p;
    k.u          = s.chain[static_cast<za::SizeT>(a.arm)][0];
    k.lo         = s.chain[static_cast<za::SizeT>(a.arm)][1];
    k.hand       = a.hand;
    if (k.u < 0 || k.lo < 0 || k.hand < 0 || c.gunHalf.x <= 0.f || (c.gunHand != k.hand && c.gunHand != k.lo) ||
        p.rig->bones[k.lo].joint != ragdoll::Joint::Hinge || p.rig->bones[k.hand].parent != k.lo ||
        glm::length(a.local) < 0.5f)
    {
        if (vr_debug_ragdoll.value >= 2.f)
        {
            Con_Printf("ragclear: %d not planned: arm %d %d hand %d, gun on %d (half %.2f m), line %.2f\n",
                       c.num,
                       k.u,
                       k.lo,
                       k.hand,
                       c.gunHand,
                       c.gunHalf.x,
                       glm::length(a.local));
        }
        return false;
    }
    const ragdoll::Bone &U = p.rig->bones[k.u], &L = p.rig->bones[k.lo];
    k.chest              = bodyRot(p, U.parent);
    k.shoulder           = worldPoint(p, k.u, U.pivot);
    k.target             = target;
    k.now                = unit(limbEnd(s, p, a.arm) - k.shoulder, glm::vec3{1.f, 0.f, 0.f});
    const glm::quat qh   = bodyRot(p, k.hand);
    k.line               = qh * a.local;
    k.wrist              = glm::normalize(glm::inverse(bodyRot(p, k.lo)) * qh);
    k.gunOff             = glm::inverse(qh) * (c.gunMid - worldPoint(p, k.hand, p.rig->bones[k.hand].pivot));
    k.gunTurn            = glm::normalize(glm::inverse(qh) * c.gunTurn);
    k.gunHalf            = c.gunHalf;
    k.thickU             = thickOf(p, k.u);
    k.thickL             = thickOf(p, k.lo);
    k.swing              = vr_raggoals_gun_plan_swing.value;
    k.floor              = floorAt(c, k.shoulder, 0.5f, -1e30f);
    const glm::vec3 axis = glm::normalize(L.hinge);
    const float lo = s.lower[static_cast<za::SizeT>(k.lo)] * 0.98f, hi = s.upper[static_cast<za::SizeT>(k.lo)] * 0.98f;
    for (int i = 0; i < reachCount; i++)
    {
        Bend& b = k.bend[static_cast<za::SizeT>(i)];
        b.rel   = glm::angleAxis(ragpose::bendFor(U.pivot,
                                                  L.pivot,
                                                  L.end,
                                                  axis,
                                                  za::min(lo, hi),
                                                  za::max(lo, hi),
                                                  reaches[i] * limbLength(s, p, a.arm) / za::max(p.k, 1e-6f),
                                                  b.v),
                                 axis);
    }
    for (int b = 0; b < p.count; b++)
    {
        const ragdoll::Bone& bone = p.rig->bones[b];
        if (cut(p, b) || bone.joint == ragdoll::Joint::Loose || onBone(*p.rig, b, k.u) ||
            !ZA_STRNCMP(bone.name, "clavicle", 8))
        {
            continue;
        }
        za::Array<b3ShapeId, 8> shapes{};
        const int               n = b3Body_GetShapes(p.body[b], shapes.data(), 8);
        for (int i = 0; i < n && k.n < obstacleMost; i++)
        {
            const b3ShapeId   shape = shapes[static_cast<za::SizeT>(i)];
            const b3ShapeType type  = b3Shape_GetType(shape);
            if (type != b3_hullShape && type != b3_capsuleShape)
            {
                continue;
            }
            Obstacle& o      = k.body[static_cast<za::SizeT>(k.n++)];
            o.at             = b3Body_GetTransform(p.body[b]);
            o.hull           = type == b3_hullShape ? b3Shape_GetHull(shape) : nullptr;
            o.capsule        = type == b3_capsuleShape ? b3Shape_GetCapsule(shape) : b3Capsule{};
            const b3AABB box = b3Shape_GetAABB(shape);
            o.mid            = (glmv(box.lowerBound) + glmv(box.upperBound)) * 0.5f;
            o.radius         = glm::length(glmv(box.upperBound) - glmv(box.lowerBound)) * 0.5f;
        }
    }
    return true;
}

// `x` led to `want` by a critically damped spring of `hz` (its exact step: steady at any frame time).
void follow(glm::vec3& x, glm::vec3& v, const glm::vec3& want, float hz, float dt)
{
    const float     w = glm::two_pi<float>() * hz, h = za::clamp(dt, 0.f, 0.1f), e = glm::exp(-w * h);
    const glm::vec3 off = x - want, j = v + off * w;
    x = want + (off + j * h) * e;
    v = (v - j * (w * h)) * e;
}

// Where its whole body should turn to (swivelled on the floor, rolled about its spine) for a pose of its arm that points
// its gun at you clear of it: some turns looked at a frame, each with a pose, against the one kept. `cost`: its best as it lies.
void seekTurn(Clear& m, const Scene& now, const Parts& p, const glm::vec3& target, float cost)
{
    const float     most = glm::radians(za::clamp(vr_raggoals_gun_plan_turn.value, 0.f, 180.f));
    const int       ch   = chestOf(p);
    const glm::vec3 up{0.f, 0.f, 1.f};
    Scene           k     = now;
    k.mid                 = glmv(b3Body_GetWorldCenter(p.body[ch]));
    const glm::vec3 level = across(k.mid - glmv(b3Body_GetWorldCenter(p.body[0])), up);
    const glm::vec3 front = across(bodyRot(p, ch) * glm::vec3{1.f, 0.f, 0.f}, unit(level, up));
    if (most <= 0.f || glm::length(level) < 0.1f || glm::length(front) < 0.2f)
    {
        m.turning = m.turned = false;
        return;
    }
    const glm::vec3 axis = glm::normalize(level), f = glm::normalize(front);
    const float     isUp = za::atan2(glm::dot(axis, glm::cross(up, f)), glm::dot(up, f));
    const glm::quat q    = bodyRot(p, ch);
    // (Its body turned: you, and up, turned the other way about its chest instead.)
    const auto costOf = [&](float yaw, float roll, const Pose& x)
    {
        const glm::quat back = glm::inverse(glm::angleAxis(yaw, up) * glm::angleAxis(roll, axis));
        k.up                 = back * up;
        return judge(k, x, k.mid + back * (target - k.mid)).cost + turnYaw * za::abs(yaw) + turnRoll * za::abs(roll);
    };
    const auto wrap = [](float a) { return za::atan2(za::sin(a), za::cos(a)); };
    float      yaw = 0.f, roll = 0.f, best = 1e30f;
    Pose       pose;
    if (m.turning)
    {
        yaw  = za::atan2(glm::cross(axis, m.heading).z, glm::dot(axis, m.heading));
        roll = wrap(m.front - isUp);
        pose = Pose{q * m.turnWay, q * m.turnPole, m.turnReach};
        best = costOf(yaw, roll, pose);
    }
    else if (cost < stuckCost)
    {
        return; // (none wanted yet)
    }
    if (m.turned && best > turnBad && cost < turnBad)
    {
        m.turning = m.turned = false; // (no use any more, you moved: as it lies will do)
        return;
    }
    if (!m.turned || best > turnBad)
    {
        const float held = best;
        for (int i = 0; i < turnLooks; i++)
        {
            const za::U32 n = ++m.turnLook;
            // (Half of them about the best so far.)
            const bool  near = m.turning && (n & 1u) != 0u;
            const float s1 = halton(n, 7u) * 2.f - 1.f, s2 = halton(n, 11u) * 2.f - 1.f;
            const float y = near ? za::clamp(yaw + s1 * 0.3f, -most, most) : s1 * most;
            const float r = near ? roll + s2 * 0.3f : wrap(s2 * turnTilt - isUp);
            Pose        x = anywhere(n, axis);
            if (near)
            {
                x = Pose{unit(pose.way + x.way * 0.35f, pose.way), unit(pose.pole + x.pole * 0.35f, pose.pole), pose.reach};
            }
            const float j = costOf(y, r, x);
            if (j < best && (near || !m.turned || j < held - planKeep))
            {
                best      = j;
                yaw       = y;
                roll      = r;
                pose      = x;
                m.turning = true;
            }
        }
        if (m.turning)
        {
            m.heading   = glm::angleAxis(yaw, up) * axis;
            m.front     = wrap(isUp + roll);
            m.turnWay   = glm::inverse(q) * pose.way;
            m.turnPole  = glm::inverse(q) * pose.pole;
            m.turnReach = pose.reach;
        }
    }
    m.turned = m.turned || (m.turning && m.stuck > turnAfter && best < cost - turnGain);
}

// Its gun caught on its own body on its way to `goal`: the pose it goes through first (kept in `m`), the one of those looked
// at whose two ways, from the arm as it is and on to `goal`, meet its body least, when that is better than straight there.
void seekVia(Clear& m, const Scene& k, const Pose& now, const Pose& goal, const glm::vec3& target, float dt)
{
    const auto between = [&](const Pose& a, const Pose& b, float f)
    {
        Pose x;
        x.way   = unit(glm::mix(a.way, b.way, f), b.way);
        x.pole  = unit(glm::mix(a.pole, b.pole, f), b.pole);
        x.reach = f < 0.5f ? a.reach : b.reach;
        return judge(k, x, target).met;
    };
    if (m.via)
    {
        m.viaFor += dt;
        if (angle(k.now, m.viaWay) < viaNear || m.viaFor > viaMost)
        {
            m.via     = false; // (there, or not to be reached either)
            m.blocked = 0.f;
        }
        return;
    }
    if (m.blocked < vr_raggoals_gun_plan_via.value)
    {
        return;
    }
    float best = between(now, goal, 0.33f) + between(now, goal, 0.67f) + viaTurn * angle(now.way, goal.way) - planKeep;
    for (int i = 0; i < viaLooks; i++)
    {
        const Pose x = anywhere(++m.turnLook, goal.pole);
        float      j = viaTurn * (angle(now.way, x.way) + angle(x.way, goal.way));
        j            = j < best ? j + judge(k, x, target).met : j;
        j            = j < best ? j + between(now, x, 0.5f) : j;
        j            = j < best ? j + between(x, goal, 0.33f) + between(x, goal, 0.67f) : j;
        if (j < best)
        {
            best       = j;
            m.via      = true;
            m.viaFor   = 0.f;
            m.viaWay   = x.way;
            m.viaPole  = x.pole;
            m.viaReach = x.reach;
        }
    }
}

} // namespace

namespace detail
{

bool clearArm(State& s, const Parts& p, const Context& c, const glm::vec3& target, glm::vec3& hand, glm::vec3& pole)
{
    Clear& m = s.aim.clear;
    Scene  k;
    if (vr_raggoals_gun_plan.value == 0.f || !look(k, s, p, c, target))
    {
        m = Clear{};
        return false;
    }
    const ragdoll::Bone &U = p.rig->bones[k.u], &L = p.rig->bones[k.lo];
    const glm::vec3      elbow = unit(across(bodyRot(p, k.u) * (L.pivot - U.pivot), k.now), glm::vec3{0.f, 0.f, 1.f});

    Pose   best;
    Judged kept;
    if (m.on)
    {
        best = Pose{m.way, m.pole, m.reach};
        kept = judge(k, best, target);
    }
    // Half way there too, for a pose that would be taken: its hand's way and its gun's line half turned.
    const auto onTheWay = [&](const Pose& x)
    {
        Pose half             = x;
        half.way              = unit(k.now + x.way, x.way);
        half.pole             = unit(elbow + x.pole, x.pole);
        const glm::vec3 wrist = k.shoulder + half.way * (reaches[x.reach] * limbLength(s, p, s.aim.arm));
        const Judged    j     = judge(k, half, wrist + unit(k.line + unit(target - wrist, k.line), k.line) * 2.f);
        return 0.3f * j.met;
    };
    const auto turned = [&](const Pose& x)
    {
        return m.on ? (1.f - m.blocked) * 0.12f * angle(x.way, m.way) + 0.04f * angle(x.pole, m.pole)
                    : 0.04f * angle(x.pole, elbow);
    };
    if (m.on)
    {
        const bool held = angle(k.now, unit(m.hand, k.now)) > heldOff;
        m.blocked       = za::clamp(m.blocked + (held ? c.dt : -2.f * c.dt) / stuckTime, 0.f, 1.f);
    }
    const float now      = m.on ? kept.cost : 1e30f;
    float       cost     = m.on ? now - planKeep : 1e30f;
    Pose        pick     = best;
    Judged      got      = kept;
    const auto  consider = [&](const Pose& x)
    {
        Judged j = judge(k, x, target);
        j.cost += turned(x);
        if (j.cost < cost)
        {
            j.cost += onTheWay(x);
            if (j.cost < cost)
            {
                cost = j.cost;
                pick = x;
                got  = j;
            }
        }
    };
    if (!m.on)
    {
        const glm::vec3 sight = unit(target - k.shoulder, k.now);
        for (int i = 0; i < reachCount; i++)
        {
            consider(Pose{k.now, elbow, i});
            consider(Pose{sight, elbow, i});
            consider(Pose{sight, unit(across(glm::vec3{0.f, 0.f, 1.f}, sight), elbow), i});
        }
    }
    if (m.turning) // (the pose its body turns for: it may do before it is there)
    {
        const glm::quat q = bodyRot(p, chestOf(p));
        consider(Pose{q * m.turnWay, q * m.turnPole, m.turnReach});
    }
    const int fresh = m.on ? za::max(0, static_cast<int>(vr_raggoals_gun_plan.value)) : 160;
    for (int i = 0; i < fresh; i++)
    {
        consider(anywhere(++m.turn, elbow));
    }
    // ... and about the best so far: a finer look each frame.
    for (int round = m.on ? 1 : 3; round > 0; round--)
    {
        const float     step = 0.4f / static_cast<float>(1u << (++m.fine % 4u));
        const Pose      at   = pick;
        const glm::vec3 a = unit(across(at.pole, at.way), elbow), b = glm::cross(at.way, a);
        for (const glm::vec3& d : {a, -a, b, -b})
        {
            consider(Pose{unit(at.way + d * step, at.way), at.pole, at.reach});
        }
        for (const float side : {1.f, -1.f})
        {
            consider(Pose{at.way, unit(a + b * (side * 1.5f * step), a), at.reach});
            const int next = at.reach + (side > 0.f ? 1 : -1);
            if (next >= 0 && next < reachCount)
            {
                consider(Pose{at.way, at.pole, next});
            }
        }
    }
    int nearest = 0; // (its arm as it is, as a pose)
    for (int i = 1; i < reachCount; i++)
    {
        const float len = glm::length(limbEnd(s, p, s.aim.arm) - k.shoulder) / za::max(limbLength(s, p, s.aim.arm), 1e-6f);
        nearest = za::abs(reaches[i] - len) < za::abs(reaches[nearest] - len) ? i : nearest;
    }
    const bool first = !m.on;
    m.on             = true;
    m.way            = got.way;
    m.pole           = unit(across(pick.pole, m.way), pick.pole);
    m.reach          = pick.reach;
    m.off            = got.off;
    m.gap            = got.gap;
    if (first)
    {
        m.hand    = k.now * reaches[nearest]; // (led there from where it is)
        m.bow     = elbow;
        m.handVel = m.bowVel = glm::vec3{0.f};
    }
    const bool bad = got.cost > stuckCost || m.off > stuckOff || angle(k.line, unit(target - k.shoulder, k.line)) > stuckLine;
    m.stuck = za::clamp(m.stuck + (bad ? c.dt : -c.dt) / stuckTime, 0.f, 1.f);
    seekTurn(m, k, p, target, bad ? za::max(got.cost, stuckCost) : got.cost);
    const float hz = za::clamp(vr_raggoals_gun_plan_follow.value, 0.1f, 20.f);
    seekVia(m, k, Pose{k.now, elbow, nearest}, Pose{m.way, m.pole, m.reach}, target, c.dt);
    follow(m.hand, m.handVel, m.via ? m.viaWay * reaches[m.viaReach] : m.way * reaches[m.reach], hz, c.dt);
    follow(m.bow, m.bowVel, m.via ? m.viaPole : m.pole, hz, c.dt);
    // (Opposite ways: eased through its shoulder, it would fold; out at its least reach instead.)
    const float     out = glm::length(m.hand);
    const glm::vec3 way = unit(m.hand, m.way);
    hand                = k.shoulder + way * (za::max(out, reaches[reachCount - 1]) * limbLength(s, p, s.aim.arm));
    pole                = unit(across(m.bow, way), m.pole);
    if (vr_debug_ragdoll.value >= 2.f)
    {
        const glm::quat relNow = glm::inverse(bodyRot(p, k.u)) * bodyRot(p, k.lo);
        const auto      degs = [](const glm::quat& q) { return glm::degrees(glm::length(ragpose::rotationVector(q))); };
        const glm::vec3 ePlan = got.upper * (L.pivot - U.pivot), eNow = bodyRot(p, k.u) * (L.pivot - U.pivot);
        Con_Printf("ragarm: upper %.0f deg off its plan (its bone %.0f), elbow %.0f, floor %.2f m under its shoulder; on",
                   degs(got.upper * glm::inverse(bodyRot(p, k.u))),
                   glm::degrees(angle(unit(ePlan, ePlan), unit(eNow, eNow))),
                   degs(k.bend[static_cast<za::SizeT>(m.reach)].rel * glm::inverse(relNow)),
                   k.shoulder.z - k.floor);
        for (const int b : {k.u, k.lo, k.hand})
        {
            za::Array<b3ContactData, 8> touch{};
            const int                   n = b3Body_GetContactData(p.body[b], touch.data(), 8);
            for (int i = 0; i < n; i++)
            {
                const b3ContactData& d  = touch[static_cast<za::SizeT>(i)];
                const b3BodyId       a1 = b3Shape_GetBody(d.shapeIdA), b1 = b3Shape_GetBody(d.shapeIdB);
                const b3BodyId       other = B3_ID_EQUALS(a1, p.body[b]) ? b1 : a1;
                const char*          name  = "world";
                for (int q = 0; q < p.count; q++)
                {
                    name = !cut(p, q) && B3_ID_EQUALS(other, p.body[q]) ? p.rig->bones[q].name : name;
                }
                Con_Printf(" %s/%s", p.rig->bones[b].name, name);
            }
        }
        Con_Printf("\n");
        Con_Printf("ragturn: %d stuck %.2f blocked %.2f turn %d %d via %d\n",
                   c.num,
                   m.stuck,
                   m.blocked,
                   m.turning ? 1 : 0,
                   m.turned ? 1 : 0,
                   m.via ? 1 : 0);
        Con_Printf("ragclear: %d gun %.0f deg off, %.1f cm clear (cost %.2f, kept %.2f), reach %.2f; now %.0f deg from it\n",
                   c.num,
                   glm::degrees(m.off),
                   100.f * m.gap,
                   got.cost,
                   now,
                   reaches[m.reach],
                   glm::degrees(angle(k.now, way)));
    }
    return true;
}

} // namespace detail
} // namespace qvr::ragactive
