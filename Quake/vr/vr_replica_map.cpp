#include "vr_api_proto.h"
#include "vr_replica_publish.hpp"
#include "vr_brushlight.hpp"
#include "vr_brushes.hpp"

namespace qvr
{
extern "C" void VR_ReplicaMap(int seat, qmodel_s* model, unsigned flags, int ready)
{
    if (seat != 0)
        return;

    // Disconnect and demo stop can unpublish the map well before ClientWorld
    // reset. A lighting worker can still be between looking up its brushes
    // and tracing their hull. Stop readers while both still name the same map.
    if (VR_ReplicaWorldReady())
    {
        brushes::syncLayouts();
        brushlight::sync();
    }
    VR_SetReplicaWorld(model, flags, ready);
}

} // namespace qvr
