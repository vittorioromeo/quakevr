// vr_backend_place.hpp -- the backends' own pose helpers (bs3headers: out of vr_backend.hpp, whose ~190 files parsed
// and instantiated them, ~12 ms each, for the five backend files that call them).

#pragma once

#include "Zancle/Math/Atan2.hpp"

#include <glm/vec3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>

#include "vr_backend.hpp"

namespace qvr
{

// The runtime's panel (Backend::acquirePanelImage): 1.6 m wide, 1.4 m in front of where the head faced when it
// appeared, upright, at the head's height.
constexpr float runtimePanelWidth    = 1.6f;
constexpr float runtimePanelDistance = 1.4f;

[[nodiscard]] inline Pose placeRuntimePanel(const Pose& head)
{
    glm::vec3 fwd = head.orientation * glm::vec3{0.f, 0.f, -1.f}; // the head's forward, flattened
    fwd.y         = 0.f;
    fwd           = glm::dot(fwd, fwd) < 1e-6f ? glm::vec3{0.f, 0.f, -1.f} : glm::normalize(fwd);
    Pose p;
    p.position    = head.position + fwd * runtimePanelDistance;
    p.position.y  = head.position.y;
    p.orientation = glm::angleAxis(za::atan2(-fwd.x, -fwd.z), glm::vec3{0.f, 1.f, 0.f});
    p.valid       = true;
    return p;
}

// The legacy controller pose: the controller pose the released offsets were tuned for (OpenVR's raw pose, at the
// controller's front) is the runtime's grip pose moved and turned: raw = grip * (T(offset) R)^-1, so the grip is
// T(offset) R in the raw pose's frame (metres). Touch (Quest) and Index controllers; `side` 0 left, 1 right.
// (GripInRaw: vr_backend.hpp)
[[nodiscard]] inline GripInRaw legacyGripInRaw(bool touch, int side)
{
    const float     s   = side == 0 ? 1.f : -1.f;
    const glm::vec3 xyz = touch ? glm::vec3{20.6f, 0.f, 0.f} : glm::vec3{15.392f, -2.071f * s, 0.303f * s}; // degrees
    GripInRaw       g;
    g.offset = touch ? glm::vec3{0.007f * s, -0.00182941f, 0.1019482f} : glm::vec3{0.f, -0.015f, 0.13f};
    g.turn   = glm::angleAxis(glm::radians(xyz.x), glm::vec3{1.f, 0.f, 0.f}) *
               glm::angleAxis(glm::radians(xyz.y), glm::vec3{0.f, 1.f, 0.f}) *
               glm::angleAxis(glm::radians(xyz.z), glm::vec3{0.f, 0.f, 1.f});
    return g;
}

} // namespace qvr
