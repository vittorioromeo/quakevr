#pragma once
#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>
#include <glm/mat4x4.hpp>
struct qmodel_s;
namespace view_detail
{
bool      isHandModel(const qmodel_s* model);
glm::vec3 weaponAngleOffsets(int slot, bool mirrored);
glm::vec3 composeWeaponTurn(const glm::vec3& rot, const glm::vec3& offsets, const glm::mat3& reverse);
glm::mat4 hotspotTransform(const qmodel_s* model, const float* origin, const float* angles, bool mirrored);
} // namespace view_detail
namespace qvr::view
{
bool secondGripAt(qmodel_s* model, int nth, glm::vec3& second, int& type, int* hotspot);
}
