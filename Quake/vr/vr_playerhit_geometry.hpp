#pragma once
#include "vr_playerhit.hpp"
namespace qvr::selfcollide
{
struct FlameTouch;
}
namespace qvr::playerhit
{
// First fraction along a..b where the centre of a shot meets a capsule grown by the shot radius.
// Negative for a miss, zero for a start inside, including a stationary shot.
[[nodiscard]] float capsuleFraction(const glm::vec3& a, const glm::vec3& b, const glm::vec3& lo, const glm::vec3& hi, float radius);

// Fixture hand -1 uses off/main bits. A held flame uses holding/other bits.
selfcollide::FlameTouch flameContact(
    const Pose&      pose,
    const glm::vec3& origin,
    const glm::vec3& a,
    const glm::vec3& b,
    float            radius,
    int              hand,
    unsigned         mask);
inline constexpr float armRadius = 0.055f, legRadius = 0.07f;
bool drawnBody(int num, const Pose& p, const glm::vec3& origin, avatar::Skeleton& k, glm::vec3& shift);
void applyTolerance(Shape& shape);
void onSkeleton(const avatar::Skeleton& k, const glm::vec3& shift, const Pose& pose, const glm::vec3& origin, Shape& out);
} // namespace qvr::playerhit
