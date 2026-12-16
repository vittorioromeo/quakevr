#pragma once
#include "vr_playerhit.hpp"
namespace qvr::playerhit
{
inline constexpr float armRadius = 0.055f, legRadius = 0.07f;
bool drawnBody(int num, const Pose& p, const glm::vec3& origin, avatar::Skeleton& k, glm::vec3& shift);
void onSkeleton(const avatar::Skeleton& k, const glm::vec3& shift, const Pose& pose, const glm::vec3& origin, Shape& out);
} // namespace qvr::playerhit
