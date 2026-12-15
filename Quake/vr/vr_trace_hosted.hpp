// Listen-server queries resolve the caller's loopback at use time.
#pragma once
#include "vr_trace_common.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
namespace qvr::worldtrace
{
struct ShotStop
{
    glm::vec3 seen{0.f};
    glm::vec3 at{0.f};
    int       gates = 0; // the gates it went through
};

[[nodiscard]] za::Optional<ShotStop> hostedShotLine(int seat, const glm::vec3& start, const glm::vec3& end, int type);
[[nodiscard]] za::Optional<trace_t>  hostedMove(
    int              seat,
    const glm::vec3& start,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    const glm::vec3& end,
    int              type,
    int              pass);
// Inspect an immediate hit on the server side. A replica trace has no edict.
[[nodiscard]] bool  hitNonPlayer(const trace_t& hit);
[[nodiscard]] bool  handPasses(const trace_t& tr);
[[nodiscard]] float bodyDistance(const trace_t& hit, const glm::vec3& org, const glm::vec3& dir, float most);
} // namespace qvr::worldtrace
