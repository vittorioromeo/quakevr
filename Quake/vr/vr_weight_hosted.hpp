#pragma once
#include <glm/vec3.hpp>
namespace qvr::weight
{
float     hostedMass(int entity, const char* modelName);
glm::vec3 skeweredGibs(int seat, int hand);
} // namespace qvr::weight
