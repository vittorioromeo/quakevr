// vr_box3d.hpp -- the rigid bodies in Box3D: thrown weapons, boxes, backpacks, armour, gibs and heads (the
// entities whose QC sets .vr_rigid), which also collide with each other (stacks, piles). See vr_box3d.cpp and
// docs/vr-port/archive/ROUND21.md, "Box3D physics".

#pragma once

#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/SmallVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/Vocabulary/FunctionRef.hpp"

namespace qvr::ragactive
{
struct State; // (vr_ragactive.hpp)
}

namespace qvr::box3d
{

// VR_RigidToss's dispatch (vr_rigid.cpp): a rigid body (`ent`, a .vr_rigid toss or bounce entity, after its
// think) is Box3D's: true, and it moves with all the others at the end of the server frame (VR_PhysicsFrameEnd).
// False only without a world to put it in (no .vr_rigid field, no map): Quake's toss moves it.
[[nodiscard]] bool toss(edict_t* ent);

// SV_Physics's turn of the world entity, its first (VR_PhysicsEntityBegin): where vr_physics_frametime's server physics
// phase begins.
void noteServerPhysicsStart();

// A hand's push on the prop `ent` at `at` (world units): that point gets at least `velocity`'s speed along it (an
// impulse there: pushed high, a tall box tips; pushed low, it slides). `pusherMass` (kg, 0: none): what pushes has that
// mass, so the point gets only the share of two masses meeting (a light hand barely moves a heavy box). `restitution`
// (0..1): it comes off that much faster than the point's meeting speed (a blow's bounce); `most` (m/s, 0: none): the
// point's gain at most. False if it is not a Box3D prop.
bool push(edict_t*         ent,
          const glm::vec3& at,
          const glm::vec3& velocity,
          float            pusherMass  = 0.f,
          float            restitution = 0.f,
          float            most        = 0.f);
// The velocity (units/s) of the point `at` (world units) on the prop `ent`, or on a ragdoll's part nearest it (push's
// part). False if it is not a Box3D prop or ragdoll. (stomp3: the stomp test's push.)
bool pointVelocity(edict_t* ent, const glm::vec3& at, glm::vec3& out);

// A shot's push on the prop or ragdoll `ent` (push: `velocity` in units/s, `pusherMass` in kg). A solid prop (a crate, a
// barrel, an explosive box) takes vr_shot_push_solid times its momentum, its point moving at most at
// vr_shot_push_solid_speed: felt through the floor's friction, and a blast's pellets add up without launching it.
bool shotPush(edict_t* ent, const glm::vec3& at, const glm::vec3& velocity, float pusherMass);

// A shot from `start` to `end` (world units): the first loose prop it passes through pushed (shotPush) where it goes in,
// with `velocity` and `pusherMass` (a pellet, a nail: Quake's traces pass through the pickups lying about,
// SOLID_TRIGGER). That prop's edict number, 0 if none.
int shot(const glm::vec3& start, const glm::vec3& end, const glm::vec3& velocity, float pusherMass);

// Whether flying missile `missile` meets dropped pickup `item` (a backpack lying loose) in its own move, at the item's
// drawn box as it lies (VR_ItemShotClip), and not by the two touching (vr_physics.cpp touch: FL_ITEM's grown box).
bool missileMeetsItem(edict_t* missile, edict_t* item);

// Whether a monster's sight from `start` to `end` is blocked by a solid prop that blocks sight (.vr_blocksight: a
// crate, an explosive box), met by its Box3D shape as it lies (not one in a hand: a held body). Not the edicts
// `ignoreA` and `ignoreB` (who looks and at whom). The blocker's edict number, 0 if none.
[[nodiscard]] int sightRay(const glm::vec3& start, const glm::vec3& end, int ignoreA, int ignoreB);

// Where the line from `start` to `end` first meets the shape of edict `num` held in a hand (a held body, following the
// hand), as a fraction of it; 1 if it doesn't, or `num` isn't held. (A crate held up stops monsters' shots: QC
// heldshape, FireBulletsImpl.)
[[nodiscard]] float heldRay(int num, const glm::vec3& start, const glm::vec3& end);

// Whether the shape of edict `num` held in a hand (its held body, as the hand holds it) meets the box `lo`..`hi` (world
// units) grown round by `reach` units: 1 it does, 0 it doesn't, -1 `num` has no held body. (A held prop presses a wall
// button it touches: QC heldbox, buttons.qc VR_Buttons_PropFrame.)
[[nodiscard]] int heldBox(int num, const glm::vec3& lo, const glm::vec3& hi, float reach);

// The point of edict `num`'s shape (its body's: its hull or a gun's convex pieces, as it lies or is held now) nearest
// the segment `a`..`b` (world units), into `out`; false if it has no body (a prop's hit with its surface, not its box:
// QC shapenearest, vr_reload.qc's magazine and super shotgun hits).
[[nodiscard]] bool shapeNearest(int num, const glm::vec3& a, const glm::vec3& b, glm::vec3& out);

// The faces of edict `num`'s convex hulls (a prop's, loose or held), in its own frame (its origin, along its axes):
// each face's outward normal (xyz) and its distance from the origin along it (w, world units), into `planes` (at most
// `maxPlanes`); `hullEnds[k]` where hull k's faces end (at most `maxHulls`, `hulls` of them). Its other shapes are
// left out. 0 faces: no body, or no hull (the grip fit's shape: vr_gripfit.cpp).
int hullPlanes(int num, glm::vec4* planes, int maxPlanes, int* hullEnds, int maxHulls, int& hulls);

// Whether edict `num` is one of Box3D's props (its shape is what sightRay meets).
[[nodiscard]] bool isBox3DProp(int num);

// geomodphys (vr_box3d_carve.cpp): a line from `a` to `b` (units) against the level's shape alone (its mesh, less the
// carved world's boxes once they are taken out): where it first meets it; false: nothing, or no world. And the boxes'
// version (geomod::version) the shape was last made for.
[[nodiscard]] bool     levelLine(const glm::vec3& a, const glm::vec3& b, glm::vec3& hit);
[[nodiscard]] unsigned levelCarveVersion();
// craterfloor: the same against all that stands for the map's solids: the level and the brush bodies (the carved
// world's pieces, doors, lifts, walls). The first met, its edict in `num` (0: the level); false: none on the way.
[[nodiscard]] bool solidLine(const glm::vec3& a, const glm::vec3& b, glm::vec3& hit, int* num = nullptr);
// geomodbox3d: the level's shapes (its chunks, vr_box3d_level_chunk) and how many the last carve made again.
void levelParts(int& parts, int& remade);
// The level's part (chunk) a line from `a` to `b` first meets; -1: none.
[[nodiscard]] int levelPartAt(const glm::vec3& a, const glm::vec3& b);

// The prop `ent`'s motion slowed where it is now (its body's, so that a push after it this frame adds to it; QC's
// .velocity written would override both at the next step): its velocity relative to `relativeTo` kept by `keep` (0 ..
// 1) and no faster than `maxSpeed` (0: any), then `add` added; its spin kept by `keepSpin`. False if it is not a Box3D
// prop. (The grappling hook's load: vr_grapple.qc VR_Grapple_LoadMotion.)
bool damp(edict_t* ent, const glm::vec3& relativeTo, float keep, float keepSpin, float maxSpeed, const glm::vec3& add);

// A prop's mass (kg): the Mass set for its model (Held Object Offsets), else what Box3D makes it (its hull's volume
// times its density: vr_box3d.cpp). 0 without Box3D's world (no local server) or a model. Also for a prop in a hand.
[[nodiscard]] float propMass(edict_t* ent);
// The mass (kg) of the Box3D body of prop `num` as it lies now (0: none, or in a hand): the self-tests' (a body made
// again when its mass's setting moves).
[[nodiscard]] float propBodyMass(int num);

// Whether the Box3D body of prop `num` is awake now (doorgrab5: a door's settled pieces must sleep; `vr_geomoddoors`
// lists the ones that do not).
[[nodiscard]] bool propAwake(int num);
void               wakeIn(const glm::vec3& lo, const glm::vec3& hi);
// The give-way rule asked directly (the tests; vr_box3d_standing.cpp noteHeldUp): `player`'s pass window opened (for
// vr_box3d_giveway_pass seconds from now) or shut (a number past the clients': until the next server frame), whether
// he is let by solid prop `num` now (a broken door's solid piece no player has by a hand's hold), and whether solid
// prop `num` is wedged in the level (unstickProps doesn't push it).
void               giveWayOpen(int player, bool open);
[[nodiscard]] bool givesWayTo(int player, int num);
[[nodiscard]] bool propWedged(int num);

// (xhairmiss: the flat throw's aim, QC VR_FlatThrow_Aim through the builtin weaponmasscentre) Where the body Box3D makes
// for alias model `model` thrown as a weapon has its centre of mass: its hull's centroid (the hull of its drawn corners as
// a held weapon is drawn, held::modelVertices; a thrown weapon's body is that hull: vr_box3d_props.cpp addPropShapes), in
// its entity's axes off its origin (units). False without Box3D's world or a hull. The last model's kept.
[[nodiscard]] bool weaponMassCentre(const qmodel_t* model, glm::vec3& out);

// The map's mesh made on the game's thread pool while the server spawns the map (VR_OnSpawnServerBeforeLoad); the
// world's first look at it waits for it, and so does finishLoads (the map's memory about to go, shutdown).
void                    beforeLoad();
void                    finishLoads();
[[nodiscard]] za::SizeT meshBytes(); // the kept level meshes and their chunks (vr_memstats)

// At startup (VR_ServerInit): the physics' console commands (vr_physics_spawn ...), before any map, so `vr_scenario
// validate` knows them; with no world yet they say so. Box3D itself starts at the first reset.
void init();

// Forgets the world and everything made for it (a new server: its bodies are rebuilt from the entities), the toolgun's
// pins and joints too.
void reset();

// A map entity made by its spawn function (`classname`) at `origin`, turned `angles` (set before it: a monster's
// ideal_yaw is taken from them), its "model" `model` and the float field `key` set to `value` first when given (a
// rock's model, func_weapon_grabbable's weapon). Null if there is no such spawn function, or it removed itself.
// vr_physics_spawn's and the toolgun's. An item is placed at once (QC VR_SpawnLive_Finish): its final size and place
// from its first frame. `probe`: made only to be looked at and removed at once (the toolgun's ghost: QC vr_spawn_live
// 2). `weaponFlags`: its "weaponflags" when not 0 (a grabbable weapon's: an AD melee weapon's kind). `key2`: a second
// float field set to `value2` (an armed monster's left hand's "weapon2").
edict_t* spawnClass(const char*      classname,
                    const glm::vec3& origin,
                    const glm::vec3& angles,
                    const char*      model       = nullptr,
                    const char*      key         = nullptr,
                    float            value       = 0.f,
                    bool             probe       = false,
                    float            weaponFlags = 0.f,
                    const char*      key2        = nullptr,
                    float            value2      = 0.f);
// spawnClass's two halves, for an edict whose keys are set otherwise (vr_permanent.cpp: a companion file's entity, its
// keys parsed as a map's): the spawn function a live spawn of `classname` runs (the map's ruleset's version; an
// explicit ad_/cu_ variant gives `classname` its plain name), 0 none; and that function run on `e` as a live spawn (an
// item placed at once, a torch kept an entity), linked; false: it removed itself. The server's VM current.
[[nodiscard]] func_t liveSpawnFunction(const char*& classname);
bool                 runLiveSpawn(edict_t* e, func_t fn, bool probe = false);

// The toolgun's (vr_toolgun.cpp). A prop pinned is a kinematic body where its entity is (as a pickup hanging), until
// unpinned: frozen, or moved by the physgun's beam (its entity moved, its body follows and pushes the others). Edict
// numbers; forgotten when the entity goes (toolForget) or the server is new (reset).
void               setPinned(int num, bool pinned);
[[nodiscard]] bool isPinned(int num);
// Joints between two props' bodies (loose or pinned), kept across their bodies being made again: a weld, a ball and a
// hinge (turning about `axis`) and a slider (along `axis`) at `atB`; a rope (no longer than now) and a spring (that
// long at rest) from `atA` on `a` to `atB` on `b`. World units. False if either has no body (not a prop) or a == b.
enum class ToolJoint : int
{
    Weld,
    Ball,
    Hinge,
    Slider,
    Rope,
    Spring,
    Count
};
bool addToolJoint(int a, int b, ToolJoint kind, const glm::vec3& atA, const glm::vec3& atB, const glm::vec3& axis);
int  removeToolJoints(int num);            // `num`'s (0: all); how many
[[nodiscard]] int toolJointCount(int num); // made now (0: all)
// Each joint made now: where it holds each body (world units), and its kind (the toolgun draws them: a rope as a rope).
void forEachToolJoint(za::FunctionRef<void(const glm::vec3& atA, const glm::vec3& atB, ToolJoint kind)> fn);
void toolForget(int num);

// AD support: the fuelled guns' tanks lying about, each held to its gun by a rope (QC vr_ad_enemyguns.qc "Fuel tanks";
// vr_box3d.cpp syncPropRopes): each pair found at the last step, its gun's and tank's edict numbers, the rope's most
// (units) and whether its joint is made now (both bodies there). The server's; the hose drawn between them reads it
// (vr_adtank.cpp: a listen server's).
void forEachFuelRope(za::FunctionRef<void(int gun, int tank, float length, bool joined)> fn);
// AD support: the death sergeant's flails lying about, each head held to its handle by its chain's rope (QC vr_ad_melee.qc
// "The flail lying about"; syncPropRopes): the handle's and head's edict numbers, the rope's most (units, the handle's
// tip to the head's ring), whether its joint is made now, and how far apart its ends are now (units; -1 not joined).
// The server's; the chain drawn between them reads it (vr_adtank.cpp's world lines: a listen server's).
void forEachFlailRope(za::FunctionRef<void(int handle, int head, float length, bool joined, float apart)> fn);

// AD support: the death sergeant's flail's head of client `client`'s hand `hand` (1 the main hand) as the last step
// left it, and its chain's anchor (the handle's end), world units; false if that hand holds none (vr_box3d_flail.cpp).
// The server's; the view draws it (vr_flail.cpp: a listen server's).
[[nodiscard]] bool flailHead(int client, int hand, glm::vec3& pos, glm::quat& rot, glm::vec3& anchor);
// ... and as the view draws it at the client's time `time` (cl.time, the entities' lerp): its middle from its anchor
// and its turn, both in the play space's frame (turned back by the player's play space turn, QC .vryaw, at each step),
// interpolated between the steps about that time (vr_flail.cpp puts it on the hand as drawn).
[[nodiscard]] bool flailHeadAt(int client, int hand, double time, glm::vec3& off, glm::quat& rot);
// vr_flail_info: the heads' stats since the last (frames held, the chain's most stretch, the frames the level stood
// between the handle and the head, the fastest, hits dealt); then cleared.
void flailInfo_f();

// An explosion of `damage` at `at` (T_RadiusDamage's, through the physicsblast builtin): the props within its reach
// that it sees are thrown.
void blast(const glm::vec3& at, float damage);

// vr_debug_physics_shapes: every body's shapes as wireframes in the world (this frame's lines), coloured by what it is
// and does: props awake (green; fast, continuous: white) and asleep (blue), held (yellow), doors and plats (purple),
// monsters (orange), players (cyan), pickups hanging (grey), tracked legs (amber); a prop's centre of mass, and an awake one's contact
// points (red: pressed in; pink: apart). The local server's (a listen server: nothing on a client of another).
void debugDraw(int viewer);
// How far `at` (world) is out of client `player`'s leg body (VrLegs' side and part), units (inside: negative); false: none.
bool legGap(int player, int side, int part, const glm::vec3& at, float& gap);
// That body's corners (world), at most `most`: how many.
int legCorners(int player, int side, int part, glm::vec3* out, int most);
// How far the boot of `player`'s tracked leg `side` (0 left) is from the box `lo`..`hi`, units (0: it touches it): the
// boot as his client drew it, as far as the level lets it. Below 0: no such boot, or the walk's animation has the leg.
[[nodiscard]] float bootGap(edict_t* player, int side, const glm::vec3& lo, const glm::vec3& hi);
// vr_ragdoll_active_debug: the active ragdolls' targets (vr_ragactive.hpp debugDraw): drawn with or without the shapes.
void activeRagdollDraw();
// vr_debug_disarm (vr_disarmviz.cpp): part `bone` of edict `num`'s ragdoll, its shapes as wireframes (this frame's
// lines). False: no such ragdoll or part (or it was cut off).
bool ragdollPartDraw(int num, int bone, const glm::vec4& colour, float width);
// vr_struggle_debug: a panel over each struggling enemy (vr_box3d_struggle.cpp), turned to `eye` (world units).
void struggleDraw(const glm::vec3& eye);
// A voice note's context (vr_notectx.cpp): the limb edict `player`'s `hand` (0 the off hand, 1 the main) holds, a line
// ("monster_army #34 part head, alive (knocked down), struggling 2.1 s: effort ..."), "" none. Also, without a hold, an
// edict's ragdoll's state (`num` > 0: "ragdoll, struggling ..."; "" no ragdoll).
[[nodiscard]] za::String noteRagdollHold(int player, int hand);
[[nodiscard]] za::String noteRagdoll(int num);

// The profiler's counts: Box3D's bodies, those awake, the contacts the solver works on (0 without a world).
void profileCounts(int& bodies, int& awake, int& contacts);
// Box3D's memory as one console line, `<tag>: ...` (vr_physics_mem; mp_edicts's mp_box3dmem): all of Box3D's live
// bytes, the world's own, its contacts, and the contact manifolds' pools and long arrays (MP_PLAN B21).
void printMemory(const char* tag);
// The awake bodies by what they are (the bench's counts: what keeps the solver busy).
struct AwakeKinds
{
    int ragdollsLiving{0}, ragdollsDead{0}; // ragdolls (living: a knocked-down or staggering monster)
    int ragLivingAwake{0}, ragDeadAwake{0}; // their awake parts
    int gibsAwake{0};                       // gibs and heads (props whose model is a gib's)
    int propsAwake{0};                      // other props and pushable corpses
    int otherAwake{0};                      // the rest (held, actors, players: kinematic ones Box3D counts awake)
};
void profileAwakeKinds(AwakeKinds& out);
// carvefast5 (4b): the group movers' bodies updated in place since the world was made (a carve made their model
// again: the shapes of the pieces kept stay): bodies, shapes kept / made / destroyed; and with the check on
// (moverUpdateCheck: each updated body's shapes compared with its model's pieces), how many checked and how many wrong.
struct MoverUpdates
{
    int bodies{0}, kept{0}, made{0}, gone{0}, checked{0}, wrong{0};
};
[[nodiscard]] MoverUpdates moverUpdates();
void                       moverUpdateCheck(bool on);

// The grappling hook's rope (vr_ropesim.cpp) against what it can't pass through: the world's mesh, the doors and lifts,
// the props (not the entities `skipA` and `skipB`, 0: none; the rope's ends). A sphere of `radius` cast from `from` to
// `to`: its first hit (the fraction of the way, the sphere's centre there and the surface's normal); false if clear,
// and without Box3D's world.
struct RopeHit
{
    float     fraction{1.f};
    glm::vec3 centre{0.f};
    glm::vec3 normal{0.f};
};
bool ropeCast(const glm::vec3& from, const glm::vec3& to, float radius, int skipA, int skipB, RopeHit& hit);

// Whether a sphere there overlaps any of them.
[[nodiscard]] bool ropeOverlaps(const glm::vec3& at, float radius, int skipA, int skipB);

// (ropes push, his VR note 2026-12-03 01:06: "your hand, any small prop, big prop weapon body should be able to push
// the rope around like any other physics prop") What pushes the climbable ropes (vr_climbrope.cpp) by its real shape:
// the props (and what a hand carries, the corpses, the chunks) and the hands' reach bodies (the open hand or fist, the
// held weapon's drawn hull), each of their convex shapes in the box `lo` .. `hi` (units) as it is now: its points
// (world units, in `points` from `first`), the radius round them, its velocity (units/s at `origin`, and its spin,
// rad/s: a point p's velocity linear + spin x (p - origin)), its entity (a prop's; 0 none), and for a reach body its
// player (client + 1) and hand (0 off, 1 main) and whether it is a held weapon. Empty without Box3D's world.
struct RopeToucher
{
    int             first{0}, count{0};
    float           radius{0.f};
    glm::vec3       linear{0.f}, spin{0.f}, origin{0.f};
    int             num{0};
    int             player{0};
    int             hand{-1};
    bool            weapon{false};
    const qmodel_t* model{nullptr}; // (a held weapon's: its model)
};
struct RopeTouchers
{
    za::Vector<RopeToucher> list;
    za::Vector<glm::vec3>   points;
};
void ropeTouchers(const glm::vec3& lo, const glm::vec3& hi, RopeTouchers& out);
// (ropephys) Whether player `player`'s (client + 1) hand `hand` has a reach body now (ropeTouchers gives its real
// shape: the open hand or fist, the held weapon), so nothing else need stand in for it against a rope.
[[nodiscard]] bool handReaches(int player, int hand);

// A sphere of `radius` cast from `from` to `to` against the body of the entity `num` alone (its drawn shape, as it is
// turned: a weapon lying about, which its box, round its handle, doesn't hold; a tilted box): the fraction of the way
// where it first meets it; false if it misses (`hasBody` false: the entity has no prop's or fixture's body).
bool castAt(int num, const glm::vec3& from, const glm::vec3& to, float radius, float& fraction, bool& hasBody);

// A ray from `from` to `to` against the loose props (dynamic bodies: not the world, doors, monsters, players, hands,
// what a hand holds), but the entity `skip`: the first it meets (its edict number, the fraction of the way, the point
// and the surface's normal). False if none, and without Box3D's world. (A thrown axe's blade: vr_axestick.cpp.)
struct PropHit
{
    int       num{0};
    float     fraction{1.f};
    glm::vec3 point{0.f};
    glm::vec3 normal{0.f};
};
// A positive foot radius sweeps a sphere and includes ragdoll shapes.
bool castProps(const glm::vec3& from, const glm::vec3& to, int skip, PropHit& hit, float footRadius = 0.f);

// Where a prop (edict number `num`) touched something in Box3D's last step, in world units: its contact point that
// pushed hardest. False if none pushed (no contact, or only speculative ones), it isn't a prop or without Box3D's
// world. (A thrown axe's first hit: vr_axestick.cpp.)
bool contactPoint(int num, glm::vec3& point);

// Whether the loose prop `num` rests on hand `hand` ([0] off, [1] main) of client `player`: touches its reach body (the
// open hand, the fist, the held weapon) or its sphere where the contact holds it up (its normal points up into it). For
// the drawn hands (vr_modelcollide.cpp): a thing lying on the palm doesn't push the hand away. `minUp`: how steeply up
// into it the contact's normal must point (-2: any contact, a thing leaning against the hand: vr_physics.cpp onWeapon).
inline constexpr float restOnHandUp = 0.3f; // (restsOnHand's lying on it: the contact's normal this steep)
[[nodiscard]] bool     restsOnHand(int num, int player, int hand, float minUp = restOnHandUp);
// loosegun: whether the loose prop `num` lies on a ragdoll's limb (a corpse's): a contact with one holding it up (its
// normal at least restOnHandUp up into it). (A gun let go of on a corpse: vr_physics.cpp lyingWeapon, whose floor trace
// doesn't see the limbs.)
[[nodiscard]] bool restsOnRagdoll(int num);
// Tests (loosegun, vr_agrunt_test 280): how far (units) world point `at` is from edict `num`'s drawn surface (its model
// as drawn: held::surfaceDistance, what the fist's touch measures). -1: none.
[[nodiscard]] float weaponSurfaceGap(int num, const glm::vec3& at);
// Units hand `hand` ([0] off, [1] main) of client `player` is held back from where it is tracked, pressed into a prop
// with nowhere to go (vr_box3d_press_back): its bodies are there, and the view draws it there (0 without Box3D's world).
[[nodiscard]] glm::vec3 pressOffset(int player, int hand);
// A held prop `num` (its drawn box) moved from `fromPos` turned `fromRot` to `toPos` turned `toRot` (its origin, as its
// entity's) kept out of the level (the world and its brush entities; vr_carry2h.cpp): `toPos` as far along the move as
// its box stays out of it (overlap tests), then slid along what it met axis by axis; `toRot` the old turn if the new
// one would put it in. Already a little in the level where it starts (taken from the floor), no deeper. True if it was
// stopped (either changed); false if not, and without a body or Box3D's world.
bool holdClear(int num, const glm::vec3& fromPos, const glm::quat& fromRot, glm::vec3& toPos, glm::quat& toRot);

// The loose prop nearest the first player (its edict number; 0 none): the tests' "nearest".
[[nodiscard]] int nearestProp(int seatIndex);

// Climbing props (vr_climb_props; vr_climb.cpp, "Holds on props"). A loose solid prop's shape: its body's convex
// pieces' faces in its body's frame (units: a point p there is at turn * p + origin, ClimbBody), made once for its body
// and kept while it is (a body made again: made again).
struct ClimbShape
{
    struct Face
    {
        glm::vec3 normal{0.f, 0.f, 1.f}; // outwards
        int       first{0}, count{0};    // its corners (corner[first .. first + count): round it)
    };
    za::Vector<glm::vec3> points;
    za::Vector<int>       corner; // per corner of a face: its point,
    za::Vector<int>       across; // and the face over the edge from it to the face's next corner
    za::Vector<Face>      faces;
};
[[nodiscard]] za::SizeT heldBytes(const ClimbShape& s);
// A prop's body now (world units).
struct ClimbBody
{
    glm::vec3 origin{0.f};
    glm::mat3 turn{1.f};
    glm::vec3 centre{0.f};   // its centre of mass,
    glm::vec3 velocity{0.f}; // its velocity (units/s),
    glm::vec3 spin{0.f};     // and spin (rad/s, world)
    float     mass{0.f};     // kg (propMass)
    bool      fixed{false};  // not moved by forces (pinned: a kinematic body)
    bool      asleep{false};
    // The velocity of the point `p` (units) on it.
    [[nodiscard]] glm::vec3 pointVelocity(const glm::vec3& p) const
    {
        return velocity + glm::cross(spin, p - centre);
    }
};
// The loose solid prop `num`'s shape (Box3D's prop, SOLID_BBOX: a crate, a barrel, an explosive box; not one in a hand,
// a ragdoll or a corpse), its body now into `body`; null if it is not one (or without Box3D's world).
[[nodiscard]] const ClimbShape* climbShape(int num, ClimbBody& body);
// Body-local hull points only, for consumers that do not need face adjacency.
using PropPoints = za::SmallVector<glm::vec3, 64>;
void propPoints(int num, PropPoints& points);
// Its body alone (false: not one, as climbShape).
[[nodiscard]] bool climbBody(int num, ClimbBody& body);
// A climbing hand's pull on the prop `num` (a light one): the weight of `kg` (Box3D's gravity: Quake's) along `dir`
// (unit, world) at `at` (units), through this frame's step.
void climbPull(int num, const glm::vec3& at, const glm::vec3& dir, float kg);
// A pull of `force` (N, world) on the solid prop `num` at `at` (units), through this frame's step, as climbPull's (a
// blade held in a crate: QC embedproppull).
void propPull(int num, const glm::vec3& at, const glm::vec3& force);
// A blade left in the solid prop `num`, held by `hand` of `player` by its handle (QC embedprophold;
// vr_box3d_ragparts.cpp, "A blade held in a prop"): `handle` and `wound`, where they are now (units); `shift`, from the
// hand to where it holds the handle; `force` N at most level, `lift` N up. Called each frame it is held. The hold's
// pull now (N; 0 as it begins); -1 not a solid prop.
float propBladeHold(int              num,
                    edict_t*         player,
                    int              hand,
                    const glm::vec3& handle,
                    const glm::vec3& wound,
                    const glm::vec3& shift,
                    float            force,
                    float            lift);
// That hold over (the hand let go, took hold afresh). A dragged prop's (propDrag) too.
void propBladeRelease(int player, int hand);
// The solid prop `num` dragged by `hand` of `player` by the point of its shape nearest `target` (units; taken as the
// hold begins: flat-screen Grab, QC propdrag; vr_box3d_ragparts.cpp, "A big prop dragged by its surface"): that point
// pulled to the hand by a linear spring of `hertz`, `force` N at most level, `lift` N up. Called each frame it is held.
// The pull now (N; 0 as it begins); -1 not a solid prop, or let go of (its point more than `letGo` units off the hand).
float propDrag(int num, edict_t* player, int hand, const glm::vec3& target, float force, float lift, float hertz, float letGo);
// A prop that hand drags (the listen server's: the client draws the hand on it): its edict, the point held (world units, as
// it lies now) and the hand's turn there (held::axesFromAngles(handrot, true)'s, turned with it). False: none.
struct PropDragHold
{
    int       num{0};
    glm::vec3 at{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    float     off{0.f}; // units: that point from where the hold has the hand (the tests: the hands on its surface)
};
[[nodiscard]] bool propDragHold(int player, int hand, PropDragHold& out);
// Whether the line from `from` to `to` (units) meets a solid prop's shape (one climbShape takes), other than `skip`.
[[nodiscard]] bool climbRay(const glm::vec3& from, const glm::vec3& to, int skip = 0);
// As castProps, against the solid props only (the ones climbShape takes) and none skipped; or `inside`: `from` is in one
// already (true, `hit` not set; `from` and `to` the same: only that). The climbing feet's traces (vr_avatar.cpp). False: none met (or no Box3D world).
[[nodiscard]] bool propTrace(const glm::vec3& from, const glm::vec3& to, PropHit& hit, bool& inside);

// Ragdolls (vr_ragdoll; vr_box3d.cpp, "Ragdolls"). Whether edict `num` is one.
[[nodiscard]] bool isRagdoll(int num);
[[nodiscard]] int  liveRagdolls();
// (impacts' tests) Edict `num`'s driven ragdoll's fall (its last or now: ragactive's): its launch (0..1: a shove's or
// kick's send off, ragflail), its flail at most (0..1) and its torso's turn at most (rad/s). False: none driven.
bool ragdollFallStats(int num, float& launched, float& flail, float& spin);
// The ragdoll tests (vr_ragtest.cpp, vr_ragdoll_act): whether `ent` is of a kind whose ragdoll is driven (vr_ragdoll_active's
// classes: grunts, enforcers, knights, death knights, ogres, zombies); edict `num`'s ragdoll's drive (null: no ragdoll).
[[nodiscard]] bool activeKind(const edict_t* ent);
[[nodiscard]] bool activeKindNamed(const char* classname); // ... by its classname (the Death Studio's list)
[[nodiscard]] const ragactive::State* activeState(int num);
// Knockdowns (vr_knockdown; vr_box3d.cpp "Knockdowns"; QC vr_knockdown.qc). Whether `ent` can be one (a monster with a rig,
// ragdolls on); its ragdoll made now, alive (.vr_knockdown 1, touchable and not solid); its getting up: the get-up's
// first frame fitted to how it lies (frameA, or frameB if that fits better; -1 none), room for its box mins..maxs found
// within `range`, its ragdoll gone and blended into its animation: 0 no room (it stays down), else 1 or 2 (the frame
// chosen), its origin and yaw set there.
// With vr_ragdoll_active_getup (its kind's: vr_ragdoll_active's classes; not in a liquid nor `anywhere`) its body
// rises through its get-up first: -1 while it does (the QC asks again; not asked for 0.35 s, it slumps), then 3 or 4
// (risen: 1 or 2 plus 2), standing in its get-up's last frame, handed back to the animated monster.
[[nodiscard]] bool canRagdoll(edict_t* ent);
bool               ragdollKnockdown(edict_t* ent);
int ragdollGetUp(edict_t* ent, int frameA, int frameB, const glm::vec3& mins, const glm::vec3& maxs, float range, bool anywhere = false);
// Active staggers (vr_ragdoll_active_stagger; archive/ROUND22.md, "Active ragdolls: stagger, judo, get-up"). Whether a
// shove makes `ent` stagger (its kind's, ragdolls on); its stagger begun (its ragdoll just made by ragdollKnockdown:
// shoved along level `dir` with `push`, its `balance` 0..1, carried `reach` units by the shove standing); how it goes:
// 1 staggering, 0 fallen (a knockdown now; or no ragdoll), 2 recovered (handed back to the animated monster standing,
// box mins..maxs, .vr_knockdown 2).
[[nodiscard]] bool ragdollCanStagger(edict_t* ent);
// Whether a hand may take `ent` by a limb (vr_foegrab.cpp limbGrab): ragdollCanStagger's kinds and those driven alive
// only in a hand (the fiend; not in the air). ragdollLimbTaking: `ent` is being taken so in this call (the QC's
// VR_FoeGrab_RagGrab begins its stagger; null after it): what lets such a kind's stagger begin.
[[nodiscard]] bool ragdollCanLimbGrab(edict_t* ent);
void               ragdollLimbTaking(edict_t* ent);
// Whether `ent`'s kind shoves its holder off with a thrash (a beast's: the fiend; vr_foegrab.cpp shoveOffPose).
[[nodiscard]] bool ragdollLimbThrashes(edict_t* ent);
// A drowning monster struggling as a ragdoll (vr_ragdoll_active_drown; QC VR_Knockdown_Drown): whether `ent` can (its
// kind driven alive, vr_ragdoll_active_liquids on); its knockdown's ragdoll just made: its living swim to begin frantic
// (false: no ragdoll).
[[nodiscard]] bool ragdollCanDrown(edict_t* ent);
bool               ragdollDrowning(edict_t* ent);
// Its neck snapped (vr_foegrab.cpp neckSnap; vr_foegrab_necksnap_loose): `ent`'s ragdoll's neck joints (its head's, up
// to its chest) set loose (wide cone and twist, no spring, a little friction), never driven again: its head flops.
// False: no ragdoll, no head, or the option off.
bool ragdollNeckSnapped(edict_t* ent);
// Ragdoll `num`'s head against its chest now (degrees): the swing off its joint's rest direction and the twist about
// it (the outermost neck joint's). False: none.
bool ragdollNeckAngle(int num, float& swing, float& twist);
// A living knockdown lifted off its feet by a player's two hands (vr_foegrab.cpp's lift): `on`, its ragdoll flails (as
// in lava: ragactive::beginFlail; only the kinds driven alive); off, it stops (its strengths fade). False: not begun
// (no ragdoll, not an active kind, swimming), or (off) it wasn't flailing.
bool ragdollFlail(edict_t* ent, bool on);
// A living monster's ragdoll (of the active classes) guarding its head from a blow coming from `at` (units) for `hold`
// s: its arms up before its face (vr_ragdoll_active_guard; QC VR_Guard_Raise). False: it can't.
bool ragdollGuard(edict_t* ent, const glm::vec3& at, float hold);
// A living armed monster's ragdoll (of the active classes) aiming its gun arm (the hand nearest `grip`, units) at `at`
// (units) for `hold` s at `strength` 0..1 (vr_agrunt_ragfire's prototype; QC VR_AG_RagFire); `barrel` (a direction,
// zero none): its gun's line as drawn on the hand, its wrist turned to bring it onto `at` (ragfire2); `look` (units,
// zero none: `at`): what its torso and head turn to while it lies (ragfire3). False: it can't.
bool ragdollAim(edict_t*         ent,
                const glm::vec3& at,
                const glm::vec3& grip,
                float            hold,
                float            strength,
                const glm::vec3& barrel,
                const glm::vec3& look);
// `farther`: its travel's limit (4 m) times this (at least 1; a two-hand shove's hands, a running shove: QC VR_Bash_Hit).
bool ragdollStagger(edict_t*         ent,
                    const glm::vec3& dir,
                    float            push,
                    float            balance,
                    float            reach,
                    float            recoverAt = -1.f,
                    bool             sure      = false,
                    float            farther   = 1.f);
// `ent`'s living ragdoll paced (an elite's, QC ragdollpace): its staggers `stagger` times quicker (StaggerInfo::pace),
// its get-up's rise `rise` times. False: no ragdoll.
bool ragdollPace(edict_t* ent, float stagger, float rise);
// A shove over a ledge (QC VR_Knockdown_LedgeBackpedal): a stagger that backpedals `carry` units along `dir`, at
// `speed` u/s at first and slowing evenly, on its feet until the floor is gone from under its pelvis; it never goes
// over before that. False: it can't.
bool ragdollBackpedal(edict_t* ent, const glm::vec3& dir, float push, float balance, float carry, float speed);
// A shove along `dir` (its push `push`: one hand 0.7, two 1) on a living one rising through its get-up (QC
// VR_Knockdown_GetUpShove; vr_knockdown_getup_shove): 1 back down, a fall along it; 2 a balance step (a stagger: a
// shove weaker than `stepBelow` on one at least `late` through its get-up, 0..1); 0 not rising (nothing done).
int ragdollRiseShove(edict_t* ent, const glm::vec3& dir, float push, float stepBelow, float late);
// stagger2: a blow along `dir` (its push `push`, its carry standing `reach` units, `farther` ragdollStagger's) on a living
// one already staggering (QC VR_Knockdown_Try): `topple`, 1, over at once, a fall along it with the blow's push added to its
// parts' speed; else 2, its stagger begun again at `balance` along the new blow's carry (vr_knockdown_restagger_push times
// a fresh shove's) and what was left of the first's, summed. 0: not staggering (a tug's, a ledge's: nothing done).
int ragdollRestagger(edict_t* ent, const glm::vec3& dir, float push, float balance, float reach, float farther, bool topple);
int ragdollStaggered(edict_t* ent, const glm::vec3& mins, const glm::vec3& maxs);
// Limb grabs (raggrab; vr_foegrab_ragdoll; vr_foegrab.cpp limbGrab): `ent`'s stagger (just begun by the QC's
// VR_FoeGrab_RagGrab, standing) is a hand's hold's: its hands hold it with `force` N at `hertz` (a second hand's
// too); held, it goes over at `lean` of its lean limit. False: not staggering.
bool ragdollLimbGrab(edict_t* ent, float force, float hertz, float lean);
// Each frame a hand holds it: its stance follows the hold (`give`: Stagger::ledGive's, a body's mass over it N for each
// m/s), its pin's force `pin` of its own (back as it is let go of), and it never recovers while held. False: not a limb
// grab's stagger now (fallen, recovered).
// The hand that holds a leg gone `yank` m from where it took it takes it off its feet.
// `firm` (1 or more; foeshove s0): how much firmer than a grunt it stands: its pin's spring that many times stiffer
// (measured: at its 5 Hz a mini boss's pin gave 1 kN a metre, a grunt's 1.5: the 1158 N of a hand led its pelvis as far
// as the hand went), a lifted foot that much longer before it goes over, a held leg's foot planted from 2 on.
// `reach` (0..1; foeshove3): its steps go after its body's sway this share of a free body's (Stagger::heldReach),
// until a hand holding it has gone `pulled` m from where it took it (led off its place: in full from then).
// `pull`, `pullSpeed` (foeshove4): a firm pull takes it off its feet at once, by any part: a hand holding it gone
// `pull` m on in one go (level or down: a lift is none), its evened speed `pullSpeed` m/s or more all that way
// (pull 0: never). Both by its kind, the caller's: a still, trembling or struggling hand is no pull, a slow lead
// neither (its steps go after that).
struct LimbHold
{
    float give{0.f}, pin{1.f}, yank{0.25f}, firm{1.f}, reach{1.f}, pulled{0.3f}, pull{0.f}, pullSpeed{1.f};
};
bool ragdollLimbHeld(edict_t* ent, const LimbHold& hold);
// Let go of (every hand): by its body's level speed now (m/s), under `weak` it recovers at once (`quick` s on, back
// into its animation), from there a shove's stagger along its motion (`push` a fresh shove's per m/s, at `balance`),
// over `topple` it goes over. The speed out (m/s); 0 not staggering (fallen already), 1 recovers, 2 staggers on, 3
// goes over.
// A slip's (its last hold slipped off it this moment, box3d's own `slips` rule; foelimbs s1, his answer D): it recovers
// (`quick` s on) and fights on whatever its speed, unless it leans past `slipLean` of a stagger's lean limit
// (vr_ragdoll_active_stagger_lean): then it goes over along its lean; `slipped` out says which rule ran.
struct LimbRelease
{
    float weak{1.f}, topple{2.5f}, quick{0.25f}, push{0.5f}, balance{0.5f}, slipLean{0.6f};
    bool  slipped{false};           // out
    float lean{0.f}, leanMost{0.f}; // out: a slip's lean and the most it recovers from (degrees)
    bool shoved{false}; // in (foeshove2, foeshove3): it shoved its holder off: it recovers (its lean is its push's own)
};
int ragdollLimbRelease(edict_t* ent, LimbRelease& p, float& speed);
// (foeshove2) A limb grab's stagger, going (standing, held or just let go of): how far it leans now, the lean it goes
// over at while held (degrees), its body's level speed (m/s: its parts' momentum over its mass, as
// ragdollLimbRelease's) and (foeshove3) the speed of the fastest hand holding it (m/s, against its player's own place:
// a yank is the arm's, not the body's sway under a still one, nor a knock that takes the player along). False: none (down, recovered, no ragdoll).
struct LimbStance
{
    float lean{0.f}, limit{0.f}, speed{0.f}, hand{0.f};
};
[[nodiscard]] bool ragdollLimbStance(edict_t* ent, LimbStance& out);
// (foeshove2) A held one shoving its holder off (vr_foegrab.cpp shoveOffStep, each frame of its shove): its hands from
// a guard before its chest by `hand` (0 the right hand's, 1 the left's: x towards `at`, level; y to its left; z up;
// units, or shares of its arm's length: `byArm`), its torso turned `yaw` to its left and pitched `pitch` forward
// (degrees), all blended over its stagger's arms by `weight`, its arms at `strength` (a reach's, 0..3). `at`: the
// holder (units). False: no limb grab's stagger going.
struct LimbShove
{
    glm::vec3 at{0.f};
    glm::vec3 hand[2]{};
    bool      byArm{false};
    float     yaw{0.f}, pitch{0.f};
    float     weight{1.f}, strength{1.5f};
    // (foeshove5) Its whole body with the push, in shares of its pelvis's height over its feet: `lunge` along the push
    // (negative: drawn back, the wind-up's; positive: thrown in, the push's), `sink` down (it coils).
    float lunge{0.f}, sink{0.f};
};
bool ragdollLimbShove(edict_t* ent, const LimbShove& s);
// A two-hand throw's fall (after ragdollTopple): its arms bracing, its torso curling, the parts nearest `palms` (units,
// `count` of them) slack a moment; its legs keep their tone `legsHold` s (ragactive::beginFall: a leg sweep's). False:
// no ragdoll.
bool ragdollThrown(edict_t* ent, const glm::vec3& dir, const glm::vec3* palms, int count, float legsHold = 0.f);
// `ent`'s ragdoll is thrown now (the ragdoll triggers' Thrown Body: QC VR_KdTrig_BodyHit as it strikes a living
// monster); with `velocity` (units/s, not zero) every part of it is set going at that first (ragdollfling: the tests').
// False: no ragdoll.
bool ragdollMarkThrown(edict_t* ent, const glm::vec3* velocity = nullptr);
// `ent`'s ragdoll passes through player `player`'s (entity number) hands' bodies (and his body:
// vr_box3d_throw_grace_body) for `seconds` from now at least (a throw's grace, as a thrown prop's:
// vr_box3d_throw_grace; a later call may lengthen it, never shorten it). False: no ragdoll.
bool ragdollGrace(edict_t* ent, int player, float seconds);
// The two-hand throw's topple (vr_foegrab_throw_topple; archive/ROUND21.md, "Holding enemies"): `ent`'s ragdoll (just
// made by ragdollKnockdown) turned over about its feet towards level `dir`, a sweep: its parts' shared launch (the
// throw's push and lift) shared out by height (the feet none, the top all), `topple` rad/s about the level axis through
// its feet across `dir` (its top's speed), `spin` rad/s about the vertical through its middle. Its feet (its lowest
// parts) are swept back against `dir` at `feet` units/s, the turn about a pivot raised to match (the top as fast as
// before, the whole turning faster: it spins in place); `feet` 0: held on the floor (level motion none) for `hold` s
// (swept: at most that long, until it has turned a quarter). The throw's (vr_foegrab_throw_topple), and a shove's over
// a ledge (ragdollShove). False: no ragdoll. `launch`: the share of that launch its top keeps (its parts by height: the
// feet none), 1 the throw's; less, it topples over slower from the launch. (`hold` 0.5 s: the throw's, the author's
// Feet Held before the sweep replaced it.) `whole`: every part keeps its launch, its level part times `launch`, and
// none is held (`feet` and `hold` unused), the turn about the floor under its feet added: it goes on over a ledge,
// turning over as it falls (a shove's over a ledge: ragdollShove).
bool ragdollTopple(edict_t*         ent,
                   const glm::vec3& dir,
                   float            topple,
                   float            spin,
                   float            feet,
                   float            hold   = 0.5f,
                   float            launch = 1.f,
                   bool             whole  = false);
// A shove's knockdown (vr_knockdown_shove_*; archive/ROUND21.md, "A shove's knockdown: travel and a quarter turn"):
// `ent`'s ragdoll (just made by ragdollKnockdown) driven for the shove's length (box3d's driveShove), its travel apart
// from its turn: its middle carried `travel` units along level `dir` (the turn about its feet's own share of that
// included), slowing evenly from at most the launch's speed; turned `angle` rad about its feet towards `dir` over
// `time` s (a gravity-like curve, landing flat at a quarter), never faster than `maxSpin` rad/s, its feet `lag` of the
// travel behind. `ledge`: shoved over one: pushed whole (its level launch times `keep`, at least `minSpeed` u/s) and
// turned `topple` rad/s about the floor under its feet (ragdollTopple's whole), kept going so until it has gone `reach`
// units (past the edge) or dropped, its turn kept at `topple` until it leans `angle`, never faster than `maxSpin`,
// until it lands; past the edge, its middle's speed along the shove eased down to `over` times the kept speed (1 or
// more: left as it is). False: no ragdoll.
struct RagdollShove
{
    float travel{0.f};
    float angle{1.5707963f};
    float time{0.6f};
    float lag{0.3f};
    float maxSpin{5.2f};
    bool  ledge{false};
    float keep{1.f};
    float minSpeed{80.f};
    float reach{0.f};
    float topple{0.f};
    float over{1.f};
};
bool ragdollShove(edict_t* ent, const glm::vec3& dir, const RagdollShove& p);
// Tests (the throw's trace): `num`'s ragdoll's pelvis, head (its rig's head, else its highest part) and feet (the middle of
// the parts ragdollTopple held, else of those in its lowest quarter at the first call), units. False: no ragdoll.
bool ragdollStance(int num, glm::vec3& pelvis, glm::vec3& head, glm::vec3& feet);
// Living player holding a limb (if any), and the own-body check for a ragdoll's shot.
[[nodiscard]] edict_t* ragdollHolder(int num);
// Consume a rare off-target attempt during a real player's limb hold.
[[nodiscard]] bool ragdollPanicDue(int num);
void               ragdollCheckBarrel(int num, float dt, const glm::vec3& grip, const glm::vec3& muzzle, bool onTarget);
[[nodiscard]] bool ragdollBlocksShot(int num, const edict_t* gun, const glm::vec3& muzzle, const glm::vec3& end);
#ifndef QVR_NO_TESTS
// Test 237: torso depth of the skinned palm and weapon centre, in units (-1 if unavailable).
void ragdollGripDepth(int num, float& hand, float& gun);
// Test 284: how much (units) of the line from `from` to `to` (a held gun's barrel, its grip to its muzzle) lies inside
// ragdoll `num`'s own torso, head and legs; `part` the name of the one it is longest in ("-" none). -1: no ragdoll.
[[nodiscard]] float ragdollLineInside(int num, const glm::vec3& from, const glm::vec3& to, const char*& part);
#endif
// Tests (vr_knockdown_gun_collide, vr_agrunt_test 258): how deep (units) the gun shapes of edict `num`'s living ragdoll
// (vr_box3d_gunbody.cpp; `guns` how many) lie in its own torso and legs now, the deepest of points through each box in
// those parts' shapes; `drawn` the same for its weapons' entities as the server has them (a frame behind the drawn
// ones, with or without shapes); `drift` the farthest a gun shape's box corner is off the weapon as drawn on its hand
// from the latest step (hitreact::ragdollWeaponStep; -1 not known). -1: no ragdoll.
[[nodiscard]] float ragdollGunDepth(int num, int& guns, float& drawn, float& drift);
// gunclear: how deep (cm) ragdoll `num`'s main weapon, as drawn on its hand, lies in its own hips, belly, legs, head
// and other arm (the deepest; `part` which), `chest` in its chest (a stock is shouldered there). -1: no weapon on it.
[[nodiscard]] float ragdollGunInBody(int num, float& chest, const char*& part);
// Tests (corpsegun, vr_agrunt_test 281): how deep (units) the gun shapes of edict `num`'s ragdoll (`guns` how many) lie
// in the level's solid (the world's BSP) now, the deepest of points through each box; `drawn` the same for the weapons
// its hands hold as the server has them. -1: no ragdoll.
[[nodiscard]] float ragdollGunLevelDepth(int num, int& guns, float& drawn);
// Tests (corpsegrip, vr_agrunt_test 280): how far (units) world point `at` is from weapon entity `num`'s model box (its
// bounds as placed; 0 inside). -1: no such weapon.
[[nodiscard]] float weaponGap(int num, const glm::vec3& at);
// fallstick (4) (vr_embed_blade_collide): blade `blade` stuck in `host` from `entry` (where it went in, units) out to
// its hilt's end `butt`, as placed this server frame (vr_axestick.cpp serverFrame): a capsule on the part of `host`'s
// ragdoll it is in, meeting the level only, so the body lies on its blade and never pushes it through the floor. Made
// the first time, refitted when it moves on the part; nothing without a ragdoll. Taken off by the ragdoll's step when
// the blade comes out. fallstick (5): true when the blade as placed goes into the level and its capsule stays where it
// was (never made in the level): `keptEntry`/`keptButt` its line now (units), where the caller draws the blade instead.
[[nodiscard]] bool ragdollBlade(edict_t*         host,
                                edict_t*         blade,
                                const glm::vec3& entry,
                                const glm::vec3& butt,
                                glm::vec3&       keptEntry,
                                glm::vec3&       keptButt);
// fallstick (6): edict `num` goes down under a fall's stab for `seconds` from now (QC vr_embedhold's collapse window):
// with vr_embed_blade_collide 2 (the default) a blade capsule is made on his ragdoll only meanwhile, and taken off after.
void ragdollBladeWindow(int num, float seconds);
// Tests: how many blade capsules edict `num`'s ragdoll has, and the lowest point of them (units; 0 none).
[[nodiscard]] int ragdollBladeShapes(int num, float& lowest);
// Whether hand point `at` (units) is within vr_ragdoll_grab_reach of a limb of edict `num`'s ragdoll (a hand touching it).
[[nodiscard]] bool ragdollReach(int num, const glm::vec3& at);
// Tests (corpsegrip): how far (units) world point `at` is from the nearest part of edict `num`'s ragdoll, as
// ragdollReach measures it. -1: no ragdoll.
[[nodiscard]] float ragdollGap(int num, const glm::vec3& at);
// Whether a hold on part `part` of edict `num`'s ragdoll is a hold on the weapon riding its part `rides` (QC
// VR_AG_RagProp) with its grip at `grip`: that part, the part holding it (a loose piece's holder, the gun welded there;
// else `rides`), that arm's hand or forearm, or the other arm's with its hand on the grip.
[[nodiscard]] bool ragdollWeaponHold(int num, int rides, int part, const glm::vec3& grip);
// The hands and the limbs (QC's builtins: ragdollgrab, ragdollrelease, ragdollheld, ragdollreach). `hand`: QC's (0 the
// off hand, 1 the main). grab: take the limb of `corpse` the hand is on; release: let go (the limb keeps `velocity`,
// units/s). grab's answer: RagdollGrabResult (the weapon's: the grab query gave it to the armed monster's weapon).
enum class RagdollGrabResult : int
{
    None   = 0,
    Limb   = 1,
    Weapon = 2,
};
RagdollGrabResult ragdollGrab(edict_t* corpse, edict_t* player, int hand);
// Flatscreen Grab (QC ragdollgrabreach / ragdollthrow): reach-grab a limb of `corpse` nearest `target` within
// `reach` units (preferring a part other than `avoidPart` when >= 0; returns part + 1, 0 none); throw releases all hands
// of `player` holding `corpse` and launches its non-cut parts with `velocity` (units/s, scaled by vr_ragdoll_throw).
// `aim` (the crosshair's direction through `target`; zero: none): the limb it meets beyond `target` is the one taken.
int  ragdollGrabReach(edict_t*         corpse,
                      edict_t*         player,
                      int              hand,
                      const glm::vec3& target,
                      float            reach,
                      int              avoidPart = -1,
                      const glm::vec3& aim       = glm::vec3{0.f});
bool ragdollThrowWhole(edict_t* corpse, edict_t* player, const glm::vec3& velocity);
// The armed monsters' tug-of-war (QC ragdolltug; vr_box3d_ragparts.cpp tugRagdoll): what 0 begin (the hand holds the
// limb nearest `grip` at the weapon's lever, `force` N at most, its arm pulling at `strength`), 1 the hold's pull (N;
// -1 none), 2 over (its stagger up again `strength` s on).
float ragdollTug(edict_t* ent, edict_t* player, int hand, int what, const glm::vec3& grip, float strength, float force);
// A soft hold (vr_foegrab.cpp: an enemy thrown or lifted, held on): hand `hand` (QC's) of `player` holds the limb of
// `ent`'s ragdoll nearest it, within `reach` units of its surface, by a spring of at most `force` N at `hertz`, let go of
// when the limb lags `stuck` units off for half a second. The QC's held field must name `ent` (else it ends next step);
// let go of as any (ragdollRelease). `head`: its head's part instead of the nearest, if not cut off and its middle within
// `reach` and 12 units more (the neck snap's: the hands held its head). `torso` (a lift): its chest or pelvis instead of
// an arm across it (an enforcer's forearms before his chest, his rifle in both hands), the torso's surface within 10
// units more than the arm's (else that arm: lifted by it, it hung slack and could not flail). `pack` (lifted by its worn
// backpack): its pack's point nearest the hand instead, within `reach` (the chest part that
// carries the pack's shape, the hold on the pack: wornPack 2 and 3 read it).
bool ragdollHoldSoft(edict_t* ent,
                     edict_t* player,
                     int      hand,
                     float    reach,
                     float    force,
                     float    hertz,
                     float    stuck,
                     bool     head  = false,
                     bool     torso = false,
                     bool     pack  = false);
// That soft hold's most force (N), changed to `force` unless it is < 0, and its spring's rate to `hertz` (Hz) unless it
// is <= 0 (the leg pull's: firmed up once it lies, to drag it); -1 if the hand has no soft hold (none, or the usual
// hold of a hand taking a limb: vr_ragdoll_grab_force's).
float ragdollHoldForce(edict_t* player, int hand, float force = -1.f, float hertz = 0.f);
// What `ent`'s ragdoll weighs (N: its parts' masses, its cut ones not, times the world's gravity); 0: no ragdoll.
[[nodiscard]] float ragdollWeight(edict_t* ent);
// Its mass alone (kg: a grunt's 80), edict `num`'s; 0: no ragdoll.
[[nodiscard]] float ragdollBodyMass(int num);
void                ragdollRelease(edict_t* player, int hand, const glm::vec3& velocity);
// The toolgun's physgun on a ragdoll (vr_toolgun.cpp; vr_box3d_ragparts.cpp, "The physgun's
// hold"): a spring from the beam's point to the part of edict `num`'s ragdoll the beam from `from` along `dir` (unit)
// meets first within `range` units (none: the part nearest `fallback`), at that point; the part and the distance along
// the beam to it out. False: not a ragdoll. Move: its target each frame (units); false, the hold is over (the ragdoll
// gone, the part cut off, the world made again). Release: let go, the part keeps at least `velocity` (units/s) along
// it. Points (tests): the held point and the ragdoll's root part's middle now (units); false: none held.
// `holder`: whose physgun (toolsync: the player's client slot, 0 the first; the Ragdoll Tool's hand is 0's): each
// holder has its own spring, at most one each (a new grab ends the holder's old one).
bool physgunRagdollGrab(int              holder,
                        int              num,
                        const glm::vec3& from,
                        const glm::vec3& dir,
                        float            range,
                        const glm::vec3& fallback,
                        int&             part,
                        float&           distance);
bool physgunRagdollMove(int holder, const glm::vec3& target);
void physgunRagdollRelease(int holder, const glm::vec3& velocity);
bool physgunRagdollPoints(int holder, glm::vec3& grip, glm::vec3& root);
// 0 nothing, 1 holding a limb; the distance (units) from the hand to the limb's held point (-1: none).
[[nodiscard]] int   ragdollHeld(edict_t* player, int hand);
[[nodiscard]] float ragdollHandReach(edict_t* player, int hand);
// A hand's hold on a limb (not a pull), for the hand drawn on it and its fingers closed round it (vr_view.cpp; a listen
// server's: the client reads it): edict `num`'s part `part`, the hand's place and turn in that part's frame (`at`
// units, `turn`: the world's are rot * at + pos and rot * turn, rot and pos the part's as ragdoll::publish gives them,
// the turn as held::axesFromAngles(handrot, true)'s). Edict `player`'s hand `hand` (QC's: 0 the off hand). False: none.
struct RagdollHold
{
    int       num{0};
    int       part{-1};
    glm::vec3 at{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f};
    bool  tug{false}; // an armed monster's tug-of-war (ragdolltug): the hand holds its weapon, the hold its hand's limb
    float stretch{1.f};    // ... its held arm drawn up to this much longer towards `target` (ragdollTug what 9; 1 none)
    glm::vec3 target{0.f}; // where the hold pulls the limb's point `at` (your hand: world units, the server's step)
    bool kept{false}; // a flat-screen Grab's, kept at the grab's arm length (vr_flat_grab_push: up to the reach ahead)
};
[[nodiscard]] bool ragdollHold(int player, int hand, RagdollHold& out);
// Where on the ragdoll that hand's hold grips now (its anchor on the part, world units): the neck snap's head zone test
// (vr_foegrab.cpp ragdollNeckCheck). False: no ragdoll hold.
[[nodiscard]] bool ragdollHoldPoint(int player, int hand, glm::vec3& out);
// The joint edict `num`'s ragdoll's part `bone` hangs by (its shoulder, hip, neck), world units: a limb torn off
// (vr_foegrab_rip.cpp). False: no ragdoll, no joint or cut already.
[[nodiscard]] bool ragdollPieceJoint(int num, int bone, glm::vec3& at);
// A blade's spring on this hand (ragdollTug what 12): where it holds the limb, where it pulls it to, its most force (N). For the debug view.
[[nodiscard]] bool ragdollBladeSpring(int player, int hand, glm::vec3& limb, glm::vec3& target, float& force);
// A limb's point (flames on a ragdoll: vr_burning.qc): the limb nearest `at` (-1: not a ragdoll); a point into a limb's
// space (units) and back.
[[nodiscard]] int ragdollBone(int num, const glm::vec3& at, float within = -1.f); // (within >= 0: -1 when farther)
// Ragdolls in a world box (the buzzsaw's blade: QC rogue_buzzsaw.qc): the lowest edict number above `after` whose
// ragdoll has a part in lo..hi (0 none); the first part of edict `num`'s after `after` in it (-1 none), `at` its point
// nearest the box's middle.
[[nodiscard]] int ragdollInBox(const glm::vec3& lo, const glm::vec3& hi, int after);
[[nodiscard]] int ragdollPartInBox(int num, const glm::vec3& lo, const glm::vec3& hi, int after, glm::vec3& at);
// Tests (vr_mock_hand_to ... ragdoll): the middle of part `part` (-1: the one nearest `from`; -2 its head; -4 the first
// whose bone's name begins with `name`, e.g. "shin_r": rigs number their parts differently) of the ragdoll nearest
// `from` (units); its edict number, 0 if none (or no such part).
int                     ragdollPartCentre(const glm::vec3& from, int part, glm::vec3& out, const char* name = nullptr);
[[nodiscard]] glm::vec3 ragdollPoint(int num, int bone, const glm::vec3& p, bool toWorld);
// That part's middle (its mass centre) in the world (units); '0 0 0' none.
[[nodiscard]] glm::vec3 ragdollPartMiddle(int num, int bone);

// Decapitation (archive/ROUND21.md, "Decapitation"; QC vr_decap.qc). `ent`'s ragdoll loses its head (its rig's head
// bone and the bones on it: their bodies and joints go, the mesh's head is drawn at the neck); a dead monster with a
// rig and no ragdoll yet (a live one just killed, a dying or lying corpse) gets one now from the frame it is in,
// whatever Most Ragdolls. `blade`: the blade's velocity at the cut (units/s): the head is launched with
// vr_decap_head_speed of it and vr_decap_head_lift up, spun as the swing turns it. False (nothing done) without a rig
// with a head, with ragdolls off, or already headless. `settle`: its parts' motion (linear and turning) times this at
// its next step, after this frame's knocks and pushes have reached them (a head pop's: vr_decap_pop_body_speed; 1 as it
// is). A limb uses the same path at joint bone (-1 for the head). Source is the actor that caused the effect.
bool ragdollCutLimb(edict_t* ent, int bone, const glm::vec3& blade, float settle, const edict_t* source);
// After a cut: 0 the piece's middle then (a limb's: its model's origin), 1 its angles (an alias model's), 2 its launch
// velocity (units/s), 3 its spin (rad/s, world: a prop's .vr_spin); the stump of `bone` (-1 the head) now: 4 its joint,
// 5 the way out of it (unit); 6 the middle of `bone`'s piece now, before a cut (the tests); 7 (the cut bones, the last
// cut's joint, the parts left); 8 (the bones the last cut took). Zero if none.
[[nodiscard]] glm::vec3 ragdollCut(int num, int what, int bone = -1);
// The joint a hit at `at` on `ent` would cut: the bone of its vertex nearest (as drawn: a ragdoll's bodies, else its
// frame where it stands), then the nearest of that bone's own joint and its children's; its rig's head for the head's
// bones; -1 the torso (or nothing); -2 no rig.
[[nodiscard]] int limbAt(edict_t* ent, const glm::vec3& at);
// The bone of `ent`'s rig whose vertex is nearest `at` (as drawn, as limbAt finds it), `name` its rig's name for it
// ("shin_l", "thigh_r"; the leg grabs: vr_foegrab.cpp legPartAt), `end` (if given) its far end as drawn (a thigh's: its
// knee); -1 none (no rig).
[[nodiscard]] int boneAt(edict_t* ent, const glm::vec3& at, const char** name, glm::vec3* end = nullptr);
// The bone of `ent`'s rig named `name` (its rig's names, as boneAt's), -1 none (no rig, no such bone).
[[nodiscard]] int boneNamed(edict_t* ent, const char* name);
// `ent`'s limbs: 0 its limb joints not cut (bits; not the head's), 1 its head's bones, 2 its bones cut off, 3 its head
// bone (~0 none), 4 the bones a cut at `bone` would take now, 5 `bone`'s parent.
[[nodiscard]] za::U32 limbInfo(edict_t* ent, int what, int bone);
// The model of the limb at joint `bone` of `ent` (vr_limbmodel.cpp: just cut, the piece cut; else the limb as it is),
// "" if none.
[[nodiscard]] const char* limbModel(edict_t* ent, int bone);
// The piece a cut at `bone` of `ent` takes now (-1 or its head bone: the head; just cut, the piece cut; a body gibbed
// whole, the limb as it is): 0 {kg it weighs, the ragdoll's mass, its share of it}: by the kind of limb (limbMassShare:
// a hand a little, a thigh a lot); 1 its cut end (the joint) in its model's space (rest units,
// unscaled: about the limb model's origin; the head's, its bone's middle). Zero: no rig or no such limb.
[[nodiscard]] glm::vec3 limbPiece(edict_t* ent, int bone, int what);
// Where the limb at `bone` of `ent` is now (not cut: a body gibbed whole): 0 its model's origin, 1 its angles, 2 its
// velocity, 3 a point on its own bone's surface.
[[nodiscard]] glm::vec3 limbPlace(edict_t* ent, int bone, int what);
// A cut-off limb jointed as its ragdoll was (vr_box3d_limb.cpp). limbMade: `ent` is new, what the cut at `bone` took
// off `from`; limbGrip: a hand at `hand` takes it (the part there is the entity from then on, the rest hangs).
void limbMade(edict_t* ent, edict_t* from, int bone);
void limbGrip(edict_t* ent, const glm::vec3& hand);
// The same for a hand that never chose where it took it (flat play's): by the part a fist closes on best, its joints
// straight, so it is held one way however it lay and hung.
void limbGripStraight(edict_t* ent);
// Its part `part` is the entity from now on, in place (limbGrip's, and the hand left alone on another part of it).
void limbRoot(edict_t* ent, int part);
// The part of it nearest `at` (-1: not one); the second hand's pull of one, from where it has it (`local`, that part's).
[[nodiscard]] int limbPartAt(edict_t* ent, const glm::vec3& at);
void              limbPull(edict_t* ent, int part, const glm::vec3& local, const glm::vec3& to);
// Part `part`'s place in the entity's own space (units; `scale` the piece's); false: not one, or no such part.
[[nodiscard]] bool limbPartPose(edict_t* ent, int part, glm::quat& rot, glm::vec3& pos, float* scale = nullptr);
// The middle of the part of it that is the entity, in the world (a bent limb's origin lies beside its flesh). False: not one.
bool limbFlesh(edict_t* ent, glm::vec3& at);
// The middle of what a blade goes through, in the entity's own axes (forward, left, up; units): that part's, or its box's.
[[nodiscard]] glm::vec3 limbMid(edict_t* ent);
// Its pose's serial: the same number, the same pose (0: not one).
[[nodiscard]] za::U32 limbSerial(int num);
// Its cut end `end` (its model's space, straight) as it is now.
[[nodiscard]] glm::vec3 limbEnd(edict_t* ent, const glm::vec3& end);
void                    limbList_f(); // vr_limb_list
// The worn backpack (vr_box3d_wornpack.cpp; QC vr_wornpack.qc, ragdollbone's QVR_WORNPACK): `what` 0 whether e's
// ragdoll wears it (1; 0 not, -1 no ragdoll); 1 torn off its ragdoll (1 if it was on); 2 the pull (N) of player `a`'s
// hand `b`'s hold if it is on e's pack (-1 none); 3 that hold's stretch (units: the hand from the pack's point it
// took); 4 how far point `p` is from its box (units; -1 none worn: not a wearer); 5 the stretch (units) of player `a`'s
// hand `b`'s hold on e's pack while e stands (foegrab's pack hold: the tracked palm from its spot on the pack; -1
// none); 7 how far (cm) that hold's drawn palm is off the pack's box (-1 none); 8 player `a` lifts living e by its pack
// (foegrab::packLift; how many hands hold it, 0 not lifted); 9 how far (units) its pack's middle is from its chest
// part's bone (the part carrying it; -1 none on: the tests).
[[nodiscard]] float wornPack(edict_t* ent, int what, int a, int b, const glm::vec3& p);
// Where e's worn backpack is drawn (its ragdoll's chest part, else as its model is posed: agarmor::packWhere): `what` 0
// its model's origin, 1 its angles (an alias model's), 2 its box's middle, 3 the half size of the level box round it as
// it is turned (its entity's size).
[[nodiscard]] glm::vec3 wornPackWhere(edict_t* ent, int what);
// All four of wornPackWhere's (`what` 0..3) at once: the same values, the pack's place found once.
void wornPackAll(edict_t* ent, glm::vec3 out[4]);
// e's worn backpack's box as it is now (the model's bounds: its ragdoll's shape, else on its posed model): its middle,
// its axes and its half size (units). False: none worn (vr_wp_worn not 1).
[[nodiscard]] bool wornPackBox(edict_t* ent, glm::vec3& mid, glm::mat3& axes, glm::vec3& half);
// Where the segment a..b (a box of half size `grow` swept along it) first meets e's worn backpack box (0..1; -1 not, or
// none worn), its point and its face's normal there.
[[nodiscard]] float wornPackSegment(
    edict_t*         ent,
    const glm::vec3& a,
    const glm::vec3& b,
    float            grow,
    glm::vec3&       point,
    glm::vec3&       normal);
// 1 if `at` (units) is on the head of edict `num`'s ragdoll (its part nearest, or within a few units of the neck:
// `neck` units if more, the melee's vr_decap_neck), 0 not (or no head), -1 not a ragdoll.
[[nodiscard]] int ragdollHeadAt(int num, const glm::vec3& at, float neck = 0.f);
// The neck of edict `num`'s ragdoll now (the neck snap's): `joint` its head's joint (units), `axis` the way from it to
// its head's middle (unit: the neck's line as it lies), `head` that middle. False: no ragdoll, or no head (or cut off).
bool ragdollNeck(int num, glm::vec3& joint, glm::vec3& axis, glm::vec3& head);
// The guns' convex pieces this session (vr_gun_pieces_cache): read from the disk, cut, files written (Setup's
// preparation reports them: vr_prepare.cpp).
struct GunPiecesCount
{
    int read{0};
    int cut{0};
    int written{0};
};
[[nodiscard]] GunPiecesCount gunPiecesCount();

// Read-only iteration over active Box3D props, corpses and ragdoll limb bodies near `origin` (within `maxDist` Quake
// units), for visual effects like interactive grass bending (vr_grass.cpp). No-op when no Box3D world exists.
// footprint: its half width (what it covers lying on the floor); halfHeight: its bottom this far under `pos`.
void forEachNearbyBody(
    const glm::vec3& origin,
    float            maxDist,
    za::FunctionRef<void(const glm::vec3& pos, float radius, const glm::vec3& vel, float footprint, float halfHeight)> fn);

} // namespace qvr::box3d
