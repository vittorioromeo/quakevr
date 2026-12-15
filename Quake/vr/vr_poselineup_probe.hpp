#pragma once
#include <glm/vec3.hpp>
namespace qvr::poselineup
{
// Copy the positions for the diagnostic. The client never borrows live edicts.
[[nodiscard]] int observeLineup(const char* spawn, glm::vec3 (&now)[24], int& weaponsHeld);
} // namespace qvr::poselineup
