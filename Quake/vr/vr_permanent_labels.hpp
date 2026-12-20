#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::permanent
{
int  labelCount();
bool drawnAt(int num, const glm::vec3& at, bool rope);
} // namespace qvr::permanent
