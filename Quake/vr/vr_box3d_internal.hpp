#pragma once

// vr_box3d_internal.hpp -- what the parts of vr_box3d.cpp share (the rigid bodies in Box3D: see vr_box3d.cpp's
// comment). Internal: included by vr_box3d*.cpp alone. What was one file's anonymous namespace and more than one
// part uses is namespace box3d::detail (the world, its slots and categories, the helpers): its types and variables
// here (shared variables are inline or declared extern), its functions declared here and defined in the part that owns
// them. What one part alone uses stays in that part's anonymous namespace.
//
// The parts: vr_box3d.cpp (the world: helpers, step tasks, settings, building and destroying it, tool joints),
// _mesh (world mesh, hulls), _props, _corpses, _ragdoll, _knockdown, _ragparts (cuts, grabs, limbs),
// _hands (throws, hands, reach bodies), _step (before and after a step, VR_PhysicsFrameEnd), _contacts (filters,
// portal copies, pushes), _api (loads, queries), _debugdraw, _standing (players on props, the SV_ hooks), _climb
// and _diag (the commands, benches and tests). docs/vr-port/SOURCE_MAP.md has the map.

#include "cvar_type.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_defs.h"
#include "q_limits.h"
#include "mathlib.h"
#include "progdefs.h"
#include "progs.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"

#include "vr_box3d.hpp"
#include "vr_entref.hpp"
#include "vr_magmount.hpp"
#include "vr_hullleaves.hpp"
#include "vr_b3glm.hpp"
#include "vr_geom.hpp"
#include "vr_convex.hpp"
#include "vr_ragbody.hpp"
#include "vr_jobs.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_ragdoll.hpp"
#include "tunables/vr_tunables_ragdoll.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_physsound.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive.hpp"

#include "Zancle/Base/BitCast.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Vocabulary/Pair.hpp"
#include "Zancle/Vocabulary/Span.hpp"
#include "Zancle/Vocabulary/UniquePtr.hpp"

#include <box3d/box3d.h>

#include "Zancle/Base/Memcpy.hpp"
#include "vr_progs.hpp" // the using-directive below (qvr::progs)

using namespace qvr;
using namespace qvr::progs;

namespace box3d::detail
{

using qvr::b3glm::b3v;
using qvr::b3glm::fromB3;
using qvr::b3glm::glmv;
using qvr::b3glm::toB3;

using qvr::geom::smooth01;

// The hulls made for models, by what they were made from (and the world's scale).
struct PropHullKey
{
    const qmodel_t*     model;
    int                 frame;
    za::Array<float, 6> box;
    bool                operator==(const PropHullKey&) const = default;
};
// A gun's shape as a hand holds it, in place of the key's frame (gunKey), and mirrored for the off hand.
constexpr int inHandFrame   = -2;
constexpr int mirroredFrame = -3;

struct PropHullKeyHash
{
    [[nodiscard]] za::U64 operator()(const PropHullKey& k) const
    {
        za::U64 h = ankerl::unordered_dense::hash<const void*>{}(k.model) ^
                    (static_cast<za::U64>(static_cast<za::U32>(k.frame)) * 0x9E3779B97F4A7C15ull);
        for (const float f : k.box)
        {
            // (+ 0.f: -0 and +0 are one key, as they are equal)
            h = (h ^ ZA_BIT_CAST(za::U32, f + 0.f)) * 0x100000001B3ull;
        }
        return h;
    }
};

// The sync's buffers (the server's frame: the main thread; Box3D steps with one worker, the caller's).
struct Box3dScratch
{
    za::Vector<glm::vec3>     propVerts;     // a prop's drawn vertices, its hull made (propHull)
    za::Vector<glm::vec3>     actorVerts;    // an actor's (actorHull)
    za::Vector<glm::vec3>     corners;       // a body's shapes' corners (floorDepth)
    za::Vector<int>           untried;       // the props to wake (wakeUntried)
    za::Vector<b3BodyId>      sleepers;      // the bodies to wake (wakeAround)
    za::Vector<b3ContactData> moverContacts; // a brush entity's touching contacts (setMoverType, noteBrushTouches)
    za::Vector<za::U8>        carried;       // by edict: carried by a player (syncEntities)
    za::Vector<b3ContactData> pushContacts;  // a pushed prop's touching contacts, all of them (limitPushes)
    za::Vector<glm::vec4> palmPatch; // a hand's palm, points on its skin (handFit: a limb taken; in the world, w: -radius)
    za::Vector<glm::vec4> fistPatch; // and its closed hand's spheres (held::fist), the same
    za::Vector<glm::vec3> magVerts;  // a gun's seated magazine's drawn vertices (magazineHull)
    // A prop's contacts, all of them (supportsOf, noteBrace: a drawn fist touches in dozens; its recursion asks after
    // its loop, when the buffer is free again).
    za::Vector<b3ContactData> braceContacts;
    za::Vector<PropHullKey>   propHullsGone; // the prop hulls' keys let go (trimPropHulls)
    za::Vector<b3BodyId>      ropeBodies;    // the bodies near a rope, each once (ropeTouchers)
    za::Vector<int>           ropeNums;      // and their edicts
};
extern mem::Scratch<Box3dScratch> scratch;

// Collision categories: props collide with everything; the rest only with props.
constexpr za::U64 catWorld       = 1;
constexpr za::U64 catMover       = 2;
constexpr za::U64 catActor       = 4;
constexpr za::U64 catPlayer      = 8;
constexpr za::U64 catProp        = 16;
constexpr za::U64 catHeld        = 32;
constexpr za::U64 catFixture     = 64;
constexpr za::U64 catHand        = 128;  // the players' hands (vr_box3d_hand_push): only against solid props
constexpr za::U64 catSolid       = 256;  // a solid prop's (.vr_rigid 2: an explosive box) shapes, as well as catProp
constexpr za::U64 catReachHand   = 512;  // an empty hand's body (vr_box3d_hand_props): the loose props but grenades
constexpr za::U64 catReachWeapon = 1024; // a held weapon's body (vr_box3d_weapon_push): the loose props
constexpr za::U64 catReach       = catReachHand | catReachWeapon;
constexpr za::U64 catCorpse = 2048; // a corpse's body (vr_corpse_collide): what meets it is its own mask's (corpseMask)
constexpr za::U64 propMask  = catWorld | catMover | catActor | catPlayer | catProp | catHeld | catFixture | catCorpse;
// An explosion's chunk (vr_explosiondebris.cpp; isChunk), as well as catProp: it meets the level, doors and lifts,
// monsters, players, props and corpses (its few grams knock them, barely), never the hands or what they hold; a contact
// with one makes no sound, touch or impact (chunkPair).
constexpr za::U64 catChunk  = 4096;
constexpr za::U64 chunkMask = catWorld | catMover | catActor | catPlayer | catProp | catFixture | catCorpse;
// A ragdoll's held weapon (vr_knockdown_gun_collide; vr_box3d_gunbody.cpp: a knocked-down one's, or a dead one's while
// its dead hand holds it): a shape on its hand's part that meets its own body's other parts (gunMeets; catCorpse its
// mask, catGun in its parts') and the level, its doors and lifts (gunLevelMask; corpsegun, his note 2026-12-07: "I
// sometimes see an active ragdoll's gun penetrating the nearby ground/Wall"), never props, other bodies or queries.
// (8192 is vr_box3d_flail.cpp's catFlail.)
constexpr za::U64 catGun       = 16384;
constexpr za::U64 gunLevelMask = catWorld | catMover;
// The hand that holds a jointed cut-off limb (vr_box3d_limb.cpp syncGripHand): that limb's hanging parts only.
constexpr za::U64 catGripHand = 32768;

enum class Kind : za::U8
{
    None,
    Prop,    // a rigid body: dynamic
    Held,    // a prop carried in a hand (or two): kinematic, following it
    Mover,   // a brush entity: kinematic while it moves, static while it rests (follow)
    Actor,   // a monster or another solid box: kinematic
    Player,  // a player's body: a kinematic capsule
    Fixture, // a pickup that is not a rigid body (hanging in the air, on a rack): kinematic, its drawn hull
    Corpse,  // a dead monster lying still (vr_corpse_collide): kinematic (Fixed) or a heavy dynamic body (Pushable)
};
[[nodiscard]] const char* kindName(Kind k);
using geom::store;
using geom::vec;
[[nodiscard]] qmodel_t* modelOf(edict_t* ent);
[[nodiscard]] int       precachedModel(const char* name); // its number in the server's precache (0: not there)
[[nodiscard]] bool      hasFlag(edict_t* ent, int flag);
void                    setFlag(edict_t* ent, int flag, bool on);
[[nodiscard]] float     gravityScaleOf(edict_t* ent);
[[nodiscard]] bool      isSolidProp(edict_t* ent);
void                    localBox(edict_t* ent, qmodel_t* model, glm::vec3& lo, glm::vec3& hi);
[[nodiscard]] float     waterDensity(edict_t* ent);
[[nodiscard]] float     submerged(const glm::vec3& c, float lo, float hi, int* outContents = nullptr);
// (box3dpre) A body's column of water as last worked out (submergedKept): good while the body stays within a unit of
// (x, y) and the floods and the carved world are as they were (World::waterEpoch).
struct WaterColumn
{
    enum class State : za::U8
    {
        None,
        Dry,     // `wetLo` and `wetHi`: the bottom and the middle tested, both dry
        Surface, // wet from `wetLo` up to the surface `wetHi`, dry from it up to `dryHi`
        Full     // wet from `wetLo` up to `wetHi`
    };
    float   x{0.f}, y{0.f};
    float   wetLo{0.f}, wetHi{0.f}, dryHi{0.f};
    int     contents{0}; // the liquid's (CONTENTS_WATER, _SLIME, _LAVA)
    za::U32 epoch{0};
    State   state{State::None};
};
// submerged() for a body that keeps its column: nothing is asked of the world while it stays in it and its bottom, its
// middle and its top stay where the column's water is known. `kept` (optional): whether it was.
[[nodiscard]] float submergedKept(WaterColumn&     k,
                                  const glm::vec3& c,
                                  float            lo,
                                  float            hi,
                                  int*             outContents = nullptr,
                                  bool*            kept        = nullptr);
// Whether the box may hold a liquid: a liquid leaf of the world in it, or a flood's cells near it.
[[nodiscard]] bool boxMayBeWet(const glm::vec3& lo, const glm::vec3& hi);
[[nodiscard]] bool isWeaponLike(edict_t* ent);
[[nodiscard]] bool isGrenade(const qmodel_t* model);

constexpr float smallPropSleepThreshold = 0.15f; // m/s: a prop with its own mass (a small gib) sleeps under it (Box3D's: 0.05)

// A small gib (vr_smallgibs.qc): a prop with its own mass (.vr_prop_mass).
[[nodiscard]] bool isSmallGib(edict_t* ent);
// A weapon or backpack a monster dropped (.vr_monster_drop): s since; -1 for anything else.
[[nodiscard]] float monsterDropAge(edict_t* ent);
// questspikes3: gore or debris (a small gib, Quake's gibs and heads, a cut limb, an explosion's chunk): the Standalone
// preset's cheaper bursts (vr_box3d_gib_bullets, vr_box3d_gib_sleep, vr_box3d_gibs_awake_max).
[[nodiscard]] bool isGibProp(edict_t* ent, const qmodel_t* model);

constexpr float     grenadeRestitution = 0.45f; // (Quake's bounce: 0.5; a steel ball on stone)
[[nodiscard]] float densityOf(edict_t* ent, const qmodel_t* model);
[[nodiscard]] float propMassSetting(const qmodel_t* model);
[[nodiscard]] float weaponMassSetting(edict_t* ent, const qmodel_t* model);
[[nodiscard]] float massSetting(edict_t* ent, const qmodel_t* model);
[[nodiscard]] bool  isSoft(edict_t* ent, const qmodel_t* model);

// ---------------------------------------------------------------------------------------------------------------------
// Box3D's world

struct Slot // what one edict is in the world (by its number)
{
    Kind     kind{Kind::None};
    b3BodyId body{b3_nullBodyId};

    // What the body was made from: made again when it changes.
    const qmodel_t* model{nullptr};
    za::U32 modelRev{0}; // its model's revision (a runtime brush's, made again in place: brushes::revision; else 0)
    int     frame{0};
    za::Array<float, 9> scale{};              // props: model_scale, model_scale_origin, model_offset
    glm::vec3           mins{0.f}, maxs{0.f}; // actors: Quake's box; props: the drawn box
    float               radius{0.f};          // players: the capsule's

    // The entity as last written (props) or seen (the others): QC's changes are the differences.
    glm::vec3 origin{0.f}, angles{0.f}, velocity{0.f}, spin{0.f};
    glm::vec3 arrival{0.f}; // props: the velocity this frame's step began with (0 asleep): what a touch after it sees
    float     gravityScale{1.f};
    float madeAt{-1.f}; // props: the server's time its body was made (an edict freed after it, edict_t::freetime, is
                        // another thing given its number: the body is stale until the next sync remakes it)
    float massSetting{0.f}; // props: the Mass set for its model when it was made (vr_props.inc; 0: none)
    float skewerGen{0.f};   // a thrown blade: its .vr_skewer_gen when it was made (the gibs on it: addSkeweredShapes)
    float massScale{1.f};   // props: its estimate's Mass x when it was made (props::massScale)
    float size{1.f};        // props: its model's Size when it was made (Held Object Offsets: props::drawnSize)
    bool  asleep{false};
    bool untried{false}; // props: made asleep and not awake since: Box3D has not met it with what it rests on (wakeUntried)
    int         lifts{0};   // props: times lifted out of a floor as it came to rest and let fall again (writeProp)
    bool        wet{false}; // in water (its lift and drag: beforeStep)
    bool        sleepless{false}; // Box3D's sleep off: floating (it bobs), or sinking through the water (beforeStep)
    float       lift{0.f};  // N up: its lift in water this frame (beforeStep), given again in each piece of the step
    WaterColumn water{};    // (box3dpre) its column of water kept (submergedKept)
    float       calm{0.f};  // (box3dpre) s it has floated calm far from every player (vr_box3d_float_rest)
    bool    resting{false}; // ... over 3 s: no bob, Box3D's sleep on (beforeStep wakes it: a player near, the water)
    za::U32 restEpoch{0};   // ... the floods then (World::floodEpoch)
    bool    bullet{false};  // fast: continuous collision against other props too
    bool    chunk{false};   // an explosion's chunk (isChunk)
    bool    gib{false};  // props: gore or debris (isGibProp): no bullet, its own sleep and the awake cap (questspikes3)
    bool    soft{false}; // isSoft
    bool    brush{false};    // angles as a brush model's
    bool    doorBody{false}; // props: a door blown off its hinges (geomoddoors::isBody): its Quake box follows its turn
    float   doorDensity{0.f}; // ... the density it was made with (Door Debris Weight moved: made again)
    int     doorLeaf{0};      // ... the door leaf it is of (geomoddoors::leafOf: a break's leaves don't meet at first)
    bool    spins{false}; // a fixture drawn spinning (an EF_ROTATE model: the map's pickups): its shape turns with it
    const qmodel_t* mag{nullptr}; // props: a gun's seated magazine its body was made with (seatedMagazine; nullptr none)
    int   attach{0};              // props: the gun's attachment its body was made with (fittedAttachment; 0 none)
    float open{0.f}; // props, held props: the degrees its parts were posed open in its body (held::propOpen; propguns)
    physsound::Material sound{physsound::Material::None}; // what its knocks and scrapes sound like (vr_physsound.cpp)
    double              born{0.0};  // the server's time its body was made (a prop: thrown, let go of, launched)
    float               still{0.f}; // movers: s since it last moved (follow)
    int pushedStep{-100};           // props: the last step a hand's body pushed it (limitPushes: a hit, then a shove)
    // Props near the hands (noteNearHands, before each step): the normals (into it) of what it rests against that won't
    // give (the level, a door, a prop braced so), for preSolve: a hand's body pressing it the other way doesn't push.
    za::Array<glm::vec3, 4> braces{};
    int                     braceCount{0};
    int                     braceStep{-100}; // the step they are for
    bool  flight{false};  // props: thrown by a hand and not yet touched anything (noteThrows; spinAlign)
    float flightAge{0.f}; // ... seconds of that flight so far (pointAlign)
    float flightOff{0.f}; // ... a pointed blade's angle to its flight as it left the hand (radians; pointAlign's gate)
    float flightTumble{0.f}; // ... and its tumble across the blade then (rad/s)
    float flightRev{0.f};    // ... thrown from the reverse grip: its leniency then (vr_throw_point_rev_*; 0 upright)
    float flightSpeed{0.f}; // ... its speed as it left the hand (m/s; pointAlign: a drop, slower than a throw, no help)
    const b3HullData* hull{nullptr}; // actors: the hull at rest (actorHull), nullptr for Quake's box
    // Corpses (vr_corpse_collide): the setting and the mask (corpseMask) its body was made with, and whether it is
    // dynamic (Pushable) and fitted to its pose (its hulls: corpseHulls) or a box.
    int     corpseMode{0};
    za::U64 corpseMask{0};
    bool    corpseDynamic{false};
    bool    corpseFitted{false};
    float   corpseFriction{0.f};
    int     ragdoll{-1}; // a ragdoll (vr_ragdoll): its parts in World::ragdolls (body: its pelvis); -1 none
    // A pushable corpse's middle after the last step (carryCorpses: through a teleporter; its body made again as its
    // frame changes is the same corpse).
    glm::vec3 lastMid{0.f};
    bool      midKnown{false};
    // Its body asleep away from every gate (syncPortalCopies; portals::nearGate): that body, where it lay and the gates
    // as built then. While all three stay so, no gate can take it: it is not looked at (no box, no gate test) until it
    // wakes or something moves it. A body asleep astride a gate is looked at every step, as an awake one (its copy).
    b3BodyId         restBody{b3_nullBodyId};
    b3WorldTransform restPose{};
    unsigned         restGates{0};

    // Props, held and fixtures: the settings (shapeGeneration) and the entity's box its drawn box and Mass were last
    // found the same at (stale): looked at again only when one of them changes.
    unsigned  checkedGeneration{0};
    glm::vec3 checkedMins{0.f}, checkedMaxs{0.f};
    bool      checkedSolid{false};
};

// A ragdoll's parts (vr_ragdoll; "Ragdolls" below): one body per bone of its rig. num 0: a free entry.
struct RagdollBodies
{
    int                                    num{0};
    const ragdoll::Rig*                    rig{nullptr};
    float                                  scale{1.f};
    int                                    count{0};
    za::Array<b3BodyId, ragdoll::maxBones> body{};
    // Its fastest after a step since vr_ragdoll_speeds last asked (m/s): its middle's (all its parts' momentum over its
    // mass: how it is launched), and any one part's (a limb whipped).
    float     peakMiddle{0.f}, peakPart{0.f};
    glm::quat turn{1.f, 0.f, 0.f, 0.f}; // its entity's yaw when it was made (the frames' bones turned by it)
    double    born{0.0};
    // What its last full publish wrote (writeRagdoll): a ragdoll whose every part sleeps and whose entity and pose are
    // as written is not written again (only its message time moved on: ragdoll::republish).
    struct Written
    {
        bool      valid{false};
        int       count{0};
        bool      held{false};
        za::U32   cut{0};
        float     frame{0.f};
        bool      bleeds{false};
        glm::vec3 origin{0.f}, mins{0.f}, maxs{0.f}, rootPos{0.f};
        glm::quat rootRot{1.f, 0.f, 0.f, 0.f};
    } written;
    // Its head cut off (ragdollCutLimb; archive/ROUND21.md, "Decapitation"): those bones (bits) have no body nor joint
    // now; their entries in `body` name the part they were cut from (the loops over the parts stay valid: those that
    // add up or push per part skip them, partCut). And the head as it was cut (ragdollCut): its middle, turn, launch
    // and spin (world). Limb gore (cutLimb): any limb so; the head* fields are the last piece cut, `lastCut` its joint,
    // `lastCutBones` what it took.
    za::U32                                 cut{0};
    glm::vec3                               headMid{0.f}, headVel{0.f}, headSpin{0.f};
    glm::quat                               headRot{1.f, 0.f, 0.f, 0.f};
    int                                     lastCut{-1};
    za::U32                                 lastCutBones{0};
    za::Array<glm::quat, ragdoll::maxBones> cutRot{}; // ... each cut bone's turn as it was cut (limbPartTurn)
    // Its parts' motion times this at its next step (feedRagdoll, after the frame's knocks): a head pop's body barely
    // moves (ragdollCutLimb's settle, vr_decap_pop_body_speed); 1 none pending. Only the knock is scaled: each part's
    // own motion (metres, radians: the monster's walk and its animation's, or a corpse's as it lay) is kept.
    float                                   settle{1.f};
    za::Array<glm::vec3, ragdoll::maxBones> ownLin{}, ownAng{};
    // A living monster knocked down (vr_knockdown; "Knockdowns" below): its loose pieces (a weapon) welded to the part
    // that held them, until it gets up or dies.
    bool knocked{false};
    // One uninterrupted hold of this living body. Kept across stagger/fall/struggle transitions.
    bool   manhandled{false}; // real limb hold, excluding tugs and tool holds
    double nextPanic{-1.0};
    // Its worn backpack (vr_box3d_wornpack.cpp; QC vr_wornpack.qc): a box shape on its chest part (it weighs, collides
    // and is held with it) until the QC tears it off; its place in that part's body, and its half sizes (units).
    b3ShapeId   pack{b3_nullShapeId};
    int         packPart{-1};
    b3Transform packLocal{};
    glm::vec3   packHalf{0.f};
    // An armed humanoid's held weapons, knocked down or staggering (vr_knockdown_gun_collide; vr_box3d_gunbody.cpp): a
    // box shape each on the hand that holds it (side 0 its main weapon, 1 its left one), its place in that part's body
    // and its half sizes (metres), its density (vr_knockdown_gun_weight: its mass over its box's volume), until it is
    // dropped, taken, or its dead hand lets go of it.
    za::Array<b3ShapeId, 2>   gun{b3_nullShapeId, b3_nullShapeId};
    za::Array<int, 2>         gunPart{-1, -1};
    za::Array<b3Transform, 2> gunLocal{};
    za::Array<glm::vec3, 2>   gunHalf{glm::vec3{0.f}, glm::vec3{0.f}};
    za::Array<float, 2>       gunDensity{0.f, 0.f};
    za::Array<float, 2>       gunGiven{0.f, 0.f};     // (metres its shape is made smaller each way: gunGive)
    za::Array<float, 2>       gunShare{0.f, 0.f};     // (the share of that density it has now: gunbody easeGunMass)
    za::Array<float, 2>       gunUntouched{0.f, 0.f}; // (s since its shape last touched the level)
    // (corpsegun6: whether it meets the level (gunLevelMask) with its mass, wrist weld and the hand's safety factor:
    // a corpse's, and a living ragdoll's with vr_knockdown_gun_level 2; else next's weightless shape on its own body)
    za::Array<bool, 2> gunLevel{false, false};
    // ... and its hand welded (its wrist) while it carries it (corpsegun: the hand as drawn, its skin over the hand and
    // the forearm, then moves with the gun's part: the gun shape on it stays in the drawn hand): each weld, the bone
    // whose own joint it holds (-1 none) and which of that joint's limits were on (gunbody ownLimits' bits)
    static constexpr int                                gunWeldsPerHand = 2;
    za::Array<za::Array<b3JointId, gunWeldsPerHand>, 2> gunWeld{
        {{b3_nullJointId, b3_nullJointId}, {b3_nullJointId, b3_nullJointId}}};
    za::Array<za::Array<int, gunWeldsPerHand>, 2>    gunWeldBone{{{-1, -1}, {-1, -1}}};
    za::Array<za::Array<za::U8, gunWeldsPerHand>, 2> gunLimitsWas{};
    za::Array<int, 2>                                gunProp{0, 0}; // (the weapon's edict)
    // Blades stuck in it (vr_embed_blade_collide; vr_box3d_bladebody.cpp): a capsule each on the part it is in, from
    // where it went in to its hilt (metres, in that part's body), meeting the level only, until it comes out.
    static constexpr int                    maxBlades = 4;
    za::Array<b3ShapeId, maxBlades>         blade{};
    za::Array<int, maxBlades>               bladeEnt{};  // (the blade's edict; 0: a free slot)
    za::Array<int, maxBlades>               bladePart{}; // (-1: none)
    za::Array<glm::vec3, maxBlades>         bladeA{}, bladeB{};
    za::Array<glm::quat, ragdoll::maxBones> struggleRest{};
    bool                                    struggleReady{false};
    // Concussed stirring (vr_knockdown_stir; vr_box3d_ragdoll.cpp stirFrame): lying down alive, from as it lands, slow
    // moves (a head turn, a hand's twitch, an arm or a leg drawn in) on a few joints at once
    // (vr_knockdown_stir_joints), each a turn of one joint from where it lay and back, then a pause.
    struct StirMove
    {
        int       bone{-1};                 // the bone moving (-1: none, a pause)
        int       kind{0};                  // 0 a head turn, 1 a hand's twitch, 2 an arm, 3 a leg
        double    from{0.0}, next{-1.0};    // its start; the next one's (-1: not set yet)
        float     length{1.f};              // s
        float     angle{0.f};               // rad at its most
        glm::vec3 axis{0.f, 1.f, 0.f};      // its bone's own space
        glm::quat rest{1.f, 0.f, 0.f, 0.f}; // its joint's turn (in its parent) as the move began
        float     reached{0.f};             // this move's turn achieved along the asked one at most, deg
    };
    static constexpr int stirMoves = 4;
    struct Stir
    {
        za::Array<StirMove, stirMoves> move{};
        za::U32                        seed{0};
        int                            count{0};  // moves so far (vr_knockdown_test 9)
        int                            done{0};   // moves finished (not cut short by its get-up)
        float                          most{0.f}; // the turn asked so far, deg (vr_knockdown_test 9)
        float reachedSum{0.f}; // the finished moves' turns achieved over their asked ones (vr_knockdown_test 9: the mean)
        float  reachedMost{0.f}; // the most achieved, deg
        double first{-1.0};      // the first move's start, s after it began to lie (vr_knockdown_test 9)
        double lying{-1.0};      // when it began to lie (stirring allowed), s after birth
    };
    Stir stir;
    int  shockJerk{-1}; // shocked (shockRagdoll): the jerk it last bucked or not at
    // Its pelvis after the last step (carryRagdolls: the step it goes in through a teleporter carries it whole).
    glm::vec3 lastPelvis{0.f};
    bool      pelvisKnown{false};
    // The two-hand throw's topple (ragdollTopple): these parts (bits, its feet) kept at pinVel (level, m/s: swept back
    // against the throw, or still) until pinUntil.
    za::U32   pinned{0}, feet{0}; // (feet: the parts it toppled over, for the tests' ragdollStance)
    double    pinUntil{0.0};
    glm::vec2 pinVel{0.f};
    // Its middle's speed down (m/s, its parts' by their mass, a loose weapon not counted) before the step's piece
    // (noteFallSpeeds): a landing is no harder than its whole body comes down (touches: a fall's damage).
    float fallDown{0.f};
    // Its middle's speed (m/s, any way) and its mass (kg) then, the same parts': an impact's measure (touches, Impacts).
    float bodySpeed{0.f}, bodyMass{0.f};
    bool  warnedUnstable{false}; // a part of it went faster than unstableSpeed (noteFallSpeeds said so)
    // When it was last thrown (a hand let go of it, a two-hand throw, ragdollfling; -1 never): the ragdoll triggers'
    // Thrown Body watches it strike living monsters for vr_kdtrig_thrown_window s after (callBodyHits).
    double thrownAt{-1.0};
    // When a hand's hold last slipped off it (syncRagdollGrabs, a hold that `slips`; -1 never): a limb grab's release
    // within slipRecent of it is a slip's (ragdollLimbRelease).
    double slipAt{-1.0};
    // Its middle's fastest (units/s) since then: a strike counts at thrownKeep of it at least (callBodyHits; the floor
    // or a limb catching on the way slows it before it meets the monster).
    float thrownPeak{0.f};
    // The living monsters its parts meet now (vr_ragknock; callBodyHits): each one's edict and the speed it closed on
    // it at as they met (units/s), its strike's speed at most while they stay met (ragdolls pass through living
    // monsters: falling or swinging on through one gains it nothing); when they met, the meeting's hardest strike so
    // far and whether it was struck (once a meeting).
    struct Meet
    {
        int       mon{0};
        float     speed{0.f};
        bool      seen{false};
        double    since{0.0}; // QC time
        glm::vec3 best{0.f};
        bool      fired{false};
    };
    za::Array<Meet, 4> meets{};
    int                meetCount{0};
    // Each part's lift in a liquid this frame (N, up; ragdollsInLiquids), given again for the step's later pieces.
    za::Array<float, ragdoll::maxBones>       lift{};
    za::Array<WaterColumn, ragdoll::maxBones> water{}; // (box3dpre) each part's column of water kept (submergedKept)
    // Its active drive's forces this frame (N, world; ragactive::Parts::force), given again for the step's later pieces
    // (liftAgain), only in the frame they were set (`driveForceAt`, the server's time).
    za::Array<glm::vec3, ragdoll::maxBones> driveForce{};
    za::Array<glm::vec3, ragdoll::maxBones> driveTorque{}; // (... and torques: N m, world; ragactive::Parts::torque)
    double                                  driveForceAt{-1.0};
    // A shove's knockdown (ragdollShove; archive/ROUND21.md, "A shove's knockdown: travel and a quarter turn"): driven
    // each frame (driveShove) while `on`, its travel apart from its turn.
    struct ShoveDrive
    {
        bool   on{false};
        bool   ledge{false};     // over a ledge: only kept going at `speed` until it has gone `reach` (past the edge)
        bool   carryOnly{false}; // ... and no turn: a backpedal gone over the lip (ragdollStaggered), its fall its own
        double start{0.0};
        glm::vec3 dir{0.f};      // level, along the shove
        float     speed{0.f};    // m/s: its travel's speed at the start, slowing evenly (decel) to none
        float     decel{0.f};    // m/s/s
        float     duration{0.f}; // s it travels
        glm::vec3 pelvis0{0.f};  // its pelvis at the start, and how high above its feet's floor (metres)
        float     pelvisUp{0.f};
        float     reach{0.f}; // metres (over a ledge)
        float over{1.f}; // over a ledge, past `reach`: its speed along the shove at most this times `speed` (1: free)
        glm::vec3 from{0.f};  // its middle (centre of mass) at the start, metres
        float     angle{0.f}; // rad: the turn about its feet, reached at `time` s
        float     time{0.f};
        float     lag{0.f}; // share of the travel its feet lack as it turns (its top as much ahead), its middle none
        float     maxSpin{0.f};    // rad/s: its turn never faster
        float     rate{0.f};       // rad/s: over a ledge, its turn's (until it has turned `angle`)
        bool      freed{false};    // over a ledge, leaning `angle`: its turn its own from then (ragflail)
        float     floor{0.f};      // over a ledge: the floor it stood on (metres up): its middle below it, it went over
        float     meanShare{0.5f}; // its parts' mean height share (mass-weighted)
        za::Array<float, ragdoll::maxBones> share{}; // each part's height share at the start (its feet 0, its top 1)
    } shove;
    // Active (vr_ragdoll_active; vr_ragactive.hpp): its joints driven towards a pose (a death: his death animation; a
    // living one's stagger, fall or get-up), the strengths fading; off: limp. Its joints (each part's to its parent,
    // null none) and their limp friction and stiffness, kept for a drive begun later (a knockdown's get-up).
    ragactive::State                        active;
    za::Array<b3JointId, ragdoll::maxBones> joints{};
    float                                   jointFriction{0.f}, jointStiffness{0.f};
    double staggerStuck{-1.0}; // a recovered stagger with no room to stand since (it falls after a while)
    bool   limbAlive{false};   // a grab-only kind's (ActiveClass::grabOnly), its limb grab's stagger begun on it
    bool   hovering{false};    // a live flyer taken in flight, until pulled down
    float  hoverZ{};           // model origin at the grab, metres
    float  staggerPace{1.f};   // an elite's (QC ragdollpace): its staggers this much quicker (StaggerInfo::pace)
    float  risePace{1.f};      // ... and its get-up's rise
    // Its get-up as its body rises (ragdollGetUp): the frame the QC chose (1, 2), where it will stand, its yaw (rad).
    int         riseWhich{0};
    glm::vec3   riseSpot{0.f};
    qvr::EntRef riseFloor;
    glm::vec3   riseFloorOrigin{0.f};
    float       riseYaw{0.f};
    // A rise begun and still asked for (ragdollGetUp): if it lapses (lost its pose, or no room left at its spot), the
    // next ask waits vr_knockdown_retry (returns 0) before trying again; after riseLapsesMost the old blended get-up.
    bool      riseAsked{false};
    int       riseLapses{0};
    double    riseStuck{-1.0}; // risen, its spot taken since (it slumps after a while)
    glm::vec3 standMin{0.f}, standMax{0.f};
    int       shoreCursor{0};
    double swimGoalAt{-1.0}; // a living knockdown swimming (livingSwim): when its goal (where it can stand) was looked for
    bool drowning{false};    // knocked down drowning (ragdollDrowning): its living swim begins frantic
    bool heldWet{false}; // its get-up asked while a hand holds it in a liquid (ragdollGetUp: it stays down; printed once)
    bool neckSnapped{false}; // its neck snapped (ragdollNeckSnapped): its head's joint loose, never driven
    // Each part's squeeze between a brush entity and the level (vr_box3d_crush.cpp): s it has held so far; negative,
    // its crush handed to the QC, s left before it counts again.
    za::Array<float, ragdoll::maxBones> crushFor{};
    za::U32 brushTouched{0}; // its parts (bits) a brush of World::brushesMoved touches (noteCrushes: this tick's)
    // Its body in a player's way (vr_box3d_ragbody.cpp): fitted to its rig once, placed as of World::steps `bodyStep`.
    qvr::ragbody::Fit   bodyFit{};
    qvr::ragbody::Shape bodyShape{};
    int                 bodyStep{-1};
    za::U32             bodyLets{0}; // the players (a bit a client) it lets through until they are out of it (letOut)
    float               bodyPressed{0.f}; // s a player has been stopped by it as it falls
    bool                bodyDown{false};  // gone over and mostly down: no player is stopped by it until it is up again
};

// A knocked-down monster getting up ("Knockdowns"): its ragdoll's last pose blended into its animation as it plays.
struct Recovery
{
    int                                     num{0};
    const ragdoll::Rig*                     rig{nullptr};
    float                                   scale{1.f};
    int                                     count{0};
    za::Array<glm::quat, ragdoll::maxBones> rot{};
    za::Array<glm::vec3, ragdoll::maxBones> pos{};
    double                                  start{0.0};
    double                                  since{0.0}; // its ragdoll's making (RagdollBodies::born): limbsBleed's
    float                                   duration{0.35f};
    float                                   blended{0.f};
    int                                     frame{-1}, prevFrame{-1};
    double changed{0.0}; // the server time its frame changed (the think that changed it: due then)
    double due{0.0};     // its next think, as of the last step
};
[[nodiscard]] bool partCut(const RagdollBodies& r, int b);
[[nodiscard]] int  stepPieces(float dt);
void               repeatRagdollForces(const RagdollBodies& r, double now);
[[nodiscard]] int  partsLeft(const RagdollBodies& r);

// The most shapes a body has: a gun's convex pieces (vr_box3d_gun_pieces, at most maxGunPieces) and its seated
// magazine's hull; a thrown blade's pieces and the skewered gibs' spheres on it (addSkeweredShapes: none past this).
constexpr int maxBodyShapes = 32;
constexpr int maxGunPieces  = maxBodyShapes - 1; // (the magazine's one more)

// The guns' convex pieces (gunPieces) as made, in model units, kept from map to map (made again only when the models'
// slots or the VR models change: their pointers are the keys): a gun first picked up on a map took 35 to 60 ms to cut
// (vr_convex.cpp). A gun as a hand holds it (inHandFrame) has one entry, whatever box it is asked for in: its key's box
// is the one it was cut at. The main thread's.
struct GunShapeCache
{
    struct Entry
    {
        PropHullKey    key;
        int            most{0};       // vr_box3d_gun_pieces as made
        int            firstPiece{0}; // in pieceEnds
        int            pieces{0};     // 0: none made (one hull)
        convex::Report report;
    };
    za::Vector<Entry>     entries;
    za::Vector<int>       pieceEnds; // each piece's end in points
    za::Vector<glm::vec3> points;    // the pieces' hulls' points, model units
};
extern mem::Cache<GunShapeCache> gunShapes;

// A prop's hardest hit in a frame, for its .vr_impact (an explosive box dropped or thrown).
struct Shock
{
    int   num{0};
    int   other{0};   // what it hit (0: the level)
    float speed{0.f}; // m/s, the contact points' approach
};

// A ragdoll's part striking the level hard, the part's hardest in a frame (touches; Impacts: QC VR_RagImpact_Hit).
struct Impact
{
    int       num{0};
    glm::vec3 at{0.f};    // the contact point (units)
    float     speed{0.f}; // m/s: the part's approach, no faster than vr_ragimpact_whip times its whole body's speed
    float     raw{0.f};   // m/s: the part's approach
    float     mass{0.f};  // kg behind it: the part's, vr_ragimpact_body of the rest of the body (and a hand's, held)
    float     partMass{0.f};
    float     bodyMass{0.f};
    bool      held{false};          // a hand holds the part (it drives it)
    int       part{-1};             // which part (its ragdoll's body): each part's hardest strike kept
    glm::vec3 into{0.f, 0.f, -1.f}; // the blow's way into the part (unit: from the level it struck into the body)
    int       swinger{0};
};

// A prop near a hand's body before a step, and its motion then (noteNearHands, limitPushes).
struct Pushed
{
    int       num{0};
    glm::vec3 velocity{0.f}, spin{0.f}; // m/s, rad/s
    int parts{-1}; // a ragdoll's: its parts' motion from here in World::pushedParts (velocity, spin: two a part); -1 none
};

// Box3D on the pool (vr_box3d_threads; archive/ROUND21.md, "Box3D on the pool"): a task of Box3D's step
// (b3EnqueueTaskCallback) as a jobs::Task, run by a worker of the game's pool or by the stepping thread as it waits for
// it (finishStepTask). The worker borrows the stepping thread's QuakeC VM (qcvm and pr_global_struct are thread-local):
// the callbacks it may call (shouldCollide, preSolve) read the entities.
struct StepTask
{
    jobs::Task      task;
    b3TaskCallback* fn{nullptr};
    void*           context{nullptr};
    qcvm_t*         vm{nullptr};
    globalvars_t*   globals{nullptr};
};

// A world's (its b3WorldDef's userTaskContext): its workers and the tasks of the step under way.
struct StepTasks
{
    int                                   workers{1}; // Box3D's (stepWorkers; 1: the step on the stepping thread alone)
    za::Array<StepTask, B3_MAX_TASKS + 8> tasks;      // a step's (Box3D enqueues at most B3_MAX_TASKS)
    za::Atomic<int>                       next{0};    // the step's next in `tasks` (0 before each step)
};

// vr_physics_frametime's phases of a server frame's physics (VR_PhysicsFrameEnd's, and SV_Physics's round them).
enum FramePhase
{
    PhaseServerPhysics, // SV_Physics from the world's turn to the end of Box3D's frame: the entities' thinks and moves too
    PhaseBox3D,         // VR_PhysicsFrameEnd, all of it
    PhaseSync,          // the entities into their bodies (syncEntities, hands, reach)
    PhaseBefore,        // the water and the hit boxes before the step (beforeStep, standing, shoves)
    PhaseStep,          // the step's pieces with their touches (noteNearHands .. traceGibContacts)
    PhaseSolver,        // b3World_Step alone
    PhaseWrite,         // the bodies into their entities (writeProp, writeRagdoll, writeCorpse)
    PhaseAfter,         // the touches' QC (SV_Impact), the shocks, watchInside, the sounds
    framePhases
};
constexpr const char* framePhaseNames[framePhases] =
    {"server physics", "box3d", "sync", "before", "step", "solver", "write", "after"};
// The awake ragdolls' parts' contacts by what the other shape is (ragdollContactSplit; vr_physics_frametime's split
// line, ragperf2 in archive/ROUND25.md): each kind touching (even index) or only near (odd: the fattened bounds
// overlap, the narrow phase runs on it, the solver doesn't see it).
enum ContactSplit : int
{
    SplitSelfJoined, // two of one ragdoll's parts with a joint between them (collideConnected: the upper arm and chest)
    SplitSelfApart = 2,  // two of one ragdoll's parts without
    SplitRagdolls  = 4,  // two ragdolls' parts (vr_ragdoll_collide_each)
    SplitWorld     = 6,  // the world's and movers' brushes
    SplitHands     = 8,  // the hands' and held weapons' bodies
    SplitOther     = 10, // props, held things, corpses' single bodies
    contactSplits  = 12
};
constexpr const char* contactSplitNames[contactSplits / 2] = {"self joined", "self apart", "ragdolls", "world", "hands", "other"};

// A cut-off limb jointed as its ragdoll was (vr_box3d_limb.cpp): the parts hung from its prop's own body, the root.
struct LimbPose
{
    glm::quat rot{1.f, 0.f, 0.f, 0.f};
    glm::vec3 pos{0.f}; // units
};
inline constexpr int maxLimbParts = ragdoll::maxBones;
enum class LimbDamp : za::U8 // how its parts are damped (dampLimb)
{
    Unset,
    Free,
    Calm,
    Hanging
};

// Even a stiff piece with no bodies to wake must publish both interpolation
// samples after a local edit. Grip queries need the new serial immediately.
struct LimbUpdates
{
    za::U32 serial{0};
    int     still{0};

    constexpr void edited()
    {
        ++serial;
        still = 0;
    }

    constexpr bool publish(bool awake)
    {
        if (!awake && still >= 2)
            return false;
        still = awake ? 0 : still + 1;
        ++serial;
        return true;
    }
};

struct Limb
{
    int                                num{0}; // its entity
    const ragdoll::Rig*                rig{nullptr};
    int                                root{0}; // the part that is the entity (its .frame)
    float                              scale{1.f};
    float                              born{0.f};
    za::U64                            order{0}; // (the oldest go stiff first: vr_limbs_jointed_max)
    LimbUpdates                        updates;
    bool                               made{false}, loose{false}, asleep{false};
    LimbDamp                           damp{LimbDamp::Unset};
    bool                               stiff{false}; // over the cap: one body with every part's hull, bent as it was
    float                              gravity{-1.f};
    za::Array<LimbPose, maxLimbParts>  local{}; // each part in the root's space
    za::Array<float, maxLimbParts>     share{}; // ... its share of the piece's mass (its hull's of their volume)
    za::Array<b3BodyId, maxLimbParts>  body{};  // (none at the root: the entity's own, `base`)
    za::Array<b3JointId, maxLimbParts> joint{}; // each part's with its parent
    b3BodyId base{b3_nullBodyId}, anchor{b3_nullBodyId}; // the root's body now; a kinematic one while the entity has none
    // The second hand's hold of a part (limbPull): which, where on it, the hand's place, when last told, its body.
    int       pullPart{-1};
    glm::vec3 pullAt{0.f}, pullTo{0.f};
    double    pulledAt{-1.0};
    b3BodyId  pull{b3_nullBodyId}, pulled{b3_nullBodyId};
    // The holding hand's body, in the way of what hangs (syncGripHand): whose it was made of, and which part was the root.
    b3BodyId fist{b3_nullBodyId};
    int      fistOf{-1}, fistRoot{-1};
    // Where the root was in the hand holding it (carryParts).
    bool      inHand{false};
    glm::vec3 handPos{0.f};
    glm::quat handRot{1.f, 0.f, 0.f, 0.f};
};

struct World
{
    b3WorldId           id{};
    za::Vector<Limb>    limbs; // the jointed cut-off limbs
    za::U64             limbsMade{0};
    bool                limbsScanned{false};
    double              limbsNow{0.0}; // the server's time at the last syncLimbs
    qvr::ViewModelEntry magazines[sizeof(qvr::magMounts) / sizeof(qvr::MagMount)]{};
    StepTasks           tasks;
    // vr_physics_steptime: the steps' time since it last printed.
    double  stepTime{0.0}, stepTimeMax{0.0}; // s, a frame's
    int     stepFrames{0};
    za::U64 stepAwake{0}; // the awake bodies, summed over the frames
    // vr_physics_steptime: each frame's step since it last printed (its median, 95th percentile; by awake bodies).
    struct StepSample
    {
        float ms{0.f};
        int   awake{0}; // the awake bodies as the step began (what stepWorkers saw)
    };
    za::Vector<StepSample> stepSamples;
    b3Profile              stepProfile{}; // Box3D's own (ms), summed over the steps (vr_physics_steptime bins)
    // vr_physics_frametime: each server frame's physics by phase (ms; framePhaseNames) since it last printed.
    struct FrameSample
    {
        float ms[framePhases]{};
        int   awake{0}; // the awake bodies after the step
        // Deterministic counts (a frame's work, whatever the machine's load): Box3D's contacts the step touched (its
        // collide pass: the touching ones and the awake sets' others), its islands, and the hands' and held weapons'
        // reach bodies' touching contacts with the bodies they press (ragperf, archive/ROUND25.md).
        int contacts{0}, islands{0}, reachTouches{0};
        int split[contactSplits]{}; // (ragdollContactSplit)
    };
    za::Vector<FrameSample> frameSamples;
    const qmodel_t*         map{nullptr};
    int                     generation{-1};
    float                   m2u{1.f};     // units a metre
    float                   gravity{0.f}; // sv_gravity at the last update
    float                   friction{-1.f}, restitution{-1.f};
    b3MeshData*             mesh{nullptr}; // (meshCache's)
    // geomodbox3d: the level's shapes, all on one static body (userOf(0)): its mesh in chunks (levelChunks, the
    // chunks' size vr_box3d_level_chunk; 0: one part, the whole mesh). Each part's shape is its chunk's mesh, or that
    // less the carved boxes meeting it (`carved`, vr_box3d_carve.cpp), or none (all of its triangles carved away).
    struct LevelPart
    {
        b3ShapeId              shape{b3_nullShapeId};
        const b3MeshData*      base{nullptr};    // (meshCache's)
        b3MeshData*            carved{nullptr};  // (this world's)
        glm::dvec3             lo{0.0}, hi{0.0}; // its triangles' bounds, context too (units)
        za::Vector<glm::dvec3> boxes;            // the carved boxes it was made less (lo, hi pairs in units)
    };
    b3BodyId              levelBody{b3_nullBodyId};
    za::Vector<LevelPart> level;
    float                 levelCell{0.f}; // the chunks' size it was made with (units; 0: whole)
    // geomodphys: the parts the carved world's boxes changed, made again on the pool (each its mesh less the boxes
    // meeting it; null with boxes: nothing left), the boxes' version they were made for (geomod::version).
    struct Remake
    {
        za::SizeT              part{0};
        za::Vector<glm::dvec3> boxes;
        b3MeshData*            mesh{nullptr};
        double                 ms{0.0}; // its making's time on the pool
    };
    // craterfloor: the carved boxes' own sides (vr_box3d_carve.cpp sidesOf), a mesh a box, in the boxes' order: the
    // world beyond a side is solid, but the level's mesh has no face there (a solid's inside), and where the carve took
    // the pieces up to the side (a loose one fell, a thin one went) a prop left the world. Its corners, three a
    // triangle: the same again: the shape kept.
    struct BoxSides
    {
        b3ShapeId          shape{b3_nullShapeId};
        b3MeshData*        mesh{nullptr};
        glm::dvec3         lo{0.0}, hi{0.0};
        za::Vector<b3Vec3> corners;
    };
    za::Vector<BoxSides> sides;
    struct Carving // the carve job's: the parts and the boxes' sides made again (each by its box's number)
    {
        za::Vector<Remake>                        parts;
        za::Vector<za::Pair<za::SizeT, BoxSides>> sides;
        bool                                      again{false}; // a box gone or another in its place: all of them
    };
    bool                  carveFirst{true}; // this world's first carveFrame is still to come
    unsigned              carveVersion{0};
    jobs::Future<Carving> carveJob;
    unsigned              carveJobVersion{0};
    int                   carveFrames{0};  // the frames the job has run
    int                   carveRemade{0};  // the parts the last take made again (geomodbox3d's test)
    double                carveStart{0.0}; // when the job was started (Sys_DoubleTime: the swap's latency)
    b3BodyId anchor{b3_nullBodyId}; // a static body without shapes at the origin: body A of the motion lock joints
    za::Vector<za::Pair<int, int>> impacts; // the step's touches (kept: no allocation a frame)
    // The props touching a brush entity whose body changed type this frame (prop, mover): Box3D makes their contacts
    // again, which is no new touch (touches).
    za::Vector<za::Pair<int, int>> stillTouching;
    // The brush entities whose bodies may have a speed in this frame's step (by edict; syncEntities): every other one's
    // is still, so no squeeze begins on it (noteCrushes).
    za::Vector<int>    brushesMoved;
    za::Vector<Shock>  shocks; // props with a .vr_impact hitting something this frame (the hardest hit each)
    za::Vector<Shock>  falls;  // knocked-down monsters' ragdolls hitting the level this frame (the hardest, vertically)
    za::Vector<Impact> ragImpacts; // ragdolls' parts striking the level this frame (the hardest each: callRagImpacts)
    za::Vector<Pushed> pushed;     // the props near the hands' bodies before this step (kept: no allocation a frame)
    za::Vector<glm::vec3> pushedParts; // the ragdolls' among them: each part's velocity and spin (Pushed::parts)
    struct PortalCopy
    {
        b3BodyId  original{b3_nullBodyId}, copy{b3_nullBodyId};
        glm::mat3 turn{1.f};
        glm::vec3 shift{0.f}, velocity{0.f}, spin{0.f};
        glm::vec4 here{0.f}, there{0.f};
        bool      dynamic{false};
    };
    za::Vector<PortalCopy> portalCopies;
    za::Vector<Slot>       slots; // by edict number
    // The slots with a body, a bit each by edict number (64 to an entry): all of them, and those of the kinds the
    // frame's slot loops look for (nextActiveSlot). Kept as Slot::kind is: set as one is given a body, cleared as it
    // loses it (markSlotKind).
    struct SlotBits
    {
        za::U64 all{0}, prop{0}, held{0}, corpse{0};
    };
    za::Vector<SlotBits> slotsActive;
    // The players' hands (by client, [0] off, [1] main): kinematic spheres at their fists that push solid props; and
    // their reach bodies (syncReach): the empty hand's, or the held weapon's.
    struct ReachKey
    {
        enum What : za::U8
        {
            None,
            Open,    // an open hand: its box (the palm, the fingers)
            Fist,    // a fist (the grip held)
            Weapon,  // the held weapon's drawn hull (view::drawnWeapon)
            Capsule, // a held weapon not drawn here (another player's): the hand to its muzzle
        };
        What            what{None};
        const qmodel_t* model{nullptr};
        bool            mirrored{false};
        unsigned        generation{0};
        float           scale{0.f};
        glm::vec3       muzzle{0.f};  // (Capsule) in the hand's frame
        const qmodel_t* mag{nullptr}; // (Weapon) its seated magazine, solid with it (view::DrawnWeapon::mag)
        bool            operator==(const ReachKey&) const = default;
    };
    // The players' tracked legs (by client; the left thigh, shin and foot, then the right's): vr_box3d_legs.cpp.
    struct LegBody
    {
        b3BodyId                              body{b3_nullBodyId};
        b3ShapeId                             shape{b3_nullShapeId};
        float                                 length{1.f}; // what its hull was made of (VrLegs)
        za::Array<glm::vec3, VrLegs::corners> corner{};
        za::Vector<int> ignore;     // what it passes through until clear of it (inside it as it was made)
        int             contact{0}; // what it touched last (the recorder's events)
    };
    za::Vector<za::Array<LegBody, 2 * VrLegs::parts>> legs;
    za::Vector<int>                                   legsInside; // (syncLeg's: no allocation a frame)
    struct HandBody
    {
        b3BodyId        body{b3_nullBodyId};
        bool            armed{false};
        glm::vec3       at{0.f};
        b3BodyId        reach{b3_nullBodyId};
        ReachKey        key{};
        za::Vector<int> ignore;  // props the reach body passes through until clear of them (inside it as it was made)
        int             held{0}; // the prop the hand carried last frame (0: none)
        float weaponMass{0.f};   // the held weapon's own mass (kg: Weapon Weights' Mass; 0: none, or not a weapon)
        za::Vector<glm::vec4> fist; // the push body's spheres (the drawn fist, in the hand's frame; empty: the one sphere)
        za::Vector<b3Vec3> outline; // a weapon in convex pieces: their hull's points (its frame, m: sweepReach's sweep)
        // Pressing on props (vr_box3d_press_back): units the hand's bodies (the fist, the reach body, what it carries)
        // are held back from the tracked hand, out of a prop they would push into what holds it (the floor, a wall).
        glm::vec3 press{0.f};
        bool pressFull{false}; // held back vr_box3d_press_max: its bodies push no braced prop whichever way they meet it
    };
    za::Vector<za::Array<HandBody, 2>> hands;
    // Pressing on props (notePress): the hands' bodies' contacts with braced props in the step, found by preSolve on
    // Box3D's workers (no push there: the hand is held back instead).
    struct PressHit
    {
        int       client{0};
        int       hand{0};
        int       prop{0};
        glm::vec3 n{0.f};   // from the hand's body to the prop
        float     sep{0.f}; // m, at the step's start
        b3BodyId  body{b3_nullBodyId};
    };
    za::Array<PressHit, 128> pressHits;
    za::Atomic<int>          pressHitCount{0};
    za::Vector<glm::vec3>    walkOrigins; // physical walking also nudges nonblocking corpses
    // Throws (vr_box3d_throw_grace, noteThrows): what was thrown passes through its thrower's hands' bodies a moment.
    struct Grace
    {
        int       num{0};         // the thing thrown
        int       player{0};      // its thrower (client)
        double    born{0.0};      // its body's (Slot::born): the same body still
        double    until{0.0};     // the server's time it meets the hands again
        bool      skips{true};    // false: only watched (vr_debug_box3d with the grace off: its numbers, for comparing)
        bool      ragdoll{false}; // a ragdoll's (ragdollGrace: a judo throw's enemy): `born` its RagdollBodies'
        glm::vec3 velocity{0.f};  // m/s, rad/s: as it left the hand
        glm::vec3 spin{0.f};
        // The hands' contacts it passed through (steps): counted by preSolve, on Box3D's workers (relaxed; copied with
        // the grace).
        struct Count
        {
            za::Atomic<int> n{0};
            Count() = default;
            Count(const Count& o) noexcept : n{o.n.loadRelaxed()}
            {
            }
            Count& operator=(const Count& o) noexcept
            {
                n.storeRelaxed(o.n.loadRelaxed());
                return *this;
            }
        } skipped;
    };
    za::Vector<Grace> graces;
    za::Vector<int>   made;       // the props whose bodies were made this frame (createBody): what may have been thrown
    za::Vector<int>   madeAsleep; // the props made asleep, not yet looked at (wakeUnsupported)
    // The things lying about held to a weapon lying about by a rope (syncPropRopes): the fuelled guns' tanks (QC
    // vr_ad_enemyguns.qc "Fuel tanks"), the flails' heads (QC vr_ad_melee.qc "The flail lying about"): found again each
    // frame from their .vr_fuellink, the joint made again whenever either body is. `tank` the loose end (the tank, the
    // head), `gun` the weapon.
    enum class RopeKind : int
    {
        Tank,
        Flail,
    };
    struct FuelRope
    {
        RopeKind  kind{RopeKind::Tank};
        int       tank{0}, gun{0};
        b3BodyId  tankBody{b3_nullBodyId}, gunBody{b3_nullBodyId};
        b3JointId id{b3_nullJointId};
        float     length{0.f}; // metres: the rope's most
        glm::vec3 gunEnd{0.f},
            tankEnd{0.f}; // units, in each body's frame: where the rope holds it (a flail's: the handle's tip, the head's ring)
        int seen{0}; // the frame (serverFrames) it was last found
    };
    za::Vector<FuelRope> fuelRopes;
    int                  fuelFrame{0};
    // Small gibs and monster drops whose bodies were made inside a monster's or a player's (noteBornInside): they pass
    // through it until clear of it (shouldCollide), as a hand's reach body passes through what was inside it
    // (HandBody::ignore).
    struct Inside
    {
        int    prop{0};   // the small gib or drop
        int    other{0};  // the monster or player
        double born{0.0}; // the small gib's body's (Slot::born): the same body still
    };
    za::Vector<Inside> inside;
    // The players standing on solid props (by client; vr_box3d_player_stand, "Standing on props" below).
    struct Stand
    {
        int       ground{0}; // the prop stood on at the frame's end (0: none): this frame's, then the last's
        glm::vec3 feet{0.f}; // the point stood on (units): under the player's origin, at its feet, in the prop's box
        b3Vec3    local{};   // that point in the prop's body before this frame's step
        float     top{0.f};  // the top of the prop's Quake box then (units): what his box stands on
        // A jump's push on the prop jumped from, spread over jumpPushTime (a force, not a blow: see beforeStanding).
        int    pushed{0};      // the prop (0: none)
        b3Vec3 pushLocal{};    // where, in its body
        float  pushForce{0.f}; // N, down
        float  pushLeft{0.f};  // s
    };
    za::Vector<Stand> stands;
    // The climbing hands' pulls on light props this frame (climbPull; vr_climb.cpp, "Holds on props"): a force through
    // each piece of the step (pressStanding's), then forgotten.
    struct ClimbPull
    {
        int      num{0};
        b3BodyId body{b3_nullBodyId};
        b3Vec3   local{}; // where, in its body
        b3Vec3   force{}; // N (Box3D's: its gravity's)
    };
    za::Vector<ClimbPull> climbPulls;
    // A player's move blocked by a solid prop's side this frame (VR_PlayerBumps): he shoves it (shoveBumped).
    struct Bump
    {
        int       player{0};
        int       num{0};
        glm::vec3 dir{0.f};     // horizontal, into the prop
        float     speed{0.f};   // units/s, his speed into it
        bool      slide{false}; // his flat-screen slide met it: pushed on (dir: his slide's way turned off to its side,
                                // speed: his level speed; shoveBumped, vr_flat_slide_prop_push)
    };
    za::Vector<Bump> bumps;
    // A player's walk held up by props that give way (noteHeldUp: a broken door's solid pieces), by his number: how
    // long so far, where and when he was last looked at, when he last met one, and until when his body passes them
    // (VR_DragPasses). Times are the server's.
    struct HeldUp
    {
        float     held{0.f};
        double    passUntil{0.0};
        double    seen{0.0}, bumpedAt{-1.0};
        glm::vec3 at{0.f};
        bool      bumped{false};
        float     window{0.f}; // how long he has been at them, since he was at `from` (his progress over it)
        glm::vec3 from{0.f};
        bool      walks{false};  // his stick or keys move him
        bool      heldIn{false}; // a move of his that starts in one was stopped (VR_PropLetsOut): no bump tells of it
    };
    za::Vector<HeldUp> heldUp;
    ankerl::unordered_dense::map<PropHullKey, b3HullData*, PropHullKeyHash> propHulls; // nullptr: no hull (a box instead)
    // The hulls of the props made this frame, posted to the pool before syncEntities' loop (prebuildPropHulls; propHull
    // takes each; what is left goes into propHulls at the loop's end).
    ankerl::unordered_dense::map<PropHullKey, jobs::Future<b3HullData*>, PropHullKeyHash> pendingHulls;
    ankerl::unordered_dense::map<const qmodel_t*, za::Vector<b3HullData*>>                moverHulls;
    // carvefast5 (4b): a group mover's body as it was made, by its edict: each piece's shape and its planes' key
    // (moverPartKeys), in the model's parts' order -- what updateMoverBody matches a model made again against. `body`:
    // the body they are of (another one in the slot since: the entry is stale, the body made the plain way).
    struct MoverParts
    {
        b3BodyId              body{};
        za::Vector<b3ShapeId> shapes;
        za::Vector<za::U64>   keys;
    };
    ankerl::unordered_dense::map<int, MoverParts> moverParts;
    // ... and a group model's pieces' keys, one a hull of moverHulls in its order (a model that is no group: none)
    ankerl::unordered_dense::map<const qmodel_t*, za::Vector<za::U64>> moverHullKeys;
    // ... its counts since the world was made (box3d::moverUpdates), and the check (each updated body's shapes against
    // its model's pieces: box3d::moverUpdateCheck)
    int  moverUpdated{0}, moverKept{0}, moverMade{0}, moverGone{0}, moverChecked{0}, moverWrong{0};
    bool moverCheck{false};
    // A runtime brush's model made again in place (vr_brushes.cpp): the revision its hulls were made from, and the
    // hulls let go of (a body made with them may still be about until its slot is made again: freed once no mover body
    // of that model and revision is left, freeRetiredHulls, or with the world).
    ankerl::unordered_dense::map<const qmodel_t*, za::U32> moverHullRevs;
    // craterfloor: the map's brush models asked about (moverRevision), how many carved boxes meet each static one
    // (func_wall: vr_geomod.hpp, "Static brush entities"; another: 0), for the boxes' version.
    ankerl::unordered_dense::map<const qmodel_t*, za::U32> carvedMovers;
    unsigned                                               carvedMoversVersion{0};
    struct RetiredHull
    {
        const qmodel_t* model;
        za::U32         rev;
        b3HullData*     hull;
    };
    za::Vector<RetiredHull> retiredHulls;
    // geomoddraw: a crater group's pieces' hulls by their planes (a hash of them), the master copies: a group made
    // again (each carve near it) clones the hulls of the pieces it kept, makes only the new ones' (buildMoverHulls).
    ankerl::unordered_dense::map<za::U64, b3HullData*> partHulls;
    // The guns' convex pieces (gunPieces; empty: one hull), by model, frame (inHandFrame, mirroredFrame) and drawn box.
    ankerl::unordered_dense::map<PropHullKey, za::Vector<b3HullData*>, PropHullKeyHash> gunPieces;
    ankerl::unordered_dense::map<PropHullKey, convex::Report, PropHullKeyHash> gunReports; // (vr_physics_shapes)
    int gunPiecesMost{-1}; // the vr_box3d_gun_pieces they were made with
    // One slot per bone index. No insertion can evict another part while building one skeleton.
    // Box3D takes its own copies when shapes are attached.
    struct BoneShape
    {
        za::Vector<glm::vec3> points;
        float                 scale{};
        b3HullData*           hull{};
    };
    BoneShape bodyShapes[ragdoll::maxBones], limbShapes[ragdoll::maxBones];

    // Corpses' hulls fitted to their pose (corpseHulls): by model, frame and scale.
    ankerl::unordered_dense::map<PropHullKey, za::Vector<b3HullData*>, PropHullKeyHash> corpseHulls;
    // By edict: a dead monster's frame and model, and since when (the server's time) it has had them (watchCorpses: a
    // death animation over, for a corpse the QC doesn't say lies still); -1: not a dead monster.
    struct CorpseWatch
    {
        float     frame{-1.f};
        float     model{0.f};
        double    since{-1.0};
        glm::vec3 origin{0.f}, last{0.f}; // where it is, and where it was the server frame before (createRagdoll)
        double    changed{-1.0}; // when its frame last changed from one seen (not as it was first seen: a load)
        bool dying{false}; // seen dead but still solid (its frame and origin kept): the frame it stops being solid in
                           // is known to be new or not (the fiend's death6: SOLID_NOT and the frame together)
        bool  settled{false}; // put at its death's last frame, once (settleCorpses: left still mid-death)
        float hitIn{-1.f};    // killed by a blast: the frame it was in alive, its ragdoll made from it (blastLimp)
    };
    za::Vector<CorpseWatch> corpseWatch;
    int  limbTaking{0};          // the edict a hand is taking by a limb in this call (ragdollLimbTaking), 0: none
    bool corpseFrameSaid{false}; // settleCorpses said its first in this world (the rest: developer)
    // By edict: a monster's (live or dying) last three places its origin changed to, and when (watchCorpses; its own
    // motion: ownMotion), and its velocity the frame before (what the frame's knock added to it); n how many are known.
    struct MonsterMotion
    {
        za::Array<glm::vec3, 3> at{};
        za::Array<double, 3>    when{};
        int                     n{0};
        glm::vec3               vel{0.f};
        // Its own motion the last frame it was alive (units/s), and when (an active death's stumble: deathMotion).
        glm::vec3 alive{0.f};
        double    aliveAt{-1.0};
        float     frame{-1.f}; // the frame it was in the last time it was seen alive (-1: never)
    };
    za::Vector<MonsterMotion> motion;
    // watchCorpses' edicts: the monsters it left a watch or a motion on (ascending; every other's is cleared), and the
    // ones it visits (those and the monsters now: the edict index's; edictindex::flaggedOrKept).
    za::Vector<int>           corpseNums, corpseScan;
    za::Vector<RagdollBodies> ragdolls; // (Slot::ragdoll)
    int                       liveRagdolls{};
    // Only one admission can claim the next free slot. Run game code after the edict loop.
    int             roomWanted{};
    za::Vector<int> roomRefused, overlapScratch, queuedIndex;
    // The corpses waiting for their ragdoll (vr_ragdoll_per_frame: the most made a frame), oldest death first.
    za::Vector<int> ragdollQueue;
    int newPropsHeld = 0; // (questspikes2) new prop bodies put off to a later frame by vr_box3d_new_props_ms (vr_physics_steptime)
    int gibsAwake = 0; // (questspikes3) gore and debris props awake at the last capAwakeGibs (vr_box3d_gibs_awake_max on)
    int gibsAwakeMost = 0; // ... the most since vr_physics_steptime printed
    int gibsSettled   = 0; // ... settled by it (calls: a gib over the cap is settled again each frame until asleep)
    // (box3dpre) vr_physics_steptime: where the time before the step goes (beforeStep, ragdollsInLiquids), summed over
    // the ticks since it last printed; kept only once vr_physics_steptime was asked for (stepTiming).
    struct PreStats
    {
        double    beforeS{0.0}, touchS{0.0}, axeS{0.0}, waterS{0.0}, liquidsS{0.0}; // s
        int       ticks{0};
        za::U64   awakeProps{0}, moving{0}, touchCalls{0}, svMoves{0}, waterCalls{0}, waterKept{0};
        za::U64   wet{0}, sleepless{0}, floating{0}, floatingGibs{0}, calmed{0};
        za::U64   ragdolls{0}, ragdollsDry{0}, bones{0}, bonesWet{0}, corpses{0};
        za::U64   waterSlow{0}; // the props' water tests over 5 us
        double    waterWorstS{0.0};
        glm::vec3 waterWorstAt{0.f}; // ... where the slowest was
    };
    PreStats pre{};
    // (box3dpre) The floods and the carved world's state (geomodwater's builds, cells and injections), from beforeStep:
    // floodEpoch whenever they change; waterEpoch the same while the kept columns may be used (no flood
    // rising), else 0.
    za::U32 floodEpoch{0}, waterEpoch{0};
    // (ropes9) The climbing poles' bodies (syncPoles): a kinematic capsule each, the props' and corpses' only (as the
    // world's), from its top `a` to its bottom; made again when it changes length or turns, else moved to it.
    struct PoleBody
    {
        int       ent{0};
        b3BodyId  body{};
        glm::vec3 a{0.f}, b{0.f};
        float     radius{0.f};
        bool      seen{false};
        double    stillSince{0.0}; // a kinematic one's: when it last moved
    };
    za::Vector<PoleBody> poles;
    bool                 syncingEntities{false};
    za::Vector<Recovery> recoveries; // knocked-down monsters getting up (Knockdowns)
    // Hands holding a ragdoll's limb (vr_ragdoll_grab; "Ragdolls"): a kinematic body at the hand and a motor joint to
    // the limb.
    // A hold pushed as well as dragged (vr_flat_grab_push; flat-screen Grab: a big prop's drag, PropBlade, and a
    // ragdoll's limb held, RagdollGrab): the held point's target kept as far ahead of the player's body as it took hold
    // (`arm`: units along his yaw's forward and left), not eased to the hand; `need` the force this hand's hold would
    // need (N, its share of the mass), `strain` the s it stayed above vr_flat_grab_push_force (times how far), `angle`
    // the held point round from the target (degrees, level, from the eyes), with their highest (`needMost`,
    // `angleMost`). vr_box3d_ragparts.cpp keepTarget / keepStrain / keepLetGo.
    struct PushKeep
    {
        bool      keep{false};
        glm::vec2 arm{0.f};
        float     need{0.f};
        float     strain{0.f};
        float     angle{0.f};
        float     needMost{0.f};
        float     angleMost{0.f};
        glm::vec2 lag{0.f};  // m: the point behind its target this step, level
        glm::vec2 slip{0.f}; // m/s: and its slip from it
        float pace{0.f}; // u/s: the player's level pace towards the held point this step (pushing it; 0 backing away)
        float heft{0.f}; // kg: this hand's share of the mass, times pace over a walk's (vr_flat_grab_push_mass)
    };
    struct RagdollGrab
    {
        struct Motion
        {
            int       holdPart{-1}, holdOn{-1};
            bool      torso{false};
            glm::vec3 holdFrom{}, holdAt{}, holdVel{}, armAt{}, armVel{}, pullFrom{};
            double    holdSeen{-1.0};
            bool      pulling{false};
        };
        Motion    motion{};
        int       player{0};
        int       hand{0}; // QC's: 0 the off hand, 1 the main
        int       num{0};  // the ragdoll's entity
        int       part{0};
        b3BodyId  anchor{b3_nullBodyId};
        b3JointId joint{b3_nullJointId};
        double    farSince{-1.0}; // since when the limb is far from the hand (stuck behind something: let go of)
        // A soft hold's (ragdollHoldSoft: a judo throw's or a lift's enemy held on): its spring's most force (N; < 0:
        // vr_ragdoll_grab_force's), its rate (Hz; 0: grabHertz) and how far the limb may lag before it is let go of
        // (units; 0: grabStuck).
        float force{-1.f};
        float hertz{0.f};
        float stuck{0.f};
        // A hold that slips (foelimbs s1; ragdollHoldSoft's, not a pack's): let go of once the drawn hand is
        // vr_foegrab_slip off the limb's held point for vr_foegrab_slip_time, at once at vr_foegrab_slip_far (farSince
        // its clock; `stuck` is not read then).
        bool slips{false};
        // Taken by its worn backpack (vr_box3d_wornpack.cpp): the hold's point on the pack's part (its body's, metres).
        bool onPack{false};
        // A tug-of-war's hold (ragdollTug: a hand on an armed monster's weapon, holding its hand's limb at the weapon's
        // lever): the QC's hand holds nothing, so that never lets it go; the QC ends it.
        bool  tug{false};
        float tugReach{
            0.f}; // ... the hand's reach from its root body (along tugAway if set) as it took hold (m: ragdollTug what 3's stretch)
        glm::vec3 tugAway{0.f}; // ... the way that hand pulls (flat, unit; zero: out through the hand: tugAwayOf)
        // ... where the hand was as it took hold (world units) and its way out from its root body then (flat, unit; zero:
        // the hand over it): ragdollTug what 18's pull out (a downed one dragged along by it: no stretch, yet a pull).
        glm::vec3 tugHandAt{0.f};
        glm::vec3 tugHandOut{0.f};
        // ... a downed one's (ragdollTug what 6: lying or staggering, not standing its ground): its arm's pull (N) on the
        // held limb towards its body's middle, the body pulled the other way (a pull within it: it doesn't slide it).
        float tugBack{0.f};
        // ... its held arm drawn this much longer at most towards your hand (QC VR_AGK_TugStretch: vr_agrunt_tug_ik_stretch,
        // eased with the tug; ragdollTug what 9): the drawn pose only (ragdoll::drawnPose), the physics never.
        float tugStretch{1.f};
        // ... a hand on a blade stuck in the body, moving it by the limb it is in (ragdollTug what 12; QC vr_embedhold.qc):
        // never let go of for how far it is (the QC's `far`), not a hold on a limb to anything else (ragdollHold).
        bool      blade{false};
        glm::vec3 bladeShift{0.f}; // a blade's: from the hand to what the spring pulls to (ragdollTug what 14)
        // ... and from the hand to the wound as it took hold (world units), turned since by
        // vr_embed_move_turn of the hand's turn from `bladeTurn`, its turn then: the spring holds the limb at the
        // wound, not at a point out at the hilt, and the wound goes round the hand with the wrist as on a real blade.
        glm::vec3 bladeReach{0.f};
        glm::quat bladeTurn{1.f, 0.f, 0.f, 0.f};
        // ... taken by its handle (ragdollTug what 17; vr_embed_move_handle): the spring holds the limb at the handle's
        // point (rigid on the limb, the blade's length out of it) on the hand, and turns it with the hand by the
        // blade's lever (`bladeLever`, m: its most torque is its most force at it), so the handle stays in the real
        // hand and the body goes round with the wrist. `bladeGap`: the handle from the hand as it took hold (units),
        // eased away over vr_embed_move_match from `bladeGapAt`: gripped off the handle, the handle comes to the hand.
        // The handle's point on the limb follows the handle as drawn (what 17 each frame, eased from `bladeHandleAt`):
        // the blade rides the model's triangle, which bends from the limb's body with the ragdoll's joints.
        bool      bladeHandle{false};
        double    bladeHandleAt{0.0};
        float     bladeLever{0.f};
        glm::vec3 bladeGap{0.f};
        double    bladeGapAt{0.0};
        // The toolgun's physgun's hold (player 0, no hand: vr_box3d_ragparts.cpp, "The physgun's hold"): where its
        // anchor is driven to (units).
        glm::vec3 target{0.f};
        // A flat-screen Grab's (grabRagdollReachImpl): pushed and dragged at the grab's arm length, let go of
        // when too steep or too heavy for the pace, as a big prop's drag (PushKeep).
        PushKeep  push;
        glm::vec2 bodyArm{0.f}; // ... its body's mass centre as it took hold, level from the player (as PushKeep::arm)
        glm::vec3 bodyWas{0.f}; // ... and where that was kept last step (units)
    };
    za::Vector<RagdollGrab> ragdollGrabs;
    double dragSwungAt[MAX_SCOREBOARD][2]{}; // when each player's hand last swung a held body (the game's time; 0: never)
    // A hand's blade held in a crate or a barrel by its handle (QC embedprophold; vr_box3d_ragparts.cpp, "A blade held
    // in a prop"): a ragdoll's handle hold (RagdollGrab::bladeHandle) on a prop's body.
    struct PropBlade
    {
        int       player{0};
        int       hand{0};
        int       num{0};                // the prop
        b3BodyId  anchor{b3_nullBodyId}; // kinematic, where the hand has the handle
        b3JointId joint{b3_nullJointId}; // its motor joint to the prop, at the handle's point on it
        float     force{0.f};            // N at most, level and down
        float     lift{0.f};             // N at most, up
        float     lever{0.f};            // m: the handle from the wound (its most torque: its force at it)
        glm::vec3 shift{
            0.f}; // from the hand to where it holds the handle (the QC's: the hand's way along the blade not slid yet)
        glm::vec3 gap{0.f}; // the handle from there as it took hold: eased away (vr_embed_move_match)
        double    gapAt{0.0};
        double    called{0.0}; // the QC's last call (a hold it no longer makes ends)
        // A big prop dragged by a point of its surface (flat-screen Grab, QC propdrag; no blade): the joint's
        // spring is linear only (it hangs and swings from the hand, as a ragdoll's limb does), at `hertz`, its gap
        // eased over `gapOver` s; it ends when that point stays more than `letGo` units off the hand.
        bool  drag{false};
        float hertz{0.f};
        float gapOver{0.f};
        float letGo{0.f};
        // Pushed as well as dragged (vr_flat_grab_push: PushKeep).
        PushKeep push;
    };
    za::Vector<PropBlade> propBlades;
    // Ragdolls made in each other (two grunts dying on one spot, vr_ragdoll_collide_each): they pass through each other
    // until no part of one is in the other (pruneRagdollsInside), as a small gib made in a body does.
    struct RagdollPair
    {
        int  a{0}, b{0};
        int  part{0};    // the part of a's last found in b (looked at first: most stay in each other for many ticks)
        bool met{false}; // (pruneRagdollsInside's: found this time)
    };
    za::Vector<RagdollPair> ragdollsInside;
    // The last blasts (box3d::blast), for the ragdolls made just after them (createRagdoll: a grunt a blast killed).
    struct RecentBlast
    {
        glm::vec3 at{0.f};
        float     damage{0.f};
        double    time{-1e9};
    };
    za::Array<RecentBlast, 8> recentBlasts{};
    int                       nextBlast{0};
    int                       gunsLooked{0}; // the precached models up to this one seen by prepareHeldGuns
    bool ragdollsWarmed{false}; // the map's ragdoll models rigged (syncEntities: at its first frame with vr_ragdoll on)
    bool moverHullsPrebuilt{false}; // the map's brush movers' pieces made on the pool (syncEntities' first visit)
    int  steps{0};

    [[nodiscard]] b3Vec3 toM(const glm::vec3& u) const
    {
        return b3Vec3{u.x / m2u, u.y / m2u, u.z / m2u};
    }
    [[nodiscard]] glm::vec3 toU(const b3Vec3& m) const
    {
        return glm::vec3{m.x, m.y, m.z} * m2u;
    }
};

inline za::UniquePtr<World> world;

// The toolgun's (vr_toolgun.cpp; docs/vr-port/TOOLGUN.md): the props it pinned (frozen, or held by the physgun) and the
// joints it made, by edict number. Outside the world: a world made again (a setting changed) keeps them, its joints made
// again from them (syncToolJoints); a new server or the entity's removal forgets them (reset, toolForget). The main thread.
struct ToolJointRecord
{
    int                   a{0}, b{0};
    qvr::box3d::ToolJoint kind{qvr::box3d::ToolJoint::Weld};
    b3Transform           frameA{}, frameB{}; // in each body's frame (metres), as Box3D's joint definitions take them
    float                 length{0.f};        // rope and spring: the rest length (metres)
    b3JointId             id{b3_nullJointId}; // the joint now (null: made at the next frame both bodies are there)
};
struct ToolPin
{
    int  num;
    bool frozen; // a drag pins only while the beam is held
};
struct ToolRecords
{
    za::Vector<ToolPin>         pinned;
    za::Vector<ToolJointRecord> joints;
};
inline ToolRecords toolRecords;
[[nodiscard]] bool toolPinned(int num);

constexpr za::SizeT stepSamplesMax = 1u << 16; // vr_physics_steptime's frames kept (15 minutes at 72 Hz)
inline double serverPhysicsStart = 0.0; // SV_Physics's world's turn this frame (Sys_DoubleTime; noteServerPhysicsStart)
inline bool   frameTiming        = false; // vr_physics_frametime asked for once: its samples kept from then on
inline bool   stepTiming = false; // vr_physics_steptime asked for once: its samples kept from then on (512 KB a world)
inline double frameLastWall      = 0.0; // vr_physics_frametime: the wall clock when it last printed
inline int    frameLastHostFrame = 0;   // and at which host frame
void*         enqueueStepTask(b3TaskCallback* fn, void* context, void* user, b3TaskType /*type*/);
void          finishStepTask(void* task, void* /*user*/);

// Box3D's wide kernels (the contact solver, hull-hull manifolds; external/box3d/README.md): SSE2's 4 lanes (AVX2's 8
// measured no faster in the game). Set on a world before each step, with the mesh ghost handling (vr_box3d_mesh_ghosts).
void                    applySimdWidth(b3WorldId id);
[[nodiscard]] glm::quat turnOf(const float* angles, bool brush);
[[nodiscard]] void*     userOf(int num);
[[nodiscard]] int       numOf(b3ShapeId shape);
[[nodiscard]] Slot&     slotOf(int num);
void                    markSlotKind(int num, Kind kind); // slot `num`'s bits (World::slotsActive) for its kind now
// What nextActiveSlot looks for (or several of them): every body, the props, the held things, the corpses (ragdolls too).
constexpr unsigned slotsAll = 1, slotsProp = 2, slotsHeld = 4, slotsCorpse = 8;
// The next slot after `from` with a body of `kinds` (World::slotsActive), in edict order; 0 none.
[[nodiscard]] int nextActiveSlot(int from, unsigned kinds);

int  dropGrabsOf(int num);           // (below: "Ragdolls")
void releaseHandSlots(edict_t* ent); // (vr_box3d_knockdown.cpp: the players' hand slots holding `ent` emptied)
// Whether the ragdoll of `ent` bleeds from its limbs flung fast (ragdoll::publish's `bleeds`): a corpse's always, a live
// one's (knocked down, staggering, getting up) only for blood drawn since its ragdoll was made at `since` (server time),
// or just before (bledGrace: a hit that came with the shove): QC .vr_bled_at, a wound that bled, never a shove's. A
// wound from long before does not bleed again from every limb as a later shove flings it (his note 2026-11-21).
constexpr double bledGrace = 1.0; // s: blood drawn this long before its ragdoll was made still bleeds (shot and shoved)
[[nodiscard]] bool limbsBleed(edict_t* ent, double since);
void               destroyBody(Slot& s);

// The world model's faces as a triangle mesh (metres), sky and liquids left out, wound counter-clockwise seen from
// the open side (a face's plane, flipped for SURF_PLANEBACK). Vertices shared by the BSP's faces stay shared, so
// Box3D finds the triangles' neighbours (identifyEdges: no bumps at inner edges).
//
// T-junctions: the BSP splits faces where they meet others, and a face's edge often has another face's corner in its
// middle (one of the BSP's shared vertices, but not the face's). Two triangles then share no edge there, and a box
// sliding over the seam can catch on it. Such corners are put into the edge (every drawn face's edges are checked
// against the corners near them), and a face that got any is fanned from a new vertex in its middle, so that every
// piece of its outline is a triangle's edge, shared with the neighbour's.
struct MeshStats
{
    int    faces{0}, triangles{0}, junctions{0}, junctionFaces{0}, middleFans{0};
    double ms{0.0};
};
[[nodiscard]] b3MeshData* worldMesh(const qmodel_t* map, float m2u, MeshStats& stats);

// The world's mesh is made once per map and world scale and kept while the map is (a saved game loaded, a restart:
// Box3D's world is made again, not the mesh). A few scales are kept: a take's replay (vr_motion_play) sets the world
// scale it was recorded at and puts the user's back, and each eval take loads the map at the user's scale first; the
// mesh (in metres) isn't made again for either (35 ms each, twice per take). Other maps' meshes are kept too
// (vr_box3d_mesh_keep_maps: a return to the hub, 47-50 ms of its load), each by all that worldMesh reads of its map
// (meshKeyOf), so an edited map of the same name and counts is a new mesh.
struct MeshKey // 128 bits: two hashes of the same words
{
    za::U64            wide{0}, fnv{0};
    [[nodiscard]] bool operator==(const MeshKey&) const = default;
};
struct MeshCache
{
    char        name[MAX_QPATH]{};
    int         vertexes{0}, surfaces{0};
    float       m2u{0.f};
    b3MeshData* mesh{nullptr};
    MeshStats   stats;
    MeshKey     made; // what it was made from
    // geomodbox3d: `mesh` in chunks of `chunkCell` units (levelChunks; none at 0), made with it on the pool
    za::Vector<b3MeshData*> chunks;
    float                   chunkCell{-1.f};
    double                  chunkMs{0.0}; // their making's time
};
inline za::Vector<MeshCache> meshCache; // the latest used last

// The hash of what worldMesh reads of a map (beside the scale): the faces it makes (not sky or liquid, 3 corners or
// more), in order, each its corner count, its normal and its corners (the vertex's number and point). Made once a map
// load (beforeLoad: a few ms on vrstart; the map's model is freed and loaded again at each), kept for the map's frames.
struct MeshInputs
{
    const qmodel_t* map{nullptr};
    MeshKey         key;
};
inline MeshInputs meshInputs;
MeshKey           meshKeyOf(const qmodel_t* map);

void                     settleMesh();
[[nodiscard]] MeshCache* findMesh(const qmodel_t* map, float m2u);
[[nodiscard]] bool       meshCurrent(const qmodel_t* map, float m2u, const b3MeshData* mesh);

// The map's mesh made on the game's thread pool while the map spawns (beforeLoad), for the cache: put there at the
// first look at the cache after (findMesh), or when the map's memory is about to go (finishLoads).
struct PendingMesh
{
    jobs::Future<b3MeshData*> job;
    MeshCache                 key; // its map, scale and settings (its mesh: the job's)
    const qmodel_t*           map{nullptr};
};
inline PendingMesh        pendingMesh;
void                      settleMesh();
[[nodiscard]] b3MeshData* cachedWorldMesh(const qmodel_t* map, float m2u);

// geomodphys (vr_box3d_carve.cpp): the carved world (vr_geomod.hpp) in the world's shape. The level's mesh less the
// carved boxes (each triangle meeting one clipped to the parts outside every box; inside, the runtime brushes promoted
// there collide as movers), made on the pool when the boxes change and put in the shape a frame later (the old
// shape's bodies woken: a prop resting over a new hole falls in). carveFrame: each server frame after the world is
// built; carveRelease: the world going (its job joined, its mesh freed after the world's shape went with it).
// carvedMeshOf: the mesh itself (`boxes` lo, hi pairs in units), for the job and the tests.
void                      carveFrame();
void                      carveRelease();
void                      carveSettle(); // (the map about to go, which the job reads: waited for)
[[nodiscard]] b3MeshData* carvedMeshOf(const b3MeshData* base, const za::Vector<glm::dvec3>& boxes, float m2u);

// geomodbox3d (vr_box3d_carve.cpp): the level's mesh in chunks, so that a carve makes again only the chunks its boxes
// meet. Each triangle goes to the cube of `cell` units its middle is in; a chunk's mesh is its triangles and, as
// context (b3MeshDef::contextTriangleCount, a Box3D local change: never collided with or cast against), every other
// triangle sharing a corner with one of them, so that Box3D gives its edges and corners the angles the whole mesh
// gives them (identifyEdges: no ghost bumps at the seams). levelCell: vr_box3d_level_chunk (0: one shape, the whole
// mesh). levelChunks: the cache entry's chunks made for the cell size if they were not (on the pool at the map's
// load, beforeLoad; here otherwise). freeChunks: theirs let go.
[[nodiscard]] za::Vector<b3MeshData*> chunksOf(const b3MeshData* mesh, float cell, float m2u);
[[nodiscard]] float                   levelCell();
const za::Vector<b3MeshData*>&        levelChunks(MeshCache& c, float cell);
void                                  freeChunks(MeshCache& c);
// buildLevel: the world's parts (before its Box3D world is made: their count is its static shapes'); makeLevelShapes:
// their body and shapes. makeLevelShape: one part's shape on the level's body. isLevelShape: one of them.
void                    buildLevel();
void                    makeLevelShapes();
[[nodiscard]] b3ShapeId makeLevelShape(const b3MeshData* mesh, bool pairNow = false);
[[nodiscard]] bool      isLevelShape(b3ShapeId shape);

// A convex region as the intersection of half-spaces dot(n, p) <= d: its corners (triples of planes meeting inside
// all of them).
using hullleaves::HalfSpace;
[[nodiscard]] const za::Vector<b3HullData*>& moverHulls(qmodel_t* model);
// craterfloor (vr_box3d_carve.cpp): what a brush model's body is made of changes with this: a runtime brush's revision
// (brushes::revision), or how many carved boxes meet a static brush model (0: as compiled). Main thread. carvedMover:
// whether boxes meet it, by moverRevision's last answer (only read: the pool too).
[[nodiscard]] za::U32 moverRevision(const qmodel_t* model);
[[nodiscard]] bool    carvedMover(const qmodel_t* model);
// carvefast5 (4b): a group model's pieces' keys (their planes': the same planes, the same key), in moverHulls' order;
// false: not a group (vr_brushes.cpp forEachPart).
[[nodiscard]] bool moverPartKeys(qmodel_t* model, za::Vector<za::U64>& keys);
// ... a group model's pieces one by one in that order, each with its key and its planes; false: not a group (f never
// called). partHull: the hull of the piece of that key and those planes -- the world's kept copy (partHulls: read
// only; a shape made from it copies it), made if it has none; null: the piece makes no hull (under four corners).
[[nodiscard]] bool forEachMoverPart(const qmodel_t*                                                       model,
                                    za::FunctionRef<void(za::U64 key, za::Span<const glm::dvec4> planes)> f);
[[nodiscard]] const b3HullData* partHull(za::U64 key, za::Span<const glm::dvec4> planes);
// The models' pieces not made yet, made on the pool at once (the map's first sync: AD's ~100 ms of them one by one).
void                      prebuildMoverHulls(const za::Vector<qmodel_t*>& models);
[[nodiscard]] b3HullData* fittedHull(const za::Vector<b3Vec3>& points, int budget, float m2u);

struct GunPiecesDisk
{
    za::Atomic<int> read{0};     // pieces read from a file (atomics: prepareHeldGuns cuts on the pool)
    za::Atomic<int> cut{0};      // cut (no file, or checked)
    za::Atomic<int> written{0};  // files written
    za::Atomic<int> checked{0};  // vr_gun_pieces_cache 2: read and cut, compared
    za::Atomic<int> differed{0}; // of those, not the same
};
inline GunPiecesDisk gunPiecesDisk;
[[nodiscard]] bool   cutGun(const za::Vector<glm::vec3>& triangles,
                            const convex::Settings&      settings,
                            za::Vector<convex::Piece>&   pieces,
                            convex::Report&              report,
                            const char*                  name);
// The key of a gun's shape as a hand holds it: the gun drawn in its first frame, in the box its transform gives it (the
// entity's own model_scale, model_scale_origin and model_offset: none in a hand, nor on a gun a monster drops).
[[nodiscard]] PropHullKey gunKey(const qmodel_t*  model,
                                 const glm::vec3& scale       = glm::vec3{0.f},
                                 const glm::vec3& scaleOrigin = glm::vec3{0.f},
                                 const glm::vec3& offset      = glm::vec3{0.f});
// The key of the lying gun `ent`'s: gunKey in its first frame; its own in another frame, or its parts posed `open`.
[[nodiscard]] PropHullKey lyingGunKey(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi);
// gunShapes' entry for `key` (inHandFrame: of its model, at any box), nullptr none; and a new one.
[[nodiscard]] const GunShapeCache::Entry* findGunShape(const PropHullKey& key, int most);
const GunShapeCache::Entry&               addGunShape(const PropHullKey&               key,
                                                      int                              most,
                                                      const za::Vector<convex::Piece>& pieces,
                                                      const convex::Report&            report);
// prepareHeldGuns' cuts on the pool added to gunShapes: those done, and `model`'s or (`all`) every
// one waited for (vr_box3d_ragdoll.cpp; each world step, a gun's pieces asked for, the world's end).
void joinHeldGuns(const qmodel_t* model, bool all);

// A gun in convex pieces that follow its drawn shape (vr_convex.hpp: its shell port, its well, the gaps between its
// parts left open; one hull spanned them, and a round lying on it rested on air), from its drawn triangles (`corners`,
// units), as hulls in metres; empty: one hull instead (vr_box3d_gun_pieces 0 or 1, or no pieces made). Made once for
// each key; `corners(out)` gives the triangles, asked only then. A gun as a hand holds it is cut once in all (corners:
// held::modelTriangles): asked for in another box (its scale or offset changed), its points are moved into that box, as
// its drawn transform moves them (a scale and a shift an axis).
template <typename Corners>
[[nodiscard]] const za::Vector<b3HullData*>& gunPieces(const PropHullKey& key, Corners&& corners)
{
    const int most = za::min(static_cast<int>(vr_box3d_gun_pieces.value), maxGunPieces);
    if (most != world->gunPiecesMost) // (the setting changed: made again, for the guns made from now on)
    {
        for (auto& [made, hulls] : world->gunPieces)
        {
            for (b3HullData* hull : hulls)
            {
                b3DestroyHull(hull);
            }
        }
        world->gunPieces.clear();
        world->gunReports.clear();
        world->gunPiecesMost = most;
    }
    auto it = world->gunPieces.find(key);
    if (it != world->gunPieces.end())
    {
        return it->second;
    }
    za::Vector<b3HullData*> hulls;
    if (most < 2)
    {
        return world->gunPieces.emplace(key, ZA_MOVE(hulls)).first->second;
    }
    // Made once a session (gunShapes), its hulls once a world (in metres).
    joinHeldGuns(key.model, false); // (this gun still being cut on the pool: waited for, not cut again here)
    const GunShapeCache::Entry* made      = findGunShape(key, most);
    za::Vector<glm::vec3>&      triangles = scratch.propVerts;
    if (!made && corners(triangles))
    {
        convex::Settings settings;
        settings.maxPieces = most;
        settings.verbose   = vr_debug_box3d.value >= 2.f;
        za::Vector<convex::Piece> pieces;
        convex::Report            report;
        const bool                fromDisk = cutGun(triangles, settings, pieces, report, key.model->name);
        // (inHandFrame: cut from the gun as a hand holds it, so in that box)
        made = &addGunShape(key.frame == inHandFrame ? gunKey(key.model) : key, most, pieces, report);
        if (vr_debug_box3d.value)
        {
            Con_Printf(
                "box3d: %s: %d convex pieces in %.1f ms%s; the most a hull lies off the gun %.2f units (one hull: "
                "%.2f)\n",
                key.model->name,
                made->pieces,
                report.ms,
                fromDisk ? " (read from the disk)" : "",
                report.gap,
                report.wholeGap);
        }
    }
    if (made)
    {
        const bool      moved = made->key.box != key.box;
        const auto&     from  = made->key.box;
        const glm::vec3 lo0{from[0], from[1], from[2]}, lo1{key.box[0], key.box[1], key.box[2]};
        glm::vec3       size{1.f};
        for (int axis = 0; axis < 3; axis++)
        {
            const float was = from[static_cast<za::SizeT>(axis + 3)] - lo0[axis];
            size[axis]      = was > 0.f ? (key.box[static_cast<za::SizeT>(axis + 3)] - lo1[axis]) / was : 1.f;
        }
        za::Vector<b3Vec3> points;
        for (int i = made->firstPiece; i < made->firstPiece + made->pieces; i++)
        {
            points.clear();
            for (int k = i > 0 ? gunShapes.pieceEnds[static_cast<za::SizeT>(i - 1)] : 0;
                 k < gunShapes.pieceEnds[static_cast<za::SizeT>(i)];
                 k++)
            {
                const glm::vec3& p = gunShapes.points[static_cast<za::SizeT>(k)];
                points.pushBack(world->toM(moved ? lo1 + (p - lo0) * size : p));
            }
            if (b3HullData* hull = convex::hull(points.data(), static_cast<int>(points.size()), static_cast<int>(points.size())))
            {
                hulls.pushBack(hull);
            }
        }
        world->gunReports[key] = made->report;
    }
    return world->gunPieces.emplace(key, ZA_MOVE(hulls)).first->second;
}
[[nodiscard]] const za::Vector<b3HullData*>& mirroredPieces(const PropHullKey& baseKey, const za::Vector<b3HullData*>& base);
[[nodiscard]] const b3HullData* magazineHull(const qmodel_t* mag, int code, const za::Vector<glm::vec3>& vertices);
[[nodiscard]] bool              isGun(edict_t* ent);

// The props' and actors' hulls made this session (vr_physics_hull_stats): how many, their time on the calling thread,
// the slowest ones (VRTRACE_20261016: 13 frames of 6-7.5 ms building them in the sync).
struct HullBuildStats
{
    int    built{0};
    int    posted{0}, ahead{0}; // built on the pool ahead (prebuildPropHulls), and taken by propHull
    int    trimmed{0};          // let go of by trimPropHulls (the cache past its most)
    double ms{0.0}, mostMs{0.0};
    struct Slow
    {
        char   model[48]{};
        int    frame{0};
        double ms{0.0};
        double time{0.0}; // the server's
    };
    za::Array<Slow, 8> slowest{}; // by ms, the slowest first
};
inline HullBuildStats hullBuilds;
[[nodiscard]] bool    propHullPoints(edict_t* ent, za::Vector<b3Vec3>& points);
// A prop's hull: its corners, and whether it may have more to reach every drawn corner.
struct HullDetail
{
    int  corners;
    bool grows;
};
[[nodiscard]] HullDetail  hullDetail(edict_t* ent, const qmodel_t* model);
[[nodiscard]] b3HullData* propHullOf(const za::Vector<b3Vec3>& points, HullDetail detail, float m2u);
[[nodiscard]] b3HullData* propHull(edict_t* ent, qmodel_t* model, const glm::vec3& lo, const glm::vec3& hi);
[[nodiscard]] PropHullKey posedKey(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi);
[[nodiscard]] b3HullData* posedPropHull(edict_t* ent, qmodel_t* model, float open, const glm::vec3& lo, const glm::vec3& hi);
[[nodiscard]] b3HullData*       actorHull(edict_t* ent, qmodel_t* model);
[[nodiscard]] b3ShapeDef        shapeDef(int num, za::U64 category, za::U64 mask);
[[nodiscard]] bool              isChunk(const qmodel_t* model);
[[nodiscard]] bool              chunkPair(b3ShapeId a, b3ShapeId b);
void                            addChunkShape(edict_t* ent, int num, b3BodyId body);
[[nodiscard]] const qmodel_t*   magazineModelOf(const qmodel_t* gun);
[[nodiscard]] const qmodel_t*   seatedMagazine(edict_t* ent, const qmodel_t* model);
[[nodiscard]] int               fittedAttachment(edict_t* ent, const qmodel_t* model);
[[nodiscard]] const b3HullData* attachmentHull(edict_t* ent, const qmodel_t* model);
[[nodiscard]] bool              isRigid(edict_t* ent);

[[nodiscard]] bool                isCorpse(edict_t* ent, int num); // (below)
[[nodiscard]] int                 corpseMode();
[[nodiscard]] bool                wantsRagdoll(edict_t* ent, int num); // (below: "Ragdolls")
[[nodiscard]] Kind                kindOf(edict_t* ent, int num, const za::Vector<za::U8>& carried);
[[nodiscard]] za::Array<float, 9> scaleFields(edict_t* ent);
constexpr float corpseTop = 24.f; // units: a corpse's box no taller (VR_Corpse_Arm's lying box's most)
constexpr float corpseStep = 16.f; // units: a corpse a player or monster steps over is this high to them (Quake's step: 18)
[[nodiscard]] int  corpseMode();
[[nodiscard]] bool deadMonster(edict_t* ent);
[[nodiscard]] bool killedByBlast(edict_t* ent);
[[nodiscard]] bool knockedDown(edict_t* ent);

void                                         watchCorpses();
[[nodiscard]] glm::vec3                      ownMotion(int num);
[[nodiscard]] glm::vec3                      deathMotion(int num);
[[nodiscard]] bool                           isCorpse(edict_t* ent, int num);
void                                         corpseBox(edict_t* ent, glm::vec3& lo, glm::vec3& hi);
[[nodiscard]] za::U64                        corpseMask();
[[nodiscard]] const za::Vector<b3HullData*>& corpseHulls(edict_t* ent, qmodel_t* model);
[[nodiscard]] bool                           corpsePushable(edict_t* ent);
int shrunkCorners(b3ShapeId shape, const b3WorldTransform& xf, float sink, za::Array<b3Vec3, B3_MAX_SHAPE_CAST_POINTS>& points);
void overlapShrunk(b3BodyId body, float sink, b3QueryFilter filter, b3OverlapResultFcn* fcn, void* context);
void noteCorpseInside(int num, const Slot& s);
void addCorpseShapes(edict_t* ent, int num, qmodel_t* model, Slot& s);

// (`thrown`: units/s its parts have from the kill's own push already; the blast adds only what it gives past that.)
void blastRagdoll(RagdollBodies& r, const glm::vec3& at, float damage, const glm::vec3& thrown = glm::vec3{0.f});

// Active deaths (vr_ragdoll_active; vr_ragactive.hpp; archive/ROUND22.md, "Active ragdolls: core and deaths"): the
// classes whose death animation their ragdoll plays (the most common, most humanoid ones: their rigs' arms and legs are
// two-bone limbs), and whether they may crawl. The others go limp as before (Go Limp At).
struct ActiveClass
{
    const char* classname;
    bool        crawls;
    // Its get-up blended from the floor, never risen with its body (the stone golem's: its body lagged its death
    // backwards by 30 units or lost it, 2026-10-23); its stagger and fall still active.
    bool blendsUp{false};
    // Driven alive only while a hand holds it by a limb (foerigs; vr_foegrab.cpp limbGrab: the stagger that grab
    // begins, and its fall): its death, its get-up and every other stagger, fall and reaction are as they are for a
    // kind that is not listed (limp; the blended get-up). activeClassOf never gives one; limbClassOf does.
    bool grabOnly{false};
    // deg: a hunched body's own stance (ragactive StaggerInfo::hunch), taken out of its stagger's lean; 0: upright.
    float hunch{0.f};
    // Held by a limb, its shove-off is a thrash (vr_foegrab.cpp shoveOffPose: a beast's, no shove keys: its body
    // shaken from side to side through the wind-up, then both claws thrown at its holder).
    bool thrashes{false};
    // How it rolls over to get up (ogreup): over an arm or a weapon flung out, an ogre was thrown up in the air.
    ragactive::RollOver rolls{ragactive::RollOver::Farthest};
    // Number of transitions in a short get-up with an authored follow-through past the first upright pelvis.
    int  riseSteps{0};
    bool groundedRise{false}; // its alternate death takes both feet off the floor
    bool flies{false};        // grab in the air, recover into a hover without planting feet
};
[[nodiscard]] const ActiveClass* activeClassOf(const edict_t* ent);
[[nodiscard]] const ActiveClass* limbClassOf(const edict_t* ent); // ... the grab-only ones too
[[nodiscard]] bool               activeClassNamed(const char* classname);
[[nodiscard]] int                ragdollCount();
[[nodiscard]] bool               wantsRagdoll(edict_t* ent, int num);
[[nodiscard]] glm::quat          zTo(const glm::vec3& d);

[[nodiscard]] RagdollBodies* ragdollOf(int num); // (below)
[[nodiscard]] bool           isRagdollSlot(int num);
[[nodiscard]] bool           ragdollsInside(int a, int b);
void                         pruneRagdollsInside();

// The QC globals a call into QC from the engine's middle (a builtin, the physics) may clobber and its caller may still
// read: the parameters and return value, self, other and the last trace's results. (Not the rest: Killed's
// counters, killed_monsters and the like, are meant to change.)
struct QcCallGuard
{
    globalvars_t saved;
    QcCallGuard()
    {
        ZA_MEMCPY(&saved, pr_global_struct, sizeof saved);
    }
    ~QcCallGuard()
    {
        globalvars_t& g = *pr_global_struct;
        ZA_MEMCPY(g.pad, saved.pad, sizeof g.pad);
        g.self             = saved.self;
        g.other            = saved.other;
        g.trace_allsolid   = saved.trace_allsolid;
        g.trace_startsolid = saved.trace_startsolid;
        g.trace_fraction   = saved.trace_fraction;
        VectorCopy(saved.trace_endpos, g.trace_endpos);
        VectorCopy(saved.trace_plane_normal, g.trace_plane_normal);
        g.trace_plane_dist = saved.trace_plane_dist;
        g.trace_ent        = saved.trace_ent;
        g.trace_inopen     = saved.trace_inopen;
        g.trace_inwater    = saved.trace_inwater;
    }
};
[[nodiscard]] bool roomRefused(int num);
void               prepareHeldGuns();
bool               makeRagdollRoom(edict_t* ent);
struct BoneFit
{
    const b3HullData* hull;   // Borrowed until another rig uses this slot or the world ends.
    float             volume; // Hull and capsule, in cubic metres.
};
[[nodiscard]] BoneFit          fittedBone(const ragdoll::Rig& rig, int index, float k);
[[nodiscard]] float            restBoneVolume(const ragdoll::Bone& bone);
[[nodiscard]] za::U32          neckBones(const RagdollBodies& r);
[[nodiscard]] ragactive::Parts activeParts(const RagdollBodies& r);

// Active ragdolls' dismemberment (archive/ROUND22.md, "Active ragdolls: dismemberment"; vr_ragactive.cpp cutReaction):
// the joint ragdollCutLimb is cutting, while its ragdoll is made (-1 none).
inline int cutDeathJoint = -1;
enum class RagdollResult
{
    Created,
    Pending,
    Refused
};
[[nodiscard]] RagdollResult createRagdoll(edict_t* ent, int num, Slot& s, bool now = false);
void                        driveShove(RagdollBodies& r, float dt);
void                        traceWallGlue(edict_t* ent, const RagdollBodies& r, float dt); // (vr_debug_ragdoll_wall)
void                        feedRagdoll(edict_t* ent, Slot& s);
float                       activeFloorBelow(const glm::vec3& at, float depth);
bool                        activeOnFloor(b3BodyId body);


// The liquid a drive of entity `num` feels (activeLiquidAt; a test's swim on dry land, vr_ragdoll_act: that liquid
// everywhere for its drive, none for its buoyancy).
using LiquidFn = ragactive::Liquid (*)(const glm::vec3&);
[[nodiscard]] LiquidFn liquidFor(int num);

enum class StandQuery
{
    Nearby,
    Anywhere,
    Shore
};
void driveActive(Slot& s, float dt);
// A living knockdown's struggle in a player's hands (vr_box3d_struggle.cpp): `in` filled in (what holds it,
// its class's profile; in.want false: none), its drive and its struggle begun when it should (driveActive, each frame).
void                livingStruggle(RagdollBodies& r, ragactive::StruggleInput& in);
void                struggleStatus_f(); // vr_struggle_status
[[nodiscard]] float shockLeft(edict_t* ent);
void                shockRagdoll(edict_t* ent, Slot& s, float dt);
void                writeRagdoll(edict_t* ent, Slot& s);
void                updateRecoveries();
void                followRiseFloor(RagdollBodies& r);
[[nodiscard]] bool  standSpot(
    edict_t*         ent,
    const glm::vec3& from,
    const glm::vec3& at,
    const glm::vec3& mins,
    const glm::vec3& maxs,
    float            range,
    glm::vec3&       out,
    StandQuery       query       = StandQuery::Nearby,
    int*             cursor      = nullptr,
    edict_t**        floorEntity = nullptr);
[[nodiscard]] b3BodyId ragdollPartNear(int num, const glm::vec3& at);
struct CutLaunch
{
    glm::vec3      velocity;
    const edict_t* source;
};
bool cutLimb(RagdollBodies& r, edict_t* ent, int bone, const CutLaunch* launch);
// Part `b`'s turn in the world on body `ent`, or as the cut at `bone` just took it off (a new piece's bend).
[[nodiscard]] bool limbPartTurn(edict_t* ent, int bone, int b, glm::quat& rot);
// vr_box3d_limb.cpp
[[nodiscard]] const Limb* limbFor(int num);
[[nodiscard]] bool        limbMeetsHand(int num, b3ShapeId part, b3ShapeId hand);
bool                      addLimbShapes(edict_t* ent, int num, b3BodyId body, bool held);
void                      syncLimbs(float dt, double now);
void                      limbKnocked(int num, const glm::vec3& change);
[[nodiscard]] bool        limbTouches(int num);
void                      limbsInLiquids(float dt);
void                      writeLimbs(double messageTime);
// The middle of the part whose name begins with `name` on the cut-off limb nearest `from` that has one; its number, 0 none.
[[nodiscard]] int            limbNamedPart(const glm::vec3& from, const char* name, glm::vec3& out);
int                          dropGrabsOf(int num); // the hands' grabs on ragdoll `num` ended; how many
[[nodiscard]] RagdollBodies* ragdollOf(int num);
// The worn backpack (vr_box3d_wornpack.cpp): made on its chest part as the ragdoll is (createRagdoll, after its parts);
// how far `at` (units) is from it (-1: none on).
void                createRagdollPack(RagdollBodies& r, edict_t* ent, int num, const Slot& s);
[[nodiscard]] float packDistance(const RagdollBodies& r, const glm::vec3& at);
// The point of its pack's shape nearest `at` (units; false: none on): a hold taken on the pack (holdSoft's `pack`).
[[nodiscard]] bool packNearest(const RagdollBodies& r, const glm::vec3& at, glm::vec3& out);
// The held weapons' gun shapes (vr_box3d_gunbody.cpp): made on their hands as a living ragdoll is (createRagdoll, after
// its parts); taken off when the weapon leaves the hand or the body dies (updateRagdollGuns, each step's write).
void createRagdollGuns(RagdollBodies& r, edict_t* ent, int num, const Slot& s);
void updateRagdollGuns(RagdollBodies& r, edict_t* ent);
// ... and refitted to the weapons as drawn on their hands (hitreact::ragdollWeaponStep) after each step's publish, when
// one drifts off it (the hand's vertices blend over its forearm and fingers: not rigid on its part).
void fitRagdollGuns(RagdollBodies& r, edict_t* ent, const Slot& s);
// A gun hand's welded parts' poses (`rot`, `pos`: its parts' as read after a step, units) put where their welds hold
// them, as published (corpsegun): the welds are soft, and under a heavy gun's load (a rocket launcher on the floor) the
// wrist still gave 3-7 degrees, the drawn hand 1-5 units off the shape; drawn, the hand is rigid on the gun's part.
void holdWeldPoses(const RagdollBodies& r, glm::quat* rot, glm::vec3* pos);
// The stuck blades' shapes (vr_box3d_bladebody.cpp): none as a ragdoll is made (the server's frame adds them,
// box3d::ragdollBlade); each step's write takes off those whose blade came out, went or whose part was cut off.
void createRagdollBlades(RagdollBodies& r);
void updateRagdollBlades(RagdollBodies& r, edict_t* ent);
// Whether `shape` is one of ragdoll `r`'s stuck blades' (it meets the level only; not a part's own surface).
[[nodiscard]] bool isRagdollBlade(const RagdollBodies& r, b3ShapeId shape);
// b3Body_GetClosestPoint of ragdoll `r`'s part `part` without gun and stuck blade shapes (fallstick (5): a hand at the hilt
// is on the blade, not on the part it is in): its distance (metres) from `target` (metres), the point in `closest`.
[[nodiscard]] float partClosestPoint(const RagdollBodies& r, int part, b3Vec3* closest, b3Vec3 target);
// The part a stuck blade's capsule is on whose way in is nearest `wound` (units) within `within` units; -1 if none
// (a hand taking a blade holds the part it is in, as it meets the level).
[[nodiscard]] int bladePartAt(const RagdollBodies& r, const glm::vec3& wound, float within);
// gunclear: whether ragdoll `r` aims its gun as it falls or lies (nobody holding it): the gun then always meets its body.
[[nodiscard]] bool gunClears(const RagdollBodies& r);
// How deep (metres) ragdoll `r`'s gun may go into its own body as it lies and aims (vr_agrunt_ragfire_overlap); else 0.
[[nodiscard]] float gunGive(const RagdollBodies& r);
// ... and its shot graze it (vr_agrunt_ragfire_graze times that: a leg's shape is thicker than the leg, a line isn't seen).
[[nodiscard]] float gunGraze(const RagdollBodies& r);
// Whether ragdoll `r`'s gun shape (catGun) on its part `gunPart` meets its own part `part` (selfMeets): its torso,
// head, legs and upper arms, never a hand or a forearm (the hands on it), nor the upper arm of the arm that holds it
// while that wrist is welded, with vr_knockdown_gun_collide on.
[[nodiscard]] bool gunMeets(const RagdollBodies& r, int part, int gunPart);
// Whether shape `shape` is one of ragdoll `r`'s gun shapes pressed into the level (gunbody easeGunMass: a contact
// point 0.5 units deep, until it leaves the level): its own body's contacts on it yield then (selfTouches).
[[nodiscard]] bool gunPressed(const RagdollBodies& r, b3ShapeId shape);
// Whether ragdoll `r`'s loose piece meets its own part `part` (selfMeets): vr_knockdown_gun_collide's rule (every part
// but the hands and forearms) for a living one holding it, unless it has gun shapes (an armed humanoid's hidden gun).
[[nodiscard]] bool looseMeets(const RagdollBodies& r, int part);
[[nodiscard]] bool hasGuns(const RagdollBodies& r);
// vr_ragdoll_list 1: each of ragdoll `r`'s gun shapes: the part it is on, its wrist's weld, and what presses on it
// now (its own parts by name, anything else as "not its own": each one's push this step and how deep).
void describeGuns(const RagdollBodies& r);
// Its main weapon's gun shape's hand part (-1 none) and, a two-handed one (no left weapon; view::secondGrip's point, a
// Grip hotspot or a front handle), where its second grip is by that shape now (world, metres): the stagger's off hand
// letting go and regripping (ragactive Context::secondGrip). False: none.
[[nodiscard]] bool ragdollSecondGrip(const RagdollBodies& r, int& part, glm::vec3& at);
// The box of the weapon it aims where it is now (world, metres; `half` its half sizes) and its hand's part (-1 none).
[[nodiscard]] int ragdollGunBox(const RagdollBodies& r, glm::vec3& mid, glm::vec3& half, glm::quat& turn);
// Part `part`'s box (metres) without its gun shape: the entity's box round its parts (writeRagdoll).
[[nodiscard]] b3AABB partBox(const RagdollBodies& r, int part);
[[nodiscard]] int    nearestPart(const RagdollBodies& r, const glm::vec3& at, float& distance, bool limbOnly = false);
// The part of `r` a ray from `from` along `dir` (unit) meets first within `range` units and the point (metres); -1 none
// (the physgun's beam; flat Grab's crosshair, vr_ragdoll_aim).
[[nodiscard]] int rayPart(const RagdollBodies& r, const glm::vec3& from, const glm::vec3& dir, float range, b3Vec3& point);
// The part that holds rig `rig`'s loose piece `loose` (a monster's weapon, welded there while it is down or
// staggering), -1 none (vr_box3d_ragdoll.cpp).
[[nodiscard]] int looseHolder(const ragdoll::Rig& rig, int loose);
void              syncRagdollGrabs(float dt);
void              syncPropBlades(float dt);
float holdPropDrag(int num, edict_t* player, int hand, const glm::vec3& target, float force, float lift, float hertz, float letGo);
[[nodiscard]] bool propDragOf(int player, int hand, int& num, glm::vec3& at, glm::quat& turn, float& off);
// Whether player `player` pushes prop or ragdoll `num` with his hands (vr_flat_grab_push): his body's capsule doesn't shove it (preSolve).
[[nodiscard]] bool dragsProp(int player, int num);
// Whether any player has prop `num` by a hand's hold on it (dragged by its surface with H, or on a blade).
[[nodiscard]] bool     propInHands(int num);
[[nodiscard]] float    grabReach(int player, int hand);
[[nodiscard]] unsigned shapeGeneration();

void                                writeProp(edict_t* ent, Slot& s);
[[nodiscard]] b3Quat                rotationOf(edict_t* ent, const Slot& s);
[[nodiscard]] bool                  graced(int player, int num);
bool                                isSmallGib(edict_t* ent);
float                               monsterDropAge(edict_t* ent);
[[nodiscard]] bool                  smallGibSpared(int num);
void                                traceGibContacts();
[[nodiscard]] bool                  bornInside(int a, int b);
void                                noteThrows();
void                                syncHands(float dt);
[[nodiscard]] World::HandBody*      reachOf(b3BodyId body, int player);
void                                syncLegs(edict_t* player, int num, float dt); // vr_box3d_legs.cpp
[[nodiscard]] const World::LegBody* legOf(b3BodyId body, int player);
// Whether the leg passes through `num` now: made around it, or its player just threw it.
[[nodiscard]] bool legSkips(const World::LegBody& leg, int player, int num);
// The players' hand bodies' (the fists' spheres, the reach bodies) touching contacts now (vr_physics_frametime's count).
[[nodiscard]] int reachTouchCount();
// The awake ragdolls' parts' contacts now, added into `out` by kind (ContactSplit; each pair once).
void               ragdollContactSplit(int (&out)[contactSplits]);
[[nodiscard]] bool reachSkips(const World::HandBody& hb, int player, int num);
// Whether hand `hand` (QC's: 0 the off hand, 1 the main) of client `player` holds `num`'s ragdoll in a tug (ragdolltug).
[[nodiscard]] bool     tugHolds(int player, int hand, int num);
[[nodiscard]] float    pushKeep(Slot& s, float pusher, float m, float gain, float dt);
[[nodiscard]] float    reachMass(const World::HandBody& hb);
void                   syncReach(float dt);
void                   feedProp(edict_t* ent, Slot& s);
void                   feedCorpse(edict_t* ent, Slot& s);
void                   writeCorpse(edict_t* ent, Slot& s);
void                   settleCorpses();
void                   keepPendingHulls();
void                   syncEntities(float dt);
[[nodiscard]] edict_t* supportOf(const Slot& s);
// How far under prop `num`'s body the first thing it would land on is (the level, a door, a fixture, another prop), in
// units, up to `reach`; -1: nothing. supportedBelow: something is just under it.
[[nodiscard]] float gapBelow(int num, b3BodyId body, float reach);
[[nodiscard]] bool  supportedBelow(int num, b3BodyId body);
// Whether prop `num`, asleep, hangs in the air (`gap`: units to what it would land on; -1: nothing), and whether it is to
// fall. One is left there: over no floor of the level's mesh (a health box in e4m2 fell out of the world), and a map's
// item over a long drop (e4m5's cells, held at a beam's edge by Quake's wide item box: 157 units up, the way to them).
enum class Hang
{
    No,
    Falls,
    Left
};
[[nodiscard]] Hang hangs(int num, const Slot& s, float& gap);
// Wakes the props resting on `body`, about to go or be moved, that have not been awake since they were made.
void               wakeUntried(b3BodyId body);
void               writeProp(edict_t* ent, Slot& s);
[[nodiscard]] bool reachMeets(b3ShapeId reach, b3ShapeId other);
[[nodiscard]] bool passesGun(int round, int gun);
// The distance between two shapes (metres; 0 overlapping; 1e30 another kind of shape), each shrunk to `core` of its size.
[[nodiscard]] float shapeGap(b3ShapeId a, b3ShapeId b, float core = 1.f);
[[nodiscard]] int   partsOverlapping(const RagdollBodies& r, int& pairs, int& deep);
[[nodiscard]] int   armsInsideChest(const RagdollBodies& r, int& samples);
bool                shouldCollide(b3ShapeId a, b3ShapeId b, void*);
bool                preSolve(b3ShapeId a, b3ShapeId b, b3Pos point, b3Vec3 normal, float separation, void*);
void                syncPortalCopies(float dt);
void                carryRagdolls();
void                carryCorpses();
void                feedPortalCopies();
void                finishPortalCopies();
[[nodiscard]] float pusherMass(b3ShapeId shape);
void                notePushed(int num);
void                limitPushes(float dt);
void                updateSettings();
void                destroyWorld();
void                buildWorld();

void addProfile(b3Profile& a, const b3Profile& b);

// vr_physics_player [onto <number | classname>]: the first player's origin, velocity and ground (FL_ONGROUND,
// .groundentity) and what is under his feet, for tests of standing on props; with onto, first put on top of that
// entity's box (the first of them), still, noclip off; with near, on the floor beside it (see below).
void playerOverProp(edict_t* p); // (below, with the players' shape against props)
void watchInside();
void printVersion(); // Box3D's version line: once, at the first reset/toss/physics frame (the configs read by then)
void startup();      // at startup (box3d::init): Box3D's allocator, the vr_physics_* commands (vr_scenario validate)
// Before each step: the props near the hands' bodies, how they move (limitPushes) and what they rest against (pressHit).
void noteNearHands(float dt);
// preSolve: a hand's body `hand` meeting `prop` (`n` from it to the prop) pressing it into what holds it: noted, no push.
[[nodiscard]] bool pressHit(b3ShapeId hand, b3ShapeId prop, const glm::vec3& n, float separation);
void               notePress(float dt); // after a frame's steps (vr_box3d_hands.cpp)
// `velocity` less what of it goes into what holds `body` (the level, a braced stack: vr_box3d_press_back; push).
[[nodiscard]] glm::vec3 unbraced(b3BodyId body, const glm::vec3& velocity);
[[nodiscard]] glm::vec3 heldPress(int num);  // the press of the hand carrying prop `num`
void                    pressTest_f();       // vr_prop_press_test (vr_box3d_presstest.cpp)
void                    pressTestFrame();    // (its next step, each server frame)
void                    gunDropsTest_f();    // vr_gun_drops_test (vr_box3d_gundropstest.cpp)
void                    gunDropsTestFrame(); // (its next gun, each server frame)
[[nodiscard]] bool      hullExtents(b3BodyId body, glm::vec3& lo, glm::vec3& hi, const glm::vec3* point, float* depth);
void                    waterTest_f();    // vr_box3d_water_test (vr_box3d_watertest.cpp)
void                    waterTestFrame(); // (its next phase, each server frame)
void                    floatTest_f();    // vr_box3d_float_test (vr_box3d_floattest.cpp)
void                    floatTestFrame(); // (its next phase, each server frame)
void                    unsupported_f();  // vr_physics_unsupported (vr_box3d_floattest.cpp)
#ifndef QVR_NO_TESTS
void doorTest_f();      // vr_box3d_door_test (vr_box3d_doortest.cpp)
void doorTestFrame();   // (its next phase, each server frame)
void bodiesTest_f();    // vr_physbugs_bodies_test (vr_box3d_bodiestest.cpp)
void bodiesTestFrame(); // (its case under way, each server frame)
#endif
void                   ledgeStompFrame();     // players' feet on hands holding a ledge (vr_box3d_ledgebreak.cpp)
void                   ledgeBreakTest_f();    // vr_ledgebreak_test (vr_box3d_ledgebreak.cpp)
void                   ledgeBreakTestFrame(); // (its next step, each server frame)
[[nodiscard]] bool     wanted();
[[nodiscard]] b3BodyId toolJointBody(int num);
void                   syncToolJoints();
void syncPropRopes(); // (vr_box3d.cpp: the fuelled guns' tanks held to their guns, the flails' heads to their handles)
// AD support: the death sergeant's flail's heads (vr_box3d_flail.cpp): made and led before the step, their hits after
// each step, dealt (QC VR_Flail_Hit) after the frame's.
void syncFlails(float dt);
void noteFlailHits(const b3ContactEvents& events);
void callFlailHits();
// Ragdolls crushed by brush entities (vr_box3d_crush.cpp; vr_ragdoll_crush): found after the frame's step, dealt (QC
// VR_Crush_Ragdoll) after the frame's other callbacks.
void               noteCrushes(float dt);
void               callCrushes();
void               beforeStanding();
[[nodiscard]] bool solidProp(int num);
void               nudgeWalkedRagdolls(float dt);
void               shoveBumped(float dt);
[[nodiscard]] bool ragBodyBump(int num); // a living ragdoll, which a player's walk meets (vr_box3d_ragbody.cpp)
void               walkIntoRagdolls(float dt);
void               ragBodyTestFrame(float dt); // vr_ragbody_test (vr_box3d_ragbodytest.cpp)
void               ragBodyTest_f();
void               ragBodySoakFrame(float dt); // vr_ragbody_soak (the same file)
void               ragBodySoak_f();
void               ragBodyNearFrame(float dt); // vr_ragbody_near (the same file)
void               ragBodyNear_f();
void               unstickProps();
void               pressStanding(float dt);
void               rideStanding();

// Players against solid props' shapes (vr_box3d_player_shape; archive/ROUND21.md, "Standing on props 3"). Quake met a
// solid prop with the upright box round it (solidBox): a tilted box was taller and wider than drawn (landing on it, the
// player stood in the air over its face; jumping onto it, he met its box's top corner), and walking into a box turned
// 45 degrees stopped him further from its face than from one lying with the grid. Now the player's own box meets the
// prop's drawn box as it is turned, and as a round column (a 16-sided prism: his width across its flats, his box's
// height, flat-bottomed as his box is), so he stops as far from a box's face turned any way as from a wall's (his box's
// half-width). The trace is the column's origin against the Minkowski sum of the prop's box and the column, as Quake
// traces its hulls: the half-spaces of every face normal and edge-pair normal of the two, entered and left along the
// move, stopped DIST_EPSILON short (Quake 3's brush trace).

constexpr int    columnSides  = 16;
constexpr double traceEpsilon = 0.03125; // DIST_EPSILON (world.c): how far short of the surface a trace stops

struct PropShape
{
    glm::dvec3                         centre{0.0}; // the prop's drawn box: its centre, its axes, half its size
    za::Array<glm::dvec3, 3>           axes{};
    glm::dvec3                         half{0.0};
    za::Array<glm::dvec2, columnSides> ring{}; // the player's column round his origin: its corners across ...
    double                             bottom{0.0}, top{0.0}; // ... from his feet to his head
    za::Array<glm::dvec3, 2 * (4 + columnSides / 2 + 3 * (1 + columnSides / 2))> normals{};
    int                                                                          count{0};
};

// Shots and missiles against solid props' shapes (vr_box3d_shot_shape; archive/ROUND21.md, "Missiles meet a turned
// prop's shape"): a shot's or a missile's box (a point, mostly) swept against the prop's drawn box as it is turned, as
// Quake traces a box against a hull: the half-spaces of their Minkowski sum (the prop's 3 axes; with a box, the world's
// 3 and the 9 edge pairs too), exact and cheap (a point: 6 planes).
struct ShotShape
{
    glm::dvec3 centre{
        0.0}; // the prop's drawn box (less the mover's box's offset from its origin): its centre, axes, half its size
    za::Array<glm::dvec3, 3>      axes{};
    glm::dvec3                    half{0.0};
    glm::dvec3                    ext{0.0}; // half the mover's box
    za::Array<glm::dvec3, 2 * 15> normals{};
    int                           count{0};
};
[[nodiscard]] PropShape propShape(edict_t* touch, const Slot& s, const float* mins, const float* maxs);
[[nodiscard]] double    propSupport(const PropShape& p, const glm::dvec3& n);
[[nodiscard]] double    propSupport(const ShotShape& p, const glm::dvec3& n);

// Quake 3's brush trace of the player's origin (or a shot's) from start to end against the sum's half-spaces. False:
// missed.
template <typename Shape>
[[nodiscard]] bool traceProp(const Shape& p, const glm::dvec3& start, const glm::dvec3& end, trace_t& trace)
{
    double     enter = -1.0, leave = 1.0;
    bool       startOut = false, getOut = false;
    glm::dvec3 normal{0.0, 0.0, 1.0};
    double     dist = 0.0;
    for (int k = 0; k < p.count; k++)
    {
        const glm::dvec3& n  = p.normals[static_cast<za::SizeT>(k)];
        const double      h  = propSupport(p, n);
        const double      d1 = glm::dot(n, start) - h, d2 = glm::dot(n, end) - h;
        getOut   = getOut || d2 > 0.0;
        startOut = startOut || d1 > 0.0;
        if (d1 > 0.0 && (d2 >= traceEpsilon || d2 >= d1))
        {
            return false; // (in front of this face all along)
        }
        if (d1 <= 0.0 && d2 <= 0.0)
        {
            continue;
        }
        if (d1 > d2)
        {
            const double f = (d1 - traceEpsilon) / (d1 - d2);
            if (f > enter)
            {
                enter  = f;
                normal = n;
                dist   = h;
            }
        }
        else
        {
            leave = za::min(leave, (d1 + traceEpsilon) / (d1 - d2));
        }
    }
    if (!startOut)
    {
        // Started inside: as Quake's hull trace, the move isn't cut (VR_PropLetsOut may let him out).
        trace.startsolid = true;
        trace.allsolid   = !getOut;
        trace.fraction   = 1.f;
        return true;
    }
    if (enter >= leave || enter <= -1.0)
    {
        return false;
    }
    const double f = za::max(enter, 0.0);
    trace.fraction = static_cast<float>(f);
    for (int k = 0; k < 3; k++)
    {
        trace.endpos[k]       = static_cast<float>(start[k] + f * (end[k] - start[k]));
        trace.plane.normal[k] = static_cast<float>(normal[k]);
    }
    trace.plane.dist = static_cast<float>(dist);
    return true;
}
[[nodiscard]] double columnGap(const PropShape& p, const glm::dvec3& origin);
void                 playerOverProp(edict_t* p);

// vr_physics_inside [1 | 0]: a test's watch on players passing into solid props (archive/ROUND21.md, "Phasing through a
// toppled box"). Each frame, a player's origin inside a solid prop's drawn box grown by his column (where none of his
// moves may go, vr_box3d_player_shape) is counted, and the first frame of each time in is printed.
struct InsideWatch
{
    bool                               on{false};
    int                                frames{0}, inside{0}, times{0}, longest{0};
    double                             deepest{0.0};
    za::Array<int, MAX_SCOREBOARD + 1> in{}, run{}; // (the prop each player is in, 0: none; for how many frames)
};
inline InsideWatch      insideWatch;
void                    watchInside();
void                    pressClimbing();
[[nodiscard]] ShotShape shotShape(const edict_t* touch, const Slot& s, const float* mins, const float* maxs);
} // namespace box3d::detail

using namespace ::box3d::detail;

// What the API part's anonymous namespace shared with other parts (as it was: visible in qvr::box3d).
namespace qvr::box3d
{
namespace detail
{
void ownBox(const Slot& s, glm::vec3& lo, glm::vec3& hi);
[[nodiscard]] bool boxInLevel(const glm::vec3& lo, const glm::vec3& hi, const glm::vec3& at, const glm::quat& rot, float in = 1.f);
} // namespace detail
using namespace detail;
} // namespace qvr::box3d

// The API's functions that one part defines and another calls (not in vr_box3d.hpp).
namespace qvr::box3d
{
bool  canRagdoll(edict_t* ent);
int   nearestProp(int seatIndex);
int   nearestProp(const edict_t* player);
float propMass(edict_t* ent);
bool push(edict_t* ent, const glm::vec3& at, const glm::vec3& velocity, float pusherMass, float restitution, float most);
bool loosenNeck(RagdollBodies& r, edict_t* ent); // (ragdollNeckSnapped's joints; a saved game's snapped neck made so again)
edict_t* spawnClass(const char*      classname,
                    const glm::vec3& origin,
                    const glm::vec3& angles,
                    const char*      model,
                    const char*      key,
                    float            value,
                    bool             probe,
                    float            weaponFlags,
                    const char*      key2,
                    float            value2);
} // namespace qvr::box3d
