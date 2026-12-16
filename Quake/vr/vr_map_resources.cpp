#include "vr_map_resources.hpp"
#include "vr_map_publish.h"
#include "vr_replica_publish.hpp"
#include "vr_map_authority.h"
#include "vr_process.hpp"
#include "vr_mem_reset.hpp"
#include "vr_hull.hpp"
#include "q_types.h"
#include "common.h"
#include "vr_api_core.h"

namespace
{
// Keep the connection's precache separate from the server's BSP. A local signon may
// clear or replace the former while a server is still using the latter.
struct Replica
{
    qmodel_s* precache{};
    qmodel_s* world{};
    unsigned  flags{};
};
struct HostWorld
{
    qmodel_s* world{};
    unsigned  flags{};
    enum Phase
    {
        Absent,
        Loading,
        Active
    } phase{};
};
struct Maps
{
    HostWorld       host;
    Replica         remote;
    qvr::mem::Reset reset{"map resources",
                          qvr::mem::ResetEvent::ClientWorld,
                          qvr::mem::ResetPhase::State,
                          qvr::mem::Reset::ClearValue{},
                          remote};
};
qvr::mem::Process<Maps> maps;
} // namespace

extern "C" void VR_SetHostWorld(qmodel_s* world, unsigned flags, int active)
{
    maps.host = {world, flags, active ? HostWorld::Active : HostWorld::Loading};
}
extern "C" void VR_ReleaseHostWorld()
{
    maps.host = {};
}
extern "C" int VR_HostsWorld()
{
    return maps.host.phase == HostWorld::Active;
}
extern "C" int VR_ReplicaWorldReady()
{
    return maps.remote.world != nullptr;
}
extern "C" void VR_SetReplicaWorld(qmodel_s* model, unsigned flags, int ready)
{
    maps.remote = {model, ready ? model : nullptr, flags};
}

namespace qvr
{
qmodel_s* hull::carvedWorldModel()
{
    return maps.host.phase == HostWorld::Active ? maps.host.world : maps.remote.world;
}
namespace mapresources
{
const qmodel_s* world()
{
    return hull::carvedWorldModel();
}
const qmodel_s* brushWorld()
{
    return maps.host.world ? maps.host.world : maps.remote.world;
}
const qmodel_s* precache()
{
    const auto* map = world();
    return map ? map : maps.remote.precache;
}
bool isReplica(const qmodel_s* map)
{
    return maps.host.phase != HostWorld::Active && map && maps.remote.world == map;
}
bool vrModels()
{
    const unsigned flags = maps.host.phase != HostWorld::Absent ? maps.host.flags : maps.remote.flags;
    return (flags & PRFL_QUAKEVR) != 0;
}
} // namespace mapresources
} // namespace qvr
