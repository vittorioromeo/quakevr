// vr_trace_client.hpp -- traces for both hosted and remote views.
//
// Hands, weapons, the crosshair and the teleport aim collide with the level. Ironwail's
// client has no collision world of its own, so traces go through the local server (as the
// old engine did) while hosting, which covers single player; a remote client (multiplayer,
// another machine's server) traces its own copy of the map instead (move: the world, the
// moving brush models it has). Where a line or box reaches a carve (vr_geomod.hpp), the client's own traces here (move,
// world, worldOnly, playerBoxFits, clientContents) meet the carved world as SV_Move does: the server's on the host, a
// remote client's replica (vr_geomod_net.cpp worldTrace; geomodcltrace).

#pragma once

#if defined(QVR_SERVER_TU) || defined(QVR_SHARED_TU)
    #error "Client-only header included by server code"
#endif

#include "vr_trace_common.hpp"
#include "vr_trace_hosted.hpp"
#include "client.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/Optional.hpp"

namespace qvr::worldtrace
{
// Visual foot placement, never collision authority.
[[nodiscard]] bool footholdProp(const glm::vec3& from, const glm::vec3& to, box3d::PropHit& hit, bool& inside);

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
[[nodiscard]] za::Optional<ShotStop> shotLine(const glm::vec3& start, const glm::vec3& end, int type);

// While one lives the caller only traces: no server tick, no message read, nothing drawn or moved. The lines past the
// same monsters then cost little (hitmodel::standStill), their answers the same. Not one inside another.
struct StandStill
{
    StandStill();
    ~StandStill();
    StandStill(const StandStill&)            = delete;
    StandStill& operator=(const StandStill&) = delete;

private:
    bool on;
};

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

// Drawn origin of a brush returned by the current view's trace above.
[[nodiscard]] glm::vec3 brushOrigin(int hitEntity);

// Two-point callback for shared simulation (client BSP and brush entities).
[[nodiscard]] inline trace_t clientLine(const glm::vec3& a, const glm::vec3& b)
{
    return world(a, b);
}

// world() in its two parts (questopt5-7: a caller keeps the world's part, which never changes for the same line): the
// world's geometry alone, then `tr` (that part's) cut short by the moving brush models as world() does.
// world(s, e) == withBrushEntities(worldOnly(s, e), s, e).
[[nodiscard]] trace_t worldOnly(const glm::vec3& start, const glm::vec3& end);

// What worldOnly's answer hangs on besides the line: the carves' boxes and the pieces in their place. A caller that keeps
// an answer keeps this with it and traces again when it differs. It changes a few times a blast, not from frame to frame.
struct WorldKey
{
    unsigned boxes{};
    za::U32  pieces{};
    bool     meetsPieces{};
    bool     operator==(const WorldKey&) const = default;
};
[[nodiscard]] WorldKey worldKey();

// Cached world-only queries anchored at one point. Callers with a batch of
// traces can supply the same world snapshot for the entire batch.
struct WorldPoint
{
    glm::vec3 position{0.f};
    WorldKey  world{};

    WorldPoint() = default;
    constexpr WorldPoint(const glm::vec3& p, WorldKey w) : position{p}, world{w}
    {
    }
    bool operator==(const WorldPoint&) const = default;
};

// For a caller with many lines while nothing moves (a frame's blob shadows: ~200 lines, each past every door and lift of
// the map): the moving brush models world() meets, their boxes as they stand now, gathered once.
// withBrushBoxes(tr, s, e, boxes) == withBrushEntities(tr, s, e).
struct BrushBox
{
    glm::vec3 mins;
    glm::vec3 maxs;
    glm::vec3 origin;
    qmodel_t* model;
};
void brushBoxes(za::Vector<BrushBox>& boxes);
[[nodiscard]] trace_t withBrushBoxes(trace_t tr, const glm::vec3& start, const glm::vec3& end, const za::Vector<BrushBox>& boxes);

[[nodiscard]] trace_t withBrushEntities(
    trace_t          tr,
    const glm::vec3& start,
    const glm::vec3& end,
    bool             ownFiles  = false,
    int              skipA     = 0,
    int              skipB     = 0,
    int*             hitEntity = nullptr);
[[nodiscard]] float line(const glm::vec3& start, const glm::vec3& end);

// (Inside a carve's box, the carved world's: VR_GeomodPointContents, the server's own or a remote client's replica.)
[[nodiscard]] int clientContents(const glm::vec3& p);

// `p` in the client's map's solid or its sky's volume (clientContents).
[[nodiscard]] inline bool clientSolid(const glm::vec3& p)
{
    const int c = clientContents(p);
    return c == CONTENTS_SOLID || c == CONTENTS_SKY;
}

// Whether a line from `p` along `way` (a unit vector) meets the sky before anything of the map or its brushes: no roof
// that way. False from inside a solid. (A line goes through the sky's volume, which is no solid, and stops on the solid
// behind it: the sky is what it was in just before.)
[[nodiscard]] inline bool seesSky(const glm::vec3& p, const glm::vec3& way)
{
    if (clientSolid(p))
    {
        return false;
    }
    const trace_t   tr = clientLine(p, p + way * 8192.f);
    const glm::vec3 end{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
    return tr.fraction < 1.f &&
           (clientContents(end - way * 0.5f) == CONTENTS_SKY || clientContents(end + way * 2.f) == CONTENTS_SKY);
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

// Also includes liquid brush entities on the client's map.
[[nodiscard]] inline int clientLiquidContents(const glm::vec3& p)
{
    vec3_t v{p.x, p.y, p.z};
    return cl.worldmodel ? VR_LiquidContents(cl.worldmodel, v, Mod_PointInLeaf(v, cl.worldmodel)->contents) : CONTENTS_EMPTY;
}

// Whether the player's box (Quake's hull 1) moves from `start` to `end` through the world's
// geometry unblocked, from the client's own data.
[[nodiscard]] bool playerBoxFits(const glm::vec3& start, const glm::vec3& end);

// The client's entities that may be lifts, doors and platforms: brush models not the world's, in the newest message
// (kept per message; main thread, as cl_entities), in their numbers' order.
[[nodiscard]] const za::Vector<int>& brushModelEntities();

} // namespace qvr::worldtrace
