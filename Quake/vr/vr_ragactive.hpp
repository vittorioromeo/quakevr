// vr_ragactive.hpp -- active ragdolls (experimental; vr_ragdoll_active; archive/ROUND22.md, "Active ragdolls: core and deaths"):
// a ragdoll's joints driven towards a pose (a powered ragdoll, as PuppetMaster's muscles or Euphoria's), and what a
// dying monster does with them.
//
// The core (later stages build on it: a shove's stagger and get-up, liquids, holds on the world, cut limbs, living hit
// reactions):
// - Each joint is driven towards a target: a ball's Box3D spring to its target rotation (frame B relative to frame A),
//   a hinge's to its target angle, at vr_ragdoll_active_hertz times the square root of its strength (a spring's
//   stiffness goes with the hertz squared: its pull goes with the strength), damped near critically; and its motor (the
//   limp ragdoll's joint friction) turning it at the pose's own speed (the next frame's turn, fed forward), at most its
//   limb's weight's lever times vr_ragdoll_active_torque times its strength: a blow or a hand overpowers it. Strength 0
//   is today's limp joint: its friction, and its stiffness towards how he stood.
// - The target: a clip of the model's frames (Clip: the rig's bone transforms in every pose, vr_ragdoll.cpp), played
//   at its frame rate and blended between frames, each joint's turn in its parent; a limb's Reach (two-bone IK: the
//   lower bone a hinge bent by the distance, the upper turned the least way to point at the goal) blended over it.
// - Strength: one per body channel (legs, torso, arms, head), each a Fade over time; times `base` (a headshot: almost
//   none) and each part's own (a limb a hand holds: none, easing back over half a second once let go of).
// - The pelvis pin: a kinematic anchor following the clip's pelvis (and a stumble's carried motion), a Box3D motor joint
//   pulling the pelvis to it with at most `force` body weights (the hand grabs' pattern), fading.
// - Strength 0 everywhere and the pin gone: the drive stops, the ragdoll is today's limp one.
//
// Deaths (beginDeath; the grunt, enforcer, knight, death knight, ogre and zombie): his ragdoll is made at the first frame
// his death leaves him not solid, driven by his own death animation, the legs fading first, then the torso, the arms
// and the head. Dying on the move, he stumbles (the pin carries his motion on a moment, a leg steps ahead); hit in the
// body or a limb, a free hand goes to the wound and holds it; lying face down, a humanoid may crawl a few seconds on his
// arms before going limp. A headshot or beheading: an almost pure collapse.
//
// Living monsters (the same classes; archive/ROUND22.md, "Active ragdolls: stagger, judo, get-up"):
// - A shove's stagger (beginStagger): held up by its muscles (a share of its weight), its pelvis pinned and carried on
//   along the shove, kept upright (turnWhole: the whole body turned towards its stance), its feet planted and stepping
//   to where its middle comes to rest (capture steps); all as strong as its balance (the knockdown's chance against
//   the roll). Its middle leaning too far over its feet: it falls; steady: Recovered (vr_box3d.cpp hands it back).
// - A fall (beginFall: a stagger gone over, a shove's knockdown, a two-hand throw): its arms brace towards the floor the
//   way it goes, its torso and head keep some tone (a throw's curl; slack where the hands held it), a flinch as it lands.
// - A get-up (beginRise): rolled over if it lies the other way up, pulled into its get-up's first frame where it will
//   stand, then risen through the get-up (pin, muscles, the whole body turned towards the frames' pelvis), held at its
//   last frame for vr_box3d.cpp to hand it back.

#pragma once

#include "q_defs.h"
#include "gl_model.h"
#include "vr_ragdoll.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"

#include <box3d/box3d.h>

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>

namespace qvr::ledges
{
class Map;
}

namespace qvr::ragactive
{

// The body channels a strength is set for (by the bone's name: thigh/shin/foot, pelvis/chest/tail, arm/hand, head/jaw).
enum class Channel : za::U8
{
    Legs,
    Torso,
    Arms,
    Head
};
inline constexpr int  channelCount = 4;
[[nodiscard]] Channel channelOf(const ragdoll::Bone& bone);

// The limbs a Reach moves (each found by its bones' names: upperarm/forearm, arm/hand, thigh/shin; _l and _r).
enum class Limb : za::U8
{
    ArmL,
    ArmR,
    LegL,
    LegR
};
inline constexpr int   limbCount    = 4;
inline constexpr float heldLegRaise = 0.17f; // of its pelvis's height: a hand on a leg gone this far up lifts it
// A ragdoll as the drive sees it (vr_box3d.cpp's RagdollBodies).
struct Parts
{
    const ragdoll::Rig* rig{nullptr};
    const b3BodyId*     body{nullptr}; // [count]: each bone's part (a cut one's: the part it was cut from)
    int                 count{0};
    za::U32             cut{0};   // the bones cut off (bits)
    za::U32             loose{0}; // the bones whose joint is set loose (a snapped neck's): never driven (bits)
    float               k{1.f};   // rest units -> metres (its scale over the world's units a metre)
    float               m2u{1.f}; // the world's units a metre
    glm::quat           turn{1.f, 0.f, 0.f, 0.f}; // its model space -> the world (its yaw when it was made)
    // [count] or null: the drive's forces this frame (N, world: a crawl's pull, a swim's head lift, a lean's pull, a
    // living one's support), kept for the step's later pieces (Box3D clears forces after each: a slow frame's split
    // step gave them only its first piece). drive() adds to it; the caller clears it each frame.
    glm::vec3* force{nullptr};
    glm::vec3* torque{nullptr}; // [count] or null: ... its torques (N m, world: the goals' weight carried), the same way
};

namespace detail
{
void torquePart(const Parts& p, int b, const glm::vec3& t);
void pushPart(const Parts& p, int b, const glm::vec3& f);
} // namespace detail

// A strength over time: `from` until `t0` (s since the drive began), eased (smoothstep) to `to` at `t1`.
struct Fade
{
    float from{1.f}, to{0.f};
    float t0{0.f}, t1{0.f};
};
[[nodiscard]] float fadeAt(const Fade& f, float t);

// The pose the joints are driven towards: the model's frames `first`..`last` played at `fps` from frame position
// `start` (a frame and a share of the next) at time `t0` (held at `start` until then), held at `last`. first > last: played
// backwards (a death backwards: a get-up). first < 0: none (each joint holds its own turn; only the reaches move limbs).
struct Clip
{
    int    first{-1}, last{-1};
    float  start{0.f};
    double t0{0.0};
    float  fps{10.f};
};

// A limb reaching for a point (world, metres), blended over the clip's pose by `weight` (0..1); its bones' strength at
// least `strength` while it does.
struct Reach
{
    glm::vec3 goal{0.f};
    float     weight{0.f};
    float     strength{0.f};
    // The point on its lower bone taken to the goal (rest units, the bone's axes), set: not its end (a gun's second
    // grip on the forearm, stancefix's regrip).
    glm::vec3 end{0.f};
    bool      endSet{false};
};

// A monster losing limbs as he dies (cutReaction; vr_ragactive.cpp, "Dismemberment"; vr_ragdoll_active_dismember): his
// free hand to the stump, a writhe; on one leg a balance beat before he falls; with no legs a crawl on his arms.
struct Dismember
{
    bool    on{false};
    za::U32 lost{0};       // the limbs lost (bits of Limb)
    int     liveFrame{-1}; // the frame he stood in, killed by the cut (his ragdoll made then): the balance beat's pose
    za::U32 seed{0};
    // The stump a hand holds: the part it is on, its end there (rest units) and outward; the hand (Limb) and when.
    int       stumpPart{-1};
    glm::vec3 stumpAt{0.f}, stumpOut{0.f};
    int       holdArm{-1};
    float     holdFrom{0.f}, holdUntil{0.f}; // s since the drive began (then let go over 0.8 s)
    bool      face{false}; // the hand on the cut face (stumpAt the joint, stumpOut along the lost limb), else its side
    float     curl{0.f};   // rad: his torso curled towards a stump past his reach this frame
    bool      curling{false};
    // Blood on the holding hand (vr_box3d.cpp sends it as a wound there): marks due, the last one's time (s, -1 none).
    int   bloodDue{0}, bloodMarks{0};
    float bloodAt{-1.f};
    // The writhe (s since the drive began): the torso and legs stirring a little, eased in and out; each joint's turn
    // this frame (rad/s, its parent's rest space: fed forward to its motor, which would hold it still).
    float                                   writheFrom{-1.f}, writheUntil{-1.f};
    za::Array<glm::vec3, ragdoll::maxBones> spin{};
    bool                                    pitch{false}; // no legs, killed standing: pitched forward at the next drive
    // The balance beat on one leg: the leg left, the way to the side lost (level, world), his line from that foot to
    // his pelvis at the start (unit), the pin's anchor's origin then, where that foot is held (world, metres); until
    // when at most, and when it broke (his lean from that line past Balance Lean, or the time up) or -1.
    int       standLeg{-1};
    glm::vec3 lostSide{0.f}, line0{0.f}, origin0{0.f};
    glm::vec3 plant{0.f};
    float     balanceUntil{-1.f}, brokeAt{-1.f};
    // A hop on the leg left (leaning past hopLean: the foot lifted and put down under his pelvis): when it began (s, -1
    // none), from and to (world, metres), how many.
    float                         hopFrom{-1.f};
    glm::vec3                     hopA{0.f}, hopB{0.f};
    int                           hops{0};
    Clip                          deathClip;   // his death animation, played once the beat breaks
    za::Array<Fade, channelCount> deathFade{}; // and its strengths (shifted to the break)
    // The traces: the hand from the stump (units), his lean (deg).
    float handGap{-1.f}, lean{0.f};
};

// The pelvis pin: `force` body weights at most (0: none), `offset` (world, metres) added to the clip's pelvis.
struct Pin
{
    b3BodyId  anchor{b3_nullBodyId};
    b3JointId joint{b3_nullJointId};
    float     force{0.f};
    Fade      fade{0.f, 0.f, 0.f, 0.f};
    float     hertz{4.f};
    float     turnHertz{-1.f};  // its turn's (-1: hertz)
    float     turnShare{0.25f}; // its turn's torque at most: this times its force's (N m per N)
};

// ---- What is round him (vr_ragdoll_active_env; vr_ragactive.cpp, "Environment"; archive/ROUND22.md, "Active ragdolls:
// environment") ----
// A dying body senses what is round it (a few rays from the chest every few frames: along its fall, behind it, to its
// sides; the ledges near its hands), each hand picks a goal, and acts on it (Overgrowth's and Euphoria's sense, goal,
// act):
// - Catch: a surface he falls onto soon within reach (the floor ahead, a wall, a crate): the arms out to it, landing
//   with a strength that gives (a capped push: never held).
// - Lean: a wall within reach behind or beside his chest as he dies (or one the kill throws him into, even up off the
//   floor): a hand on it (9 in 10; his back to it: out beside him, lower, sometimes both hands), held by a capped
//   hand-to-world joint that slides down as he weakens, the knees buckling, the pelvis drawn weakly to the wall, his
//   sinking held to a slide down it while his chest is against it (vr_ragdoll_active_env_slide): he slumps down it.
//   Not when blown away from it. The hand lets go on its load, its timer, a hit, at the floor.
// - Ledge: falling past a lip (vr_ledges) near a hand: it grabs the lip (the same joint, at the hold), hangs a moment,
//   drops on its timer, its load or a hit.
// - Curl: tumbling with nothing to catch: the arms in to the chest, the knees up.
// A loose prop (a crate) is braced against, never held.
enum class Grip : za::U8
{
    None,
    Catch, // reaching for a surface he falls onto, then pushing off it (giving)
    Brace, // a hand on a loose prop (no joint)
    Lean,  // a hand on a wall, held, sliding down
    Ledge, // a hand on a lip, hanging
    Curl,  // the arms in (tumbling)
    Grab // a hand on another monster near it as it falls (standing, or its ragdoll), held a moment (vr_ragdoll_active_grab)
};

struct EnvHand
{
    Grip      mode{Grip::None};
    glm::vec3 goal{0.f};   // world, metres: where the hand goes (on the surface)
    glm::vec3 normal{0.f}; // out of that surface
    float     weight{0.f}; // the reach now (eased towards `want`)
    float     want{0.f};
    float     strength{0.f};
    double    since{0.0};    // when this mode began
    double    touched{-1.0}; // when the hand reached the surface (-1: not yet)
    // Its hold (Lean, Ledge): a capped motor joint from the world's (or a mover's) body to the hand.
    b3JointId joint{b3_nullJointId};
    b3BodyId  on{b3_nullBodyId};
    double    holdUntil{0.0};
    float     load{0.f};       // N: the hold's force, the last frame
    float     cap{0.f};        // N: its most
    double    overSince{-1.0}; // its load at the cap since (slipping)
    float     slid{0.f};       // metres the hold slid down
    float     gap{0.f};      // metres: a Ledge's hand from its hold at the grab, the least since (its hold pulls it in)
    bool      struck{false}; // hit since the last frame (struck())
    // ledgebreak: a Ledge hand struck (struck()): the hit's way (world, level or not; zero: none), and no lip grabbed
    // by this hand again before noGrabUntil (vr_ragdoll_active_ledge_hit_cooldown).
    glm::vec3 hitWay{0.f};
    double    noGrabUntil{-1.0};
    // A Grab's: its point on the other's body (that body's space, metres), its entity.
    glm::vec3 local{0.f};
    int       other{0};
};

// One probe ray (the debug overlay): from, to (where it stopped), whether it met something.
struct EnvProbe
{
    glm::vec3 from{0.f}, to{0.f};
    bool      hit{false};
};

struct Env
{
    bool                  started{false}; // looked at once (its first drive)
    bool                  on{false};      // this death senses (vr_ragdoll_active_env, not a collapse)
    za::U32               seed{0};
    za::U8                reached{0}; // the limbs whose reach it set the last frame (bits: Limb)
    int                   frame{0};   // frames since it began (the probes run every few)
    za::Array<EnvHand, 2> hand{};
    float                 baseAt{1.f}; // the State's base when it began: a blast since (weaken) lets go
    // Lean: the wall, when, and whether he leaned this death.
    bool      lean{false};
    double    leanFrom{-1.0};
    glm::vec3 wallAt{0.f}, wallN{0.f};
    bool      leaned{false};
    float floorAt{0.f}; // metres: the floor under his pelvis as it began (floorSet): one he was thrown up off, not left
    bool  floorSet{false};
    float curl{0.f};                       // the curl's weight now
    double                 nextCatch{0.0}; // no new catch before this (one landing at a time)
    bool                   hung{false};    // a hand grabbed a ledge this death (once)
    za::Array<EnvProbe, 4> probe{};
    int                    probes{0};
    // The tests: catches, holds made and let go.
    int catches{0}, holds{0};
    // A living one's (a knockdown's fall past a lip: Climb): its hands' holds and the climb alone (no catch, lean, curl).
    bool living{false};
    int  grabs{0};   // others grabbed falling (vr_ragdoll_active_grab; the tests)
    int  knocked{0}; // ledgebreak: hands knocked off a ledge's lip by a hit (the tests)
};

// A living knockdown's ledge (vr_ragdoll_active_pullup; vr_ragactive.cpp, "Climbs"): falling past a lip near a hand (a
// fall's, or a body dropped or toppled off a lip), it grabs it (the env's Ledge holds), hangs a moment, then (by the
// chance) pulls itself up: its pelvis pinned and carried up under the lip, over it and in onto the top (its muscles
// holding its weight, its arms giving), its hands holding until it goes in, its legs reaching up; else it drops after
// its hang as a death's. Lying on the top it is a knockdown again (its get-up later, as any).
enum class ClimbPhase : za::U8
{
    Hang, // holding on (pulled up from pullFrom, if it pulls)
    Pull, // its pelvis carried up under the lip (its chest over the top)
    Over, // up over the lip, then in onto the top
    Done  // pulled up (or dropped): its strength easing off
};
struct Climb
{
    bool       on{false};
    ClimbPhase phase{ClimbPhase::Hang};
    bool       pulls{false};  // the chance said it pulls itself up (else it drops after its hang)
    double     since0{0.0};   // when it grabbed
    double     since{0.0};    // this phase's start
    double     pullFrom{0.0}; // when it begins to pull (hanging until then)
    glm::vec3  lip{0.f};      // world, metres: the lip between its hands
    // World, metres: a point on the ledge's edge (where its hands reached for, as it grabbed). `lip` follows its holds,
    // which take the lip where the hand was: up to half an arm in or out from the edge.
    glm::vec3 edge{0.f};
    glm::vec3 out{0.f};  // level: off the ledge, over the drop
    glm::vec3 from{0.f}; // its pelvis (its body's origin) when this phase began
    // Its pelvis's pin (pulling: drive() puts the pin's anchor here, turned from rot0, its turn as it pulled, towards
    // tilt x its stand frame's facing the wall by turnBlend).
    bool      pinned{false};
    glm::vec3 pinAt{0.f};
    glm::quat rot0{1.f, 0.f, 0.f, 0.f}, tilt{1.f, 0.f, 0.f, 0.f};
    float     turnBlend{0.f};
    float     top{0.f}; // m: the top's height (the lip's)
    float  torso{0.f};  // m: its pelvis to its chest as it began to pull (Pull's chest goal kept that far over its way)
    bool   released{false}; // Over: its hands let go (its pelvis over the top), going in since since2
    double since2{0.0};
    float  prog{0.f}, prog2{0.f}; // the way of this phase (Over: up over the lip, then in) done, 0..1
    double reachAgain{0.0}; // holding by one hand: the other reaches for the lip again then (climbRetries times: retries)
    int retries{0};
    // Its catch (Hang): from its first hold (caughtAt) its muscles take its fall (catchFrame), until caught; the most
    // they took (body weights) and its fall at its first hold (m/s).
    double caughtAt{-1.0};
    bool   caught{false};
    float  catchMost{0.f}, catchFall{0.f};
    // The tests: its chest over the top at most (m), why it ended; its feet's travel against its pelvis while it hung
    // and pulled (m: its struggle's kicks, vr_ragdoll_active_hang_kick).
    float                   rose{-1e30f};
    const char*             ended{nullptr};
    float                   kick{0.f};
    za::Array<glm::vec3, 2> footRel{};
    bool                    footSeen{false};
};

// What a death does (beginDeath; vr_ragactive.cpp, "Deaths").
struct Death
{
    bool  on{false};
    bool  collapse{false}; // a headshot, beheaded: almost no strength
    float length{1.f};     // s: his death animation from the frame he went limp in
    // Stumble: dying on the move (his own motion, level, m/s).
    bool      stumble{false};
    glm::vec3 walk{0.f};
    int       stepLeg{-1};                // Limb: the leg that steps
    glm::vec3 stepFrom{0.f}, stepTo{0.f}; // its foot's way (world, metres)
    // Holding his wound: the part hit, the point (its body's space, metres) and outward there; the hand that holds it.
    int       woundPart{-1};
    glm::vec3 woundAt{0.f}, woundOut{0.f};
    int       woundArm{-1}; // Limb
    // Crawling: chosen when he died (its chance), begun once he lies face down after his death; its way (level, world),
    // the arm reaching now and where its hand was put down.
    bool      crawl{false};
    double    crawlFrom{-1.0}, crawlUntil{-1.0};
    glm::vec3 crawlDir{0.f};
    int       crawlArm{-1};
    double    strokeFrom{0.0};
    glm::vec3 planted{0.f};
    bool      pulling{false};
    float     crawled{0.f}; // metres its pelvis went while crawling (tests)
    // Rolling onto his front first (on his back or side): since when, about which level axis, which way.
    double    rollFrom{-1.0};
    glm::vec3 rollAxis{0.f};
    float     rollSign{1.f};
    glm::vec3 crawlStart{0.f};
    // On his back instead (vr_ragdoll_active_crawl_back 1): no roll onto his front; a dying cockroach's flail, his
    // limbs pawing the air and his body rocking, weakening, from `flailFrom` until `flailUntil`, then limp.
    double flailFrom{-1.0}, flailUntil{-1.0};
    float  flailVigour{1.f}; // its rocking times this (a burning one's roll on the floor: more)
    // A procedural death (deathproc; vr_ragactive_death.cpp): no baked animation (his first death frame held), reeling
    // from the killing blow: `blow` its kind, `force` its strength (0.3 a nail's .. 1 a point-blank super shotgun's),
    // the way it drove him (level); `stepsLeft` more stumbling steps after this one (begun at `stepAt` s, each
    // `stepDur`); the pin's carry eased over `carryTau` s; a second hand on the wound (a light blow's).
    bool      proc{false};
    za::U8    blow{0}; // DeathBlow
    float     force{0.f};
    bool      limp{false}; // blown away by a blast: his arms and legs flail, nothing else (no reaching, no wound held)
    glm::vec3 blowDir{1.f, 0.f, 0.f};
    int       stepsLeft{0};
    float     stepAt{0.f}, stepDur{0.32f}, carryTau{0.4f};
    int       woundArm2{-1};
    int       steps{0}; // steps taken (tests)
    // Airborne (from a height, blown up): its limbs flailing since `airFrom` (-1: not now); the most it flailed (tests).
    double airFrom{-1.0};
    float  airMost{0.f};
    // Twitching once settled: spasms left, the next's time, how many done, the first's strength.
    int    twitchLeft{0};
    double twitchNext{-1.0};
    int    twitched{0};
    float  twitchK{0.f};
    // Burning (Fire) or poisoned (Poison) to death: since when its struggle runs, and its strength.
    double sufferFrom{-1.0}, sufferUntil{-1.0};
    float  sufferK{0.f};
    double convulseNext{-1.0};
    int    convulsed{0};
    // A dying stagger (deaths2; vr_ragdoll_active_proc_stagger): his steps a stagger's (beginStagger, the balance
    // steps: the stagger's Stagger::dying) until he gives way (`gaveAt`, -1 not yet: staggerDies), his arms flailing
    // (`flailArmsUntil` past it); then his death's first frame (`clipFrame`) held, his legs giving over `collapseTime` s.
    bool   staggered{false};
    double gaveAt{-1.0};
    int    clipFrame{0};
    float  collapseTime{1.f};
    double flailArmsUntil{-1.0};
    float  giveSupport{0.f}; // the stagger's support as he gave way: eased off over his collapse, through his feet
    // Its feet (deaths2's floating measure, the first 4 s): each foot's end over the floor as he died (m: its sole), the
    // time his pelvis stood upright (over uprightLegs leg lengths) and of that with both feet off the floor (footGap).
    za::Array<float, 2> sole{};
    bool                soleSet{false};
    float               uprightTime{0.f}, floatTime{0.f};
    za::Array<float, 2> gapNow{};        // m: each foot over the floor past its sole, this frame (the deathproc line)
    float               upNow{0.f};      // his pelvis over the floor this frame, a share of its height as he died
    float               up0{0.f};        // m: that height
    bool                footLine{false}; // (its vr_debug_ragdoll line printed)
};

// The killing blow's kind for a procedural death (DeathInfo::blow; combat.cpp VR_Ragdoll_NoteDeathBlow's kinds grouped).
enum class DeathBlow : za::U8
{
    Unknown,
    Light, // nails, lightning, other small hits
    Shot,  // shotgun pellets
    Blast, // an explosion
    Blunt, // fists, clubs, props, a bash
    Blade, // a blade, the chainsaw
    Fire,  // a burn's ticks, a flame
    Poison,
    World // a fall, lava, drowning
};
[[nodiscard]] DeathBlow   deathBlowOf(int qcKind);
[[nodiscard]] const char* deathBlowName(DeathBlow b);

// Liquids (vr_ragdoll_active_liquids; vr_ragactive.cpp, "Liquids"; archive/ROUND22.md, "Active ragdolls: liquids"): a
// dying body in water (dying in it, drowned, or falling in within liquidWindow of its death) paddles and kicks, its
// head kept up, weakening as it drowns; in lava or slime it flails, short and violent; then limp. Once per death.
enum class Liquid : za::U8
{
    None,
    Water,
    Slime,
    Lava,
    Air // no liquid: a living one lifted off its feet flails (beginFlail; a lava flail's thrash)
};
struct Swim
{
    Liquid  liquid{Liquid::None}; // what it is in (None: not swimming)
    double  from{-1.0};           // when it began (-1: not yet; it never begins twice)
    float   length{0.f};          // s: its strokes last
    double  outSince{-1.0};       // out of every liquid since (it stops after half a second)
    za::U32 seed{0};
    float   phase{0.f};    // rad: the strokes' (advanced slower as it weakens)
    float   headLift{0.f}; // N: the last frame's lift on the head (the traces)
    // A living knockdown's (beginLivingSwim): it keeps its strength and its head up, and paddles towards `goal` (world,
    // metres: where it can stand, vr_box3d.cpp's standSpot) when it has one; a dying one's strokes push it ahead.
    bool      living{false};
    bool      hasGoal{false};
    glm::vec3 goal{0.f};
    float     thrust{0.f}; // N: the last frame's push along its way (the traces)
    // A drowning one's struggle (vr_ragdoll_active_drown; vr_box3d.cpp ragdollDrowning): its strokes frantic (quicker,
    // harder) by this share at first, easing to its usual over panicTime from panicFrom (its first frame with it).
    float  panic{0.f};
    double panicFrom{-1.0};
};

// A living monster's stagger from a shove (beginStagger; vr_ragactive.cpp, "Staggers"), how it ends.
enum class Outcome : za::U8
{
    Going,     // still staggering
    Recovered, // back on its feet: ready to be the animated monster again (vr_box3d.cpp hands it back)
    Fell       // it went over: a fall now (a knockdown)
};

struct Stagger
{
    bool      on{false};
    Outcome   outcome{Outcome::Going};
    double    decided{-1.0};      // when it recovered or fell
    glm::vec3 dir{1.f, 0.f, 0.f}; // level: the shove's way
    float     travel{0.f};        // metres the pin carries its pelvis along dir
    float     time{0.4f};         // s over which (slowing to none)
    float from{0.f}; // s (its drive's clock, as `time`): its carry's start (struck again staggering: anew there, restagger)
    float     balance{0.5f}; // 0 about to fall .. 1 steady
    float     height{1.f};   // m: its pelvis over its feet as it stood
    glm::vec3 pelvis0{0.f};  // its pelvis then (world, metres)
    glm::vec3 lift{0.f};     // its pin's anchor from the stand frame's pelvis to where its pelvis was (metres)
    glm::vec3 led{0.f};      // ... and from there, where a blade in it has led it (metres; level)
    float     walked{0.f};   // m a player's walk has moved it since a step was last forgiven for it (box3d walkBack)
    float     ledGive{0.f};  // this step: 1/s, how readily its stance gives way to a hold by a blade (0: none holds it)
    float     lean{0.f}, leanMost{0.f}; // deg: its middle over its feet now, at most
    float leanOwn{-1.f};  // deg: as its stagger began (its stance's own: an armed grunt's hunch reads 15); < 0 not yet
    float hunch{0.f};     // StaggerInfo::hunch's tangent (0: an upright body)
    float over{-1.f};     // s after the drive began: leaning past its limit since (-1: not)
    float farSince{-1.f}; // ... past twice it since
    float sag{1.f};       // its pelvis's height over the floor now over `overFloor`, as it stood (its lowest)
    float overFloor{0.f}; // m (0: not yet measured)
    float noFloor{-1.f};  // s after the drive began: no floor under its pelvis since (-1: there is)
    // Its feet: each leg's place on the floor (planted), its stance (the foot from the pelvis, level), a step's way.
    za::Array<glm::vec3, 2> planted{}, stance{};
    za::Array<glm::vec3, 2> footAt{};    // where each foot was put down (its planted reach: staggerPlant)
    int                     stepLeg{-1}; // Limb
    int                     lastLeg{-1}; // the last step's (its feet in turn)
    double                  stepFrom{0.0};
    float                   stepTime{0.22f}; // s: this step's
    glm::vec3               stepA{0.f}, stepB{0.f};
    bool stepAnew{false}; // struck again mid-step (restagger): that step sized anew for its new speed, next frame
    int  steps{0};
    int  stepsMost{4}; // its backpedal's steps at most (vr_ragdoll_active_stagger_steps)
    // (foeshove4) Held by a limb in its place: the steps forgotten since (staggerHeldStepBack) and when the last
    // was (its drive's clock, < 0 not yet).
    int   stepsBack{0};
    float stepBackAt{-1.f};
    int   giveAfter{-1};   // its balance lost (below 0.5): it gives way after this many steps (-1: it means to recover)
    float recoverAt{-1.f}; // s: recovered then, however it stands (a parry's stagger: its time); -1 by its own steadiness
    bool sure{false};      // never goes over by itself (a parry's on level ground): only no room to stand takes it down
    // A limb grab's (raggrab; vr_foegrab_ragdoll; box3d ragdollLimbGrab): a player's hand took it by a limb, standing.
    // While a hand holds it (`heldUntil`, renewed each frame by ragdollLimbHeld) its stance follows the hold (ledGive)
    // and it never recovers; it may still go over. Its hands' hold (N, Hz): a second hand's too (grabRagdoll).
    bool   grabbed{false};
    double heldUntil{-1.0};
    float  grabForce{0.f}, grabHertz{0.f};
    float  heldLean{1.f};     // held, it goes over at its lean limit times this (a pull unbalances it sooner)
    int    heldLegs{0};       // held by a limb: bit `leg` set, a hand holds that leg (its foot not anchored)
    int    heldLegsUp{0};     // ... and that hand has gone up from where it took it (it lifts the leg: foeshove5)
    float  footUpSince{-1.f}; // s (its drive's clock): held, one foot lifted off the floor by the hold since (-1 not)
    // Arm suppression survives release briefly. Each live grab owns its motion history.
    za::Array<double, 2> armHeldAt{-1.0, -1.0};
    float                handSpeed{0.f};
    glm::vec3            handVel{0.f};     // m/s: the holding hands' evened motion, their mean
    bool                 heldTorso{false}; // held by both hands at its torso: no foot anchored (lifted)
    bool  yanked{false}; // held: a leg yanked, or pulled firmly by any part (foeshove4), off its feet: it goes over
    float pinFree{-1.f}; // its pin's force before a hold eased it (body weights; < 0 not eased)
    // (foeshove s0) Held, how much firmer than a grunt it stands (1: as one; a heavy group's more, ragdollLimbHeld):
    // its pin that much stiffer against the hand, a lifted foot that much longer before it has lost its footing, and
    // from staggerFirmFeet on the foot of a held leg stays planted.
    float heldFirm{1.f};
    // (foeshove3) Held, its steps go after its body's sway this share of a free body's (the hand takes its
    // momentum: vr_foegrab_raggrab_reach, ragdollLimbHeld).
    float heldReach{1.f};
    bool  heldPulled{false};  // a hand has led it off its place (ragdollLimbHeld's `pulled`): heldReach 1 from then
    float pinHertzFree{-1.f}; // its pin's rate before a hold stiffened it (Hz; < 0 not stiffened)
    // (foeshove2) Held, it shoves its holder off (vr_foegrab.cpp shoveOffStep; box3d ragdollLimbShove, renewed each
    // frame: `shoveUntil`): its two hands from a guard before its chest by `shoveHand` (arm 0 the left, 1 the right: x
    // towards `shoveAt`, the holder, level; y to its left; z up; metres, or shares of that arm's length: shoveByArm),
    // blended over its wheeling by shoveWeight, and its upright turned by the push's yaw and pitch (shoveTurn, set by
    // staggerArms): the Shove pose keys' hand paths and torso played on the ragdoll's muscles.
    double                  shoveUntil{-1.0};
    glm::vec3               shoveAt{0.f}; // m, world
    za::Array<glm::vec3, 2> shoveHand{};
    bool                    shoveByArm{false};
    float                   shoveYaw{0.f}, shovePitch{0.f}; // rad: to its left, forward
    float                   shoveWeight{0.f}, shoveStrength{1.f};
    glm::quat               shoveTurn{1.f, 0.f, 0.f, 0.f};
    // (foeshove5) Its whole body with the push: its pelvis's pin moved by shoveOffset (m, world: shoveLunge along the
    // push, shoveSink down, shares of `height`, by shoveWeight; eased back to none once the shove is over:
    // staggerArms). shoveOn, shoveBegan, shoveFrom: the shove going, its start (the stagger's clock) and where its
    // pelvis was then (the debug line's).
    float     shoveLunge{0.f}, shoveSink{0.f};
    glm::vec3 shoveOffset{0.f};
    bool      shoveOn{false};
    float     shoveBegan{0.f};
    glm::vec3 shoveFrom{0.f};
    float     pace{1.f};    // its StaggerInfo's (an elite's): its settle time divided by it too
    bool      ledge{false}; // a backpedal over a ledge (ragdollBackpedal): gone over, it is carried on past the lip
    float stopShare{-1.f}; // a wall stopped its carry: its pin's anchor goes no further than this share of travel (-1 none)
    // A dying one's (deaths2: Death::staggered): beaten, it gives way into its death (staggerDies) after giveAfter steps,
    // by `dieBy` (s, its drive's clock) at the latest, never recovers; its arms are its death's (no wheeling, no goals).
    bool  dying{false};
    float dieBy{-1.f};
    // A tug-of-war over its weapon (box3d ragdollTug; QC vr_armedgrunt_play.qc): standing its ground, the arm `tugArm`
    // (Limb; -1 none) pulling its hand (a player's hand holds its weapon) in before its chest at `tugStrength` (a
    // reach's strength, 0..3), the other hand reaching for it too.
    bool  tug{false};
    int   tugArm{-1};
    float tugStrength{1.f};
    // Its body in the tug (staggerTugSway, staggerArms; vr_agrunt_tug_sway, vr_agrunt_tug_flail): the pull's share of
    // what breaks its grip and its way (level, from it towards the holding hand; box3d ragdollTug what 10, each tug
    // frame), that share eased, and the tug's own share eased in (and out as it ends: its torso's lean; tugEase).
    float     tugPull{0.f};
    glm::vec3 tugWay{1.f, 0.f, 0.f};
    float     tugPullEased{0.f};
    float     tugMix{0.f};
    glm::quat tugTurn{1.f, 0.f, 0.f, 0.f}; // its upright turned by it (world): leant back, its holding shoulder back
    // Its walk measured (vr_knockdown_debug's "gait:" line as it recovers or falls; the ragtool's checks): its knees'
    // bend (deg, least and most), each step's foot lift (m, its highest over where it rose and landed), the steps' level
    // length, the planted feet's slide (the glide), its hands' reach about its shoulders (each arm's box of them).
    float                   kneeLo{1e9f}, kneeHi{-1e9f}, kneeSum{0.f}; // (from its bend as the stagger began)
    int                     kneeFrames{0}, handFrames{0};
    za::Array<float, 2>     knee0{};
    za::Array<glm::vec3, 2> handSum{}, handSq{};
    float                   stepLift{0.f}, liftSum{0.f}, liftMost{0.f}, strideSum{0.f}, glide{0.f};
    za::Array<glm::vec3, 2> footWas{};
    bool                    measured{false};
    // Its balance (staggerbal, RAGDOLL_GOALS.md "Stagger balance"): each planted leg's reach worked from where its hip
    // should be (its hip as high over that foot as it stood, less its crouch: hipAt, hipSet), so a sagging hip is
    // pushed back up by its legs rather than followed; each hip's height over its foot as it stood (hipOver); each
    // foot's end over the floor as it stood (sole: its steps put it down that high over the floor where they land); its
    // lower foot as it stood (feetZ0) and the floor's rise under its lower planted foot since, eased (rise: its pin
    // follows the floor).
    za::Array<glm::vec3, 2> hipAt{};
    za::Array<bool, 2>      hipSet{};
    za::Array<float, 2>     hipOver{}, sole{};
    float                   feetZ0{0.f}, rise{0.f};
    float                   drop{0.f};     // m, eased: its pin let down so its best-placed planted leg reaches its foot
    float                   unsteady{0.f}; // 0..1 eased: how far from steady (its balance goals' share)
    // ... its planted foot's gap over the floor (m, less its sole; the lower planted foot's, each frame of its
    // stagger): the gait line's "gap" (mean, most), the floating check.
    float gapSum{0.f}, gapMost{0.f};
    int   gapFrames{0};
    // Its feet apart aside of its way as each step lands, and as it stood (m; the gait line's width: Step Width).
    float widthSum{0.f}, widthMost{0.f}, width0{0.f};
    int   widthN{0};
    // Its feet's spread (stancefix, his VR note 2026-12-04: "their legs still get way too far apart [...] doing the
    // splits"): its shoulders' width as it stood (m, its rig's), the most its feet may be apart (level, m:
    // vr_ragdoll_active_stagger_spread shoulders; 0 no limit), and the most they were apart, every frame of its stagger
    // (the gait line's "spread").
    float shoulders{0.f}, spreadMost{0.f}, spreadSeen{0.f},
        spread0{0.f}; // (spreadSeen: from its first step on; spread0: as it stood)
    // A two-handed gun's off hand (Context::secondGrip; vr_ragdoll_active_stagger_regrip): on its second grip
    // (gripHeld) until the stagger flails it off, back on it once steady: when it let go and came back (s into the
    // stagger; -1 not), and its hand's distance to the grip while back on it (m; the gait line's "grip").
    bool      gripSeen{false}, gripHeld{true};
    float     gripOff{-1.f}, gripBack{-1.f};
    float     gripErrSum{0.f}, gripErrLast{0.f}, gripReach{0.f};
    int       gripFrames{0};
    glm::vec3 gripShift{0.f}; // its gun hand's place eased over by where its grip fell short (m; staggerBalance)
    // Where it brings its gun hand's end and its second grip to regrip (staggerGripPlace: from its gun shoulder, m:
    // ahead, across to its off shoulder, up), picked as it goes back for the grip (gripPlaced).
    bool gripPlaced{false};
    bool gripRepicked{false}; // its place picked again, its hand still far off the grip as it would recover (stancefix)
    float readyAt{-1.f}; // s into the stagger it was first ready to recover (its regrip may hold it: staggerGripWait)
    glm::vec3 gripHand0{0.f}, gripAt0{0.f};
};

// A fall (beginFall: a stagger gone over, a shove's knockdown, a throw; vr_ragactive.cpp, "Falls"): the arms braced
// towards the floor the way it goes, the torso and head keeping some tone (a curl), the legs giving; landed, a flinch,
// then limp.
struct Fall
{
    bool                    on{false};
    float                   since{0.f};         // s after the drive began
    glm::vec3               dir{1.f, 0.f, 0.f}; // level: its way (the shove's, the throw's)
    float                   landed{-1.f};       // s after the drive began (-1: not yet)
    za::Array<bool, 2>      put{};              // each arm's hand put down
    za::Array<glm::vec3, 2> hand{};             // where
    float                   height{1.f};        // m: its chest over the floor as it began
    // Sent flying (launchFall: shoved or kicked rising, over a ledge; ragflail): its limbs flail while it flies, the
    // launch's `launched` (0..1) at once, fading over its first moments, and more the longer it is airborne (`air`: s
    // off the floor so far, its lowest part over it); its arms brace only when about to land head or arms first.
    float launched{0.f};
    float air{0.f};
    float flail{0.f};     // the flail's strength last frame (0..1.5)
    bool  bracing{false}; // its arms braced for a landing (not flailing)
    float dropMost{0.f};  // m: its lowest part's most height over the floor below (the trace's "fell")
    float limbPath{0.f};  // m: its hands' and feet's path about its pelvis while flailing (the trace's "limbs")
    za::Array<glm::vec3, 4> limbWas{}; // each limb's end about its pelvis last frame
    bool                    limbSeen{false};
    float                   flailMost{0.f};
    float spinMost{0.f}, spinSum{0.f}; // rad/s: its torso's turn until it landed (the most, the sum over spinN frames)
    int   spinN{0};
};

// How one lying the other way up from its get-up rolls over first (ogreup).
enum class RollOver : za::U8
{
    Farthest, // over its farthest part, an outflung arm too, only from 20 degrees past its side on
    Trunk,    // over its trunk's edge, from its side on (rollFrom)
    TrunkLine // ... and about its trunk's own line as it lies, not made level: propped up on an arm or its knees, its
              // chest swung under it and its hips and legs went over its head
};

// A knocked-down monster getting up (beginRise; vr_ragactive.cpp, "Get-ups"): its body pulled into its get-up's first
// frame where it will stand, then the get-up played by it, risen by its pelvis's pin; done at its last frame (held),
// for vr_box3d.cpp to hand it back to the animated monster.
struct Rise
{
    bool     on{false};
    RollOver rolls{RollOver::Farthest}; // (RiseInfo's)
    bool     compact{false};            // finish a short authored sequence in the usual rise time
    // Lying the other way up from its first frame (on its back, the frame on its front): it rolls over first, until
    // then, about a level axis (its spine's), that way; its front as the frame has it.
    double    rollUntil{0.0};
    glm::vec3 rollAxis{0.f}, front{0.f};
    float     rollSign{1.f};
    double    end{0.0};    // the clip's end (then held)
    double    polled{0.0}; // the QC's last ask (it stops asking: hit meanwhile, it lapses)
    bool      done{false};
    float     error{0.f}; // m: its pelvis from the clip's now
    float     errorMost{0.f};
    // Its body's level travel (the debug's "risen" line): its mass centre where it lay as the rise began and last
    // frame, the level path it went while rolling over, pulled in and rising, and the clip's own (its first frame's
    // pelvis to its last's, level). World metres.
    glm::vec3 lay{0.f}, last{0.f};
    float     standingZ{0.f};                     // m, height of the pelvis pivot at the end of the clip
    float     floorDrop{0.f};                     // m the supporting brush descended this step
    float     path[3]{}, most{0.f}, clipOwn{0.f}; // (most: its farthest from where it lay)
    // How cleanly it rises (the debug's "risecheck" line, rise_test.sh), world metres and seconds: its pelvis's most
    // over its standing height (and when), its middle's and pelvis's most upward speed, the longest spells with nothing
    // of it on the floor and with both feet off it while its pelvis is up, and its pelvis's own up at its lowest
    // meanwhile (a flip: under 0).
    float over{-1e30f}, overAt{0.f}, upMost{0.f}, upPelvis{0.f};
    float air{0.f}, airMost{0.f}, feet{0.f}, feetMost{0.f}, upright{1.f};
    float clipUpright{1.f}, clipOver{0.f}; // (the clip's own)
    float layFront{0.f}, layFlat{0.f};     // its front's up and its side's as it lay (which way up)
};

// A living one guarding its head from a blow (vr_ragdoll_active_guard; guard()): its arms up before its face, the
// forearms across it towards the blow, from `from` (eased in over 0.12 s) until `until` (then down over 0.25 s).
struct Guard
{
    bool      on{false};
    double    from{0.0}, until{0.0};
    glm::vec3 threat{0.f}; // world, metres: where the blow comes from
};

// An armed one's gun arm aimed at its target while it is a ragdoll (vr_agrunt_ragfire, a prototype; QC VR_AG_RagFire,
// docs/vr-port/RAGFIRE.md): the arm whose hand is nearest `grip` reaching from its shoulder along the way to `target`.
// Allow a normal fall and aim to settle before locking the stock out of the lower body.
// Earlier contact can jam the rifle against the hip and prevent the arm from turning.
inline constexpr float barrelStuckSeconds = 1.75f;

// A downed gunner's arm planned round its own body (gunclear, vr_ragclear.cpp): the pose kept (its hand's way from its
// shoulder, where its elbow points, how far out), the gun's angle off you and its gap to its body in it (m), and the
// arm led there (`hand`, its way times its reach; `bow` its elbow's way).
struct ArmBend
{
    glm::quat rel{1.f, 0.f, 0.f, 0.f};
    glm::vec3 v{0.f};
};
struct Clear
{
    // Bend solutions depend on rig geometry and hinge limits, not the current pose.
    za::Array<ArmBend, 4> bends{};
    int                   bendArm{-1};
    float                 bendLo{0.f}, bendHi{0.f}, bendLength{0.f};
    bool                  on{false};
    glm::vec3             way{0.f}, pole{0.f};
    int                   reach{0};
    float                 off{0.f}, gap{0.f};
    glm::vec3             hand{0.f}, handVel{0.f}, bow{0.f}, bowVel{0.f};
    za::U32               turn{0u}, fine{0u}; // where its look round has got to
    float                 blocked{0.f}; // its arm held off the pose kept for a while (0..1): nearer poses preferred
    float                 stuck{0.f};   // no clear pose points at you, or its arm can't get there, for a while (0..1)
    // Blocked, its gun caught on its own body: a pose it goes through first, round what is in the way.
    bool      via{false};
    glm::vec3 viaWay{0.f}, viaPole{0.f};
    int       viaReach{0};
    float     viaFor{0.f}; // s: on its way there
    // Its whole body turned to where a clear pose is (aimRoll, aimPivot): kept while that is good.
    bool      turning{false}, turned{false}; // a turn found; ... and gone to
    glm::vec3 heading{0.f};                  // its spine's way then (world, level)
    float     front{0.f};                    // its chest's front then, from up about its spine (rad)
    glm::vec3 turnWay{0.f}, turnPole{0.f};   // the arm's pose then, its chest's axes
    int       turnReach{0};
    float     turnFor{0.f}; // s: turned, and still stuck
    za::U32   turnLook{0u};
};

struct Aim
{
    bool      on{false};
    Clear     clear{};
    float     buried{0.f}; // seconds the barrel has stayed inside the lower body
    float     lift{0.f};   // how far its hand is held up and out to take the barrel off it; past 1: still in it
    int       gunArm{-1};  // arm carrying the weapon shape, if known
    int       arm{-1};     // the arm it reached with last frame (-1 none yet)
    double    from{0.0}, until{0.0};
    glm::vec3 target{0.f}, grip{0.f}; // world, metres
    float     strength{0.f};
    // Its wrist (ragfire2): the gun's barrel as drawn on its hand (world, unit; zero: not given, no wrist), learnt in the
    // hand bone's axes (`local`, eased: the gun is fixed in its hand), and the hand bone turned so it points at `target`.
    glm::vec3 barrel{0.f}, local{0.f};
    int       hand{-1};    // the aimed arm's hand bone this frame (-1 none: no wrist in the rig, or cut)
    float     weight{0.f}; // the aim's ease this frame (aimFrame's)
    // Its torso and head (ragfire3, aimBody): turned towards `look` (world, metres: its target's eyes; zero: `target`)
    // while it lies, its torso lifted or twisted a little, its neck and head the rest; their weight this frame (the
    // aim's ease times how flat it lies) and the bones they drive (bits: the knockdown's stirring leaves them; of
    // those, `neckBones` the neck's and the head's, vr_agrunt_ragfire_head's strength, the rest the torso's).
    glm::vec3 look{0.f};
    float     bodyWeight{0.f};
    float     torsoWeight{0.f}; // (its torso's: less on its front, none face down)
    za::U32   bodyBones{0u}, neckBones{0u};
    bool viaGoals{false}; // (raggoals: this frame the aim is carried out as goals, vr_raggoals 1; its own drives idle)
    // A staggered one regripping its two-handed gun (staggerBalance, this frame): the aim yields its gun arm to the
    // regrip (aimGoals skipped, its gun goal dropped) until the stagger hands back; it aims again after (offhandreach).
    bool yield{false};
    // (ragfirespring: the gun goal's target, followed: the way from its shoulder to `target` eased by a critically
    // damped spring of vr_raggoals_gun_follow Hz (world, unit; its turning speed, rad/s): you moving, or its target's
    // point jumping a frame, no longer yanks the arm round; `followOn` false: not yet, taken as it is.)
    glm::vec3 follow{0.f}, followVel{0.f};
    bool      followOn{false};
};

// ---- Ragdoll goals (vr_raggoals.cpp; docs/vr-port/RAGDOLL_GOALS.md; his words 2026-11-28) ----
// "I want the gun to be at this position with this orientation, roughly in 0.75s": a goal names an effector, its target
// and a time; each frame the goals (in priority order, each owning the bones of its chain no earlier goal took) follow
// a minimum-jerk path from where the effector was when the goal took its bones to the (moving) target by its deadline,
// solved into joint targets (the torso shared over the spine, the arm's reach and wrist, the neck and head), driven by
// the joints' springs and motors at the goal's strength, with the weight below each joint carried (gravity share).
enum class Effector : za::U8
{
    Torso, // its chest's bend and twist from its pelvis towards `look` (at most `angle`)
    Gun,   // a hand at `pos` (world) and the gun's line in it (`local`, the hand's axes) at `look`
    Hand,  // a hand at `pos` alone
    Head   // its head facing `look`
};
inline constexpr int effectorCount = 4;
inline constexpr int goalMost      = 6;
struct Goal
{
    bool      on{false};
    Effector  what{Effector::Gun};
    za::U8    key{0};            // two goals on one effector with different keys coexist (priority decides who drives)
    za::U8    priority{0};       // lower first: it takes its bones before the others
    bool      diagnostic{false}; // synthetic overlap check only
    int       arm{-1};           // Gun, Hand: the limb (0 left arm, 1 right arm)
    glm::vec3 pos{0.f};          // world, metres (Gun, Hand)
    glm::vec3 look{0.f};         // world, metres (Torso, Gun, Head)
    glm::vec3 grip{0.f};         // Gun: where its line starts (world; zero: the hand's middle)
    glm::vec3 local{0.f}; // Gun: its line in the hand bone's axes (unit; zero: none, a Hand); Hand: a line on the
                          // forearm (its axes), the arm swivelled to turn it towards `look` from `pos` (zero: none)
    glm::vec3 point{0.f}; // Hand, onPoint: the point on the forearm (its axes, rest units) taken to `pos`, not the hand
    bool      onPoint{false};
    glm::vec3 pole{0.f}; // Gun: the way its elbow points from its shoulder-to-hand line (world, unit; zero: as it does)
    float     angle{0.f};     // Torso: its most bend and twist (rad)
    float     duration{0.5f}; // s: the min-jerk path's time
    float     strength{0.5f}; // 0..1: its joints' strength (their springs and motor caps)
    float     drive{1.f};     // its joints' springs' rate and motor caps times this
    float     gravity{0.f};   // 0..1: the share of the weight below each of its joints it carries (times its strength)
    float     motor{1.f}; // 0..1: its joints' motors driven along its path at this share (0: they brake, springs alone)
    // > 0: its joints' damping ratio as the arm feels it (ragfirespring): Box3D's spring damps by its two bodies' own
    // inertias, the joint turns all that hangs below it about its pivot (many times more): the ratio given to Box3D is
    // this times the square root of their ratio. 0: the joints' own (vr_ragdoll_active_damping), as before.
    float  damping{0.f};
    float  tolerance{0.1f}; // m (Hand) or rad (Torso, Gun's line, Head): reached within this
    double until{0.0};      // it lasts until then (each refresh sets it), then fades out over goalFadeOut
    // (Its path: when it took its bones and where the effector was then, in its chain root's axes.)
    double    from{-1.0};
    glm::vec3 startDir{0.f}, startAim{0.f};
    float     startLen{0.f};
    glm::vec2 startBT{0.f};
    float     weight{0.f}; // its ease this frame (in, then out once past `until`)
    float     path{0.f};   // its path's progress this frame (0..1, min-jerk)
    za::U32   bones{0u};   // the bones it drives this frame
    // Its report: its error now to its target (m: Hand; rad: the rest; -1 not yet), to its path's point,
    // the best, when it got within tolerance (-1 not), blocked (past its time, outside tolerance, no better lately).
    float  err{-1.f}, pathErr{-1.f}, best{1e30f};
    double bestAt{0.0}, reachedAt{-1.0};
    bool   reached{false}, blocked{false};
};
struct Goals
{
    za::Array<Goal, goalMost>               g{};
    za::Array<glm::vec3, ragdoll::maxBones> assist{};     // requested gravity compensation, capped in driveJoints
    za::U32                                 owned{0u};    // the bones the goals drive this frame
    za::Array<float, ragdoll::maxBones>     k{}, drive{}; // their strength and drive this frame (driveJoints)
    za::Array<float, ragdoll::maxBones> zeta{}; // their springs' damping ratio for Box3D this frame (0: the joints' own)
    za::Array<glm::quat, ragdoll::maxBones> last{}; // each owned joint's target last frame (the motor's feed-forward)
    za::Array<glm::vec3, ragdoll::maxBones> ff{};   // ... its speed, smoothed (rad/s, the parent's axes)
    za::U32                                 lastValid{0u};
    // (aimMeasure's: each joint's turning speed last frame (world, rad/s), and which have one.)
    za::Array<glm::vec3, ragdoll::maxBones> lastSpin{};
    za::U32                                 measured{0u};
};
struct State;
// Set or refresh a goal (by effector and key): its target and parameters; it lasts `hold` s past now.
void                      setGoal(State& s, const Goal& g, double now, float hold);
[[nodiscard]] const Goal* goalOf(const State& s, Effector what, za::U8 key = 0);
void                      goalsStats_f(); // vr_raggoals_stats [reset]
void                      goalsCheck_f(); // vr_raggoals_check (test 239)

// ---- Struggling in the hands (vr_ragstruggle.cpp; docs/vr-port/STRUGGLE.md) ----
// A living knockdown a player's hand holds (lifted, dragged, held by the head, the legs or an arm) fights the hold: a
// layer of behaviours, each giving its limbs' reaches, its torso's and head's bends and their strengths, blended by
// weights from what holds it and where it is (sensed each frame), smoothed, with each enemy's own rhythm, effort,
// bursts and fatigue.
enum class Behaviour : za::U8
{
    Swat, // held by the torso or a shoulder: an arm swings at the player's head or the holding hand, the other reaches
    Pry,  // a hold its free hands can reach (its head, an arm, its collar): they go to the holding hand and tug at it
    Crunch, // lifted by the legs, hanging: it bends at the waist up towards the player, its arms reaching for him
    Claw,   // held by the legs on the floor (dragged): it turns belly down, its arms stretched ahead, clawing the floor
    Brace,  // dragged on the floor by an arm or the head: its legs stiffen, its heels dig in
    Kick,   // its free legs kick about (more off the floor)
    Thrash  // its torso and head twist and toss (the flail's)
};
inline constexpr int      behaviourCount = 7;
[[nodiscard]] const char* behaviourName(int b);

// One hand's hold as the struggle sees it: the part, the hand (world, metres: the hold's anchor) and the held point on
// the part now (world, metres; the two apart: the hold's lag).
struct StruggleHold
{
    int       part{-1};
    glm::vec3 at{0.f}, grip{0.f};
};

// What the struggle needs of the world each frame (vr_box3d_struggle.cpp fills it in; Context::struggle).
struct StruggleInput
{
    bool react{false}; // look and voice also while held in a stagger or a fall
    bool want{false};  // held by a player's hand, alive, of a class that struggles, nothing else leading its body
    int  holds{0};
    za::Array<StruggleHold, ragdoll::maxBones> hold{};
    glm::vec3 eye{0.f}, feet{0.f};       // the holding player's head and feet (world, metres)
    float     health{1.f};               // its health over its class's (0..1)
    float     strength{1.f}, speed{1.f}; // its class's (its monster group's Struggle: mgroups::struggleOfClass)
    float arms{1.f}; // its class's arm drive: its arms' springs this many times stiffer (its monster group's Struggle: mgroups::struggleOfClass)
};

struct Struggle
{
    bool    on{false};
    double  from{0.0}; // when it began
    za::U32 seed{0};
    // Its own rhythm (seeded: vr_struggle_variation): its rate's factor, each limb's phase (rad), its favourite arm.
    float                       rate{1.f};
    za::Array<float, limbCount> phase{};
    int                         favourite{0};
    // The behaviours' weights (smoothed) and what they make for now (the context's).
    za::Array<float, behaviourCount> weight{}, want{};
    // Effort (0..1.4): its ramp in, its bursts, its fatigue (0..1, building while it struggles), a flinch from a hit.
    float   effort{0.f}, fatigue{0.f};
    double  burstFrom{-1.0}, burstUntil{-1.0}, nextBurst{0.0};
    za::U32 bursts{0};
    bool    struck{false};
    double  hitAt{-1e9};
    double  endedAt{-1.0}; // its last struggle's end (a new one carries its fatigue on, recovering meanwhile)
    // Sensed (the floor every few frames): its parts on the floor (0..1), off it (lift), its drag (0..1, by its speed
    // on the floor) and way (level, unit), how belly down it lies (0..1), how head down it hangs (0..1); the floor
    // under its pelvis (world, metres; -1e30 none).
    int   frame{0};
    float contact{0.f}, lift{0.f}, drag{0.f}, prone{0.f}, inverted{0.f};
    float contactUpper{0.f}; // its chest's and head's alone (0..1): dragged by the legs its pelvis rides up off the floor
    float     contactTorso{0.f}; // its pelvis's and chest's (0..1): hung by the legs its head may touch the floor
    float     floor{-1e30f};
    glm::vec3 dragWay{0.f};
    // What holds it (0..1 each): its torso or a shoulder, its head, its legs, its arms (below the shoulder).
    float heldTorso{0.f}, heldHead{0.f}, heldLegs{0.f}, heldArms{0.f};
    // The holds' lag (units: the worst hand's held point from it) and the guard that eases the struggle as it grows.
    float gripError{0.f}, gripErrorMost{0.f}, guard{1.f};
    float rollTorque{0.f}; // N m: the last frame's turn towards belly down (Claw)
    // The traces (each frame): its nearest free hand from what it goes for (units: the player's head, a holding hand),
    // its waist's bend (deg: its chest's up against its pelvis's, forward positive), its legs' straightness (each
    // foot's distance from its hip over the leg's length, the mean), the arms' and legs' strength now.
    float handGap{0.f}, bend{0.f}, straight{0.f}, armsNow{0.f}, legsNow{0.f};
    // Held by an arm (its upper arm or below; 0..1), how much it fights to stay up (Upright: 0..1) and the force its
    // legs hold it up with this frame (N), how upright its chest is (its up's z).
    float heldArm{0.f}, upright{0.f}, uprightForce{0.f}, chestUp{0.f};
    // Its free hands from its own head (units: the nearest; how far over its top the highest is).
    float handsToHead{0.f}, handsOverHead{0.f};
    // Its free hands' motion since vr_struggle_status last read it (its flailing's measure): the path their tips went
    // in its chest's frame (units, each arm's added), the time (s), the summed misses of their goals (units x s).
    za::Array<glm::vec3, 2> handWas{};
    za::Array<bool, 2>      handWasSet{};
    float                   handPath{0.f}, handTime{0.f}, goalMiss{0.f};
    // The same path sampled every few frames (handSlowEvery): near handPath for a real swing, far under it for a jitter.
    za::Array<glm::vec3, 2> handWasSlow{};
    za::Array<bool, 2>      handWasSlowSet{};
    float                   handPathSlow{0.f};
    za::U32                 measured{0};
    // Its class's arm drive (StruggleInput::arms; the drive's arm springs times this, their cap too).
    float arms{1.f};
    // Looking at the holder (vr_struggle_look; vr_ragstruggle.cpp, lookAtHolder): the look's weight now (0..1, eased),
    // its aim (rad, eased: the head's turn about its parent's spine and its nod, in the parent's rest space), the side
    // it turns to with him behind it (+1 its left, -1 its right: kept while he is straight behind), its small quick
    // re-aim (a saccade: yaw, pitch, rad), when the next comes (s since it began) and how many so far.
    float     lookWeight{0.f}, lookYaw{0.f}, lookPitch{0.f}, lookSide{1.f};
    glm::vec2 saccade{0.f};
    float     nextSaccade{0.f};
    za::U32   saccades{0};
    // Its voice (vr_struggle_voice; vr_box3d_struggle.cpp): the next cry, how many so far, the last sample's index.
    double nextVoice{0.0}, voicedAt{-1e9};
    int    voices{0};
    int    lastVoice{-1};
};

// Who leads an active ragdoll's limbs (archive/ROUND23.md, "One mode for the active ragdoll"). The sub-machines above
// keep their own `on` and run together where that is meant (a guard over a stagger, a fall or a get-up; a dismemberment
// and the env's hands in a death; a struggle standing in for a lifted one's flail); the mode says which of them may
// run. Set where a machine begins or ends (setMode). Limp: not driven, or driven with nothing leading (lying after its
// fall). Swimming: in a liquid, or lifted off its feet (Liquid::Air: its flail, or its struggle in place of the flail).
enum class Mode : za::U8
{
    Limp,
    Struggle,
    Stagger,
    Falling,
    Rising,
    Dying,
    Climbing,
    Swimming
};
[[nodiscard]] const char* modeName(Mode m);

// An active ragdoll's drive (in vr_box3d.cpp's RagdollBodies).
struct State
{
    bool            on{false};
    Mode            mode{Mode::Limp}; // who leads (only while on)
    bool            quadruped{false}; // slots 0 and 1 step with the opposite hind paws
    double          begun{0.0};
    const qmodel_t* model{nullptr};
    glm::vec3 origin{0.f}; // world, metres: where the clip's model space is (his entity's origin when it was made)
    glm::quat turn{1.f, 0.f, 0.f, 0.f}; // the clip's model space -> the world (Parts::turn; a get-up's: where it stands)
    // Each part's joint to its parent (null: the pelvis, a loose piece), its frame (ragpose::jointFrame) and its range.
    za::Array<b3JointId, ragdoll::maxBones> joint{};
    za::Array<float, ragdoll::maxBones>     lower{}, upper{}, coneY{}; // a hinge's range (rad); a ball's cone and twist
    za::Array<float, ragdoll::maxBones>     cap{};                     // N m: its motor's most at strength 1
    float friction{0.f}, limpHertz{0.f}; // the limp joint's (Joint Friction, Joint Stiffness)
    float totalMass{0.f};
    za::Array<za::Array<za::I8, 2>, limbCount> chain{}; // each limb's upper and lower bone (-1: none)
    Clip                                       clip;
    float                                      base{1.f};
    za::Array<Fade, channelCount>              fade{};
    za::Array<float, ragdoll::maxBones>        partScale{};
    za::U32 yield{0u}; // bones the concussed stirring moves (vr_box3d_ragdoll.cpp stirFrame): limp to the drive meanwhile
    za::Array<Reach, limbCount> reach{};
    Dismember                   dismember;
    Pin                         pin;
    // Its weight held up by its muscles (a living one standing or rising: a force up on each part, this share of its
    // weight), over time.
    Fade support{0.f, 0.f, 0.f, 0.f};
    // Parts slack until then (with their limbs, as held: a throw's hands just let go).
    za::U32 slack{0};
    double  slackUntil{0.0};
    Death   death;
    Swim    swim;
    Stagger stagger;
    Fall    fall;
    Rise    rise;
    // The last frame's (the debug overlay, the traces): each joint's target (its child's turn in its parent's rest
    // space) and the clip's alone, and its strength.
    za::Array<glm::quat, ragdoll::maxBones> target{}, animTarget{};
    za::Array<float, ragdoll::maxBones>     strength{};
    // What is round him (vr_ragdoll_active_env).
    Env env;
    // A living knockdown hanging from a ledge, pulling itself up (vr_ragdoll_active_pullup).
    Climb climb;
    // Its head guarded from a blow (vr_ragdoll_active_guard).
    Guard guard;
    // Its gun arm aimed (vr_agrunt_ragfire).
    Aim aim;
    // Its goals (vr_raggoals.cpp: the aim's, vr_raggoals 1).
    Goals goals;
    // Struggling in a player's hands.
    Struggle struggle;
    // Its shoulders' cones widened while it struggles (vr_struggle_arm_reach: its hands over its head; the rig's 85
    // degrees about the hanging arm reach no higher than its shoulders), eased back after: each arm's rig cone (rad; <
    // 0 not widened) and how long they have been narrowing (s; at most 3, then back at once as the drive ends).
    za::Array<float, 2> shoulderCone{-1.f, -1.f}, shoulderY{};
    float               narrowing{0.f};
};

// What the drive needs of the world each frame.
struct Context
{
    b3WorldId world{b3_nullWorldId};
    double    now{0.0};
    float     dt{0.f};
    float     gravity{9.8f};
    za::U32   held{0}; // the parts a hand holds or a throw pins: no strength (with their limb)
    // The floor's height (world, metres) below `at` (within `depth` metres), or -1e30 none.
    float (*floorBelow)(const glm::vec3& at, float depth){nullptr};
    // Whether a part lies on the floor (a contact pushing it up); null: by its height over floorBelow alone.
    bool (*onFloor)(b3BodyId body){nullptr};
    // The liquid at `at` (world, metres); null: liquids not looked at.
    Liquid (*liquidAt)(const glm::vec3& at){nullptr};
    // The world (and the movers) along `from` -> `to` (world, metres): the share of the way to the first hit (1 none),
    // where it hit and its normal.
    float (*rayHit)(const glm::vec3& from, const glm::vec3& to, glm::vec3& at, glm::vec3& normal){nullptr};
    // The level (the world, its doors and walls) pushing back on `body` against level `dir` in the last step of `dt` s
    // (N; its faces turned more than 60 degrees against it); null: not looked at (a stagger carried into a wall).
    float (*levelPush)(b3BodyId body, const glm::vec3& dir, float dt){nullptr};
    int    num{0};       // its entity (the traces)
    double born{0.0};    // when its ragdoll was made (the traces' time)
    bool   trace{false}; // a `ragtrace` line (driven or not: vr_ragdoll_active_trace)
    // What is round him (vr_ragdoll_active_env): the shapes his probes see (their category bits: the world, movers,
    // props; 0 none) and the world's ledge map (null: no ledges).
    za::U64            envMask{0};
    const ledges::Map* ledges{nullptr};
    bool carried{false}; // its body still carried by a shove's drive (vr_box3d.cpp ShoveDrive): no ledge grabbed yet
    // Others to grab falling (vr_ragdoll_active_grab): the shapes of monsters and ragdolls (category bits; 0 none), and
    // whether entity `num` is one to grab (a monster, standing or a ragdoll; not itself).
    za::U64 othersMask{0};
    bool (*graspable)(int num){nullptr};
    bool grabSure{false}; // its chance made sure (a test's: vr_ragdoll_act grab)
    // Its struggle in a player's hands (null: none wanted, a struggle going ends).
    const StruggleInput* struggle{nullptr};
    // Its held main weapon (vr_box3d_gunbody.cpp): the part its hand is (-1 none), and a two-handed one's second grip
    // (its first Grip hotspot, or a front handle: view::secondGrip's point) where the gun's box is now (world, metres).
    int       gunPart{-1};
    bool      secondGrip{false};
    glm::vec3 secondGripAt{0.f};
    // Its aimed weapon's box where it is now (world, metres; half sizes, x along the barrel) and its hand's part (-1 none).
    int       gunHand{-1};
    glm::vec3 gunMid{0.f}, gunHalf{0.f};
    float     gunGive{0.f};  // (m: how deep it may go into its own body: vr_agrunt_ragfire_overlap)
    float     gunGraze{0.f}; // (... and its shot: vr_agrunt_ragfire_graze)
    glm::quat gunTurn{1.f, 0.f, 0.f, 0.f};
};

// The drive started on a ragdoll just made (vr_box3d.cpp createRagdoll, its joints made): `joints` each part's
// (null: none), the limp joint's friction and stiffness. Strength none, no clip: set one, its fades, reaches, a pin.
void begin(State&           s,
           const Parts&     p,
           const qmodel_t*  model,
           const glm::vec3& originMetres,
           const b3JointId* joints,
           float            friction,
           float            limpHertz,
           double           now);

// A death (the frame he went limp in, `frame`, of death animation `death` of his rig).
struct DeathInfo
{
    int       death{0};
    float     frame{0.f};
    bool      collapse{false};
    glm::vec3 walk{0.f}; // m/s: his own motion as he died
    bool      wound{false};
    glm::vec3 woundAt{0.f}; // world, metres: where the blow that killed him struck
    za::U32   seed{0};
    bool      crawler{false}; // his kind crawls (a humanoid)
    // A test's (vr_ragdoll_act, vr_ragtest.cpp), for this death alone: the wound's and the crawl's chances sure
    // (vr_ragdoll_active_wound, _crawl as 1), no pin (vr_ragdoll_active_pin as 0).
    bool sureWound{false};
    bool sureCrawl{false};
    bool noPin{false};
    // The killing blow (deathproc): its kind, damage, and where it came from (world, metres: from his origin), its
    // distance (units); `baked` -1 by vr_ragdoll_active_baked's chance, else 0 procedural / 1 his death animation (a test's).
    DeathBlow blow{DeathBlow::Unknown};
    float     blowDmg{0.f};
    glm::vec3 blowFrom{0.f};
    float     blowDist{0.f};
    bool      torn{false}; // a blast tore a limb off him: his ragdoll made before its push reached him
    int       baked{-1};
    bool      sureTwitch{false};
    // Beheaded or his head popped as he died (a collapse that twitches once down: deaths2); where his box stood and the
    // floor under a point (a dying stagger's footing, StaggerInfo's).
    bool  headless{false};
    float boxFloor{-1e30f};
    float (*floorBelow)(const glm::vec3& at, float depth){nullptr};
};
void beginDeath(State& s, const Parts& p, const DeathInfo& d, double now);

// The Death Studio's multipliers on a death (vr_ragdoll_active_death_*; vr_deathstudio.cpp), each 1 by default (the
// death as it was), clamped, read here alone: `intensity` and each channel's times every dying muscle's strength (the
// drive's joints while Death::on); `duration` times the timeline (the channels' fades, the pin's, the crawl and the
// cockroach's flail, the ledge hang, the writhe, the paddle and flail); `force` times the blow's throw (the parts'
// motion as beginDeath runs), the pin's pull and the crawl's.
struct DeathGains
{
    float                          intensity{1.f}, duration{1.f}, force{1.f};
    za::Array<float, channelCount> channel{1.f, 1.f, 1.f, 1.f};
};
[[nodiscard]] DeathGains deathGains();
// A dying ragdoll's channel's strength now (its fade, the base, the gains, vr_ragdoll_active_strength): 0 not dying.
[[nodiscard]] float deathChannel(const State& s, Channel ch, double now);

// A shove's stagger (a living monster's ragdoll just made, standing; vr_box3d.cpp ragdollStagger): its frames
// `first`..`last` (the flinch its pain began) held by its joints, its pelvis pinned up (at most a force by `balance`)
// and carried `travel` metres along `dir` (level), its feet planted and stepping after it, its top pushed by the shove
// (`push`: 1 a fresh two-hand shove). Its middle leaning past vr_ragdoll_active_stagger_lean over its feet (or its
// pelvis sagging low): it falls (a Fall); steady again: Recovered.
struct StaggerInfo
{
    glm::vec3 dir{1.f, 0.f, 0.f};
    float     travel{0.f};
    float     push{1.f};
    float     balance{0.5f};
    int       first{-1}, last{-1};
    float     recoverAt{-1.f}; // (Stagger's)
    bool      sure{false};
    float     time{-1.f}; // s: its carry slows to none over this (a ledge's: from its first speed); else by its travel
    bool      ledge{false}; // a backpedal over a ledge (ragdollBackpedal): its steps as many as its way takes
    float pace{1.f}; // an elite's (QC ragdollpace): its carry and its time divided by this, its settle too (not a ledge's)
    // deg: a hunched body's own stance (the fiend's: its middle stands this far ahead of its hind feet at rest): taken
    // out of its lean (staggerBase), which is then its middle's way off where it stands at rest. 0: an upright body.
    float hunch{0.f};
    float speed{1.f}; // its first speed and its carry this many times, over the same time (kickhit: the flat kick's 1.25)
    // Where its box stood as its ragdoll was made (m: its box's floor; -1e30 unknown) and the floor's height below a
    // point (activeFloorBelow): a monster held on a lip by its box's edge, both feet over a floor up to a stair lower,
    // is set down onto it first (staggerSetDown).
    float boxFloor{-1e30f};
    float (*floorBelow)(const glm::vec3& at, float depth){nullptr};
};
void beginStagger(State& s, const Parts& p, const StaggerInfo& info, double now);
// stagger2: its stagger (going) struck again along level `dir`: carried on from where its pin's anchor is along what was
// left of its carry and `more` metres along `dir` (summed), over a fresh carry's time from now; its balance the lesser of
// its own and `balance` (under half: it gives way after a beaten one's steps from here); its pelvis at the new carry's
// first speed (the old one's taken off), its top pushed by `push` as a fresh stagger's. Its feet and steps go on.
void restagger(State& s, const Parts& p, const glm::vec3& dir, float more, float push, float balance, double now);

// A fall (the drive begun or going): towards level `dir`, the arms bracing, the torso and head keeping some tone, the
// legs giving; parts `slack` (with their limbs) for `slackTime` s (a throw's held ones); `curl`: a throw (more tone in
// the torso: it curls as it goes over). `legsHold` s: its legs keep their tone (straight, as it stood) that long before
// they give (a leg sweep's: falling backward its knees don't fold under it, its feet stay where they were swept).
void beginFall(State&           s,
               const Parts&     p,
               const glm::vec3& dir,
               za::U32          slack,
               float            slackTime,
               bool             curl,
               double           now,
               float            legsHold = 0.f);
// ragflail: the fall just begun (beginFall) is a launch (shoved or kicked rising, over a ledge): its limbs flail from
// the start at `strength` (0..1, times vr_ragdoll_active_air_flail), as they do airborne.
void launchFall(State& s, float strength);

// A get-up (the drive begun on a knocked-down monster's ragdoll): its frames `first` to `last` (backwards if first >
// last) played at `fps` after `prep` s held at `first`, the model standing at `origin` (world, metres) turned `yaw`
// (rad); its pelvis pinned to the clip's (vr_ragdoll_active_getup_pin body weights), its muscles holding its weight.
struct RiseInfo
{
    bool      compact{false};
    RollOver  rolls{RollOver::Farthest};
    int       first{-1}, last{-1};
    float     fps{10.f};
    float     prep{0.4f};
    glm::vec3 origin{0.f};
    float     yaw{0.f};
};
void beginRise(State& s, const Parts& p, const RiseInfo& info, double now);
// The axis it rolls over about: along `spine`, level (TrunkLine: as steep as it lies). 0: it is upright, there is none.
[[nodiscard]] glm::vec3 rollOverAxis(const glm::vec3& spine, RollOver rolls);
// How far it rolls over about that axis before its get-up (rad; 0: not): its chest's front points
// `front`, its get-up's first frame's `wantedUp` up (-1..1).
[[nodiscard]] float rollOverAngle(const glm::vec3& front, const glm::vec3& spine, float wantedUp, RollOver rolls);

#ifndef QVR_NO_TESTS
// vr_knockdown_debug 4, used by the recovery motion regression (world units).
void traceRiseBone(int                  num,
                   double               t,
                   const char*          phase,
                   const ragdoll::Bone& bone,
                   float                scale,
                   const glm::quat&     rot,
                   const glm::vec3&     origin);
#endif

// The clip's frame now (its position: a frame and a share of the next; -1 none).
[[nodiscard]] float clipFrame(const State& s, double now);

// A stagger or a get-up let go (the QC stopped asking, no room to stand, he died): its pin dropped, a fall from here.
void lapse(State& s, const Parts& p, double now);

// Each frame before the step: the targets for now, the strengths, the joints set, the pin moved. Stops (on false)
// once nothing is driven.
void drive(State& s, const Parts& p, const Context& c);

// Whether a death's drive, limp now, may still be woken by a liquid (vr_ragdoll_active_liquids: not swum yet, within
// liquidWindow of its death, not a collapse): drive() is to be called for it each frame.
[[nodiscard]] bool liquidPending(const State& s, double now);

// A blast or a hard knock: every strength times `keep` from now on (a hit lowers the muscles).
void weaken(State& s, float keep);

// A living knockdown in a liquid (the drive begun, vr_ragdoll_active_liquids): it paddles (water) or flails (lava,
// slime) at full strength while it lives, its head held up, towards `goal` if `hasGoal` (swimGoal later). Whether it
// began (the liquid deep enough: Liquid::None no).
bool beginLivingSwim(State& s, const Parts& p, const Context& c);
// Its goal (a place to stand found again, or none).
void swimGoal(State& s, bool hasGoal, const glm::vec3& goal);
// A living swimmer killed: its swim a dying one's from now (weakening as it drowns or burns).
void swimDies(State& s, double now);
// Whether it swims now (a living knockdown's or a death's; or flails in the air: beginFlail).
[[nodiscard]] bool swimming(const State& s);
// A living knockdown lifted off its feet (vr_foegrab.cpp's lift; box3d's ragdollFlail; the drive begun): it flails as in
// lava (its arms and legs thrown about, its torso and head thrashing) at full strength, out of any liquid, until
// endFlail. Whether it began (not while it swims, rises or staggers).
bool beginFlail(State& s, const Parts& p, const Context& c);
// Its flail over (let go of, broken free): its strengths fade as a swim's out of the liquid.
void               endFlail(State& s, const Context& c);
[[nodiscard]] bool flailing(const State& s);
// Whether a living knockdown hangs from a ledge or pulls itself up now (its get-up waits).
[[nodiscard]] bool climbing(const State& s);
// A living knockdown (the drive begun: its fall's, or one begun for this, holding its frame) falling past a ledge's lip
// near a hand (c.ledges): it grabs it, a climb (vr_ragdoll_active_pullup). Whether it did. drive() asks it itself for a
// fall's.
bool beginClimb(State& s, const Parts& p, const Context& c);
// A living one (its drive begun: a stagger, a fall, a get-up, or one begun for this) guards its head from a blow coming
// from `threat` (world, metres) for `hold` s: its arms' reaches up before its face over whatever leads them.
void guard(State& s, const glm::vec3& threat, double now, float hold);
// A living armed one (its drive begun) aims the arm whose hand is nearest `grip` at `target` (world, metres) for `hold`
// s at `strength` (0..1; vr_agrunt_ragfire's prototype): that arm's reach over whatever leads it, under a guard.
// `barrel` (world, unit; zero: none): the gun's line as drawn on the hand now; its wrist turns the hand so it meets
// `target`. `look` (world, metres; zero: `target`): what its head and torso turn to while it lies (ragfire3, aimBody).
void aim(State&           s,
         const glm::vec3& target,
         const glm::vec3& grip,
         double           now,
         float            hold,
         float            strength,
         const glm::vec3& barrel,
         const glm::vec3& look);

// A mark of blood due on the hand holding a stump (Dismember::bloodDue, one taken): the hand's end (world, metres) and
// the way to the stump. False: none due.
bool takeHandBlood(State& s, const Parts& p, glm::vec3& at, glm::vec3& dir);

// Dismemberment (vr_ragactive.cpp, "Dismemberment"): `joint` cut off just now (vr_box3d.cpp ragdollCutLimb; `p.cut` has
// it). A driven death reacts: the head, a collapse; a limb, a hand to the stump and a writhe, a balance beat on one leg
// (killed standing by this cut: `dismember.liveFrame` set as his death began), a crawl with no legs (`crawler`: his
// kind crawls). Off (vr_ragdoll_active_dismember 0): only the collapse.
void cutReaction(State& s, const Parts& p, int joint, bool crawler, const Context& c);
// The joint of limb `limb` (Limb), its upper bone (`lower` false: the shoulder, the hip) or its lower (the elbow, the
// knee), by its bones' names; -1 none (the tests' cuts: QC ragdolllimbs 6).
[[nodiscard]] int limbJointOf(const ragdoll::Rig& rig, int limb, bool lower);

// Who leads from now (a machine begun or ended; the State's mode).
void setMode(State& s, Mode to);
// A knockdown's own machine leads (a living one's: a stagger, a fall, a get-up, a climb; not a struggle or a swim).
[[nodiscard]] inline bool knockdown(Mode m)
{
    return m == Mode::Stagger || m == Mode::Falling || m == Mode::Rising || m == Mode::Climbing;
}

// Its pin's anchor (and joint) gone, the drive off (the ragdoll's end).
void end(State& s);
// The same, its joints made limp first (vr_ragdoll_active 0 while it is driven).
void release(State& s, const Parts& p);

// vr_ragdoll_active_debug: the drive's targets drawn over the parts (a bone's target in green as strong as it is,
// grey limp), the pin (yellow) and the reaches' goals (red).
void debugDraw(const State& s, const Parts& p);

// The ragdoll tool's measure (vr_ragtool.cpp): the driven joints' mean miss of their targets (degrees, the bone's
// direction against its target's, as debugDraw draws them) and their mean strength; false: none driven.
bool tracking(const State& s, const Parts& p, float& errorDegrees, float& strength);

// vr_ragdoll_active_list's line for it.
void describe(const State& s, const Parts& p, int num, double now);

// The drive's cost: milliseconds over the frames since the last call, and how many ragdolls driven.
void costSince(double& ms, int& frames, int& driven);

// Its part `part` struck (a shot, a blow: box3d::push) at `at` (world, metres) going `way` (zero: unknown), its impulse
// `impulse` (N s; below 0: unknown, counted as strong enough): a hand holding on there (or its forearm) lets go. A hand
// on a ledge's lip (ledgebreak) lets go when the point is within vr_ragdoll_active_ledge_hit_radius of it (or of its
// forearm's outer half), whichever part was struck, and the impulse at least vr_ragdoll_active_ledge_hit_min; it jerks
// away along `way` and grabs no lip again for vr_ragdoll_active_ledge_hit_cooldown. A null `part`: a point alone (a
// stomp).
void struck(State& s, const Parts& p, b3BodyId part, const glm::vec3& at, const glm::vec3& way, float impulse);

// ledgebreak: the hand of `arm` holding a ledge's lip now (its hold made): where it is (world, metres). Whether it is.
[[nodiscard]] bool ledgeHand(const State& s, const Parts& p, int arm, glm::vec3& at);

// ---- Struggling in the hands (vr_ragstruggle.cpp) ----
// A struggle begun (the drive on: a living knockdown held, c.struggle wanting it): whatever led its body before gives
// way (a fall landed, a flail), its rhythm seeded. drive() runs it from here (struggleFrame) until c.struggle stops
// wanting it, then its strengths fade out over a moment and the drive ends as usual.
void beginStruggle(State& s, const Parts& p, const Context& c);
// Each frame while it struggles (drive(), after the swim): the weights, the limbs' reaches, the torso's and head's
// targets, the channels' strengths. False: it ended (c.struggle stopped wanting it).
bool struggleFrame(State& s, const Parts& p, const Context& c, float t);
void holderLook(State& s, const Parts& p, const Context& c);
// The parts its holds leave slack while it struggles: the held part and what hangs from it (a torso part alone), and
// the joints above it in its limb at vr_struggle_held_share (`partly`).
[[nodiscard]] za::U32 struggleSlack(const ragdoll::Rig& rig, int count, za::U32 held, za::U32& partly);
// The struggle's cost: milliseconds over the frames since the last call, and how many struggles.
void struggleCostSince(double& ms, int& frames, int& count);
// Each drive frame (before its joints are set): its shoulders' cones widened while it struggles (vr_struggle_arm_reach),
// eased back to the rig's after, never under the arm's turn now (no snap). True: one is still wider than the rig's (the
// drive keeps on until it is back). shoulderRestore: the drive ends: back at once, but no tighter than the arm is turned.
bool shoulderReach(State& s, const Parts& p, float dt);
void shoulderRestore(State& s);

} // namespace qvr::ragactive
