#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"

namespace qvr::teleportfixture
{
struct Trigger
{
    glm::vec3 mins, maxs;
    int       index;
    bool      teleporter;
    char      name[64];
};
struct Fixture
{
    void (&triggers)(za::Vector<Trigger>& out);
    void (&place)(int seat, const glm::vec3& at, float yaw, bool touch);
};
} // namespace qvr::teleportfixture
