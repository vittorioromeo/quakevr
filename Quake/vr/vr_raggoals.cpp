// vr_raggoals.cpp -- ragdoll goals: goal-driven active ragdoll control (vr_ragactive.hpp, "Ragdoll goals";
// docs/vr-port/RAGDOLL_GOALS.md). His words (2026-11-28): "I want the gun to be at this position with this orientation,
// roughly in 0.75s ... the torso to get at around 45 deg in about 1s ... the head to continuously face the player ...
// turning towards the player in around 0.1s." Ideas (no code) from delirium-physics (GPL-3.0; RAGDOLL_GOALS.md section 1):
// goals own body-part masks, a turn shared over a chain by the joints' ranges, no overshoot in a frame, gravity carried.

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/mat3x3.hpp>
#include <glm/matrix.hpp>
#include "q_defs.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "vr_b3glm.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive.hpp"
#include "vr_ragactive_internal.hpp"

#include "cvars/vr_cvars_debug.hpp"
#include "tunables/vr_tunables_agrunt.hpp"
#include "tunables/vr_tunables_misc_r.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "vr_ragpose.hpp"
#include "vr_testkit.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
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

constexpr float goalFadeIn = 0.1f; // s: a goal's strength eased in as it takes its bones (its path starts where they are)
constexpr float goalFadeOut  = 0.3f;  // s: ... out past its `until` (the aim's aimOut)
constexpr float spinMost     = 12.f;  // rad/s: a goal joint's motor at most
constexpr float ffSmooth     = 0.05f; // s: the path's joint speed (the motor's feed-forward) smoothed over this
constexpr float feltMost     = 12.f; // a goal joint's felt damping (Goal::damping): Box3D's ratio at most this times it
constexpr float blockedAfter = 0.3f; // s: past its time and no better for this long: blocked
constexpr float blockedGain  = 0.05f; // ... better by this share counts
constexpr int   chainMost    = 8;

// Minimum jerk (Flash & Hogan): 0 at 0, 1 at 1, no speed and no acceleration at either end.
[[nodiscard]] float minJerk(float tau)
{
    const float t = za::clamp(tau, 0.f, 1.f);
    return t * t * t * (10.f + t * (-15.f + 6.f * t));
}

[[nodiscard]] glm::vec3 unitOr(const glm::vec3& v, const glm::vec3& fallback)
{
    const float l = glm::length(v);
    return l > 1e-6f ? v / l : fallback;
}

// The way from unit `a` to unit `b`, `t` of the turn along (the short way).
[[nodiscard]] glm::vec3 slerpDir(const glm::vec3& a, const glm::vec3& b, float t)
{
    const glm::quat q = ragpose::between(a, b);
    return glm::normalize(glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, q, za::clamp(t, 0.f, 1.f)) * a);
}

[[nodiscard]] float angleOf(const glm::vec3& a, const glm::vec3& b)
{
    const float la = glm::length(a), lb = glm::length(b);
    if (la < 1e-6f || lb < 1e-6f)
    {
        return 0.f;
    }
    return za::acos(za::clamp(glm::dot(a, b) / (la * lb), -1.f, 1.f));
}

[[nodiscard]] glm::vec3 centreOf(const Parts& p, int b)
{
    return b3glm::glmv(b3Body_GetWorldCenter(p.body[b]));
}

// A joint's range for sharing a turn (delirium's split by limits): a ball's cone, a hinge's half range.
[[nodiscard]] float rangeOf(const State& s, const Parts& p, int b)
{
    const auto i = static_cast<za::SizeT>(b);
    if (p.rig->bones[b].joint == ragdoll::Joint::Ball)
    {
        return za::max(s.lower[i], 0.01f);
    }
    return za::max(za::abs(s.upper[i] - s.lower[i]) * 0.5f, 0.01f);
}

// The hand bone on an arm's forearm (a ball: the soldier's, the enforcer's hand_l/_r; -1 none).
[[nodiscard]] int handOf(const State& s, const Parts& p, int arm)
{
    const int lo = s.chain[static_cast<za::SizeT>(arm)][1];
    for (int b = 0; b < p.count && lo >= 0; b++)
    {
        if (p.rig->bones[b].parent == lo && p.rig->bones[b].joint == ragdoll::Joint::Ball && drivable(s, p, b))
        {
            return b;
        }
    }
    return -1;
}

// A goal's chain: the bones it drives (Torso: from its pelvis up to its chest; Head: above its chest up to its head; an
// arm: its upper arm, forearm and, a Gun, its hand) and its root (the bone its path is held in: the pelvis, the chest,
// the shoulder's parent). Torso's and Head's from the root up.
struct Chain
{
    za::Array<int, chainMost> b{};
    int                       n{0};
    int                       root{-1};
    za::U32                   mask{0u};
};

Chain chainOf(const State& s, const Parts& p, const Goal& g)
{
    Chain      ch;
    const auto add = [&](int b)
    {
        if (b > 0 && b < p.count && ch.n < chainMost && drivable(s, p, b))
        {
            ch.b[static_cast<za::SizeT>(ch.n++)] = b;
            ch.mask |= 1u << b;
        }
    };
    const int chest = chestOf(p);
    const int head  = p.rig->head;
    if (g.what == Effector::Torso || g.what == Effector::Head)
    {
        const bool torso = g.what == Effector::Torso;
        if (chest <= 0 || (!torso && (head <= 0 || head >= p.count || cut(p, head))))
        {
            return ch;
        }
        za::Array<int, chainMost> up{};
        int                       n = 0;
        for (int b = torso ? chest : head; b > 0 && n < chainMost && (torso || b != chest); b = p.rig->bones[b].parent)
        {
            up[static_cast<za::SizeT>(n++)] = b;
        }
        for (int i = n - 1; i >= 0; i--)
        {
            add(up[static_cast<za::SizeT>(i)]);
        }
        ch.root = torso ? 0 : chest;
        return ch;
    }
    if (g.arm < 0 || g.arm > 1 || !limbWhole(s, p, g.arm))
    {
        return ch;
    }
    const int u = s.chain[static_cast<za::SizeT>(g.arm)][0];
    add(u);
    add(s.chain[static_cast<za::SizeT>(g.arm)][1]);
    if (g.what == Effector::Gun)
    {
        add(handOf(s, p, g.arm));
    }
    ch.root = u >= 0 ? p.rig->bones[u].parent : -1;
    return ch;
}

// The bones each goal takes: in priority order (ties: the earlier slot), each those of its chain no earlier goal took.
// (Pure: test 239's checks call it.)
void assignBones(const za::Array<za::U32, goalMost>& want,
                 const za::Array<int, goalMost>&     priority,
                 za::Array<za::U32, goalMost>&       got)
{
    za::U32                   taken = 0u;
    za::Array<bool, goalMost> done{};
    for (int round = 0; round < goalMost; round++)
    {
        int best = -1;
        for (int i = 0; i < goalMost; i++)
        {
            const auto ii = static_cast<za::SizeT>(i);
            if (!done[ii] && priority[ii] >= 0 && (best < 0 || priority[ii] < priority[static_cast<za::SizeT>(best)]))
            {
                best = i;
            }
        }
        if (best < 0)
        {
            break;
        }
        const auto bi = static_cast<za::SizeT>(best);
        done[bi]      = true;
        got[bi]       = want[bi] & ~taken;
        taken |= got[bi];
    }
}

// A goal's report after its solve: its error now (m or rad) against its tolerance and its best.
void report(Goal& g, double now, float err, float pathErr)
{
    g.err     = err;
    g.pathErr = pathErr;
    if (err < g.best * (1.f - blockedGain))
    {
        g.best   = err;
        g.bestAt = now;
    }
    g.reached = err <= g.tolerance;
    if (g.reached && g.reachedAt < 0.0)
    {
        g.reachedAt = now;
    }
    g.blocked = !g.reached && now > g.from + static_cast<double>(g.duration + blockedAfter) &&
                now - g.bestAt > static_cast<double>(blockedAfter);
}

// ---- The solves: each goal's path point now, as its bones' joint targets (blended in by its weight) ----

void solveTorso(Goal&                                    g,
                const State&                             s,
                const Parts&                             p,
                const Context&                           c,
                const Chain&                             ch,
                bool                                     start,
                za::Array<glm::quat, ragdoll::maxBones>& target)
{
    const int       chest  = chestOf(p);
    const glm::quat pelvis = bodyRot(p, 0);
    const glm::vec2 now    = bendTwistTo(glm::inverse(pelvis) * (bodyRot(p, chest) * glm::vec3{1.f, 0.f, 0.f}), false);
    if (start)
    {
        g.startBT = now;
    }
    const bool      prone = (pelvis * glm::vec3{1.f, 0.f, 0.f}).z < -0.5f;
    const glm::vec2 want  = bendTwistTo(glm::inverse(pelvis) * (g.look - centreOf(p, chest)), prone);
    const glm::vec2 end{za::clamp(want.x, -g.angle, g.angle), za::clamp(want.y, -g.angle, g.angle)};
    const glm::vec2 at = glm::mix(g.startBT, end, g.path);
    // (From its pelvis up: each bone its range's share of what is left, within its joint's range, the rest to the next.)
    glm::vec2 left      = at;
    float     rangeLeft = 0.f;
    for (int i = 0; i < ch.n; i++)
    {
        rangeLeft += rangeOf(s, p, ch.b[static_cast<za::SizeT>(i)]);
    }
    for (int i = 0; i < ch.n; i++)
    {
        const int b = ch.b[static_cast<za::SizeT>(i)];
        if ((g.bones & (1u << b)) == 0u)
        {
            continue;
        }
        const float     r    = rangeOf(s, p, b);
        const glm::vec2 part = left * (r / za::max(rangeLeft, 1e-3f));
        rangeLeft -= r;
        const glm::quat q = withinJoint(s, p, b, bendTwist(part.x, part.y));
        const glm::vec3 f = q * glm::vec3{1.f, 0.f, 0.f};
        left -= glm::vec2{za::atan2(-f.z, f.x), za::atan2(f.y, glm::length(glm::vec2{f.x, f.z}))};
        const auto bi = static_cast<za::SizeT>(b);
        target[bi]    = glm::normalize(glm::slerp(target[bi], ragpose::nearTo(q, target[bi]), g.weight));
    }
    report(g, c.now, glm::length(now - end), glm::length(now - at));
}

void solveHead(Goal&                                    g,
               const State&                             s,
               const Parts&                             p,
               const Context&                           c,
               const Chain&                             ch,
               bool                                     start,
               za::Array<glm::quat, ragdoll::maxBones>& target)
{
    const int       head = p.rig->head;
    const glm::quat root = bodyRot(p, ch.root);
    const glm::vec3 mid  = centreOf(p, head);
    const glm::vec3 face = bodyRot(p, head) * glm::vec3{1.f, 0.f, 0.f};
    if (start)
    {
        g.startDir = glm::inverse(root) * face;
    }
    const glm::vec3 to     = g.look - mid;
    const glm::vec3 end    = unitOr(glm::inverse(root) * to, g.startDir);
    const glm::vec3 d      = root * slerpDir(g.startDir, end, g.path);
    const glm::vec3 lookAt = mid + d * za::max(glm::length(to), 1.f);
    const bool      prone  = (bodyRot(p, 0) * glm::vec3{1.f, 0.f, 0.f}).z < -0.5f;
    // (Each bone from its parent as it is now, towards the path's point: its range's share of what is left, the head
    // all of the rest; the joints' ranges clamp them.)
    float rangeLeft = 0.f;
    for (int i = 0; i < ch.n; i++)
    {
        rangeLeft += rangeOf(s, p, ch.b[static_cast<za::SizeT>(i)]);
    }
    for (int i = 0; i < ch.n; i++)
    {
        const int   b    = ch.b[static_cast<za::SizeT>(i)];
        const float r    = rangeOf(s, p, b);
        const float part = b == head ? 1.f : r / za::max(rangeLeft, 1e-3f);
        rangeLeft -= r;
        if ((g.bones & (1u << b)) == 0u)
        {
            continue;
        }
        const ragdoll::Bone& bone = p.rig->bones[b];
        const glm::vec2 lt = bendTwistTo(glm::inverse(bodyRot(p, bone.parent)) * (lookAt - worldPoint(p, b, bone.pivot)),
                                         prone);
        const glm::quat q  = withinJoint(s, p, b, bendTwist(lt.x * part, lt.y * part));
        const auto      bi = static_cast<za::SizeT>(b);
        target[bi]         = glm::normalize(glm::slerp(target[bi], ragpose::nearTo(q, target[bi]), g.weight));
    }
    report(g, c.now, angleOf(face, to), angleOf(face, d));
}

void solveArm(Goal&                                    g,
              State&                                   s,
              const Parts&                             p,
              const Context&                           c,
              const Chain&                             ch,
              bool                                     start,
              za::Array<glm::quat, ragdoll::maxBones>& target)
{
    const auto      arm = static_cast<za::SizeT>(g.arm);
    const int       u = s.chain[arm][0], lo = s.chain[arm][1];
    const int       hand     = g.what == Effector::Gun ? handOf(s, p, g.arm) : -1;
    const bool      lined    = hand >= 0 && (g.bones & (1u << hand)) != 0u && glm::length(g.local) > 0.5f;
    const glm::quat root     = bodyRot(p, ch.root);
    const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
    // (Its end: the hand's, or a Hand goal's point on the forearm (onPoint: a forearm gun's second grip, stancefix).)
    const bool      pointed = g.what == Effector::Hand && g.onPoint;
    const glm::vec3 tip     = pointed ? g.point : p.rig->bones[lo].end;
    const glm::vec3 end0    = worldPoint(p, lo, tip);
    const glm::vec3 line    = lined ? bodyRot(p, hand) * g.local : glm::vec3{0.f};
    // (A Hand goal with a line: one fixed on the forearm (the armed grunt's gun on his forearm, stancefix), in the
    // lower bone's axes, its arm swivelled about its shoulder-to-hand way to turn it towards `look` from `pos`.)
    // (gunfall: a Gun goal's swivel the same way: its gun's line on the forearm with the wrist at its range's middle.)
    const bool      swings    = lined && g.swivel > 0.f;
    const bool      fore      = (g.what == Effector::Hand && glm::length(g.local) > 0.5f) || swings;
    const glm::vec3 foreLocal = swings ? ragpose::jointFrameA(p.rig->bones[hand]) *
                                             (glm::inverse(ragpose::jointFrameB(p.rig->bones[hand])) * g.local)
                                       : g.local;
    const glm::vec3 foreLine  = fore ? bodyRot(p, lo) * foreLocal : glm::vec3{0.f};
    if (start)
    {
        const glm::vec3 rel = glm::inverse(root) * (end0 - shoulder);
        g.startDir          = unitOr(rel, glm::vec3{1.f, 0.f, 0.f});
        g.startLen          = glm::length(rel);
        g.startAim          = lined ? glm::inverse(root) * line : fore ? glm::inverse(root) * foreLine : glm::vec3{0.f};
    }
    // The hand's place: by direction (turned) and distance (eased) from the shoulder: no straight line through the body.
    const ragdoll::Bone& U0   = p.rig->bones[u];
    const ragdoll::Bone& L0   = p.rig->bones[lo];
    const float          most = pointed ? 0.98f * p.k * (glm::length(L0.pivot - U0.pivot) + glm::length(tip - L0.pivot))
                                        : 0.98f * limbLength(s, p, g.arm);
    const glm::vec3      endRel = glm::inverse(root) * (g.pos - shoulder);
    const glm::vec3      dir    = slerpDir(g.startDir, unitOr(endRel, g.startDir), g.path);
    const float          len    = za::min(glm::mix(g.startLen, glm::length(endRel), g.path), most);
    const glm::vec3      goal   = shoulder + root * (dir * len);
    if ((g.bones & ((1u << u) | (1u << lo))) == ((1u << u) | (1u << lo)))
    {
        Reach&      r   = s.reach[arm];
        const Reach was = r;
        r.goal          = goal;
        r.weight        = g.weight;
        r.strength      = g.strength;
        r.end           = tip;
        r.endSet        = pointed;
        reachTargets(s, p, g.arm, target);
        r = was;
        if (fore)
        {
            // (The reach as it will be (its upper bone, then the forearm on it), swivelled about the way from its
            // shoulder to its hand's goal: the hand stays, the forearm's line turns about that way towards the path's
            // direction, by the least turn that brings the two most in line.)
            const auto      ui   = static_cast<za::SizeT>(u);
            const glm::quat qp   = bodyRot(p, p.rig->bones[u].parent);
            const glm::quat quP  = qp * target[ui];
            const glm::vec3 axis = unitOr(goal - shoulder, glm::vec3{1.f, 0.f, 0.f});
            const glm::vec3 to   = unitOr(g.look - g.pos, foreLine);
            const glm::vec3 want = root * slerpDir(unitOr(g.startAim, foreLine), glm::inverse(root) * to, g.path);
            const glm::vec3 lnP  = quP * target[static_cast<za::SizeT>(lo)] * foreLocal;
            const glm::vec3 a    = lnP - axis * glm::dot(lnP, axis);
            const glm::vec3 b    = want - axis * glm::dot(want, axis);
            if (glm::length(a) > 1e-3f && glm::length(b) > 1e-3f)
            {
                const float turn = za::atan2(glm::dot(axis, glm::cross(a, b)), glm::dot(a, b));
                target[ui]       = glm::normalize(
                    glm::inverse(qp) * (glm::angleAxis(turn * g.weight * (swings ? g.swivel : 1.f), axis) * quP));
                if (vr_debug_ragdoll.value >= 2.f)
                {
                    // (the swivel each frame: its turn, the line's angle off its want before it and the least it could
                    // be (the line's cone about the way to the hand), the line now off its want, the two cones)
                    Con_Printf("foreline: turn %.0f off %.0f least %.0f now %.0f cone %.0f want %.0f\n",
                               glm::degrees(turn),
                               glm::degrees(angleOf(lnP, want)),
                               glm::degrees(za::abs(angleOf(lnP, axis) - angleOf(want, axis))),
                               glm::degrees(angleOf(foreLine, want)),
                               glm::degrees(angleOf(lnP, axis)),
                               glm::degrees(angleOf(want, axis)));
                }
            }
        }
    }
    if (!lined)
    {
        report(g, c.now, glm::length(end0 - g.pos), glm::length(end0 - goal));
        return;
    }
    // Its wrist: the gun's line (fixed in the hand) turned onto the path's orientation, from the forearm as it is now.
    const glm::vec3 grip = glm::length(g.grip) > 1e-3f ? g.grip : centreOf(p, hand);
    const glm::vec3 to   = g.look - grip;
    const glm::vec3 aim  = root * slerpDir(unitOr(g.startAim, line), unitOr(glm::inverse(root) * to, line), g.path);
    const glm::quat qh   = bodyRot(p, hand);
    const glm::quat qh2  = ragpose::between(line, aim) * qh;
    const glm::quat rel  = glm::normalize(glm::inverse(bodyRot(p, lo)) * qh2);
    const auto      h    = static_cast<za::SizeT>(hand);
    target[h]            = glm::normalize(glm::slerp(target[h], ragpose::nearTo(rel, target[h]), g.weight));
    report(g, c.now, angleOf(line, to), angleOf(line, aim));
    if (vr_debug_ragdoll.value >= 2.f)
    {
        // (ragfire3: where its gun's error comes from: the wrist's turn asked and what its range keeps of it, the hand
        // off its goal, the line's pitch against the way's)
        const glm::quat cur   = glm::normalize(glm::inverse(bodyRot(p, lo)) * qh);
        const glm::quat kept  = withinJoint(s, p, hand, rel);
        const glm::vec3 lineK = bodyRot(p, lo) * (kept * (glm::inverse(cur) * (glm::inverse(bodyRot(p, lo)) * line)));
        const glm::vec3 toU   = unitOr(to, line);
        const auto      pitch = [](const glm::vec3& v) { return za::atan2(v.z, za::sqrt(v.x * v.x + v.y * v.y)); };
        Con_Printf(
            "ragwrist: line off %.0f (path %.0f), kept line off %.0f; pitch line %.0f way %.0f; hand %.2f m off its "
            "goal, %.0f deg\n",
            glm::degrees(angleOf(line, to)),
            glm::degrees(angleOf(line, aim)),
            glm::degrees(angleOf(lineK, to)),
            glm::degrees(pitch(line)),
            glm::degrees(pitch(toU)),
            glm::length(end0 - goal),
            glm::degrees(angleOf(end0 - shoulder, goal - shoulder)));
    }
}

// (ragfirespring) How much more a joint's spring turns than Box3D counts: the inertia of everything hanging from it
// (its bone and all below, the gun's shape on the hand too) about its pivot, against its spring's mass, the two bodies'
// own inertias about their centres (spherical_joint.c: rotationMass = (IA^-1 + IB^-1)^-1); their traces' ratio, its
// square root: the damping ratio to give Box3D for the one felt (at most `most`).
[[nodiscard]] glm::mat3 worldInertia(const Parts& p, int b)
{
    const b3MassData md = b3Body_GetMassData(p.body[b]);
    const glm::mat3  il{glmv(md.inertia.cx), glmv(md.inertia.cy), glmv(md.inertia.cz)};
    const glm::mat3  r = glm::mat3_cast(bodyRot(p, b));
    return r * il * glm::transpose(r);
}
[[nodiscard]] float feltDamping(const Parts& p, int b, float most)
{
    const int parent = p.rig->bones[b].parent;
    if (parent < 0 || parent >= b || cut(p, b) || cut(p, parent))
    {
        return 1.f;
    }
    const glm::vec3 pivot = worldPoint(p, b, p.rig->bones[b].pivot);
    za::U32         below = 1u << b;
    glm::mat3       felt{0.f};
    for (int d = b; d < p.count; d++)
    {
        const int dp = p.rig->bones[d].parent;
        if (d != b && (dp < 0 || (below & (1u << dp)) == 0u))
        {
            continue;
        }
        below |= 1u << d;
        if (cut(p, d))
        {
            continue;
        }
        const float     m = b3Body_GetMass(p.body[d]);
        const glm::vec3 r = centreOf(p, d) - pivot;
        felt += worldInertia(p, d) + m * (glm::dot(r, r) * glm::mat3{1.f} - glm::outerProduct(r, r));
    }
    const glm::mat3 ia = worldInertia(p, parent), ib = worldInertia(p, b);
    if (glm::determinant(ia) <= 1e-12f || glm::determinant(ib) <= 1e-12f)
    {
        return 1.f;
    }
    const glm::mat3 spring = glm::inverse(glm::inverse(ia) + glm::inverse(ib));
    const float     seen   = spring[0][0] + spring[1][1] + spring[2][2];
    const float     ratio  = seen > 1e-9f ? (felt[0][0] + felt[1][1] + felt[2][2]) / seen : 1.f;
    return za::clamp(za::sqrt(za::max(ratio, 1.f)), 1.f, most);
}

// A goal joint's motor: the path's own joint speed (the target's change, smoothed: feed-forward) plus the way left to
// the (range-clamped) target at 4/duration per s (2..12), never past it in a frame, at most spinMost; its strength and
// drive for driveJoints.
void actuate(Goals&                                   G,
             const Goal&                              g,
             const State&                             s,
             const Parts&                             p,
             const Context&                           c,
             int                                      b,
             za::Array<glm::quat, ragdoll::maxBones>& target,
             za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    const auto      bi  = static_cast<za::SizeT>(b);
    const glm::quat rel = glm::normalize(glm::inverse(bodyRot(p, p.rig->bones[b].parent)) * bodyRot(p, b));
    const glm::quat q   = withinJoint(s, p, b, target[bi]);
    const float     dt  = za::max(c.dt, 1e-4f);
    if ((G.lastValid & (1u << b)) != 0u)
    {
        const glm::vec3 raw = ragpose::rotationVector(q * glm::inverse(G.last[bi])) / dt;
        G.ff[bi]            = glm::mix(G.ff[bi], raw, za::min(1.f, dt / ffSmooth));
    }
    else
    {
        G.ff[bi] = glm::vec3{0.f};
    }
    G.last[bi] = q;
    G.lastValid |= 1u << b;
    const float rate  = za::min(za::clamp(4.f / za::max(g.duration, 0.01f), 2.f, 12.f), 1.f / dt);
    const float motor = za::clamp(g.motor, 0.f, 1.f);
    glm::vec3   v     = (G.ff[bi] + ragpose::rotationVector(q * glm::inverse(rel)) * rate) * motor;
    const float speed = glm::length(v);
    v                 = speed > spinMost ? v * (spinMost / speed) : v;
    spin[bi]          = glm::mix(spin[bi], v, za::clamp(g.weight, 0.f, 1.f));
    G.k[bi]           = za::clamp(g.strength, 0.f, 1.f) * za::min(1.f, g.weight * 2.f);
    G.drive[bi]       = za::max(g.drive, 1.f);
    G.zeta[bi]        = g.damping > 0.f ? g.damping * feltDamping(p, b, feltMost) : 0.f;
    if (vr_debug_ragdoll.value >= 3.f && g.damping > 0.f && static_cast<int>(c.now * 72.0) % 72 == 0)
    {
        Con_Printf("ragfelt: %s bone %d felt x%.2f (ratio for Box3D %.2f)\n",
                   g.what == Effector::Torso  ? "torso"
                   : g.what == Effector::Head ? "head"
                                              : "gun",
                   b,
                   feltDamping(p, b, 100.f),
                   G.zeta[bi]);
    }
}

// The weight below each goal joint carried (delirium's oppose_gravity): a torque pair (its bone +, its parent -: the
// muscles', nothing from outside) against the turn of the weight of everything hanging from it about its pivot, the
// goal's gravity share times its strength and weight, at most the joint's motor cap at that strength.
void carryWeight(const State& s, const Parts& p, const Context& c, const za::Array<float, ragdoll::maxBones>& share)
{
    za::Array<float, ragdoll::maxBones>     m{};
    za::Array<glm::vec3, ragdoll::maxBones> moment{};
    for (int b = 0; b < p.count; b++)
    {
        if (p.rig->bones[b].parent >= b)
        {
            return; // (a rig whose bones aren't parents first: not carried)
        }
        if (cut(p, b))
        {
            continue;
        }
        const auto bi = static_cast<za::SizeT>(b);
        m[bi]         = b3Body_GetMass(p.body[b]);
        moment[bi]    = centreOf(p, b) * m[bi];
    }
    for (int b = p.count - 1; b > 0; b--)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): b < count <= maxBones
        const int parent = p.rig->bones[b].parent;
        if (cut(p, b) || parent < 0)
        {
            continue;
        }
        m[static_cast<za::SizeT>(parent)] += m[static_cast<za::SizeT>(b)];
        moment[static_cast<za::SizeT>(parent)] += moment[static_cast<za::SizeT>(b)];
    }
    const glm::vec3 g{0.f, 0.f, -c.gravity};
    const float     torque = za::max(vr_ragdoll_active_torque.value, 0.f);
    for (int b = 1; b < p.count; b++)
    {
        const auto bi = static_cast<za::SizeT>(b);
        if (share[bi] <= 0.f || (s.goals.owned & (1u << b)) == 0u)
        {
            continue;
        }
        const ragdoll::Bone& bone  = p.rig->bones[b];
        const glm::vec3      pivot = worldPoint(p, b, bone.pivot);
        glm::vec3            t     = -glm::cross(moment[bi] - pivot * m[bi], g) * share[bi];
        const float          most  = s.goals.k[bi] * s.cap[bi] * torque * s.goals.drive[bi];
        const float          len   = glm::length(t);
        t                          = len > most ? t * (most / za::max(len, 1e-6f)) : t;
        if (glm::length(t) < 1e-4f)
        {
            continue;
        }
        b3Body_ApplyTorque(p.body[b], b3glm::b3v(t), true);
        b3Body_ApplyTorque(p.body[bone.parent], b3glm::b3v(-t), true);
        p.torque[bi] += t;
        p.torque[static_cast<za::SizeT>(bone.parent)] -= t;
    }
}

// ---- The aim's measures (aimMeasure; vr_raggoals_stats, vr_raggoals_check): by way (0 the old drives, 1 goals) and
// overlap (vr_raggoals_overlap 0/1) ----
enum Group
{
    GroupTorso,
    GroupArm,
    GroupHead,
    groupCount
};
struct AimStats
{
    int                              frames{0};
    double                           seconds{0.0};
    za::Array<double, groupCount>    jitterSq{};
    za::Array<int, groupCount>       jitterN{};
    za::Array<int, effectorCount>    goalFrames{}, reachedFrames{}, blockedFrames{};
    za::Array<double, effectorCount> reachTime{};
    za::Array<int, effectorCount>    reaches{};
    int                              overlapDrove{0}; // frames an overlapping (losing) goal drove a bone
};
struct AimStatsAll
{
    za::Array<za::Array<AimStats, 2>, 2> of{};
};
AimStatsAll aimStats; // seat-shared: the ragdolls' aim measures (the world's ragdolls, test 238's numbers)

[[nodiscard]] const char* effectorName(int e)
{
    constexpr const char* names[] = {"torso", "gun", "hand", "head"};
    return e >= 0 && e < effectorCount ? names[e] : "?";
}

} // namespace

// ---- The API ----

void setGoal(State& s, const Goal& in, double now, float hold)
{
    Goals& G    = s.goals;
    int    slot = -1, free = -1;
    for (int i = 0; i < goalMost; i++)
    {
        const Goal& g = G.g[static_cast<za::SizeT>(i)];
        if (g.on && g.what == in.what && g.key == in.key)
        {
            slot = i;
            break;
        }
        free = !g.on && free < 0 ? i : free;
    }
    const double until = now + static_cast<double>(za::max(hold, 0.f));
    if (slot < 0)
    {
        if (free < 0)
        {
            return;
        }
        Goal& g  = G.g[static_cast<za::SizeT>(free)];
        g        = in;
        g.on     = true;
        g.from   = -1.0;
        g.bones  = 0u;
        g.weight = 0.f;
        g.until  = until;
        return;
    }
    Goal&      g   = G.g[static_cast<za::SizeT>(slot)];
    const Goal was = g;
    g              = in;
    // (Its path and report stay; a once goal keeps the target it started with; a goal on another arm starts again.)
    g.on        = true;
    g.from      = in.arm == was.arm ? was.from : -1.0;
    g.startDir  = was.startDir;
    g.startAim  = was.startAim;
    g.startLen  = was.startLen;
    g.startBT   = was.startBT;
    g.weight    = was.weight;
    g.path      = was.path;
    g.bones     = in.arm == was.arm ? was.bones : 0u;
    g.err       = was.err;
    g.pathErr   = was.pathErr;
    g.best      = was.best;
    g.bestAt    = was.bestAt;
    g.reachedAt = was.reachedAt;
    g.reached   = was.reached;
    g.blocked   = was.blocked;
    if (!was.continuous && was.from >= 0.0)
    {
        g.pos  = was.pos;
        g.look = was.look;
    }
    g.until = until;
}

const Goal* goalOf(const State& s, Effector what, za::U8 key)
{
    for (const Goal& g : s.goals.g)
    {
        if (g.on && g.what == what && g.key == key)
        {
            return &g;
        }
    }
    return nullptr;
}

namespace detail
{

// (ragfirespring) The gun goal's target followed: the way from its shoulder to the aim's target eased by a critically
// damped spring of vr_raggoals_gun_follow Hz (0: none, the target as it is), at the target's distance. Its first frame
// takes the way as it is (the goal's own path brings the arm round from where it lies).
glm::vec3 followTarget(Aim& a, const glm::vec3& shoulder, float dt)
{
    const glm::vec3 to   = a.target - shoulder;
    const float     dist = glm::length(to);
    const float     hz   = za::clamp(vr_raggoals_gun_follow.value, 0.f, 20.f);
    if (dist < 1e-4f)
    {
        return a.target;
    }
    const glm::vec3 want = to / dist;
    if (!a.followOn || hz <= 0.f)
    {
        a.follow    = want;
        a.followVel = glm::vec3{0.f};
        a.followOn  = true;
        return a.target;
    }
    // (the spring's exact step for its time: steady at any frame time; its speed kept across the way)
    const float     w  = 2.f * glm::pi<float>() * hz;
    const float     h  = za::clamp(dt, 0.f, 0.1f);
    const glm::vec3 x0 = a.follow - want;
    const glm::vec3 j  = a.followVel + x0 * w;
    const float     e  = za::exp(-w * h);
    const glm::vec3 x1 = (x0 + j * h) * e;
    a.followVel        = (a.followVel - j * (w * h)) * e;
    a.follow           = unitOr(want + x1, want);
    a.followVel -= a.follow * glm::dot(a.followVel, a.follow);
    return shoulder + a.follow * dist;
}

// (gunfall) How much room (metres, `enough` at most) the gun has on its line from a hand at `hand` to `target` past its
// own hips, belly and legs.
constexpr float clearRoom = 0.03f; // m: the room wanted past half the gun's thickness
constexpr float clearLong = 1.6f;  // m: the line looked at: the gun and the shot past the feet
[[nodiscard]] float gunRoom(const Parts& p, const Context& c, const glm::vec3& hand, const glm::vec3& target, float enough)
{
    const glm::vec3 to  = hand + unitOr(target - hand, glm::vec3{0.f}) * clearLong;
    float           gap = enough;
    for (int b = 0; b < p.count && gap > 0.f; b++)
    {
        if (ragdoll::belowChest(p.rig->bones[b]) && !cut(p, b))
        {
            gap = za::min(gap, c.lineGap(p.body[b], hand, to));
        }
    }
    return gap;
}

// (gunfall) The gun arm's way `way` (from `shoulder`, its hand `extend` metres along) turned aside, the least that
// takes the gun's line to its target past its own hips and legs. Knocked straight backwards, its hips and thighs come
// up between its chest and you: the straight way put its hand in its own belly, the gun through its hips or jammed
// against them. `within`: a way kept within what the shoulder takes. The way itself while it is clear.
constexpr double clearEvery = 0.1;  // s: looked for again this often
constexpr float  clearIn    = 0.2f; // s: the arm turned aside over this
constexpr float  clearOut   = 0.5f; // s: and back
constexpr float  clearStep = 0.17f; // rad (10 degrees): the ways looked at: rings this far apart round the straight one
constexpr int    clearRings = 9, clearAround = 12;
constexpr float  clearWrist = 1.5f; // rad/rad: a way's cost for what it leaves its wrist past half its range
constexpr float  clearStay  = 0.3f; // rad: ... less for the way it has
template <typename Within>
[[nodiscard]] glm::vec3 clearWay(
    State&           s,
    const Parts&     p,
    const Context&   c,
    const glm::vec3& shoulder,
    const glm::vec3& target,
    const glm::vec3& way,
    float            extend,
    const Within&    within)
{
    if (!c.lineGap)
    {
        return way;
    }
    Aim& a = s.aim;
    if (c.now >= a.asideAt || c.now < a.asideAt - clearEvery)
    {
        a.asideAt                = c.now + clearEvery;
        const float     enough   = a.thick + clearRoom;
        const glm::vec3 was      = a.asideWant;
        a.asideWant              = glm::vec3{0.f};
        const float     direct   = gunRoom(p, c, shoulder + way * extend, target, enough);
        float           most     = direct;
        const glm::vec3 straight = unitOr(target - shoulder, way);
        const glm::vec3 side     = unitOr(za::abs(straight.z) < 0.9f ? glm::cross(straight, glm::vec3{0.f, 0.f, 1.f})
                                                                     : glm::cross(straight, glm::vec3{1.f, 0.f, 0.f}),
                                          glm::vec3{0.f, 1.f, 0.f});
        const glm::vec3 side2    = glm::cross(straight, side);
        // (Of the clear ways the least turn, and the least left to the wrist past half its range; none clear: the most room.)
        float best = 1e30f;
        for (int i = 0; i < clearRings * clearAround && direct < enough; i++)
        {
            const float turn = clearStep * static_cast<float>(i / clearAround + 1);
            const float round = glm::two_pi<float>() * static_cast<float>(i % clearAround) / static_cast<float>(clearAround);
            const glm::vec3 w    = within(glm::normalize(
                straight * za::cos(turn) + (side * za::cos(round) + side2 * za::sin(round)) * za::sin(turn)));
            const glm::vec3 hand = shoulder + w * extend;
            const float cost = turn + clearWrist * aimWristOver(s, p, a.arm, shoulder, w, unitOr(target - hand, way)) -
                               clearStay * glm::dot(w, was);
            if (cost >= best || hand.z < floorAt(c, hand, 0.5f, hand.z - 1.f) + enough)
            {
                continue;
            }
            const float room = gunRoom(p, c, hand, target, enough);
            if (room >= enough || (best > 1e29f && room > most))
            {
                best        = room >= enough ? cost : best;
                most        = room;
                a.asideWant = w;
            }
        }
    }
    const bool  want = glm::length(a.asideWant) > 0.5f;
    const float dt   = za::clamp(c.dt, 0.f, 0.1f);
    if (want)
    {
        a.aside = a.asideShare > 0.f
                      ? unitOr(glm::mix(a.aside, a.asideWant, za::min(1.f, dt / clearIn * 2.f)), a.asideWant)
                      : a.asideWant;
    }
    a.asideShare = za::clamp(a.asideShare + dt * (want ? 1.f / clearIn : -1.f / clearOut), 0.f, 1.f);
    return a.asideShare > 0.f ? unitOr(glm::mix(way, a.aside, smooth01(a.asideShare)), way) : way;
}

// The aim (QC's ragdollaim: its gun, its target's eyes) as his three goals, refreshed each frame it aims:
// "the gun to face the player and be held a bit above shoulder length ... in roughly 0.75s", "the torso to get at
// around 45 deg in about 1s" and "the head to continuously face the player ... turning towards the player in around
// 0.1s". The torso and head only lying (as ragfire3's aimBody: the torso fades out on its front, the head alone there).
void aimGoals(State& s, const Parts& p, const Context& c)
{
    const Aim& a = s.aim;
    if (!a.on || a.arm < 0 || a.arm > 1 || !p.rig)
    {
        return;
    }
    const float     drive   = za::clamp(vr_raggoals_drive.value, 1.f, 4.f);
    const float     gravity = za::clamp(vr_raggoals_gravity.value, 0.f, 1.f);
    const glm::vec3 look    = glm::length(a.look) > 1e-3f ? a.look : a.target;
    const glm::vec3 up{0.f, 0.f, 1.f};
    // The gun (under a guard's arms: that leads them).
    if (!s.guard.on)
    {
        const int       u        = s.chain[static_cast<za::SizeT>(a.arm)][0];
        const glm::vec3 shoulder = worldPoint(p, u, p.rig->bones[u].pivot);
        const glm::vec3 target   = followTarget(s.aim, shoulder, c.dt);
        // (The arm turned by the gun's angle in its hand: its line meets the target, the wrist turns only the rest.)
        glm::vec3   way   = aimArmWay(s, p, a.arm, shoulder, unitOr(target - shoulder, up));
        const float reach = 0.95f * limbLength(s, p, a.arm);
        // (Tuck a close shot in so that the arm does not carry the muzzle past the holder.)
        const float extend = c.held ? za::clamp(glm::length(target - shoulder) - 0.45f, reach * 0.45f, reach) : reach;
        // (ragfire2 night: kept within its shoulder's cone, less a margin: asked past it (you square to its side, its
        // gun side, flat on its back: the cone's 90 degrees from its body's line) the arm fought the limit, short and
        // shaking, its gun 30-60 deg off; at the cone's edge its wrist and the shot's turn take the rest.)
        const b3JointId j      = s.joint[static_cast<za::SizeT>(u)];
        const auto      within = [&](const glm::vec3& w)
        {
            if (p.rig->bones[u].joint != ragdoll::Joint::Ball || B3_IS_NULL(j) || !b3Joint_IsValid(j) ||
                !b3SphericalJoint_IsConeLimitEnabled(j))
            {
                return w;
            }
            const glm::quat frame = fromB3(b3Body_GetRotation(b3Joint_GetBodyA(j))) * fromB3(b3Joint_GetLocalFrameA(j).q);
            const glm::vec3 axis = frame * glm::vec3{0.f, 0.f, 1.f}; // (Box3D's swing is about its frames' z)
            const float     most = b3SphericalJoint_GetConeLimit(j) -
                                   glm::radians(za::clamp(vr_raggoals_gun_cone.value, 0.f, 45.f));
            const float     off  = za::acos(za::clamp(glm::dot(w, axis), -1.f, 1.f));
            const glm::vec3 side = w - axis * glm::dot(w, axis);
            return most > 0.1f && off > most && glm::length(side) > 1e-4f
                       ? axis * za::cos(most) + glm::normalize(side) * za::sin(most)
                       : w;
        };
        way = within(way);
        if ((static_cast<int>(Cvar_VariableValue("temp1")) & 32) && s.mode != Mode::Stagger) // DEV
        {
            way = clearWay(s, p, c, shoulder, target, way, extend, within);
        }
        Goal g;
        g.what     = a.hand >= 0 && glm::length(a.local) > 0.5f ? Effector::Gun : Effector::Hand;
        g.arm      = a.arm;
        g.priority = 1;
        g.pos      = shoulder + way * extend + up * za::clamp(vr_raggoals_gun_lift.value, 0.f, 1.f);
        if ((static_cast<int>(Cvar_VariableValue("temp1")) & 64) &&
            static_cast<int>(c.now * 4.0) != static_cast<int>((c.now - c.dt) * 4.0)) // DEV
        {
            const glm::quat inv = glm::inverse(bodyRot(p, 0));
            const glm::vec3 mid = centreOf(p, 0);
            const auto      l   = [&](const glm::vec3& v) { return inv * (v - mid) * p.m2u; };
            const glm::vec3 b = inv * a.barrel, t = inv * glm::normalize(a.target - a.grip), gr = l(a.grip),
                            sh = l(shoulder), go = l(g.pos), ha = l(limbEnd(s, p, a.arm)), z = inv * up;
            Con_Printf(
                "gundev: t %.2f arm %d aside %.2f room %.2f off %.0f | grip %.0f %.0f %.0f barrel %.2f %.2f %.2f to %.2f %.2f "
                "%.2f | shoulder %.0f %.0f %.0f hand %.0f %.0f %.0f goal %.0f %.0f %.0f | up %.2f %.2f %.2f\n",
                c.now,
                a.arm,
                a.asideShare,
                gunRoom(p, c, g.pos, target, 1.f) * p.m2u,
                glm::degrees(za::acos(za::clamp(glm::dot(b, t), -1.f, 1.f))),
                gr.x,
                gr.y,
                gr.z,
                b.x,
                b.y,
                b.z,
                t.x,
                t.y,
                t.z,
                sh.x,
                sh.y,
                sh.z,
                ha.x,
                ha.y,
                ha.z,
                go.x,
                go.y,
                go.z,
                z.x,
                z.y,
                z.z);
        }
        g.look      = target;
        g.swivel    = g.what == Effector::Gun ? smooth01(a.asideShare) : 0.f;
        g.grip      = a.grip;
        g.local     = g.what == Effector::Gun ? a.local : glm::vec3{0.f};
        g.duration  = za::clamp(vr_raggoals_gun_time.value, 0.05f, 5.f);
        g.strength  = za::clamp(a.strength, 0.f, 1.f);
        g.drive     = drive;
        g.gravity   = za::clamp(vr_raggoals_gun_gravity.value, 0.f, 1.f);
        g.tolerance = g.what == Effector::Gun ? glm::radians(10.f) : 0.1f;
        g.motor     = za::clamp(vr_raggoals_gun_motor.value, 0.f, 1.f);
        g.damping   = za::clamp(vr_raggoals_gun_damping.value, 0.f, 4.f);
        setGoal(s, g, c.now, static_cast<float>(a.until - c.now));
    }
    // The torso and head, lying (limp on the floor or its fall's: not a stagger's, a get-up's, a struggle in your hands).
    const int head = p.rig->head;
    if (s.struggle.on || (s.mode != Mode::Limp && s.mode != Mode::Falling) || head <= 0 || head >= p.count || cut(p, head))
    {
        return;
    }
    const glm::quat pelvis = bodyRot(p, 0);
    const float     upZ    = za::abs((pelvis * up).z);
    const float     flat   = 1.f - smooth01((upZ - 0.55f) / (0.85f - 0.55f));
    if (flat < 0.01f)
    {
        return;
    }
    const float     frontZ   = (pelvis * glm::vec3{1.f, 0.f, 0.f}).z;
    const float     notProne = 1.f - smooth01((-frontZ - 0.35f) / (0.7f - 0.35f));
    const int       chest    = chestOf(p);
    const glm::vec3 chestMid = centreOf(p, chest);
    Goal            t;
    t.what      = Effector::Torso;
    t.priority  = 0;
    t.look      = look;
    t.angle     = glm::radians(za::clamp(vr_raggoals_torso_angle.value, 0.f, 90.f));
    t.duration  = za::clamp(vr_raggoals_torso_time.value, 0.05f, 5.f);
    t.strength  = za::clamp(vr_agrunt_ragfire_torso.value, 0.f, 1.f) * flat * notProne;
    t.drive     = drive;
    t.gravity   = gravity;
    t.damping   = za::clamp(vr_raggoals_gun_damping.value, 0.f, 4.f); // (the chest carries the arms and head: felt too)
    t.motor     = za::clamp(vr_raggoals_torso_motor.value, 0.f, 1.f);
    t.tolerance = glm::radians(8.f);
    if (t.strength > 0.005f)
    {
        setGoal(s, t, c.now, 0.f);
    }
    Goal h;
    h.what     = Effector::Head;
    h.priority = 2;
    h.look     = look;
    h.duration = za::clamp(vr_raggoals_head_time.value, 0.02f, 3.f);
    h.strength = za::clamp(vr_agrunt_ragfire_head.value, 0.f, 1.f) * flat;
    h.drive    = drive;
    h.gravity  = gravity;
    h.damping = za::clamp(vr_raggoals_gun_damping.value, 0.f, 4.f); // (the whole aim: the arm, torso and head, ragfirespring)
    h.tolerance = glm::radians(10.f);
    if (h.strength > 0.005f)
    {
        setGoal(s, h, c.now, 0.f);
    }
    // (Test 239: goals that must lose: a lower-priority head goal looking off to its side, an equal-priority torso
    // goal, set after the first, turned away.)
    if (vr_raggoals_overlap.value > 0.f)
    {
        const glm::vec3 headMid = centreOf(p, head);
        const glm::vec3 side    = unitOr(glm::cross(look - headMid, up), glm::vec3{1.f, 0.f, 0.f});
        Goal            h2      = h;
        h2.key                  = 1;
        h2.priority             = 3;
        h2.look                 = headMid + side * 2.f;
        setGoal(s, h2, c.now, 0.f);
        Goal t2  = t;
        t2.key   = 1;
        t2.look  = chestMid - (look - chestMid);
        t2.angle = glm::radians(20.f);
        if (t2.strength > 0.005f)
        {
            setGoal(s, t2, c.now, 0.f);
        }
    }
}

void goalsSolve(State&                                   s,
                const Parts&                             p,
                const Context&                           c,
                za::Array<glm::quat, ragdoll::maxBones>& target,
                za::Array<glm::vec3, ragdoll::maxBones>& spin)
{
    Goals&        G        = s.goals;
    const za::U32 wasOwned = G.owned;
    G.owned                = 0u;
    za::Array<za::U32, goalMost> want{}, got{};
    za::Array<int, goalMost>     priority{};
    za::Array<Chain, goalMost>   chains{};
    bool                         any = false;
    for (int i = 0; i < goalMost; i++)
    {
        const auto ii = static_cast<za::SizeT>(i);
        Goal&      g  = G.g[ii];
        priority[ii]  = -1;
        if (!g.on)
        {
            continue;
        }
        if (c.now > g.until + static_cast<double>(goalFadeOut) || !s.on || s.mode == Mode::Dying || s.mode == Mode::Swimming)
        {
            g = Goal{};
            continue;
        }
        chains[ii]   = chainOf(s, p, g);
        want[ii]     = chains[ii].mask;
        priority[ii] = g.priority;
        any          = true;
    }
    G.lastValid &= wasOwned; // (a joint no goal drove last frame: no feed-forward from its old target)
    if (!any)
    {
        G.lastValid = 0u;
        return;
    }
    assignBones(want, priority, got);
    za::Array<float, ragdoll::maxBones> carry{};
    bool                                carries = false;
    // In priority order (assignBones' order: torso before the gun before the head), each from the body as it is now.
    for (int pr = 0; pr < 256; pr++)
    {
        bool more = false;
        for (int i = 0; i < goalMost; i++)
        {
            const auto ii = static_cast<za::SizeT>(i);
            Goal&      g  = G.g[ii];
            if (priority[ii] < 0)
            {
                continue;
            }
            more = more || priority[ii] > pr;
            if (priority[ii] != pr)
            {
                continue;
            }
            const bool start = g.from < 0.0 || (g.bones == 0u && got[ii] != 0u);
            g.bones          = got[ii];
            if (g.bones == 0u)
            {
                g.weight = 0.f;
                continue;
            }
            if (start)
            {
                g.from      = c.now;
                g.best      = 1e30f;
                g.bestAt    = c.now;
                g.reachedAt = -1.0;
            }
            const float age = static_cast<float>(c.now - g.from);
            g.weight = smooth01(age / goalFadeIn) * (1.f - smooth01(static_cast<float>(c.now - g.until) / goalFadeOut));
            g.path   = minJerk(age / za::max(g.duration, 0.01f));
            const Chain& ch = chains[ii];
            if (g.what == Effector::Torso)
            {
                solveTorso(g, s, p, c, ch, start, target);
            }
            else if (g.what == Effector::Head)
            {
                solveHead(g, s, p, c, ch, start, target);
            }
            else
            {
                solveArm(g, s, p, c, ch, start, target);
            }
            for (int k = 0; k < ch.n; k++)
            {
                const int b = ch.b[static_cast<za::SizeT>(k)];
                if ((g.bones & (1u << b)) == 0u)
                {
                    continue;
                }
                actuate(G, g, s, p, c, b, target, spin);
                carry[static_cast<za::SizeT>(b)] = za::clamp(g.gravity, 0.f, 1.f) * G.k[static_cast<za::SizeT>(b)];
                carries                          = carries || carry[static_cast<za::SizeT>(b)] > 0.f;
            }
            G.owned |= g.bones;
        }
        if (!more)
        {
            break;
        }
    }
    if (carries && p.torque)
    {
        carryWeight(s, p, c, carry);
    }
    if (vr_debug_ragdoll.value >= 2.f)
    {
        for (const Goal& g : G.g)
        {
            if (g.on)
            {
                Con_Printf(
                    "raggoal: %s%s prio %d weight %.2f path %.2f strength %.2f bones %x: err %.2f (path %.2f, best "
                    "%.2f)%s%s\n",
                    effectorName(static_cast<int>(g.what)),
                    g.key ? "'" : "",
                    g.priority,
                    g.weight,
                    g.path,
                    g.strength,
                    g.bones,
                    g.err,
                    g.pathErr,
                    g.best,
                    g.reached ? " reached" : "",
                    g.blocked ? " BLOCKED" : "");
            }
        }
    }
}

// The aim's measures each drive while it aims (both ways: the comparison): its joints' jitter (the change of each
// joint's turning speed a frame, RMS, by group), the goals' reports, the solve's cost.
void aimMeasure(State& s, const Parts& p, const Context& c, double solveSeconds)
{
    Aim&   a = s.aim;
    Goals& G = s.goals;
    if (!a.on || a.arm < 0 || a.weight < 0.99f || c.dt <= 0.f)
    {
        G.lastValid &= G.owned;
        return;
    }
    AimStats& st = aimStats.of[a.viaGoals ? 1u : 0u][vr_raggoals_overlap.value > 0.f ? 1u : 0u];
    st.frames++;
    st.seconds += solveSeconds;
    // Its groups' bones: the torso (pelvis to chest), the arm (its upper arm, forearm, hand), the head (above the chest).
    const int chest = chestOf(p);
    for (int b = 1; b < p.count; b++)
    {
        const auto bi    = static_cast<za::SizeT>(b);
        int        group = -1;
        if (b == s.chain[static_cast<za::SizeT>(a.arm)][0] || b == s.chain[static_cast<za::SizeT>(a.arm)][1] || b == a.hand)
        {
            group = GroupArm;
        }
        else if (onBone(*p.rig, chest, b) && b != 0)
        {
            group = GroupTorso;
        }
        else if (p.rig->head > 0 && onBone(*p.rig, p.rig->head, b) && !onBone(*p.rig, chest, b))
        {
            group = GroupHead;
        }
        if (group < 0 || cut(p, b))
        {
            continue;
        }
        const int       parent = p.rig->bones[b].parent;
        const glm::vec3 w      = b3glm::glmv(b3Body_GetAngularVelocity(p.body[b])) -
                                 b3glm::glmv(b3Body_GetAngularVelocity(p.body[parent]));
        if ((s.goals.measured & (1u << b)) != 0u)
        {
            const float j = glm::length(w - G.lastSpin[bi]) / c.dt;
            st.jitterSq[static_cast<za::SizeT>(group)] += static_cast<double>(j) * static_cast<double>(j);
            st.jitterN[static_cast<za::SizeT>(group)]++;
        }
        G.lastSpin[bi] = w;
        G.measured |= 1u << b;
    }
    for (const Goal& g : G.g)
    {
        if (!g.on)
        {
            continue;
        }
        const auto e = static_cast<za::SizeT>(g.what);
        if (g.key != 0)
        {
            st.overlapDrove += g.bones != 0u ? 1 : 0;
            continue;
        }
        if (g.bones == 0u)
        {
            continue;
        }
        st.goalFrames[e]++;
        st.reachedFrames[e] += g.reached ? 1 : 0;
        st.blockedFrames[e] += g.blocked ? 1 : 0;
        if (g.reachedAt >= 0.0 && g.reachedAt >= c.now - static_cast<double>(c.dt) * 0.5)
        {
            st.reachTime[e] += g.reachedAt - g.from;
            st.reaches[e]++;
        }
    }
}

} // namespace detail

// vr_raggoals_stats [reset]: the aim's measures since the last reset, each way (old drives, goals) and overlap.
void goalsStats_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        aimStats = AimStatsAll{};
        Con_Printf("raggoals stats: reset\n");
        return;
    }
    for (int way = 0; way < 2; way++)
    {
        for (int ov = 0; ov < 2; ov++)
        {
            const AimStats& st = aimStats.of[static_cast<za::SizeT>(way)][static_cast<za::SizeT>(ov)];
            if (st.frames == 0)
            {
                continue;
            }
            const auto rms = [&](int gi)
            {
                const auto g = static_cast<za::SizeT>(gi);
                return st.jitterN[g] > 0 ? glm::degrees(static_cast<float>(za::sqrt(st.jitterSq[g] / st.jitterN[g]))) : -1.f;
            };
            Con_Printf(
                "raggoals stats: %s%s: %d frames, solve %.1f us a frame; jitter (deg/s^2 RMS) torso %.0f, arm %.0f, "
                "head %.0f; overlap drove %d\n",
                way ? "goals" : "old",
                ov ? " (overlap)" : "",
                st.frames,
                1e6 * st.seconds / st.frames,
                rms(GroupTorso),
                rms(GroupArm),
                rms(GroupHead),
                st.overlapDrove);
            for (int e = 0; e < effectorCount && way == 1; e++)
            {
                const auto ei = static_cast<za::SizeT>(e);
                if (st.goalFrames[ei] == 0)
                {
                    continue;
                }
                Con_Printf("raggoals stats: %s%s: %s goal %d frames, reached %.0f%%, blocked %.0f%%, reached in %.2f s (%d)\n",
                           way ? "goals" : "old",
                           ov ? " (overlap)" : "",
                           effectorName(e),
                           st.goalFrames[ei],
                           100.f * st.reachedFrames[ei] / st.goalFrames[ei],
                           100.f * st.blockedFrames[ei] / st.goalFrames[ei],
                           st.reaches[ei] > 0 ? st.reachTime[ei] / st.reaches[ei] : -1.0,
                           st.reaches[ei]);
            }
        }
    }
    Con_Printf("raggoals stats: end\n");
}

// vr_raggoals_check: test 239's checks: the goal system's pieces (min-jerk, the way's turn, the bones' assignment) and,
// from the measures (goals, without then with the overlapping goals), that the losing goals never drove and the
// winners neither shook more nor reached less.
void goalsCheck_f()
{
    testkit::Tally tally;
    const auto     check = [&](bool ok, const char* what)
    {
        Con_Printf("raggoals check: %s: %s\n", what, ok ? "PASS" : "FAIL");
        tally.check(ok);
    };
    check(minJerk(0.f) == 0.f && za::abs(minJerk(1.f) - 1.f) < 1e-6f && za::abs(minJerk(0.5f) - 0.5f) < 1e-6f,
          "min-jerk 0, 1/2 and 1 at its start, middle and end");
    bool rising = true;
    for (int i = 1; i <= 100; i++)
    {
        rising = rising && minJerk(i / 100.f) >= minJerk((i - 1) / 100.f);
    }
    const float v0 = minJerk(0.001f) / 0.001f, v1 = (1.f - minJerk(0.999f)) / 0.001f;
    check(rising && v0 < 0.01f && v1 < 0.01f, "min-jerk rises throughout, no speed at its ends");
    const glm::vec3 x{1.f, 0.f, 0.f}, y{0.f, 1.f, 0.f};
    const glm::vec3 half = slerpDir(x, y, 0.5f);
    check(za::abs(glm::degrees(angleOf(half, x)) - 45.f) < 0.1f && glm::length(slerpDir(x, y, 1.f) - y) < 1e-4f &&
              glm::length(slerpDir(x, -x, 0.5f)) > 0.99f,
          "a way's turn: halfway is 45 degrees of 90, all the way is there, opposite ways turn too");
    za::Array<za::U32, goalMost> want{}, got{};
    za::Array<int, goalMost>     prio{};
    for (int i = 0; i < goalMost; i++)
    {
        prio[static_cast<za::SizeT>(i)] = -1;
    }
    want[0] = 0x0Cu;
    prio[0] = 2; // (a head goal)
    want[1] = 0x0Cu;
    prio[1] = 3; // (a lower one on the same bones: gets none)
    want[2] = 0x03u;
    prio[2] = 0; // (a torso goal)
    want[3] = 0x03u;
    prio[3] = 0; // (an equal one, a later slot: gets none)
    want[4] = 0x30u;
    prio[4] = 1; // (an arm)
    assignBones(want, prio, got);
    check(got[0] == 0x0Cu && got[1] == 0u && got[2] == 0x03u && got[3] == 0u && got[4] == 0x30u,
          "bones by priority: the higher takes them, a tie goes to the earlier, the loser gets none");
    const AimStats& base = aimStats.of[1][0];
    const AimStats& over = aimStats.of[1][1];
    if (base.frames > 0 && over.frames > 0)
    {
        check(over.overlapDrove == 0 && base.overlapDrove == 0, "the overlapping goals never drove a bone");
        const auto rms = [](const AimStats& st, int gi)
        {
            const auto g = static_cast<za::SizeT>(gi);
            return st.jitterN[g] > 0 ? static_cast<float>(za::sqrt(st.jitterSq[g] / st.jitterN[g])) : 0.f;
        };
        const float h0 = rms(base, GroupHead), h1 = rms(over, GroupHead);
        const float t0 = rms(base, GroupTorso), t1 = rms(over, GroupTorso);
        Con_Printf("raggoals check: jitter head %.0f -> %.0f, torso %.0f -> %.0f deg/s^2 (without -> with the overlap)\n",
                   glm::degrees(h0),
                   glm::degrees(h1),
                   glm::degrees(t0),
                   glm::degrees(t1));
        check(h1 <= h0 * 1.5f + glm::radians(200.f) && t1 <= t0 * 1.5f + glm::radians(200.f),
              "overlapping goals shake the head and torso no more (within 1.5x)");
        const auto reached = [](const AimStats& st)
        {
            const auto e = static_cast<za::SizeT>(Effector::Head);
            return st.goalFrames[e] > 0 ? static_cast<float>(st.reachedFrames[e]) / st.goalFrames[e] : 0.f;
        };
        Con_Printf("raggoals check: head goal reached %.0f%% -> %.0f%% of its frames\n",
                   100.f * reached(base),
                   100.f * reached(over));
        check(reached(over) >= reached(base) - 0.15f, "the head goal reaches as often with the overlap (within 15 points)");
    }
    else
    {
        check(false, "measures of the goals without and with the overlap (run test 239)");
    }
    tally.verdict("raggoals check");
}

} // namespace qvr::ragactive
