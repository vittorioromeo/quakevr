#pragma once
#include <glm/vec3.hpp>
namespace qvr::ragtool
{
void registerOverlay();
bool cameraFocus(int seat, glm::vec3& focus);
void moveGoal(const glm::vec3& delta);
void cycleBehaviour();
void cycleModel();
void showSubject(float scale);
bool owns(int seat);
} // namespace qvr::ragtool
