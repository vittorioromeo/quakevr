#include "vr_map_resources.hpp"
#include "vr_map_publish.h"
#include "vr_host_status.h"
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
    qvr::svstatus::Source info;
    HostWorld             host;
    Replica               remote;
    qvr::mem::Reset       reset{"map resources",
                                qvr::mem::ResetEvent::ClientWorld,
                                qvr::mem::ResetPhase::State,
                                qvr::mem::Reset::ClearValue{},
                                remote};
};
qvr::mem::Process<Maps> maps;
} // namespace

namespace qvr::svstatus
{
void bind(const Source& source)
{
    maps.info = source;
}
const Queries& queries()
{
    return maps.info.details;
}
Status local()
{
    const Source& info   = maps.info;
    const bool    active = info.active && *info.active;
    return {active,
            active && *info.paused,
            active && *info.stands,
            VR_HostCapacity(),
            info.time ? *info.time : 0.,
            info.name,
            active ? *info.edicts : 0,
            info.noMonsters && *info.noMonsters,
            active && *info.changelevelIssued};
}
bool Status::onMap(const char* name) const
{
    return active && !q_strcasecmp(mapName, name);
}

} // namespace qvr::svstatus

extern "C" const vr_death_menu_t* VR_DeathMenu()
{
    return &maps.info.death;
}
extern "C" const char* VR_HostModelName()
{
    return maps.info.modelName;
}
extern "C" int VR_HostCapacity()
{
    return maps.info.capacity ? *maps.info.capacity : 0;
}
extern "C" int VR_HostCapacityLimit()
{
    return maps.info.limit ? *maps.info.limit : 0;
}
extern "C" const char* VR_HostMapName()
{
    return maps.info.name;
}
extern "C" int VR_HostHasSave()
{
    return maps.info.lastSave[0] != 0;
}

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

extern "C" int VR_AllowLatePrecache()
{
    return maps.info.vrProgs && *maps.info.vrProgs;
}

extern "C" int VR_ArenaNoSave()
{
    return qvr::svstatus::local().onMap("vrarena") || qvr::svstatus::queries().arenaRuns();
}
