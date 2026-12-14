// vr_lighter_fx.hpp -- the pocket lighter's flame. No entry in the general heat-source list.
#pragma once

#include <glm/vec3.hpp>

namespace qvr::lighterfx
{
// Once per seat after posing the hands. False when the local flame went out.
[[nodiscard]] bool update(int hand, const glm::vec3& wick, const glm::vec3& up);
void               clear();
// Another player's lit lighter, once per visible player. Only the owner decides if it goes out.
void remote(int player, const glm::vec3& wick, const glm::vec3& up);
void drawOpaque();
void drawTranslucent();
} // namespace qvr::lighterfx
