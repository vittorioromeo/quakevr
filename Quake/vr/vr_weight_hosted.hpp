#pragma once
#include <glm/vec3.hpp>
namespace qvr::weight
{
struct Load;
struct Host
{
    float (&mass)(int entity, const char* modelName);
    glm::vec3 (&skeweredGibs)(int seat, int hand);
    void (&printWeightTable)(const Load (&held)[2]);
};
} // namespace qvr::weight
