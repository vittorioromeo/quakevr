// Listen-server queries resolve the caller's loopback at use time.
#pragma once
#include "vr_trace_common.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
namespace qvr::box3d
{
struct PropHit;
}
namespace qvr::worldtrace
{
struct ShotStop
{
    glm::vec3 seen{0.f};
    glm::vec3 at{0.f};
    int       gates = 0; // the gates it went through
};

// Immediate local physics queries. No world, seat or hit is retained by the binding.
struct Host
{
    za::Optional<ShotStop> (*shotLine)(int seat, const glm::vec3& start, const glm::vec3& end, int type);
    za::Optional<trace_t> (*move)(int              seat,
                                  const glm::vec3& start,
                                  const glm::vec3& mins,
                                  const glm::vec3& maxs,
                                  const glm::vec3& end,
                                  int              type,
                                  int              pass);
    // Inspect an immediate hit on the server side. A replica trace has no edict.
    bool (*hitNonPlayer)(const trace_t& hit);
    bool (*handPasses)(const trace_t& tr);
    float (*bodyDistance)(const trace_t& hit, const glm::vec3& org, const glm::vec3& dir, float most);
    bool (*propTrace)(const glm::vec3& from, const glm::vec3& to, box3d::PropHit& hit, bool& inside);
    void (*standStill)(bool on); // (hitmodel::standStill)
};
[[nodiscard]] const Host& host();
#ifndef QVR_CLIENT_TU
void attachHost(const Host& source);
#endif
#ifdef QVR_SERVER_TU
void                                 registerHost();
[[nodiscard]] za::Optional<ShotStop> hostedShotLine(int seat, const glm::vec3& start, const glm::vec3& end, int type);
[[nodiscard]] za::Optional<trace_t>  hostedMove(
    int              seat,
    const glm::vec3& start,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    const glm::vec3& end,
    int              type,
    int              pass);
#endif
} // namespace qvr::worldtrace
