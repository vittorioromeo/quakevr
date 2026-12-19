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

// Only the mock strike diagnostic samples the local view.
struct StrikeHand
{
    glm::vec3 pos, point, tracked, wall;
};
bool strikeHand(StrikeHand& out);
} // namespace qvr::physicsview
