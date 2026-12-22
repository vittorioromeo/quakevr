// World-model queries and value helpers independent of a server or client view.
#pragma once

#include <glm/vec3.hpp>
#include "q_types.h"
#include "q_defs.h"
#include "bspfile.h"
#include "edict.h"
#include "gl_model.h"
#include "world.h"
#include "vr_api_core.h"

namespace qvr::worldtrace
{
// `contents`' rule on the given world model, reading no server global (sv.worldmodel changes at a map load): any
// thread, while that model lives (the navmesh's tile builds on the pool, joined before the hunk goes: VR_OnClearMemory).
[[nodiscard]] inline int contentsOf(qmodel_t* world, const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    int    c = SV_HullPointContents(&world->hulls[0], 0, v);
    if (c <= CONTENTS_CURRENT_0 && c >= CONTENTS_CURRENT_DOWN)
    {
        c = CONTENTS_WATER;
    }
    // Door frames compare the compiled hull with the carved world. Navigation workers must
    // also stay off mutable flood cells, even when building tiles for the current map.
    return c == CONTENTS_SOLID ? c : VR_LiquidContents(world, v, c);
}

// The liquid contents `c` is: CONTENTS_WATER (a current too), _SLIME or _LAVA; 0 for anything else (the sky, a solid).
[[nodiscard]] constexpr int liquidKind(int c)
{
    return c <= CONTENTS_WATER && c >= CONTENTS_LAVA ? c
           : c <= CONTENTS_CURRENT_0 && c >= CONTENTS_CURRENT_DOWN
               ? CONTENTS_WATER
               : 0;
}

[[nodiscard]] constexpr bool isLiquid(int c)
{
    return liquidKind(c) != 0;
}

// The liquid the map was compiled with at `p` (liquidKind's; 0: none), its floods left out; a teleporter's brush, water
// in the BSP, is none. Any thread.
[[nodiscard]] inline int compiledLiquid(const qmodel_t* world, const glm::vec3& p)
{
    vec3_t         v{p.x, p.y, p.z};
    const mleaf_t* leaf = Mod_PointInLeaf(v, const_cast<qmodel_t*>(world));
    const int      kind = liquidKind(leaf->contents);
    return kind && !VR_TeleporterInLeaf(world, leaf, v) ? kind : 0;
}

[[nodiscard]] inline glm::vec3 endPos(const trace_t& tr)
{
    return {tr.endpos[0], tr.endpos[1], tr.endpos[2]};
}

[[nodiscard]] inline glm::vec3 normal(const trace_t& tr)
{
    return {tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
}

} // namespace qvr::worldtrace
