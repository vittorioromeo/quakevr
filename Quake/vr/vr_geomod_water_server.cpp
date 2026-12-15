#include "vr_geomod_water_internal.hpp"
#include "vr_blastcarve.hpp"
#include "vr_trace_server.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include <glm/geometric.hpp>
namespace qvr::geomodwater
{
void serverFrame()
{
    if (!sv.active)
        return;
    updateFloods(blastcarve::pending() > 0);
    advanceFloods();
}
int hostedContents(float* point)
{
    return sv.active ? SV_PointContents(point) : 0;
}
void spill(const glm::vec3& at, const glm::vec3& direction, bool sound)
{
    const progs::ServerVm vm;
    physics::waterSplash(at, glm::normalize(direction * 0.5f + glm::vec3{0.f, 0.f, -1.f}), 6.f, physics::SplashSound::None);
    if (sound)
        physics::flowSound(at, 0.6f);
}
void breach(const glm::vec3& at, bool first)
{
    const progs::ServerVm vm;
    physics::waterSplash(at,
                         glm::vec3{0.f, 0.f, -1.f},
                         first ? 30.f : 10.f,
                         first ? physics::SplashSound::Thing : physics::SplashSound::None);
    if (!first)
        physics::flowSound(at, 0.8f);
}
bool surfaceCrossing(const glm::dvec3& from, const glm::dvec3& delta, double& fraction)
{
    return crossing(sv.worldmodel, from, delta, fraction, worldtrace::contents);
}
} // namespace qvr::geomodwater
