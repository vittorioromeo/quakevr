#pragma once
#include <glm/vec3.hpp>
namespace qvr::toolfixture
{
bool      holdsToolgun(int seat);
bool      crate(int n, glm::vec3& out);
int       findCrate(glm::vec3 ahead);
void      grabCheck(bool (*check)(bool, const char*));
int       findRail(int ladder);
glm::vec3 aimAhead(int seat);
void      putAway(int seat);
int       heldBySeat(int seat);
bool      pinned(int num);
} // namespace qvr::toolfixture
