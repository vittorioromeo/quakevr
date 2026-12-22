#pragma once
#include <glm/vec3.hpp>
namespace qvr
{
struct Tunable;
}
namespace qvr::flatplay
{
struct SwingTimes
{
    float wind, top, strike, dwell, back;
};

// The overhead swing's numbers: a held weapon's or a prop's (vr_flat_swing_*), or V's overhand blow with an empty hand
// (vr_flat_overhand_*; flatmelee4, his words 2026-11-25): the same path (overheadSwing), each its own tunables.
struct SwingSet
{
    const Tunable &wind, &top, &strike, &dwell, &back;
    const Tunable &raiseUp, &raiseFwd, &raiseOut, &raisePitch, &raiseYaw, &raiseRoll;
    const Tunable &endPitch, &endDown, &endFwd, &endOut, &endYaw, &endRoll;
};
extern const SwingSet      weaponSwing;
[[nodiscard]] SwingTimes   swingTimes(const SwingSet& set, float extraTop = 0.f);
[[nodiscard]] float        motionSlide(double t, double start, float len);
inline constexpr glm::vec3 anchorFromShoulder{2.5f, -3.f, 12.f};
inline constexpr float     lookMost = 85.f; // a look straight down, for the arm's move out
[[nodiscard]] float        poseNum(const Tunable& c);
// The share of the way left that an exponential approach at rate `k` (per second) goes in `dt`; dt 0 or less: all of it.
[[nodiscard]] float     ease(float k, float dt);
[[nodiscard]] glm::vec3 dualProneMove(int h);
[[nodiscard]] float     gunOutAt(float pitch, float crouched, float prone);
glm::vec3               gunBase(float pitch, float deep, float prone);
glm::vec3               emptyOffset(float side, float reach, bool otherHolds, float letGo);
struct RopeChop
{
    glm::vec3 top, end;
};
struct Swing
{
    const SwingSet& set;
    SwingTimes      times;
    double          elapsed;
    bool            follow;
    float           lunge{};
    bool            twoFist{};
    const RopeChop* chop{};
};
// A single hand's basis for the duration of a pose calculation. All distances in world units.
struct HandFrame
{
    int              h;
    float            span;
    const glm::vec3 &root, &eye, &fwd, &right, &up;

    [[nodiscard]] glm::vec3 swing(const Swing& action, const glm::vec3& rest, const glm::vec3& at, glm::vec3& turn) const;
    void guard(glm::vec3& pos, glm::vec3& rot, float share, float reverse, const glm::vec3* tip, float yaw) const;
};
[[nodiscard]] glm::vec3 turnedHand(const glm::vec3& rot, const glm::vec3& turn, float side);
[[nodiscard]] glm::vec3 blendAngles(const glm::vec3& a, const glm::vec3& b, float k);

[[nodiscard]] glm::vec3 aimForSlot(const glm::vec3& aim, int h, int slot);
} // namespace qvr::flatplay
