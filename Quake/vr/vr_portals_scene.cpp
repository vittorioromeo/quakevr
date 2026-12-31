// Geometry used by both the authoritative crossings and visual replicas.
#include "vr_portals_scene.hpp"
#include "vr_mem.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "sys.h"
#include "cvars/vr_cvars_prop.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_local_sink.hpp"
#include "vr_map_authority.h"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "Zancle/Math/Clamp.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/vector_relational.hpp>
namespace qvr::portals
{
using namespace detail;
namespace detail
{
namespace
{
seat::LocalSink<Source> portalSource;
}
za::SizeT heldBytes(const GateSet& gates)
{
    return mem::memberBytes(gates);
}

void attachSource(const Source& source)
{
    portalSource.attach(source);
}
const Source* localSource()
{
    return VR_HostsWorld() ? portalSource.get() : nullptr;
}

[[nodiscard]] bool enabled()
{
    return vr_teleporters.value > 0.f;
}

[[nodiscard]] glm::mat3 turnAboutZ(float degrees)
{
    return glm::mat3{glm::rotate(glm::mat4{1.f}, glm::radians(degrees), glm::vec3{0.f, 0.f, 1.f})};
}

[[nodiscard]] bool inPvs(const byte* vis, int leaf)
{
    return !vis || leaf < 0 || (vis[leaf >> 3] & (1 << (leaf & 7)));
}

[[nodiscard]] glm::vec3 nearestPoint(const Side& sd, const glm::vec3& p)
{
    return glm::clamp(p, sd.mins, sd.maxs);
}

[[nodiscard]] glm::vec3 carried(const Side& sd, const glm::vec3& p)
{
    return sd.turn * (p - sd.from) + sd.to;
}

Side reversed(const GateSet& gates, const Side& entry)
{
    const auto& sides = gates.sides;
    const auto& exits = gates.exits;
    // One of the built sides: its exit as made in build (the same numbers).
    const za::UIntPtrT at = reinterpret_cast<za::UIntPtrT>(&entry), first = reinterpret_cast<za::UIntPtrT>(sides.data());
    if (exits.size() == sides.size() && at >= first && at < first + sides.size() * sizeof(Side))
    {
        return exits[static_cast<za::SizeT>((at - first) / sizeof(Side))];
    }
    Side exitGate;
    exitGate        = entry;
    exitGate.from   = entry.to;
    exitGate.to     = entry.from;
    exitGate.normal = entry.turn * -entry.normal;
    exitGate.dist   = glm::dot(exitGate.normal, entry.to);
    exitGate.turn   = glm::transpose(entry.turn);
    exitGate.mins   = glm::vec3{1e9f};
    exitGate.maxs   = glm::vec3{-1e9f};
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 p = carried(entry,
                                    glm::vec3{(c & 1) ? entry.maxs.x : entry.mins.x,
                                              (c & 2) ? entry.maxs.y : entry.mins.y,
                                              (c & 4) ? entry.maxs.z : entry.mins.z});
        exitGate.mins     = glm::min(exitGate.mins, p);
        exitGate.maxs     = glm::max(exitGate.maxs, p);
    }
    exitGate.yaw = -entry.yaw;
    return exitGate;
}

// (`margin` units of slack: a point on the plane lands a rounding step off a wall or floor gate's flat axis, where
// mins and maxs are equal; 1 for points from a mix along a crossing, as VR_PortalTrace's.)
[[nodiscard]] bool onGate(const Side& sd, const glm::vec3& onPlane, float margin)
{
    return !glm::any(glm::lessThan(onPlane, sd.mins - margin)) && !glm::any(glm::greaterThan(onPlane, sd.maxs + margin));
}

glm::vec3 projectedPull(const GateSet&                                            gates,
                        const glm::vec3&                                          from,
                        const glm::vec3&                                          point,
                        int*                                                      gate,
                        za::FunctionRef<bool(const Side&)>                        permit,
                        za::FunctionRef<bool(const glm::vec3&, const glm::vec3&)> clear)
{
    const auto& sides  = gates.sides;
    glm::vec3   result = point;
    float       best   = 1e30f;
    for (int i = 0; i < static_cast<int>(sides.size()); ++i)
    {
        const Side& sd = sides[i];
        if (!permit(sd))
            continue;
        const glm::vec3 image = glm::transpose(sd.turn) * (point - sd.to) + sd.from;
        if (vr_prop_query_verify.value && image != carried(reversed(gates, sd), point))
        {
            Sys_Error("portal inverse point transform differs at gate %d", i);
        }
        const float d0 = glm::dot(sd.normal, from) - sd.dist, d1 = glm::dot(sd.normal, image) - sd.dist;
        const float distance = glm::distance(from, image);
        // (as far as the most lenient player's force grab reaches: vr_forcegrab_leniency)
        if (d0 < 0.f || d1 >= 0.f || distance >= best ||
            distance > za::max(1.f, vr_forcegrab_distance.value * vr_forcegrab_lenient_most.value) * 1.25f)
        {
            continue;
        }
        const glm::vec3 entry = glm::mix(from, image, d0 / (d0 - d1));
        if (!onGate(sd, entry, 1.f))
        {
            continue;
        }
        const glm::vec3 exit = carried(sd, entry) + glm::normalize(point - carried(sd, entry)) * 0.5f;
        if (!clear(from, entry) || !clear(exit, point))
            continue;
        result = image;
        best   = distance;
        if (gate)
        {
            *gate = i + 1;
        }
    }
    return result;
}

} // namespace detail
int maxDepth()
{
    return enabled() ? 1 + za::clamp(static_cast<int>(vr_portals_recursion.value), 0, kMaxDepth - 1) : 1;
}

} // namespace qvr::portals
