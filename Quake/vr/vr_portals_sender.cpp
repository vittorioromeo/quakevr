// Reliable map-local subscription. The signon request is opt-in so old
// clients see no new server messages and old servers simply ignore it.
#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "progs.h"
#include "server.h"
#include "vr_portals_internal.hpp"
#include "vr_map_resources.hpp"
#include "vr_connection.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_engine_server.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::portals
{
using namespace detail;
namespace
{
struct Subscription
{
    bool     requested = false;
    unsigned builds    = 0;
    unsigned state     = 0;
    int      next      = 0;
    bool     walking   = false;
};
seat::PerMapConnection<Subscription, seat::Replication::Replicated> subscriptions{"portal subscribers"};

void subscribe()
{
    if (cmd_source != src_client || !host_client || SV_IsLocalClient(host_client))
        return;
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot >= 0 && slot < svs.maxclients)
        subscriptions.get(slot).requested = true;
}

// The authoritative VM may retarget a destination or open a trigger for
// only 0.2 s. Sample once for all subscribers, then send only on change.
int sampleGates()
{
    if (!enabled() || vr_portals.value <= 0.f)
        return 0;
    if (!current())
        build();
    auto&     gates = gateWorld;
    const int count = static_cast<int>(gates.sides.size());
    if (!count || count > maxSides)
        return 0;
    const progs::ServerVm vm;
    gates.flags.resize(count);
    bool changed = false;
    for (int i = 0; i < count; ++i)
    {
        const Side& side    = gates.sides[i];
        const auto* trigger = progs::edictAt(side.trigger);
        const bool  open    = trigger && triggerActive(trigger);
        const byte  flags   = (open ? activeFlag : 0) |
                              (open && !(static_cast<int>(trigger->v.spawnflags) & 1) ? forModelsFlag : 0) |
                              (side.paired ? pairedFlag : 0);
        changed |= flags != gates.flags[i];
        gates.flags[i] = flags;
    }
    gates.state += changed;
    return count;
}

void writeSide(sizebuf_t& msg, const Side& side)
{
    const auto vec3 = [&](const glm::vec3& value)
    {
        for (int k = 0; k < 3; ++k)
            MSG_WriteFloat(&msg, value[k]);
    };
    vec3(side.normal);
    vec3(side.mins);
    vec3(side.maxs);
    vec3(side.from);
    vec3(side.to);
    vec3(side.dest);
    MSG_WriteFloat(&msg, side.dist);
    MSG_WriteFloat(&msg, side.yaw);
    MSG_WriteFloat(&msg, side.area);
    MSG_WriteLong(&msg, side.leaf);
    MSG_WriteLong(&msg, side.trigger);
}

void send(Subscription& sub, sizebuf_t& msg, int count)
{
    const bool     walk   = count && walkOn();
    const unsigned serial = count ? gateWorld.builds : 0;
    const bool     fresh  = sub.builds != serial;
    const int      first  = fresh ? 0 : sub.next;
    // Once the geometry has arrived a single flag byte per side suffices.
    const bool flagsOnly = first == count;
    if (!fresh && flagsOnly && (!count || (sub.walking == walk && sub.state == gateWorld.state)))
        return;
    const int end   = za::min(first + pageSize, count);
    const int bytes = 7 + (flagsOnly ? count : (end - first) * gateBytes);
    if (msg.cursize + bytes > za::min(16000, msg.maxsize))
        return; // backlog: resume on the next frame
    MSG_WriteByte(&msg, protocol::svc_quakevr);
    MSG_WriteByte(&msg, protocol::QVR_SVC_PORTALS);
    MSG_WriteShort(&msg, count);
    MSG_WriteShort(&msg, first);
    MSG_WriteByte(&msg, walk);
    for (int i = flagsOnly ? 0 : first; i < end; ++i)
    {
        if (!flagsOnly)
            writeSide(msg, gateWorld.sides[i]);
        MSG_WriteByte(&msg, gateWorld.flags[i]);
    }
    sub.builds = serial;
    sub.next   = end;
    if (!first || flagsOnly)
    {
        sub.state   = gateWorld.state;
        sub.walking = walk;
    }
}
} // namespace
void detail::registerSubscriber()
{
    Cmd_AddCommand_ClientCommand("vr_portal_replica", subscribe);
}

void sendScenes()
{
    if (!hostedMap(mapresources::world()))
        return;
    int count = -1;
    for (int i = 0; i < svs.maxclients; ++i)
    {
        auto& sub = subscriptions.get(i);
        if (!sub.requested)
            continue;
        auto& c = svs.clients[i];
        if (!c.active || !c.spawned)
            continue;
        if (count < 0)
            count = sampleGates();
        send(sub, c.message, count);
    }
}
} // namespace qvr::portals
