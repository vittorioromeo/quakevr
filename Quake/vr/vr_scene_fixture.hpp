// Server operations used by scripted client scene checks.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::fixture
{
void               launchPlayer(int seat, float up);
[[nodiscard]] int  nearestMonster(int seat, bool alive, glm::vec3& at);
void               damageFlash(int seat, int amount);
[[nodiscard]] bool inSolid(const glm::vec3& at);
} // namespace qvr::fixture
