#pragma once
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
namespace qvr::blood
{
// svc_damage alone may lack a direction. The paired QVR_SVC_DAMAGEFROM
// positively identifies self, owned and world damage even during interpolation.
[[nodiscard]] inline bool neutralSource(const float* from, const glm::vec3& delta)
{
    return !from || glm::dot(delta, delta) < 24.f * 24.f || (from[0] == 0.f && from[1] == 0.f && from[2] == 0.f);
}
} // namespace qvr::blood
