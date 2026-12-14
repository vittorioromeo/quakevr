// vr_dynamite_shape.hpp -- the game and the client share the resting centreline, in the prop's model space.

#pragma once

#include <glm/vec3.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::dynamite
{

inline constexpr int   segments   = 12;
inline constexpr float fuseLength = 3.6f;
// Equal steps of 0.3 units, curling from straight up towards +X and over at the end.
// clang-format off
inline constexpr glm::vec3 centreline[segments + 1]{
    {0.00000f, 0.f, 4.50000f},
    {0.00015f, 0.f, 4.80000f},
    {0.00315f, 0.f, 5.09999f},
    {0.01505f, 0.f, 5.39975f},
    {0.04452f, 0.f, 5.69830f},
    {0.10233f, 0.f, 5.99267f},
    {0.20050f, 0.f, 6.27616f},
    {0.35045f, 0.f, 6.53600f},
    {0.55934f, 0.f, 6.75132f},
    {0.82392f, 0.f, 6.89274f},
    {1.12202f, 0.f, 6.92645f},
    {1.40486f, 0.f, 6.82645f},
    {1.59790f, 0.f, 6.59681f}};
// clang-format on

[[nodiscard]] inline glm::vec3 tipLocal(float remaining)
{
    const float t = za::clamp(remaining, 0.f, 1.f) * segments;
    const int   i = za::min(static_cast<int>(t), segments - 1);
    return centreline[i] + (centreline[i + 1] - centreline[i]) * (t - i);
}

} // namespace qvr::dynamite
