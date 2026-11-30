// game_bicore.h -- the engine's value cores of the hottest builtins (docs/vr-port/GAME_CPP_IDIOMS.md step 5): each is
// its PF_*'s work on values (pr_cmds.c / world.c), the PF_* now reading OFS_PARM* into it and writing its result to
// OFS_RETURN. game_bi.h's wrappers of the table's `core` builtins call these directly (no OFS_PARM stores; the value
// still left in OFS_RETURN for the readers after a bare call).
#pragma once

#include "game_types.h"

namespace game::bi::core
{
} // namespace game::bi::core
