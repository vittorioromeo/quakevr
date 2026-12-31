#pragma once
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::physicsview
{
float scale(int num);
bool  heldVertices(int hand, const qmodel_s* model, za::FunctionRef<void(glm::vec3)> emit);
struct Head
{
    bool      valid{};
    glm::vec3 head{}, headAngles{}, forward{}, right{};
};
Head head();
} // namespace qvr::physicsview
