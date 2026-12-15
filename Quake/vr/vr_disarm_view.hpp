#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Container/Vector.hpp"
namespace qvr::disarmview
{
bool connected();
bool skinned(int num);
bool renderedVertices(int num, za::Vector<glm::vec3>& out);
} // namespace qvr::disarmview
