#pragma once
#include <glm/vec3.hpp>
namespace qvr::setup
{
struct Button
{
    const char* target; // borrowed during the visit
    glm::vec3   lo, hi, dir;
    float       clearance;
};
void visitButtons(void* context, void (*visit)(void*, const Button&));
} // namespace qvr::setup
