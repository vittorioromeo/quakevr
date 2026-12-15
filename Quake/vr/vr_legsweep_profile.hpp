#pragma once
#include <glm/vec3.hpp>
struct qmodel_s;
namespace qvr::legsweep
{
// A thing's measure (its model's: see the top). A prop's line from `a` to `b` (in its own axes) runs end to end through
// the middle of its box; a weapon's from `along0` to `along1` along the line from its grip to its tip.
struct Measure
{
    char      name[64]{};
    bool      weapon{false};
    bool      ok{false};
    float     length{0.f};
    float     cross{0.f};
    float     edge{-1.f};               // the share of the way from a to b from which it is sharp (-1: nowhere)
    float     thickest{0.f};            // (a weapon's: `cross` is its typical, the median of its slices')
    float     reach{0.f}, behind{0.f};  // (a weapon's: its grip to its tip, and its near end behind its grip)
    float     along0{0.f}, along1{0.f}; // (a weapon's: its ends along its grip-to-tip line, from the grip)
    float     profile[8]{};
    glm::vec3 a{0.f}, b{0.f};
};

void modelProfile(qmodel_s* model, Measure& out);
} // namespace qvr::legsweep
