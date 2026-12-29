// Client creation events. A fresh stream per burst keeps unrelated effects independent.
#pragma once
#include "vr_particles.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include <glm/vec3.hpp>

namespace qvr::particles
{
// Same presets and legacy particle fallback for server events and locally inferred ones.
void burst(const glm::vec3& origin, const glm::vec3& direction, Preset preset, int count, za::U32 seed);
} // namespace qvr::particles
