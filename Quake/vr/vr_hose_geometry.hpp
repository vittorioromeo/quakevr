#pragma once
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include "Zancle/Math/Clamp.hpp"
namespace qvr::adtank
{
inline void closestSegments(const glm::vec3& p0, const glm::vec3& p1, const glm::vec3& q0, const glm::vec3& q1, float& s, float& t)
{
    const glm::vec3 d1 = p1 - p0, d2 = q1 - q0, r = p0 - q0;
    const float     a = glm::dot(d1, d1), e = glm::dot(d2, d2), f = glm::dot(d2, r);
    if (a <= 1e-8f && e <= 1e-8f)
    {
        s = t = 0.f;
        return;
    }
    if (a <= 1e-8f)
    {
        s = 0.f;
        t = za::clamp(f / e, 0.f, 1.f);
        return;
    }
    const float c = glm::dot(d1, r);
    if (e <= 1e-8f)
    {
        t = 0.f;
        s = za::clamp(-c / a, 0.f, 1.f);
        return;
    }
    const float b = glm::dot(d1, d2), denom = a * e - b * b;
    s = denom > 1e-8f ? za::clamp((b * f - c * e) / denom, 0.f, 1.f) : 0.f;
    t = (b * s + f) / e;
    if (t < 0.f)
    {
        t = 0.f;
        s = za::clamp(-c / a, 0.f, 1.f);
    }
    else if (t > 1.f)
    {
        t = 1.f;
        s = za::clamp((b - c) / a, 0.f, 1.f);
    }
}
} // namespace qvr::adtank
