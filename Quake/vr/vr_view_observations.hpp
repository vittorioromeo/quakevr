#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::view::observations
{
struct Weapon
{
    int         num, owner;
    const char* model;
    glm::vec3   origin, angles;
};
struct Host
{
    float (&reach)(int seat, int hand);
    void (&weapons)(za::FunctionRef<void(const Weapon&)> show);
    void (&grabDebug)(const glm::vec3& eye);
};
} // namespace qvr::view::observations
