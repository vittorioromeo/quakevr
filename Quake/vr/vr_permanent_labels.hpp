#pragma once
#include <glm/vec3.hpp>
#include "Zancle/Vocabulary/FunctionRef.hpp"
namespace qvr::permanent
{
void visitLabels(za::FunctionRef<void(const glm::vec3&, int)> f);
int  labelCount();
bool drawnAt(int num, const glm::vec3& at, bool rope);
} // namespace qvr::permanent
