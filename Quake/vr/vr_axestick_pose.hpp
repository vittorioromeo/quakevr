#pragma once
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
struct qmodel_s;
namespace qvr::axestick
{
enum class Placement
{
    Missing,
    Hand,
    World
};
struct Pose
{
    glm::mat4 inHand{1.f};
    glm::vec3 origin{}, angles{};
};
Placement drawnPose(int seat, int hand, const qmodel_s* model, Pose& out);
void      overlayLines(const char* text, glm::vec3 at, const glm::vec3& eye, float scale, int wrap, float step);
} // namespace qvr::axestick
