#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "edict.h"
#include "server.h"
#include "vr_hull.hpp"
#include "vr_progs.hpp"
#include "vr_avatar_probe.hpp"

namespace qvr::avatar::detail
{
Hull probeHull(int seat)
{
    auto* player = progs::loopbackPlayer(seat);
    if (!player)
        return {};
    progs::ServerVm vm;
    return {true, hull::isProne(player), hull::isCrouched(player), hull::proneOnBack(player)};
}
} // namespace qvr::avatar::detail
