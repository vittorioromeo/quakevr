#include "vr_selfshot.hpp"
#include "vr_playerhit_geometry.hpp"
#include "vr_geom_closest.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

namespace qvr::selfshot
{

bool segment(const Capsules& caps, const glm::vec3& a, const glm::vec3& b, float radius, int skip, Hit& out)
{
    bool found = false;
    for (const Capsule& c : caps)
    {
        if (skip & (1 << c.part))
        {
            continue;
        }
        const float t = playerhit::capsuleFraction(a, b, c.a, c.b, c.r + radius);
        if (t < 0.f || (found && t >= out.fraction))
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
