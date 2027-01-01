#pragma once

#include "Zancle/Container/Vector.hpp"

namespace qvr::meshorder
{
// Same decision as VR_MeshOrder on the index buffer. Maps gl_PrimitiveID back to
// the original model triangle. An empty map means the original order won.
void sourceTriangles(const unsigned short* indices, int count, int vertices, za::Vector<int>& source);
} // namespace qvr::meshorder
