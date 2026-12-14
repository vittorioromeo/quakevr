// Server fire history and local placement probes. See vr_burn_server.hpp.
#include "vr_burn_server.hpp"
#include "vr_burn_clock.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "bspfile.h"
#include "mathlib.h"
#include "progs.h"
#include "server.h"
#include "world.h"
#include "gl_model.h"
#include "vr_physsound.hpp"
#include "vr_vegetation_query.hpp"
#include "vr_grasssurf.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "cvars/vr_cvars_misc_m.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "tunables/vr_tunables_moss.hpp"
#include "Zancle/Container/Vector.hpp"
#include "vr_seat.hpp"
#include "tunables/vr_tunables_grass.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/geometric.hpp>

namespace qvr::burnfx
{
// The server remembers recent causes of ignition, never a client's audible fronts or streamed
// chunks. Only query vegetation near a fuse within one of those areas. Sampling moving sources
// at ten Hz bounds the work independently of the render rate and the number of seats.
namespace
{
struct Area
{
    glm::vec3 at;
    Source    source;
    double    start, last;
};
struct Heat
{
    za::Vector<Area> areas;
    double           next{};
    bool             active{}, sample{};
};
// A single authoritative history across seats, cleared on every server world/load.
seat::SharedWorld<Heat> fireHistory{"vegetation heat"};

bool enabled(const ServerCtx& ctx)
{
    return ctx.world && fireShown() &&
           (vr_grass.value > 0.f || (vr_moss.value > 0.f && vr_moss_burn.value > 0.f) ||
            (vr_amb_webs.value > 0.f && vr_amb_webs_burn.value > 0.f));
}

bool clearPath(glm::vec3 a, glm::vec3 b)
{
    const trace_t tr = SV_Move(&a.x, vec3_origin, vec3_origin, &b.x, MOVE_NOMONSTERS, nullptr);
    return !tr.startsolid && !tr.allsolid && tr.fraction == 1.f;
}
} // namespace

bool serverTick(const ServerCtx& ctx, bool present)
{
    Heat& heat  = fireHistory.get();
    heat.active = present;
    if (!present)
    {
        heat.areas.clear();
        heat.next   = 0;
        heat.sample = false;
        return false;
    }
    const double now = ctx.time;
    heat.sample      = now >= heat.next;
    if (!heat.sample)
        return false;
    heat.next = now + 0.1;
    if (!enabled(ctx))
    {
        heat.areas.clear();
        heat.sample = false;
        return false;
    }
    const double lifetime = fireTime() + (fireSpeed() > 0.f ? za::min(5.f, 512.f / fireSpeed()) : 0.f) + 0.4;
    for (za::SizeT i = heat.areas.size(); i > 0; --i)
    {
        Area& area = heat.areas[i - 1];
        if (now - area.last > lifetime)
        {
            area = heat.areas.back();
            heat.areas.popBack();
        }
    }
    return true;
}

void serverSource(const ServerCtx& ctx, const glm::vec3& pos, Source source)
{
    Heat& heat = fireHistory.get();
    if (!heat.active || !enabled(ctx) || (source != Source::Blast && !heat.sample))
        return;
    const double now = ctx.time;
    for (Area& area : heat.areas)
    {
        const glm::vec3 d = pos - area.at;
        if (source == area.source && glm::dot(d, d) < 4.f)
        {
            // A stationary flame does not repeatedly set the same patch alight.
            if (source == Source::Blast || now - area.last > 0.3)
            {
                area.start = now;
                area.at    = pos;
            }
            area.last = now;
            return;
        }
    }
    constexpr za::SizeT capacity = 1024;
    if (heat.areas.empty())
        heat.areas.reserve(capacity);
    if (heat.areas.size() < capacity)
        heat.areas.pushBack(Area{pos, source, now, now});
}

bool touches(const ServerCtx& ctx, const glm::vec3& at)
{
    const Heat& heat = fireHistory.get();
    if (!heat.sample || heat.areas.empty())
        return false;
    const double now      = ctx.time;
    const float  duration = fireTime();
    const float  speed    = fireSpeed();
    // At most one placement probe for each kind, even when a trail of fire overlaps itself.
    struct Probe
    {
        const Area* area{};
        float       reach{}, margin{-6.f};
        void        consider(const Area& a, float r, float distance)
        {
            if (r > 0.f && r - distance > margin)
            {
                area   = &a;
                reach  = r;
                margin = r - distance;
            }
        }
    };
    Probe clumps, webs;
    bool  checkedFloor = false;
    for (const Area& area : heat.areas)
    {
        const float     age   = static_cast<float>(now - area.start);
        const bool      blast = area.source == Source::Blast;
        const bool      small = area.source == Source::Lighter;
        const float     grass = vr_grass.value > 0.f
                                    ? (small ? za::min(8.f, vr_grass_burn_flame.value)
                                             : (blast ? vr_grass_burn_blast.value : vr_grass_burn_flame.value))
                                    : 0.f;
        const float     moss  = vr_moss.value > 0.f && vr_moss_burn.value > 0.f
                                    ? (small ? 1.3f : (blast ? vr_moss_burn_blast.value : vr_moss_burn_flame.value))
                                    : 0.f;
        const float     web   = vr_amb_webs.value > 0.f && vr_amb_webs_burn.value > 0.f
                                    ? (small ? 1.f : vr_amb_webs_burn.value * (blast ? 1.f : 1.f / 3.f))
                                    : 0.f;
        const glm::vec3 delta = at - area.at;
        const float     reach = za::max(grass, za::max(moss, web)) + 6.f;
        if (glm::dot(delta, delta) > reach * reach || age < 0.f)
            continue;
        const float distance = glm::length(delta);
        const float delay    = speed > 0.f ? distance / speed : 0.f;
        if (age < delay || age > delay / WEB_SPEED + duration || !clearPath(area.at, at))
            continue;

        // A grass cell at the fuse's feet: the same texture marks as the renderer, no
        // dependence on the host's PVS. The flame cannot jump to a different storey.
        if (!checkedFloor && grass > 0.f && distance < grass + 6.f && age < delay + duration)
        {
            checkedFloor            = true;
            const msurface_t* floor = physsound::surfaceOnSegment(ctx.world, at, at - glm::vec3{0.f, 0.f, 6.f});
            if (floor && grass::surf::outwardNormal(floor).z > 0.5f)
            {
                const texture_t* tx = grass::surf::texture(ctx.world, floor);
                if (tx && grass::surf::turf(tx))
                    return true;
            }
        }
        if (age < delay + duration)
            clumps.consider(area, moss, distance);
        if (age >= delay / WEB_SPEED && age < delay / WEB_SPEED + duration * WEB_TIME)
            webs.consider(area, web, distance);
    }
    return (clumps.area && ambmoss::serverContact(ctx.world, at, clumps.area->at, clumps.reach)) ||
           (webs.area && ambwebs::serverContact(ctx.world, at, webs.area->at, webs.reach));
}

} // namespace qvr::burnfx
