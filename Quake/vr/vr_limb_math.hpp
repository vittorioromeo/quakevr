#pragma once
#include "vr_rigpose.hpp"
namespace qvr::limbmath
{
[[nodiscard]] inline glm::vec3 norm(const glm::vec3& v, const glm::vec3& fallback)
{
    const float l = glm::length(v);
    return l > 1e-5f ? v / l : fallback;
}
[[nodiscard]] inline rigpose::Rigid compose(const rigpose::Rigid& a, const rigpose::Rigid& b)
{
    rigpose::Rigid r;
    r.rot = glm::normalize(a.rot * b.rot);
    r.pos = a.rot * b.pos + a.pos;
    return r;
}
[[nodiscard]] inline rigpose::Rigid inverse(const rigpose::Rigid& a)
{
    rigpose::Rigid r;
    r.rot = glm::inverse(a.rot);
    r.pos = -(r.rot * a.pos);
    return r;
}
// The knee's way across the hip-to-ankle line (u): towards `pole`, else forward.
[[nodiscard]] inline glm::vec3 kneeWay(const glm::vec3& u, const glm::vec3& towards)
{
    glm::vec3 v = towards - u * glm::dot(towards, u);
    if (glm::length(v) < 0.3f)
    {
        v = glm::vec3{1.f, 0.f, 0.f} - u * u.x;
    }
    return norm(v, glm::vec3{1.f, 0.f, 0.f});
}

} // namespace qvr::limbmath
