#pragma once
#include <glm/vec4.hpp>
namespace qvr::text3d
{
// A filled bar in an overlay text (the profiler's panel): on line `line` (0 the first), from character `column`,
// `cells` characters long (fractions too), over a dim track `track` characters long.
struct OverlayBar
{
    int       line;
    float     column;
    float     cells;
    float     track;
    glm::vec4 color;
};
} // namespace qvr::text3d
