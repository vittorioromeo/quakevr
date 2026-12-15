#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::view::observations
{
float reach(int seat, int hand);
struct Weapon
{
    int         num, owner;
    const char* model;
    glm::vec3   origin, angles;
};
void weapons(za::FunctionRef<void(const Weapon&)> show);
} // namespace qvr::view::observations
