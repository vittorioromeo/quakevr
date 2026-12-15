#pragma once
#include "vr_navfollow.hpp"
namespace qvr::navfollow
{
void initClient();
struct BotPath
{
    int             next  = 0;
    int             count = 0; // (0: no path)
    nav::PathCorner corners[maxCorners];
};
float flatDist(const glm::vec3& a, const glm::vec3& b);
} // namespace qvr::navfollow
