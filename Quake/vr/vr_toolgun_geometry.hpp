#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
struct qmodel_s;
#include "Zancle/Vocabulary/Optional.hpp"
namespace qvr::toolgun::local
{
struct PropRead
{
    const qmodel_s* model{nullptr};
    glm::vec3       origin{0.f}, angles{0.f};
    glm::vec3       scale{1.f}; // 1 + model_scale
    glm::vec3       scaleOrigin{0.f};
};

// Scale around the same pivot for server collision and the local tool handles.
struct PropBox
{
    glm::vec3 centre{0.f};
    glm::mat3 axes{1.f}; // the prop's (forward, left, up)
    glm::vec3 half{0.f}; // along them
};
void      scaledBox(const PropRead& p, PropBox& box);
glm::vec3 handlePoint(const PropBox&, int);
glm::vec3 handleLocal(int);
bool rayBox(const glm::vec3&, const glm::vec3&, const glm::vec3&, const glm::vec3&, float&, glm::vec3* normal = nullptr);
za::Optional<float> runtimeShapeHit(const qmodel_s*, const glm::vec3&, const glm::vec3&, const glm::vec3&, float);
} // namespace qvr::toolgun::local
