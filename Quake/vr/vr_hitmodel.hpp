// vr_hitmodel.hpp -- precise hit detection (round 21, "Precise hit detection (models, not boxes)"): shots,
// projectiles, the grappling hook, melee blows and thrown things meet a monster's model -- its triangles as drawn
// -- rather than Quake's box round it (a grunt's is 32 units wide, its body half that; the corners and the space
// between the legs were hits). The box stays the broad phase: a move that meets it (grown by the tolerance) is
// then tested against the model; one that misses the model goes on through the box to what is behind.
//
// Whose model: monsters and their corpses (FL_MONSTER; the training dummy is one), drawn with a Quake .mdl. Players,
// doors, props, gibs and heads keep their boxes (a player's body is not the collision: the VR body is drawn from the
// tracked headset and hands). A replacement model without Quake's vertex animation (MD5, IQM) keeps the box.
//
// The model as drawn (the server's copy of the client's lerp): the pose of its frame (a framegroup's by time), and
// the 0.1 s blend from the previous pose the client draws when the frame changes (r_lerpmodels); a walking monster's
// origin and angles likewise (r_lerpmove, MOVETYPE_STEP): what you see is what you hit. Placed with its origin,
// angles, scale and the networked model_scale / model_scale_origin / model_offset (vr_render.cpp's transform).
//
// The test: the moving thing is a segment (a traceline's, a missile's move this frame, a melee point's sweep) swept
// by a sphere of radius r: the class's tolerance (vr_hit_tolerance_*) plus the moving thing's own size (the largest
// sphere in its box: 0 for shots and missiles). The model is grown by r along its vertex normals (the .mdl's own,
// lerped with the pose) and the segment is tested against the grown triangles (Moller-Trumbore, both sides). A
// segment that starts inside the grown model (its first crossing is a way out; or none, and a ray onwards leaves it)
// hits at its start. The hit's point on the model itself is the same place on the ungrown triangle (barycentric).
//
// Each model's triangles are sorted once into a bounding volume hierarchy (median split of their centroids averaged
// over all its poses, 4 a leaf); each pose then has its nodes' bounds (bytes, as the vertices are stored: 6 bytes a
// node). A blend between two poses tests the union of both poses' bounds. Built for every precached alias model at
// map load (no first-hit hitch), and for a model precached later at its first use.

#pragma once

#include <glm/vec3.hpp>
#include <glm/mat3x3.hpp>

struct aliashdr_t;
struct edict_s;
struct entity_s;
struct qmodel_s;
namespace qvr::hitmodel::detail
{
// The body part (a VR_REGION_*) of the triangle with `model`'s .mdl vertices a, b, c: its rig's bones'
// (ragdoll::triangleRegion); VR_REGION_NONE with no rig that fits (`numverts`) or no part it holds most of.
[[nodiscard]] int cornersRegion(const qmodel_s* model, int numverts, int a, int b, int c);

} // namespace qvr::hitmodel::detail


namespace qvr::hitmodel
{

// What moves, for its tolerance (vr_hit_tolerance_guns, _grapple, _melee, _thrown). The engine's move type carries it
// (MOVE_HITMODEL and the class in the two bits above it, world.h); QC passes it to hitmodel_segment.
enum class Class : int
{
    Guns    = 0,
    Grapple = 1,
    Melee   = 2,
    Thrown  = 3,
};

struct Hit
{
    float     t{1.f}; // along the segment, 0..1 (0: it started inside)
    bool      startInside{false};
    glm::vec3 point{0.f};            // where the segment meets the grown model
    glm::vec3 surface{0.f};          // the same place on the model itself
    glm::vec3 normal{0.f, 0.f, 1.f}; // the grown surface's, facing the segment's start
    int       tri{-1}; // the triangle met (-1: started inside), and where on it: corner 0 + u (1 - 0) + v (2 - 0)
    float     u{0.f}, v{0.f};
};

// Whether `ent`'s model is what is hit (a monster or a corpse with a Quake .mdl).
[[nodiscard]] bool target(edict_s* ent);
// Whether `ent` has a model hitmodel can draw (a Quake .mdl), solid or not: a body dying keeps it.
[[nodiscard]] bool hasMesh(edict_s* ent);

[[nodiscard]] float tolerance(Class c);

// The segment a..b, swept by a sphere of `radius`, against `ent`'s model as drawn now: the first hit before `maxT`.
// Recorded as the last hit (restPoint, the debug view).
bool segment(edict_s* ent, const glm::vec3& a, const glm::vec3& b, float radius, float maxT, Class c, Hit& out);

// The engine's clip (SV_ClipToLinks): the box (at the entity's origin and where it is drawn, grown by the mover's box
// and the tolerance) as the broad phase, then the model. False: missed (the move goes on through the box).
bool clip(edict_s*         ent,
          const glm::vec3& a,
          const glm::vec3& b,
          const glm::vec3& mins,
          const glm::vec3& maxs,
          float            tolerance,
          Class            c,
          float            maxT,
          Hit&             out);

// Where on the model standing (its "stand" frame, or frame 0) the point `p` on its drawn surface is, placed at its
// origin and turned with its yaw: the frame positional damage's head sphere and regions are measured in. The last
// hit's triangle when `p` is its point; else the drawn triangle nearest `p`. False: `ent` is no target.
bool restPoint(edict_s* ent, const glm::vec3& p, glm::vec3& out);
// The body part restPoint's triangle is on (a VR_REGION_*: positional damage's struck part, QC PositionalPointRegion):
// its rig's bones' (arm bones the arm, legs the legs, the head, the torso the body); VR_REGION_NONE when `ent` is no
// target, its model has no rig, or the triangle is of no one part (QC then decides by the point's place).
[[nodiscard]] int restRegion(edict_s* ent, const glm::vec3& p);

// The point of `ent`'s model as drawn now nearest `p`: its triangle and where on it (out.tri, .u, .v: anchorFrame's),
// the point (out.surface, .point), the triangle's outward normal, and how far `p` is from it (`dist`; inside or out).
// Any entity's Quake .mdl as drawn (a ragdoll's as its parts carry it), the option on or off (a fire's flames: QC
// modelnearest). False: no such model.
bool nearestAny(edict_s* ent, const glm::vec3& p, Hit& out, float& dist);
// Where on `ent`'s model as drawn now triangle `tri`'s point (corner 0 + u (1 - 0) + v (2 - 0)) is (a point nearestAny
// found, carried along as the model moves: a fire's flames), and its outward normal. False: no such model or triangle.
bool surfacePoint(edict_s* ent, int tri, float u, float v, glm::vec3& point, glm::vec3& normal);
// Where vertex `vert` (the .mdl's order) of `ent`'s model is as drawn now, in the world (the armed grunts' hands and
// hidden gun: QC modelvertex). False: no such model or vertex.
bool vertexPoint(edict_s* ent, int vert, glm::vec3& point);
// vertexPoint for `n` vertices at once (its frame's setup made once, the same points): each one not found left as
// `fallback` (qcbuiltins2: agpose's gun vertices).
void vertexPoints(edict_s* ent, const int* verts, int n, const glm::vec3& fallback, glm::vec3* out);
// Where `ent` is drawn now and how turned (the world; angles as its own): a stepping monster moves and turns ten times
// a second and is drawn between its last two places and turns (vertexPoint's points are there). What the game turns
// about a place on the body must take the difference along (meleesmooth: the armed humanoids' turn about the waist,
// meleetell::turnShift; ROUND28 "meleesmooth2 s1"). False: no such model.
[[nodiscard]] bool drawnPlace(edict_s* ent, glm::vec3& origin, glm::vec3& angles);
// ... vertices `verts` as shots meet the model (segment's pose: an armed humanoid's on its authored rig, a ragdoll's as
// its parts carry it), not its animation frame's: the armour's plates (vr_agarmor.cpp). False: no such model or vertex.
bool drawnVertexPoints(edict_s* ent, const int* verts, int n, glm::vec3* out);
// A monster's lerp as the client draws it this frame: its two poses, their blend, its place and turn (the renderer's:
// R_SetupAliasFrame's and R_SetupEntityTransform's, read as drawing it does: clientLerp).
struct DrawnLerp
{
    int       pose1{0}, pose2{0};
    float     blend{0.f};
    glm::vec3 origin{0.f}, angles{0.f};
    // The client entity drawn (clientLerp's): its vertices then as the shader draws them (animsmooth::drawnPoints: the
    // spline, the rebuild; vr_armour_on_drawn), not the frames' bytes. Null: the frames' lerp of the bytes.
    const entity_s* entity{nullptr};
    bool (*sample)(const DrawnLerp&, const aliashdr_t*, const int*, int, glm::vec3*){nullptr};
};
// Client entity `e`'s drawn lerp now (an alias model; false otherwise). Advances its frame lerp as drawing it would
// (VR_AliasLerpNow): call it in the frame it is drawn, before or after the draw.
#if !defined(QVR_SERVER_TU) && !defined(QVR_SHARED_TU)
[[nodiscard]] bool clientLerp(entity_s* e, DrawnLerp& out);
void               registerViewChecks();
#endif
// drawnVertexPoints with that lerp laid on the model in place of the hit model's own (a ragdoll or an armed humanoid's
// skinned body: theirs, as drawnVertexPoints): what is drawn on the body keeps to the body drawn (the beasts' armour:
// the one source of its pose; archive/ROUND26.md, "doglerp").
bool drawnVertexPoints(edict_s* ent, const DrawnLerp& lerp, const int* verts, int n, glm::vec3* out);
// `ent`'s size as drawn, one number: QC's `scale`, a prop's Size, the mean of the network's per-axis scale (not its
// model's, not its animation's): what rides on it keeps this size whatever the frame (the beasts' armour).
[[nodiscard]] float drawnScale(edict_s* ent);
// Where the segment a..b first crosses `ent`'s model itself as drawn (no tolerance; not recorded as the last hit):
// 0..1 along it, -1 none (the armour's "a plate before the skin", vr_agarmor.cpp shotPiece).
[[nodiscard]] float skinCrossing(edict_s* ent, const glm::vec3& a, const glm::vec3& b);

// nearestAny() for many points against one pose of a target: pose() takes `ent`'s model as drawn now (its vertices posed once, each
// triangle's bounds), then nearestPosed() finds a point's nearest on it, its result nearestAny()'s to the bit (the
// triangles whose bounds can't be nearer passed over). A point farther than `beyond` from the posed model's bounds is
// not searched: false, `dist` that bound's distance (no more than nearestAny()'s). pose()'s false: `ent` is no target
// (call nearestPosed() only after a true; the next pose() replaces it). (A hand's fist's spheres, vr_foegrab.cpp.)
bool pose(edict_s* ent);
bool nearestPosed(const glm::vec3& p, float beyond, Hit& out, float& dist);

// Where the place (u, v) on triangle `tri` of `ent`'s model (a Hit's) is as drawn now, and a frame there: x along the
// triangle's first edge, z its normal (outwards), y their cross. What stays on the model where it was hit follows it (a
// thrown axe stuck in a monster, vr_axestick.cpp). False: no target, or no such triangle. `notSolid`: a body not solid
// just now too (a monster dying, a limb being cut).
bool anchorFrame(edict_s* ent, int tri, float u, float v, glm::vec3& point, glm::mat3& axes, bool notSolid = false);

// (embedfix2) What a blade stuck at triangle `tri` of `ent`'s model follows when the model has a rig (a ragdoll's, a
// rig's: ragdoll::rigFor): its bone, as three of that bone's own vertices spread across it (`verts`: the nearest to
// the triangle, the farthest from it, the farthest from their line; only those mostly on it (3/4) when the skin is
// blended; not a loose bone, a gun dropped as he dies: the nearest bone of the body). A part of the skeleton turns as
// the bone does, where one small triangle twists with the skin round it (a flung corpse's carried a blade up to 28
// units out of it). `at` (optional): the blade's point, in the body: the bone nearest it instead (a point-first blade
// through the arm or the gun in front of the chest is in the chest). False: no rig, or too few vertices on the bone.
bool boneAnchor(edict_s* ent, int tri, int (&verts)[3], const glm::vec3* at = nullptr);
// The frame of those three vertices as drawn now (anchorFrame's, of that triangle: x along v0->v1, z their plane's
// normal), the point the first. False: no target, or a vertex out of range.
bool vertsFrame(edict_s* ent, const int (&verts)[3], glm::vec3& point, glm::mat3& axes, bool notSolid = false);

// While on, nothing a model test reads changes (no server tick, no message read, nothing drawn): the box each monster is
// sure to lie in, found by its first test, turns away the lines that miss it with none of the test's set-up, the answers
// the same. The flat screen's pose, which traces its lines through every monster round them (worldtrace::StandStill).
void standStill(bool on);

void forget(int num); // release a freed edict's cached pose and bounds
void serverFrame();   // the lerp's state (VR_ServerFrameEnd)
void afterLoad();     // every precached alias model's hierarchy built
void reset();         // the world is going (the hunk: models, edicts)
void debugDraw();     // vr_debug_hits (the view, each frame)

// Show Hit Zones (vr_debug_hitzones; QC vr_decap.qc VR_Decap_DebugFrame): a zone of edict `num` this server frame, in its
// own frame (x forward along its yaw, y to its left, z up, from its origin): a box `lo`..`hi` (radius 0), or a capsule of
// `radius` from `lo` to `hi` (a sphere: the same). `zone`: 0 body, 1 head, 2 extremities, 3 legs, 4 melee beheading
// (its colour). A server frame's zones replace the last's. For precise targets, body/head definitions partition the
// standing mesh and the resulting colored polygons follow the actual rendered animation; otherwise reference wires.
void zoneAdd(int num, int zone, const glm::vec3& lo, const glm::vec3& hi, float radius);
void zonesDraw(); // (the view, each frame; bots4: a client rebuilds the other players' zones, no server sending them)
// (bots4) Player entity `ent`'s zones drawn last frame or this one: how many, his head's centre. False: none.
// (vr_mp_avatars' mp_debugviz line.)
[[nodiscard]] bool playerZonesDrawn(int ent, int& count, glm::vec3& head);
// vr_hitzones_check, vr_hitmodel_stats, vr_hitmodel_bench, vr_hitmodel_check (vr_hitmodel_diag.cpp)
void registerDiagCommands();

} // namespace qvr::hitmodel
