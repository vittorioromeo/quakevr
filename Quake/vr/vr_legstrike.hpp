#pragma once

// vr_legstrike.hpp -- the kicks, sweeps and stomps in the movement of a tracked leg. It knows no engine state:
// vr_slimelegs.cpp feeds it the live legs, vr_legstrike_replay.cpp the recorded ones.

#include <glm/vec3.hpp>

#include "vr_game_values.hpp"

namespace qvr::legstrike
{

// Half of the reference leg's 86 cm: every length here is the ankle's way from its neutral place, on that leg.
inline constexpr float boneLength = 0.43f;

struct Settings
{
    float speed{};       // the slowest kick, m/s
    float fullSpeed{};   // the speed of full power
    float reach{};       // how far out a strike starts
    float sweepHeight{}; // up to this far above the standing foot a sideways strike is a sweep
};

// One update of one leg. The directions are in the tracking room (forward, left, up): stick movement and turns add
// no velocity.
struct Sample
{
    glm::vec3 thigh{}, shin{};
    float     standing{}; // the other ankle's height, as `Foot::at`
    float     drop{};     // how much lower the headset is than standing, m
    float     dt{};       // since the last update, by the sender's clock where it has one
    double    now{};
    float     toHead{};   // the yaw from the room to the headset, degrees
    float     clock{1.f}; // the game's time scale
    bool      allowed{};
    bool      thighs{}; // the thigh is measured (else guessed from the shin)
};

struct Foot
{
    glm::vec3 at{}, velocity{};
    bool      armed{};    // rested since its last strike
    bool      swinging{}; // a strike is building up
    bool      wide{};     // its path goes sideways, not straight out
    float     top{};      // the highest since the rest, over the standing foot
    float     fallSpeed{};

    double    quiet{-1.}, fastAt{}, fallAt{};
    float     knee{}; // the highest the knee was since the rest
    float     fast{}, fastLateral{}, elapsed{};
    glm::vec3 fastVelocity{}, fall{};
};

// In the headset's frame.
struct Strike
{
    StrikeImpulse kind{};
    glm::vec3     at{}, lead{}, velocity{}; // lead: from there to where a kick lands
    float         speed{}, power{}, lateral{}, height{};
};

[[nodiscard]] glm::vec3 ankle(const glm::vec3& thigh, const glm::vec3& shin);
// Without a thigh sensor: a straight leg, or a knee forward (where the calf faces) of a tucked heel.
[[nodiscard]] glm::vec3 guessedThigh(const glm::vec3& shin, const glm::vec3& calfForward);
[[nodiscard]] glm::vec3 turned(const glm::vec3& v, float yaw);

// True once a strike, `out`, as the foot gets to its target.
[[nodiscard]] bool feed(Foot& foot, const Sample& in, const Settings& settings, Strike& out);

} // namespace qvr::legstrike
