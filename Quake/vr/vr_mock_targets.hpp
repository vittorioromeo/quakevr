#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
namespace qvr::mocktargets
{
bool origin(int seat, glm::vec3& out);
bool nearestMonster(int seat, glm::vec3& out);
int  ragdoll(int seat, int part, glm::vec3& out, const glm::vec3* nearHand = nullptr, const char* name = nullptr);
int  nearest(int seat, const char* classname, bool head, glm::vec3& target);
bool walkTarget(const char* classname, const glm::vec3& at, float within, glm::vec2& target);
bool weaponPoint(int seat, float fraction, float height, glm::vec3& out, bool armed, int side, bool ordered);
int  weaponSpot(int seat, glm::vec3& handle, const char*& name);
} // namespace qvr::mocktargets
