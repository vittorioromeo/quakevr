// Local placement probes. Implemented alongside each plant's placement math.
// No rendering or client world required.
#pragma once

#include <glm/vec3.hpp>

struct qmodel_s;
namespace qvr::ambmoss
{
[[nodiscard]] bool serverContact(qmodel_s* world, const char* mapName, const glm::vec3& at, const glm::vec3& source, float reach);
} // namespace qvr::ambmoss
namespace qvr::ambwebs
{
[[nodiscard]] bool serverContact(qmodel_s* world, const glm::vec3& at, const glm::vec3& source, float reach);
} // namespace qvr::ambwebs
