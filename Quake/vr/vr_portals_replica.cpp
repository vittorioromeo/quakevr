// Local views read synchronous server geometry. A remote connection
// receives bounded, reliable pages followed by trigger changes only.
#include "vr_portals_scene.hpp"
#include "vr_teleport_aim.hpp"
#include "vr_protocol.hpp"
#include "vr_mem.hpp"
#include "vr_map_resources.hpp"
#include "vr_trace_client.hpp"
#include "vr_api_phys.h"
#include "cvars/vr_cvars_misc_p.hpp"
#include "common.h"
#include "host.h"
#include "net.h"
#include "console.h"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>

namespace qvr::portals
{
using namespace detail;
namespace
{
struct Replica
{
    GateSet                               geometry;
    za::Vector<teleport::PlainTeleporter> plain;
    int                                   expected = 0;
    bool                                  walking  = false;

    bool ready() const
    {
        return expected > 0 && static_cast<int>(geometry.sides.size()) == expected;
    }
};
mem::Cache<Replica> remote{"portal replica", mem::MapChange};

float component()
{
    const float x = MSG_ReadFloat();
    if (!(x >= -1e9f && x <= 1e9f))
        Host_Error("Invalid portal geometry");
    return x;
}
glm::vec3 readPoint()
{
    return {component(), component(), component()};
}

Side readSide(int leafCount)
{
    Side s;
    s.normal  = readPoint();
    s.mins    = readPoint();
    s.maxs    = readPoint();
    s.from    = readPoint();
    s.to      = readPoint();
    s.dest    = readPoint();
    s.dist    = component();
    s.yaw     = component();
    s.area    = component();
    s.leaf    = MSG_ReadLong();
    s.trigger = MSG_ReadLong();
    if (s.leaf < -1 || s.leaf >= leafCount || s.trigger <= 0 || s.area < 0 ||
        za::fabs(glm::dot(s.normal, s.normal) - 1.f) > 0.01f || glm::any(glm::greaterThan(s.mins, s.maxs)))
        Host_Error("Invalid portal side");
    s.turn = turnAboutZ(s.yaw);
    return s;
}
} // namespace

void parseScene()
{
    const auto* map = mapresources::world();
    // MSG_ReadFloat assumes the caller has checked the complete record.
    if (msg_badread || net_message.cursize - msg_readcount < 5)
        Host_Error("Truncated portal header");
    const int count = MSG_ReadShort(), first = MSG_ReadShort(), walk = MSG_ReadByte();
    if (count < 0)
    {
        const int total = -1 - count, n = walk;
        if (!mapresources::isReplica(map) || total > maxSides || n < 0 || n > pageSize || first < 0 ||
            first > static_cast<int>(remote.plain.size()) || first + n > total ||
            net_message.cursize - msg_readcount < n * plainBytes)
            Host_Error("Invalid plain teleporter page");
        remote.plain.resize(za::min(total, za::max(static_cast<int>(remote.plain.size()), first + n)));
        for (int i = first; i < first + n; ++i)
        {
            auto& t = remote.plain[i];
            t       = {readPoint(), readPoint(), readPoint(), component()};
            if (glm::any(glm::greaterThan(t.mins, t.maxs)))
                Host_Error("Invalid plain teleporter bounds");
        }
        Con_DPrintf("VR portal: plain triggers %d of %d\n", static_cast<int>(remote.plain.size()), total);
        return;
    }
    if (!mapresources::isReplica(map) || count > maxSides || first < 0 || first > count || walk < 0 || walk > 1 ||
        (first && (remote.expected != count || first != static_cast<int>(remote.geometry.sides.size()))))
        Host_Error("Invalid portal scene page");
    if (!first)
    {
        forgetViews();
        remote.geometry.sides.clear();
        remote.geometry.exits.clear();
        remote.geometry.sides.reserve(count);
        remote.geometry.exits.reserve(count);
        remote.expected = count;
    }
    const bool flagsOnly = first == count;
    const int  end       = za::min(first + pageSize, count);
    if (net_message.cursize - msg_readcount < (flagsOnly ? count : (end - first) * gateBytes))
        Host_Error("Truncated portal scene");
    for (int i = flagsOnly ? 0 : first; i < end; ++i)
    {
        if (!flagsOnly)
            remote.geometry.sides.pushBack(readSide(map->numleafs));
        const int flags = MSG_ReadByte();
        if (flags < 0 || flags > 7)
            Host_Error("Invalid portal trigger flags");
        Side& s         = remote.geometry.sides[i];
        s.active        = (flags & activeFlag) != 0;
        s.openForModels = (flags & forModelsFlag) != 0;
        s.paired        = (flags & pairedFlag) != 0;
        if (!flagsOnly)
            remote.geometry.exits.pushBack(reversed(remote.geometry, s));
    }
    remote.walking = walk != 0;
    if (end == count)
        Con_DPrintf("VR portal: replica %d sides, walking %d%s\n", count, walk, flagsOnly ? " (flags)" : "");
}

namespace detail
{
const za::Vector<teleport::PlainTeleporter>& remotePlain()
{
    return remote.plain;
}
const GateSet& viewGates()
{
    if (const auto* local = localSource())
        return *local->gates;
    return remote.geometry;
}
bool viewReady(const qmodel_t* world, bool refresh)
{
    if (const auto* local = localSource())
        return local->prepare(world, refresh);
    return remote.ready() && mapresources::isReplica(world);
}
// The server decides which triggers are carried by gates. A low-cost
// renderer can still aim through those gates using the replicated geometry.
bool remoteWalk()
{
    return remote.ready() && remote.walking;
}
bool viewWalk(bool ensure)
{
    if (const auto* local = localSource())
        return local->walk(ensure);
    return remoteWalk() && enabled() && vr_portals.value > 0.f && vr_portals_walk.value > 0.f;
}
bool viewOpen(const Side& side, bool playerOnly)
{
    if (const auto* local = localSource())
        return local->open(side, playerOnly);
    return playerOnly ? side.openForModels : side.active;
}
Side viewReverse(const Side& entry)
{
    return reversed(viewGates(), entry);
}
} // namespace detail

int lightGates(const glm::vec3& light, float radius, LightGate* out, int capacity)
{
    if (!enabled() || vr_portals.value <= 0.f || !viewReady(mapresources::world()))
        return 0;
    const auto& sides = viewGates().sides;
    int         count = 0;
    for (const Side& sd : sides)
    {
        if (count == capacity)
        {
            break;
        }
        if (glm::dot(sd.normal, light) - sd.dist <= 1.f || glm::distance(light, nearestPoint(sd, light)) >= radius ||
            !viewOpen(sd, false))
        {
            continue;
        }
        out[count++] = {sd.from, sd.to, sd.normal, sd.mins, sd.maxs, sd.turn, sd.dist};
    }
    return count;
}


glm::vec3 pullImageSeen(const glm::vec3& from, const glm::vec3& point)
{
    if (const auto* local = localSource())
        return local->pull(from, point);
    if (!viewWalk())
        return point;
    return projectedPull(remote.geometry,
                         from,
                         point,
                         nullptr,
                         [](const Side& sd) { return sd.openForModels; },
                         [](const glm::vec3& a, const glm::vec3& b)
    {
        const auto tr = worldtrace::world(a, b);
        return !tr.startsolid && tr.fraction >= 0.999f;
    });
}
} // namespace qvr::portals

// CL_RelinkEntities: an entity's last two places far apart (over 100 units on an axis: Quake's teleport, no lerp). The
// client draws a tick behind the server, lerping from the older place to the newer; snapping to the newer at a
// seamless crossing jumped the view a tick ahead and then held it still for a frame, a hitch at every teleporter. When
// the older place, near a gate's plane and over its opening (either way through), carried through it lands within a
// tick's move of the newer, `from` is it carried (and `yaw` the turn): the lerp goes on in the new room.
extern "C" int VR_PortalLerpFrom(const float older[3], const float newer[3], float from[3], float* yaw)
{
    using namespace qvr::portals;
    if (!viewWalk(false))
    {
        return 0;
    }
    const glm::vec3 o = vec(older), n = vec(newer);
    float           best = kStraddle * 2.f;
    for (const Side& entry : viewGates().sides)
    {
        for (int back = 0; back < 2; back++)
        {
            const Side  sd = back ? viewReverse(entry) : entry;
            const float d  = glm::dot(sd.normal, o) - sd.dist;
            if (za::fabs(d) >= kStraddle || !onGate(sd, o - sd.normal * d, kStraddle))
            {
                continue;
            }
            const glm::vec3 c    = carried(sd, o);
            const float     miss = glm::distance(c, n);
            if (miss < best)
            {
                best = miss;
                for (int k = 0; k < 3; ++k)
                    from[k] = c[k];
                *yaw = sd.yaw;
            }
        }
    }
    return best < kStraddle * 2.f ? 1 : 0;
}
