#pragma once
#include "vr_ledges.hpp"
namespace qvr::ledges
{
struct Mover
{
    const qmodel_t* model;
    glm::vec3       origin;
};
struct Fixture
{
    void (&collectMovers)(za::Vector<Mover>& out);
    void (&collectProps)(const glm::vec3& eye, float range, Map& props, za::Vector<int>& nums);
};
} // namespace qvr::ledges
