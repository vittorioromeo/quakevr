#pragma once
#include <glm/vec3.hpp>
namespace qvr::rigstudio
{
bool readStrikeTiming(int subject, float (&times)[4]);
void readSubjectPlacement(int subject, glm::vec3& origin, float& yaw);
} // namespace qvr::rigstudio
