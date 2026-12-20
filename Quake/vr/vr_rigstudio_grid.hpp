#pragma once
#include <glm/vec3.hpp>
namespace qvr::rigstudio::grid
{
struct Member
{
    int       ent{};
    glm::vec3 offset{};
};
#ifdef QVR_SERVER_TU
int  spawn(int seat, int tk, int c1, int c2, const glm::vec3& at, float yaw);
bool remove(int ent, int seat);
void hold(const Member* members, int count, float yaw, const glm::vec3& at, bool aim, bool dazzle);
int  countStandIns(int* strays, bool (*owned)(int));
int  sweepStrays(int seat, bool (*owned)(int));
#endif
} // namespace qvr::rigstudio::grid
