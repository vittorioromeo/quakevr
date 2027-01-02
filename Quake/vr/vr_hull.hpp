// vr_hull.hpp -- a player narrower than Quake's hull 1 against the map, on unmodified maps (vr_hull_width;
// docs/vr-port/HULLS.md). Quake's maps carry their clipping hulls precompiled for two box sizes (hull 1: 32x32x56,
// hull 2: 64x64x88), so the player stands 16 units off every wall. At a map's load the world's and its brush models'
// solid space is rebuilt from hull 0 (the drawing BSP) as convex brushes, one per solid leaf, with Quake 2's bevels;
// a box of any size is then swept against them as Quake 2 does (the tree walked with the box's extent, each solid
// leaf's brush clipped), with Quake's trace results (startsolid, allsolid, the 1/32 unit back-off).
//
// The moves meet the map with a clipping hull compiled at load for the width from the same brushes grown by the box
// (qbsp's way), traced by Quake's own SV_RecursiveHullCheck (the sweep, as vr_hull_method 0, retired 2026-10-16: it
// stays for the portals' clipping and vr_hull_bench).
//
// Only the player's own box (a client's move with a 32-wide box, the height kept at hull 1's 56) is narrowed: against
// the world and every brush model (its submodels, external .bsp models) with vr_hull_width, and against other entities'
// boxes (monsters, players, solid boxes; both ways: a body moving into a player meets its narrower box too) with
// vr_hull_ent_width. Shots, missiles and precise hits meet Quake's 32 box; items and triggers are touched with it.
// Off (vr_hull_width 0, vr_hull_ent_width 0 or -1) nothing is built and every trace is Quake's.

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"
#include "world.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"
#include "Zancle/Vocabulary/Span.hpp"

namespace qvr::cells
{
struct Index;
}

namespace qvr::hull
{

inline constexpr float minWidth = 8.f, maxWidth = 32.f;

// Zero selects the stock player box. Negative entity widths inherit the map setting.
[[nodiscard]] constexpr float entityWidth(float world, float entities)
{
    const float w = entities < 0.f ? world : entities;
    return w > 0.f ? za::clamp(w, minWidth, maxWidth) : 0.f;
}

// VR_ServerInit: the vr_hull_stats and vr_hull_bench commands, the setting's callback.
void init();
void registerDiagCommands(); // the hull tests and benches (vr_hull_diag.cpp)
// vr_hull_holes_show: the gap blockers drawn round the view, and their counts in front of it (vr_hull_holes.cpp).
void holesDebugDraw(const glm::vec3& view, float yaw);

// The map load's builds on the game's thread pool, made while the server spawns the map: VR_OnSpawnServerBeforeLoad
// starts the map as brushes and the player's compiled hull, VR_OnEntitySpawned each monster width's hull as the first
// monster of that width spawns (VR_OnSpawnServerSpawned any left).
// finishLoads joins all readers before the map goes away, cancelling unfinished monster builds unless `cancel` is
// false. Completed trees match the build on one thread and can be kept for reload.
void beforeLoad();
void entitySpawned(const edict_t* ent);
void spawned();
void finishLoads(bool cancel = true);
// VR_OnClearMemory, before the map's memory goes: its brushes and compiled hulls kept for a load of the same map (its
// BSP's content: a death's reload, restart, a save of it, a changelevel back), vr_hull_keep maps of them.
void keepForReload();

// VR_OnSpawnServerAfterLoad: the server's map rebuilt as brushes (with vr_hull_width on; else on first use).
void afterLoad();
// The installer's preparation run (vr_prepare.cpp, its hulls' step) and the shipped cache's (-preparemaps): every tree
// compiled is written to the disk cache, not only those that took 25 ms (a Quest takes several times the PC's; Setup
// copies the files there; a faster exe skipped trees near the bar).
void setWriteEveryTree(bool on);

// SV_Move: true if this move meets BSP models with the narrower box (a client's own 32-wide box), filled in
// (mins and maxs are the move's).
[[nodiscard]] bool moveBox(const edict_t* passedict, const float* mins, const float* maxs, float* boxMins, float* boxMaxs);

// SV_Move: true if this move meets other entities' boxes with the narrower box (vr_hull_ent_width), filled in.
[[nodiscard]] bool entBox(const edict_t* passedict, const float* mins, const float* maxs, float* boxMins, float* boxMaxs);

// A player's box as a body moving into it (mover; null: none) meets it: true if narrowed, filled in.
[[nodiscard]] bool touchBox(const edict_t* touch, const edict_t* mover, float* boxMins, float* boxMaxs);

// The navmesh (vr_nav.cpp): the server map's solid space as the convex brushes this file rebuilt (hull 0's solid leaves,
// and with `clips` the world's recovered clip brushes), for the world's model `sub` (0 the world, i its "*i"), in the
// model's own space. Each brush is `count` planes from `first` in `planes` (normal xyz, distance w: inside is
// dot(normal, p) < w; a clip brush's floor and top faces stand at its box centres' height for Quake's 32 box). Main
// thread; false without a server map.
struct NavBrush
{
    int  first, count;
    bool clip;
};
[[nodiscard]] bool navSolids(int sub, bool clips, za::Vector<glm::vec4>& planes, za::Vector<NavBrush>& brushes);

// A walking monster's box against the map as it moves (vr_mhull: its class's width and Quake's height; else Quake's
// hull for its size): its width and height.
void moveSize(const edict_t* ent, float& width, float& height);

// A monster's corners for SV_CheckBottom (vr_mhull_ledges): absMins..absMaxs narrowed to its width; true if narrowed.
[[nodiscard]] bool footprint(const edict_t* ent, float* absMins, float* absMaxs);

// A player's box as a shot or missile meets it: narrowed (vr_hull_hit_width) and, a bullet or missile (`projectile`),
// only up to the top of his head (vr_hull_hit_head). True if changed.
[[nodiscard]] bool hitBox(const edict_t* touch, float* boxMins, float* boxMaxs, bool projectile);

// SV_ClipMoveToEntity for a SOLID_BSP entity with moveBox's box (the compiled hull): false if not a brush model, or
// a brush model other than the world with vr_hull_brushmodels off: Quake's hull is used.
[[nodiscard]] bool clipBSP(const edict_t* ent,
                           const float*   start,
                           const float*   boxMins,
                           const float*   boxMaxs,
                           const float*   end,
                           trace_t&       trace,
                           bool           rocket);

// The client's lean recentring (worldtrace::playerBoxFits): the player's box, narrowed, from start to end in the
// world: 1 if it gets there, 0 if not, -1 when narrowing is off (Quake's hull 1 is used).
[[nodiscard]] int playerBoxFits(int seatIndex, qmodel_t* world, const glm::vec3& start, const glm::vec3& end);

// A remote client's prediction (vr_predict.cpp): the player's box `width` wide (the server's vr_hull_width; 0: Quake's
// 32) and `height` tall over his feet (crouchedHeight; 0: hull 1's) from start to end against `model` (the client's map
// `world` or one of its brush models, in the model's own space), as the server's SV_Move meets it (moveBox). False:
// width and height both 0 (Quake's hull 1), a server in this game (its map's brushes), or not the map's model.
[[nodiscard]] bool clientPlayerTrace(
    qmodel_t*    world,
    qmodel_t*    model,
    float        width,
    float        height,
    const float* start,
    const float* end,
    trace_t&     trace);

// A client's move received (vr_server.cpp): his crouch from his head's height over his feet: crouched
// when his eyes are under the crouched box's top (vr_crouch_height); standing again once they are back over it and the
// standing box fits where he is. flatscreenCrouch (vr_flatplay.cpp, vr_server.cpp): whether the flatscreen player's
// crouch key is held now -- his eyes stand under the tallest crouched box's top whatever he does, so his key, not their
// height, says whether he is crouched. True for a headset player, who crouches with his own head: nothing about him
// changes.
void updateCrouch(edict_t* ent, const glm::vec3& head, bool flatscreenCrouch, bool flatscreenProne = false);
// Whether a client has his crouched box (the box moveBox, entBox, touchBox and hitBox give him).
[[nodiscard]] bool isCrouched(const edict_t* ent);
// Whether a client lies down (vr_prone: updateCrouch; his box then vr_prone_height tall, a crouched box to the rest).
[[nodiscard]] bool isProne(const edict_t* ent);
// Whether a client lying down is on his back (lieback: his head looked up at the ceiling while lying; he then gets up
// at vr_prone_back_rise_eye, so raising his head and shoulders to see his legs keeps him lying).
[[nodiscard]] bool proneOnBack(const edict_t* ent);
// Whether a client has the lying box (its own slot), vr_prone on or not (switched off while lying under a low ceiling
// he keeps it until he can get up): the triggers' and the water's checks follow it (VR_HullTouchTop, VR_HullWaistZ).
[[nodiscard]] bool hasLyingBox(const edict_t* ent);
// His box's height over his feet while crouched or lying (moveBox's; 0: standing, Quake's hull 1).
[[nodiscard]] float crouchedHeight(const edict_t* ent);
// The local player (client 1 of this server) lying down: 1, 0; -1 with no server here (a client of another one).
[[nodiscard]] int localProne(int seatIndex);
// Whether the local player, lying down, could get up: the lowest crouched box fits where he is (updateCrouch's own test
// for the rise). True when he is not lying or there is no server here (nothing to ask: the server decides).
// Flat-screen play's ways out of lying down (vr_flatplay.cpp: the prone key, the crouch) ask it first.
[[nodiscard]] bool localRiseFits(int seatIndex);
// A client playing flat-screen (-flatscreenmode: .vr_flatscreen, as his last move said), and whether that move held his
// crouch key (protocol::moveFlatCrouchBit): the slide (vr_flatmove.cpp) starts from it, the lean's hit boxes need the first.
[[nodiscard]] bool isFlat(const edict_t* ent);
[[nodiscard]] bool flatCrouchHeld(const edict_t* ent);
// Flat-screen play's rise from a crouch (vr_flatplay.cpp pollKeysFlat): the highest the local player's eyes may stand
// over his feet in the box this server gives him -- his crouched box's top less flatEyeHeadroom (8), so the view never
// rises into a ceiling his box is kept under (updateCrouch, the key let go: standing if it fits, else the tallest
// crouched box that does, else the one he has: the headset's checks); -1 standing, while his crouch key holds him down
// (that box follows his own lowered eyes and is no ceiling to them), or no server here (no limit).
[[nodiscard]] float localEyeCap(int seatIndex);
// Standing up under a low ceiling (vr_lowceil; updateCrouch): a headset player lying or crouched whose real head rises
// into the ceiling over his box: 0 not, 1 lying (lie back down), 2 crouched (crouch back down). Held, he keeps his box
// and stays where he is (crouchSpeedMax 0, the arms' crawl, VR_ClientRoomscaleMove, VR_ClientTeleport).
[[nodiscard]] int heightHold(const edict_t* ent);
// Held, the height in the world over which his hands touch nothing (his box's top: a teleporter in the wall over a
// vent); 1e30 when not held.
[[nodiscard]] float heldReachTop(const edict_t* ent);
// The local player's (client 1 of this server; all 0 with no server here): the hold's kind, whether his eyes are past
// the ceiling or a wall seen from his box (the view darkened: vr_lowceil.cpp), his eyes' height over his feet, the
// ceiling's found (0: none) and his box's top.
struct LocalHold
{
    int   kind{0};
    bool  hidden{false};
    float eye{0.f};
    float ceiling{0.f};
    float top{0.f};
};
[[nodiscard]] LocalHold localHold(int seatIndex);
// SV_AirMove (vr_crouch_speed): the stick's most speed `maxspeed` for a client crouched (his eyes from updateCrouch under
// the tallest crouched box's top: down to vr_crouch_speed_scale of it 8 units under, never over 90% of the stealth AI's
// footsteps' speed, vr_stealth_run_speed), eased in and out over 0.25 s (one call a server frame); as it is standing.
[[nodiscard]] float crouchSpeedMax(edict_t* ent, float maxspeed);
// ... and a headset's real crouch's multiplier on every speed the stick asks (armsprint3: the walk and the arm-swing
// sprint slow too, not only the run's cap): 1 standing, lying or a flat screen's, down to vr_crouch_speed_scale fully
// crouched, eased with crouchSpeedMax's share (its last call's).
[[nodiscard]] float crouchStickScale(edict_t* ent);

// VR_ClientPreMove: vr_hull_walktest's random walk drives the first player (a test aid; nothing when not running).
void walkTestFrame(edict_t* ent);

// ---------------------------------------------------------------------------------------------------------------------
// The world carved (Path 3: vr_geomod.cpp; docs/vr-port/DEFORMATION.md, "Path 3"). The server map's own solid leaves
// (the world model's, not its submodels') as the brushes this file rebuilt; a carve promotes those in a box to runtime
// brushes, and the world's traces and contents that reach a promoted box then meet each promoted brush less the boxes.
// Main thread; all of them nothing (0, false, -1) without a server map.

// The world a carve is made in: the server's map here; with no server here, a remote client's own copy of the
// server's (connected: its replica of the server's carves, vr_geomod_net.cpp); null without either.
[[nodiscard]] qmodel_t* carvedWorldModel();

// How many world solid brushes there are; one of them: its leaf's contents (CONTENTS_SOLID or CONTENTS_SKY), its bounds,
// and its faces with area (the bevels left out), each f(outward normal, distance, its winding's points, their count).
[[nodiscard]] int worldSolidCount();
bool              worldSolid(int                                                                                    i,
                             int&                                                                                   contents,
                             glm::dvec3&                                                                            lo,
                             glm::dvec3&                                                                            hi,
                             za::FunctionRef<void(const glm::dvec3& n, double d, const glm::dvec3* pts, int count)> f);
// geomodents: the map's submodels' solid brushes follow the world's in the same index (worldSolid and the calls below
// take them; worldSolidCount counts the world's alone): how many in all, and submodel `sub`'s (*sub, 1..) first and
// count (false: none, or not in the index).
[[nodiscard]] int worldSolidTotal();
bool              subSolids(int sub, int& first, int& count);
// A static brush entity's trace with the carve (geomodents: its model *sub at the origin, unturned): its brushes, each
// carved one met as its pieces outside the boxes (setCarved's lists may hold its brushes). False without a server map
// or such a sub.
bool carvedSubTrace(int              sub,
                    const glm::vec3& start,
                    const glm::vec3& mins,
                    const glm::vec3& maxs,
                    const glm::vec3& end,
                    trace_t&         trace);
// craterfloor: ... its brushes as they are met now, each one's planes (xyz outward, w distance; its bevels too): the
// carved ones as their pieces outside the boxes, the others whole. False without a server map or such a sub.
bool carvedSubParts(int sub, za::FunctionRef<void(za::Span<const glm::dvec4> planes)> f);
// ... its bounds alone (no faces made: a search over all of them, vr_geomod's region and sky tests); false: no such one.
bool worldSolidBounds(int i, glm::dvec3& lo, glm::dvec3& hi);
// Optional static grid for local queries on large maps, made with the classification on the pool.
void indexWorldSolids(cells::Index& index);
// Visit bounds overlapping lo..hi in index order (world first, then submodels), without building face polygons.
void worldSolidsMeeting(const glm::dvec3&                          lo,
                        const glm::dvec3&                          hi,
                        za::FunctionRef<void(int i, int contents)> f,
                        const cells::Index*                        index = nullptr);
// ... its bounds and planes (outward normal, distance; its bevels too: the same solid), no windings made (cheap: the
// floods' lists, vr_geomod_water.cpp); false: no such one.
bool worldSolidPlanes(int i, glm::dvec3& lo, glm::dvec3& hi, za::Vector<glm::dvec4>& planes);
// The world solid brush whose leaf holds p (-1: that leaf is not solid, or lost its brush as a sliver), and the leaf's
// contents.
[[nodiscard]] int worldSolidAt(const glm::dvec3& p, int& contents);
// geomodsquares: a convex polygon (pts, count) split down the world's tree into the leaves it lies in: f(the leaf's
// contents, its world solid brush or -1, the polygon's part in it). The leaves a brush face meets just outside it (its
// neighbours, open space), however large the face: worldSolidAt's points sample it.
void worldLeavesOn(const glm::dvec3*                                                                pts,
                   int                                                                              count,
                   za::FunctionRef<void(int contents, int brush, const glm::dvec3* pts, int count)> f);
// craterfloor: ... a hull 0's tree alone (the world's: clipnodes, planes, firstclipnode), no brush asked: reads only
// the map's model, so a job may ask while the main thread carves (the map must outlive it).
void hullLeavesOn(const ::hull_t&                                                       hull,
                  const glm::dvec3*                                                     pts,
                  int                                                                   count,
                  za::FunctionRef<void(int contents, const glm::dvec3* pts, int count)> f);
// The box the brushes were cut to (the world's bounds and a 64-unit margin): a brush reaching it is the map's outside.
void worldSolidBox(glm::dvec3& lo, glm::dvec3& hi);
// The carve: `brushes` (world solid brushes) taken away inside `boxes` (lo, hi pairs) -- each met as its pieces outside
// them from now on, by the traces and contents below. Replaces the last call's; empty lists: nothing carved.
void setCarved(const za::Vector<int>& brushes, const za::Vector<glm::dvec3>& boxes);
// Nothing carved any more, without the world: what a reset calls (splitcrash: setCarved with empty lists makes the
// world's brushes first, and the world going may be freed already).
void clearCarved();
// The next carve's pieces made on the job pool (geomodperf3: a crater's promote, over its frames): setCarved with the
// same lists takes them (with others, or none posted, it makes its own there as before).
void postCarved(const za::Vector<int>& brushes, const za::Vector<glm::dvec3>& boxes);
// True when no background postCarved job is still running on the worker pool (lets advance() yield instead of stalling).
[[nodiscard]] bool carvedReady();
// worldcells: a carve adding boxes after the last one's keeps each carved brush's parts and subtracts the new boxes
// alone (the same pieces as made from nothing); the brushes the last setCarved kept so (the test, vr_cells_dump).
[[nodiscard]] int carvedPartsReused();
// The carve's pieces hashed by world brush (their planes; any order they were made in), and its kept parts dropped
// (the next setCarved makes every brush from nothing): the cells test's "the same as made all again".
[[nodiscard]] za::U64 carvedPiecesHash();
void                  dropCarvedParts();
// The carve for the navmesh (vr_nav.cpp, geomodnav: the tiles a carve reaches built again from the carved world):
// `removed` [world brush, as navSolids(0, ...)'s first ones]: 1 for each the boxes took a part of; their pieces outside
// the boxes appended as brushes (planes as navSolids'). The pieces inside the boxes are the world's runtime brushes
// (vr_geomod.hpp). `subs` (geomodwaterfix): the static brush entities' submodels the mesh holds at its origin, each
// with its brushes' first index in it (as navSolids(sub, ...) gave them): their carved brushes too, as the world's.
// False, `removed` empty: nothing carved, or no server map. Main thread.
struct NavSub
{
    int sub, first;
};
bool navCarved(const za::Vector<NavSub>&  subs,
               za::Vector<unsigned char>& removed,
               za::Vector<glm::vec4>&     planes,
               za::Vector<NavBrush>&      brushes);
// Whether the box lo..hi meets a carved box (cheap: SV_Move asks it for every world trace).
[[nodiscard]] bool carvedReach(const glm::vec3& lo, const glm::vec3& hi);
// The world's trace with the carve (Quake 2's box sweep against its brushes, Quake's trace results; a zero-length move
// is the box's overlap test): mins..maxs from start to end; `clips`: the recovered clip brushes too (a body's box, not
// a point's line). False without a server map.
bool carvedTrace(const glm::vec3& start,
                 const glm::vec3& mins,
                 const glm::vec3& maxs,
                 const glm::vec3& end,
                 bool             clips,
                 trace_t&         trace);
// The world's contents at p with the carve: false if p is in no carved box (hull 0's leaf then, as compiled); else
// the leaf's, a carved brush's leaf solid only within its pieces.
bool carvedContents(const glm::vec3& p, int& contents);

} // namespace qvr::hull
