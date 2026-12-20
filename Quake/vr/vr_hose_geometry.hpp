#pragma once
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Math/MinMax.hpp"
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

// Shared network representation of a loose hose. The endpoints are the model
// sockets, not the prop centres. A single floor probe bounds the slack.
inline constexpr int   hoseNodes   = 22;
inline constexpr float hoseRadiusM = 0.011f;
template <class Trace>
inline void tether(glm::vec3* points, const glm::vec3& outlet, const glm::vec3& inlet, float length, float radius, Trace trace)
{
    const auto delta = inlet - outlet;
    float      sag   = 0.5f * za::sqrt(za::max(0.f, length * length - glm::dot(delta, delta)));
    if (sag > 0.f)
    {
        const auto mid   = (outlet + inlet) * 0.5f;
        const auto floor = trace(mid, mid - glm::vec3{0.f, 0.f, sag + radius});
        sag              = floor.startsolid ? 0.f : za::max(0.f, (sag + radius) * floor.fraction - radius);
    }
    for (int i = 0; i < hoseNodes; ++i)
    {
        const float u = static_cast<float>(i) / (hoseNodes - 1);
        points[i]     = outlet + delta * u;
        points[i].z -= 4.f * u * (1.f - u) * sag;
    }
}

inline int crossLine(const glm::vec3* points, const glm::vec3& a, const glm::vec3& b, float radius, glm::vec3& at, float& share)
{
    float best   = radius * radius;
    int   result = -1;
    for (int i = 0; i < hoseNodes - 1; ++i)
    {
        float s, t;
        closestSegments(a, b, points[i], points[i + 1], s, t);
        const auto  point = points[i] + (points[i + 1] - points[i]) * t;
        const auto  gap   = a + (b - a) * s - point;
        const float d     = glm::dot(gap, gap);
        if (d < best)
        {
            best   = d;
            result = 1;
            at     = point;
            share  = (static_cast<float>(i) + t) / (hoseNodes - 1);
        }
    }
    return result;
}
} // namespace qvr::adtank
