// Server operations used by scripted client scene checks.
#pragma once
#ifdef QVR_CLIENT_TU
    #error "Scene checks use the local studio world"
#endif
#include <glm/vec3.hpp>
namespace qvr::fixture
{
void              launchPlayer(int seat, float up);
[[nodiscard]] int nearestMonster(int seat, bool alive, glm::vec3& at);
void              damageFlash(int seat, int amount);
} // namespace qvr::fixture
