#pragma once
#include "vr_meleeaudit.hpp"
namespace qvr::meleeaudit
{
void initView();
void auditFrame(int seat, bool connected);
bool propPose(ArmsDrawn& a, glm::vec3& origin, glm::vec3& angles);
void trail(const glm::vec3& from, const glm::vec3& to);
} // namespace qvr::meleeaudit
