#pragma once
#include "Zancle/Vocabulary/Optional.hpp"
namespace qvr::toolgun::local
{
bool rayBox(const glm::vec3&, const glm::vec3&, const glm::vec3&, const glm::vec3&, float&, glm::vec3* normal = nullptr);
za::Optional<float> runtimeShapeHit(const qmodel_t*, const glm::vec3&, const glm::vec3&, const glm::vec3&, float);
} // namespace qvr::toolgun::local
