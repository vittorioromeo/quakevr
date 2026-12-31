#pragma once
#include <glm/vec3.hpp>

// Model-space geometry shared by live pickups and the toolgun's draw-only preview.
namespace qvr::pickup
{
struct Box
{
    glm::vec3 centre, half;
    float     lift;
};

inline Box box(const glm::vec3& lo, const glm::vec3& hi, float scale)
{
    const glm::vec3 half = (hi - lo) * (0.5f * scale);
    return {(lo + hi) * 0.5f, half, lo.z + half.z + 0.25f};
}

inline float objectLift(float bottom, float top, float height)
{
    return height > 0.f ? height - (bottom + top) * 0.5f : 0.25f - bottom;
}
} // namespace qvr::pickup
