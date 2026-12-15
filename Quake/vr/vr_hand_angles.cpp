// Quake angle conversions used by both motion simulation and the view.
#include "vr_hand_angles.hpp"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include "mathlib.h"
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"

namespace qvr::hands
{
glm::vec3 forward(const glm::vec3& angles)
{
    glm::vec3 fwd, right, up;
    angleVectors(angles, fwd, right, up);
    return fwd;
}

void angleVectors(const glm::vec3& angles, glm::vec3& fwd, glm::vec3& right, glm::vec3& up)
{
    vec3_t in{angles.x, angles.y, angles.z}, f, r, u;
    AngleVectors(in, f, r, u);
    fwd   = {f[0], f[1], f[2]};
    right = {r[0], r[1], r[2]};
    up    = {u[0], u[1], u[2]};
}

glm::vec3 anglesFromVectors(const glm::vec3& fwd, const glm::vec3& up)
{
    const float pitch = glm::degrees(za::asin(za::clamp(-fwd.z, -1.f, 1.f)));
    const float yaw   = glm::degrees(za::atan2(fwd.y, fwd.x));

    glm::vec3 f0, r0, u0;
    angleVectors({pitch, yaw, 0.f}, f0, r0, u0);
    const float roll = glm::degrees(za::atan2(glm::dot(up, r0), glm::dot(up, u0)));

    return {pitch, yaw, roll};
}

glm::vec3 rotateYaw(const glm::vec3& v, float degrees)
{
    const float r = glm::radians(degrees);
    const float c = za::cos(r);
    const float s = za::sin(r);
    return {v.x * c - v.y * s, v.x * s + v.y * c, v.z};
}
glm::vec3 redirect(const glm::vec3& v, const glm::vec3& angles)
{
    glm::vec3 fwd, right, up;
    angleVectors(angles, fwd, right, up);
    return fwd * v.x + right * v.y + up * v.z;
}

// Quake angles' axes (forward, left, up).
glm::mat3 basisOf(const glm::vec3& angles)
{
    glm::vec3 f, r, u;
    angleVectors(angles, f, r, u);
    return glm::mat3{f, -r, u};
}

} // namespace qvr::hands
