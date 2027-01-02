// vr_agstance.hpp -- an armed humanoid's stance (docs/vr-port/FOE_TACTICS.md): what its whole body does under its arms
// and weapon. The game asks for it (.vr_fa_*, vr_foeai.cpp), the server eases it and sends it with the arm pose
// (QVR_SVC_ARMPOSE, PF_agposesend), the client poses the legs and the body by it (vr_aglegs.cpp, vr_hitreact_skin.cpp)
// and the server moves the held weapons as far (placeProps): both by the turns below.
//
// The order of the turns on a bone: the pelvis's own (crouch, lunge: pelvisOf), the sway about the floor (lean, a share
// of the pitch: swayOf), the chest's about the waist (the rest of both: chestTurn), the tumble of a roll (rollShape, tumbleOf).

#pragma once

#include "vr_rigpose.hpp"

#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/gtc/quaternion.hpp>

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::agstance
{

struct Stance
{
    float crouch{0.f};  // 0 .. 1: down on one knee, its weapon still on you
    float lunge{0.f};   // 0 .. 1: a long split stride, its weight on the front leg
    float tuck{0.f};    // 0 .. 1: its legs drawn up (a leap, a roll)
    float lean{0.f};    // -1 (its right) .. 1 (its left): out of its cover
    float pitch{0.f};   // degrees forward (- back: a wind-up)
    float roll{0.f};    // 0 .. 1: how far through a roll it is (0 and 1: on its feet)
    float rollYaw{0.f}; // degrees to the left of its front: the way it rolls

    [[nodiscard]] bool legs() const
    {
        return crouch > 0.002f || lunge > 0.002f || tuck > 0.002f;
    }
    [[nodiscard]] bool any() const
    {
        return legs() || lean > 0.002f || lean < -0.002f || pitch > 0.05f || pitch < -0.05f || roll > 0.f;
    }
};

// A part's share as it is followed (.vr_fa_crouch_n ..) to the share that is sent and drawn: eased at both ends.
[[nodiscard]] inline float eased(const float x)
{
    const float a = za::clamp(x < 0.f ? -x : x, 0.f, 1.f);
    const float e = a * a * (3.f - 2.f * a);
    return x < 0.f ? -e : e;
}

// Between two messages' stances. A roll that ends or begins between them: on its feet.
[[nodiscard]] inline Stance between(const Stance& a, const Stance& b, float f)
{
    Stance     s;
    const auto mix = [f](float x, float y) { return x + (y - x) * f; };
    s.crouch       = mix(a.crouch, b.crouch);
    s.lunge        = mix(a.lunge, b.lunge);
    s.tuck         = mix(a.tuck, b.tuck);
    s.lean         = mix(a.lean, b.lean);
    s.pitch        = mix(a.pitch, b.pitch);
    s.roll         = b.roll >= a.roll ? mix(a.roll, b.roll) : a.roll > 0.f && b.roll <= 0.f ? mix(a.roll, 1.f) : b.roll;
    s.rollYaw      = b.roll > 0.f ? b.rollYaw : a.rollYaw;
    return s;
}

// A body's sizes at rest (the model's units): its pelvis's and its waist's joints, its soles' height, its hips over them.
struct Body
{
    glm::vec3 pelvis{0.f}, waist{0.f};
    float     sole{0.f};
    float     hips{0.f};
};

// Each kind's (VR_AM_Row's order: the grunt, the enforcer, the knight, the death knight, AD's two, the ogre), as
// vr_aglegs_info prints them from its rig: what the server moves its weapons by.
constexpr int  kinds         = 7;
constexpr Body bodies[kinds] = {
    {{-4.8f, 0.f, -2.f}, {-4.f, 0.f, 2.5f}, -24.3f, 21.3f},
    {{-4.5f, -0.5f, -1.f}, {-5.f, -0.5f, 6.5f}, -24.3f, 20.55f},
    {{3.f, 1.8f, -2.f}, {3.f, 1.8f, 3.f}, -24.1f, 20.1f},
    {{1.5f, 0.f, 0.f}, {1.5f, 0.f, 11.f}, -24.f, 20.9f},
    {{2.1f, -0.5f, -2.2f}, {2.f, -0.4f, 3.f}, -24.2f, 22.2f},
    {{1.7f, 0.2f, -2.f}, {1.7f, 0.7f, 3.f}, -24.2f, 21.2f},
    {{0.4f, 0.f, 3.5f}, {1.f, 0.f, 8.5f}, -24.f, 26.7f},
};

constexpr float degToRad  = 3.14159265f / 180.f;
constexpr float chestOver = 0.55f; // where its weapon is held against its chest, over its waist (of the hips' height)

// Shares of the hips' height over the soles; degrees.
constexpr float lungeDrop    = 0.27f; // the pelvis down in a lunge
constexpr float lungeForward = 0.22f; // ... and forward
constexpr float lungeRise    = 0.1f;  // ... up first, half way into it: it springs
constexpr float leapTwist = 1.8f; // degrees its chest winds up (arched back) and comes round (bent) in a leap, a degree
constexpr float leapTwistMax = 28.f;
constexpr float swayLean     = 16.f; // degrees the whole body tips at a full lean, about the floor
constexpr float chestLean    = 26.f; // ... and its chest further, about its waist
constexpr float swayPitch    = 0.3f; // the pitch's share about the floor (the rest at the waist)
constexpr float rollMiddle = 0.3f; // a rolling body's middle this far over its pelvis, for the server (the client: as posed)

[[nodiscard]] inline rigpose::Rigid about(const glm::quat& q, const glm::vec3& p)
{
    return rigpose::Rigid{q, p - q * p};
}

// The turn that tips the body forward by `pitch` and to its left by `left` (degrees).
[[nodiscard]] inline glm::quat tip(float pitch, float left)
{
    return glm::angleAxis(pitch * degToRad, glm::vec3{0.f, 1.f, 0.f}) *
           glm::angleAxis(-left * degToRad, glm::vec3{1.f, 0.f, 0.f});
}

[[nodiscard]] inline rigpose::Rigid swayOf(const Stance& s, const Body& b)
{
    return about(tip(s.pitch * swayPitch, s.lean * swayLean), glm::vec3{0.f, 0.f, b.sole});
}

// (in a leap it winds up to its weapon's side as it arches back, and comes round as it bends; not in a roll)
[[nodiscard]] inline glm::quat chestTurn(const Stance& s)
{
    const glm::quat bent = tip(s.pitch * (1.f - swayPitch), s.lean * chestLean);
    if (s.tuck <= 0.f || s.roll > 0.f)
    {
        return bent;
    }
    const float wound = za::clamp(s.pitch * leapTwist, -leapTwistMax, leapTwistMax) * s.tuck;
    return bent * glm::angleAxis(wound * degToRad, glm::vec3{0.f, 0.f, 1.f});
}

// How far a lunge `l` deep has its pelvis down (of the hips' height).
[[nodiscard]] constexpr float lungeDown(float l)
{
    return lungeDrop * l - lungeRise * 4.f * l * (1.f - l);
}

// The roll: a low dive the way it goes, then over its shoulder and its back, curled up, and up onto its feet. Its
// phases, one row a moment of it (the share of its time first); between them smoothly, never past them (rollShape).
struct RollShape
{
    float over;   // degrees turned over, forward
    float tuck;   // its legs drawn up (at the start: the squat it springs from)
    float crouch; // down on its knee: what it comes up in
    float pitch;  // degrees bent forward at the waist: curled up
    float hop;    // its lowest point this high over the floor (of the hips' height)
    float port;   // 0 .. 1: its weapon held up along its chest, out ahead of it in the dive
    float twist;  // degrees round its own spine: over one shoulder, not over its neck
    float nod;    // degrees its head is bent down (- up: it looks where it dives)
    float middle; // its middle over the floor (of the hips' height), as the client found it: for the server's weapons
};
constexpr int   rollKeys         = 12;
constexpr float rollAt[rollKeys] = {0.0f, 0.07f, 0.15f, 0.24f, 0.3f, 0.37f, 0.45f, 0.57f, 0.69f, 0.81f, 0.91f, 1.0f};
constexpr RollShape rollShapes[rollKeys] = {
    {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.36f},
    {20.0f, 0.45f, 0.0f, 26.0f, 0.0f, 0.5f, 0.0f, -10.0f, 1.24f},
    {50.0f, 0.22f, 0.0f, 12.0f, 0.05f, 1.0f, 0.0f, -24.0f, 1.05f},
    {76.0f, 0.05f, 0.0f, 0.0f, 0.46f, 1.0f, 0.0f, -22.0f, 1.03f},
    {88.0f, 0.06f, 0.0f, 5.0f, 0.46f, 1.0f, 4.0f, 4.0f, 0.98f},
    {101.0f, 0.16f, 0.0f, 30.0f, 0.06f, 1.0f, 16.0f, 36.0f, 0.93f},
    {138.0f, 0.75f, 0.0f, 78.0f, 0.0f, 1.0f, 32.0f, 50.0f, 0.8f},
    {206.0f, 1.0f, 0.0f, 90.0f, 0.0f, 1.0f, 26.0f, 48.0f, 0.66f},
    {274.0f, 1.0f, 0.0f, 88.0f, 0.0f, 1.0f, 10.0f, 36.0f, 0.79f},
    {326.0f, 0.6f, 0.4f, 58.0f, 0.0f, 0.7f, 0.0f, 14.0f, 1.1f},
    {352.0f, 0.1f, 0.85f, 24.0f, 0.0f, 0.25f, 0.0f, 0.0f, 1.1f},
    {360.0f, 0.0f, 0.8f, 8.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.1f},
};

[[nodiscard]] inline RollShape rollShape(float roll)
{
    const float u = za::clamp(roll, 0.f, 1.f);
    int         k = 0;
    while (k < rollKeys - 2 && u > rollAt[k + 1])
    {
        k++;
    }
    const float h  = rollAt[k + 1] - rollAt[k];
    const float t  = (u - rollAt[k]) / h;
    const auto  at = [&](float RollShape::* part)
    {
        const auto slope = [part](int i)
        { return (rollShapes[i + 1].*part - rollShapes[i].*part) / (rollAt[i + 1] - rollAt[i]); };
        // (a key's speed: none at a peak, else the two sides' harmonic mean, so it never swings past a key)
        const auto speed = [&](int i)
        {
            if (i <= 0 || i >= rollKeys - 1)
            {
                return 0.f;
            }
            const float a = slope(i - 1), b = slope(i);
            return a * b <= 0.f ? 0.f : 2.f * a * b / (a + b);
        };
        const float p0 = rollShapes[k].*part, p1 = rollShapes[k + 1].*part;
        const float t2 = t * t, t3 = t2 * t;
        return p0 * (2.f * t3 - 3.f * t2 + 1.f) + p1 * (3.f * t2 - 2.f * t3) + speed(k) * h * (t3 - 2.f * t2 + t) +
               speed(k + 1) * h * (t3 - t2);
    };
    return RollShape{at(&RollShape::over),
                     at(&RollShape::tuck),
                     at(&RollShape::crouch),
                     at(&RollShape::pitch),
                     at(&RollShape::hop),
                     at(&RollShape::port),
                     at(&RollShape::twist),
                     at(&RollShape::nod),
                     at(&RollShape::middle)};
}

[[nodiscard]] inline float rollEase(float lo, float hi, float x)
{
    const float t = za::clamp((x - lo) / (hi - lo), 0.f, 1.f);
    return t * t * (3.f - 2.f * t);
}

// Its turn: toward the way it goes as it springs, then over, about its middle.
[[nodiscard]] inline glm::quat rollTurn(const Stance& s, const RollShape& r)
{
    const float yaw = s.rollYaw * degToRad * rollEase(0.f, 0.2f, s.roll) * (1.f - rollEase(0.78f, 1.f, s.roll));
    return glm::angleAxis(yaw, glm::vec3{0.f, 0.f, 1.f}) * glm::angleAxis(r.over * degToRad, glm::vec3{0.f, 1.f, 0.f}) *
           glm::angleAxis(r.twist * degToRad, glm::vec3{0.f, 0.f, 1.f});
}

// All of it: its middle `middle` (as posed) kept over its place on the floor, `height` up (model z).
[[nodiscard]] inline rigpose::Rigid tumbleOf(const Stance& s, const glm::quat& turn, const glm::vec3& middle, float height)
{
    const float     over = rollEase(0.f, 0.15f, s.roll) * (1.f - rollEase(0.85f, 1.f, s.roll));
    const float     up   = rollEase(0.f, 0.05f, s.roll) * (1.f - rollEase(0.95f, 1.f, s.roll));
    const glm::vec3 to{middle.x * (1.f - over), middle.y * (1.f - over), middle.z + (height - middle.z) * up};
    return rigpose::Rigid{turn, to - turn * middle};
}

// How its weapon is turned on its chest in a roll: with the chest, up along it and a little across.
[[nodiscard]] inline glm::quat rollWeapon(const Stance& s, const RollShape& r)
{
    constexpr float up = 72.f, across = 18.f;
    const glm::quat held = tip(s.pitch - up, 0.f) * glm::angleAxis(across * degToRad, glm::vec3{0.f, 0.f, 1.f});
    return glm::slerp(glm::quat{1.f, 0.f, 0.f, 0.f}, held, za::clamp(r.port, 0.f, 1.f));
}

// How far its pelvis comes down in a crouch `depth` (of its hips' height) deep: the ogre's, its thighs short, till its
// knee is on the ground.
[[nodiscard]] constexpr float crouchDrop(const Body& b, int kind, float depth)
{
    return b.hips * (kind == 6 ? za::max(depth, 0.5f) : depth);
}

// How far a point held against its chest goes with the stance (the server's weapons; `crouchDrop`: how far its pelvis
// comes down on its knee, units). The chest stays upright on the hips (vr_agrunt_upper) but for the turns here.
[[nodiscard]] inline glm::vec3 carried(const Stance& s, const Body& b, const glm::vec3& p, float crouchDrop)
{
    const float     total = s.crouch + s.lunge + s.tuck;
    const float     fit   = total > 1.f ? 1.f / total : 1.f;
    const float     cr = s.crouch * fit, lu = s.lunge * fit;
    const glm::vec3 down{(0.1f * cr + lungeForward * lu) * b.hips, 0.f, -(crouchDrop * cr + lungeDown(lu) * b.hips)};
    const rigpose::Rigid sway   = swayOf(s, b);
    const glm::vec3      waist  = rigpose::apply(sway, b.waist + down);
    const glm::vec3      held   = waist + chestTurn(s) * (p - b.waist);
    const glm::vec3      middle = rigpose::apply(sway, b.pelvis + down) + glm::vec3{0.f, 0.f, rollMiddle * b.hips};
    if (s.roll <= 0.f || s.roll >= 1.f)
    {
        return held;
    }
    const RollShape r = rollShape(s.roll);
    return rigpose::apply(tumbleOf(s, rollTurn(s, r), middle, b.sole + r.middle * b.hips), held);
}

} // namespace qvr::agstance
