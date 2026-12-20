#pragma once
#include <glm/vec3.hpp>
namespace qvr::box3d
{
struct RagdollHold;
struct PropDragHold;
} // namespace qvr::box3d
namespace qvr::handobs
{
struct Queries
{
    const char* (&sameHold)(int seat, bool bothGrab);
    glm::vec3 (&pressOffset)(int player, int hand);
    bool (&resting)(int seat, int num, int hand);
    bool (&body)(int seat, int hand, box3d::RagdollHold& hold);
    bool (&drag)(int seat, int hand, box3d::PropDragHold& hold);
    bool (&transform)(int num, glm::vec3& origin, glm::vec3& angles);
    int (&tug)(int seat, int hand, int limb, glm::vec3& point, glm::vec3& origin, glm::vec3& angles);
    int (&skewerGripped)(int seat, int hand);
    bool (&skewerPoint)(int num, glm::vec3& point, glm::vec3& origin, glm::vec3& angles);
    bool (&reachesSkewered)(int seat, int hand);
};
} // namespace qvr::handobs
