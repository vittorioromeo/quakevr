#pragma once
#include <glm/fwd.hpp>
namespace qvr::geomod
{
// Server-side diagnostics also used by interactive tests. A dedicated host has no
// lightmap to probe or cosmetic rubble to count.
void                      dump(void (*lightAt)());
void                      dumpBlasts(int liveRubble);
[[nodiscard]] const char* surfaceTextureAt(const glm::dvec3& c, const glm::dvec3& normal, double dist);
} // namespace qvr::geomod
