#pragma once
#include <glm/vec3.hpp>
namespace qvr::bodytrack
{
struct Trunk;
struct FootAxes;
} // namespace qvr::bodytrack
namespace qvr::slimelegs
{
void        init();
const char* status(int);
// Once per VR input frame. Returns a stock attack impulse or zero.
int                 frame(bool allowed, float headYaw, float turnYaw, float drop);
int                 sample(glm::vec3& push, glm::vec3& foot);
bodytrack::Trunk    torso();
bodytrack::FootAxes leg(
    int              side,
    const glm::vec3& hip,
    float            thigh,
    float            shin,
    float            floor,
    float            gait,
    float            keep,
    glm::vec3&       foot,
    glm::vec3&       knee);
} // namespace qvr::slimelegs
