#pragma once
#include "cvar_type.h"
#include "cvars/vr_cvars_climb.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Abs.hpp"
#include "vr_units.hpp"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
namespace qvr::climb::stats
{
constexpr int mantleStatBit    = 1 << 30; // STAT_QVR_CLIMB: mantling now (bits 0-29 the holds')
constexpr int supportSerialBit = 32;      // (climbmomentum) a hold's 6-bit serial's top bit there: taken by a push
constexpr int slideStatBit = static_cast<int>(1u << 31); // (flatfb1124b) and sliding down a rope or pole (flatSliding)

constexpr float           yawSteps            = 256.f; // the holds' ways out in the stats: a byte of yaw each
constexpr float           statScale           = 8.f;   // hold coordinates in the stats: eighths of a unit
constexpr float           ropeUnderBelow      = -0.5f;
constexpr float           flatMonkeyAcrossCos = 0.8f;
[[nodiscard]] inline bool debug()
{
    return vr_climb_debug.value != 0.f;
}

inline const char* handName(int h)
{
    return h ? "main" : "off";
}

[[nodiscard]] inline bool flatMonkeyAcross(const glm::vec3& fwd, glm::vec3 along)
{
    along.z = 0.f;
    return glm::length(along) > 1e-3f && za::abs(glm::dot(glm::normalize(along), fwd)) < flatMonkeyAcrossCos;
}

constexpr float pinInTime  = 0.06f; // seconds the drawn hand takes to settle on its hold (or glide to a new one),
constexpr float pinInMax   = 0.2f;  // at most, for a hold further than
constexpr float pinInSpeed = 2.f;   // m/s allows (a lenient grab's far hold: no pop)
[[nodiscard]] inline float easeTime(float dist)
{
    return za::clamp(dist / (pinInSpeed * units::metresToUnits()), pinInTime, pinInMax);
}

void tryHoldCommand(int seat);
void probeCommand(int seat);
void registerViewCommands();
} // namespace qvr::climb::stats
