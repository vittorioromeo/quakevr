#pragma once

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::reloadgeometry
{
inline float openAngle(float degrees)
{
    return za::clamp(degrees, 0.f, 80.f);
}

inline float pullReach(float distance)
{
    return za::max(distance, 0.f);
}
} // namespace qvr::reloadgeometry
