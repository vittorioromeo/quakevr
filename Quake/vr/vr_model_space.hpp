#pragma once
#include <glm/vec3.hpp>
struct qmodel_s;
struct aliashdr_t;
namespace qvr::view
{
struct ViewEntity;
// modelPoint's transform made once, for several points of the same entity as it is now (the same results, without
// making its matrix again for each): ModelSpace m{ve}; m.point(p).
class ModelSpace
{
public:
    ModelSpace(qmodel_s* model, const glm::vec3& origin, const glm::vec3& angles);
    explicit ModelSpace(const ViewEntity& ve);
    [[nodiscard]] glm::vec3 point(const glm::vec3& p) const;

private:
    float     m_[16]{};
    glm::vec3 origin_;           // (not an alias model: its origin for every point)
    glm::vec3 scaleOrigin_{0.f}; // the model's header's
    glm::vec3 scale_{1.f};
    bool      alias_ = false;
};

} // namespace qvr::view
namespace qvr::modelspace
{
const aliashdr_t* baseMatrix(qmodel_s*        model,
                             const glm::vec3& origin,
                             const glm::vec3& angles,
                             bool             mirrored,
                             const glm::vec3* extra,
                             float            matrix[16]);
void applySlot(const qmodel_s* model, const glm::vec3* extra, const glm::vec3* scale, const glm::vec3* pivot, float matrix[16]);
glm::vec3 restAnchor(qmodel_s*        model,
                     const char*      text,
                     const glm::vec3& origin,
                     const glm::vec3& angles,
                     bool             mirrored,
                     const glm::vec3& extra);
glm::vec3 muzzle(qmodel_s* model, int slot, const glm::vec3& origin, const glm::vec3& angles, bool mirrored = false);
} // namespace qvr::modelspace
