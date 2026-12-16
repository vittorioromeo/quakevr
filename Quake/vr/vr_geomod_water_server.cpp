#include "vr_geomod_water_internal.hpp"
#include "vr_blastcarve.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_geomod.hpp"
#include "vr_particles.hpp"
#include "vr_server.hpp"
#include "cmd.h"
#include "host.h"
#include "vr_trace_server.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include <glm/geometric.hpp>
namespace qvr::geomodwater
{
namespace
{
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
void water_f()
{
    waterReport(blastcarve::pending(), blastcarve::pendingStep(), hostedContents);
}
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_geomod_water", water_f);
}

void serverFrame()
{
    if (!sv.active)
        return;
    updateFloods(blastcarve::pending() > 0);
    Scene& state = scene();
    if (state.wakePending)
    {
        state.wakePending = false;
        box3d::wakeIn(glm::vec3{state.wakeLo}, glm::vec3{state.wakeHi});
    }
    if (!state.pendingObsidian.empty())
    {
        za::Vector<ObsidianBox> todo = ZA_MOVE(state.pendingObsidian);
        state.pendingObsidian.clear();
        const progs::ServerVm vm;
        const char* const     tex = geomod::bedrockTexture();
        for (const ObsidianBox& ob : todo)
        {
            brushes::Brush b = brushes::box(ob.lo, ob.hi, tex);
            b.group          = geomod::worldGroup; // destructible by geomod (unlike geomod::bedrockGroup)
            if (brushes::create(b) > 0)
            {
                const glm::vec3 top{static_cast<float>((ob.lo.x + ob.hi.x) * 0.5),
                                    static_cast<float>((ob.lo.y + ob.hi.y) * 0.5),
                                    static_cast<float>(ob.hi.z + 2.0)};
                constexpr float up[3] = {0.f, 0.f, 1.f};
                progs::sendParticle2(&top.x, up, static_cast<int>(particles::Preset::Steam), 28);
                physics::flowSound(top, 0.9f);
            }
        }
    }
    constexpr double fxEvery = 0.2;
    const double     now     = realtime;
    for (SpillFx& f : state.spills)
    {
        if (now < f.until && now >= f.next)
        {
            // A spill over a lip: the liquid falling out of the crater, sloshing.
            f.next = now + fxEvery;
            spill(glm::vec3{f.at}, glm::vec3{f.dir}, (f.count++ & 1) == 0);
        }
    }
    for (Rise& r : state.rises)
    {
        if (r.settled)
        {
            continue;
        }
        if (now - r.t0 >= riseSeconds)
        {
            r.settled = true;
            continue;
        }
        if (now < r.fxNext)
        {
            continue;
        }
        r.fxNext = now + fxEvery;
        breach(glm::vec3{r.breach}, r.fxCount == 0);
        ++r.fxCount;
    }
    for (Cascade& c : state.cascades)
    {
        if (!c.persistent && now >= c.t0 + c.duration - 0.35)
        {
            continue;
        }
        if (now < c.t0 + 0.18 || now < c.fxNext)
        {
            continue;
        }
        c.fxNext = now + 0.25;
        const glm::vec3       bot{static_cast<float>(c.top.x + c.dir.x * 6.0),
                                  static_cast<float>(c.top.y + c.dir.y * 6.0),
                                  static_cast<float>(c.zBot + 2.0)};
        const progs::ServerVm vm;
        physics::waterSplash(bot, glm::vec3{0.f, 0.f, 1.f}, 14.f, physics::SplashSound::None);
    }
}

bool surfaceCrossing(const glm::dvec3& from, const glm::dvec3& delta, double& fraction)
{
    return crossing(sv.worldmodel, from, delta, fraction, worldtrace::contents);
}
} // namespace qvr::geomodwater
