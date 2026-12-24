// vr_agonesaw.cpp -- the chainsaw in one hand: vr_agonesaw.hpp.

#include "q_defs.h"
#include "vr_agonesaw.hpp"
#include "vr_agpose_shared.h"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

namespace qvr::onesaw
{
namespace
{

// A keyframe: the hand from the right shoulder (shares of the arm's reach), the bar's way and the saw's top (made square
// and unit when posed), the body (degrees: turned left, bent forward, the right shoulder dropped) and the elbow's pull.
struct Key
{
    float at; // the stroke's time: 0 its start, 1 its wind-up's end, 2 its blow's, 3 its hold's, 4 back at its stance
    glm::vec3 hand;
    glm::vec3 fw;
    glm::vec3 up;
    glm::vec3 torso;
    glm::vec3 elbow;
    glm::vec3 left; // its empty left hand from the left shoulder (shares of that arm's reach)
};

// clang-format off
// The stances: hanging at its side; before it, its enemy known; low and out of the way beside an aimed gun; over its
// shoulder as it runs at you (id's ogre's own run).
constexpr Key carry   {0.f, { 0.24f, -0.16f, -0.80f}, {0.86f,  0.12f, -0.42f}, {0.40f, -0.10f, 0.90f}, {  0.f,  0.f, 0.f}, { 0.f,   0.f,  0.f}, {0.22f, 0.16f, -0.80f}};
constexpr Key ready   {0.f, { 0.42f, -0.12f, -0.58f}, {0.86f,  0.36f,  0.26f}, {-.20f, -0.25f, 0.95f}, { -6.f,  2.f, 0.f}, {-.3f, -0.5f, -0.2f}, {0.50f, 0.10f, -0.46f}};
constexpr Key aside   {0.f, { 0.12f, -0.34f, -0.76f}, {0.84f, -0.18f, -0.34f}, {0.30f, -0.20f, 0.92f}, {-10.f,  0.f, 0.f}, {-.3f, -0.6f,  0.f}, {0.50f, 0.10f, -0.46f}};
constexpr Key running {0.f, {-0.02f, -0.62f,  0.30f}, {0.30f,  0.16f,  0.92f}, {-.92f,  0.05f, 0.30f}, { -8.f,  4.f, 0.f}, {-.2f, -0.8f, -0.4f}, {0.46f, 0.02f, -0.56f}};

// Its strokes. The first and the last key's place is its stance's (pose()).
constexpr Key thrustKeys[] = {
    {0.55f, {-0.10f, -0.36f, -0.58f}, {0.94f,  0.06f,  0.26f}, {-.25f, -0.20f, 0.95f}, {-16.f, -4.f, -2.f}, {-1.f, -0.6f, 0.1f}, {0.62f, 0.06f, -0.30f}},
    {1.00f, {-0.20f, -0.38f, -0.54f}, {0.95f,  0.08f,  0.24f}, {-.22f, -0.20f, 0.95f}, {-22.f, -6.f, -3.f}, {-1.f, -0.6f, 0.2f}, {0.68f, 0.04f, -0.26f}},
    {2.00f, { 0.82f, -0.10f, -0.33f}, {1.00f,  0.00f,  0.06f}, {-.05f, -0.30f, 0.95f}, { 20.f, 12.f,  4.f}, { 0.f, -0.5f,-0.6f}, {0.10f, 0.50f, -0.62f}},
    {3.00f, { 0.88f, -0.10f, -0.30f}, {0.98f,  0.02f,  0.16f}, {-.10f, -0.30f, 0.95f}, { 24.f, 14.f,  5.f}, { 0.f, -0.5f,-0.6f}, {0.06f, 0.52f, -0.62f}},
};
constexpr Key swingKeys[] = {
    {0.50f, { 0.10f, -0.66f, -0.22f}, {0.58f, -0.62f,  0.52f}, {-.30f, -0.70f, 0.60f}, {-20.f, -2.f, -3.f}, {-.6f, -0.7f, 0.3f}, {0.66f, 0.00f, -0.28f}},
    {1.00f, {-0.16f, -0.82f, -0.02f}, {0.02f, -0.82f,  0.56f}, {-.50f, -0.62f, 0.60f}, {-36.f, -4.f, -5.f}, {-.7f, -0.6f, 0.4f}, {0.72f, -0.06f, -0.20f}},
    {1.45f, { 0.62f, -0.56f, -0.10f}, {0.86f, -0.50f,  0.08f}, {-.25f, -0.62f, 0.74f}, { -8.f,  6.f,  2.f}, {-.2f, -0.7f, 0.2f}, {0.44f, 0.40f, -0.44f}},
    {1.75f, { 0.84f,  0.10f, -0.16f}, {0.94f,  0.32f, -0.04f}, {0.20f, -0.66f, 0.72f}, { 16.f, 10.f,  5.f}, { 0.f, -0.6f, 0.1f}, {0.10f, 0.62f, -0.50f}},
    {2.00f, { 0.64f,  0.56f, -0.20f}, {0.46f,  0.88f, -0.06f}, {0.50f, -0.40f, 0.76f}, { 34.f, 12.f,  6.f}, { 0.f, -0.5f,-0.2f}, {-0.20f, 0.64f, -0.46f}},
    {2.30f, { 0.58f,  0.62f, -0.16f}, {0.30f,  0.94f,  0.10f}, {0.40f, -0.20f, 0.88f}, { 38.f, 11.f,  5.f}, { 0.f, -0.5f,-0.3f}, {-0.22f, 0.62f, -0.48f}},
    {2.75f, { 0.84f,  0.02f, -0.18f}, {0.96f,  0.10f, -0.06f}, {0.05f,  0.55f, 0.82f}, { 12.f, 10.f,  2.f}, { 0.f, -0.6f,-0.1f}, {0.10f, 0.56f, -0.54f}},
    {3.00f, { 0.62f, -0.52f, -0.24f}, {0.74f, -0.66f,  0.00f}, {-.30f,  0.30f, 0.90f}, {-14.f,  6.f, -2.f}, {-.4f, -0.7f, 0.2f}, {0.44f, 0.24f, -0.48f}},
};
constexpr Key smashKeys[] = {
    {0.50f, { 0.32f, -0.42f,  0.30f}, {0.34f,  0.10f,  0.94f}, {-.94f,  0.00f, 0.34f}, {-12.f, -6.f, -4.f}, {-.1f, -1.0f, 0.1f}, {0.70f, 0.06f, 0.16f}},
    {1.00f, { 0.10f, -0.26f,  0.72f}, {-.38f,  0.18f,  0.90f}, {-.92f,  0.00f,-0.38f}, {-20.f,-14.f, -7.f}, {0.4f, -0.8f, 0.3f}, {0.74f, 0.02f, 0.34f}},
    {1.40f, { 0.56f, -0.10f,  0.62f}, {0.56f,  0.06f,  0.82f}, {-.82f,  0.00f, 0.56f}, { -4.f,  2.f,  2.f}, {0.2f, -0.8f, 0.1f}, {0.62f, 0.24f, 0.00f}},
    {1.75f, { 0.86f,  0.06f,  0.06f}, {0.98f,  0.02f,  0.04f}, {-.04f, -0.05f, 1.00f}, { 10.f, 18.f,  6.f}, { 0.f, -0.7f,-0.2f}, {0.26f, 0.50f, -0.50f}},
    {2.00f, { 0.90f, -0.10f, -0.28f}, {0.95f, -0.20f, -0.20f}, {0.20f, -0.05f, 0.97f}, { 16.f, 21.f,  8.f}, { 0.f, -0.6f,-0.3f}, {0.02f, 0.56f, -0.60f}},
    {3.00f, { 0.90f, -0.10f, -0.32f}, {0.96f, -0.20f, -0.18f}, {0.18f, -0.05f, 0.98f}, { 16.f, 23.f,  8.f}, { 0.f, -0.6f,-0.3f}, {0.02f, 0.56f, -0.62f}},
};
// Its legs under a stroke: from `at` (the keys' time) on the model's frame, steps of its own walk, whose hips stay ahead
// (its own swing and smash turn them right round). The last frame, 0, is its stand.
struct Step
{
    float at;
    int   frame;
};
// The right foot put forward under the thrust, the left under the swing and the smash; and drawn back.
constexpr Step rightIn[] = {{0.55f, 21}, {0.80f, 22}, {0.95f, 23}, {1.35f, 24}, {3.15f, 23}, {3.40f, 22}, {3.70f, 21}, {3.92f, 0}};
constexpr Step leftIn[]  = {{0.60f, 14}, {0.85f, 15}, {1.10f, 16}, {1.60f, 17}, {3.20f, 16}, {3.50f, 15}, {3.80f, 14}, {3.95f, 0}};
struct StrokeData
{
    const Key* keys;
    int        n;
    Times      t;
    float      cuts;      // from when its bar cuts, on the keys' times
    float      lift;      // the share of its target's height its blow takes
    float      aims;      // how much of the blow's line turns to its target (the thrust's whole)
    float      shake;     // units, the bar's shudder while it cuts
    int        bites;     // the most it takes out of a player
    const Step* steps;
    int         nSteps;
};
constexpr StrokeData strokes[NumStrokes] = {
    {thrustKeys, 4, {0.32f, 0.16f, 0.70f, 0.34f}, 1.6f, 1.f,  1.f,  0.9f, 4, rightIn, 8},
    {swingKeys,  8, {0.46f, 0.26f, 0.40f, 0.40f}, 1.3f, .8f,  0.f,  0.3f, 2, leftIn,  8},
    {smashKeys,  6, {0.50f, 0.20f, 0.34f, 0.46f}, 1.5f, .6f, 0.f,  0.7f, 3, leftIn,  8},
};
// clang-format on

// The heights a stroke follows its target over (units; the keys are at a standing player's chest).
constexpr float targetLeast = -14.f, targetMost = 12.f, targetLevel = 8.f;

[[nodiscard]] float smooth(float x)
{
    x = za::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

[[nodiscard]] Key mix(const Key& a, const Key& b, float u)
{
    Key k;
    k.at    = b.at;
    k.hand  = a.hand + (b.hand - a.hand) * u;
    k.fw    = a.fw + (b.fw - a.fw) * u;
    k.up    = a.up + (b.up - a.up) * u;
    k.torso = a.torso + (b.torso - a.torso) * u;
    k.elbow = a.elbow + (b.elbow - a.elbow) * u;
    k.left  = a.left + (b.left - a.left) * u;
    return k;
}

// One value along the keys: a cubic through a and b whose slopes are the neighbours' (Catmull-Rom over uneven times).
[[nodiscard]] glm::vec3 through(
    const glm::vec3& p,
    const glm::vec3& a,
    const glm::vec3& b,
    const glm::vec3& n,
    float            tp,
    float            ta,
    float            tb,
    float            tn,
    float            u)
{
    const float     d  = tb - ta;
    const glm::vec3 ma = (b - p) * (d / za::max(tb - tp, 1e-4f)), mb = (n - a) * (d / za::max(tn - ta, 1e-4f));
    const float     u2 = u * u, u3 = u2 * u;
    return a * (2.f * u3 - 3.f * u2 + 1.f) + ma * (u3 - 2.f * u2 + u) + b * (-2.f * u3 + 3.f * u2) + mb * (u3 - u2);
}

// The stroke at time `x` on its keys' scale, from and back to `stance`.
[[nodiscard]] Key along(const StrokeData& d, const Key& stance, float x)
{
    const auto key = [&](int i)
    {
        Key k = i < 0 || i >= d.n ? stance : d.keys[i];
        k.at  = i < 0 ? static_cast<float>(i + 1) : i >= d.n ? 4.f + static_cast<float>(i - d.n) : k.at;
        return k;
    };
    int i = -1;
    while (i + 1 < d.n && x >= d.keys[i + 1].at)
    {
        i++;
    }
    const Key p = key(i - 1), a = key(i), b = key(i + 1), n = key(i + 2);
    float     u = za::clamp((x - a.at) / za::max(b.at - a.at, 1e-4f), 0.f, 1.f);
    if (i < 0 || i + 1 >= d.n)
    {
        u = smooth(u); // (out of its stance and back into it: eased, no overshoot)
        return mix(a, b, u);
    }
    Key k;
    k.at    = x;
    k.hand  = through(p.hand, a.hand, b.hand, n.hand, p.at, a.at, b.at, n.at, u);
    k.fw    = through(p.fw, a.fw, b.fw, n.fw, p.at, a.at, b.at, n.at, u);
    k.up    = through(p.up, a.up, b.up, n.up, p.at, a.at, b.at, n.at, u);
    k.torso = through(p.torso, a.torso, b.torso, n.torso, p.at, a.at, b.at, n.at, u);
    k.elbow = through(p.elbow, a.elbow, b.elbow, n.elbow, p.at, a.at, b.at, n.at, u);
    k.left  = through(p.left, a.left, b.left, n.left, p.at, a.at, b.at, n.at, u);
    return k;
}

[[nodiscard]] float keyTime(float s, const Times& t)
{
    if (s < t.wind)
    {
        // (raised quickly, then held a moment: the blow is seen coming)
        const float u = za::clamp(s / za::max(t.wind, 0.01f), 0.f, 1.f);
        return 1.f - (1.f - u) * (1.f - u);
    }
    s -= t.wind;
    if (s < t.blow)
    {
        // (faster and faster into its target)
        const float u = s / za::max(t.blow, 0.01f);
        return 1.f + u * (0.45f + 0.55f * u);
    }
    s -= t.blow;
    if (s < t.hold)
    {
        return 2.f + s / za::max(t.hold, 0.01f);
    }
    return 3.f + za::clamp((s - t.hold) / za::max(t.back, 0.01f), 0.f, 1.f);
}

[[nodiscard]] const StrokeData& dataOf(int stroke)
{
    return strokes[za::clamp(stroke, 0, static_cast<int>(NumStrokes) - 1)];
}

// Way `v` as it is before the body's turn `torso` (degrees: left, forward).
[[nodiscard]] glm::vec3 unturned(const glm::vec3& v, const glm::vec3& torso)
{
    constexpr float rad = 0.0174532925f;
    const float     y = -torso.x * rad, p = torso.y * rad;
    const glm::vec3 a{v.x * za::cos(y) - v.y * za::sin(y), v.x * za::sin(y) + v.y * za::cos(y), v.z};
    return {a.x * za::cos(p) - a.z * za::sin(p), a.y, a.x * za::sin(p) + a.z * za::cos(p)};
}

// ... and as it is after it (unturned's inverse).
[[nodiscard]] glm::vec3 turned(const glm::vec3& v, const glm::vec3& torso)
{
    constexpr float rad = 0.0174532925f;
    const float     y = torso.x * rad, p = torso.y * rad;
    const glm::vec3 a{v.x * za::cos(p) + v.z * za::sin(p), v.y, v.z * za::cos(p) - v.x * za::sin(p)};
    return {a.x * za::cos(y) - a.y * za::sin(y), a.x * za::sin(y) + a.y * za::cos(y), a.z};
}

[[nodiscard]] glm::vec3 unit(const glm::vec3& v, const glm::vec3& none)
{
    const float l = glm::length(v);
    return l > 1e-4f ? v / l : none;
}

} // namespace

bool oneHanded(int kind)
{
    return kind == VR_AGK_KIND_OGRE;
}

Times times(int stroke)
{
    return dataOf(stroke).t;
}

float cutsFrom(int stroke, const Times& t)
{
    // (keyTime's inverse on the blow: u (0.45 + 0.55 u) = its share)
    const float y = za::clamp(dataOf(stroke).cuts - 1.f, 0.f, 1.f);
    float       u = y;
    for (int i = 0; i < 6; i++)
    {
        u -= (u * (0.45f + 0.55f * u) - y) / (0.45f + 1.1f * u);
    }
    return t.wind + t.blow * u;
}

int bites(int stroke)
{
    return dataOf(stroke).bites;
}

float stepIn(float s, float wind)
{
    return s < wind ? 3.f : 10.f;
}

float legsFrame(int stroke, float s, const Times& t)
{
    const StrokeData& d     = dataOf(stroke);
    const float       x     = keyTime(s, t);
    int               frame = 0;
    for (int i = 0; i < d.nSteps && x >= d.steps[i].at; i++)
    {
        frame = d.steps[i].frame;
    }
    return frame > 0 ? static_cast<float>(frame) : -1.f;
}

int strokePose(int stroke)
{
    return stroke == Swing ? VR_AGK_HORIZONTAL : stroke == Smash ? VR_AGK_OVERHEAD : VR_AGK_SAWTHRUST;
}

int strokeOf(int pose)
{
    return pose == VR_AGK_SAWTHRUST ? Thrust : pose == VR_AGK_HORIZONTAL ? Swing : pose == VR_AGK_OVERHEAD ? Smash : -1;
}

glm::vec3 hanging(float handZ, float muzzle, const glm::vec3& side)
{
    constexpr float floorAt = -24.f, clear = 4.f;
    const glm::vec3 low   = glm::normalize(glm::vec3{0.75f, 0.f, -0.65f} + side * 0.1f);
    const float     least = (floorAt + clear - handZ) / za::max(muzzle, 1.f);
    return low.z >= least ? low : glm::normalize(glm::vec3{low.x, low.y, za::min(least, 0.f)});
}

AimHold aimHold(int kind)
{
    return oneHanded(kind) ? AimHold{0.46f, 0.74f} : AimHold{3.f / 16.7f, 0.85f};
}

Out pose(const In& in)
{
    // with a gun it shoots as it comes: its saw goes up for the last steps only, not between every two shots
    constexpr float raisedFrom = 80.f, raisedFade = 60.f; // units to its enemy
    const float     away  = glm::length(glm::vec2{in.target});
    const float     raise = in.run * (in.gun ? 1.f - za::clamp((away - raisedFrom) / raisedFade, 0.f, 1.f) : 1.f);

    // the stance: at its side, ready, running, beside an aimed gun
    Key stance = mix(carry, ready, smooth(in.ready));
    stance     = mix(stance, running, smooth(raise) * smooth(in.ready));
    stance     = mix(stance, aside, smooth(in.aim));

    Key       k = stance;
    glm::vec3 offset{0.f};
    float     aims = 0.f; // (how far its bar turns to its target)
    if (in.stroke >= 0)
    {
        const StrokeData& d = dataOf(in.stroke);
        const float       x = keyTime(in.s, in.t);
        k                   = along(d, stance, x);
        // its blow at its target's height, and a little to its side
        const float w = smooth((x - 1.f) / 0.8f) * (1.f - smooth(x - 3.f));
        offset.z      = w * d.lift * za::clamp(in.target.z - targetLevel, targetLeast, targetMost);
        aims          = w * d.aims;
        if (x > d.cuts && x < 3.f)
        {
            const float b = in.time * 6.2832f;
            offset += glm::vec3{za::sin(b * 13.f) * 0.5f, za::sin(b * 9.f + 1.f), za::sin(b * 11.f + 2.f)} *
                      (d.shake * 0.5f);
        }
    }
    Out o;
    o.hand = in.shoulder + k.hand * in.arm + offset;
    o.left = in.shoulderLeft + k.left * in.armLeft;
    o.fw   = unit(k.fw, glm::vec3{1.f, 0.f, 0.f});
    if (aims > 0.f)
    {
        // (the pose is turned with its body afterwards, agTurnPose: its target's way from where the hand is then,
        // without that turn; from where the hand is before it, the bar passed the target's left side)
        const glm::vec3 hand = in.waist + turned(o.hand - in.waist, k.torso);
        glm::vec3       at   = unturned(unit(in.target - hand, o.fw), k.torso);
        // (45 degrees of its wrist at most: beside a target nearer than its hand it goes that far, not back to straight on)
        constexpr float wrist = 0.7071f;
        const float     c     = glm::dot(at, o.fw);
        if (c < wrist)
        {
            at = (o.fw + unit(at - o.fw * c, glm::vec3{0.f})) * wrist;
        }
        o.fw = unit(o.fw + (at - o.fw) * aims, o.fw);
    }
    o.up    = unit(k.up - o.fw * glm::dot(k.up, o.fw), glm::vec3{0.f, 0.f, 1.f});
    o.torso = k.torso;
    o.elbow = k.elbow;
    return o;
}

} // namespace qvr::onesaw
