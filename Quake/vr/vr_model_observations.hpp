// Read-only samples of the local renderer for server diagnostics. No borrowed entities.
#pragma once
#include <glm/vec3.hpp>
namespace qvr::modelobs
{
struct Step
{
    int    previous, current;
    double time, start;
    float  duration;
};
bool step(int entity, float frameLength, Step& out);
bool reacting(int entity);
bool modelLight(int kind, int monster, glm::vec3& out);
} // namespace qvr::modelobs
