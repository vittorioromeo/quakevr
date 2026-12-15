#include "vr_selfshot.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "q_limits.h"
#include "vr_geom_closest.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
namespace qvr::selfshot
{

namespace
{
// The distance from p to the capsule's axis, less its radius (and the swept sphere's): <= 0 inside.
[[nodiscard]] float gap(const Capsule& c, const glm::vec3& p, float radius)
{
    return glm::length(p - geom::closestOnSegment(p, c.a, c.b)) - c.r - radius;
}

} // namespace

bool segment(const Capsules& caps, const glm::vec3& a, const glm::vec3& b, float radius, int skip, Hit& out)
{
    bool found = false;
    for (const Capsule& c : caps)
    {
        if (skip & (1 << c.part))
        {
            continue;
        }
        // The distance to a convex shape along a line is convex: its least on the segment (a ternary search), then
        // where it first comes within the capsule before there (bisection).
        float t = 0.f;
        if (gap(c, a, radius) > 0.f)
        {
            float lo = 0.f, hi = 1.f;
            for (int i = 0; i < 48; i++)
            {
                const float m1 = lo + (hi - lo) / 3.f, m2 = hi - (hi - lo) / 3.f;
                if (gap(c, a + (b - a) * m1, radius) < gap(c, a + (b - a) * m2, radius))
                {
                    hi = m2;
                }
                else
                {
                    lo = m1;
                }
            }
            const float least = (lo + hi) * 0.5f;
            if (gap(c, a + (b - a) * least, radius) > 0.f)
            {
                continue;
            }
            lo = 0.f;
            hi = least;
            for (int i = 0; i < 32; i++)
            {
                const float mid                                     = (lo + hi) * 0.5f;
                (gap(c, a + (b - a) * mid, radius) > 0.f ? lo : hi) = mid;
            }
            t = hi;
        }
        if (found && t >= out.fraction)
        {
            continue;
        }
        found             = true;
        out.fraction      = t;
        out.at            = a + (b - a) * t;
        const glm::vec3 d = out.at - geom::closestOnSegment(out.at, c.a, c.b);
        const float     l = glm::length(d);
        out.normal = l > 1e-4f ? d / l : (glm::length(b - a) > 1e-4f ? -glm::normalize(b - a) : glm::vec3{0.f, 0.f, 1.f});
        out.part = c.part;
    }
    return found;
}

} // namespace qvr::selfshot
