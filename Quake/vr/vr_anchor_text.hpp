#pragma once
#include <glm/fwd.hpp>

namespace qvr::anchor
{
[[nodiscard]] bool parsePoint(const char* text, glm::vec3& point);
[[nodiscard]] bool isAnchor(const char* text);
} // namespace qvr::anchor
