#pragma once
#include "Zancle/Container/Vector.hpp"
#include <glm/vec3.hpp>

namespace qvr::mdl
{
struct Triangle
{
    int vert[3];
};

// Frame zero in model units. Only callers binding anchors need triangle indices.
bool decodeRest(const unsigned char* data, int size, za::Vector<glm::vec3>& rest, za::Vector<Triangle>* tris);
bool loadRest(const char* name, za::Vector<glm::vec3>& rest, za::Vector<Triangle>* tris = nullptr);
} // namespace qvr::mdl
