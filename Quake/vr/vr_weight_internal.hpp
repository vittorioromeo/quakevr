#pragma once

// Spring integration and diagnostic inputs.
#include "vr_weight.hpp"
#include <glm/gtc/quaternion.hpp>

namespace qvr::weight::detail
{

inline constexpr float gunGirth = 0.06f; // m

inline constexpr float gunBore = 0.08f; // m

inline constexpr float gunRollRadius2 = gunGirth * gunGirth + gunBore * gunBore; // m^2: its inertia about the forearm, per kg

inline constexpr float sagShare = 0.3f; // of gravity's pull at arm's length (vr_weight_spring_sag 1)

struct Body
{
    bool        active{false};
    glm::vec3   x{0.f}, v{0.f}; // the grip: metres, m/s (body frame)
    glm::quat   q{1.f, 0.f, 0.f, 0.f};
    glm::vec3   w{0.f}; // rad/s (body frame)
    bool        targetValid{false};
    glm::vec3   xt{0.f}; // last frame's target
    glm::quat   qt{1.f, 0.f, 0.f, 0.f};
    Offset      off;
    const char* model{nullptr}; // what it holds (another: taken afresh)
    int         entity{0};
    float       carriedMass{0.f}; // kg: the prop's it carries, the stamina's in it (0: none; kept while `loose`)
    bool        loose{false};     // that prop has left the hand, which is still on its way back to its controller
    double jumpUntil{-1.0}; // vr_gametime: put back in the hand, the move says so until then (dropBits: the melee's jump)
    double kickAt{-1.0};   // vr_gametime: a heavy one-handed shot's kick (heavy handling: the slower recovery after it)
    float  kickShare{0.f}; // and its share (heft x the hand's share alone)
};

void printWeightTable(const Load (&held)[2]);

// Heavy handling: the wrist's stiffness and damping on what hand holds, times these (1: as light), from its one-handed
// struggle and a recovering kick (Load::struggle, Load::kick).
void heavyWrist(const Load& l, float& stiffness, float& damping);

[[nodiscard]] glm::quat quatFromAngles(const glm::vec3& angles);
[[nodiscard]] Tuning    weaponTuning(int slot);
[[nodiscard]] Tuning    propTuning(int slot);
void                    rodLoad(Load& l, float mass, float balance, float length, float radius);
void                    gunLoad(Load& l, float mass, float balance, float length);
[[nodiscard]] bool      putBack(const Body& b, const glm::vec3& xt, const glm::quat& qt, float snapCm);
[[nodiscard]] bool      step(
    Body&            b,
    const Load&      l,
    float            m,
    const glm::vec3& xt0,
    const glm::vec3& xt,
    const glm::quat& qt0,
    const glm::quat& qt,
    float            dt,
    float            sag);
[[nodiscard]] glm::vec3 rotationVector(glm::quat q);
[[nodiscard]] glm::vec3 anglesFromQuat(const glm::quat& q);

} // namespace qvr::weight::detail
