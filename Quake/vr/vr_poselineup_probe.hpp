#pragma once
#include <glm/vec3.hpp>
namespace qvr::poselineup
{
// Copy the positions for the diagnostic. The client never borrows live edicts.
#ifdef QVR_SERVER_TU
[[nodiscard]] int observeLineup(const char* spawn, glm::vec3 (&now)[24], int& weaponsHeld);
#endif
} // namespace qvr::poselineup
