// Shared movement bounds for prediction replay and server simulation.
#include "vr_move_limits.hpp"
#include "vr_units.hpp"
#include "Zancle/Base/IsFinite.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include <glm/geometric.hpp>
namespace qvr::moveguard
{
namespace
{
[[nodiscard]] bool finite(const glm::vec3& v)
{
    return ZA_ISFINITE(v.x) && ZA_ISFINITE(v.y) && ZA_ISFINITE(v.z);
}

} // namespace
float unitsPerMetre(float worldScale)
{
    return units::perMetre * za::max(ZA_ISFINITE(worldScale) ? worldScale : 0.f, scaleFloor);
}

glm::vec3 within(const glm::vec3& v, float most, int& held)
{
    if (!finite(v))
    {
        held++;
        return glm::vec3{0.f};
    }
    const float len = glm::length(v);
    if (len <= most)
    {
        return v;
    }
    held++;
    return v * (most / len);
}

float within(float v, float most, int& held)
{
    if (!ZA_ISFINITE(v))
    {
        held++;
        return 0.f;
    }
    if (za::abs(v) <= most)
    {
        return v;
    }
    held++;
    return v < 0.f ? -most : most;
}

glm::vec3 relative(const glm::vec3& p, const glm::vec3& origin, float upm)
{
    int held = 0;
    return p == glm::vec3{0.f} ? p - origin : within(p - origin, reachMetres * upm, held);
}

glm::vec3 speed(const glm::vec3& v)
{
    int held = 0;
    return within(v, speedMost, held);
}

bool budget(float& walkLeft, float v[3], double dt, float upm)
{
    if (!(dt > 0.0))
    {
        return false;
    }
    const float burst = walkBurst * upm;
    walkLeft          = walkLeft < 0.f ? burst : za::min(burst, walkLeft + walkMost * upm * static_cast<float>(dt));
    if (!ZA_ISFINITE(v[0]) || !ZA_ISFINITE(v[1]))
    {
        v[0] = v[1] = 0.f;
        return true;
    }
    const float wanted = za::sqrt(v[0] * v[0] + v[1] * v[1]) * static_cast<float>(dt); // (units this move)
    if (wanted <= walkLeft)
    {
        walkLeft -= wanted;
        return false;
    }
    const float k = walkLeft / wanted;
    v[0] *= k;
    v[1] *= k;
    walkLeft = 0.f;
    return true;
}

} // namespace qvr::moveguard
