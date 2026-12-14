#pragma once

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include "Zancle/Math/MinMax.hpp"

namespace qvr::magholster
{
// Identical return curve for server-owned weapons and locally simulated belt gear.
// The launch point stays fixed while the target follows the player.
inline glm::vec3 flyPoint(const glm::vec3& start, const glm::vec3& home, float t, float unitsPerM)
{
    const float k    = t * t * (3.f - 2.f * t);
    const float lift = za::min(0.5f * unitsPerM, 0.25f * glm::length(home - start));
    return start + (home - start) * k + glm::vec3{0.f, 0.f, 4.f * t * (1.f - t) * lift};
}
} // namespace qvr::magholster
