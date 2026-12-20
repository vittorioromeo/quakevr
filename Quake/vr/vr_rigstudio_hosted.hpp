#pragma once
#include <glm/vec3.hpp>
namespace qvr::rigstudio
{
#ifdef QVR_SERVER_TU
bool readStrikeTiming(int subject, float (&times)[4]);
void readSubjectPlacement(int subject, glm::vec3& origin, float& yaw);
#endif

} // namespace qvr::rigstudio
