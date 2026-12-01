// vr_geom_closest.hpp -- closest points on segments and triangles, safeNormalize (header only; split from
// vr_geom.hpp by depaudit: the files that use them include this one).

#pragma once

#include "vr_geom.hpp"

#include "Zancle/Math/Clamp.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>

namespace qvr::geom
{

// `v` as a unit vector, or `fallback` when its length is not above `eps`.
[[nodiscard]] inline glm::vec3 safeNormalize(const glm::vec3& v, const glm::vec3& fallback = up, float eps = 1e-5f)
{
    const float len = glm::length(v);
    return len > eps ? v / len : fallback;
}

// The point of segment ab nearest p; `t` (when given) is its parameter along ab. A segment with squared length not
// above `eps` counts as a point at a.
[[nodiscard]] inline glm::vec3 closestOnSegment(
    const glm::vec3& p,
    const glm::vec3& a,
    const glm::vec3& b,
    float*           t   = nullptr,
    float            eps = 1e-6f)
{
    const glm::vec3 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    const float     s    = len2 > eps ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.f;
    if (t != nullptr)
    {
        *t = s;
    }
    return a + ab * s;
}

// The distance from p to segment ab (see closestOnSegment).
[[nodiscard]] inline float segmentDistance(const glm::vec3& p,
                                           const glm::vec3& a,
                                           const glm::vec3& b,
                                           float*           t   = nullptr,
                                           float            eps = 1e-6f)
{
    return glm::length(p - closestOnSegment(p, a, b, t, eps));
}

// The point of segment ab nearest p, leaving out its part within `gap` of `mid` along it (a weapon's line less what its
// hand holds round its grip: the dazzle shield's head clearance). False: nothing of it left.
[[nodiscard]] inline bool closestOnSegmentOutside(
    const glm::vec3& p,
    const glm::vec3& a,
    const glm::vec3& b,
    const glm::vec3& mid,
    float            gap,
    glm::vec3&       out)
{
    const float     len        = glm::length(b - a);
    const glm::vec3 axis       = len > 1e-6f ? (b - a) / len : glm::vec3{1.f, 0.f, 0.f};
    const float     tm         = glm::dot(mid - a, axis);
    bool            any        = false;
    float           best       = 0.f;
    const float     ends[2][2] = {{0.f, tm - gap}, {tm + gap, len}};
    for (const auto& e : ends)
    {
        const float t0 = za::max(0.f, e[0]), t1 = za::min(len, e[1]);
        if (t1 < t0)
        {
            continue;
        }
        const glm::vec3 c = closestOnSegment(p, a + axis * t0, a + axis * t1);
        const float     d = glm::length(p - c);
        if (!any || d < best)
        {
            best = d;
            out  = c;
            any  = true;
        }
    }
    return any;
}

// The distance between segments a0a1 and b0b1 at their closest points (Ericson, Real-Time Collision Detection, 5.1.9),
// and those points' shares along each (`ta`, `tb`: 0..1). The climbable ropes' shots (vr_climbrope.cpp).
[[nodiscard]] inline float segmentsDistance(
    const glm::vec3& a0,
    const glm::vec3& a1,
    const glm::vec3& b0,
    const glm::vec3& b1,
    float&           ta,
    float&           tb)
{
    const glm::vec3 d1 = a1 - a0, d2 = b1 - b0, r = a0 - b0;
    const float     a = glm::dot(d1, d1), e = glm::dot(d2, d2), f = glm::dot(d2, r);
    float           s = 0.f, t = 0.f;
    if (a <= 1e-6f && e <= 1e-6f)
    {
        ta = tb = 0.f;
        return glm::length(r);
    }
    if (a <= 1e-6f)
    {
        t = za::clamp(f / e, 0.f, 1.f);
    }
    else
    {
        const float c = glm::dot(d1, r);
        if (e <= 1e-6f)
        {
            s = za::clamp(-c / a, 0.f, 1.f);
        }
        else
        {
            const float b = glm::dot(d1, d2), denom = a * e - b * b;
            s = denom > 1e-6f ? za::clamp((b * f - c * e) / denom, 0.f, 1.f) : 0.f;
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
    }
    ta = s;
    tb = t;
    return glm::length((a0 + d1 * s) - (b0 + d2 * t));
}

// The point of triangle abc nearest p (Ericson, Real-Time Collision Detection, 5.1.5), and, when `bary` is given, its
// barycentric weights for a, b and c. The point is computed per region exactly as the copies it replaced did (a corner
// is returned as that corner, not rebuilt from the weights), so their results are unchanged bit for bit.
[[nodiscard]] inline glm::vec3 closestOnTriangle(
    const glm::vec3& p,
    const glm::vec3& a,
    const glm::vec3& b,
    const glm::vec3& c,
    glm::vec3*       bary = nullptr)
{
    const glm::vec3 ab = b - a, ac = c - a, ap = p - a;
    const float     d1 = glm::dot(ab, ap), d2 = glm::dot(ac, ap);
    if (d1 <= 0.f && d2 <= 0.f)
    {
        if (bary != nullptr)
        {
            *bary = {1.f, 0.f, 0.f};
        }
        return a;
    }
    const glm::vec3 bp = p - b;
    const float     d3 = glm::dot(ab, bp), d4 = glm::dot(ac, bp);
    if (d3 >= 0.f && d4 <= d3)
    {
        if (bary != nullptr)
        {
            *bary = {0.f, 1.f, 0.f};
        }
        return b;
    }
    const float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.f && d1 >= 0.f && d3 <= 0.f)
    {
        const float v = d1 / (d1 - d3);
        if (bary != nullptr)
        {
            *bary = {1.f - v, v, 0.f};
        }
        return a + ab * v;
    }
    const glm::vec3 cp = p - c;
    const float     d5 = glm::dot(ab, cp), d6 = glm::dot(ac, cp);
    if (d6 >= 0.f && d5 <= d6)
    {
        if (bary != nullptr)
        {
            *bary = {0.f, 0.f, 1.f};
        }
        return c;
    }
    const float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.f && d2 >= 0.f && d6 <= 0.f)
    {
        const float w = d2 / (d2 - d6);
        if (bary != nullptr)
        {
            *bary = {1.f - w, 0.f, w};
        }
        return a + ac * w;
    }
    const float va = d3 * d6 - d5 * d4;
    if (va <= 0.f && (d4 - d3) >= 0.f && (d5 - d6) >= 0.f)
    {
        const float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        if (bary != nullptr)
        {
            *bary = {0.f, 1.f - w, w};
        }
        return b + (c - b) * w;
    }
    const float denom = 1.f / (va + vb + vc);
    const float v = vb * denom, w = vc * denom;
    if (bary != nullptr)
    {
        *bary = {1.f - v - w, v, w};
    }
    return a + ab * v + ac * w;
}

} // namespace qvr::geom
