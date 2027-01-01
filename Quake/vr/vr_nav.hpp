// vr_nav.hpp -- navmesh pathfinding for walking monsters (docs/vr-port/NAVMESH.md): Recast builds a navmesh of the
// server's map at its load for each monster size class (the widths the monsters move with, vr_hull's moveSize, at
// Quake's heights) from vr_hull's convex brushes (clip brushes included), tiled on the game's pool and kept on disk
// (cache/navmesh); Detour finds a chasing monster's path to its foe, and the QC's chase (VR_AI_MoveToGoal) steps toward
// the path's next corner with Quake's own walkmove (navsteer). Doors, lifts and trains are left out of the mesh and
// block the floor they stand on while they do. vr_nav 0: Quake's chase as before.

#pragma once
#include "Zancle/Base/SizeT.hpp"

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "edict.h"

namespace qvr::brushes
{
struct Brush; // (vr_brushes.hpp): a runtime brush, passed by reference to addBrushObstacle below
} // namespace qvr::brushes

namespace qvr::nav
{

// VR_ServerInit: the vr_nav_* commands.
void init();

// VR_OnSpawnServerAfterLoad: the map's geometry gathered, the size classes of the monsters it spawned built on the pool.
void afterLoad();

// VR_OnClearMemory, before the hunk goes (every map load, a failed one too): the builds and props' batches still on the
// pool joined (they read the old world's model) and the navmeshes forgotten.
void finishLoads();
// The shipped cache's generation run (vr_prepare.cpp, -preparemaps), before it ends a map: the size classes' builds
// still on the pool joined and their files written (a build is otherwise joined by a monster's first path, which may
// not come while the map is in play). Main thread.
void                    finishBuilds();
[[nodiscard]] za::SizeT geometryBytes(); // the map gathered for the builds (vr_memstats)

// Builtin navsteer(monster, goal): the yaw (degrees, 0..360) toward the next corner of the monster's path to the goal's
// feet, or -1 when the chase should stay Quake's (vr_nav 0, no navmesh for its size yet, off the mesh, no path, or the
// goal in a straight line on the mesh).
[[nodiscard]] float steer(edict_t* ent, edict_t* goal);
// Builtin navlink(monster): what its last steer asks besides the yaw: 0 walk (walkmove), 1 walk off the ledge (a drop
// link: where walkmove stops at the edge, the QC lets it step off and fall), 2 stand (waiting for a lift, riding one,
// or in the air off a ledge).
[[nodiscard]] int action(const edict_t* ent);

// Whether a monster's path means to ride this lift from where it is now: its ride link under way or waited for, the
// lift at the stop it boards at, not yet stepping off. A monster on a lift's trigger sends it off only then
// (plats.cpp plat_center_touch: one that rode it down and stays on it, fighting, never sends it back up; his VR note
// e1m1_2026-11-30_17-11-03).
[[nodiscard]] bool wantsRide(const edict_t* ent, const edict_t* mover);

// Builtin navreach(monster, goal): 1 if its class's navmesh has a whole path from its feet to the goal's (vr_nav on), 0
// if not, -1 if there is no navmesh for it (yet), vr_nav is off or it isn't a walker. (QC VR_NAV_MeleeOff.)
[[nodiscard]] float reach(edict_t* ent, edict_t* goal);

// A follower's path corner (vr_navfollow.cpp): where (Quake's space, on the floor) and the link it begins. A
// teleporter's or a lift's start is followed by a corner of the same kind where the walk goes on: the trigger's middle
// (walked into), the lift's middle on its top (stood on till it carries him).
enum class LinkKind : unsigned char
{
    none = 0,
    drop = 1, // walks off the ledge
    ride = 2, // a lift
    tele = 3, // a teleporter
};
struct PathCorner
{
    glm::vec3 at{0.f};
    LinkKind  link = LinkKind::none;
};

// A follower's path (a player's, vr_nav_follow; later a bot's): the straight corners of the navmesh path for `self`'s
// size (vr_hull's moveSize: a player's 32 x 56) from `from` to `to` (feet), at most `max` (the first where it stands).
// Doors and lifts don't block it (a player opens a door by walking at it); drops, lifts (vr_nav_lifts) and teleporters
// are the monsters' links. -> the count; -1 no navmesh for that size yet (its build started), vr_nav 0 or no map; 0 its
// feet or the goal off the mesh. `partial`: the path stops short of the goal (no way there on the mesh). `doors` false:
// a shut door, or a lift, blocks it, as it does a chasing monster's.
[[nodiscard]] int followPath(const edict_t*   self,
                             const glm::vec3& from,
                             const glm::vec3& to,
                             PathCorner*      out,
                             int              max,
                             bool&            partial,
                             bool             doors = true);

// Each server frame (VR_PhysicsFrameEnd, the server's VM current): the movers' and the props' tick (props as obstacles:
// their rests looked at, their tiles' rebuilds started and joined), whether or not anything chases.
void serverFrame();
// Each server frame (VR_PhysicsFrameEnd, first, whether or not rigid bodies run): counted, the clock the pool jobs'
// results land by (vr_nav_job_frames, vr_nav_build_frames: on a fixed frame after their start, whatever the CPU's load).
void countFrame();

// Builtin navobstacles(what): props as obstacles (vr_nav_props), looked at now: 0 what is left to do (props coming to
// rest that may block, tiles waiting for their rebuild, rebuilds on the pool: 0 when the mesh is current), 1 props
// blocking, 2 rebuild batches done, 3 tiles rebuilt or given back since the map's load; 4 the batches' pool time in
// all (ms), 5 the worst batch's, 6 the worst batch's put-in on the main thread. The carve (geomodnav: the tiles a
// carve reaches built again from the carved world): 7 its boxes met, 8 tiles flagged by it, 9 tiles rebuilt for it,
// 10 batches with any, 11 the pool's mean ms a tile, 12 the worst tile's, 13 the worst snapshot's (main thread), 14 the
// worst put-in of such a batch (main thread), 15 the static brush entities' brushes the latest snapshot's carve
// replaced with their pieces (geomodents' func_walls).
[[nodiscard]] float obstacles(int what);

// A runtime brush (a destructible chunk, a toolgun brush, a ladder: func_qvr_brush) as a navmesh obstacle (M3;
// DEFORMATION.md): its convex footprint is cut out of the tiles it reaches, as a blocking prop's is (NAVMESH.md 14),
// and those tiles rebuild in the props' batches. Made when the brush is made or changed (brushes::create / change),
// gone when it is removed (brushes::remove); the mesh itself never holds one (its model is not the world's). A no-op
// for a brush with no usable footprint, and until a class's mesh is up (the marks are seeded when it is). A carved
// world's piece (vr_geomod.hpp) is no obstacle: the tiles it reaches are flagged and rebuilt from the carved world, its
// pieces as real geometry (geomodnav, NAVMESH.md 26).
// carvefast4: `lo`, `hi`: its bounds when the caller has them (a world piece's model built in world space holds the
// very numbers: brushes' install, hundreds a commit), null: worked out here from its faces.
void addBrushObstacle(const brushes::Brush& b, const glm::vec3* lo = nullptr, const glm::vec3* hi = nullptr);
void removeBrushObstacle(int id);

// The view's debug draws (vr_nav_debug): the navmesh round `view`, and with 2 the monsters' paths.
void debugDraw(const glm::vec3& view);

} // namespace qvr::nav
