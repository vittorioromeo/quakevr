#pragma once
#include <glm/vec3.hpp>
namespace qvr::agshotmeasure
{
struct Observation
{
    glm::vec3 turn{}, offset{}, forward{};
    bool      moved{}, rotated{}, drawn{};
};
Observation observed(int num, int prop);
} // namespace qvr::agshotmeasure
