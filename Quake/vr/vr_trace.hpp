// vr_trace.hpp -- client-side traces against the world, through the local server.
//
// Hands, weapons, the crosshair and the teleport aim collide with the level. Ironwail's
// client has no collision world of its own, so traces go through the local server (as the
// old engine did) while hosting, which covers single player; a remote client (multiplayer,
// another machine's server) traces its own copy of the map instead (move: the world, the
// moving brush models it has). Where a line or box reaches a carve (vr_geomod.hpp), the client's own traces here (move,
// world, worldOnly, playerBoxFits, clientContents) meet the carved world as SV_Move does: the server's on the host, a
// remote client's replica (vr_geomod_net.cpp worldTrace; geomodcltrace).

#pragma once

#include "q_types.h"
#include <glm/vec3.hpp>
#include "q_defs.h"
#include "bspfile.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "vr_engine_server.hpp"

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_api_core.h"


namespace qvr::worldtrace
{

// A box swept from `start` to `end`, ignoring the local player (or, `pass` above 0, that edict and what it owns
// instead). Not hosting (a remote client: B3d), the client's own map: the world, the lifts, doors and platforms it has
// (not rotated; never `pass`), by the hull SV_Move picks for the box's size; no portals, hit models, monsters or players
// whatever `type` (the client has no solidity of its entities); `ent` always null. Nothing without a map, nor in a demo.
[[nodiscard]] za::Optional<trace_t> move(
    const glm::vec3& start,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    const glm::vec3& end,
    int              type,
    int              pass = 0);

// A line as the shots go (QC's MOVE_PORTALS tracelines, one crossing for both: vr_portals.cpp crossGates): a point
// from `start` towards `end` (`type` as move's, the local player passed), on through the teleporters it crosses, with
// vr_portals_walk on. `seen`: where it stops as seen from `start`, on the line at the share of its length it went (past
// a gate: where the view through the gate shows what it hit; what flatscreen's guns aim at); `at`: where that is in the
// world (the far room's). Neither crossing a gate: both endPos, as move gives. On a remote client (not hosting), traces
// against its map, moving brushes and other players' drawn shapes without crossing gates. The gate links and
// other entities' solidity are server-only. Nothing without a map or during demo playback.
struct ShotStop
{
    glm::vec3 seen{0.f};
    glm::vec3 at{0.f};
    int       gates = 0; // the gates it went through
};
[[nodiscard]] za::Optional<ShotStop> shotLine(const glm::vec3& start, const glm::vec3& end, int type);

// A line through the world's geometry and, with `brushEntities`, the moving brush models the
// client has (lifts, doors, platforms; not rotated), from the client's own data: works without
// the local server; with `ownFiles` also those whose models are files of their own (a func_wall of
// maps/vr_proptable.bsp: the firing range's prop table), but never the entities `skipA` and
// `skipB` (the props the hands hold: a held explosive box is a model of its own file, and a line
// from the hand to its corners met the box itself). Never the things lying round (rigid bodies: the
// health, ammo and explosive boxes) nor a model drawn scaled or offset: their hulls are their models'
// own, unscaled and unturned, not what is drawn. `line` is how far along the world alone it
// gets, 0..1. `hitEntity`: the client entity the line stopped at (0: the world, or nothing).
[[nodiscard]] trace_t world(const glm::vec3& start,
                            const glm::vec3& end,
                            bool             brushEntities = true,
                            bool             ownFiles      = false,
                            int              skipA         = 0,
                            int              skipB         = 0,
                            int*             hitEntity     = nullptr);
// world() in its two parts (questopt5-7: a caller keeps the world's part, which never changes for the same line): the
// world's geometry alone, then `tr` (that part's) cut short by the moving brush models as world() does.
// world(s, e) == withBrushEntities(worldOnly(s, e), s, e).
[[nodiscard]] trace_t worldOnly(const glm::vec3& start, const glm::vec3& end);
[[nodiscard]] trace_t withBrushEntities(
    trace_t          tr,
    const glm::vec3& start,
    const glm::vec3& end,
    bool             ownFiles  = false,
    int              skipA     = 0,
    int              skipB     = 0,
    int*             hitEntity = nullptr);
[[nodiscard]] float line(const glm::vec3& start, const glm::vec3& end);

// A line through the local server's world (SV_Move with a point box, MOVE_NOMONSTERS by default) passing the current
// VM's world entity, or `pass` exactly (null passes nothing). The caller has the server's VM current and is hosting.
[[nodiscard]] inline trace_t serverLine(const glm::vec3& a, const glm::vec3& b, edict_t* pass, int type = MOVE_NOMONSTERS)
{
    vec3_t s{a.x, a.y, a.z}, e{b.x, b.y, b.z}, zero{0.f, 0.f, 0.f};
    return SV_Move(s, zero, zero, e, type, pass);
}

[[nodiscard]] inline trace_t serverLine(const glm::vec3& a, const glm::vec3& b)
{
    return serverLine(a, b, qcvm->edicts);
}

// Point contents. `contents`: the local server's (SV_PointContents: a current reads as water; the caller is hosting).
// `clientContents`: the client's map's leaf at p (currents and sky as they are; CONTENTS_EMPTY without a map).
// `liquidContents`: either one's (`client`) with the liquid brush entities' too (VR_LiquidContents: a func_water's).
// The one rule of what is liquid, for every site, server or client (his decision D3): water, slime and lava, and a
// current (CONTENTS_CURRENT_*) is water; the sky is never a liquid (isLiquid, liquidKind).
[[nodiscard]] inline int contents(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return SV_PointContents(v);
}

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
    return VR_LiquidContents(world, v, c);
}

// (Inside a carve's box, the carved world's: VR_GeomodPointContents, the server's own or a remote client's replica.)
[[nodiscard]] int clientContents(const glm::vec3& p);

// `p` in the client's map's solid or its sky's volume (clientContents).
[[nodiscard]] inline bool clientSolid(const glm::vec3& p)
{
    const int c = clientContents(p);
    return c == CONTENTS_SOLID || c == CONTENTS_SKY;
}

// The third-person cameras' sweep (flattp's and the desktop window's spectator view): how far from `from` towards `to`
// a ball of radius `r` gets through world() (five lines: the middle one and four r off it), less r: the camera's room.
// A side line starting in a wall is left out (the eye is that near it; the middle line decides); the middle one: 0.
// A side line whose start is nearer a wall than r across from the middle one's is drawn in to just short of it (the
// ball as thin as the room it starts in on that side): a leg along or away from a wall it starts by is clear. A side
// line's hit on a surface it meets at under 30 degrees (grazes) is no stop: keepOff eases the camera off that surface.
[[nodiscard]] float ballClearAlong(const glm::vec3& from, const glm::vec3& to, float r);

// The camera at `cam` (out from `eye`) eased off the surfaces within `r` across its line (four lines square to it, the
// ball's side lines): pushed out along their normals to `r` off them (at most `r` in all), unless that puts it in a
// wall or out of the eye's sight; then `cam` as it was. The third-person cameras run it after ballClearAlong.
[[nodiscard]] glm::vec3 keepOff(const glm::vec3& eye, const glm::vec3& cam, float r);

// A camera in the sky's volume or a wall the sweep's lines missed (a sliver between them): `cam` drawn in towards `eye`
// (halving, at most 6 times) till it isn't (clientSolid); still in one: `eye`.
[[nodiscard]] glm::vec3 pullOutOfSolid(const glm::vec3& eye, glm::vec3 cam);

[[nodiscard]] inline int liquidContents(const glm::vec3& p, bool client)
{
    vec3_t v{p.x, p.y, p.z};
    if (client)
    {
        return cl.worldmodel ? VR_LiquidContents(cl.worldmodel, v, Mod_PointInLeaf(v, cl.worldmodel)->contents)
                             : CONTENTS_EMPTY;
    }
    return VR_LiquidContents(sv.worldmodel, v, SV_PointContents(v));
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

// Whether the player's box (Quake's hull 1) moves from `start` to `end` through the world's
// geometry unblocked, from the client's own data.
[[nodiscard]] bool playerBoxFits(const glm::vec3& start, const glm::vec3& end);

// The client's entities that may be lifts, doors and platforms: brush models not the world's, in the newest message
// (kept per message; main thread, as cl_entities), in their numbers' order.
[[nodiscard]] const za::Vector<int>& brushModelEntities();

[[nodiscard]] inline glm::vec3 endPos(const trace_t& tr)
{
    return {tr.endpos[0], tr.endpos[1], tr.endpos[2]};
}

[[nodiscard]] inline glm::vec3 normal(const trace_t& tr)
{
    return {tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
}

} // namespace qvr::worldtrace
