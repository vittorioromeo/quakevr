#include "vr_playerhit_geometry.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_selfcollide.hpp"
#include "vr_geom_closest.hpp"
#include "vr_avatar_skeleton.hpp"
#include "cvars/vr_cvars_misc_h.hpp"
#include "vr_hand.hpp"
#include "vr_region_shared.h"
#include <glm/geometric.hpp>
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
namespace qvr::playerhit
{

namespace
{

// The drawn body's proportions (vrbody.mdl at its model eye height, 1.646 m; measured on a passive bot's posed
// skeleton, vr_mp_avatars' mp_body, m2w 31.5: keep in step with the body), metres from his drawn eyes along his facing
// (f), his left (l) and up.
constexpr float headBack = 0.075f, headUp = 0.03f, headRadius = 0.13f; // the skull's middle; the helmet round it
constexpr float neckBack = 0.11f, neckDown = 0.225f;                   // the shoulders' line (mp_body's shoulders)
constexpr float shoulderSide = 0.19f;
constexpr float pelvisBack = 0.15f, pelvisDown = 0.70f; // mp_body's pelvis
constexpr float torsoRadius = 0.14f;
// (the forearm on to the hand's controller, a held weapon's grip: 0.27 to the wrist and 0.19 past it, measured on the bot)
constexpr float upperArm = 0.29f, foreArm = 0.45f;
constexpr float hipSide = 0.09f, footBack = 0.15f, ankleUp = 0.09f; // mp_body's ankles: behind the pelvis, over the sole
constexpr float legLength    = 0.88f;                               // hip to ankle
constexpr float lowestPelvis = 0.3f;                                // over the floor: a crouch's lowest
// (playerhitpose) On the drawn skeleton: the forearm on past the wrist to the fist's middle, and the feet (ankle to toe).
constexpr float handReach = 0.06f, footRadius = 0.045f;

// A two-bone limb from `root` to `tip` (lengths `a`, `b`): its joint, bent towards `pole` (a direction) when the limb
// is shorter than its bones; straight (on the line) when it reaches.
glm::vec3 joint(const glm::vec3& root, const glm::vec3& tip, float a, float b, const glm::vec3& pole)
{
    const glm::vec3 d   = tip - root;
    const float     len = glm::length(d);
    if (len < 1e-3f)
    {
        return root + pole * a;
    }
    const glm::vec3 dir = d / len;
    if (len >= a + b)
    {
        return root + dir * (len * a / (a + b));
    }
    const float along = za::clamp((a * a - b * b + len * len) / (2.f * len), -a, a);
    const float out   = za::sqrt(za::max(0.f, a * a - along * along));
    glm::vec3   side  = pole - dir * glm::dot(pole, dir);
    side              = glm::length(side) > 1e-3f ? glm::normalize(side) : glm::vec3{0.f, 0.f, -1.f};
    return root + dir * along + side * out;
}

// The first t (distance along the unit `rd` from `ro`) at which the ray meets the capsule pa..pb of radius ra; < 0
// none. A start inside: 0. (Inigo Quilez's capsule intersection, the inside case and a ray along the axis added.)
float capsuleHit(const glm::vec3& ro, const glm::vec3& rd, const glm::vec3& pa, const glm::vec3& pb, float ra)
{
    const glm::vec3 ba = pb - pa, oa = ro - pa;
    const float     baba = glm::dot(ba, ba);
    {
        const float s = baba > 1e-6f ? za::clamp(glm::dot(oa, ba) / baba, 0.f, 1.f) : 0.f;
        if (glm::length(oa - ba * s) <= ra)
        {
            return 0.f;
        }
    }
    const float bard = glm::dot(ba, rd), baoa = glm::dot(ba, oa), rdoa = glm::dot(rd, oa), oaoa = glm::dot(oa, oa);
    const float a = baba - bard * bard;
    if (a > 1e-6f)
    {
        const float b = baba * rdoa - baoa * bard, c = baba * oaoa - baoa * baoa - ra * ra * baba;
        const float h = b * b - a * c;
        if (h < 0.f)
        {
            return -1.f;
        }
        const float t = (-b - za::sqrt(h)) / a;
        const float y = baoa + t * bard;
        if (y > 0.f && y < baba)
        {
            return t;
        }
    }
    // The caps: the nearer end's sphere first, then the other's.
    float           best   = -1.f;
    const glm::vec3 caps[] = {pa, pb};
    for (const glm::vec3& centre : caps)
    {
        const glm::vec3 oc = ro - centre;
        const float     b = glm::dot(rd, oc), c = glm::dot(oc, oc) - ra * ra;
        const float     h = b * b - c;
        if (h > 0.f)
        {
            const float t = -b - za::sqrt(h);
            best          = t >= 0.f && (best < 0.f || t < best) ? t : best;
        }
    }
    return best;
}

} // namespace

float armReach(const Pose& pose)
{
    return (upperArm + foreArm) * pose.m2w;
}

void build(const Pose& p, const glm::vec3& origin, Shape& out)
{
    const float     k   = p.m2w;
    const float     yaw = p.yaw * (3.14159265f / 180.f);
    const glm::vec3 f{za::cos(yaw), za::sin(yaw), 0.f}, l{-f.y, f.x, 0.f}, up{0.f, 0.f, 1.f};
    const glm::vec3 eye    = origin + p.head;
    const float     floorZ = origin.z + p.floor;
    // A prone trunk extends behind the eyes, not down through the floor.
    // Shoulder placement matches the lying rig measured in vr_bot_pose.cpp.
    const glm::vec3 neck = p.prone ? eye - (f * 0.152f + up * 0.185f) * k : eye - f * (neckBack * k) - up * (neckDown * k);
    glm::vec3 pelvis = eye - f * (pelvisBack * k) - up * (pelvisDown * k);
    pelvis.z = za::max(pelvis.z, za::min(neck.z, floorZ + lowestPelvis * k)); // (crouched: no lower than a crouch)
    if (p.prone)
    {
        pelvis   = neck - f * ((pelvisDown - neckDown) * k);
        pelvis.z = floorZ + 0.11f * k;
    }
    else if (p.lean > 0.f)
    {
        const glm::vec3 offset{p.head.x, p.head.y, 0.f};
        const float     reach = glm::length(offset);
        if (reach > 0.001f)
        {
            const float length = (pelvisDown - neckDown) * k;
            const float side   = za::clamp(p.lean, 0.f, 1.f) * za::min(0.8f * reach, 0.7f * length);
            pelvis -= offset * (side / reach);
            pelvis.z = za::max(pelvis.z, neck.z - za::sqrt(length * length - side * side));
        }
    }
    out.n          = 0;
    const auto add = [&](const glm::vec3& a, const glm::vec3& b, float r, int zone)
    { out.c[out.n++] = Capsule{a, b, r * k, zone}; };
    add(eye - f * (headBack * k) + up * (headUp * k), eye - f * (headBack * k) + up * (headUp * k), headRadius, VR_REGION_HEAD);
    add(neck, pelvis, torsoRadius, VR_REGION_BODY);
    for (int h = 0; h < 2; h++)
    {
        const float     side     = h == 0 ? 1.f : -1.f; // (the off hand the left)
        const glm::vec3 shoulder = neck + l * (side * shoulderSide * k);
        const glm::vec3 hand     = p.hasHand[h] ? origin + p.hand[h] : shoulder - up * ((upperArm + foreArm) * k);
        const glm::vec3 elbow = joint(shoulder, hand, upperArm * k, foreArm * k, glm::normalize(l * (side * 0.3f) - up));
        add(shoulder, elbow, armRadius, VR_REGION_ARM);
        add(elbow, hand, armRadius, VR_REGION_ARM);
        const glm::vec3 hip   = pelvis + l * (side * hipSide * k);
        glm::vec3       ankle = pelvis - f * (footBack * k) + l * (side * hipSide * k);
        if (p.prone)
            ankle = hip - f * (legLength * k);
        ankle.z = floorZ + ankleUp * k;
        if (glm::length(ankle - hip) > legLength * k)
        {
            ankle = hip + glm::normalize(ankle - hip) * (legLength * k); // (off the ground: his legs hang)
        }
        const glm::vec3 knee = joint(hip, ankle, 0.5f * legLength * k, 0.5f * legLength * k, p.prone ? -up : f);
        add(hip, knee, legRadius, VR_REGION_LEG);
        add(knee, ankle, legRadius, VR_REGION_LEG);
    }
    for (int h = 0; h < 2; ++h)
    {
        const glm::vec3 ankle = out.c[5 + 4 * h].b;
        const glm::vec3 toe   = ankle + ((p.prone ? -f : f) * 0.15f - up * footRadius) * k;
        add(ankle, toe, footRadius, VR_REGION_LEG);
    }
}

selfcollide::FlameTouch flameContact(
    const Pose&      pose,
    const glm::vec3& origin,
    const glm::vec3& a,
    const glm::vec3& b,
    float            radius,
    int              hand,
    unsigned         mask)
{
    using namespace selfcollide;
    FlameTouch result;
    Shape      shape;
    build(pose, origin, shape);
    float      best = 0.f;
    const auto test = [&](const Capsule& c, unsigned bit)
    {
        if (!(mask & bit))
            return;
        float       s, t;
        const float distance = geom::segmentsDistance(a, b, c.a, c.b, s, t);
        const float depth    = radius + c.r - distance;
        if (depth <= 0.f)
            return;
        result.parts |= bit;
        // A holding hand alone can drop the torch, but never hides a burn elsewhere.
        const bool hold = hand >= 0 && bit == TouchHoldHand;
        if (depth <= best || (hold && result.deepest))
            return;
        const auto axis = c.a + (c.b - c.a) * t;
        result.out      = geom::safeNormalize(a + (b - a) * s - axis);
        result.at       = axis + result.out * c.r;
        if (!hold)
        {
            best           = depth;
            result.deepest = bit;
        }
    };
    for (int h = 0; h < 2; ++h)
    {
        const bool first = h == (hand < 0 ? 0 : hand);
        const int  base  = 2 + 4 * h;
        if (pose.hasHand[h])
        {
            const auto p = origin + pose.hand[h];
            test({p, p, 0.065f * pose.m2w, VR_REGION_ARM}, first ? TouchHoldHand : TouchOtherHand);
        }
        test(shape.c[base], first ? TouchHoldArm : TouchOtherArm);
        // Keep the wrist end out of the palm sphere so an inverted torch can be dropped safely.
        Capsule forearm = shape.c[base + 1];
        if (pose.hasHand[h])
        {
            const glm::vec3 d      = forearm.a - forearm.b;
            const float     length = glm::length(d);
            if (length > 0.f)
                forearm.b += d * za::min(1.f, 0.105f * pose.m2w / length);
        }
        test(forearm, first ? TouchHoldArm : TouchOtherArm);
        test(shape.c[base + 2], TouchBody);
        test(shape.c[base + 3], TouchBody);
        test(shape.c[10 + h], TouchBody);
    }
    test(shape.c[1], TouchBody);
    test(shape.c[0], TouchHead);
    return result;
}

void applyTolerance(Shape& shape)
{
    const float fatten = za::max(0.f, vr_hit_player_fatten.value);
    for (int i = 0; i < shape.n; ++i)
        shape.c[i].r += fatten;
}

glm::vec3 headCentre(const avatar::Skeleton& k)
{
    // (between the skull's base and the drawn eyes, raised along the head bone: the helmet's middle, turning with the head)
    return 0.5f * (k.headJoint + k.headEye) + k.headFrame.rot[0] * (headUp * k.m2w);
}

namespace
{

glm::vec3 handEnd(const glm::vec3& elbow, const glm::vec3& wrist, float m2w)
{
    const glm::vec3 d = wrist - elbow;
    return glm::length(d) > 1e-3f ? wrist + glm::normalize(d) * (handReach * m2w) : wrist;
}

} // namespace
void onSkeleton(const avatar::Skeleton& k, const glm::vec3& shift, const Pose& pose, const glm::vec3& origin, Shape& out)
{
    // (build's order and zones kept: 0 the head, 1 the torso, then each side h: 2+4h its upper arm, 3+4h its forearm,
    // 4+4h its thigh, 5+4h its shin; the feet after. A body posed without legs keeps the layout's legs.)
    // A full skeleton supplies every capsule. Only an upper body needs the fallback legs.
    if (!k.legs)
        build(pose, origin, out);
    const float     m    = k.m2w;
    const glm::vec3 head = headCentre(k) + shift;
    out.c[0]             = Capsule{head, head, headRadius * m, VR_REGION_HEAD};
    out.c[1] = Capsule{0.5f * (k.shoulder[0] + k.shoulder[1]) + shift, k.pelvis + shift, torsoRadius * m, VR_REGION_BODY};
    for (int h = 0; h < 2; h++)
    {
        const int hand   = h == 0 ? HAND_OFF : HAND_MAIN; // (h 0 the off hand's side, the left: build's)
        out.c[2 + 4 * h] = Capsule{k.shoulder[hand] + shift, k.elbow[hand] + shift, armRadius * m, VR_REGION_ARM};
        out.c[3 + 4 * h] = Capsule{k.elbow[hand] + shift,
                                   handEnd(k.elbow[hand], k.wrist[hand], m) + shift,
                                   armRadius * m,
                                   VR_REGION_ARM};
        if (k.legs)
        {
            out.c[4 + 4 * h] = Capsule{k.hip[h] + shift, k.knee[h] + shift, legRadius * m, VR_REGION_LEG};
            out.c[5 + 4 * h] = Capsule{k.knee[h] + shift, k.ankle[h] + shift, legRadius * m, VR_REGION_LEG};
        }
    }
    out.n = 10;
    for (int h = 0; h < 2 && k.legs; h++)
    {
        out.c[out.n++] = Capsule{k.ankle[h] + shift, k.toe[h] + shift, footRadius * m, VR_REGION_LEG};
    }
}

bool segment(const Shape&     s,
             const glm::vec3& a,
             const glm::vec3& b,
             float            radius,
             float            maxT,
             float&           t,
             glm::vec3&       point,
             glm::vec3&       normal,
             int&             zone)
{
    const float len = glm::length(b - a);
    if (len < 1e-4f)
    {
        return false;
    }
    const glm::vec3 rd   = (b - a) / len;
    float           best = -1.f, bestRank = 0.f;
    int             bestC = -1;
    for (int i = 0; i < s.n; i++)
    {
        const Capsule& c = s.c[i];
        const float    d = capsuleHit(a, rd, c.a, c.b, c.r + radius);
        // (head priority, vr_hit_head_priority: the head met within half a unit of another part is the head)
        const float rank = d - (c.zone == VR_REGION_HEAD && vr_hit_head_priority.value != 0.f ? 0.5f : 0.f);
        if (d >= 0.f && d <= len * maxT && (bestC < 0 || rank < bestRank))
        {
            best     = d;
            bestRank = rank;
            bestC    = i;
        }
    }
    if (bestC < 0)
    {
        return false;
    }
    const Capsule& c     = s.c[bestC];
    t                    = best / len;
    point                = a + rd * best;
    const glm::vec3 ba   = c.b - c.a;
    const float     baba = glm::dot(ba, ba);
    const float     u    = baba > 1e-6f ? za::clamp(glm::dot(point - c.a, ba) / baba, 0.f, 1.f) : 0.f;
    const glm::vec3 n    = point - (c.a + ba * u);
    normal               = glm::length(n) > 1e-4f ? glm::normalize(n) : -rd;
    zone                 = c.zone;
    return true;
}

} // namespace qvr::playerhit
