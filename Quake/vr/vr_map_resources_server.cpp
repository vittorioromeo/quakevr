#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "protocol.h"
#include "vr_api_proto.h"
#include "vr_api_core.h"
#include "vr_map_resources.hpp"
#include "vr_map_authority.h"
#include "vr_hull.hpp"
#include "vr_brushlight.hpp"
#include "vr_brushes.hpp"
#include "vr_shared_world.hpp"

namespace qvr
{
namespace
{
struct Replica
{
    qmodel_t* precache{};
    qmodel_t* world{};
    unsigned  flags{};
};
seat::SharedWorld<Replica, seat::Replication::Replicated, mem::ResetEvent::ClientWorld> replica{"map resources"};
} // namespace

extern "C" void VR_ReplicaMap(int seat, qmodel_t* model, unsigned flags, int ready)
{
    if (seat != 0)
        return;

    // Disconnect and demo stop can unpublish the map well before ClientWorld
    // reset. A lighting worker can still be between looking up its brushes
    // and tracing their hull. Stop readers while both still name the same map.
    if (replica.get().world)
    {
        brushes::syncLayouts();
        brushlight::sync();
    }
    replica.get() = {model, ready ? model : nullptr, flags};
}

qmodel_t* hull::carvedWorldModel()
{
    return sv.active ? sv.worldmodel : replica.get().world;
}

namespace mapresources
{

const qmodel_t* world()
{
    return hull::carvedWorldModel();
}

const qmodel_t* brushWorld()
{
    return sv.worldmodel ? sv.worldmodel : replica.get().world;
}

const qmodel_t* precache()
{
    const auto* map = world();
    return map ? map : replica.get().precache;
}

bool isReplica(const qmodel_t* map)
{
    return !sv.active && map && replica.get().world == map;
}

bool vrModels()
{
    // Server spawn can create shapes before the local client has signed on.
    // Never use the previous connection's flags for those shapes.
    const auto& server  = sv;
    const bool  hosting = server.active || (server.state == ss_loading && qcvm == &server.qcvm);
    return ((hosting ? server.protocolflags : replica.get().flags) & PRFL_QUAKEVR) != 0;
}
} // namespace mapresources
} // namespace qvr

extern "C" int VR_HostsWorld(void)
{
    return sv.active != 0;
}
