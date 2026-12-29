#pragma once

#include "game_types.h"
#include <glm/geometric.hpp>

namespace qc
{
// The two secondary rays are always 16 units either side of the beam.
inline glm::vec3 beamSide (glm::vec3 delta)
{
	const glm::vec3 side (-delta.y, delta.x, 0.f);
	const float length = glm::length (side);
	if (length > 0.f)
		return side * (16.f / length);
	return glm::vec3 (delta.z != 0.f ? 16.f : 0.f, 0.f, 0.f);
}

void grazeBeam (glm::vec3 from, glm::vec3 to, game::Ent shooter, const int* hits, int count);
} // namespace qc
