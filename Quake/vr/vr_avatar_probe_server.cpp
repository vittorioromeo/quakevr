#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "vr_hull.hpp"
#include "vr_progs.hpp"
#include "vr_avatar_probe.hpp"

namespace qvr::avatar::detail
{
Hull probeSlotHull(int slot)
{
    if (!sv.active || slot < 0 || slot >= svs.maxclients || !svs.clients)
        return {};
    const auto& c = svs.clients[slot];
    if (!c.active || !c.edict)
        return {};
    progs::ServerVm vm;
    return {true, hull::isProne(c.edict), hull::isCrouched(c.edict), hull::proneOnBack(c.edict)};
}
} // namespace qvr::avatar::detail
