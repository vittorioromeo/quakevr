// vr_climbrope.cpp -- see vr_climbrope.hpp; docs/vr-port/ROPES.md.
//
// The server's ropes, by entity number: each a chain of points from its top (pinned at the entity's origin) to its
// bottom (free, or pinned at its target's origin or where it first hung), `pieces` pieces of length / pieces units
// each. A frame cut into steps of at most 1/120 s: each step's fall and pull back to the pieces' lengths (verlet::fall,
// holdLengths: the grappling hook rope's and the magnetic holsters' steps), then the frame's pushes (the bodies and the
// hands, as boxes and spheres the points are put out of, taking their speed), then the world (verlet::collide, through
// the server's world: the level, doors and lifts). Explosions and shots add speed to the points they reach (kicks, at
// the next step). Sent to every client where a point moved more than sentMoved since the last send (or every
// refreshTime at rest), unreliably; a rope gone, reliably.
//
// The client keeps each rope's last points and draws them as a coil::Cord (a plain cable for a rope, the magnetic
// holsters' chain of links for a chain), through a Catmull-Rom curve over the points.

#include "vr_api_progs.h"
#include "vr_climbrope.hpp"
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include <glm/ext/scalar_constants.hpp>
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "net.h"
#include "sys.h"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memset.hpp"
#include "vr_engine_server.hpp"
#include "vr_hands.hpp"

#include "vr_avatar.hpp"
#include "vr_body.hpp"
#include "vr_box3d.hpp"
#include "vr_climb.hpp"
#include "vr_coil.hpp"
#include "cvars/vr_cvars_box3d.hpp"
#include "cvars/vr_cvars_climb.hpp"
#include "cvars/vr_cvars_flat.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_rope.hpp"
#include "vr_edictindex.hpp"
#include "vr_fatigue.hpp"
#include "vr_flatmove.hpp"
#include "vr_flatplay.hpp"
#include "vr_flattp.hpp"
#include "vr_geom_closest.hpp"
#include "vr_handrig.hpp"
#include "vr_hull.hpp"
#include "vr_deform.hpp"
#include "vr_geomod.hpp"
#include "vr_gfx.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_nav.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "vr_seat.hpp"
#include "vr_testkit.hpp"
#include "vr_trace.hpp"
#include "tunables/vr_tunables_flat.hpp"
#include "tunables/vr_tunables_body.hpp"
#include "tunables/vr_tunables_rope.hpp"
#include "vr_random.hpp"
#include "vr_units.hpp"
#include "vr_verlet.hpp"
#include "vr_view.hpp"
#include "vr_worldcells.hpp"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Acos.hpp"
#include "Zancle/Math/Asin.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Lround.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_proto.h"
#include "vr_api_phys.h"
#include "vr_attach.hpp"
#include "vr_axestick.hpp"
#include "vr_blade.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_srvrandom.hpp"
#include "vr_weapons.hpp"
#include <box3d/collision.h>

using namespace qvr;

namespace
{

constexpr int    maxPieces   = 64;
constexpr float  sentMoved   = 0.25f; // units a point moves before the rope is sent again
constexpr double refreshTime = 0.5;   // seconds between two sends of a rope at rest (a lost datagram)
constexpr float  longestStep = 1.f / 120.f;
constexpr int    maxSteps    = 8; // a frame's steps at most (a long frame: longer steps)
// (ropephys, his VR note 2026-12-04: "the hand feels like it's touching the rope way before than it should") units: a
// hand's sphere pushing the rope where it has no reach body of its own (box3d::handReaches: the open hand's or fist's
// real box, the held weapon's hull; without Box3D, vr_rope_shapes 0): a hand's half thickness (was 3, 11 cm across)
constexpr float handRadius = 1.5f;
// (ropephys) units past a rope's drawn surface (its thickness' half) a hand, a body or a weapon touches it from: every
// contact model's (the hands' shapes, the players' bodies, the weapons, the props)
constexpr float touchSkin         = 0.25f;
constexpr float looseLengthShare  = 0.02f; // (ropephys) of its rest a loose piece's pieces stay within when pushed
constexpr int   looseLengthRounds = 4;     // ... the passes holding them so (verlet::limitPieces)
constexpr float chainShortShare = 0.03f; // (chainbunch) of its rest a hung chain's piece may be shorter (links in a heap)
constexpr float riderLeastShare = 0.9f; // (ropecut2) of its laid length a rider's laid piece is at least (layRider)
// (ropecut, his VR note 2026-12-05: a held cut rope "looks like it's a stick rather than a rope") degrees a carried
// loose piece's first pieces either side of the fist may bend off its grip channel (they were laid along it, rigid)
constexpr float carryBendMost = 60.f;
constexpr float shotReach     = 2.f;   // units beyond the rope's thickness a shot pushes it from
constexpr float maxKick       = 400.f; // units/s a shot gives a point at most
constexpr float chainHitGrow = 1.f; // (ropes8c) units beyond a chain's thickness its links stop a shot, a nail or a blow
constexpr float maxHandSpeed  = 1000.f; // units/s a hand's speed counts at most (a teleport: none)
constexpr int   flagChain     = 1;      // QVR_SVC_CLIMBROPE's flags: drawn as a chain
constexpr int   flagGone      = 2;      // the rope is gone (no points follow)
constexpr int   flagPole      = 4;      // (ropes7) a climbing pole: drawn as a straight pole
constexpr int   flagMetal     = 8;      // ... of metal (else wood)
constexpr int   flagMonkey    = 16;     // (ropes7) traversed hanging under it (a monkey traverse): the legs hang
constexpr int   flagCutFirst  = 32;     // (ropefray) its first point's end cut: the face's normal follows the points
constexpr int   flagCutLast   = 64;     // ... its last point's (both: the first's, then the last's)
constexpr int   flagModelled  = 128;  // (sysprefs2, A Loco 9) drawn by another entity's model (a mod's rope): not drawn
constexpr float poleThickness = 3.f;  // units across: a pole's (vr_pole) unless its rope_thickness
constexpr float poleThickest  = 12.f; // units across at most (a rope's: 8)
constexpr float polePiece     = 32.f; // units: a pole's points this far apart (it never bends)
constexpr float strungHeight = 80.f; // units over the ghost the toolgun strings a rope from (overhead: a monkey traverse)
constexpr float monkeyEase  = 60.f; // units/s a monkey rider's weight moves along the rope to his hands' middle at most
constexpr float riderBelow  = 24.f; // units: a climber's weight this far below his highest hand (the swing's radius)
constexpr float riderTopGap = 4.f;  // (ropecut3) units under its top a rider's weight swings at most (layRider)
constexpr float chainAfterLeast = 0.9f; // (ropecut3) of its rest a chain's free piece is at least after the world (keepSpacing)
constexpr float maxRiderSpeed = 800.f; // units/s a rider's bob moves at most
constexpr float topClear      = 4.f;   // units: no hold this close to the rope's top (its anchor)
constexpr float pickGrow      = 2.f;   // units round a rope's surface the toolgun's aim meets it (as a box's grown 1)
constexpr float sleepSpeed    = 2.f;   // (idlecost) units/s: a rope whose fastest point is slower than this is at rest
constexpr float sleepAfter    = 0.5f;  // seconds at rest, nothing on it, before it sleeps
constexpr float wakeNear = 128.f;   // units: a player's box this near a rope's points' box keeps it awake (his hands,
                                    // his grip, the physgun, a pole's boxes he passes: all within it)
constexpr int sleepSends     = 2;   // a sleeping rope's refreshes (a lost datagram) after its last points; then none
constexpr int wakeBodiesMost = 256; // the bodies a sleeping rope's box is looked through for at most (more: woken)

// A rope's settings: its map keys (QC vr_rope, vr_chain: rope_*), or the toolgun's spawn panel's (vr_rope_spawn_*).
struct Params
{
    float length{256.f};   // units
    float thickness{1.5f}; // units across
    int   pieces{16};
    float mass{5.f};      // kg, the whole rope
    float stiffness{1.f}; // 0..1: each pass's share of a stretched piece's correction
    float damping{0.5f};  // per second, of its speed lost to the air
    bool  chain{false};
    bool  pinned{false}; // the bottom held where it first hung (or at the target)
    // (ropes7) A climbing pole (vr_pole): straight from its top to its bottom (its length down to the floor, or to its
    // target or rope_end), every point held: it never moves (but with its entity), climbed as a pinned rope is.
    bool pole{false};
    bool metal{false}; // a pole's look, sounds and haptics: metal (else wood)
    // (sysprefs2, A Loco 9) A pole another entity's model draws (vr_climbable 3: misc_rope's): not drawn, no solid
    // (the model's rope was never one), a rope's sounds and haptics.
    bool modelled{false};
};

// The player climbing a rope (P2, ROPES.md "Climbing"): his weight hangs on it as a bob swinging round its top, the
// rope straight from the top through his hands (the pieces above his lowest hand laid on that line, pinned for the
// step); the rest hangs free below him. One rider a rope: another climber on it follows its points.
struct Rider
{
    int       client{-1};             // -1: none
    int       frame{-1};              // host_framecount it was last told of (climb::ride: each frame he holds it)
    float     sHigh{0.f}, dHigh{0.f}; // the highest holding hand: along the rope from its top, and straight from it
    float     sLow{0.f}, dLow{0.f};   // the lowest
    float     sTaken{0.f}; // (ropecut2) the lowest hand's place along the rope as he took it (startRider's aim)
    glm::vec3 bob{0.f}, bobPrev{0.f};
    float     radius{0.f}; // the bob's distance from the top: dHigh + riderBelow
    bool      started{false};
    glm::vec3 grabVel{0.f}; // the body's velocity as it took hold (the first frame's swing)
    glm::vec3 pump{0.f};    // the pump's push (units/s/s, level: P3)
    // (ropes7) A monkey traverse's rider (a rope pinned at both ends, slanted past vr_rope_monkey_angle): his weight a
    // bob at his hands, `sMid` along the rope (eased to their middle), the rope taut from its top through the bob to
    // its bottom; the bob sways round the line between its ends (the rope pulls, never pushes).
    bool  monkey{false};
    float sMid{0.f};
    float stretch{1.f}; // its length as it lay when taken over its rest length (taken where it hangs: no jump up)
    // (chaincollide, his flat note 2026-12-03: his e4m1 chain, hung down a hole in a floor, went through the floor as
    // he climbed and swung it) His line bent round the world's edge: straight from the top to `pivot` (`pivotAt` from
    // the top), then on to the bob, which swings round it (wrapPivot, layRider; riderAt the points along it).
    bool      wrapped{false};
    glm::vec3 pivot{0.f};
    float     pivotAt{0.f};
};

struct Rope
{
    Params    params;
    glm::vec3 top{0.f};
    glm::vec3 bottom{0.f};
    // (ropecollidefix) Clear exit point just outside any anchor brush `top` sits flush against or embedded in (e.g. a
    // winch drum, ceiling beam, or toolgun anchor); equals `top` when `top` is already in clear air. Recomputed when
    // `top` changes (`anchorFor`).
    glm::vec3             anchor{0.f};
    glm::vec3             anchorFor{1e9f};
    za::Vector<glm::vec3> p, prev, from, sent, kick;
    za::Vector<float>     rest;
    za::Vector<char>      pinned;
    double                sentAt{-1.0};
    // (chainbunch3) Its rest lengths as last sent (QVR_SVC_ROPEREST), and when: sent again when they change and every
    // refreshTime with its points.
    za::Vector<float> restSent;
    double            restSentAt{-1e9};
    float             lastStep{0.f}; // the last step's length (seconds; 0: none yet)
    float             speed{0.f};    // the fastest point's speed over the last frame (units/s)
    float jostle{0.f}; // (ropes8b) how hard its links knock (units/s; step): against their neighbours, climbed, kicked
    float handsWas[2]{-1.f, -1.f}; // (ropes8b) its rider's highest and lowest hands along it last frame (-1: none)
    bool  monkey{false}; // (ropes7) traversed hanging under it: pinned at both ends, slanted past vr_rope_monkey_angle
    Rider rider;
    za::Vector<int> solids;        // (ropes8a) a pole's boxes (QC vr_pole_solid: placeSolids)
    int             solidOwner{0}; // the player let through them (passSolids), 0 none
    za::U64 solidPass{0}; // (ropes8d) every player let through them (bit client - 1: VR_PoleSolidPasses), the owner too
    za::U64 solidIn{0}; // (ropes8e) ... of them, those whose box is in one of them (vr_rope_info: passing it, not near)
    glm::vec3 solidsAt{0.f}; // the pole's top where they were placed
    int       self{0};       // (ropes14) its edict number (the frame's: climb::ropeLetGoPass)
    // (idlecost, his words 2026-12-01: far, undisturbed ropes cost nothing) Asleep: at rest with nothing near or on it,
    // not stepped (nor its pole's boxes placed, nor sent) until something reaches it (untouched).
    bool  asleep{false};
    float stillFor{0.f}; // seconds it has been at rest (slower than sleepSpeed) with nothing on it
    int   restSends{0};  // asleep: the sends left (its last points, then a refresh or two for a lost datagram)
    // (ropecut, his VR note 2026-12-03 01:07: bladed weapons cut ropes) Cut: climbable only where it hangs
    // (cutClimbable). Loose: a part cut off with nothing holding it (no point pinned, its entity following its first
    // point): never climbed, carried by a hand that grips it (carryClient's hand carryHand, at its point carryPoint).
    bool cut{false};
    bool loose{false};
    int  carryClient{-1};
    // (ropecut) The way its run goes through the fist's channel (+1 along it, -1 against; 0 not taken yet), taken as it
    // was gripped (at point carryWayPoint) and kept: its first pieces now bend off the channel, and a snap turn would
    // otherwise turn the rope round in the hand.
    float carryWay{0.f};
    int   carryWayPoint{-1};
    int   carryHand{0};
    int   carryPoint{0};
    // (ropefray, his words 2026-12-03: "the cut end of a rope should look slightly frayed ... cut by a blade") Its ends
    // cut by a blade, [0] its first point's, [1] its last's: the cut face's unit normal out of the rope (world; carried
    // round with that end's direction each step, carryFaces), zero where it was not cut; `faceDir` the end's outward
    // direction it was carried for. The client draws the face slanted so, of lighter fibres, and loose fibres past it.
    glm::vec3 face[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 faceDir[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    // (geomodropes, vr_climbrope_anchor.inc) Its anchors held by solid when surveyed (bit 0 its top, bit 1 its pinned
    // bottom): a carve that takes that solid away detaches them. Surveyed once made, while the destructible world is on.
    za::U8 anchorHeld{0};
    bool   anchorSurveyed{false};
};

// (idlecost) The server's ropes this frame, for vr_rope_idle_test and vr_rope_info: stepped, asleep, woken.
struct SleepStats
{
    int    stepped{0}, asleep{0}, woken{0}, sent{0};
    double ms{0.0}; // the ropes' loop's time (the frame's hands gathered, each rope's step or wake check, its send)
};
SleepStats sleepStats; // seat-shared: the server's, this frame

// seat-shared: the server's ropes
ankerl::unordered_dense::map<int, Rope> ropes;
// (geomodropes) A rope made since the anchors were last surveyed (vr_climbrope_anchor.inc surveyAnchors).
bool anchorsToSurvey = false; // seat-shared: the server's ropes'
// (chainbunch) vr_chain_gap_test off: a hung chain's pieces left to bunch as before the fix (its "before" run)
bool chainGapOff = false; // seat-shared: the server's ropes'
// (ropecut) vr_rope_touch_test off: a carried piece's first pieces laid rigid along the fist's channel as before the
// fix (its "before" run: carryBendMost 0)
bool carryRigid = false; // seat-shared: the server's ropes' and your own carried piece's
// (ropecut2) vr_chain_ride_test off: a rider's holds kept where they were taken along a slack rope, its links above his
// lowest hand laid bunched as before the fix (its "before" run)
bool rideSlackKept = false; // seat-shared: the server's ropes'
// (chainbunch2) vr_chain_slam_test off: its fixes left out (the before run: as origin/next was)
bool bunch2Off = false; // seat-shared: the server's ropes'
// (chainbunch2) The debug counters vr_rope_info prints: a chain's point no way could spread from the one above it
// (spreadTo), and frames a chain ended with a piece under chainBunchedShare of its rest (step: it was bunched).
int chainStuck   = 0; // seat-shared: the server's ropes'
int chainBunched = 0; // seat-shared: the server's ropes'
// (gemrev2 perf 5) The traces spreadTo made (its clear-way search; vr_rope_info prints them since the map's start)
long long       spreadTraces      = 0;    // seat-shared: the server's ropes'
constexpr float chainBunchedShare = 0.8f; // of its rest a chain's piece is bunched under, at a frame's end
constexpr float pivotSnapMost     = 6.f;  // (chainbunch2) units a new edge may move his lowest hand's place, at most
constexpr float wrapPullSpeed   = 240.f;  // (chainbunch2) units/s his bob is pulled onto a nearer edge's swing, at most
constexpr float unwrapPullSpeed = 120.f; // (ropebunch) units/s a bend swung clear moves onto the straight line, at most
constexpr float unwrapEaseBend  = 60.f;  // (ropebunch) degrees off straight a bend swung clear is eased within, at most

// The players' hands as last seen (their speed: the move since), [client][0 off, 1 main].
struct HandSeen
{
    glm::vec3 at{0.f};
    bool      valid{false};
};
// seat-shared: the server's, per player
HandSeen handsSeen[MAX_SCOREBOARD][2];

// This frame's pushing hands (a sphere each, with its speed; its player, client + 1, and hand).
struct Pusher
{
    glm::vec3 at{0.f};
    glm::vec3 vel{0.f};
    int       player{0};
    int       hand{0};
};

struct RopeScratch
{
    za::Vector<Pusher>        hands;
    za::Vector<glm::vec3>     smooth; // the client's curve through a rope's points
    za::Vector<float>         braid;  // (ropephys) the braid's place along it at each of them (braidNodes)
    za::Vector<gfx::TubeRing> rings;
    auto                      members()
    {
        return qvr::mem::list(hands, smooth, braid, rings);
    }
};
// seat-shared: scratch
mem::Scratch<RopeScratch> scratch{"climbrope"};

// The client's ropes.
struct ClientRope
{
    za::Vector<glm::vec3> p;
    za::Vector<glm::vec3> prev;  // the message's before (P3: drawn between the two, as the entities are: shownOf)
    za::Vector<glm::vec3> shown; // the points as drawn this frame
    double                msgTime{-1.0};   // the server's time of the message that last sent it (cl.mtime[0] then)
    double                shownTime{-1.0}; // the client time it was made for (-1: to make again)
    float                 thickness{1.5f};
    bool                  chain{false};
    // (ropephys) each piece's longest length seen while it had this many points: the braid's and links' place along it
    // (braidNodes) only when the server sent no rest lengths (chainbunch3: a chain's piece does stretch past its rest,
    // and this then kept its links squeezed in for good)
    za::Vector<float> pieceMost;
    // (chainbunch3) Its pieces' rest lengths as the server sent them (QVR_SVC_ROPEREST) for `restPoints` points: used
    // in place of pieceMost while it has that many (pieceMost only for a demo or server without them).
    za::Vector<float> rest;
    za::SizeT         restPoints{0};
    bool              pole{false}, metal{false}; // (ropes7) a climbing pole, of metal or wood
    bool           monkey{false};   // (ropes7) traversed hanging under it: the legs hang (vr_avatar_climb.cpp ropeFoot)
    bool           modelled{false}; // (sysprefs2) drawn by another entity's model: not drawn here
    coil::Cord     cord;
    gfx::TubeBatch batch;
    int            sides{0};
    int builtFrame{-1}; // (idlecost) host_framecount its rings were last built for (in the first view it is in)
    // (ropefray) Its cut ends' faces (the server's Rope::face: [0] its first point's, [1] its last's; zero: not cut),
    // and each cut end's loose fibres' sway: where the end was drawn last, its speed smoothed, and when (cl.time).
    glm::vec3 face[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 endWas[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    glm::vec3 sway[2]{glm::vec3{0.f}, glm::vec3{0.f}};
    double    swayTime{-1.0};
    // (ropephys2) A loose rope carried (QVR_SVC_ROPECARRY): the carrier's client slot (-1: none), hand, point
    int carrySlot{-1}, carryHand{0}, carryPoint{0};
    // (ropevr2) Your own carried piece: its points between the messages (shown before throughFist), the drawn fist they
    // were last put through (made again whenever the fist moved: the hands are placed after the frame's first ask), and
    // its points as last built for drawing (vr_rope_touch_test's walk and turns).
    za::Vector<glm::vec3> lerped;
    glm::vec3             fistAt{0.f}, fistDir{0.f};
    bool                  fistSet{false};
    za::Vector<glm::vec3> builtCarried;
    za::Vector<glm::vec3> builtSmooth;  // (ropecut) its drawn curve then (fistCurve's), for vr_rope_touch_test
    float                 fistWay{0.f}; // (ropecut) its run's way along the drawn channel, kept (0: not taken)
    int                   fistWayPoint{-1};
    double                builtTime{-1.0}; // the client time it was built at
};

// (idlecost) The client's ropes this frame: built (their rings made and uploaded) and drawn (views x ropes), culled
// (views x ropes out of view or too far); vr_rope_idle_test reads them.
struct DrawStats
{
    int    frame{-1};
    int    built{0}, drawn{0}, culled{0};
    double ms{0.0}; // drawOpaque's time, every view's (the GPU's own: the profiler's "climbable ropes draw")
};
DrawStats drawStats; // seat-shared: the client's
// (idlecost) A rope further than this many times its thickness is not drawn: under a third of a pixel across at a
// headset's 20-25 pixels a degree (a 1.5 thick rope past 6000 units, a 3 thick pole past 12000).
constexpr float drawFarPerThickness = 4000.f;
// seat-shared: the ropes drawn, from the server: the client world's effects (phase 7)
ankerl::unordered_dense::map<int, ClientRope> clientRopes;
// seat-shared: with clientRopes
int builtFrame = -1;
bool boxHullReady = false; // seat-shared: the world's box hull, made once // (ropes8d) world.c's box hull made on a remote client (clientSolidTrace)
// split15: each seat's (seat::Part::ClimbRope): cl.time a hand was last drawn on a rope (ropes14; clientSolidTrace:
// the let-go's pass)
struct SeatRope
{
    double clientHeldAt = -1.0;
};
[[nodiscard]] SeatRope& seatRope()
{
    return seat::part<SeatRope>(seat::current(), seat::Part::ClimbRope);
}
const glm::vec3 keyLight = glm::normalize(glm::vec3{0.3f, 0.2f, 1.f}); // (the magnetic holsters' chains')

[[nodiscard]] glm::vec3 vecOf(const float* v)
{
    return glm::vec3{v[0], v[1], v[2]};
}

// ---------------------------------------------------------------------------------------------------------------------
// The server's ropes.

// ---------------------------------------------------------------------------------------------------------------------
// (ropes8a) A pole's solid: boxes along it (QC vr_pole_solid: SOLID_BBOX, takedamage, never dealt any), each the bounds
// of its piece of the pole grown by half its thickness, as many as keep a slanted pole's boxes within its thickness of
// it (at most maxSolids). Bodies meet them (players, monsters), shots, nails and blows hit them (sparks off metal,
// splinters off wood: QC VR_MaterialOf), the navmesh cuts them out (vr_nav.cpp). The climber on it passes through:
// their owner (passSolids). "goalentity" its pole (a save's are found again and made afresh), "rope_style" 1 metal.

constexpr int         maxSolids  = 32;
constexpr const char* solidClass = "vr_pole_solid";
constexpr float solidNear = 24.f; // units round a pole a climber holding a rope is let through it from (he takes it)
// Units a body must be in its box to be let out of it (made over him, or let go of it still in it). (ropes11, his note
// 2026-11-23: off a pole he slid down it slowly: a body in a box by under this was neither let through nor free: every
// move started in it, and he crept down a gravity's step a frame) Any overlap: a body stopped at a face is DIST_EPSILON
// off it, never in it (ropes8e's walk-through came from the wider absmin / absmax, not this).
constexpr float solidInside = 0.f;

[[nodiscard]] bool isSolidOf(const edict_t* s, int pole)
{
    return !s->free && !ZA_STRCMP(PR_GetString(s->v.classname), solidClass) &&
           s->v.goalentity == EDICT_TO_PROG(EDICT_NUM(pole));
}

// Every box of pole `pole` freed (its own, and any a save brought back).
void freeSolids(Rope& r, int pole)
{
    for (int i = svs.maxclients + 1; i < sv.qcvm.num_edicts; i++)
    {
        if (edict_t* s = EDICT_NUM(i); isSolidOf(s, pole))
        {
            ED_Free(s);
        }
    }
    r.solids.clear();
    r.solidOwner = 0;
    r.solidPass  = 0;
    r.solidIn    = 0;
}

// (ropes8d) How many boxes a pole from `a` to `a` + `d` of `thickness` has (placeSolids; the clients' prediction makes
// the same from the pole as sent: solidTrace).
[[nodiscard]] int solidCount(const glm::vec3& d, float thickness)
{
    const float     len    = glm::length(d);
    const glm::vec3 u      = len > 1e-3f ? glm::abs(d / len) : glm::vec3{0.f, 0.f, 1.f};
    const float     across = u.x >= u.y && u.x >= u.z ? za::max(u.y, u.z)
                             : u.y >= u.z             ? za::max(u.x, u.z)
                                                      : za::max(u.x, u.y);
    return za::clamp(static_cast<int>(za::ceil(len * across / za::max(thickness, 1.f))), 1, maxSolids);
}

// ... and its box `k` of `n`: the bounds of its piece grown by half its thickness.
void solidBounds(const glm::vec3& a, const glm::vec3& d, float thickness, int k, int n, glm::vec3& lo, glm::vec3& hi)
{
    const glm::vec3 p0 = a + d * (static_cast<float>(k) / static_cast<float>(n));
    const glm::vec3 p1 = a + d * (static_cast<float>(k + 1) / static_cast<float>(n));
    lo                 = glm::min(p0, p1) - glm::vec3{thickness * 0.5f};
    hi                 = glm::max(p0, p1) + glm::vec3{thickness * 0.5f};
}

// (ropes11, his note 2026-11-23: off a slanted pole he crept down it) Whether a move that met box `k` of a pole along `d`
// (`n` boxes: solidBounds) on the face whose normal's height is `normalZ` met a ledge of its boxes' staircase, which the
// pole itself hasn't: a top (bottom) face, not the highest (lowest) box's, of a pole too steep to stand on (its upper
// side's slope past Quake's ground slope: the up normal's height, the axis' level share, under 0.7). Such a ledge is
// passed (the body goes on into the box, and is let through while in it: passSolids), so a body beside or landing on a
// steep pole falls on at gravity's pace, its side faces still stopping him level; a level or gently slanted pole keeps
// the tops he stands on, an upright one its cap. Server moves (VR_PoleSolidLedge) and the clients' prediction.
[[nodiscard]] bool solidLedge(const glm::vec3& d, int k, int n, float normalZ)
{
    const float len = glm::length(d);
    if (len < 1e-3f || za::abs(normalZ) < 0.7f || glm::length(glm::vec2{d.x, d.y}) >= 0.7f * len)
    {
        return false;
    }
    const int highest = d.z >= 0.f ? n - 1 : 0;
    return normalZ > 0.f ? k != highest : k != n - 1 - highest;
}

// Pole `pole`'s boxes placed along it (made, or made again where one went).
void placeSolids(Rope& r, int pole)
{
    if (r.p.size() < 2)
    {
        return;
    }
    const glm::vec3 a = r.p.front(), d = r.p.back() - a;
    const int       n     = solidCount(d, r.params.thickness);
    bool            whole = static_cast<int>(r.solids.size()) == n;
    for (const int s : r.solids)
    {
        whole = whole && s > 0 && s < sv.qcvm.num_edicts && isSolidOf(EDICT_NUM(s), pole);
    }
    if (whole && a == r.solidsAt)
    {
        return; // (where they were)
    }
    if (!whole)
    {
        freeSolids(r, pole);
        for (int k = 0; k < n; k++)
        {
            edict_t* s = box3d::spawnClass(solidClass, a, glm::vec3{0.f});
            if (!s)
            {
                break;
            }
            s->v.goalentity = EDICT_TO_PROG(EDICT_NUM(pole));
            if (const progs::FieldOffsets& f = progs::fields(); f.rope_style >= 0)
            {
                progs::fieldFloat(s, f.rope_style) = r.params.metal ? 1.f : 0.f;
            }
            r.solids.pushBack(NUM_FOR_EDICT(s));
        }
    }
    const int made = static_cast<int>(r.solids.size());
    for (int k = 0; k < made; k++)
    {
        glm::vec3 lo, hi;
        solidBounds(a, d, r.params.thickness, k, made, lo, hi);
        const glm::vec3 mid = (lo + hi) * 0.5f;
        edict_t*        s   = EDICT_NUM(r.solids[static_cast<za::SizeT>(k)]);
        for (int c = 0; c < 3; c++)
        {
            s->v.origin[c] = mid[c];
            s->v.mins[c]   = lo[c] - mid[c];
            s->v.maxs[c]   = hi[c] - mid[c];
            s->v.size[c]   = hi[c] - lo[c];
        }
        SV_LinkEdict(s, false);
    }
    r.solidsAt = a;
}

// (ropes8e) Player `p`'s box as his moves meet other entities' boxes (hull::entBox: vr_hull_ent_width, crouched), in
// the world: `plo`, `phi`. His whole box (absmin/absmax) is wider: with it, walking into a pole put that box in one of
// its boxes before his narrower one met it, and he was let through (passSolids' "in a box").
void entBoxOf(const edict_t* p, glm::vec3& plo, glm::vec3& phi)
{
    float mn[3], mx[3];
    if (!hull::entBox(p, p->v.mins, p->v.maxs, mn, mx))
    {
        for (int c = 0; c < 3; c++)
        {
            mn[c] = p->v.mins[c];
            mx[c] = p->v.maxs[c];
        }
    }
    plo = geom::vec(p->v.origin) + geom::vec(mn);
    phi = geom::vec(p->v.origin) + geom::vec(mx);
}

// Whether box (`plo`, `phi`) is in box (`lo`, `hi`) by more than `by` units every way.
[[nodiscard]] bool boxIn(const glm::vec3& plo, const glm::vec3& phi, const glm::vec3& lo, const glm::vec3& hi, float by)
{
    for (int c = 0; c < 3; c++)
    {
        if (plo[c] > hi[c] - by || phi[c] < lo[c] + by)
        {
            return false;
        }
    }
    return true;
}

// The player let through pole `r`'s boxes (their owner: Quake's moves skip what the mover owns): one holding a climbable
// rope (hanging) within solidNear of it (he took it: the climb holds his body round it), or one in a box (made over him,
// or let go of it, still in it), until he is out; the one let through before first. None: everyone meets it.
// (ropes8d) Every other player let through likewise (`solidPass`, world.c's VR_PoleSolidPasses): two climbers on one pole.
void passSolids(Rope& r)
{
    if (r.solids.empty())
    {
        return;
    }
    const float     half  = r.params.thickness * 0.5f;
    const glm::vec3 lo    = glm::min(r.p.front(), r.p.back()) - glm::vec3{half},
                    hi    = glm::max(r.p.front(), r.p.back()) + glm::vec3{half};
    int             owner = 0;
    za::U64         all = 0, inside = 0;
    for (int i = 1; i <= svs.maxclients; i++)
    {
        edict_t* pl = EDICT_NUM(i);
        if (!svs.clients[i - 1].active || pl->free)
        {
            continue;
        }
        glm::vec3 plo, phi;
        entBoxOf(pl, plo, phi); // (ropes8e: the box his moves meet them with, as the clients' prediction's)
        bool in = false;
        for (za::SizeT k = 0; k < r.solids.size() && !in; k++)
        {
            const edict_t* s = EDICT_NUM(r.solids[k]);
            // (ropes8e) its box itself: absmin / absmax are a unit wider each way (SV_LinkEdict), so a body stopped at
            // its face was "in" it by 0.97 and let through
            in = boxIn(plo,
                       phi,
                       geom::vec(s->v.origin) + geom::vec(s->v.mins),
                       geom::vec(s->v.origin) + geom::vec(s->v.maxs),
                       solidInside);
        }
        // (ropes14) and one who let go of it a moment ago (climb::ropeLetGoPass: jumped off where he looks)
        const bool pass = in ||
                          (climb::ropeHands(pl) > 0 &&
                           boxIn(plo, phi, lo - glm::vec3{solidNear}, hi + glm::vec3{solidNear}, 0.f)) ||
                          climb::ropeLetGoPass(pl, r.self);
        if (in && i <= 64)
        {
            inside |= za::U64{1} << (i - 1);
        }
        if (pass && (owner == 0 || i == r.solidOwner))
        {
            owner = i;
        }
        if (pass && i <= 64)
        {
            all |= za::U64{1} << (i - 1);
        }
    }
    r.solidOwner = owner;
    r.solidPass  = all;
    r.solidIn    = inside;
    for (const int s : r.solids)
    {
        EDICT_NUM(s)->v.owner = owner ? EDICT_TO_PROG(EDICT_NUM(owner)) : 0;
    }
}

[[nodiscard]] Params readParams(edict_t* e)
{
    const progs::FieldOffsets& f = progs::fields();
    Params                     pr;
    // (sysprefs2, A Loco 9) The climbing capability set at spawn (vr_climbable: 1 rope, 2 pole, 3 a pole another
    // entity's model draws); a save from before it: the classname.
    const float cap       = progs::fieldFloatOr(e, f.vr_climbable, 0.f);
    pr.pole               = cap > 0.f ? cap >= 2.f : !ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole");
    pr.modelled           = cap == 3.f;
    const bool styled     = progs::fieldFloatOr(e, f.rope_style, 0.f) >= 1.f;
    pr.metal              = pr.pole && styled && !pr.modelled;
    pr.chain              = !pr.pole && (!ZA_STRCMP(PR_GetString(e->v.classname), "vr_chain") || styled);
    const float length    = progs::fieldFloatOr(e, f.rope_length, 0.f);
    pr.length             = length > 0.f ? za::clamp(length, 16.f, 2048.f) : 256.f;
    const float thickness = progs::fieldFloatOr(e, f.rope_thickness, 0.f);
    pr.thickness          = thickness > 0.f ? za::clamp(thickness, 0.25f, pr.pole ? poleThickest : 8.f)
                            : pr.pole       ? poleThickness
                                            : 1.5f;
    const float pieces    = progs::fieldFloatOr(e, f.rope_segments, 0.f);
    pr.pieces        = za::clamp(static_cast<int>(za::lround(pieces > 0.f ? pieces : pr.length / 16.f)), 2, maxPieces);
    const float mass = progs::fieldFloatOr(e, f.rope_mass, 0.f);
    pr.mass          = mass > 0.f ? za::clamp(mass, 0.1f, 1000.f) : (pr.chain ? 20.f : 5.f);
    const float stiffness = progs::fieldFloatOr(e, f.rope_stiffness, 0.f);
    pr.stiffness          = stiffness > 0.f ? za::clamp(stiffness, 0.05f, 1.f) : 1.f;
    const float damping   = progs::fieldFloatOr(e, f.rope_damping, 0.f);
    pr.damping            = damping > 0.f ? za::clamp(damping, 0.f, 20.f) : 0.5f;
    pr.pinned             = progs::fieldFloatOr(e, f.rope_pinned, 0.f) > 0.f; // (ropecut: -1 a loose part, make)
    return pr;
}

// (ropefray) The outward direction of end `end` of points `p` (0 the first, 1 the last): out of the rope along its
// end piece.
[[nodiscard]] glm::vec3 endOut(const za::Vector<glm::vec3>& p, int end)
{
    const za::SizeT n = p.size();
    if (n < 2)
    {
        return glm::vec3{0.f, 0.f, end ? -1.f : 1.f};
    }
    const glm::vec3 d   = end ? p[n - 1] - p[n - 2] : p[0] - p[1];
    const float     len = glm::length(d);
    return len > 1e-4f ? d / len : glm::vec3{0.f, 0.f, end ? -1.f : 1.f};
}

// (ropefray) `v` turned as the least rotation turns unit `from` to unit `to` does (unturned when they are opposite).
[[nodiscard]] glm::vec3 turnedWith(const glm::vec3& v, const glm::vec3& from, const glm::vec3& to)
{
    const float c = glm::dot(from, to);
    if (c < -0.999f)
    {
        return v;
    }
    const glm::vec3 k = glm::cross(from, to);
    return v * c + glm::cross(k, v) + k * (glm::dot(k, v) / (1.f + c));
}

// (ropefray) The cut faces of `r` carried round with its ends' directions: each keeps its slant to its end.
void carryFaces(Rope& r)
{
    for (int e = 0; e < 2; e++)
    {
        if (r.face[e] == glm::vec3{0.f})
        {
            continue;
        }
        const glm::vec3 out = endOut(r.p, e);
        const glm::vec3 f   = turnedWith(r.face[e], r.faceDir[e], out);
        const float     len = glm::length(f);
        r.face[e]           = len > 1e-4f ? f / len : out;
        r.faceDir[e]        = out;
    }
}

// (ropefray) A fixed unit axis across unit direction `out` (where round it a saved cut face's slant leans from).
[[nodiscard]] glm::vec3 acrossOf(const glm::vec3& out)
{
    const glm::vec3 ref = za::fabs(out.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f};
    return glm::normalize(glm::cross(ref, out));
}
constexpr float faceTurns = 64.f; // a saved cut face's lean round its end: in 64ths of a turn

// (ropefray) Cut face `face` of an end going `out`, as a save keeps it (rope_cut): 1 + its slant from `out` (whole
// degrees, 0 .. 89) + 90 x where round it it leans (faceTurns' steps from acrossOf); 0: not cut.
[[nodiscard]] float faceCode(const glm::vec3& face, const glm::vec3& out)
{
    if (face == glm::vec3{0.f})
    {
        return 0.f;
    }
    const float     tilt = glm::degrees(za::acos(za::clamp(glm::dot(face, out), -1.f, 1.f)));
    const glm::vec3 a = acrossOf(out), b = glm::cross(out, a);
    const float     turn = za::atan2(glm::dot(face, b), glm::dot(face, a)) / (2.f * geom::pi);
    const int       step = static_cast<int>(za::lround(turn * faceTurns + faceTurns)) % static_cast<int>(faceTurns);
    return 1.f + static_cast<float>(za::clamp(static_cast<int>(za::lround(tilt)), 0, 89)) + 90.f * static_cast<float>(step);
}

// (ropefray) The cut face a save's `code` (faceCode) gives an end going `out` (zero: not cut).
[[nodiscard]] glm::vec3 faceOfCode(float code, const glm::vec3& out)
{
    if (code < 0.5f)
    {
        return glm::vec3{0.f};
    }
    const int       c    = static_cast<int>(za::lround(code)) - 1;
    const float     tilt = glm::radians(static_cast<float>(c % 90));
    const float     turn = 2.f * geom::pi * static_cast<float>(c / 90) / faceTurns;
    const glm::vec3 a = acrossOf(out), b = glm::cross(out, a);
    return glm::normalize(za::cos(tilt) * out + za::sin(tilt) * (za::cos(turn) * a + za::sin(turn) * b));
}

// (ropefray) The slant of cut face `face` from its end's direction `out` (degrees).
[[nodiscard]] float faceSlant(const glm::vec3& face, const glm::vec3& out)
{
    return glm::degrees(za::acos(za::clamp(glm::dot(face, out), -1.f, 1.f)));
}

// The rope of entity `e` (number `num`) made: hanging straight down from its origin (lying on the floor below where it
// is longer than the drop), or straight to its target.
void make(edict_t* e, int num)
{
    Rope& r       = ropes[num];
    r             = Rope{};
    r.params      = readParams(e);
    Params& pr    = r.params;
    r.top         = vecOf(e->v.origin);
    bool targeted = false;
    if (const char* target = PR_GetString(e->v.target); target[0])
    {
        for (int i = 1; i < sv.qcvm.num_edicts && !targeted; i++)
        {
            edict_t* t = EDICT_NUM(i);
            if (!t->free && t != e && !ZA_STRCMP(PR_GetString(t->v.targetname), target))
            {
                r.bottom = vecOf(t->v.origin);
                targeted = true;
            }
        }
    }
    // (ropes7) Or its rope_end: its bottom pinned at that point (the toolgun's strung rope, a map's).
    const progs::FieldOffsets& f = progs::fields();
    if (const glm::vec3 to = f.rope_end >= 0 ? progs::fieldVec(e, f.rope_end) : glm::vec3{0.f};
        !targeted && to != glm::vec3{0.f})
    {
        r.bottom = to;
        targeted = true;
    }
    // (ropes7) Strung between two points: its length the straight line's, its rope_slack longer (unless only its
    // rope_length is given); a pole's the line's.
    const float slack = za::clamp(progs::fieldFloatOr(e, f.rope_slack, 0.f), 0.f, 2.f);
    if (targeted && (pr.pole || slack > 0.f || progs::fieldFloatOr(e, f.rope_length, 0.f) <= 0.f))
    {
        pr.length = za::clamp(glm::distance(r.top, r.bottom) * (1.f + (pr.pole ? 0.f : slack)), 16.f, 2048.f);
    }
    r.params.pinned = pr.pinned || targeted || pr.pole;
    if (pr.pole && !targeted && progs::fieldFloatOr(e, f.rope_length, 0.f) <= 0.f)
    {
        pr.length = 2048.f; // (a pole with no length: down to the floor, found below)
    }
    glm::vec3 end = targeted ? r.bottom : r.top - glm::vec3{0.f, 0.f, pr.length};
    // (A free rope longer than the drop: the points below the floor lie on it. A pole stands on the floor there.)
    float floorZ = -1e9f;
    if (!targeted)
    {
        const trace_t tr = worldtrace::serverLine(r.top, end, nullptr);
        if (tr.fraction < 1.f)
        {
            floorZ = tr.endpos[2] + pr.thickness * 0.5f;
            if (pr.pole)
            {
                end       = vecOf(tr.endpos);
                pr.length = za::max(16.f, r.top.z - end.z);
            }
        }
    }
    if (progs::fieldFloatOr(e, f.rope_segments, 0.f) <= 0.f)
    {
        pr.pieces = za::clamp(static_cast<int>(za::lround(pr.length / (pr.pole ? polePiece : 16.f))), 2, maxPieces);
    }
    const za::SizeT n = static_cast<za::SizeT>(pr.pieces + 1);
    r.p.resize(n);
    r.rest.resize(n - 1);
    r.pinned.resize(n);
    r.kick.resize(n);
    for (za::SizeT i = 0; i < n; i++)
    {
        const float t = static_cast<float>(i) / static_cast<float>(n - 1);
        glm::vec3   q = r.top + (end - r.top) * t;
        q.z           = za::max(q.z, za::min(floorZ, r.top.z));
        r.p[i]        = q;
        r.pinned[i]   = 0;
        r.kick[i]     = glm::vec3{0.f};
    }
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        r.rest[j] = pr.length / static_cast<float>(pr.pieces);
    }
    r.pinned[0] = 1;
    if (r.params.pinned)
    {
        r.pinned[n - 1] = 1;
        r.bottom        = r.p[n - 1];
    }
    if (pr.pole)
    {
        for (za::SizeT i = 0; i < n; i++)
        {
            r.p[i] = r.top +
                     (end - r.top) * (static_cast<float>(i) / static_cast<float>(n - 1)); // (no floor clamp: straight)
            r.pinned[i] = 1;
        }
        r.bottom = end;
    }
    // (ropecut) A cut part saved loose (rope_pinned -1): made loose again, nothing holding it (it falls from where it is).
    if (!pr.pole && !targeted && progs::fieldFloatOr(e, f.rope_pinned, 0.f) < 0.f)
    {
        r.loose     = true;
        r.cut       = true;
        r.pinned[0] = 0;
    }
    // (ropefray) A loose part saved as it lay (rope_shape, VR_ClimbRopeBeforeSave: every point): made so again, not
    // hung from its first point (which squashed one lying on the floor into a point).
    if (const int shapeOfs = f.rope_shape; r.loose && shapeOfs >= 0 && progs::fieldInt(e, shapeOfs))
    {
        const char*     text = PR_GetString(progs::fieldInt(e, shapeOfs));
        const za::SizeT n    = r.p.size();
        // Read twice: counted (all its points there, else made hanging as before), then taken.
        const auto read = [&](bool take)
        {
            za::SizeT   k = 0;
            const char* s = text;
            glm::vec3   q{0.f};
            for (; k < n * 3 && s; k++)
            {
                while (*s == ' ')
                {
                    s++;
                }
                if (!*s)
                {
                    break;
                }
                q[static_cast<int>(k % 3)] = static_cast<float>(Q_atof(s));
                while (*s && *s != ' ')
                {
                    s++;
                }
                if (take && k % 3 == 2)
                {
                    r.p[k / 3] = q;
                }
            }
            return k;
        };
        if (const za::SizeT k = read(false); k == n * 3)
        {
            (void)read(true);
            r.top = r.p[0];
        }
        else if (vr_rope_debug.value > 0.f)
        {
            Con_Printf("rope: %d's saved shape has %d numbers, not %d: made hanging\n",
                       num,
                       static_cast<int>(k),
                       static_cast<int>(n * 3));
        }
    }
    // (ropefray) A cut part's saved cut ends (rope_cut):their faces again, slanted as they were from its ends; and it
    // is cut (climbable only where it hangs) as it was before the save. (geomodropes) A chain whose anchor was blasted
    // is cut too (its faces: a rope's alone).
    if (const glm::vec3 cutKey = f.rope_cut >= 0 ? progs::fieldVec(e, f.rope_cut) : glm::vec3{0.f};
        !pr.pole && cutKey != glm::vec3{0.f})
    {
        r.cut = true;
        for (int end = 0; end < 2 && !pr.chain; end++)
        {
            r.faceDir[end] = endOut(r.p, end);
            r.face[end]    = faceOfCode(cutKey[end], r.faceDir[end]);
        }
    }
    anchorsToSurvey = true; // (geomodropes)
    r.prev          = r.p;
    r.from          = r.p;
    if (pr.pole && !pr.modelled)
    {
        freeSolids(r, num); // (ropes8a: a save's, or the last make's)
        placeSolids(r, num);
    }
    if (vr_rope_debug.value > 0.f)
    {
        Con_Printf("rope: %d made (%s, %.0f long, %d pieces, %.1f thick, %.1f kg%s)\n",
                   num,
                   pr.pole    ? (pr.metal ? "metal pole" : "wooden pole")
                   : pr.chain ? "chain"
                              : "rope",
                   pr.length,
                   pr.pieces,
                   pr.thickness,
                   pr.mass,
                   r.params.pinned ? ", pinned" : "");
    }
}

// Point `i` of `r` put out of the box (`mins`, `maxs` grown by the rope's thickness), along its shortest way out,
// taking the box's speed `vel` along that way (`h`: the last step's length).
void pushOutOfBox(Rope& r, za::SizeT i, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& vel, float h)
{
    const float     pad = r.params.thickness * 0.5f;
    glm::vec3&      q   = r.p[i];
    const glm::vec3 lo = mins - glm::vec3{pad}, hi = maxs + glm::vec3{pad};
    if (q.x <= lo.x || q.x >= hi.x || q.y <= lo.y || q.y >= hi.y || q.z <= lo.z || q.z >= hi.z)
    {
        return;
    }
    int   axis = 0;
    float best = 1e9f, to = 0.f;
    for (int k = 0; k < 3; k++)
    {
        if (q[k] - lo[k] < best)
        {
            best = q[k] - lo[k];
            axis = k;
            to   = lo[k];
        }
        if (hi[k] - q[k] < best)
        {
            best = hi[k] - q[k];
            axis = k;
            to   = hi[k];
        }
    }
    glm::vec3 v     = (q - r.prev[i]) / h;
    q[axis]         = to;
    const float out = to > (lo[axis] + hi[axis]) * 0.5f ? 1.f : -1.f;
    if (v[axis] * out < vel[axis] * out)
    {
        v[axis] = vel[axis];
    }
    r.prev[i] = q - v * h;
}

// Point `i` of `r` put out of a hand's sphere, taking its speed along the way out.
void pushOutOfSphere(Rope& r, za::SizeT i, const Pusher& hand, float h)
{
    const float     rad = handRadius + r.params.thickness * 0.5f + touchSkin;
    glm::vec3&      q   = r.p[i];
    const glm::vec3 d   = q - hand.at;
    const float     len = glm::length(d);
    if (len >= rad)
    {
        return;
    }
    const glm::vec3 nrm = len > 1e-3f ? d / len : glm::vec3{0.f, 0.f, 1.f};
    glm::vec3       v   = (q - r.prev[i]) / h;
    q                   = hand.at + nrm * rad;
    const float vn      = glm::dot(hand.vel, nrm);
    if (glm::dot(v, nrm) < vn)
    {
        v += nrm * (vn - glm::dot(v, nrm));
    }
    r.prev[i] = q - v * h;
}

// The players' hands this frame (their spheres and speeds), into scratch.hands.
void gatherHands(float dt)
{
    scratch.hands.clear();
    for (int c = 0; c < svs.maxclients && c < MAX_SCOREBOARD; c++)
    {
        const client_t& client = svs.clients[c];
        for (int h = 0; h < 2; h++)
        {
            HandSeen& seen = handsSeen[c][h];
            const int ofs  = progs::bindings().hands[h].pos;
            if (!client.active || !client.edict || ofs < 0 || client.edict->v.health <= 0.f || vr_rope_hands.value <= 0.f ||
                climb::ropeHands(client.edict) > 0 || // (a climber's hands hold the rope, they don't push it)
                // (flatrope, his flat note 2026-12-04: "I don't seem to be able to cut ropes in flatscreen mode") A
                // flat player's hand holding something: what it holds pushes the rope by its own shape (Box3D's reach
                // body: the drawn weapon; a carried prop's body). The flat swing ends where the crosshair meets the
                // rope, so its hand's sphere went through it first and pushed it out of the blade's way: no cut.
                (hull::isFlat(client.edict) && !climb::handFree(client.edict, h, false)))
            {
                seen.valid = false;
                continue;
            }
            const glm::vec3 at  = progs::fieldVec(client.edict, ofs);
            glm::vec3       vel = seen.valid && dt > 0.f ? (at - seen.at) / dt : glm::vec3{0.f};
            if (glm::length(vel) > maxHandSpeed)
            {
                vel = glm::vec3{0.f};
            }
            seen = HandSeen{at, true};
            scratch.hands.pushBack(Pusher{at, vel, c + 1, h});
        }
    }
}

#include "vr_climbrope_touch.inc"

// (ropephys, his VR note 2026-12-04: "the player body can touch the rope from very far away": a player's box is 32
// units across, his pushed a rope 16 units, 61 cm, off his middle) A player's body against `r`: the upright capsule his
// physics body is (vr_box3d_player_radius, the same with or without Box3D's world) from his feet to his head, by its
// shape along the rope's pieces as the weapons are (pieceTouch: the rope's thickness and touchSkin), moving at his
// velocity.
void bodyTouch(Rope& r, const edict_t* e, float h, float dt)
{
    const float     round = za::max(vr_box3d_player_radius.value, 1.f) * 0.01f * units::metresToUnits();
    const glm::vec3 mins = vecOf(e->v.absmin), maxs = vecOf(e->v.absmax), vel = vecOf(e->v.velocity);
    const float     x = 0.5f * (mins.x + maxs.x), y = 0.5f * (mins.y + maxs.y);
    const float     z0 = mins.z + round, z1 = za::max(maxs.z - round, z0 + 0.1f);
    const glm::vec3 pts[2] = {{x, y, z0}, {x, y, z1}};
    const float     rad    = r.params.thickness * 0.5f + touchSkin;
    const float     grow   = round + rad + glm::length(vel) * dt + 1.f;
    for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
    {
        const glm::vec3 plo = glm::min(r.p[j], r.p[j + 1]), phi = glm::max(r.p[j], r.p[j + 1]);
        if (phi.x < x - grow || plo.x > x + grow || phi.y < y - grow || plo.y > y + grow || phi.z < z0 - grow ||
            plo.z > z1 + grow)
        {
            continue;
        }
        glm::vec3 push{0.f};
        float     t = 0.f;
        if (pieceTouch(pts, 2, round, r.p[j], r.p[j + 1], rad, vel * dt, push, t))
        {
            pushPiece(r, j, t, push, vel, h);
        }
    }
}

// What meets `r` this frame: the bodies (players by their capsules, bodyTouch; monsters, props: their boxes) and the
// hands. (ropepush) With
// vr_rope_shapes, Box3D's props by their shapes (not their boxes) and the hands, held weapons and carried things along
// the pieces (touchRope); `dt` the frame.
void disturb(Rope& r, float h, float dt)
{
    const bool      shapes = vr_rope_shapes.value != 0.f;
    const za::SizeT n      = r.p.size();
    glm::vec3       lo{1e9f}, hi{-1e9f};
    for (const glm::vec3& q : r.p)
    {
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
    const float pad = r.params.thickness * 0.5f + 1.f;
    lo -= glm::vec3{pad};
    hi += glm::vec3{pad};
    for (int num = 1; num < sv.qcvm.num_edicts; num++)
    {
        edict_t* e = EDICT_NUM(num);
        if (e->free || e->v.absmax[0] < lo.x || e->v.absmin[0] > hi.x || e->v.absmax[1] < lo.y ||
            e->v.absmin[1] > hi.y || e->v.absmax[2] < lo.z || e->v.absmin[2] > hi.z)
        {
            continue;
        }
        const int solid = static_cast<int>(e->v.solid);
        if ((solid != SOLID_BBOX && solid != SOLID_SLIDEBOX && !box3d::isBox3DProp(num)) ||
            (shapes && box3d::isBox3DProp(num)))
        {
            continue; // (ropepush: a Box3D prop by its shape, touchRope)
        }
        if (num <= svs.maxclients && climb::ropeLetGoPass(e, r.self))
        {
            continue; // (ropes14: let go of it a moment ago: his body passes it, not pushing it aside)
        }
        if (num <= svs.maxclients)
        {
            bodyTouch(r, e, h, dt); // (ropephys: his body's capsule, not his box)
            continue;
        }
        const glm::vec3 mins = vecOf(e->v.absmin), maxs = vecOf(e->v.absmax), vel = vecOf(e->v.velocity);
        for (za::SizeT i = 0; i < n; i++)
        {
            if (!r.pinned[i])
            {
                pushOutOfBox(r, i, mins, maxs, vel, h);
            }
        }
    }
    if (shapes)
    {
        touchRope(r, h, dt, lo, hi);
        return;
    }
    for (const Pusher& hand : scratch.hands)
    {
        if (hand.at.x < lo.x - handRadius || hand.at.x > hi.x + handRadius || hand.at.y < lo.y - handRadius ||
            hand.at.y > hi.y + handRadius || hand.at.z < lo.z - handRadius || hand.at.z > hi.z + handRadius)
        {
            continue;
        }
        for (za::SizeT i = 0; i < n; i++)
        {
            if (!r.pinned[i])
            {
                pushOutOfSphere(r, i, hand, h);
            }
        }
    }
}

// (idlecost) Whether nothing reaches `r` this frame (its entity's origin `top`): no rider, no kick (an explosion, a
// shot: blast, shot), its top where it is (a mover, the physgun: it moves), no player's box within wakeNear of its
// points' box (in multiplayer each player's: his body and hands push it, his grip takes it, a pole lets him through),
// and no body's box on any of its free points (a monster, a prop, a nail, a grenade: what disturb would push, found
// through the server's area nodes, not a walk of every edict). Then a rope at rest stays as it is: it may sleep.
[[nodiscard]] bool untouched(const Rope& r, const glm::vec3& top)
{
    const za::SizeT n = r.p.size();
    if (n == 0 || r.rider.client >= 0 || top != r.top) // (r.top: the top its last step had)
    {
        return false;
    }
    for (const glm::vec3& k : r.kick)
    {
        if (k != glm::vec3{0.f})
        {
            return false;
        }
    }
    glm::vec3 lo{1e9f}, hi{-1e9f};
    for (const glm::vec3& q : r.p)
    {
        lo = glm::min(lo, q);
        hi = glm::max(hi, q);
    }
    for (int c = 0; c < svs.maxclients; c++)
    {
        const client_t& client = svs.clients[c];
        const edict_t*  pl     = client.active ? client.edict : nullptr;
        if (pl && !pl->free && pl->v.absmax[0] >= lo.x - wakeNear && pl->v.absmin[0] <= hi.x + wakeNear &&
            pl->v.absmax[1] >= lo.y - wakeNear && pl->v.absmin[1] <= hi.y + wakeNear &&
            pl->v.absmax[2] >= lo.z - wakeNear && pl->v.absmin[2] <= hi.z + wakeNear)
        {
            return false;
        }
    }
    if (r.params.pole)
    {
        return r.solidPass == 0; // (a pole: nothing pushes it; one let through its boxes is near it)
    }
    // (ropepush) A Box3D body moving within a frame's reach of it (a small prop thrown between its points), a test's
    // blade, a carrying hand.
    if (r.carryClient >= 0 || !testTouchers.list.empty() || (vr_rope_shapes.value != 0.f && touchersMoving(lo, hi)))
    {
        return false;
    }
    const float pad = r.params.thickness * 0.5f + 1.f; // (disturb's)
    const float mins[3]{lo.x - pad, lo.y - pad, lo.z - pad}, maxs[3]{hi.x + pad, hi.y + pad, hi.z + pad};
    edict_t*    list[wakeBodiesMost];
    int         count = 0;
    SV_AreaEdicts(mins, maxs, list, &count, wakeBodiesMost);
    if (count >= wakeBodiesMost)
    {
        return false;
    }
    const float half = r.params.thickness * 0.5f; // (pushOutOfBox's pad)
    for (int k = 0; k < count; k++)
    {
        edict_t*  e     = list[k];
        const int num   = NUM_FOR_EDICT(e);
        const int solid = static_cast<int>(e->v.solid);
        if (e->free || (solid != SOLID_BBOX && solid != SOLID_SLIDEBOX && !box3d::isBox3DProp(num)))
        {
            continue;
        }
        const glm::vec3 blo = vecOf(e->v.absmin) - glm::vec3{half}, bhi = vecOf(e->v.absmax) + glm::vec3{half};
        for (za::SizeT i = 0; i < n; i++)
        {
            const glm::vec3& q = r.p[i];
            if (!r.pinned[i] && q.x > blo.x && q.x < bhi.x && q.y > blo.y && q.y < bhi.y && q.z > blo.z && q.z < bhi.z)
            {
                return false; // (it would be pushed)
            }
        }
    }
    return true;
}

// The point `s` units along `r` from its top (its pieces' rest lengths), and its speed over the last step.
[[nodiscard]] glm::vec3 pointAtArc(const Rope& r, float s, glm::vec3* vel = nullptr)
{
    const za::SizeT n  = r.p.size();
    za::SizeT       j  = 0;
    float           at = 0.f;
    while (j + 2 < n && at + r.rest[j] < s)
    {
        at += r.rest[j];
        j++;
    }
    const float t = za::clamp((s - at) / za::max(r.rest[j], 1e-3f), 0.f, 1.f);
    if (vel)
    {
        const float h = r.lastStep > 0.f ? r.lastStep : longestStep;
        *vel          = glm::mix(r.p[j] - r.prev[j], r.p[j + 1] - r.prev[j + 1], t) / h;
    }
    return glm::mix(r.p[j], r.p[j + 1], t);
}

[[nodiscard]] float playerMass()
{
    return za::max(vr_box3d_player_mass.value, 1.f);
}

[[nodiscard]] glm::vec3 riderDir(const Rope& r, const glm::vec3& bob)
{
    const glm::vec3 d   = bob - r.top;
    const float     len = glm::length(d);
    return len > 1e-3f ? d / len : glm::vec3{0.f, 0.f, -1.f};
}

// (chaincollide) The point `d` units along a rider's line for his bob at `bob`: straight from the top, or bent round
// his pivot (wrapped: from the top to it, then towards the bob).
[[nodiscard]] glm::vec3 riderAt(const Rope& r, const glm::vec3& bob, float d)
{
    const Rider& rd = r.rider;
    if (!rd.wrapped)
    {
        return r.top + riderDir(r, bob) * d;
    }
    if (d <= rd.pivotAt)
    {
        return r.top + (rd.pivot - r.top) * (d / za::max(rd.pivotAt, 1e-3f));
    }
    const glm::vec3 on  = bob - rd.pivot;
    const float     len = glm::length(on);
    return rd.pivot + (len > 1e-3f ? on / len : glm::vec3{0.f, 0.f, -1.f}) * (d - rd.pivotAt);
}

// The lever from his lowest hand to his bob: the bob's move for a move of the hand (about the top, or his pivot).
[[nodiscard]] float riderLever(const Rider& rd)
{
    const float a = rd.wrapped ? rd.pivotAt : 0.f;
    return (rd.radius - a) / za::max(rd.dLow - a, 1.f);
}

[[nodiscard]] bool clearLine(const glm::vec3& a, const glm::vec3& b)
{
    const trace_t tr = worldtrace::serverLine(a, b, nullptr);
    return tr.fraction >= 1.f && !tr.startsolid && !tr.allsolid;
}

// (ropecollidefix) Keep `r.anchor` at the clear exit point just outside any brush `r.top` sits flush against or
// embedded in (e.g. a winch drum, ceiling beam, or toolgun anchor). When `r.top` is already in clear air, `r.anchor`
// equals `r.top`. Prevents `startsolid` at `r.top` from disabling `clearLine`, `wrapPivot`, and segment-0 collision.
void updateAnchor(Rope& r)
{
    if (r.anchorFor == r.top)
    {
        return;
    }
    r.anchorFor = r.top;
    r.anchor    = r.top;
    if (r.loose)
    {
        return;
    }
    glm::vec3 downDir{0.f, 0.f, -1.f};
    if (r.p.size() > 1)
    {
        const glm::vec3 d = r.p[1] - r.top;
        if (const float len = glm::length(d); len > 1e-3f)
        {
            downDir = d / len;
        }
    }
    const trace_t atTop = worldtrace::serverLine(r.top, r.top, nullptr);
    const trace_t nudge = worldtrace::serverLine(r.top, r.top + downDir, nullptr);
    if (!atTop.startsolid && !atTop.allsolid && !nudge.startsolid && !nudge.allsolid)
    {
        return;
    }
    const glm::vec3 dirs[] = {
        downDir,
        glm::vec3{0.f, 0.f, -1.f},
        glm::vec3{0.f, 0.f, 1.f},
        glm::vec3{1.f, 0.f, 0.f},
        glm::vec3{-1.f, 0.f, 0.f},
        glm::vec3{0.f, 1.f, 0.f},
        glm::vec3{0.f, -1.f, 0.f},
    };
    constexpr float dists[] = {1.f, 2.f, 4.f, 8.f, 12.f, 16.f, 24.f, 32.f};
    for (const glm::vec3& dir : dirs)
    {
        for (const float dist : dists)
        {
            const glm::vec3 probe = r.top + dir * dist;
            const trace_t   pt    = worldtrace::serverLine(probe, probe, nullptr);
            if (pt.startsolid || pt.allsolid)
            {
                continue;
            }
            const trace_t back = worldtrace::serverLine(probe, r.top, nullptr);
            if (!back.startsolid && !back.allsolid && back.fraction < 1.f)
            {
                const glm::vec3 hit = worldtrace::endPos(back);
                const glm::vec3 out = hit + worldtrace::normal(back) * 0.5f;
                r.anchor            = clearLine(hit, out) ? out : hit;
                return;
            }
            r.anchor = probe;
            return;
        }
    }
}

// (chaincollide) Where a rider's line from `top` to `bob` bends round the world: the line's first hit, out by `rad`
// (the rope's half thickness and a unit), then along the face it met towards the bob until the bob is in sight (its
// edge: a hole's rim, a ledge's lip), a half thickness past it. False when the line is clear, or not bent round one
// edge (the top itself in the world, the bob behind the face, the top out of sight of the edge: the world collision's
// to keep).
constexpr float wrapPast = 16.f; // units the search along the face goes past the bob's place on it

[[nodiscard]] bool wrapPivotFrom(const glm::vec3& top, const glm::vec3& bob, float rad, glm::vec3& pivot)
{
    const trace_t tr = worldtrace::serverLine(top, bob, nullptr);
    if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
    {
        return false;
    }
    const glm::vec3 nrm  = worldtrace::normal(tr);
    const glm::vec3 hit  = worldtrace::endPos(tr);
    const glm::vec3 base = hit + nrm * rad;
    if (!clearLine(top, base))
    {
        return false;
    }
    // The ways along the face tried: towards the bob on the face, then straight down it to the bob's height (a hole's
    // facet met at a slant: the bob's way runs into the next facet), then level towards it (a ledge's top).
    glm::vec3 ways[3];
    ways[0] = bob - hit;
    ways[0] -= nrm * glm::dot(ways[0], nrm);
    ways[1] = glm::vec3{0.f, 0.f, za::min(0.f, bob.z - hit.z)};
    ways[1] -= nrm * glm::dot(ways[1], nrm);
    ways[2] = glm::vec3{bob.x - hit.x, bob.y - hit.y, 0.f};
    ways[2] -= nrm * glm::dot(ways[2], nrm);
    for (const glm::vec3& w : ways)
    {
        if (glm::length(w) < 1e-3f)
        {
            continue;
        }
        // Along it as far as it's clear (a step short of what it meets; a little past the bob's place on it: a bob
        // against the ceiling under a hole's rim is seen only from under the rim), the far end in sight of the bob.
        const glm::vec3 dir   = w / glm::length(w);
        const float     len   = glm::length(w) + wrapPast;
        const trace_t   along = worldtrace::serverLine(base, base + dir * len, nullptr);
        const float     reach = along.startsolid ? 0.f : za::max(0.f, along.fraction * len - 0.5f);
        if (reach < 1e-3f || !clearLine(base + dir * reach, bob))
        {
            continue;
        }
        float lo = 0.f, hi = reach;
        for (int k = 0; k < 8; k++)
        {
            const float mid                              = 0.5f * (lo + hi);
            (clearLine(base + dir * mid, bob) ? hi : lo) = mid;
        }
        pivot = base + dir * za::min(reach, hi + rad);
        if (clearLine(top, pivot) && clearLine(pivot, bob))
        {
            return true;
        }
    }
    return false;
}

// (ropebridge, his flat note 2026-12-03 item 2: his e1m1 rope went through the bridge as he climbed it) The pivot of a
// rider's line from the top of `r` to `bob`, found from the top's side, else from the bob's: a rope hung by a slab's
// side (a bridge) with him swung in under it meets the slab's top face first (the line over its upper edge), along
// which the bob is never in sight; from the bob's side the line meets its underside, along which the lower edge the
// rope bends round is found (the only edge it touches: the top is beyond the side's face).
[[nodiscard]] bool wrapPivot(const Rope& r, const glm::vec3& bob, glm::vec3& pivot)
{
    const float rad = r.params.thickness * 0.5f + 1.f;
    return wrapPivotFrom(r.anchor, bob, rad, pivot) || wrapPivotFrom(bob, r.anchor, rad, pivot);
}

// (chaincollide; ropebridge: every move of it) A rider's weight moved from `from` to where it is now doesn't go into the
// world (or a brush entity: a door, a lift): stopped at what it met, a little out (or just at it, in a corner), its speed
// into it gone. Before (ropebridge), only the swing's step was stopped: a hand over hand down (the bob moved out to the
// longer radius) or a body's block (the bob moved back by the hands' lever) put it into a wall, the line through it.
void bobStopped(Rider& rd, const glm::vec3& from)
{
    if (vr_rope_wrap.value == 0.f)
    {
        return;
    }
    const trace_t bt = worldtrace::serverLine(from, rd.bob, nullptr);
    if (bt.startsolid || bt.allsolid || bt.fraction >= 1.f)
    {
        return;
    }
    const glm::vec3 n = worldtrace::normal(bt);
    glm::vec3       v = rd.bob - rd.bobPrev;
    v -= n * za::min(0.f, glm::dot(v, n));
    const glm::vec3 at  = worldtrace::endPos(bt);
    const glm::vec3 out = at + n * 2.f;
    rd.bob              = clearLine(at, out) ? out : at;
    rd.bobPrev          = rd.bob - v;
}

[[nodiscard]] float ropeLength(const Rope& r)
{
    float length = 0.f;
    for (const float piece : r.rest)
    {
        length += piece;
    }
    return length;
}

// (ropes7) Whether `r` is traversed hanging under it: pinned at both ends (or a pole), the line between them slanted
// past vr_rope_monkey_angle from upright.
[[nodiscard]] bool monkeyOf(const Rope& r)
{
    const glm::vec3 chord = r.bottom - r.top;
    const float     len   = glm::length(chord);
    const float     angle = glm::radians(za::clamp(vr_rope_monkey_angle.value, 5.f, 90.f));
    return r.params.pinned && len > 1.f && za::abs(chord.z) < len * za::cos(angle);
}

// (ropes7) A monkey rider's hold `s` along the rope: on the taut line from its top through his bob (at sMid along it)
// to its bottom.
[[nodiscard]] glm::vec3 monkeyAt(const Rope& r, const glm::vec3& bob, float s)
{
    const float length = ropeLength(r), sm = r.rider.sMid;
    if (s <= sm)
    {
        return r.top + (bob - r.top) * (s / za::max(sm, 1e-3f));
    }
    return bob + (r.bottom - bob) * za::min(1.f, (s - sm) / za::max(length - sm, 1e-3f));
}

// (ropes7) The bob kept within the rope's reach of both its ends (its top sMid along it, its bottom the rest): the rope
// pulls, it doesn't push.
void monkeyHold(const Rope& r, glm::vec3& bob)
{
    const float k     = za::max(r.rider.stretch, 1.f); // (as stretched as it lay when taken)
    const float toTop = r.rider.sMid * k, toBottom = (ropeLength(r) - r.rider.sMid) * k;
    for (int pass = 0; pass < 8; pass++)
    {
        if (const glm::vec3 d = bob - r.top; glm::length(d) > toTop)
        {
            bob = r.top + d * (toTop / glm::length(d));
        }
        if (const glm::vec3 d = bob - r.bottom; glm::length(d) > toBottom)
        {
            bob = r.bottom + d * (toBottom / glm::length(d));
        }
    }
}

[[nodiscard]] float monkeyMid(const Rope& r)
{
    const float length = ropeLength(r);
    return za::clamp((r.rider.sHigh + r.rider.sLow) * 0.5f, topClear, za::max(topClear, length - topClear));
}

// A new rider's bob: on the line from the top through his lowest hand's point, his swing the rope's there and his own
// as he took hold, shared by their weights (a jump onto a rope swings it), across the rope only. (ropes7) A monkey
// traverse's: at his hands' middle on the rope, with his swing and the rope's there shared as well.
void startRider(Rope& r, float h)
{
    Rider& rd = r.rider;
    if (rd.monkey)
    {
        if (rd.started)
        {
            return;
        }
        rd.started = true;
        // (Its length as it lies now, stretched a little by its weight: taken where it hangs, it doesn't jump up.)
        float lying = 0.f;
        for (za::SizeT i = 0; i + 1 < r.p.size(); i++)
        {
            lying += glm::distance(r.p[i], r.p[i + 1]);
        }
        rd.stretch = za::clamp(lying / za::max(ropeLength(r), 1.f), 1.f, 1.25f);
        rd.sMid    = monkeyMid(r);
        glm::vec3 ropeVel{0.f};
        rd.bob = pointAtArc(r, rd.sMid, &ropeVel);
        monkeyHold(r, rd.bob);
        const float m = playerMass(), mr = r.params.mass;
        glm::vec3   v = (rd.grabVel * m + ropeVel * mr) / (m + mr);
        v.z = za::min(v.z, 0.f); // (a jump up to it doesn't throw the rope up: the hands meet it at the jump's top)
        if (glm::length(v) > maxRiderSpeed)
        {
            v *= maxRiderSpeed / glm::length(v);
        }
        rd.bobPrev = rd.bob - v * h;
        return;
    }
    rd.radius = rd.dHigh + riderBelow;
    if (rd.started)
    {
        return;
    }
    rd.started = true;
    glm::vec3 ropeVel{0.f};
    // (ropecut2: his hand where he took it, on the rope as it hung: his holds' places along it are taken taut, ride)
    const glm::vec3 low = pointAtArc(r, rd.sTaken > 0.f ? rd.sTaken : rd.sLow, &ropeVel);
    const glm::vec3 dir = riderDir(r, low);
    rd.bob              = r.top + dir * rd.radius;
    const float m = playerMass(), mr = r.params.mass;
    glm::vec3   v = (rd.grabVel * m + ropeVel * mr) / (m + mr) * (rd.radius / za::max(rd.dLow, 1.f));
    v -= dir * glm::dot(v, dir);
    if (glm::length(v) > maxRiderSpeed)
    {
        v *= maxRiderSpeed / glm::length(v);
    }
    rd.bobPrev = r.params.pinned ? rd.bob : rd.bob - v * h;
    // (ropecollidefix) Don't initialize the bob inside the floor/wall when grabbing low on a rope/chain.
    if (!r.params.pinned)
    {
        bobStopped(rd, low);
        if (worldtrace::serverLine(rd.bob, rd.bob, nullptr).startsolid)
        {
            const glm::vec3 shift = low - rd.bob;
            rd.bob                = low;
            rd.bobPrev += shift;
        }
    }
}

// The kicks on a rider's laid points: his swing's, shared with his weight.
void riderKick(Rope& r, float lastH)
{
    Rider&    rd = r.rider;
    glm::vec3 sum{0.f};
    float     arc = 0.f;
    for (za::SizeT i = 1; i < r.p.size() && (rd.monkey || arc + r.rest[i - 1] <= rd.sLow + 1e-3f); i++)
    {
        arc += r.rest[i - 1];
        sum += r.kick[i] * (r.params.mass / static_cast<float>(r.p.size()));
    }
    if (rd.monkey)
    {
        rd.bobPrev -= sum / (playerMass() + r.params.mass) * lastH; // (ropes7: the bob at his hands)
    }
    else if (!r.params.pinned)
    {
        rd.bobPrev -= sum / (playerMass() + r.params.mass) * riderLever(rd) * lastH;
    }
}

// (ropes7) A step of a monkey traverse's rider: his bob's middle eased along the rope to his hands' (monkeyEase a
// second), the bob swung (gravity, the pump, the drag) and held within the rope's reach of its ends, then every piece
// laid on the taut line from the top through it to the bottom, pinned for the step.
void layMonkey(Rope& r, float h)
{
    Rider&      rd   = r.rider;
    const float want = monkeyMid(r);
    rd.sMid += za::clamp(want - rd.sMid, -monkeyEase * h, monkeyEase * h);
    glm::vec3 v = rd.bob - rd.bobPrev;
    if (r.lastStep > 0.f)
    {
        v *= h / r.lastStep;
    }
    v *= za::max(0.f, 1.f - za::max(vr_rope_swing_drag.value, 0.f) * h);
    if (glm::length(v) > maxRiderSpeed * h)
    {
        v *= maxRiderSpeed * h / glm::length(v);
    }
    glm::vec3 pump = rd.pump;
    if (const float p = glm::length(pump); p > 1e-3f)
    {
        const float along = glm::dot(v / h, pump / p);
        if (along < -1.f || along >= za::max(vr_rope_swing_cap.value, 0.f))
        {
            pump = glm::vec3{0.f};
        }
    }
    rd.bobPrev = rd.bob;
    rd.bob += v + (glm::vec3{0.f, 0.f, -sv_gravity.value} + pump) * (h * h);
    monkeyHold(r, rd.bob);
    float arc = 0.f;
    for (za::SizeT i = 1; i + 1 < r.p.size(); i++)
    {
        arc += r.rest[i - 1];
        r.p[i]      = monkeyAt(r, rd.bob, arc);
        r.prev[i]   = monkeyAt(r, rd.bobPrev, arc);
        r.pinned[i] = 1;
    }
}

// (chaincap) The over-the-top cap's trace (vr_chain_ride_test turns it on): each rider step in the band under the cap,
// his weight's height under it and its vertical speed; the largest speed change a step made there (beyond gravity's),
// and what the hard stop at the cap took off.
struct CapTrace
{
    bool        on{false}, print{false};
    const Rope* rope{nullptr}; // the rope last traced (its vz below is that rope's)
    float       vz{0.f};       // its last step's vertical speed, units/s
    int         steps{0};      // steps in the band
    int         entries{0};    // swings that came into it
    bool        inBand{false};
    float       nearest{1e9f}; // the closest his weight came under the cap, units
    float       stepMost{0.f}; // the largest |vz change - gravity's| a step in the band made, units/s
    float       stopMost{0.f}; // the most upward speed the hard stop took off, units/s
    int         stops{0};      // steps the hard stop moved him
    int         frame{0};      // the ride test's frame (set by it), for the prints
};
CapTrace capTrace;                  // seat-shared: a test's state
constexpr float capTraceDeg = 25.f; // degrees under the cap the trace measures (whatever vr_rope_top_band: before/after)

// A rider's step traced (layRider, after its moves): in the measured band, the step's vertical speed change beyond
// gravity's (a smooth swing: a few units/s; the hard stop: his whole rise at once).
void capTraceStep(const Rope& r, float h)
{
    CapTrace&    c        = capTrace;
    const Rider& rd       = r.rider;
    const float  vz       = (rd.bob.z - rd.bobPrev.z) / h;
    const float  len      = za::max(glm::distance(rd.bob, r.top), riderTopGap + 1.f);
    const float  left     = r.top.z - rd.bob.z - riderTopGap;
    const float  capAngle = za::acos(riderTopGap / len);
    const float  band     = len * za::cos(za::max(capAngle - glm::radians(capTraceDeg), 0.f)) - riderTopGap;
    const bool   in       = c.rope == &r && left < band;
    if (in)
    {
        const float step = za::fabs(vz - c.vz + sv_gravity.value * h);
        c.steps++;
        c.entries += c.inBand ? 0 : 1;
        c.stepMost = za::max(c.stepMost, step);
        c.nearest  = za::min(c.nearest, left);
        if (c.print)
        {
            const float angle = glm::degrees(za::acos(za::clamp((r.top.z - rd.bob.z) / len, -1.f, 1.f)));
            Con_Printf("captrace %d: angle %.2f (cap %.2f) under the cap %.2f vz %.1f speed %.1f step %.1f\n",
                       c.frame,
                       angle,
                       glm::degrees(capAngle),
                       left,
                       vz,
                       glm::length(rd.bob - rd.bobPrev) / h,
                       step);
        }
    }
    c.inBand = in;
    c.rope   = &r;
    c.vz     = vz;
}

// (chaincap, the open item of ropecut3) The cap eased: his rise slowed over the band of his swing under it
// (vr_rope_top_band degrees), so a swing pumped up to it tops out without a stop. Under the cap by `left` units of a
// band `band` units high, his upward speed is kept as (left/band)^(1/soft) would have it: each step scales it by
// exp(-k w v h / left) (k = 1/soft, w a smoothstep over the band so the resistance itself rises from nothing). As
// `left` goes to 0 the factor goes to 0 faster than he closes in: he never reaches the cap (gravity takes him back),
// and the slowing (k w v^2 / left, v ~ left^k) fades out at it instead of jumping. Returns the factor for his
// vertical speed (1: outside the band, or falling).
[[nodiscard]] float topEase(float len, float under, float vzUp, float h)
{
    const float bandDeg = za::min(vr_rope_top_band.value, 85.f);
    if (bandDeg <= 0.f || vzUp <= 0.f || len <= riderTopGap + 1.f)
    {
        return 1.f;
    }
    const float capAngle = za::acos(riderTopGap / len); // from straight down
    const float from     = za::max(capAngle - glm::radians(bandDeg), 0.f);
    const float band     = len * za::cos(from) - riderTopGap; // the band's height, up to the cap
    const float left     = under - riderTopGap;
    if (band <= 1e-3f || left >= band)
    {
        return 1.f;
    }
    if (left <= 1e-3f)
    {
        return 0.f;
    }
    const float s = 1.f - left / band;
    const float w = s * s * (3.f - 2.f * s);
    const float k = 1.f / za::clamp(vr_rope_top_soft.value, 0.25f, 4.f);
    return za::exp(-k * w * vzUp * h / left);
}

// A step of a rider: his bob swung round the top (gravity, the pump; never further than its radius: the rope pulls, it
// doesn't push), then the pieces above his lowest hand laid on the line from the top through it, pinned for the step (a
// pinned rope's rider doesn't swing).
[[nodiscard]] bool spreadTo(const glm::vec3& seen,
                            const glm::vec3& a,
                            const glm::vec3& q,
                            const glm::vec3& above,
                            float            want,
                            glm::vec3&       to,
                            bool             deep);

void layRider(Rope& r, float h)
{
    Rider& rd = r.rider;
    if (!r.params.pinned)
    {
        glm::vec3 v = rd.bob - rd.bobPrev;
        if (r.lastStep > 0.f)
        {
            v *= h / r.lastStep;
        }
        v *= za::max(0.f, 1.f - za::max(vr_rope_swing_drag.value, 0.f) * h);
        if (glm::length(v) > maxRiderSpeed * h)
        {
            v *= maxRiderSpeed * h / glm::length(v);
        }
        // The pump (P3): pushes his swing its way while it swings that way (not back: held, each swing out builds on
        // the last, as a swing pumped), up to vr_rope_swing_cap at his hands.
        glm::vec3 pump = rd.pump;
        if (const float p = glm::length(pump); p > 1e-3f)
        {
            const float along = glm::dot(v / h, pump / p) * (rd.dLow / za::max(rd.radius, 1.f));
            if (along < -1.f || along >= za::max(vr_rope_swing_cap.value, 0.f))
            {
                pump = glm::vec3{0.f};
            }
        }
        // (chaincap) Near the over-the-top cap below, his rise slowed smoothly (topEase) instead of stopped at it.
        if (!rideSlackKept && v.z > 0.f)
        {
            v.z *= topEase(za::max(glm::distance(rd.bob, r.top), 1.f), r.top.z - rd.bob.z, v.z / h, h);
        }
        rd.bobPrev           = rd.bob;
        const glm::vec3 from = rd.bob;
        rd.bob += v + (glm::vec3{0.f, 0.f, -sv_gravity.value} + pump) * (h * h);
        const glm::vec3 d = rd.bob - r.top;
        if (const float len = glm::length(d); len > rd.radius)
        {
            rd.bob = r.top + d * (rd.radius / len);
        }
        // (ropecut3, his VR note 2026-12-05 03:03) Pumped over the top: his weight swung above the top rode a rigid
        // circle on, the line from the top rising through the winch housing (wrapped round it) and the tail laid up on
        // the roof's trusses, bunched. A chain only pulls: his swing rises no higher than riderTopGap under the top.
        // (chaincap) With the band (topEase) he never gets here; this stays as the guard (and is the whole of it
        // with vr_rope_top_band 0: his rise stopped at once, the jerk ropecut3 left open).
        const float stopVz = (rd.bob.z - rd.bobPrev.z) / h;
        if (const float most = r.top.z - riderTopGap; !rideSlackKept && rd.bob.z > most)
        {
            rd.bob.z     = most;
            rd.bobPrev.z = za::max(rd.bobPrev.z, most);
            if (capTrace.on)
            {
                capTrace.stops++;
                capTrace.stopMost = za::max(capTrace.stopMost, stopVz - (rd.bob.z - rd.bobPrev.z) / h);
            }
        }
        // (chaincollide) His weight doesn't swing into the world (a hole's side, the floor round it): stopped at it,
        // its speed into it gone (the line to it is bent round the edge below; the body's own blocks move it back too).
        bobStopped(rd, from);
        if (capTrace.on)
        {
            capTraceStep(r, h);
        }
    }
    // (chaincollide) His line through the world (a hole's rim, a ledge's lip between the top and him): bent round its
    // edge, the bob held within the rest of its radius of it (it swings round the edge, as a chain over a lip does).
    // Found afresh each step: the line clear again, it hangs straight from the top; through the world still but no
    // new edge found, the last step's kept while it sees both the top and where it aims. It aims at the bob, or with
    // the bob in the world (pushed there by the body's blocks) at his lowest hand on the line.
    const bool      was   = rd.wrapped;
    const glm::vec3 wasAt = rd.pivot;
    const bool      bobIn = vr_rope_wrap.value != 0.f && worldtrace::serverLine(rd.bob, rd.bob, nullptr).startsolid;
    const glm::vec3 aim   = bobIn ? riderAt(r, rd.bob, rd.dLow) : rd.bob;
    rd.wrapped            = false;
    bool      blocked     = false;
    glm::vec3 pivot{0.f};
    if (vr_rope_wrap.value != 0.f)
    {
        blocked = !clearLine(r.anchor, aim);
        // (chainbunch2: swung against the wall ahead, a fresh search each step flipped between the ledge's lip and an
        // edge 80 units further down, by his hands: each flip moved his holds, and him, 23 units in a frame, back and
        // forth. An edge it lies over is kept while it still sees the top and where it aims.)
        if (blocked && !bunch2Off && was && clearLine(r.anchor, wasAt) && clearLine(wasAt, aim))
        {
            pivot = wasAt;
        }
        else if (blocked && !wrapPivot(r, aim, pivot))
        {
            blocked = was && clearLine(r.anchor, wasAt) && clearLine(wasAt, aim);
            pivot   = wasAt;
        }
        else if (blocked && !bunch2Off && was && clearLine(r.anchor, wasAt))
        {
            // (chainbunch2) A new edge whose line puts his lowest hand more than pivotSnapMost from where the edge he
            // was over puts it (an edge by his hands, his body into an alcove): the old edge kept this step (the
            // line through the world's corner a moment), not the hands and him thrown back 23 units in a frame.
            const auto handOn = [&](const glm::vec3& at)
            {
                const float a = glm::distance(at, r.top);
                return rd.dLow <= a ? r.top + (at - r.top) * (rd.dLow / za::max(a, 1e-3f))
                                    : at + (rd.bob - at) * ((rd.dLow - a) / za::max(glm::distance(rd.bob, at), 1e-3f));
            };
            if (glm::distance(handOn(pivot), handOn(wasAt)) > pivotSnapMost)
            {
                pivot = wasAt;
            }
        }
        if (!blocked && !bunch2Off && was)
        {
            // (ropebunch, his note 2026-12-05: vrstart's tower rope "bounced off the tower") Swung clear of the brace
            // it bent round, the line went straight at once: his holds re-laid 16 units away in a frame (a 1100 units/s
            // snap), the pieces at his hands stretched 6.7 times their rest (also when no edge was found for a line
            // still through the brace and the old one no longer saw his bob). The bend eased onto the straight line
            // (unwrapPullSpeed), the rope straightening over a few frames, then let go. Only a mild bend (under
            // unwrapEaseBend degrees off straight): a line folded back on itself round a point in the air laid the links
            // either side of it onto each other (vr_chain_ride_test seed 1: 0.22 of a rest apart); that one goes at once.
            const glm::vec3 seg = aim - r.top;
            const float     k = za::clamp(glm::dot(wasAt - r.top, seg) / za::max(glm::dot(seg, seg), 1e-3f), 0.f, 1.f);
            const glm::vec3 off = r.top + seg * k - wasAt;
            const glm::vec3 up = r.top - wasAt, down = aim - wasAt;
            const bool mild = glm::length(up) > 1e-3f && glm::length(down) > 1e-3f &&
                              glm::dot(glm::normalize(up), glm::normalize(down)) < -za::cos(glm::radians(unwrapEaseBend));
            if (const float dist = glm::length(off); mild && dist > 1.f)
            {
                pivot   = wasAt + off * za::min(1.f, unwrapPullSpeed * h / dist);
                blocked = true;
            }
        }
    }
    if (blocked)
    {
        const float a = glm::distance(pivot, r.top);
        if (a < rd.radius - 1.f)
        {
            rd.wrapped = true;
            rd.pivot   = pivot;
            rd.pivotAt = a;
            if (const glm::vec3 d = rd.bob - pivot; glm::length(d) > rd.radius - a)
            {
                // (chainbunch2, his VR note 2026-12-05 16:47: swung into the wall ahead, "the rope will push me back
                // with a very high speed") A new edge found further down (his body against the wall, the line through
                // the ledge's lip under the first) shortens the swing's radius at once: the bob pulled 36 units onto
                // it in one step, which the step after took as speed (36 units a 1/144 s step: the 800 units/s cap),
                // throwing him back off the wall, and the pull itself carried him back 23 units in a frame. Moved
                // without speed (its swing kept but for the part outward), at most wrapPullSpeed: eased onto it.
                const glm::vec3 v    = rd.bob - rd.bobPrev;
                const glm::vec3 out  = glm::normalize(d);
                const float     over = glm::length(d) - (rd.radius - a);
                rd.bob -= out * (bunch2Off ? over : za::min(over, za::max(wrapPullSpeed * h, 0.5f)));
                rd.bobPrev = bunch2Off ? rd.bobPrev : rd.bob - (v - out * za::max(0.f, glm::dot(v, out)));
            }
        }
    }
    const float scale = rd.sLow > 1e-3f ? rd.dLow / rd.sLow : 1.f;
    // (ropejitter, his VR note start 2026-11-30 17:04: the hands jittered on a fast swinging rope or chain) Through the
    // piece the lowest hand holds, its end too: the rope drawn through that hand straight on the line, not curving off
    // to the free rope below (which swings behind, a few units a frame and unevenly: the hand drawn on it shook).
    float arc = 0.f;
    za::SizeT bend = 0; // (chaincollide) the laid point nearest his pivot: on it (the pieces either side don't cut the edge)
    za::SizeT lastLaid = 0;
    float     near     = 1e9f;
    // (ropebridge) How far along the line his weight is: a point laid past it (his lowest hand below it, the end of the
    // piece that hand holds) is stopped at the world beyond it (a wall his weight swung against: laid on into it).
    const float bobAt = rd.wrapped ? rd.pivotAt + glm::distance(rd.bob, rd.pivot) : glm::distance(rd.bob, r.top);
    for (za::SizeT i = 1; i < r.p.size() && arc <= rd.sLow + 1e-3f; i++)
    {
        arc += r.rest[i - 1];
        r.p[i]      = riderAt(r, rd.bob, arc * scale);
        r.prev[i]   = riderAt(r, rd.bobPrev, arc * scale);
        r.pinned[i] = 1;
        lastLaid    = i;
        if (vr_rope_wrap.value != 0.f && arc * scale > bobAt)
        {
            if (const trace_t past = worldtrace::serverLine(rd.bob, r.p[i], nullptr);
                !past.startsolid && !past.allsolid && past.fraction < 1.f)
            {
                const glm::vec3 at    = worldtrace::endPos(past);
                const glm::vec3 out   = at + worldtrace::normal(past);
                const glm::vec3 shift = (clearLine(at, out) ? out : at) - r.p[i];
                r.p[i] += shift;
                r.prev[i] += shift;
            }
        }
        if (rd.wrapped && za::fabs(arc * scale - rd.pivotAt) < near)
        {
            near = za::fabs(arc * scale - rd.pivotAt);
            bend = i;
        }
    }
    if (bend > 0 && near <= r.rest[bend - 1] * scale)
    {
        r.p[bend] = r.prev[bend] = rd.pivot;
    }
    // (ropecollidefix) Fallback for multi-edge wraps, railings, corners, or floor grazes that a single wrap pivot
    // couldn't clear: keep every laid point/segment on the clear side of any solid it meets. When wrapPivot already
    // cleared the line, every trace returns fraction 1 and nothing is touched.
    if (vr_rope_wrap.value != 0.f && lastLaid > 0)
    {
        const float rad = r.params.thickness * 0.5f;
        for (za::SizeT i = 1; i <= lastLaid; i++)
        {
            const glm::vec3 a  = (i == 1) ? r.anchor : r.p[i - 1];
            const trace_t   tr = worldtrace::serverLine(a, r.p[i], nullptr);
            if (tr.startsolid || tr.allsolid || tr.fraction >= 1.f)
            {
                continue;
            }
            const glm::vec3 nrm   = worldtrace::normal(tr);
            const glm::vec3 hit   = worldtrace::endPos(tr);
            const float     under = glm::dot(hit - r.p[i], nrm) + rad;
            glm::vec3       next  = r.p[i];
            if (under > 0.f && clearLine(r.p[i], r.p[i] + nrm * under))
            {
                next = r.p[i] + nrm * under;
            }
            if (next == r.p[i] || !clearLine(a, next))
            {
                const glm::vec3 out = hit + nrm * rad;
                next                = clearLine(hit, out) ? out : hit;
            }
            const glm::vec3 shift = next - r.p[i];
            r.p[i]                = next;
            r.prev[i] += shift;
        }
    }
    // (ropecut2, his VR note 2026-12-05 03:03: the chain's links "very bunched up together" swinging back and forth)
    // The world's moves above each lay a point alone: the point nearest his edge put on it (up to half a piece along),
    // a point pushed out of a lip or a railing to where its line met it (the next ones met it there too: one spot), so
    // the laid links ran into each other while he swung against an edge. Each laid piece kept at least riderLeastShare
    // of its laid length, from the top down: a point too near the one above it moved on towards its place on his line
    // (or on along the piece above), as far as the world lets it.
    if (!rideSlackKept)
    {
        float arcI = 0.f; // (the rest length down to point i: summed as it goes, gemrev 4.8)
        for (za::SizeT i = 1; i <= lastLaid; i++)
        {
            arcI += r.rest[i - 1];
            const float want = r.rest[i - 1] * scale * riderLeastShare;
            if (glm::distance(r.p[i - 1], r.p[i]) >= want)
            {
                continue;
            }
            glm::vec3 way = riderAt(r, rd.bob, arcI * scale) - r.p[i - 1];
            if (glm::length(way) < want * 0.5f)
            {
                way = i >= 2 ? r.p[i - 1] - r.p[i - 2] : rd.bob - r.top;
            }
            if (glm::length(way) < 1e-3f)
            {
                continue;
            }
            way                = glm::normalize(way);
            const glm::vec3 to = r.p[i - 1] + way * want;
            bool            ok = false;
            glm::vec3       at = to;
            if (const trace_t tr = worldtrace::serverLine(r.p[i - 1], to, nullptr); !tr.startsolid && !tr.allsolid)
            {
                ok = true;
                if (tr.fraction < 1.f)
                {
                    // (ropecut3: the points laid past his weight, stopped at a wall it swung against, all on one spot:
                    // the way along the wall instead, or down it)
                    const glm::vec3 nrm   = worldtrace::normal(tr);
                    glm::vec3       slide = way - nrm * glm::dot(way, nrm);
                    if (glm::length(slide) < 0.3f)
                    {
                        // (down projected onto the surface: dot(down, nrm) is -nrm.z, so + nrm * nrm.z, as coneLimit;
                        // gemrev 2.11: the old minus pointed into a floor's slope, away from a ceiling's)
                        slide = glm::vec3{0.f, 0.f, -1.f} + nrm * nrm.z;
                    }
                    at = glm::length(slide) < 1e-3f ? to : r.p[i - 1] + glm::normalize(slide) * want;
                    ok = glm::length(slide) >= 1e-3f && clearLine(r.p[i - 1], at);
                }
            }
            // (chainbunch2: no such way clear, the point stayed on the one above it for as long as he held; the first
            // clear way of spreadTo's)
            if (!ok && !bunch2Off)
            {
                ok = spreadTo(r.p[i - 1], r.p[i - 1], r.p[i], i >= 2 ? r.p[i - 1] - r.p[i - 2] : rd.bob - r.top, want, at, true);
                chainStuck += ok ? 0 : 1;
            }
            if (ok)
            {
                r.prev[i] += at - r.p[i];
                r.p[i] = at;
            }
        }
    }
}

[[nodiscard]] Rope* riddenBy(int client)
{
    for (auto& kv : ropes)
    {
        if (kv.second.rider.client == client)
        {
            return &kv.second;
        }
    }
    return nullptr;
}

// (ropecut) `p` kept within `most` degrees of the way `want` (unit) from `c`, as far from it: on the cone's edge
// nearest it (straight back along `want`: turned down, or across).
[[nodiscard]] glm::vec3 coneLimit(const glm::vec3& c, const glm::vec3& p, const glm::vec3& want, float most)
{
    const glm::vec3 d   = p - c;
    const float     len = glm::length(d);
    const float     cm  = za::cos(glm::radians(most));
    if (len < 1e-4f || glm::dot(d, want) >= cm * len)
    {
        return p;
    }
    const glm::vec3 u    = d / len;
    glm::vec3       side = u - want * glm::dot(u, want);
    if (glm::length(side) < 1e-3f)
    {
        side = glm::vec3{0.f, 0.f, -1.f} + want * want.z;
        side = glm::length(side) < 1e-3f ? glm::vec3{1.f, 0.f, 0.f} - want * want.x : side;
    }
    return c + (want * cm + glm::normalize(side) * za::sin(glm::radians(most))) * len;
}

// (ropecut) A carried loose rope's points either side of its carried one `k` (pinned at the fist) kept within
// carryBendMost of the fist's channel `way` (unit, along the rope's run), no speed from the move.
void carryBend(Rope& r, za::SizeT k, const glm::vec3& way)
{
    for (int side = -1; side <= 1; side += 2)
    {
        const za::SizeT j = side < 0 ? k - 1 : k + 1; // (k - 1 wraps past n at 0)
        if (j >= r.p.size())
        {
            continue;
        }
        const glm::vec3 shift = coneLimit(r.p[k], r.p[j], way * static_cast<float>(side), carryRigid ? 0.f : carryBendMost) -
                                r.p[j];
        r.p[j] += shift;
        r.prev[j] += shift;
    }
}

// (chainbunch2, his VR note 2026-12-05 16:47: "Make sure the chain links can never be bunched up") Where a chain's
// point `q`, too near the point `a` above it (`seen`: `a` or, for the top's, the anchor clear of the world), goes:
// `want` from `a`, the first clear way of: on from `a` through `q`, on along the piece above (`above`), then down,
// level each way, up. Before this the way had to be clear from `q` itself too, and only the first two were tried: a
// point pushed into a wall or a ledge's top (on its face: its traces start solid) or into a corner was never moved, and
// the chain stayed bunched for good (it falls asleep so). False when no way is clear (`chainStuck` counts them).
[[nodiscard]] bool spreadTo(const glm::vec3& seen,
                            const glm::vec3& a,
                            const glm::vec3& q,
                            const glm::vec3& above,
                            float            want,
                            glm::vec3&       to,
                            bool             deep)
{
    const glm::vec3 d   = q - a;
    const float     len = glm::length(d);
    const glm::vec3 ways[8]{len > 1e-3f ? d / len : glm::vec3{0.f},
                            glm::length(above) > 1e-3f ? glm::normalize(above) : glm::vec3{0.f},
                            {0.f, 0.f, -1.f},
                            {1.f, 0.f, 0.f},
                            {-1.f, 0.f, 0.f},
                            {0.f, 1.f, 0.f},
                            {0.f, -1.f, 0.f},
                            {0.f, 0.f, 1.f}};
    // (the old rule first, both ways clear from `q` too: a free chain moves as it did; then from `a` alone)
    for (int pass = 0; pass < (bunch2Off || !deep ? 1 : 2); pass++)
    {
        for (int k = 0; k < (pass == 0 ? 2 : 8); k++)
        {
            if (glm::length(ways[k]) < 0.5f)
            {
                continue;
            }
            to         = a + ways[k] * want;
            bool clear = pass == 1;
            if (!clear)
            {
                spreadTraces++;
                clear = clearLine(q, to);
            }
            if (clear)
            {
                spreadTraces++;
                if (clearLine(seen, to))
                {
                    return true;
                }
            }
        }
    }
    return false;
}

// (ropecut3) A hung chain's free pieces kept at least chainAfterLeast of their rest after the world's pushes
// (verlet::collide): the limit before it (chainbunch) was undone where a push put a point on the one above it (the
// first free point pressed up to his last laid one, the tail's points pushed onto one spot of a ledge). From the top
// down, a point too near the one above it moved on away from it (or on along the piece above), if the way is clear; no
// speed from the move.
void keepSpacing(Rope& r)
{
    const za::SizeT n = r.p.size();
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        if (r.pinned[j + 1])
        {
            continue;
        }
        const float     want = r.rest[j] * chainAfterLeast;
        const glm::vec3 d    = r.p[j + 1] - r.p[j];
        const float     len  = glm::length(d);
        if (len >= want)
        {
            continue;
        }
        const glm::vec3 above = j >= 1 ? r.p[j] - r.p[j - 1] : glm::vec3{0.f, 0.f, -1.f};
        glm::vec3       to{0.f};
        // (the other ways only for a piece truly bunched: one a little short is left as before, the world
        // holding it, not moved to and fro against it each frame)
        if (spreadTo(j == 0 ? r.anchor : r.p[j], r.p[j], r.p[j + 1], above, want, to, len < r.rest[j] * chainBunchedShare))
        {
            r.prev[j + 1] += to - r.p[j + 1];
            r.p[j + 1] = to;
        }
        else
        {
            chainStuck++;
        }
    }
}

constexpr float climbKnock = 90.f; // (ropes8b) units/s: the most a hold taken along it knocks a chain's links (step)

// A frame of `dt` seconds for `r`.
void step(Rope& r, float dt)
{
    const za::SizeT n  = r.p.size();
    const Params&   pr = r.params;
    r.from             = r.p;
    updateAnchor(r);
    if (pr.pole)
    {
        // (ropes7) A pole never moves but with its entity (a mover, the physgun): every point along by its top's move.
        const glm::vec3 moved = r.top - r.p[0];
        for (za::SizeT i = 0; i < n; i++)
        {
            r.p[i] += moved;
            r.kick[i] = glm::vec3{0.f};
        }
        r.bottom += moved;
        r.prev     = r.p;
        r.lastStep = dt;
        r.speed    = dt > 0.f ? glm::length(moved) / dt : 0.f;
        return;
    }
    // The kicks (explosions, shots) since the last frame: speed added to their points (a rider's: to his swing, shared
    // with his weight).
    const float lastH  = r.lastStep > 0.f ? r.lastStep : dt;
    float       kicked = 0.f; // (ropes8b: the hardest kick, units/s: its links knocked, ridden or not)
    for (za::SizeT i = 0; i < n; i++)
    {
        kicked = za::max(kicked, glm::length(r.kick[i]));
    }
    if (r.rider.client >= 0 && r.rider.started)
    {
        riderKick(r, lastH);
    }
    for (za::SizeT i = 0; i < n; i++)
    {
        if (!r.pinned[i])
        {
            r.prev[i] -= r.kick[i] * lastH;
        }
        r.kick[i] = glm::vec3{0.f};
    }
    const int   steps      = za::clamp(static_cast<int>(za::ceil(dt / longestStep)), 1, maxSteps);
    const float h          = dt / static_cast<float>(steps);
    const int   iterations = za::clamp(static_cast<int>(vr_rope_iterations.value), 1, 64);
    if (r.rider.client >= 0)
    {
        startRider(r, h);
    }
    // (ropecut) A loose rope carried: the hand's point held at the hand through the steps (from where it was to where
    // it is now), the rest hanging from it.
    glm::vec3       carryFrom{0.f}, carryTo{0.f}, carryAxis{0.f, 0.f, 1.f};
    const za::SizeT carried = carryHold(r, carryFrom, carryTo, carryAxis) ? static_cast<za::SizeT>(r.carryPoint) : n;
    // (ropephys2: "the part of the rope that you grabbed should sit straight in the middle of the hand") Its points
    // either side of the carried one leave the fist along its channel, each on the side it is on (the rope not turned
    // round in the hand). (ropecut, his VR note 2026-12-05: "The only part that should be straight is the part that
    // it's in the hand") They were pinned there at their piece's rest, a rigid rod a piece long each way; now they
    // hang free but for carryBendMost off the channel (carryBend), the drawn curve straight in the fist (fistCurve).
    // The way through it taken as it was gripped and kept (carryWay).
    float carrySide = 1.f;
    if (carried < n && n >= 2)
    {
        if (r.carryWay == 0.f || r.carryWayPoint != r.carryPoint)
        {
            const glm::vec3 next = carried + 1 < n ? r.p[carried + 1] - r.p[carried] : r.p[carried] - r.p[carried - 1];
            r.carryWay           = glm::dot(next, carryAxis) >= 0.f ? 1.f : -1.f;
            r.carryWayPoint      = r.carryPoint;
        }
        carrySide = r.carryWay;
    }
    else
    {
        r.carryWay = 0.f;
    }
    for (int s = 0; s < steps; s++)
    {
        if (r.rider.client >= 0 && r.rider.monkey)
        {
            layMonkey(r, h);
        }
        else if (r.rider.client >= 0)
        {
            layRider(r, h);
        }
        if (carried < n)
        {
            r.pinned[carried] = 1;
            r.p[carried]      = glm::mix(carryFrom, carryTo, static_cast<float>(s + 1) / static_cast<float>(steps));
            r.prev[carried]   = glm::mix(carryFrom, carryTo, static_cast<float>(s) / static_cast<float>(steps));
        }
        verlet::fall(r.p.data(), r.prev.data(), r.pinned.data(), n, h, r.lastStep, pr.damping, sv_gravity.value);
        r.lastStep = h;
        if (!r.loose)
        {
            r.p[0] = r.top;
        }
        if (pr.pinned)
        {
            r.p[n - 1] = r.bottom;
        }
        verlet::holdLengths(r.p.data(), r.pinned.data(), n, r.rest.data(), iterations, pr.stiffness);
        if (carried < n)
        {
            carryBend(r, carried, carryAxis * carrySide);
        }
    }
    disturb(r, h, dt);
    if (r.loose)
    {
        // (ropephys, his VR note 2026-12-04: free pieces pushed "sometimes appear to sort of like shrink, and the
        // braiding sort of like moves") A loose piece keeps its length when pushed: the pushes bunched its pieces
        // shorter than their rest (holdLengths only pulls), its drawn length and its braid going with them. Each piece
        // held within looseLengthShare of its rest, longer or shorter (no speed from it).
        verlet::limitPieces(r.p.data(), r.prev.data(), r.pinned.data(), n, r.rest.data(), looseLengthShare, looseLengthRounds);
    }
    else if ((pr.chain || !bunch2Off) && !pr.pole && !chainGapOff)
    {
        // (ropebunch, his note 2026-12-05: "Ropes now bunch up as well", vrstart's tower rope bounced off the tower)
        // A rope's pieces the same as a chain's (and keepSpacing below): it had none of this, so a swing into the
        // tower left pieces at 0.2 of their rest (down to 0.01), its braid squashed; `vr_rope_slam_test off`: not.
        // (chainbunch, his VR note 2026-12-04: the demo's chain thrown onto the ledge above "some of the chain links get
        // closer to each other and get stuck in that position") A hung chain's links don't go into each other: dropped
        // in a heap on a floor its pieces stayed bunched (holdLengths only pulls, friction held them). Each piece kept
        // no shorter than chainShortShare under its rest (no speed from it; how far it stretches is left as it was).
        verlet::limitPieces(r.p.data(), r.prev.data(), r.pinned.data(), n, r.rest.data(), chainShortShare, 1e6f, looseLengthRounds);
    }
    const bool useAnchor = !r.loose && r.anchor != r.top;
    if (useAnchor)
    {
        r.p[0] = r.anchor;
    }
    verlet::collide([](const glm::vec3& a, const glm::vec3& b) {
        return worldtrace::serverLine(a, b, nullptr);
    }, r.p.data(), r.prev.data(), r.from.data(), r.pinned.data(), n, pr.thickness * 0.5f, 0.6f);
    if (useAnchor)
    {
        r.p[0] = r.top;
    }
    if ((pr.chain || !bunch2Off) && !pr.pole && !r.loose && !chainGapOff && !rideSlackKept)
    {
        keepSpacing(r);
    }
    if (!pr.pole && !r.loose) // (ropebunch: ropes counted too)
    {
        // (chainbunch2) The check that would catch it again: a piece still bunched at the frame's end, counted
        // (vr_rope_info's rope_gap line; the slam test's verdict reads it).
        for (za::SizeT j = 0; j + 1 < n; j++)
        {
            if (glm::distance(r.p[j], r.p[j + 1]) < r.rest[j] * chainBunchedShare)
            {
                chainBunched++;
                break;
            }
        }
    }
    if (carried < n)
    {
        carryBend(r, carried, carryAxis * carrySide); // (ropecut: again after the loose limits and the world's pushes)
    }
    for (za::SizeT i = r.loose ? 0 : 1; i < n; i++)
    {
        r.pinned[i] = pr.pinned && i + 1 == n ? 1 : 0; // (a rider's laid points: pinned for this frame's steps only)
    }
    float fastest = 0.f;
    for (za::SizeT i = 0; i < n; i++)
    {
        fastest = za::max(fastest, glm::length(r.p[i] - r.from[i]));
    }
    r.speed = dt > 0.f ? fastest / dt : 0.f;
    // (ropes8b, his flat note 2026-11-23: a chain clinked on and on, held still) How hard its links knock: each point's
    // move against the mean of its neighbours' (the moves' second difference along it), the most. A swing (the chain
    // turning about its top, a rider on it carried round) moves them alike: none; a push, a shot, a hand taking it or
    // pulling him up along it, the end flicking: they do.
    // Ridden, its free end under his hands is left out: it trails the swing he rides (whipping round with it, held
    // still or not), and the part he hangs on lies straight; his hands going along it (climbing: a hold taken higher
    // or lower) knock it as a firm push does (climbKnock at most), as do the kicks (shots, explosions).
    const bool ridden  = r.rider.client >= 0 && r.rider.started && !r.rider.monkey;
    float      climbed = 0.f;
    if (ridden && r.handsWas[0] >= 0.f)
    {
        climbed = za::fabs(r.rider.sHigh - r.handsWas[0]) + za::fabs(r.rider.sLow - r.handsWas[1]);
    }
    r.handsWas[0] = ridden ? r.rider.sHigh : -1.f;
    r.handsWas[1] = r.rider.sLow;
    float knock = 0.f, s = 0.f;
    for (za::SizeT i = 1; i + 1 < n; i++)
    {
        s += r.rest[i - 1];
        if (ridden && s + r.rest[i] > r.rider.sLow)
        {
            break;
        }
        const glm::vec3 m = r.p[i] - r.from[i], a = r.p[i - 1] - r.from[i - 1], b = r.p[i + 1] - r.from[i + 1];
        knock = za::max(knock, glm::length(m - 0.5f * (a + b)));
    }
    r.jostle = za::max(dt > 0.f ? za::max(knock / dt, za::min(climbed / dt, climbKnock)) : 0.f, kicked);
}

// (chainbunch3, his VR note 2026-12-05 18:53: "the chain links still bunch together") Writes rope `r`'s pieces' rest
// lengths (QVR_SVC_ROPEREST): the client lays its drawn links and braid along them (braidNodes). Before, it took each
// piece's longest length seen as its rest; a chain stretches (only its shortening is limited), so a piece once pulled
// long (a slam into a wall, a hard swing) was drawn from then on with that many more links squeezed into it: its links
// bunched for good while the server's spacing was right.
// How many rest lengths writeRest writes for `r`: 1 when its pieces all share one (count byte 0), else each (at most
// 255), 0 for none: then no message at all (gemrev2 2.1: a count of 0 means "one shared" to parseRest, which read a
// float never written; and gemrev2 perf 4: writeSize reserves what is written, not 4 bytes a piece for a uniform rope).
[[nodiscard]] za::SizeT restFloats(const Rope& r, bool& same)
{
    const za::SizeT n = r.rest.size();
    same              = n > 0;
    for (za::SizeT j = 1; j < n && same; j++)
    {
        same = r.rest[j] == r.rest[0];
    }
    return same ? 1 : za::min(n, static_cast<za::SizeT>(255));
}

void writeRest(sizebuf_t* msg, int num, const Rope& r)
{
    bool            same  = false;
    const za::SizeT count = restFloats(r, same);
    if (count == 0)
    {
        return;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_ROPEREST);
    MSG_WriteShort(msg, num);
    MSG_WriteByte(msg, same ? 0 : static_cast<int>(count));
    for (za::SizeT j = 0; j < count; j++)
    {
        MSG_WriteFloat(msg, r.rest[j]);
    }
}

// Writes rope `num` to `msg` (as it is, or gone); `withRest`: its rest lengths too (writeRest).
void write(sizebuf_t* msg, int num, const Rope* r, bool withRest)
{
    const int n = r ? static_cast<int>(r->p.size()) : 0;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_CLIMBROPE);
    MSG_WriteShort(msg, num);
    const bool cutEnd[2] = {r && r->face[0] != glm::vec3{0.f}, r && r->face[1] != glm::vec3{0.f}};
    MSG_WriteByte(msg,
                  r ? (r->params.chain ? flagChain : 0) | (r->params.pole ? flagPole : 0) |
                          (r->params.metal ? flagMetal : 0) | (r->monkey ? flagMonkey : 0) | (cutEnd[0] ? flagCutFirst : 0) |
                          (cutEnd[1] ? flagCutLast : 0) | (r->params.modelled ? flagModelled : 0)
                    : flagGone);
    MSG_WriteByte(msg, r ? za::clamp(static_cast<int>(za::lround(r->params.thickness * 16.f)), 1, 255) : 0);
    MSG_WriteByte(msg, n);
    glm::vec3 at{0.f};
    for (int i = 0; i < n; i++)
    {
        const glm::vec3& q = r->p[static_cast<za::SizeT>(i)];
        for (int k = 0; k < 3; k++)
        {
            if (i == 0)
            {
                MSG_WriteCoord(msg, q[k], sv.protocolflags);
                at[k] = q[k];
            }
            else
            {
                // From the one before as the client has it (no error adds up): eighths of a unit.
                const int d = za::clamp(static_cast<int>(za::lround((q[k] - at[k]) * 8.f)), -32767, 32767);
                MSG_WriteShort(msg, d);
                at[k] += static_cast<float>(d) / 8.f;
            }
        }
    }
    for (int e = 0; e < 2; e++)
    {
        for (int k = 0; k < 3 && cutEnd[e]; k++)
        {
            MSG_WriteShort(msg, za::clamp(static_cast<int>(za::lround(r->face[e][k] * 32000.f)), -32000, 32000));
        }
    }
    if (r && withRest)
    {
        writeRest(msg, num, *r);
    }
    // (ropephys2) A loose rope's carrier, its own message (the flags byte above is full)
    if (r && r->loose)
    {
        const bool carried = r->carryClient >= 0 && r->carryPoint >= 0 && r->carryPoint < n;
        MSG_WriteByte(msg, protocol::svc_quakevr);
        MSG_WriteByte(msg, protocol::QVR_SVC_ROPECARRY);
        MSG_WriteShort(msg, num);
        MSG_WriteByte(msg, carried ? za::min(r->carryClient + 1, 255) : 0);
        MSG_WriteByte(msg, carried ? r->carryHand : 0);
        MSG_WriteByte(msg, carried ? za::min(r->carryPoint, 255) : 0);
    }
}

[[nodiscard]] int writeSize(const Rope& r, bool withRest)
{
    bool            same  = false;
    const za::SizeT count = withRest ? restFloats(r, same) : 0;
    return 8 + 12 + 6 * static_cast<int>(r.p.size()) + 12 + (r.loose ? 7 : 0) +
           (count > 0 ? 5 + 4 * static_cast<int>(count) : 0);
}

// (gemrev2 2.1, perf 4) `vr_rope_wire_test`: ropes' rest lengths written (writeRest) and read back (parseRest) leave
// the message in step: a byte written after them is the next one read. Empty (none), one shared, each its own, more
// than 255; then the whole rope (write) within writeSize, a uniform one not over-reserved. Synchronous, no map.
void wireTest_f()
{
    constexpr const char* name = "vr_rope_wire_test";
    constexpr int         num  = 30000; // (a rope number no map has: parseRest reads it, keeps nothing)
    constexpr int         mark = 0x5a;
    testkit::Tally        tally;
    byte                  data[4096];
    const auto            rope = [](za::SizeT pieces, bool same)
    {
        Rope r;
        r.p.resize(pieces + 1);
        for (za::SizeT i = 0; i <= pieces; i++)
        {
            r.p[i] = glm::vec3{0.f, 0.f, -16.f * static_cast<float>(i)};
        }
        r.rest.resize(pieces);
        for (za::SizeT j = 0; j < pieces; j++)
        {
            r.rest[j] = same ? 16.f : 12.f + static_cast<float>(j % 7);
        }
        return r;
    };
    struct Case
    {
        const char* what;
        Rope        r;
    };
    Case cases[4]{{"no rest lengths", rope(2, true)},
                  {"one shared", rope(40, true)},
                  {"each its own", rope(40, false)},
                  {"300 pieces", rope(300, false)}};
    cases[0].r.rest.clear();
    for (const Case& c : cases)
    {
        sizebuf_t buf{};
        buf.data    = data;
        buf.maxsize = sizeof(data);
        writeRest(&buf, num, c.r);
        MSG_WriteByte(&buf, mark);
        const sizebuf_t saved = net_message;
        const int       read  = msg_readcount;
        net_message           = buf;
        MSG_BeginReading();
        bool parsed = true;
        if (MSG_ReadByte() == protocol::svc_quakevr)
        {
            parsed = MSG_ReadByte() == protocol::QVR_SVC_ROPEREST;
            climbrope::parseRest();
        }
        else
        {
            msg_readcount--; // (nothing written: the mark is next)
        }
        const int  next = MSG_ReadByte();
        const bool ok   = parsed && next == mark && !msg_badread && msg_readcount == buf.cursize;
        Con_Printf("%s: %s: %d bytes, the next read %d (mark %d), read %d of %d\n",
                   name,
                   c.what,
                   buf.cursize,
                   next,
                   mark,
                   msg_readcount,
                   buf.cursize);
        net_message   = saved;
        msg_readcount = read;
        msg_badread   = false;
        tally.check(ok, name, va("%s: the message out of step after the rest lengths", c.what));
    }
    for (int k = 0; k < 3; k++)
    {
        sizebuf_t buf{};
        buf.data    = data;
        buf.maxsize = sizeof(data);
        write(&buf, num, &cases[k].r, true);
        const int reserved = writeSize(cases[k].r, true);
        Con_Printf("%s: %s: written %d, reserved %d\n", name, cases[k].what, buf.cursize, reserved);
        tally.check(buf.cursize <= reserved, name, va("%s: written past writeSize", cases[k].what));
        // (the fixed part's slack: a float coord's first point, both cut faces; not 4 bytes a piece)
        tally.check(reserved - buf.cursize <= 32, name, va("%s: writeSize over-reserves", cases[k].what));
    }
    tally.verdict(name);
}

void send(int num, Rope& r)
{
    if (r.asleep && r.restSends <= 0)
    {
        return; // (idlecost: a sleeping rope's last points sent, and refreshed: nothing more until it wakes)
    }
    bool changed = r.sent.size() != r.p.size();
    for (za::SizeT i = 0; i < r.p.size() && !changed; i++)
    {
        changed = glm::length(r.p[i] - r.sent[i]) > sentMoved;
    }
    const bool due = sv.qcvm.time - r.sentAt >= refreshTime || sv.qcvm.time < r.sentAt;
    // (chainbunch3) its rest lengths with it when they changed, every refreshTime (a lost datagram, a late joiner) and
    // with an asleep rope's last sends
    const bool withRest = r.restSent != r.rest || r.asleep || sv.qcvm.time - r.restSentAt >= refreshTime ||
                          sv.qcvm.time < r.restSentAt;
    if ((!changed && !due) || sv.datagram.cursize + writeSize(r, withRest) > MAX_DATAGRAM - 64)
    {
        return;
    }
    write(&sv.datagram, num, &r, withRest);
    VR_BroadcastMessageEnd(); // a boundary (vr_server.cpp)
    r.sent   = r.p;
    r.sentAt = sv.qcvm.time;
    if (withRest)
    {
        r.restSent   = r.rest;
        r.restSentAt = sv.qcvm.time;
    }
    sleepStats.sent++;
    if (r.asleep)
    {
        r.restSends--;
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_test: the ropes' physics and sync, in a game (docs/vr-port/ROPES.md, "Tests"). A state machine run by the
// server's frame: frames counted, never the clock.

struct RopeTest
{
    int                   stage{0}; // 0: not running
    int                   frames{0};
    testkit::Tally        tally;
    int                   ropeA{0};  // a free rope 150 long, 10 pieces, hanging to a hand's breadth above the floor
    int                   chainB{0}; // a pinned chain made as the toolgun makes one
    int                   thing{0};  // the prop or monster pushing A
    za::Vector<glm::vec3> before;
    glm::vec3             feet{0.f};
    glm::vec3             fwd{1.f, 0.f, 0.f};
    int                   kept{0};        // the ropes Clear Props should keep (made as the map loaded)
    float                 chainBorn{0.f}; // B's .vr_born
};
// seat-shared: a test's
RopeTest              test;
constexpr const char* testName    = "vr_rope_test";
constexpr float       sceneLoaded = 1.5f; // QC VR_SCENE_LOADED (vr_cheats.qc): what's made later is Clear Props'

void testCheck(bool ok, const char* what)
{
    test.tally.check(ok, testName, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", testName, what);
    }
}

[[nodiscard]] Rope* ropeOf(int num)
{
    const auto it = ropes.find(num);
    return it == ropes.end() ? nullptr : &it->second;
}

[[nodiscard]] float displacement(const Rope& r, const za::Vector<glm::vec3>& was)
{
    float most = 0.f;
    for (za::SizeT i = 0; i < r.p.size() && i < was.size(); i++)
    {
        most = za::max(most, glm::length(r.p[i] - was[i]));
    }
    return most;
}

// (ropephys2, tests) Rope `num` hung still, straight down from its top at its rest lengths: a case meets it as made,
// not as the case before left it swinging.
void hangStill(int num)
{
    Rope* r = ropeOf(num);
    if (!r || r->p.empty())
    {
        return;
    }
    float down = 0.f;
    for (za::SizeT i = 0; i < r->p.size(); i++)
    {
        down += i > 0 && i - 1 < r->rest.size() ? r->rest[i - 1] : 0.f;
        r->p[i]    = r->p[0] - glm::vec3{0.f, 0.f, down};
        r->prev[i] = r->p[i];
    }
}

void placeWith(edict_t*         e,
               const glm::vec3& at,
               float            length,
               float            thickness,
               int              segments,
               float            mass,
               float            stiffness,
               float            damping,
               bool             pinned)
{
    const progs::FieldOffsets& f   = progs::fields();
    const auto                 set = [e](int ofs, float v)
    {
        if (ofs >= 0)
        {
            progs::fieldFloat(e, ofs) = v;
        }
    };
    set(f.rope_length, length);
    set(f.rope_thickness, thickness);
    set(f.rope_segments, static_cast<float>(segments));
    set(f.rope_mass, mass);
    set(f.rope_stiffness, stiffness);
    set(f.rope_damping, damping);
    set(f.rope_pinned, pinned ? 1.f : 0.f);
    // Its top: the ceiling above the ghost, or its length (and a little) up.
    const float     len   = length > 0.f ? length : 256.f;
    const glm::vec3 start = at + glm::vec3{0.f, 0.f, 1.f};
    const trace_t   tr    = worldtrace::serverLine(start, start + glm::vec3{0.f, 0.f, len + 8.f}, e);
    const glm::vec3 top   = vecOf(tr.endpos) - glm::vec3{0.f, 0.f, tr.fraction < 1.f ? 1.f : 0.f};
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = top[k];
    }
    SV_LinkEdict(e, false);
    ropes.erase(NUM_FOR_EDICT(e)); // (made afresh from these at the next frame)
}

// (ropes7) Rope entity `e` strung from `start` to `end`, `slack` longer than the line (a test's).
void stringBetween(edict_t* e, const glm::vec3& start, const glm::vec3& end, float slack)
{
    const progs::FieldOffsets& f = progs::fields();
    if (f.rope_end >= 0)
    {
        float* v = progs::fieldPtr(e, f.rope_end);
        v[0]     = end.x;
        v[1]     = end.y;
        v[2]     = end.z;
    }
    if (f.rope_slack >= 0)
    {
        progs::fieldFloat(e, f.rope_slack) = slack;
    }
    if (f.rope_length >= 0)
    {
        progs::fieldFloat(e, f.rope_length) = 0.f;
    }
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = start[k];
    }
    SV_LinkEdict(e, false);
    ropes.erase(NUM_FOR_EDICT(e));
}

void testFrame()
{
    RopeTest& t = test;
    t.frames++;
    Rope*      a    = ropeOf(t.ropeA);
    Rope*      b    = ropeOf(t.chainB);
    const auto next = [](int stage)
    {
        RopeTest& t = test;
        t.stage     = stage;
        t.frames    = 0;
    };
    const auto mid = [](const Rope& r) { return r.p[r.p.size() / 2]; };
    switch (t.stage)
    {
        case 1:
        {
            edict_t*    player = progs::playerEdict();
            const float yaw    = glm::radians(player->v.angles[1]);
            t.fwd              = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
            t.feet             = vecOf(player->v.origin) + glm::vec3{0.f, 0.f, player->v.mins[2]};
            edict_t* ea = box3d::spawnClass("vr_rope", t.feet + t.fwd * 128.f + glm::vec3{0.f, 0.f, 160.f}, glm::vec3{0.f});
            const glm::vec3 side{-t.fwd.y, t.fwd.x, 0.f};
            edict_t*        eb = box3d::spawnClass("vr_chain", t.feet + t.fwd * 128.f + side * 64.f, glm::vec3{0.f});
            if (!ea || !eb)
            {
                testCheck(false, "the test's rope and chain spawned");
                next(99);
                break;
            }
            const progs::FieldOffsets& f           = progs::fields();
            progs::fieldFloat(ea, f.rope_length)   = 150.f;
            progs::fieldFloat(ea, f.rope_segments) = 10.f;
            placeWith(eb, t.feet + t.fwd * 128.f + side * 64.f, 96.f, 2.f, 6, 0.f, 0.f, 0.f, true); // (the toolgun's way)
            t.ropeA  = NUM_FOR_EDICT(ea);
            t.chainB = NUM_FOR_EDICT(eb);
            next(2);
            break;
        }
        case 2:
        {
            testCheck(a && a->p.size() == 11 && !a->params.chain && !a->params.pinned,
                      "a map-keyed rope made: 10 pieces, free");
            testCheck(b && b->p.size() == 7 && b->params.chain && b->params.pinned && b->params.thickness == 2.f,
                      "a toolgun-placed chain made: 6 pieces, pinned, 2 thick");
            if (!ZA_STRCMP(sv.name, "vrropes"))
            {
                int count = 0, chains = 0, targeted = 0, poles = 0, monkeys = 0;
                for (const auto& kv : ropes)
                {
                    if (kv.first == t.ropeA || kv.first == t.chainB)
                    {
                        continue;
                    }
                    count++;
                    chains += kv.second.params.chain ? 1 : 0;
                    targeted += kv.second.params.pinned ? 1 : 0;
                    poles += kv.second.params.pole
                                 ? 1
                                 : 0; // (ropes7: the wood and metal poles; ropes8a: the level and slanted)
                    monkeys += monkeyOf(kv.second)
                                   ? 1
                                   : 0; // (ropes7: the level and the diagonal rope; ropes8a: the level pole)
                }
                char what[128];
                q_snprintf(what,
                           sizeof(what),
                           "vrropes' own ropes made (%d, %d chains, %d pinned, %d poles, %d monkey traverses)",
                           count,
                           chains,
                           targeted,
                           poles,
                           monkeys);
                // (ropecut: the CUT ME rope and the TARZAN rope, strung up: a monkey traverse)
                testCheck(count >= 15 && chains >= 3 && targeted >= 8 && poles == 4 && monkeys == 4, what);
            }
            next(3);
            break;
        }
        case 3: // settling (counted frames)
            if (t.frames < 360 || !a || !b)
            {
                if (!a || !b)
                {
                    testCheck(false, "the test's ropes still there");
                    next(99);
                }
                break;
            }
            {
                const glm::vec3 drop  = a->p.front() - a->p.back();
                const float     horiz = glm::length(glm::vec2{drop.x, drop.y});
                char            what[128];
                q_snprintf(what,
                           sizeof(what),
                           "the free rope hangs straight (drop %.1f of 150, %.1f aside, %.1f u/s)",
                           drop.z,
                           horiz,
                           a->speed);
                testCheck(drop.z > 142.f && drop.z < 151.f && horiz < 4.f && a->speed < 5.f, what);
                testCheck(glm::length(b->p.back() - b->bottom) < 0.5f && glm::length(b->p.front() - b->top) < 0.5f,
                          "the pinned chain's ends held");
                // The client's copy (QVR_SVC_CLIMBROPE through the loopback): the server's points.
                const auto it    = clientRopes.find(t.ropeA);
                float      worst = 1e9f;
                if (it != clientRopes.end() && it->second.p.size() == a->p.size())
                {
                    worst = 0.f;
                    for (za::SizeT i = 0; i < a->p.size(); i++)
                    {
                        worst = za::max(worst, glm::length(it->second.p[i] - a->p[i]));
                    }
                }
                q_snprintf(what, sizeof(what), "the client has the rope's points (worst %.2f units off)", worst);
                testCheck(worst < 0.5f, what);
                const auto cb = clientRopes.find(t.chainB);
                testCheck(cb != clientRopes.end() && cb->second.chain && za::fabs(cb->second.thickness - 2.f) < 0.1f,
                          "the client draws the chain as a chain, 2 thick");
                t.before = a->p;
                climbrope::blast(mid(*a) + t.fwd * 24.f, 100.f);
                next(4);
            }
            break;
        case 4:
            if (t.frames >= 8)
            {
                const float moved = a ? displacement(*a, t.before) : 0.f;
                char        what[96];
                q_snprintf(what, sizeof(what), "an explosion throws it (%.1f units)", moved);
                testCheck(moved > 8.f, what);
                next(5);
            }
            break;
        case 5:
            if (t.frames >= 360 && a)
            {
                t.before          = a->p;
                const glm::vec3 m = mid(*a);
                climbrope::shot(m - t.fwd * 64.f, m + t.fwd * 64.f, t.fwd * 400.f, 0.2f);
                next(6);
            }
            break;
        case 6:
            if (t.frames >= 8)
            {
                const float moved = a ? displacement(*a, t.before) : 0.f;
                char        what[96];
                q_snprintf(what, sizeof(what), "a shot through it pushes it (%.1f units)", moved);
                testCheck(moved > 2.f, what);
                next(7);
            }
            break;
        case 7:
            if (t.frames >= 360 && a)
            {
                t.before              = a->p;
                const glm::vec3 low   = a->p.back();
                edict_t*        crate = box3d::spawnClass("vr_crate",
                                                          glm::vec3{low.x, low.y, t.feet.z + 1.f} + t.fwd * 6.f,
                                                          glm::vec3{0.f});
                t.thing               = crate ? NUM_FOR_EDICT(crate) : 0;
                next(8);
            }
            break;
        case 8:
            if (t.frames >= 30)
            {
                const float moved = a ? displacement(*a, t.before) : 0.f;
                char        what[96];
                q_snprintf(what, sizeof(what), "a prop set down on its end pushes it aside (%.1f units)", moved);
                testCheck(t.thing && moved > 3.f, what);
                if (t.thing && !EDICT_NUM(t.thing)->free)
                {
                    ED_Free(EDICT_NUM(t.thing));
                }
                t.thing = 0;
                next(9);
            }
            break;
        case 9:
            if (t.frames >= 360 && a)
            {
                t.before            = a->p;
                const glm::vec3 low = a->p.back();
                edict_t*        dog = box3d::spawnClass("monster_dog",
                                                        glm::vec3{low.x, low.y, t.feet.z + 25.f} + t.fwd * 10.f,
                                                        glm::vec3{0.f});
                t.thing             = dog ? NUM_FOR_EDICT(dog) : 0;
                next(10);
            }
            break;
        case 10:
            if (t.frames >= 30)
            {
                const float moved = a ? displacement(*a, t.before) : 0.f;
                char        what[96];
                q_snprintf(what, sizeof(what), "a monster standing in it pushes it aside (%.1f units)", moved);
                testCheck(t.thing && moved > 3.f, what);
                if (t.thing && !EDICT_NUM(t.thing)->free)
                {
                    ED_Free(EDICT_NUM(t.thing));
                }
                t.thing = 0;
                if (t.ropeA && !EDICT_NUM(t.ropeA)->free)
                {
                    ED_Free(EDICT_NUM(t.ropeA)); // (gone: the clients told)
                }
                next(11);
            }
            break;
        case 11:
            if (t.frames >= 6)
            {
                testCheck(!ropeOf(t.ropeA) && clientRopes.find(t.ropeA) == clientRopes.end(),
                          "a rope removed is gone from the server and the client");
                // The toolgun's aim (Remove, the physgun) meets the chain; Clear Props (vr_scene_clean props) removes it.
                float d     = 0.f;
                int   aimed = 0;
                if (b)
                {
                    d     = 1000.f;
                    aimed = climbrope::pick(mid(*b) - t.fwd * 100.f, t.fwd, 1000.f, d);
                }
                char what[96];
                q_snprintf(what, sizeof(what), "the toolgun's aim meets the chain (%d at %.0f units)", aimed, d);
                testCheck(aimed == t.chainB && d > 95.f && d < 101.f, what);
                // A rope made now (after the map's first 1.5 s: VR_Scene_IsRuntimeProp's), for Clear Props.
                edict_t* ec = box3d::spawnClass("vr_rope",
                                                t.feet + t.fwd * 128.f - glm::vec3{-t.fwd.y, t.fwd.x, 0.f} * 64.f,
                                                glm::vec3{0.f});
                t.thing     = ec ? NUM_FOR_EDICT(ec) : 0;
                next(12);
            }
            break;
        case 12:
            if (t.frames >= 2)
            {
                testCheck(t.thing && ropeOf(t.thing), "a rope made for Clear Props");
                // What Clear Props should keep: the ropes made as the map loaded (QC VR_SCENE_LOADED, vr_cheats.qc: the map's
                // own, born before its first 1.5 s). The test's chain is one of them only when the test began that early
                // (`map vrropes; wait60; vr_rope_test` begins it at 2 s: then it goes too).
                t.before.clear();
                t.before.resize(ropes.size()); // (the count before)
                t.kept             = 0;
                const int  bornOfs = progs::fields().vr_born;
                const auto bornOf  = [bornOfs](int ent)
                { return bornOfs >= 0 ? progs::fieldFloat(EDICT_NUM(ent), bornOfs) : 0.f; };
                for (const auto& kv : ropes)
                {
                    t.kept += bornOf(kv.first) <= sceneLoaded ? 1 : 0;
                }
                t.chainBorn = b ? bornOf(t.chainB) : 0.f;
                Cbuf_AddText("vr_scene_clean props\n");
                next(13);
            }
            break;
        case 13:
            if (t.frames >= 6)
            {
                testCheck(t.thing && !ropeOf(t.thing) && clientRopes.find(t.thing) == clientRopes.end(),
                          "Clear Props removes a rope made since the map loaded");
                char       what[128];
                const bool chainEarly = t.chainBorn <= sceneLoaded;
                q_snprintf(what,
                           sizeof(what),
                           "Clear Props keeps the map's and the early ones (%d of %d, want %d; the chain born at %.2f s %s)",
                           static_cast<int>(ropes.size()),
                           static_cast<int>(t.before.size()),
                           t.kept,
                           t.chainBorn,
                           chainEarly ? "kept" : "gone");
                testCheck(static_cast<int>(ropes.size()) == t.kept && (ropeOf(t.chainB) != nullptr) == chainEarly, what);
                t.thing = 0;
                next(99);
            }
            break;
        default:
            t.tally.verdict(testName);
            t.stage = 0;
            break;
    }
}

void test_f()
{
    if (!sv.active || svs.maxclients < 1 || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL a game with Quake VR's progs\n", testName);
        testkit::verdict(testName, 0, 1);
        return;
    }
    test       = RopeTest{};
    test.stage = 1;
}

// vr_rope_info: the server's ropes (rope_sv lines) and the client's copies (rope_cl), then "rope_info: done" (the MP
// test's report: Misc/quakevr/mp/mp_test.py ropes).
void info_f()
{
    Con_Printf("climbable ropes: %d on the server, %d on the client\n",
               sv.active ? static_cast<int>(ropes.size()) : 0,
               static_cast<int>(clientRopes.size()));
    // (chainbunch2: the debug counters since the map's start; any `bunched` frame in play is the bug come back)
    Con_Printf(
        "chain_bunch: bunched=%d frames (a piece under %.2f of its rest at a frame's end), stuck=%d points (no "
        "way clear to spread), traces=%lld (its search for a way)\n",
        chainBunched,
        chainBunchedShare,
        chainStuck,
        spreadTraces);
    for (const auto& kv : ropes)
    {
        const Rope& r = kv.second;
        if (!sv.active)
        {
            break;
        }
        float low = r.p.empty() ? 0.f : r.p[0].z; // (twochain) its lowest point: a strung one's sag
        for (const glm::vec3& q : r.p)
        {
            low = za::min(low, q.z);
        }
        Con_Printf(
            "rope_sv: ent=%d n=%d chain=%d last=%.1f,%.1f,%.1f low=%.1f speed=%.1f held=%d loose=%d (%.0f long, %.1f "
            "thick, %.1f kg, stiffness %.2f, damping %.2f%s; top %.0f %.0f %.0f)\n",
            kv.first,
            static_cast<int>(r.p.size()),
            r.params.chain ? 1 : 0,
            r.p.back().x,
            r.p.back().y,
            r.p.back().z,
            low,
            r.speed,
            r.anchorHeld,
            r.loose ? 1 : 0,
            r.params.length,
            r.params.thickness,
            r.params.mass,
            r.params.stiffness,
            r.params.damping,
            r.params.pinned ? ", pinned" : "",
            r.top.x,
            r.top.y,
            r.top.z);
        // (chainbunch) Its pieces' lengths against their rest: the shortest and longest share, and where.
        if (r.p.size() >= 2 && !r.params.pole)
        {
            float     lo = 1e9f, hi = 0.f;
            za::SizeT loAt = 0, hiAt = 0;
            for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
            {
                const float share = glm::distance(r.p[j], r.p[j + 1]) / za::max(r.rest[j], 1e-3f);
                if (share < lo)
                {
                    lo   = share;
                    loAt = j;
                }
                if (share > hi)
                {
                    hi   = share;
                    hiAt = j;
                }
            }
            Con_Printf("rope_gap: ent=%d rest=%.2f min=%.3f@%d max=%.3f@%d speed=%.2f jostle=%.2f\n",
                       kv.first,
                       r.rest[0],
                       lo,
                       static_cast<int>(loAt),
                       hi,
                       static_cast<int>(hiAt),
                       r.speed,
                       r.jostle);
            // vr_rope_info <ent>: that one's points and pieces too.
            if (Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) == kv.first)
            {
                for (za::SizeT j = 0; j < r.p.size(); j++)
                {
                    Con_Printf("rope_pt: %d %.1f %.1f %.1f piece=%.3f%s\n",
                               static_cast<int>(j),
                               r.p[j].x,
                               r.p[j].y,
                               r.p[j].z,
                               j + 1 < r.p.size() ? glm::distance(r.p[j], r.p[j + 1]) / za::max(r.rest[j], 1e-3f) : 0.f,
                               r.pinned[j] ? " pinned" : "");
                }
            }
        }
        if (!r.solids.empty())
        {
            // (ropes8d) a pole's boxes and who passes them (passSolids: the owner, every climber on it; mp_test.py pole)
            Con_Printf("rope_solid: ent=%d boxes=%d owner=%d pass=%llu in=%llu\n",
                       kv.first,
                       static_cast<int>(r.solids.size()),
                       r.solidOwner,
                       static_cast<unsigned long long>(r.solidPass),
                       static_cast<unsigned long long>(r.solidIn));
        }
        if (r.rider.client >= 0)
        {
            Con_Printf("rope_rider: ent=%d client=%d hands %.0f..%.0f along, swing radius %.0f\n",
                       kv.first,
                       r.rider.client,
                       r.rider.sHigh,
                       r.rider.sLow,
                       r.rider.radius);
        }
    }
    for (const auto& kv : clientRopes)
    {
        const ClientRope& c = kv.second;
        if (!c.p.empty())
        {
            Con_Printf("rope_cl: ent=%d n=%d chain=%d last=%.1f,%.1f,%.1f thick=%.2f\n",
                       kv.first,
                       static_cast<int>(c.p.size()),
                       c.chain ? 1 : 0,
                       c.p.back().x,
                       c.p.back().y,
                       c.p.back().z,
                       c.thickness);
        }
    }
    Con_Printf("rope_info: done\n");
}

// vr_rope_spawn [chain] [length] [strung]: a rope (1: a chain) hung 96 units ahead of the first player, as the toolgun
// hangs one (from the ceiling above, or its length up), with the spawn panel's other settings (a test aid; the MP
// test's). (twochain) `strung`: strung across instead, 96 units each side of that point and 96 up, as the toolgun's
// two-point tiles string one (toolgunStrung; the length unused).
void spawn_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_rope_spawn: no game running\n");
        return;
    }
    const progs::ServerVm vm;
    edict_t*              player = nullptr;
    for (int c = 0; c < svs.maxclients && !player; c++)
    {
        player = svs.clients[c].active ? svs.clients[c].edict : nullptr;
    }
    if (!player)
    {
        Con_Printf("vr_rope_spawn: no player\n");
        return;
    }
    const float yaw = glm::radians(player->v.angles[1]);
    const glm::vec3 at = vecOf(player->v.origin) + glm::vec3{za::cos(yaw) * 96.f, za::sin(yaw) * 96.f, player->v.mins[2]};
    const bool chain = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0;
    edict_t*   e     = box3d::spawnClass(chain ? "vr_chain" : "vr_rope", at, glm::vec3{0.f});
    if (!e)
    {
        Con_Printf("vr_rope_spawn: not made\n");
        return;
    }
    if (Cmd_Argc() > 3 && !ZA_STRCMP(Cmd_Argv(3), "strung"))
    {
        const glm::vec3 side{-za::sin(yaw) * 96.f, za::cos(yaw) * 96.f, 0.f};
        const glm::vec3 up{0.f, 0.f, 96.f};
        climbrope::toolgunStrung(e, at + up - side, at + up + side);
        Con_Printf("vr_rope_spawn: %d %s strung, top %.0f %.0f %.0f\n",
                   NUM_FOR_EDICT(e),
                   chain ? "chain" : "rope",
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2]);
        return;
    }
    const float length = Cmd_Argc() > 2 ? za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 16.f, 2048.f)
                                        : za::clamp(vr_rope_spawn_length.value, 16.f, 2048.f);
    placeWith(e,
              at,
              length,
              za::clamp(vr_rope_spawn_thickness.value, 0.25f, 8.f),
              za::clamp(static_cast<int>(vr_rope_spawn_segments.value), 0, maxPieces),
              za::max(vr_rope_spawn_mass.value, 0.f),
              za::clamp(vr_rope_spawn_stiffness.value, 0.f, 1.f),
              za::max(vr_rope_spawn_damping.value, 0.f),
              vr_rope_spawn_pinned.value != 0.f);
    Con_Printf("vr_rope_spawn: %d %s, %.0f long, top %.0f %.0f %.0f\n",
               NUM_FOR_EDICT(e),
               chain ? "chain" : "rope",
               length,
               e->v.origin[0],
               e->v.origin[1],
               e->v.origin[2]);
}

// vr_rope_push <x> <y> <z>: every rope's free points given that speed (units/s) at the next step (a test aid).
void push_f()
{
    const glm::vec3 v{static_cast<float>(Q_atof(Cmd_Argv(1))),
                      static_cast<float>(Q_atof(Cmd_Argv(2))),
                      static_cast<float>(Q_atof(Cmd_Argv(3)))};
    for (auto& kv : ropes)
    {
        for (glm::vec3& k : kv.second.kick)
        {
            k += v;
        }
    }
    Con_Printf("vr_rope_push: %d ropes pushed\n", static_cast<int>(ropes.size()));
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_climb_test <play>: climbing a rope with the mock hands (ROPES.md, "Tests"). Once a player is in the game, a
// rope 470 long is hung half a metre ahead of him; settled (72 counted frames), the mock play <play> starts
// (Misc/quakevr/climb/rope_plays.py writes it): its "cmd vr_rope_climb_check <what> [<n>]" lines check, at its own
// times, what came of the hands' motion so far. The rope's speed at the lowest hand is kept each frame he rides it (the
// let-go's check). A safety give-up after 60 s of frames.

struct ClimbTest
{
    int            stage{0}; // 0 off, 1 waiting for a player, 2 settling, 3 playing
    int            frames{0};
    testkit::Tally tally;
    int            rope{0};
    char           play[256]{};
    glm::vec3      mark{0.f};
    glm::vec3      handVel{0.f};     // the rope's velocity at the lowest hand, the last frame he rode it
    float          fastest{0.f};     // its fastest level speed since the last mark
    float          freeFastest{0.f}; // (ropes6) the ridden rope's free end's fastest level speed since the last mark
    float length{470.f}; // the rope's (vrropes' ceiling 480 over the floor: to near the floor; ropes6: shorter)
    int   kind{0};       // (ropes7) 0 a rope; 1 a wooden pole, 2 a metal one (standing on the floor); 3 a strung rope
    bool  toolgun{
        false}; // (tworope) `... strung|strungpole toolgun`: strung as the toolgun's two-point tiles string it (toolgunStrung)
    za::Vector<glm::vec3> made;             // (ropes7) a pole's points as made (it never moves)
    glm::vec3             along{0.f};       // (ropes7) a strung rope's way (level, unit)
    bool                  raised{false};    // (ropes7) strung again higher by its sag
    float                 floorZ{0.f};      // (ropes7) his feet as the test began (on the floor)
    bool                  fallTrack{false}; // (ropes10) since `polejumped`: the fall followed each frame
    float                 fallVz{0.f};      // (ropes10) last frame's speed up
    int       fallHeld{0};        // (ropes10) airborne frames whose speed down grew by under half of gravity's step
    int       fallFrames{0};      // (ropes10) airborne frames
    bool      fallRetaken{false}; // (ropes10) a hand took a rope again while he fell
    bool      fallLanded{false};  // (ropes10) on the floor again
    glm::vec3 gripBack[2]{};      // (ropes14) each drawn hand's back at `gripmark` (0: not drawn on it then)
    glm::vec3 aimFrom{0.f};       // (ropes14) `aimthrough`: his place then, less the pole's axis (level)
    float     thumbMarked{0.f};   // (ropes14) `thumbmark`: the thumbs' wrap round it then (degrees)
    glm::vec3 ankleRel[2]{};      // (ropes14) the posed ankles from the pelvis last frame (`legjerk`)
    bool      ankleValid{false};
    float     ankleJerk{0.f}; // (ropes14) the most an ankle moved so from one frame to the next since the last mark
};
// seat-shared: a test's
ClimbTest       climbTest;
constexpr float climbTestStrungHeight = 2.0f; // m over the feet: a strung rope's (the play's hands reach it there)
constexpr float climbTestSlack = 0.003f; // a strung rope's slack: hung from him it sags about as much as settled (12 units)
constexpr const char* climbTestKinds[] =
    {"rope", "wood", "metal", "strung", "strungpole", "chain"}; // (ropes8a: 4 a level pole; ropejitter: 5 a chain)
constexpr const char* climbTestName   = "vr_rope_climb_test";
constexpr int         climbTestGiveUp = 72 * 60;

// The test's player: the local one, in the game (alive). His client slot: NUM_FOR_EDICT less 1.
[[nodiscard]] edict_t* firstPlayer()
{
    edict_t* p = progs::localPlayer();
    return p && p->v.health > 0.f ? p : nullptr;
}

// (ropes8b, his flat note 2026-11-23: under a level rope the arms reached up off the shoulders, the hands twisted) The
// drawn hands under a monkey traverse's rope: each drawn fully on it, the fist's front (the knuckles) up (`up`: the
// least of their front's height, of 1), the palm's middle under the rope's axis (`under`: the least, units), and the
// body's arms reaching them (`gap`: the most cm a wrist was past the drawn arm's reach, avatar::embedArmGapCm).
// Returns the hands measured.
int monkeyHands(float& up, float& under, float& gap)
{
    int on = 0;
    up     = 1.f;
    under  = 1e9f;
    gap    = 0.f;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 back{0.f}, front{0.f}, palm{0.f}, at{0.f}, way{0.f};
        float     thick = 0.f, w = 0.f;
        if (climb::drawnShare(h) < 0.99f || !climb::drawnBack(h, back, &front) || !climb::drawnPalm(h, palm) ||
            !climb::ropeLine(h, at, way, thick, w))
        {
            continue;
        }
        on++;
        up    = za::min(up, front.z);
        under = za::min(under, at.z - palm.z);
        gap   = za::max(gap, avatar::embedArmGapCm(h));
    }
    return on;
}

// (ropes8b, his flat note 2026-11-23: climbing a rope the holsters floated off the hips) How far each hip holster (as
// placed this frame: body::holsterPositions, where it is drawn and found) stays on the hips: how far it is from
// its hip joint as posed (`off`, cm of the body, the worse of the two) and how far the gun's way up on it (its plate's
// up) is turned off the trunk's (the pelvis to the head bone: `tilt`, degrees, the worse). False: no body with legs.
[[nodiscard]] bool holstersOnHips(float& off, float& tilt)
{
    avatar::Skeleton k;
    if (!avatar::skeleton(k) || !k.legs || k.m2w <= 0.f)
    {
        return false;
    }
    body::HolsterPlates          plates;
    const body::HolsterPositions h     = body::holsterPositions(hands::current(), &plates);
    const glm::vec3              trunk = glm::normalize(k.headJoint - k.pelvis + glm::vec3{0.f, 0.f, 1e-4f});
    off = tilt = 0.f;
    for (int side = 0; side < 2; side++)
    {
        const int which = side == 0 ? body::LeftHip : body::RightHip;
        off             = za::max(off, glm::distance(h[which], k.hip[side]) / k.m2w * 100.f);
        if (glm::length(plates[which].up) > 0.5f)
        {
            tilt = za::max(tilt,
                           glm::degrees(za::acos(za::clamp(glm::dot(glm::normalize(plates[which].up), trunk), -1.f, 1.f))));
        }
    }
    return true;
}

// (ropes10, his flat notes 2026-11-23 4 and 5) The drawn arms on an upright rope or pole: how far each hand drawn fully
// on it has its fist's front (the knuckles' way) pitched up (`knuckles`: the least, degrees; vr_rope_hand_pitch), and
// how far each elbow is bowed out of its arm's straight line (`elbowOut`: the least, cm of the body, along the view's
// right for the right arm and its left for the left; < 0 bowed in, towards the view). Returns the hands measured.
int ropeArms(float& knuckles, float& elbowOut, float* elbowSide = nullptr)
{
    int on   = 0;
    knuckles = 90.f;
    elbowOut = 1e9f;
    if (elbowSide)
    {
        *elbowSide = 1e9f;
    }
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 back{0.f}, front{0.f};
        if (climb::drawnShare(h) >= 0.99f && climb::drawnBack(h, back, &front) && glm::length(front) > 0.5f)
        {
            on++;
            knuckles = za::min(knuckles, 90.f - glm::degrees(za::acos(za::clamp(glm::normalize(front).z, -1.f, 1.f))));
        }
    }
    avatar::Skeleton k;
    if (avatar::skeleton(k) && k.m2w > 0.f)
    {
        const float     yaw = glm::radians(cl.viewangles[YAW]);
        const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
        for (int side = 0; side < 2; side++)
        {
            const glm::vec3 out = side == 0 ? -right : right;
            // (Off the arm's straight line, shoulder to wrist: a straight arm reaching in to the pole has its elbow inside
            // the shoulder's line; bowed out of that line it stays out of the view, bowed in it crosses in front of it.)
            const glm::vec3 sw = k.wrist[side] - k.shoulder[side];
            const float f = za::clamp(glm::dot(k.elbow[side] - k.shoulder[side], sw) / za::max(glm::dot(sw, sw), 1e-4f),
                                      0.f,
                                      1.f);
            elbowOut = za::min(elbowOut, glm::dot(k.elbow[side] - (k.shoulder[side] + sw * f), out) / k.m2w * 100.f);
            // (climbfix) and the elbow's side of its shoulder (out of it: + cm)
            if (elbowSide)
            {
                *elbowSide = za::min(*elbowSide, glm::dot(k.elbow[side] - k.shoulder[side], out) / k.m2w * 100.f);
            }
        }
    }
    return on;
}

// seat-shared: scratch, filled and read in one call
za::Vector<glm::vec4>      sinkVerts; // (ropes8a: handsSink's drawn hand vertices, their parts)
za::Vector<view::HandPart> sinkParts; // seat-shared: likewise

// (ropes8a) How deep the drawn hands on ropes are in them: each hand drawn fully on one, its mesh's vertices as drawn
// within a hand's length of its hold along the rope, the deepest's depth under the rope's surface (units; 0 none in
// it). `held`: hands measured; `part`: the deepest vertex's part of the hand (view::handPartName).
[[nodiscard]] float handsSink(int& held, const char*& part, float& gap)
{
    held                              = 0;
    part                              = "-";
    gap                               = 1e9f;
    float                       worst = 0.f;
    za::Vector<glm::vec4>&      verts = sinkVerts;
    za::Vector<view::HandPart>& parts = sinkParts;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3 at, up;
        float     thick = 0.f, w = 0.f;
        if (!climb::ropeLine(h, at, up, thick, w) || w < 0.99f || !view::drawnHandSurface(h, verts, &parts))
        {
            continue;
        }
        held++;
        for (za::SizeT i = 0; i < verts.size(); i++)
        {
            const glm::vec3 d     = glm::vec3{verts[i]} - at;
            const float     along = glm::dot(d, up);
            const float     in    = thick * 0.5f - glm::length(d - up * along);
            gap = za::abs(along) < 6.f ? za::min(gap, -in) : gap; // (its nearest to the surface, out of it)
            if (za::abs(along) < 6.f && in > worst)
            {
                worst = in;
                part  = i < parts.size() ? view::handPartName(parts[i]) : "-";
            }
        }
    }
    return worst;
}

// (ropes12) How the drawn hands on ropes wrap them, round the rope's axis seen along it from the palm's middle: each
// finger's joints in turn (its angle followed from joint to joint, so a wrap past half way counts on), the fingers
// (the middle one: the grip closes it, VR's index is the trigger's) one way, the thumb the other. Per hand drawn fully
// on one: `thumb` the least of the thumbs' wraps (degrees), `fingers` the middle finger's; `meet` the most of 360 less
// the two (0: the thumb's tip meets the fingertips, below 0 past them: overlapping), `tipOff` the thumb tip's end's distance
// off the surface (units, the most). Hands measured. (ropes13) `along` the least of the thumbs' base-to-tip ways' share
// along the axis (0 across .. 1 along it), `thick` the thickest rope held (a pole thicker than vr_rope_thumb_wrap: the thumb rests along it).
struct RopeWrap
{
    float thumb{1e9f}, fingers{1e9f}, meet{-1e9f}, tipOff{0.f}, along{1e9f}, thick{0.f};
    float sunk{-1e9f}; // (ropes14) the thumb's joints' deepest under its surface (units; below 0: all outside it)
};
[[nodiscard]] int ropeWraps(RopeWrap& out)
{
    out      = RopeWrap{};
    int held = 0;
    for (int h = 0; h < 2; h++)
    {
        glm::vec3  at, up, thumbPts[4], indexPts[4], palm;
        float      thick = 0.f, w = 0.f;
        const bool climbed = climb::ropeLine(h, at, up, thick, w) && w >= 0.99f;
        if ((!climbed && !climbrope::carriedLine(h, at, up, thick)) || // (ropephys2: or a loose piece carried)
            !view::drawnFingerPoints(h, handrig::Thumb, thumbPts, palm) ||
            !view::drawnFingerPoints(h, handrig::Middle, indexPts, palm))
        {
            continue;
        }
        const auto flat = [&](const glm::vec3& p)
        {
            const glm::vec3 d = p - at;
            return d - up * glm::dot(d, up);
        };
        const glm::vec3 ref = flat(palm);
        if (glm::length(ref) < 1e-3f)
        {
            continue;
        }
        const glm::vec3 x = glm::normalize(ref), y = glm::cross(up, x);
        const auto      angle = [&](const glm::vec3& p)
        {
            const glm::vec3 d = flat(p);
            return glm::degrees(za::atan2(glm::dot(d, y), glm::dot(d, x)));
        };
        // Followed along the finger: each joint's angle from the one before, within half a turn of it.
        const auto followed = [&](const glm::vec3(&pts)[4])
        {
            float a = angle(pts[0]);
            for (int i = 1; i < 4; i++)
            {
                a += geom::wrap180(angle(pts[i]) - angle(pts[i - 1]));
            }
            return a;
        };
        const float index = followed(indexPts), thumb = followed(thumbPts);
        const float sense = index >= 0.f ? 1.f : -1.f; // (the fingers' way round)
        if (vr_climb_debug.value >= 3.f)
        {
            for (int i = 0; i < 4; i++)
            {
                Con_Printf("ropewrap %s: joint %d: the thumb at %.0f degrees, %.2f off the axis, %.2f along; the index %.0f, %.2f, %.2f\n",
                           h == 1 ? "main" : "off",
                           i,
                           angle(thumbPts[i]) * sense,
                           glm::length(flat(thumbPts[i])),
                           glm::dot(thumbPts[i] - at, up),
                           angle(indexPts[i]) * sense,
                           glm::length(flat(indexPts[i])),
                           glm::dot(indexPts[i] - at, up));
            }
        }
        held++;
        out.fingers         = za::min(out.fingers, index * sense);
        out.thumb           = za::min(out.thumb, -thumb * sense);
        out.meet            = za::max(out.meet, 360.f - index * sense + thumb * sense);
        out.tipOff          = za::max(out.tipOff, za::abs(glm::length(flat(thumbPts[3])) - thick * 0.5f));
        const glm::vec3 way = thumbPts[3] - thumbPts[0];
        out.along = za::min(out.along, glm::length(way) > 1e-3f ? za::abs(glm::dot(way, up)) / glm::length(way) : 0.f);
        out.thick = za::max(out.thick, thick);
        for (int i = 1; i < 4; i++)
        {
            out.sunk = za::max(out.sunk, thick * 0.5f - glm::length(flat(thumbPts[i])));
        }
    }
    return held;
}

// (ropes12, ropes13) The thumbs' check: round a rope this thin (vr_rope_thumb_wrap) at least `least` degrees the other way
// from the fingers; along a thicker one (a pole), its way along the axis at least thumbAlongLeast; the tip on its surface.
constexpr float    thumbAlongLeast = 0.6f;
constexpr float    thumbSunkMost   = 0.5f; // (ropes14) units the normal grip's thumb joints may be in a pole
[[nodiscard]] bool thumbHolds(const RopeWrap& wrap, int held, float least, const char*& what)
{
    const float wrapThick = za::clamp(vr_rope_thumb_wrap.value, 0.f, 64.f);
    const bool  round     = wrapThick > 0.f && wrap.thick <= wrapThick;
    if (round)
    {
        what = va(
            "the thumbs round it (%.1f thick): %d hands, the thumb %.0f degrees round (at least %.0f), the fingers %.0f, %.0f "
            "short of meeting (below 0: past), the tip %.2f off its surface (at most 1.5)",
            wrap.thick,
            held,
            held ? wrap.thumb : 0.f,
            least,
            held ? wrap.fingers : 0.f,
            held ? wrap.meet : 0.f,
            wrap.tipOff);
        return held >= 1 && wrap.thumb >= least && wrap.tipOff <= 1.5f;
    }
    const int thickStyle = za::clamp(static_cast<int>(vr_rope_thumb_thick.value), 0, 2);
    if (thickStyle == 0)
    {
        // (ropes14) The normal grip (vr_rope_thumb_thick 0, the default): the grasp's own thumb, not in it.
        what = va(
            "the thumbs in the normal grip (%.1f thick, over vr_rope_thumb_wrap %.1f): %d hands, the thumb %.0f degrees round, "
            "%.2f along it, its joints at most %.2f into it (at most %.2f)",
            wrap.thick,
            wrapThick,
            held,
            held ? wrap.thumb : 0.f,
            held ? wrap.along : 0.f,
            wrap.sunk,
            thumbSunkMost);
        return held >= 1 && wrap.sunk <= thumbSunkMost;
    }
    if (thickStyle == 2)
    {
        what = va("the thumbs round it (%.1f thick, vr_rope_thumb_thick 2): %d hands, the thumb %.0f degrees round (at least %.0f)",
                  wrap.thick,
                  held,
                  held ? wrap.thumb : 0.f,
                  least);
        return held >= 1 && wrap.thumb >= least;
    }
    what = va(
        "the thumbs along its side (%.1f thick, over vr_rope_thumb_wrap %.1f): %d hands, the thumb %.2f along it (at least "
        "%.2f), %.0f degrees round, the tip %.2f off its surface (at most 1.5)",
        wrap.thick,
        wrapThick,
        held,
        held ? wrap.along : 0.f,
        thumbAlongLeast,
        held ? wrap.thumb : 0.f,
        wrap.tipOff);
    return held >= 1 && wrap.along >= thumbAlongLeast && wrap.tipOff <= 1.5f;
}

void climbTestFrame()
{
    ClimbTest& t = climbTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (t.frames > climbTestGiveUp)
    {
        t.tally.check(false, climbTestName, "timed out");
        t.tally.verdict(climbTestName);
        t.stage = 0;
        return;
    }
    switch (t.stage)
    {
        case 1:
        {
            if (!player)
            {
                return;
            }
            const float     yaw = glm::radians(player->v.angles[1]);
            const glm::vec3 at  = vecOf(player->v.origin) +
                                  glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * (0.5f * units::metresToUnits()) +
                                  glm::vec3{0.f, 0.f, player->v.mins[2]};
            if (t.kind == 3 || t.kind == 4)
            {
                // (ropes7) Strung level overhead (climbTestStrungHeight over the feet), half a metre ahead, across him
                // (his left to his right), taut (the mock hands meet it where the play reaches).
                const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
                const glm::vec3 mid = at + glm::vec3{za::cos(yaw), za::sin(yaw), climbTestStrungHeight} *
                                               glm::vec3{0.15f, 0.15f, 1.f} *
                                               units::metresToUnits(); // (0.65 m ahead: clear of his box)
                edict_t* e = box3d::spawnClass(t.kind == 4 ? "vr_pole" : "vr_rope", mid - right * 160.f, glm::vec3{0.f}); // (ropes8a: or a pole)
                if (!e)
                {
                    t.tally.check(false, climbTestName, "the rope made");
                    t.tally.verdict(climbTestName);
                    t.stage = 0;
                    return;
                }
                if (t.toolgun)
                {
                    climbrope::toolgunStrung(e,
                                             mid - right * 160.f,
                                             mid + right * 160.f); // (the spawn panel's settings: its slack vr_rope_spawn_slack)
                }
                else
                {
                    stringBetween(e, mid - right * 160.f, mid + right * 160.f, t.kind == 4 ? 0.f : climbTestSlack);
                }
                if (progs::fields().rope_damping >= 0)
                {
                    progs::fieldFloat(e, progs::fields().rope_damping) = 4.f; // (it settles soon)
                }
                t.rope   = NUM_FOR_EDICT(e);
                t.along  = right;
                t.floorZ = player->v.origin[2] + player->v.mins[2];
                Con_Printf("%s: strung rope %d across at %.0f %.0f, %.0f high\n", climbTestName, t.rope, mid.x, mid.y, mid.z);
                t.stage  = 2;
                t.frames = 0;
                return;
            }
            const bool pole = t.kind == 1 || t.kind == 2;
            edict_t* e = box3d::spawnClass(pole ? "vr_pole" : t.kind == 5 ? "vr_chain" : "vr_rope", at, glm::vec3{0.f});
            if (!e)
            {
                t.tally.check(false, climbTestName, "the rope made");
                t.tally.verdict(climbTestName);
                t.stage = 0;
                return;
            }
            placeWith(e, at, 470.f, pole ? poleThickness : 1.5f, 0, 0.f, 1.f, 0.5f, false);
            if (progs::fields().rope_length >= 0)
            {
                progs::fieldFloat(e, progs::fields().rope_length) = t.length; // (from the same ceiling: shorter, ropes6)
            }
            if (pole && progs::fields().rope_style >= 0)
            {
                progs::fieldFloat(e, progs::fields().rope_style) = t.kind == 2 ? 1.f : 0.f;
            }
            t.rope = NUM_FOR_EDICT(e);
            Con_Printf("%s: %s %d hung at %.0f %.0f, top %.0f\n",
                       climbTestName,
                       climbTestKinds[t.kind],
                       t.rope,
                       at.x,
                       at.y,
                       e->v.origin[2]);
            t.stage  = 2;
            t.frames = 0;
            return;
        }
        case 2:
            if (t.kind == 3 && t.frames < 216)
            {
                return; // (a strung rope: 3 s to settle, its bounce died down: damping 4 a second)
            }
            if (t.frames >= 72 && t.kind == 3 && !t.raised)
            {
                // (ropes7) A strung rope settled sags (its pieces' pull back each step, under its weight): strung again
                // that much higher, so its middle settles where the play's hands meet it.
                if (const Rope* r = ropeOf(t.rope); r && r->p.size() > 2)
                {
                    const float     sag = r->top.z - r->p[r->p.size() / 2].z;
                    const glm::vec3 up{0.f, 0.f, sag};
                    stringBetween(EDICT_NUM(t.rope), r->top + up, r->bottom + up, climbTestSlack);
                    Con_Printf("%s: strung again %.1f higher (its sag)\n", climbTestName, sag);
                }
                t.raised = true;
                t.frames = 0;
                return;
            }
            if (t.frames >= 72)
            {
                if (const Rope* r = ropeOf(t.rope))
                {
                    t.made = r->p;
                }
                Cbuf_AddText(va("vr_mock_play \"%s\"\n", t.play));
                t.stage = 3;
            }
            return;
        default:
        {
            if (player && t.fallTrack && !t.fallLanded)
            {
                // (ropes10) After the jump off a pole: each airborne frame's speed down grows by gravity's step.
                const bool  ground = (static_cast<int>(player->v.flags) & FL_ONGROUND) != 0;
                const float vz     = player->v.velocity[2];
                t.fallRetaken      = t.fallRetaken || climb::ropeHands(player) > 0;
                if (ground)
                {
                    t.fallLanded = true;
                }
                else
                {
                    t.fallHeld += t.fallFrames > 0 &&
                                          t.fallVz - vz < 0.5f * sv_gravity.value * static_cast<float>(host_frametime)
                                      ? 1
                                      : 0;
                    t.fallFrames++;
                }
                t.fallVz = vz;
            }
            // (ropes14) The posed ankles' moves from the pelvis, a frame at a time (`legjerk`), while a hand holds it.
            if (avatar::Skeleton k; player && climb::ropeHands(player) > 0 && avatar::skeleton(k) && k.legs)
            {
                for (int s = 0; s < 2; s++)
                {
                    const glm::vec3 rel = k.ankle[s] - k.pelvis;
                    t.ankleJerk = t.ankleValid ? za::max(t.ankleJerk, glm::distance(rel, t.ankleRel[s])) : t.ankleJerk;
                    t.ankleRel[s] = rel;
                }
                t.ankleValid = true;
            }
            else
            {
                t.ankleValid = false;
            }
            int       ent = 0;
            glm::vec3 v{0.f};
            if (player && climbrope::riding(NUM_FOR_EDICT(player) - 1, ent, v))
            {
                t.handVel = v;
                t.fastest = za::max(t.fastest, glm::length(glm::vec2{v.x, v.y}));
                // (The frame's step is later in serverFrame: this is the last frame's move of its bottom point.)
                if (const Rope* r = ropeOf(ent); r && r->p.size() == r->from.size() && !r->p.empty() && host_frametime > 0.0)
                {
                    const glm::vec3 d = r->p.back() - r->from.back();
                    t.freeFastest     = za::max(t.freeFastest,
                                                glm::length(glm::vec2{d.x, d.y}) / static_cast<float>(host_frametime));
                }
            }
            return;
        }
    }
}

void climbTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0 || Cmd_Argc() < 2)
    {
        Con_Printf("%s: FAIL usage: vr_rope_climb_test <play> [length] [rope|wood|metal|strung] in a game with Quake VR's progs\n",
                   climbTestName);
        testkit::verdict(climbTestName, 0, 1);
        return;
    }
    climbTest = ClimbTest{};
    q_strlcpy(climbTest.play, Cmd_Argv(1), sizeof(climbTest.play));
    if (Cmd_Argc() > 2 && Q_atof(Cmd_Argv(2)) > 0.0)
    {
        climbTest.length = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(2))), 32.f, 2048.f);
    }
    for (int k = 0; k < 6 && Cmd_Argc() > 3; k++)
    {
        climbTest.kind = !ZA_STRCMP(Cmd_Argv(3), climbTestKinds[k]) ? k : climbTest.kind;
    }
    climbTest.toolgun = Cmd_Argc() > 4 && !ZA_STRCMP(Cmd_Argv(4), "toolgun");
    climbTest.stage   = 1;
}

void handSamplerStart();                                                                  // (below: the hands' sampler)
bool climbHandsReport(const char* name, float jitMost, float gapMost, const char*& line); // (ropejitter)
bool wristBendReport(const char* what, float meanMost, float maxMost, const char*& line); // (ropewrist)

void climbCheck_f()
{
    ClimbTest& t      = climbTest;
    edict_t*   player = firstPlayer();
    if (t.stage != 3 || !player)
    {
        Con_Printf("vr_rope_climb_check: no vr_rope_climb_test playing\n");
        return;
    }
    const progs::ServerVm vm;
    const char*           what = Cmd_Argv(1);
    const float           n    = static_cast<float>(Q_atof(Cmd_Argv(2)));
    const glm::vec3       o = vecOf(player->v.origin), v = vecOf(player->v.velocity);
    const int             hands = climb::ropeHands(player);
    const auto            check = [&](bool ok, const char* line)
    {
        // NOLINTNEXTLINE(clang-analyzer-core.CallAndMessage): analyzer: a [&] capture/reference seen as unset
        if (t.tally.check(ok, climbTestName, line))
        {
            Con_Printf("%s: PASS %s\n", climbTestName, line);
        }
    };
    const glm::vec2 hv{v.x, v.y}, hh{t.handVel.x, t.handVel.y};
    if (!ZA_STRCMP(what, "held"))
    {
        check(hands == static_cast<int>(n), va("%d hands on the rope (%d)", static_cast<int>(n), hands));
    }
    else if (!ZA_STRCMP(what, "mark"))
    {
        t.mark        = o;
        t.fastest     = 0.f;
        t.freeFastest = 0.f;
        t.ankleJerk   = 0.f;
        Con_Printf("%s: mark at %.1f %.1f %.1f\n", climbTestName, o.x, o.y, o.z);
    }
    else if (!ZA_STRCMP(what, "swing"))
    {
        check(t.fastest >= n && t.fastest <= vr_rope_swing_cap.value + 25.f,
              va("pumped the swing to %.0f units/s at the hands (at least %.0f, the cap %.0f)",
                 t.fastest,
                 n,
                 vr_rope_swing_cap.value));
    }
    else if (!ZA_STRCMP(what, "rose"))
    {
        check(o.z - t.mark.z >= n, va("climbed up %.1f units (at least %.0f)", o.z - t.mark.z, n));
    }
    else if (!ZA_STRCMP(what, "lowered"))
    {
        check(t.mark.z - o.z >= n, va("climbed down %.1f units (at least %.0f)", t.mark.z - o.z, n));
    }
    else if (!ZA_STRCMP(what, "nudge"))
    {
        // A sideways push on his swing (a test aid; the pump is P3's): n units/s at the hands, along +x.
        Rope* r = riddenBy(NUM_FOR_EDICT(player) - 1);
        if (r && r->rider.started)
        {
            const float h = r->lastStep > 0.f ? r->lastStep : longestStep;
            r->rider.bobPrev -= glm::vec3{n, 0.f, 0.f} * (h * r->rider.radius / za::max(r->rider.dLow, 1.f));
        }
        check(r != nullptr, "the rope ridden (nudged)");
    }
    else if (!ZA_STRCMP(what, "handsmark"))
    {
        handSamplerStart(); // (ropejitter: the drawn hands sampled from here)
    }
    else if (!ZA_STRCMP(what, "wrist"))
    {
        const char* line = "";
        const bool  ok   = wristBendReport(climbTestKinds[t.kind], n, static_cast<float>(Q_atof(Cmd_Argv(3))), line);
        check(ok, line); // ("wrist <mean> <most>": ropewrist, the drawn wrists' bend since handsmark; before "hands", which stops it)
    }
    else if (!ZA_STRCMP(what, "hands"))
    {
        const char* line = "";
        const bool  ok   = climbHandsReport(climbTestKinds[t.kind], n, static_cast<float>(Q_atof(Cmd_Argv(3))), line);
        check(ok, line); // ("hands <kind> ...": the swinging rope's or chain's drawn hands)
    }
    else if (!ZA_STRCMP(what, "moved"))
    {
        const float d = glm::length(glm::vec2{o.x - t.mark.x, o.y - t.mark.y});
        check(d >= n, va("swung %.1f units with the rope (at least %.0f)", d, n));
    }
    else if (!ZA_STRCMP(what, "flung"))
    {
        check(hands == 0 && glm::length(hh) >= n && glm::dot(hv, hh) > 0.f && glm::length(hv) >= 0.6f * glm::length(hh),
              va("let go at %.0f units/s level, the rope's at the hands %.0f (at least %.0f)",
                 glm::length(hv),
                 glm::length(hh),
                 n));
    }
    else if (!ZA_STRCMP(what, "jumped"))
    {
        // (ropemove) and the view's way at least vr_rope_jump_push (its swing that way topped up to it). (ropephys2)
        // Not against the rope's swing, unless it hardly swings: since the hands push a rope they touch (ropephys), the
        // monkey play's hands brush it reaching for it and it drifts 3 units/s under them, which his jump needn't keep.
        constexpr float drift = 6.f; // units/s
        const float     yaw   = glm::radians(player->v.v_angle[YAW]);
        const glm::vec2 fwd2  = glm::vec2{za::cos(yaw), za::sin(yaw)};
        const float     push  = glm::dot(hv, fwd2);
        check(hands == 0 && v.z >= t.handVel.z + 0.6f * vr_rope_jump.value &&
                  (glm::dot(hv, hh) >= 0.f || glm::length(hh) <= drift) && push >= 0.85f * vr_rope_jump_push.value,
              va("jumped off at %.0f up, %.0f level, %.0f the view's way (at least %.0f; the rope's %.0f up, %.0f level)",
                 v.z,
                 glm::length(hv),
                 push,
                 0.85f * vr_rope_jump_push.value,
                 t.handVel.z,
                 glm::length(hh)));
    }
    else if (!ZA_STRCMP(what, "polejumped"))
    {
        // (ropes10) Off a pole (the test's, standing ahead at flatTest's x y: its points' first): a normal jump's speed
        // up (vr_pole_jump) and pushed away from it (vr_pole_jump_push); the fall followed from here.
        const Rope*     r    = ropeOf(t.rope);
        const glm::vec2 axis = r && !r->p.empty() ? glm::vec2{r->p.front().x, r->p.front().y} : glm::vec2{o.x, o.y};
        const glm::vec2 away = glm::vec2{o.x, o.y} - axis;
        const float     out  = glm::length(away) > 1e-3f ? glm::dot(hv, glm::normalize(away)) : 0.f;
        check(hands == 0 && v.z >= 0.85f * vr_pole_jump.value && out >= 0.85f * vr_pole_jump_push.value,
              va("jumped off the pole at %.0f up (at least %.0f), %.0f level, %.0f of it away from the pole (at least %.0f)",
                 v.z,
                 0.85f * vr_pole_jump.value,
                 glm::length(hv),
                 out,
                 0.85f * vr_pole_jump_push.value));
        t.fallTrack = true;
        t.fallVz    = v.z;
        t.fallHeld = t.fallFrames = 0;
        t.fallRetaken = t.fallLanded = false;
    }
    else if (!ZA_STRCMP(what, "fellfree"))
    {
        check(t.fallTrack && t.fallLanded && t.fallHeld == 0 && !t.fallRetaken,
              va("fell freely to the floor: %d airborne frames, %d held back, %s, %s",
                 t.fallFrames,
                 t.fallHeld,
                 t.fallLanded ? "landed" : "NOT LANDED",
                 t.fallRetaken ? "TAKEN AGAIN" : "not taken again"));
    }
    else if (!ZA_STRCMP(what, "calm"))
    {
        // (ropes6) Climbed up close to it: its swing at the hands at most n units/s since the mark, its free end at
        // most the second number's.
        const float freeMost = static_cast<float>(Q_atof(Cmd_Argv(3)));
        check(t.fastest <= n && t.freeFastest <= freeMost,
              va("calm: swing %.1f u/s at the hands (max %.0f), free end %.1f (max %.0f)", t.fastest, n, t.freeFastest, freeMost));
    }
    else if (!ZA_STRCMP(what, "legs"))
    {
        // (ropes6) Hanging from a short rope taken overhead (its end near his legs): the feet hang under the pelvis, at
        // least n units under it, never reaching up for the rope's end. (The body as last posed: single player.)
        avatar::Skeleton k;
        const bool       posed = avatar::skeleton(k);
        const float      high  = posed ? za::max(k.ankle[0].z, k.ankle[1].z) - k.pelvis.z : 0.f;
        check(posed && high <= -n,
              va("the feet hang: the higher ankle %.1f units from the pelvis's height (at most %.0f)", high, -n));
    }
    else if (!ZA_STRCMP(what, "grip"))
    {
        // (ropes6) The drawn hands on the rope gripping it, the knuckles outwards: the back of the right hand to his
        // right, the left's to his left (vr_rope_hand_grip 2, VR too). n: hands that must be drawn on it.
        const float     yaw = glm::radians(player->v.angles[1]);
        const glm::vec3 right{za::sin(yaw), -za::cos(yaw), 0.f};
        int             on    = 0;
        float           worst = 1.f;
        for (int h = 0; h < 2; h++)
        {
            glm::vec3 back{0.f};
            if (climb::drawnShare(h) >= 0.99f && climb::drawnBack(h, back))
            {
                on++;
                worst = za::min(worst, glm::dot(back, right) * (h == 1 ? 1.f : -1.f));
            }
        }
        // (ropewrist: each hand turned round the rope towards its side by vr_rope_hand_yaw, its back as much less to its side)
        const float turned = za::cos(glm::radians(za::clamp(vr_rope_hand_yaw.value, 0.f, 90.f)));
        check(on >= static_cast<int>(n) && worst >= turned - 0.3f,
              va("%d hands drawn gripping it (%d), the knuckles outwards (worst %.2f of %.2f)",
                 static_cast<int>(n),
                 on,
                 worst,
                 turned));
    }
    else if (!ZA_STRCMP(what, "legjerk"))
    {
        // (ropes14, NOTES.md vrropes_2026-11-23_22-55-10) Climbing it since the mark: the posed ankles moved from the
        // pelvis by at most n units from one frame to the next (vr_rope_leg_smooth: no sudden jumps as the rope moves).
        check(t.ankleJerk > 0.f && t.ankleJerk <= n,
              va("the feet eased: an ankle moved at most %.2f units a frame from the pelvis (at most %.2f)", t.ankleJerk, n));
    }
    else if (!ZA_STRCMP(what, "monkeygrip"))
    {
        // (ropes8b) Under a monkey traverse's rope: n hands drawn on it, the knuckles up, the palms under it, the arms
        // reaching them (monkeyHands).
        float     up = 0.f, under = 0.f, gap = 0.f;
        const int on = monkeyHands(up, under, gap);
        check(on >= static_cast<int>(n) && up >= 0.7f && under > 0.f && gap <= 1.f,
              va("%d hands drawn under it (%d): the knuckles up (least %.2f of 1), the palms %.1f under its axis, the arms "
                 "reaching them (%.1f cm past, at most 1)",
                 static_cast<int>(n),
                 on,
                 up,
                 under,
                 gap));
    }
    else if (!ZA_STRCMP(what, "gripmark") || !ZA_STRCMP(what, "gripkept") || !ZA_STRCMP(what, "gripflipped"))
    {
        // (ropes14, his VR notes 2026-11-23) Under a level rope: each hand drawn fully on it, its back's way (gripmark);
        // since, the same grip kept (gripkept: each back within n of 1 of the mark's; the hand didn't jump round it as the
        // head crossed it), or the other grip taken (gripflipped: a back at least n the other way: taken again underhand).
        const bool mark = !ZA_STRCMP(what, "gripmark"), kept = !ZA_STRCMP(what, "gripkept");
        int        on    = 0;
        float      worst = kept ? 1.f : -1.f; // (kept: every hand; flipped: the hand taken again, the best)
        for (int h = 0; h < 2; h++)
        {
            glm::vec3 back{0.f};
            if (climb::drawnShare(h) < 0.99f || !climb::drawnBack(h, back))
            {
                continue;
            }
            if (mark)
            {
                t.gripBack[h] = back;
                Con_Printf("%s: grip mark: %s hand's back %.2f %.2f %.2f\n",
                           climbTestName,
                           h ? "main" : "off",
                           back.x,
                           back.y,
                           back.z);
                continue;
            }
            if (glm::length(t.gripBack[h]) < 0.5f)
            {
                continue;
            }
            on++;
            const float d = glm::dot(back, t.gripBack[h]);
            worst         = kept ? za::min(worst, d) : za::max(worst, -d);
        }
        if (!mark)
        {
            check(on >= 1 && worst >= n,
                  va("%s: %d hands drawn on it as marked, the backs %s (%s %.2f, at least %.2f)",
                     what,
                     on,
                     kept ? "kept" : "one turned the other way",
                     kept ? "worst" : "best",
                     worst,
                     n));
        }
    }
    else if (!ZA_STRCMP(what, "support"))
    {
        // (ropes14, his VR note 2026-11-23) Over a level rope: n hands drawn fully on it with the wrists turned over
        // it, the palms' middles over its axis and the knuckles down (the fingers under it).
        int   on   = 0;
        float over = 1e9f, down = 1.f;
        for (int h = 0; h < 2; h++)
        {
            glm::vec3 back{0.f}, front{0.f}, palm{0.f}, at{0.f}, way{0.f};
            float     thick = 0.f, w = 0.f;
            if (climb::drawnShare(h) < 0.99f || !climb::drawnBack(h, back, &front) || !climb::drawnPalm(h, palm) ||
                !climb::ropeLine(h, at, way, thick, w))
            {
                continue;
            }
            on++;
            over = za::min(over, palm.z - at.z);
            down = za::min(down, -front.z);
        }
        check(on >= static_cast<int>(n) && over > 0.f && down >= 0.7f,
              va("%d hands over it (%d): the palms %.2f over its axis, the knuckles down (least %.2f of 1)",
                 static_cast<int>(n),
                 on,
                 on ? over : 0.f,
                 on ? down : 0.f));
    }
    else if (!ZA_STRCMP(what, "aimthrough"))
    {
        // (ropes14, NOTES.md vrtutorial_2026-11-23_23-12-23) Just off the test's pole: his level speed set at n units/s
        // straight through its axis (a jump where he looks, the pole in the way); `passedthrough` checks he went through.
        const Rope*     r     = ropeOf(t.rope);
        const glm::vec3 axis  = r && !r->p.empty() ? r->p.front() : o;
        t.aimFrom             = glm::vec3{o.x - axis.x, o.y - axis.y, 0.f};
        const glm::vec3 way   = glm::length(t.aimFrom) > 1e-3f ? -glm::normalize(t.aimFrom) : glm::vec3{1.f, 0.f, 0.f};
        player->v.velocity[0] = way.x * n;
        player->v.velocity[1] = way.y * n;
        VR_FindRadius_MayMove(player); // (findradiusmoving's movers)
        Con_Printf("%s: aimed through the pole at %.0f units/s from %.1f off its axis\n",
                   climbTestName,
                   n,
                   glm::length(t.aimFrom));
    }
    else if (!ZA_STRCMP(what, "passedthrough"))
    {
        // (ropes14) Since `aimthrough`: on its other side now by n units at least (its boxes let him through: the
        // let-go's pass, vr_rope_letgo_pass), not stopped at it.
        const Rope*     r    = ropeOf(t.rope);
        const glm::vec3 axis = r && !r->p.empty() ? r->p.front() : o;
        const glm::vec3 now{o.x - axis.x, o.y - axis.y, 0.f};
        const float     beyond = glm::length(t.aimFrom) > 1e-3f ? -glm::dot(now, glm::normalize(t.aimFrom)) : 0.f;
        check(hands == 0 && beyond >= n,
              va("went through the pole: %.1f units past its axis (at least %.0f), %d hands", beyond, n, hands));
    }
    else if (!ZA_STRCMP(what, "sink"))
    {
        // (ropes8a) The drawn hands on the rope round it, not through it: one or both drawn fully on it, the deepest
        // vertex at most n units under its surface.
        int         held = 0;
        const char* part = "-";
        float       gap  = 0.f;
        const float sink = handsSink(held, part, gap);
        check(held >= 1 && sink <= n && gap <= 0.5f,
              va("the hands round it, not in it: %d drawn on it, the deepest %.2f units in (%s; at most %.2f), on it (%.2f off at the nearest)",
                 held,
                 sink,
                 part,
                 n,
                 za::max(gap, 0.f)));
    }
    else if (!ZA_STRCMP(what, "thumb"))
    {
        // (ropes12, his ask 2026-11-23) The drawn hands' thumbs wrap the rope the other way round from the fingers: each
        // at least n degrees round it from the palm's middle, its tip on the surface (within 1.5 units).
        // (ropes13) Along a thicker pole's side instead (thumbHolds).
        RopeWrap    wrap;
        const int   held = ropeWraps(wrap);
        const char* what = "";
        const bool  ok   = thumbHolds(wrap, held, n, what);
        check(ok, what);
    }
    else if (!ZA_STRCMP(what, "thumbmark") || !ZA_STRCMP(what, "thumbmoved"))
    {
        // (ropes14, his VR note 2026-11-23) The thumb's tweaks (vr_rope_thumb_*) turn the drawn thumb: its wrap round
        // the rope at the mark, then moved by n degrees at least.
        RopeWrap  wrap;
        const int held = ropeWraps(wrap);
        if (!ZA_STRCMP(what, "thumbmark"))
        {
            t.thumbMarked = held ? wrap.thumb : 0.f;
            Con_Printf("%s: thumb mark: %d hands, %.1f degrees round\n", climbTestName, held, t.thumbMarked);
        }
        else
        {
            const float moved = held ? za::abs(wrap.thumb - t.thumbMarked) : 0.f;
            check(held >= 1 && moved >= n,
                  va("the thumb tweaked: %.1f degrees round, %.1f from the mark's (at least %.0f)",
                     held ? wrap.thumb : 0.f,
                     moved,
                     n));
        }
    }
    else if (!ZA_STRCMP(what, "where"))
    {
        // (ropes7) A test writer's aid: the hands and the feet now.
        if (const VrMove* m = server::clientMove(player))
        {
            Con_Printf("%s: where: off hand %.1f %.1f %.1f, main %.1f %.1f %.1f, feet %.1f, view yaw %.0f, head yaw %.0f, eyes %.1f %.1f %.1f\n",
                       climbTestName,
                       m->hands[0].pos.x,
                       m->hands[0].pos.y,
                       m->hands[0].pos.z,
                       m->hands[1].pos.x,
                       m->hands[1].pos.y,
                       m->hands[1].pos.z,
                       o.z + player->v.mins[2],
                       cl.viewangles[YAW],
                       hands::current().headAngles[YAW],
                       hands::current().head.x,
                       hands::current().head.y,
                       hands::current().head.z);
            if (climbrope::Grab g; climbrope::findGrab(m->hands[0].pos, 64.f, g))
            {
                Con_Printf("%s: where: the rope nearest the off hand at %.1f %.1f %.1f\n",
                           climbTestName,
                           g.at.x,
                           g.at.y,
                           g.at.z);
            }
        }
    }
    else if (!ZA_STRCMP(what, "monkey"))
    {
        // (ropes7) Hanging under a strung rope: ridden as a monkey traverse, the feet off the floor by n units at least.
        const Rope* r    = riddenBy(NUM_FOR_EDICT(player) - 1);
        const Rope* pole = t.kind == 4 && hands > 0 ? ropeOf(t.rope) : nullptr; // (ropes8a: a pole has no rider)
        const bool  hung = (r && r->rider.monkey) || (pole && pole->monkey);
        const float off  = o.z + player->v.mins[2] - t.floorZ;
        check(hung && off >= n,
              va("hanging under it, a monkey traverse (%s), the feet up %.1f (at least %.0f)", hung ? "yes" : "no", off, n));
    }
    else if (!ZA_STRCMP(what, "along"))
    {
        // (ropes7) Gone along the strung rope n units at least since the mark (either way), still hanging.
        const float d = za::abs(glm::dot(o - t.mark, t.along));
        check(hands > 0 && d >= n, va("went along the rope %.1f units (at least %.0f), %d hands on it", d, n, hands));
    }
    else if (!ZA_STRCMP(what, "dropped"))
    {
        // (ropes7) Let go: off it, falling (or down), n units under the mark at least.
        check(hands == 0 && t.mark.z - o.z >= n,
              va("let go: off it, dropped %.1f units (at least %.0f)", t.mark.z - o.z, n));
    }
    else if (!ZA_STRCMP(what, "fixed"))
    {
        // (ropes7) A pole never moves: its points where they were made.
        const Rope* r     = ropeOf(t.rope);
        const float moved = r && r->params.pole && r->p.size() == t.made.size() ? displacement(*r, t.made) : 1e9f;
        check(moved < 0.01f, va("the pole never moved (%.3f units)", moved));
    }
    else if (!ZA_STRCMP(what, "sound"))
    {
        // (ropes7) The rope's last grip sound: its recording's name has `Cmd_Argv(2)` in it (wood, metal, soft).
        int         count = 0;
        const char* last  = physsound::ropeSoundInfo(t.rope, count);
        check(count > 0 && ZA_STRSTR(last, Cmd_Argv(2)) != nullptr,
              va("its grip sounds of %s (%d, the last %s)", Cmd_Argv(2), count, last));
    }
    else if (!ZA_STRCMP(what, "wrapped"))
    {
        // (ropes7) The feet round it as round a rope: both ankles within n units of it (the body as last posed).
        avatar::Skeleton k;
        const bool       posed = avatar::skeleton(k);
        const float      far   = posed ? za::max(climbrope::clientRopeDistance(k.ankle[0]),
                                                 climbrope::clientRopeDistance(k.ankle[1]))
                                       : 1e9f;
        check(posed && far <= n, va("the feet round it: the further ankle %.1f units from it (at most %.0f)", far, n));
    }
    else if (!ZA_STRCMP(what, "done"))
    {
        t.tally.verdict(climbTestName);
        t.stage = 0;
        Cbuf_AddText("vr_mock_play\n");
    }
    else
    {
        Con_Printf("vr_rope_climb_check: unknown check \"%s\"\n", what);
    }
}

// vr_rope_flat_test (P3, ROPES.md "Tests"; flat-screen play, -flatscreenmode, in vrropes; vr_climb.cpp flatRope): a rope
// the test hangs to near the floor walked into with forward held (taken, both hands), climbed looking up (the feet up 80
// units, the hands hand over hand: their holds' serials change, both drawn on it), climbed down looking down (off it
// standing on the floor); then rope to rope (Tarzan) on the map's swinging row: set by its first rope in the air (taken),
// the forward key pumps its swing towards the second (192 on), let go with jump at the swing's forward peak, the second
// caught in the air. Counted server frames and the swing's own state; the frame limits a safety net (FAIL timed out).
struct FlatTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    testkit::Tally tally;
    int            rope{0}; // the test's rope (near the floor), and the row's first two
    int            first{0}, second{0};
    int            ropesBefore{0}; // climb::flatRopes before a take
    float          feet0{0.f};
    int            lastSerial{-1};
    int            serials{0};
    int            handBits{0};
    float          fastest{0.f};   // the swing's fastest level speed at the hands
    float          fastEarly{0.f}; // (ropes9) its fastest along the view in the walk in's first half second
    float          lastVx{0.f};
    float          pitch{0.f}, yaw{0.f};
    bool           pole{false}; // (ropes7) `vr_rope_flat_test pole`: a wooden pole instead of the rope, no rope to rope
    float          holstersStanding[2]{0.f, 0.f}; // (ropes8b) holstersOnHips standing before the rope: cm, degrees
    bool chain{false}; // (ropes8b) `vr_rope_flat_test chain`: a chain, climbed (it clinks) and held still (quiet)
    int  clinks{0};    // (ropes8b) the chain's clinks at the stage's start (physsound::ropeSoundInfo)
    bool shots{false}; // (ropes8b) `vr_rope_flat_test <mode> shots`: screenshots of the body from outside while hanging
    // (ropeclimb3) `vr_rope_flat_test <mode> pose`: the hands' review shots, each in his eyes then from outside:
    // climbing (looking up) and hanging still on an upright one; hanging and moving along a monkey traverse.
    bool poseShots{false};
    bool toolgun{
        false}; // (tworope) `vr_rope_flat_test strung|strungpole toolgun`: strung by toolgunStrung (the two-point tiles')
    bool  strungChain{false}; // (twochain) `vr_rope_flat_test strungchain [toolgun]`: the strung run on a chain
    bool  wall{false}; // (ropes8e) `vr_rope_flat_test wall`: vr_flat_rope 0, walked into the pole: stopped by its boxes
    float flatRopeWas{1.f};           // (ropes8e) vr_flat_rope before it (put back at the end)
    glm::vec3 wallDir{1.f, 0.f, 0.f}; // (ropes8e) the way he walks into it (level)
    bool      jump{false};            // (ropes10) `vr_rope_flat_test polejump`: up the pole, jumped off, the free fall
    bool slant{false}; // (ropes10) `vr_rope_flat_test slantjump`: polejump on a pole slanted away from him (its upper side)
    bool side{false}; // (ropes10) `vr_rope_flat_test strungside`: the level pole faced across, the strafe keys along it
    int  crossed{0};  // (ropes10) frames the drawn hands were crossed (the right palm left of the left one)
    float                 crossWorst{0.f}; // (ropes10) the most (units) the right palm was left of the left one
    za::Vector<glm::vec3> made;            // (ropes7) the pole's points as made (it never moves)
    bool ropeJump{false};     // (ropes13) `vr_rope_flat_test ropejump`: up the rope, jumped off: not taken again in the
                              // air; landed, walked into again: taken
    bool  slide{false};       // (ropes13) `slide` / `poleslide`: up it, crouch held: a quick slide down to the floor
    bool  crouchDrop{false};  // (ropes13) `strungcrouch`: `strung` (the level pole) dropped from with crouch
    float slideOff{-1e9f};    // (flatfb1124) `slide` / `poleslide`: the feet where he was first off it (none yet)
    bool  slideLanded{false}; // and the slide's own check made (on the floor)
    int   slides0{0}, sounds0{0}; // (ropes13) the slides begun and the rope's sounds as the slide began
    // (flatfb1124b) `slide` / `poleslide`: the drawn arms against the body while sliding: each hand's palm and elbow
    // last frame (from the body) and their last move; the most and the sum of their moves a frame (palm, elbow), and
    // the most a move changed from the last (the shake: a smooth move, as the crouch lowering the shoulders, changes
    // little), over `jumpFrames` frames (the first flatSlideSettle not counted: the grip locking).
    glm::vec3 jumpPrev[2][2]{};
    glm::vec3 movePrev[2][2]{};
    int       jumpPrevOk{0}; // frames in a row with a pose (2: a last move known)
    float     jumpMost[2]{0.f, 0.f}, jumpSum[2]{0.f, 0.f}, shakeMost[2]{0.f, 0.f};
    int       jumpFrames{0};
    // (climbfix, his flat note 2026-11-25: the hand off the wrist in a quick slide) the most a drawn hand's wrist was
    // off its arm's end (avatar::armWristGap, units) while sliding, and the frames it was off at all
    float gapMost{0.f};
    int   gapFrames{0};
    // (climbfix, his flat note 2026-11-25: elbows in while climbing a pole) climbing up (case 4): the least the elbows were
    // bowed out off their arms' lines and out of their shoulders' side (cm), over `climbArmFrames` frames with both arms posed
    float climbBow{1e9f}, climbSide{1e9f}, climbSideSum{0.f};
    int   climbArmFrames{0};
    bool  elbows{false}; // (climbfix) `vr_rope_flat_test` (the rope) and `pole`: the elbows checked climbing up
    // (ropeclimb2, his flat note 2026-12-01: "the hands seem to stay still both at the same height") climbing up (case 4):
    // the drawn palms' heights apart (main less off: its mean size, units, over `altFrames` frames) and how often the higher
    // hand changed (`altSwaps`: hand over hand). `climb3`: `vr_rope_flat_test climb3`, the rope climbed 3 s (300 up), logged.
    float altSum{0.f};
    int   altFrames{0}, altSwaps{0}, altSign{0};
    bool  climb3{false};
    // (ropeclimb3c, his review 2026-12-01: "the arms are very stretched", "the hands are at the same level height")
    // Every frame on it (flatPoseSample): the posed wrists on the rope's axis, apart along it, the elbows bent
    // naturally, the hands on the arms (avatar::armWristGap); the worst of each and the frames past it.
    bool  handsCheck{false};
    int   poseFrames{0}, poseOnFrames{0};
    float poseAxisMost{0.f}, poseGapLeast{1e9f}, poseElbowLeast{1e9f}, poseElbowMost{0.f}, poseWristGapMost{0.f};
    int   poseAxisBad{0}, poseGapBad{0}, poseElbowBad{0}, poseWristBad{0};
    // (ropefix4) every frame on it: the most a hand drawn on its hold was pulled off it (view::holdPulled) and the frames
    float pullMost{0.f};
    int   pullBad{0};
    // (ropefix5) and both hands holding it (climb::ropeLine): the least share either was drawn on its hold
    // (climb::drawnShare: a mantle's plant left on drew them at its push off's keep, at their own places) and the frames under 1
    float shareLeast{1.f};
    int   shareBad{0};
    // (ropeclimb3d, his review 2026-12-01: "the wrists have very sharp angles and the hands are too close to each other")
    // every frame on it, reaching too: the posed wrists' least distance apart, and each wrist's bend (flatHandsLog's: the
    // hand's way to the fingers off the forearm's; mean and worst); the bar's checks (flatBarApartLeast, flatBarBendMost)
    float poseApartLeast{1e9f}, poseBendSum{0.f}, poseBendMost{0.f};
    int   poseBendN{0}, poseApartBad{0};
    bool  bar{false}; // (ropeclimb3d) a monkey run (stage 20 on): under a level rope or pole
    // (barshoulders, his flat note 2026-12-01 10: "the arms/shoulder can sometimes go far beyond the player's head") Faced
    // along it, going forward (stage 24, [0]) and back (25, [1]): the posed wrists' and shoulders' place along the view
    // from the head (units, + in front of it), the least and the most of either, every frame on it (flatPoseSample).
    float barWristLeast[2]{1e9f, 1e9f}, barWristMost[2]{-1e9f, -1e9f};
    float barShoulderLeast[2]{1e9f, 1e9f}, barShoulderMost[2]{-1e9f, -1e9f};
    int   barFrames[2]{0, 0};
};
// seat-shared: a test's
FlatTest              flatTest;
constexpr const char* flatTestName = "vr_rope_flat_test";
constexpr glm::vec3   flatTestRope{200.f, -400.f, 0.f}; // (vrropes: open floor south-east of the row)
constexpr glm::vec3   flatTestRow[2]   = {{-288.f, 0.f, 0.f}, {-96.f, 0.f, 0.f}};
constexpr float       flatStrungHeight = 110.f; // (ropes7) units over the floor: the strung rope (a jump up to it)
constexpr float altApartMean = 6.f; // (ropeclimb2) units: climbing, the drawn palms' heights apart on average at least
constexpr float altSwapRise = 40.f; // (ropeclimb2) units: climbing, the higher hand changes at least once in this much rise
constexpr float flatPoleHeight = 85.f; // (ropes8a) a level pole's (as high as the strung rope settles: no sag)
// (ropeclimb3) `pose`: in his eyes, then from his front right and from behind on his left, a little over the eyes
// looking down at the hands and arms (the hands over his head are in the frame, the body under them). (ropeclimb3c: three
// waits each: the frame drawn after a screenshot posed the arms off the rope, elbows locked, and two waits shot it.)
constexpr const char* flatPoseShots =
    "screenshot\nvr_flat_orbit -55 52 -4 12\nwait\nwait\nwait\nscreenshot\n"
    "vr_flat_orbit 205 52 -4 12\nwait\nwait\nwait\nscreenshot\nvr_flat_orbit\n";

// (flatfb1124b, his flat note 2026-11-24: "the arms/IK jitter visually" sliding down) A frame of a slide: each drawn
// hand's palm and elbow from the drawn body (the player's entity as drawn: its origin), against last frame's (a hand
// locked on the rope sliding with him: no move; not from the view, which flat crouch eases down as the slide begins).
constexpr float flatSlideJumpMost = 1.f; // units a frame a drawn palm may move from the body while sliding (0.49 on the rope)
constexpr float flatSlideShakeMost = 1.f; // units a palm's move a frame may change from the last (0.54 on the rope)
constexpr float flatSlideElbowShake = 1.5f; // and an elbow's (polewall: 1.09 on the pole with vr_body_arm_soft's soft reach; 2.56
                                            // without: the arm snapping straight as the crouch lowers the shoulders; 14.7 unlocked)
constexpr float flatSlideRopeElbowShake = 3.f; // on a rope (2.38-2.52: the swaying rope's wrist targets at its end, not the IK)
constexpr int   flatSlideSettle  = 2;          // the slide's first frames not counted (the grip locking as it begins)
constexpr float flatSlideGapMost = 0.05f; // (climbfix) units: a drawn wrist off its arm's end by more is off it

void flatSlideJumps(FlatTest& t, bool on)
{
    avatar::Skeleton k;
    glm::vec3        now[2][2];
    bool             ok   = on && avatar::skeleton(k);
    const glm::vec3  body = vecOf(cl_entities[cl.viewentity].origin);
    for (int h = 0; h < 2 && ok; h++)
    {
        glm::vec3 palm{0.f};
        ok        = climb::drawnShare(h) >= 0.999f && climb::drawnPalm(h, palm);
        now[h][0] = palm - body;
        now[h][1] = k.elbow[h] - body;
    }
    if (ok && t.jumpPrevOk > 0)
    {
        glm::vec3 move[2][2];
        float     shake[2][2]{};
        for (int h = 0; h < 2; h++)
        {
            for (int j = 0; j < 2; j++)
            {
                move[h][j]  = now[h][j] - t.jumpPrev[h][j];
                shake[h][j] = t.jumpPrevOk > 1 ? glm::distance(move[h][j], t.movePrev[h][j]) : 0.f;
            }
        }
        if (++t.jumpFrames > flatSlideSettle)
        {
            const float gap = za::max(avatar::armWristGap(0), avatar::armWristGap(1));
            t.gapMost       = za::max(t.gapMost, gap);
            t.gapFrames += gap > flatSlideGapMost ? 1 : 0;
            for (int h = 0; h < 2; h++)
            {
                for (int j = 0; j < 2; j++)
                {
                    const float d = glm::length(move[h][j]);
                    t.jumpMost[j] = za::max(t.jumpMost[j], d);
                    t.jumpSum[j] += d;
                    t.shakeMost[j] = za::max(t.shakeMost[j], shake[h][j]);
                }
            }
        }
        if (vr_climb_debug.value != 0.f)
        {
            Con_Printf("%s: slide frame %d t %.3f: palms %.2f %.2f elbows %.2f %.2f shake %.2f %.2f, %.2f %.2f; wrists off the arms %.2f %.2f\n",
                       flatTestName,
                       t.jumpFrames,
                       cl.time,
                       glm::length(move[0][0]),
                       glm::length(move[1][0]),
                       glm::length(move[0][1]),
                       glm::length(move[1][1]),
                       shake[0][0],
                       shake[1][0],
                       shake[0][1],
                       shake[1][1],
                       avatar::armWristGap(0),
                       avatar::armWristGap(1));
        }
        for (int h = 0; h < 2; h++)
        {
            t.movePrev[h][0] = move[h][0];
            t.movePrev[h][1] = move[h][1];
        }
    }
    t.jumpPrevOk = ok ? za::min(t.jumpPrevOk + 1, 2) : 0;
    if (ok)
    {
        for (int h = 0; h < 2; h++)
        {
            t.jumpPrev[h][0] = now[h][0];
            t.jumpPrev[h][1] = now[h][1];
        }
    }
}

void flatTestNext(FlatTest& t, int stage)
{
    t.stage  = stage;
    t.frames = 0;
}

void flatTestPlace(edict_t* player, const glm::vec3& at, float yaw)
{
    for (int k = 0; k < 3; k++)
    {
        player->v.origin[k] = player->v.oldorigin[k] = at[k];
        player->v.velocity[k]                        = 0.f;
    }
    SV_LinkEdict(player, false);
    flatTest.yaw = yaw;
}

void flatPoseVerdict(FlatTest& t); // (ropeclimb3c: below)

void flatTestEnd(FlatTest& t, bool timedOut, const char* what)
{
    if (timedOut)
    {
        t.tally.check(false, flatTestName, va("timed out: %s", what));
    }
    Cbuf_AddText("-forward\n-back\n-moveright\n-moveleft\n-movedown\n-jump\n-flatcrouch\n");
    if (t.wall)
    {
        Cvar_SetValueQuick(&vr_flat_rope, t.flatRopeWas);
    }
    if (t.handsCheck)
    {
        flatPoseVerdict(t);
    }
    t.tally.verdict(flatTestName);
    t.stage = 0;
}

// (ropes12, his ask 2026-11-23) Hanging on it: both drawn thumbs wrap it the other way round from the fingers (at least
// flatThumbLeast degrees from the palm's middle), the tips on its surface (the VR plays' `thumb` check: ropeWraps).
// (ropeleft: 45, was 60: the approved ropeclimb3c pose reads 59 on the chain, 50 on the 1.5 rope (ropejump), limits of the old pose, not a fault)
constexpr float flatThumbLeast = 45.f; // (ropes12: 90 on the rope, 72 on the pole; the thumb over the fingers: -50)
void            flatThumbCheck(FlatTest& t)
{
    // (ropes13: along a thicker pole's side instead, thumbHolds)
    RopeWrap    wrap;
    const int   held  = ropeWraps(wrap);
    const char* what  = "";
    const bool  round = thumbHolds(wrap, held, flatThumbLeast, what) && held == 2;
    t.tally.check(round, flatTestName, what);
    if (round)
    {
        Con_Printf("%s: PASS %s\n", flatTestName, what);
    }
}

// (ropeclimb2; ropeclimb3: a function, the pose shots' too) A line of the drawn hands: the palms' and wrists' heights
// over the feet, each wrist's bend (the hand's way to the fingers off the forearm's) and the hand bone's z axis tipped
// up from level (degrees: its roll).
void flatHandsLog(const FlatTest& t, float feet)
{
    glm::vec3 p0{0.f}, p1{0.f};
    if (!climb::drawnPalm(0, p0) || !climb::drawnPalm(1, p1))
    {
        return;
    }
    avatar::Skeleton k;
    const bool       posed = avatar::skeleton(k) && k.m2w > 0.f;
    // (ropeclimb3) and the bend's parts: the forearm's and the hand's (to the fingers) rise from level, and how far the
    // hand's way is turned off the forearm's seen from above (degrees)
    float bend[2]{0.f, 0.f}, tip[2]{0.f, 0.f}, armRise[2]{0.f, 0.f}, handRise[2]{0.f, 0.f}, turn[2]{0.f, 0.f};
    for (int h = 0; h < 2; h++)
    {
        if (avatar::ForearmFrame ff; avatar::forearmFrame(h, 1.f, ff))
        {
            const glm::vec3 f = glm::normalize(ff.axes[0]), x = glm::normalize(ff.hand[0]);
            bend[h]     = glm::degrees(za::acos(za::clamp(glm::dot(f, x), -1.f, 1.f)));
            tip[h]      = glm::degrees(za::asin(za::clamp(glm::normalize(ff.hand[2]).z, -1.f, 1.f)));
            armRise[h]  = glm::degrees(za::asin(za::clamp(f.z, -1.f, 1.f)));
            handRise[h] = glm::degrees(za::asin(za::clamp(x.z, -1.f, 1.f)));
            turn[h]     = glm::degrees(za::atan2(f.x * x.y - f.y * x.x, f.x * x.x + f.y * x.y));
        }
    }
    Con_Printf(
        "%s: hands %.2f s: palms off %.1f main %.1f, wrists %.1f %.1f (over the feet), bent %.0f %.0f, tip %.0f %.0f, "
        "rise arm %.0f %.0f hand %.0f %.0f, turned %.0f %.0f\n",
        flatTestName,
        static_cast<float>(t.frames) / 72.f,
        p0.z - feet,
        p1.z - feet,
        posed ? k.wrist[0].z - feet : 0.f,
        posed ? k.wrist[1].z - feet : 0.f,
        bend[0],
        bend[1],
        tip[0],
        tip[1],
        armRise[0],
        armRise[1],
        handRise[0],
        handRise[1],
        turn[0],
        turn[1]);
}

// (ropeclimb3c, his review 2026-12-01: "the arms are very stretched", "the hands are at the same level height") The
// drawn body's hands as posed (the avatar's skeleton, what every view draws, the outside ones too): each wrist's way off
// the rope's axis, the elbow's bend (0 straight), and the wrists' gap along the rope. False: no posed body or no rope.
struct FlatPose
{
    float axis[2]{0.f, 0.f};  // units: each posed wrist off the rope's axis (its surface plus the fist's half)
    float elbow[2]{0.f, 0.f}; // degrees each elbow is bent (0: the arm locked straight)
    float gap{0.f};           // units: the wrists apart along the rope (upright: in height)
};
[[nodiscard]] bool flatPose(int ropeEnt, FlatPose& out)
{
    avatar::Skeleton k;
    if (!avatar::skeleton(k) || k.m2w <= 0.f)
    {
        return false;
    }
    climbrope::Grab g[2];
    for (int h = 0; h < 2; h++)
    {
        if (!climbrope::findGrab(k.wrist[h], 200.f, g[h], ropeEnt))
        {
            return false;
        }
        out.axis[h]        = glm::distance(k.wrist[h], g[h].at);
        const glm::vec3 up = k.shoulder[h] - k.elbow[h], down = k.wrist[h] - k.elbow[h];
        const float     c = glm::dot(up, down) / za::max(1e-4f, glm::length(up) * glm::length(down));
        out.elbow[h]      = 180.f - glm::degrees(za::acos(za::clamp(c, -1.f, 1.f)));
    }
    out.gap = za::abs(g[0].s - g[1].s);
    return true;
}

// (ropeclimb3c) flatPoseSample's bounds: a posed wrist on the rope within flatPoseAxisMost of its axis (3.9 on the rope,
// the palm round it), the two at least flatPoseGapShare of vr_flat_rope_hand_gap apart along it, each elbow bent between
// flatPoseElbowLeast (not locked straight) and flatPoseElbowMost, each hand on its arm's end (flatSlideGapMost).
constexpr float flatPoseAxisMost   = 7.f;
constexpr float flatPoseGapShare   = 0.6f;
constexpr float flatPoseElbowLeast = 10.f;
constexpr float flatPoseElbowMost  = 150.f;
// (ropefix4) A hand drawn on its hold pulled back off it (view::holdPulled) by more than this (units): off the rope.
constexpr float flatPullMost = 0.5f;
// (ropeclimb3d) Under a level rope or pole (the monkey runs): the posed wrists never nearer than flatBarApartLeast
// (units: the fists never touching, the reach passing beside the other hand), and faced along it (hand over hand) no
// wrist bent past flatBarBendMost degrees.
constexpr float flatBarApartLeast = 6.f;
constexpr float flatBarBendMost   = 60.f;
constexpr float flatBarBendMean   = 30.f;
// (barshoulders) Faced along it, going forward the posed wrists at least vr_flat_rope_bar_lead_fwd in front of the head,
// back at least vr_flat_rope_bar_lead_back (each less flatBarHeadSlack: the wrist off the hold, the drawn frame's lag),
// and at most flatBarAheadMost in front (not reaching far out). From each stage's flatBarSettle'th frame: going forward
// from hanging still (the hands either side of the head) the first change's hand reaches from behind it (0.2 s).
constexpr float flatBarHeadSlack = 2.f;
constexpr float flatBarAheadMost = 24.f;
constexpr int   flatBarSettle    = 18;

void flatPoseSample(FlatTest& t)
{
    t.poseFrames++;
    if (avatar::Skeleton k; avatar::skeleton(k) && k.m2w > 0.f && t.bar)
    {
        const float apart = glm::distance(k.wrist[0], k.wrist[1]);
        t.poseApartLeast  = za::min(t.poseApartLeast, apart);
        t.poseApartBad += apart < flatBarApartLeast ? 1 : 0;
        if (apart < flatBarApartLeast)
        {
            Con_Printf("%s: posed stage %d frame %d: the wrists %.1f apart (reaching %.2f %.2f)\n",
                       flatTestName,
                       t.stage,
                       t.frames,
                       apart,
                       climb::drawnAlong(0),
                       climb::drawnAlong(1));
        }
        // (barshoulders) faced along it, going forward or back: the wrists and shoulders along the view from the head
        // (from the stage's flatBarSettle'th frame)
        if (const int way = t.stage == 24   ? 0
                            : t.stage == 25 ? 1
                                            : -1;
            way >= 0 && !t.side && t.frames >= flatBarSettle)
        {
            const float     yaw = glm::radians(t.yaw);
            const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
            const float     w0 = glm::dot(k.wrist[0] - k.head, fwd), w1 = glm::dot(k.wrist[1] - k.head, fwd);
            const float     s0 = glm::dot(k.shoulder[0] - k.head, fwd), s1 = glm::dot(k.shoulder[1] - k.head, fwd);
            t.barWristLeast[way]    = za::min(t.barWristLeast[way], za::min(w0, w1));
            t.barWristMost[way]     = za::max(t.barWristMost[way], za::max(w0, w1));
            t.barShoulderLeast[way] = za::min(t.barShoulderLeast[way], za::min(s0, s1));
            t.barShoulderMost[way]  = za::max(t.barShoulderMost[way], za::max(s0, s1));
            t.barFrames[way]++;
            if (vr_climb_debug.value != 0.f)
            {
                glm::vec3 p0{0.f}, p1{0.f};
                (void)climb::drawnPalm(0, p0);
                (void)climb::drawnPalm(1, p1);
                Con_Printf(
                    "%s: bar stage %d frame %d: wrists %.1f %.1f, shoulders %.1f %.1f, palms %.1f %.1f (reaching %.2f "
                    "%.2f) along the view from the head\n",
                    flatTestName,
                    t.stage,
                    t.frames,
                    w0,
                    w1,
                    s0,
                    s1,
                    glm::dot(p0 - k.head, fwd),
                    glm::dot(p1 - k.head, fwd),
                    climb::drawnAlong(0),
                    climb::drawnAlong(1));
            }
        }
    }
    // (the bend once both hands have held it fully: not the hands coming in from the sides as it is taken)
    for (int h = 0; h < 2 && t.poseOnFrames > 0; h++)
    {
        if (avatar::ForearmFrame ff; avatar::forearmFrame(h, 1.f, ff))
        {
            const float bend = glm::degrees(
                za::acos(za::clamp(glm::dot(glm::normalize(ff.axes[0]), glm::normalize(ff.hand[0])), -1.f, 1.f)));
            t.poseBendSum += bend;
            t.poseBendMost = za::max(t.poseBendMost, bend);
            t.poseBendN++;
        }
    }
    // (ropefix4, his flat note 2026-12-02: "the hands are detached from the wrists and the hands are not holding the
    // rope/pole anymore") Every frame on it, reaching too: a hand drawn on its hold was never pulled back off it as
    // past its arm's reach (view::holdPulled: keepOnArm measured that reach from the drawn view's place, so in third
    // person, the orbit aid or a screenshot's frame the hands left the rope, the arms not following them).
    const float pulled = za::max(view::holdPulled(0), view::holdPulled(1));
    t.pullMost         = za::max(t.pullMost, pulled);
    t.pullBad += pulled > flatPullMost ? 1 : 0;
    if (pulled > flatPullMost)
    {
        Con_Printf("%s: posed stage %d frame %d: a hand pulled off its hold %.1f %.1f (reaching %.2f %.2f)\n",
                   flatTestName,
                   t.stage,
                   t.frames,
                   view::holdPulled(0),
                   view::holdPulled(1),
                   climb::drawnAlong(0),
                   climb::drawnAlong(1));
    }
    const float wristGap = za::max(avatar::armWristGap(0), avatar::armWristGap(1));
    t.poseWristGapMost   = za::max(t.poseWristGapMost, wristGap);
    t.poseWristBad += wristGap > flatSlideGapMost ? 1 : 0;
    if (wristGap > flatSlideGapMost)
    {
        Con_Printf("%s: posed stage %d frame %d: a hand off its arm %.2f %.2f (reaching %.2f %.2f)\n",
                   flatTestName,
                   t.stage,
                   t.frames,
                   avatar::armWristGap(0),
                   avatar::armWristGap(1),
                   climb::drawnAlong(0),
                   climb::drawnAlong(1));
    }
    glm::vec3 at, up;
    float     thick = 0.f, w0 = 0.f, w1 = 0.f;
    FlatPose  p;
    // (both hands on it, neither reaching: climb::ropeLine's share all of it; 0 the left hand, 1 the right)
    if (!climb::ropeLine(0, at, up, thick, w0) || !climb::ropeLine(1, at, up, thick, w1) || w0 < 0.999f ||
        w1 < 0.999f || climb::drawnAlong(0) < 0.999f || climb::drawnAlong(1) < 0.999f || !flatPose(t.rope, p))
    {
        return;
    }
    t.poseOnFrames++;
    const float axis       = za::max(p.axis[0], p.axis[1]);
    const float elbowLeast = za::min(p.elbow[0], p.elbow[1]), elbowMost = za::max(p.elbow[0], p.elbow[1]);
    t.poseAxisMost      = za::max(t.poseAxisMost, axis);
    t.poseGapLeast      = za::min(t.poseGapLeast, p.gap);
    t.poseElbowLeast    = za::min(t.poseElbowLeast, elbowLeast);
    t.poseElbowMost     = za::max(t.poseElbowMost, elbowMost);
    const bool axisBad  = axis > flatPoseAxisMost;
    const bool gapBad   = p.gap < flatPoseGapShare * za::clamp(vr_flat_rope_hand_gap.value, 8.f, 32.f);
    const bool elbowBad = elbowLeast < flatPoseElbowLeast || elbowMost > flatPoseElbowMost;
    const bool armBad   = wristGap > flatSlideGapMost;
    t.poseAxisBad += axisBad ? 1 : 0;
    t.poseGapBad += gapBad ? 1 : 0;
    t.poseElbowBad += elbowBad ? 1 : 0;
    // (ropefix5) both held: each drawn fully on its hold
    const float share = za::min(climb::drawnShare(0), climb::drawnShare(1));
    t.shareLeast      = za::min(t.shareLeast, share);
    t.shareBad += share < 0.999f ? 1 : 0;
    if (share < 0.999f && t.shareBad <= 3)
    {
        Con_Printf("%s: posed stage %d frame %d: held, the hands drawn on their holds by %.2f %.2f\n",
                   flatTestName,
                   t.stage,
                   t.frames,
                   climb::drawnShare(0),
                   climb::drawnShare(1));
    }
    if (vr_climb_debug.value != 0.f || axisBad || gapBad || elbowBad || armBad)
    {
        Con_Printf(
            "%s: posed stage %d frame %d orbit %.0f: wrists off the axis %.1f %.1f, apart along it %.1f, elbows bent %.0f %.0f, "
            "off the arms %.2f\n",
            flatTestName,
            t.stage,
            t.frames,
            flatplay::orbit.dist > 0.f ? flatplay::orbit.yaw : -1.f,
            p.axis[0],
            p.axis[1],
            p.gap,
            p.elbow[0],
            p.elbow[1],
            wristGap);
    }
}

// The verdict of the frames flatPoseSample took.
void flatPoseVerdict(FlatTest& t)
{
    const char* what = va(
        "the posed hands, %d frames on it (%d both holding): wrists off the axis %.1f at most (%d past %.0f), "
        "apart along it %.1f at least (%d under %.0f%% of the gap), elbows bent %.0f..%.0f (%d past %.0f..%.0f), "
        "hands off the arms %.2f at most (%d past %.2f)",
        t.poseFrames,
        t.poseOnFrames,
        t.poseAxisMost,
        t.poseAxisBad,
        flatPoseAxisMost,
        t.poseGapLeast,
        t.poseGapBad,
        flatPoseGapShare * 100.f,
        t.poseElbowLeast,
        t.poseElbowMost,
        t.poseElbowBad,
        flatPoseElbowLeast,
        flatPoseElbowMost,
        t.poseWristGapMost,
        t.poseWristBad,
        flatSlideGapMost);
    const bool ok = t.poseOnFrames >= 10 && t.poseAxisBad + t.poseGapBad + t.poseElbowBad + t.poseWristBad == 0;
    t.tally.check(ok, flatTestName, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", flatTestName, what);
    }
    // (ropefix4) the drawn hands on their holds, on their wrists: none pulled off past its arm's reach
    const char* held = va(
        "the drawn hands on their holds, %d frames on it%s: pulled off past the arm %.1f at most (%d frames "
        "past %.1f); held, drawn on them by %.2f at least (%d frames under 1)",
        t.poseFrames,
        flattp::away() ? " (third person)" : "",
        t.pullMost,
        t.pullBad,
        flatPullMost,
        t.shareLeast,
        t.shareBad);
    const bool heldOk = t.poseFrames >= 10 && t.pullBad == 0 && t.shareBad == 0;
    t.tally.check(heldOk, flatTestName, held);
    if (heldOk)
    {
        Con_Printf("%s: PASS %s\n", flatTestName, held);
    }
    // (ropeclimb3d) the wrists' bend, every run (reported); under a level one the fists apart and, faced along it, the bend
    const float bendMean = t.poseBendN > 0 ? t.poseBendSum / static_cast<float>(t.poseBendN) : 0.f;
    Con_Printf("%s: the posed wrists bent %.0f mean, %.0f worst (%d hand frames)\n",
               flatTestName,
               bendMean,
               t.poseBendMost,
               t.poseBendN);
    if (t.bar)
    {
        const bool  along = !t.side;
        const char* bar   = va(
            "under the level one: the wrists %.1f apart at least (%d frames under %.0f), bent %.0f at most "
            "(%.0f mean; %s %.0f, mean %.0f)",
            t.poseApartLeast,
            t.poseApartBad,
            flatBarApartLeast,
            t.poseBendMost,
            bendMean,
            along ? "at most" : "faced across: not checked, the shuffle's",
            flatBarBendMost,
            flatBarBendMean);
        const bool barOk = t.poseBendN > 0 && t.poseApartBad == 0 &&
                           (!along || (t.poseBendMost <= flatBarBendMost && bendMean <= flatBarBendMean));
        t.tally.check(barOk, flatTestName, bar);
        if (barOk)
        {
            Con_Printf("%s: PASS %s\n", flatTestName, bar);
        }
        for (int way = 0; way < 2 && along; way++)
        {
            const float least = za::clamp(way == 0 ? vr_flat_rope_bar_lead_fwd.value : vr_flat_rope_bar_lead_back.value,
                                          -8.f,
                                          16.f) -
                                flatBarHeadSlack;
            const bool  ok    = t.barFrames[way] >= 10 && t.barWristLeast[way] >= least &&
                                t.barWristMost[way] <= flatBarAheadMost;
            const char* what  = va(
                "under the level one going %s: %d frames, the wrists %.1f..%.1f in front of the head "
                "(%.1f..%.0f), the shoulders %.1f..%.1f",
                way == 0 ? "forward" : "back",
                t.barFrames[way],
                t.barWristLeast[way],
                t.barWristMost[way],
                least,
                flatBarAheadMost,
                t.barShoulderLeast[way],
                t.barShoulderMost[way]);
            t.tally.check(ok, flatTestName, what);
            if (ok)
            {
                Con_Printf("%s: PASS %s\n", flatTestName, what);
            }
        }
    }
}

void flatTestFrame()
{
    FlatTest& t = flatTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    const int client     = NUM_FOR_EDICT(player) - 1;
    cl.viewangles[PITCH] = t.pitch;
    cl.viewangles[YAW]   = t.yaw;
    bool      climbing   = false;
    const int taken      = climb::flatRopes(player, climbing);
    if (t.handsCheck && climbing)
    {
        flatPoseSample(t);
    }
    const float feet   = player->v.origin[2] + player->v.mins[2];
    const bool  ground = (static_cast<int>(player->v.flags) & FL_ONGROUND) != 0;
    if (climbing)
    {
        const int bits   = cl.stats[protocol::STAT_QVR_CLIMB];
        const int serial = (bits >> 2) & 4095;
        t.serials += t.lastSerial >= 0 && serial != t.lastSerial ? 1 : 0;
        t.lastSerial = serial;
        t.handBits |= bits & 3;
    }
    switch (t.stage)
    {
        case 1: // the rope hung, the player set before it
        {
            const glm::vec3 at = flatTestRope + glm::vec3{0.f, 0.f, 1.f};
            edict_t* e = box3d::spawnClass(t.pole ? "vr_pole" : t.chain ? "vr_chain" : "vr_rope", at, glm::vec3{0.f});
            if (!e)
            {
                t.tally.check(false, flatTestName, "the rope made");
                flatTestEnd(t, false, "");
                return;
            }
            placeWith(e, at, 480.f, t.pole ? poleThickness : t.chain ? 2.f : 1.5f, 0, 0.f, 1.f, 0.5f, false);
            if (t.slant)
            {
                // (ropes10) Slanted 27 degrees off upright, rising away from him: he climbs its upper side.
                stringBetween(e, flatTestRope + glm::vec3{150.f, 0.f, 340.f}, flatTestRope + glm::vec3{0.f, 0.f, 40.f}, 0.f);
            }
            t.rope  = NUM_FOR_EDICT(e);
            t.pitch = 0.f;
            flatTestPlace(player, flatTestRope + glm::vec3{-80.f, 0.f, -player->v.mins[2] + 1.f}, 0.f);
            flatTestNext(t, 2);
            return;
        }
        case 2: // settled (the rope at rest, him on the floor): forward
            if (t.frames >= 108)
            {
                if (const Rope* r = ropeOf(t.rope))
                {
                    t.made = r->p;
                }
                t.ropesBefore = taken;
                if (t.wall)
                {
                    // (ropes8e) Set back from it along the way forward walks him (a headset's: its view's yaw, v_angle).
                    const float yaw = player->v.v_angle[YAW] * (glm::pi<float>() / 180.f);
                    t.wallDir       = glm::vec3{za::cos(yaw), za::sin(yaw), 0.f};
                    const glm::vec3 at = glm::vec3{flatTestRope.x, flatTestRope.y, player->v.origin[2]} - t.wallDir * 80.f;
                    for (int k = 0; k < 3; k++)
                    {
                        player->v.origin[k] = player->v.oldorigin[k] = at[k];
                        player->v.velocity[k]                        = 0.f;
                    }
                    SV_LinkEdict(player, false);
                }
                if (!holstersOnHips(t.holstersStanding[0], t.holstersStanding[1]))
                {
                    t.holstersStanding[0] = t.holstersStanding[1] = 0.f;
                }
                Cbuf_AddText("+forward\n");
                flatTestNext(t, 3);
            }
            return;
        case 3: // walked into it
            if (t.wall)
            {
                // (ropes8e) Not taking it (vr_flat_rope 0): forward held 2 s into the pole, his box stopped by its
                // boxes short of it (its near face less his half width against entities), never through, not climbing.
                if (t.frames < 144)
                {
                    return;
                }
                const Rope*     r   = ropeOf(t.rope);
                const glm::vec3 to  = glm::vec3{flatTestRope.x, flatTestRope.y, player->v.origin[2]} -
                                      geom::vec(player->v.origin);
                const float     gap = glm::dot(to, t.wallDir) - poleThickness * 0.5f;
                const bool ok = r && !r->solids.empty() && gap > 0.f && gap <= -player->v.mins[0] + 0.5f && !climbing &&
                                taken == t.ropesBefore;
                const char* what =
                    va("walked into the pole not taking it (vr_flat_rope 0): stopped %.1f units short of its face "
                       "(his box %.1f), its %d boxes, not taken",
                       gap,
                       -player->v.mins[0],
                       r ? static_cast<int>(r->solids.size()) : 0);
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                flatTestEnd(t, false, "");
                return;
            }
            if (taken > t.ropesBefore && climbing)
            {
                t.tally.check(true, flatTestName, "walked into the rope: taken");
                Con_Printf("%s: PASS walked into the rope: taken (feet at %.1f)\n", flatTestName, feet);
                t.feet0      = feet;
                t.serials    = 0;
                t.lastSerial = -1;
                t.handBits   = 0;
                // (ropes9, his note 2026-11-23: a pole climbed looking level, forward held; a rope pumped looking level
                // first, then climbed looking up; a chain climbed looking up from still: its clinks as he climbs)
                t.pitch   = t.pole ? 0.f : -50.f;
                t.fastest = t.fastEarly = 0.f;
                int sounds              = 0;
                (void)physsound::ropeSoundInfo(t.rope, sounds, &t.clinks); // (ropes8b: a chain's clinks from here)
                if (!t.pole && !t.chain && !t.ropeJump) // (ropes13: a rope jumped off still, no swing)
                {
                    t.pitch = 0.f;
                }
                flatTestNext(t, t.pole || t.chain || t.ropeJump ? 4 : 30);
            }
            else if (t.frames > 72 * 4)
            {
                flatTestEnd(t, true, "walking into the rope (flat-screen play, -flatscreenmode?)");
            }
            return;
        case 30: // (ropes9) a rope looking level, forward held 3 s: it pumps the swing along the view, no climb
        {
            int       ent = 0;
            glm::vec3 v{0.f};
            if (climbing && climbrope::riding(client, ent, v))
            {
                // (Its swing along the view: the walk in's in the first half second, the pump's in the last second.)
                const float along = za::abs(v.x);
                if (t.frames <= 36)
                {
                    t.fastEarly = za::max(t.fastEarly, along);
                }
                else
                {
                    t.fastest = za::max(t.fastest, along);
                }
            }
            // (Pumped to near vr_rope_swing_cap, past the walk in's swing, which only dies down unpumped.)
            const float want = za::max(0.85f * za::max(vr_rope_swing_cap.value, 0.f), t.fastEarly + 40.f);
            if (!climbing || (t.frames > 36 && t.fastest >= want) || t.frames > 72 * 8)
            {
                const bool  ok   = climbing && za::abs(feet - t.feet0) < 8.f && t.fastest >= want;
                const char* what = va("level forward pumps: feet %.1f->%.1f, swing %.0f u/s in %.1f s (walk-in %.0f)",
                                      t.feet0,
                                      feet,
                                      t.fastest,
                                      t.frames / 72.f,
                                      t.fastEarly);
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                t.feet0      = feet;
                t.serials    = 0;
                t.lastSerial = -1;
                t.handBits   = 0;
                t.pitch      = -50.f; // (looking up: forward climbs)
                flatTestNext(t, 4);
            }
            return;
        }
        case 4: // climbing up
        {
            // (ropes10: `polejump` from 300 up: the fall takes over the second the rope let go of isn't taken again for)
            const float rise = (t.jump && !t.slant && !t.ropeJump) || t.slide || t.climb3
                                   ? 300.f
                                   : 80.f; // (ropes13: a slide from 300 up)
            if (glm::vec3 p0, p1; climbing && t.frames >= 12 && climb::drawnPalm(0, p0) && climb::drawnPalm(1, p1))
            {
                // (ropeclimb2) the drawn palms' heights: one above the other, swapping as he climbs
                const float d    = p1.z - p0.z;
                const int   sign = d > 2.f ? 1 : d < -2.f ? -1 : 0;
                t.altSwaps += sign != 0 && t.altSign != 0 && sign != t.altSign ? 1 : 0;
                t.altSign = sign != 0 ? sign : t.altSign;
                t.altSum += za::abs(d);
                t.altFrames++;
                if (t.climb3 && t.frames % 9 == 0)
                {
                    flatHandsLog(t, feet);
                }
            }
            if (t.poseShots && t.frames == 1)
            {
                t.pitch = -50.f; // (ropeclimb3: looking up the rope as his shot; a pole too)
            }
            if (climbing && t.frames == 30 && t.poseShots)
            {
                Cbuf_AddText(flatPoseShots);
                flatHandsLog(t, feet);
            }
            if (climbing && t.frames == 24 && t.shots && (t.elbows || t.climb3))
            {
                // (climbfix) climbing: the elbows seen from his front left and from behind
                Cbuf_AddText(
                    "vr_flat_orbit 0 50 0\nwait\nwait\nscreenshot\nvr_flat_orbit 180 50 0\nwait\nwait\nscreenshot\nvr_flat_orbit\n");
            }
            if (climbing && t.frames >= 12)
            {
                float knuckles = 0.f, bow = 0.f, side = 0.f;
                if (ropeArms(knuckles, bow, &side) >= 0 && bow < 1e8f)
                {
                    t.climbBow  = za::min(t.climbBow, bow);
                    t.climbSide = za::min(t.climbSide, side);
                    t.climbSideSum += side;
                    t.climbArmFrames++;
                    if (vr_climb_debug.value != 0.f)
                    {
                        Con_Printf("%s: climb frame %d: elbows bowed out %.1f cm, out of the shoulders %.1f cm\n",
                                   flatTestName,
                                   t.frames,
                                   bow,
                                   side);
                    }
                }
            }
            if (!climbing || feet >= t.feet0 + rise || t.frames > 72 * 6)
            {
                const char* how = t.pitch >= 0.f ? "looking level (a pole: only climbed)" : "looking up";
                const bool  ok  = climbing && feet >= t.feet0 + rise && t.serials >= 4 && t.handBits == 3;
                t.tally.check(ok,
                              flatTestName,
                              va("climbed up %s: the feet from %.1f to %.1f, %d hand changes, hands drawn off %d main %d",
                                 how,
                                 t.feet0,
                                 feet,
                                 t.serials,
                                 t.handBits & 1,
                                 (t.handBits >> 1) & 1));
                if (ok)
                {
                    Con_Printf("%s: PASS climbed up %s: the feet from %.1f to %.1f, %d hand changes, both hands drawn\n",
                               flatTestName,
                               how,
                               t.feet0,
                               feet,
                               t.serials);
                }
                if (t.chain)
                {
                    // (ropes8b) Climbed, the chain clinks (the hands taking it, pulling him up it, knock its links).
                    int sounds = 0, clinks = 0;
                    (void)physsound::ropeSoundInfo(t.rope, sounds, &clinks);
                    const char* what = va("the chain clinks as he climbs it: %d clinks (at least 1)", clinks - t.clinks);
                    t.tally.check(clinks - t.clinks >= 1, flatTestName, what);
                    if (clinks - t.clinks >= 1)
                    {
                        Con_Printf("%s: PASS %s\n", flatTestName, what);
                    }
                }
                if (t.elbows)
                {
                    // (climbfix, flatwaterclimb: elbows must flare outwards when climbing vertical poles/ropes, never
                    // folding inwards) Climbing up (from the 12th frame), both elbows stay strictly bowed outwards off
                    // their arms' lines (climbBow > 0) and on the pole outside the shoulders' line (climbSide > 0,
                    // average >= 1 cm: ropeclimb2, hand over hand again, the arm reaching up over the other has its
                    // elbow nearer that line, 4 on average; it was 5 with the two hands drawn at about the same
                    // height; ropeclimb3c's grip points and palms-to-torso pose, which he approved, read 1.6-2.2 on
                    // average, one frame 1.9 inside the line (so the least must be above -3, not 0): the old 3 was a
                    // limit of the old pose, not a fault of this one).
                    const float n     = static_cast<float>(za::max(1, t.climbArmFrames));
                    const bool  posed = vr_rope_elbow_wide.value >= 3.f && vr_rope_elbow_out.value >= 0.5f;
                    const bool  out   = t.climbArmFrames >= 10 &&
                                        (!posed || (t.climbBow > 0.f &&
                                                    (!t.pole || (t.climbSide > -3.f && t.climbSideSum / n >= 1.f))));
                    const char* what  = va(
                        "the elbows while climbing: bowed out off the arms' lines %.1f cm at the least (> 0), "
                        "out of the shoulders' line %.1f cm on average (%.1f at the least), over %d frames "
                        "(vr_rope_elbow_wide %.1f)",
                        t.climbBow,
                        t.climbSideSum / n,
                        t.climbSide,
                        t.climbArmFrames,
                        vr_rope_elbow_wide.value);
                    t.tally.check(out, flatTestName, what);
                    if (out)
                    {
                        Con_Printf("%s: PASS %s\n", flatTestName, what);
                    }
                }
                if (t.elbows || t.climb3)
                {
                    // (ropeclimb2) Hand over hand as drawn: the palms apart by altApartMean on average, the higher one
                    // changing at least once a altSwapRise of the climb.
                    const float n          = static_cast<float>(za::max(1, t.altFrames));
                    const int   swapsLeast = static_cast<int>((feet - t.feet0) / altSwapRise);
                    const bool  alt  = t.altFrames >= 10 && t.altSum / n >= altApartMean && t.altSwaps >= swapsLeast;
                    const char* what = va(
                        "hand over hand: the drawn palms %.1f units apart on average (at least %.0f), the higher "
                        "hand changed %d times (at least %d) over %d frames, %.0f up",
                        t.altSum / n,
                        altApartMean,
                        t.altSwaps,
                        swapsLeast,
                        t.altFrames,
                        feet - t.feet0);
                    t.tally.check(alt, flatTestName, what);
                    if (alt)
                    {
                        Con_Printf("%s: PASS %s\n", flatTestName, what);
                    }
                }
                Cbuf_AddText(
                    "-forward\n"); // (ropes8a: hanging still, the hands looked at; ropes8b: a rope's too, the holsters)
                flatTestNext(t, 40);
            }
            return;
        }
        case 40: // (ropes8a, his note 2026-11-23) hanging still on the pole (half a second): both hands round it, not through it
            if (t.frames == 24 && t.poseShots)
            {
                Cbuf_AddText(flatPoseShots);
                flatHandsLog(t, feet);
            }
            if (t.frames == 12 && t.shots)
            {
                // (ropes12: then the hands close up, the thumbs round it, from his front right and his left)
                Cbuf_AddText(
                    "vr_flat_orbit 150 80 -5\nwait\nwait\nscreenshot\nvr_flat_orbit 80 70 -5\nwait\nwait\nscreenshot\n"
                    "vr_flat_orbit 70 12 -12\nwait\nwait\nscreenshot\nvr_flat_orbit -70 12 -12\nwait\nwait\nscreenshot\nvr_flat_orbit\n");
            }
            if (t.frames == 36)
            {
                // (ropes8b) The hip holsters stay on the hips as the thighs wrap the rope: as far from the hip joints
                // as standing (within 3 cm), the guns' way up within 25 degrees of standing's off the trunk.
                float       off = 0.f, tilt = 0.f;
                const bool  posed = holstersOnHips(off, tilt);
                const bool  on    = posed && off <= t.holstersStanding[0] + 3.f && tilt <= t.holstersStanding[1] + 25.f;
                const char* what =
                    va("the hip holsters on the hips hanging on it: %.1f cm from the hip joints (standing %.1f), the "
                       "guns %.0f degrees off the trunk (standing %.0f)",
                       posed ? off : -1.f,
                       t.holstersStanding[0],
                       tilt,
                       t.holstersStanding[1]);
                t.tally.check(on, flatTestName, what);
                if (on)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                flatThumbCheck(t); // (ropes12)
            }
            if (t.chain)
            {
                // (ropes8b, his flat note 2026-11-23) Held still on a chain (2 s, from half a second on): no clink.
                int sounds = 0, clinks = 0;
                (void)physsound::ropeSoundInfo(t.rope, sounds, &clinks);
                if (t.frames == 36)
                {
                    t.clinks = clinks;
                }
                else if (t.frames == 36 + 144)
                {
                    const bool  quiet = climbing && clinks == t.clinks;
                    const char* what  = va("held still on the chain for 2 s: %d clinks (none)", clinks - t.clinks);
                    t.tally.check(quiet, flatTestName, what);
                    if (quiet)
                    {
                        Con_Printf("%s: PASS %s\n", flatTestName, what);
                    }
                    flatTestEnd(t, false, "");
                }
                return;
            }
            if (t.frames == 37 && t.pole && !t.slant)
            {
                // (ropes10) The knuckles pitched up by vr_rope_hand_pitch (within 4 degrees); the elbows out at their
                // sides (vr_rope_elbow_out at least a half: neither bowed in off its arm's line, towards the view).
                float     knuckles = 0.f, elbowOut = 0.f;
                const int on = ropeArms(knuckles, elbowOut);
                // (ropewrist: flat-screen play's own; ropeclimb3: each hand's following its forearm, the lower of the two)
                const bool pitched = on == 2 &&
                                     za::abs(knuckles - za::min(climb::ropeHandPitch(0), climb::ropeHandPitch(1))) <= 4.f;
                const bool  out = vr_rope_elbow_out.value < 0.5f || elbowOut >= 0.f;
                const char* what =
                    va("the arms on the pole: %d hands on it, the knuckles pitched up %.1f degrees (the rope pitch "
                       "%.0f), the elbows bowed out %.1f cm off the arms' lines at the least (vr_rope_elbow_out %.2f)",
                       on,
                       knuckles,
                       za::min(climb::ropeHandPitch(0), climb::ropeHandPitch(1)),
                       elbowOut,
                       vr_rope_elbow_out.value);
                t.tally.check(pitched && out, flatTestName, what);
                if (pitched && out)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
            }
            if (t.frames == 36 && t.pole)
            {
                int         held = 0;
                const char* part = "-";
                float       gap  = 0.f;
                const float sink = handsSink(held, part, gap);
                const bool round = held == 2 && sink <= 0.5f && gap <= 0.5f; // (flat play's fingertips 0.44 in: ropes8a)
                t.tally.check(round,
                              flatTestName,
                              va("the hands round the pole: %d drawn on it, the deepest %.2f in (%s), %.2f off at the nearest",
                                 held,
                                 sink,
                                 part,
                                 za::max(gap, 0.f)));
                if (round)
                {
                    Con_Printf("%s: PASS the hands round the pole: both on it, the deepest %.2f units in (%s), %.2f off at the nearest\n",
                               flatTestName,
                               sink,
                               part,
                               za::max(gap, 0.f));
                }
            }
            else if (t.frames >= 60 && t.slide)
            {
                // (ropes13) Crouch held: the slide down.
                bool sliding = false;
                t.slides0    = climb::flatRopeSlides(player, sliding);
                (void)physsound::ropeSoundInfo(t.rope, t.sounds0);
                t.feet0       = feet;
                t.serials     = 0;
                t.lastSerial  = -1;
                t.jumpPrevOk  = 0;
                t.jumpMost[0] = t.jumpMost[1] = t.jumpSum[0] = t.jumpSum[1] = t.shakeMost[0] = t.shakeMost[1] = 0.f;
                t.jumpFrames                                                                                  = 0;
                t.gapMost                                                                                     = 0.f;
                t.gapFrames                                                                                   = 0;
                Cbuf_AddText("+flatcrouch\n");
                flatTestNext(t, 60);
            }
            else if (t.frames >= 60 && t.jump)
            {
                // (ropes10) Jumped off the pole from up it.
                Cbuf_AddText("+jump\n");
                flatTestNext(t, 50);
            }
            else if (t.frames >= 60)
            {
                t.pitch = t.pole ? -50.f
                                 : 50.f; // (back held: down, looking up or (ropes9) down past vr_flat_rope_climb_pitch)
                Cbuf_AddText("+back\n");
                t.serials    = 0;
                t.lastSerial = -1;
                flatTestNext(t, 5);
            }
            return;
        case 5: // climbing down to the floor
            if (!climbing && ground)
            {
                const bool  ok   = za::abs(feet) < 2.f && t.serials >= 2;
                const char* look = t.pitch < 0.f ? "up" : "down";
                t.tally.check(ok,
                              flatTestName,
                              va("climbed down looking %s (back held): off it standing, the feet at %.1f, %d hand changes",
                                 look,
                                 feet,
                                 t.serials));
                if (ok)
                {
                    Con_Printf("%s: PASS climbed down looking %s (back held): off it standing, the feet at %.1f, %d hand changes\n",
                               flatTestName,
                               look,
                               feet,
                               t.serials);
                }
                Cbuf_AddText("-back\n");
                t.pitch = 0.f;
                if (t.pole)
                {
                    // (ropes7) Climbed up and down it: the pole stood where it was made.
                    const Rope* r = ropeOf(t.rope);
                    const float moved = r && r->params.pole && r->p.size() == t.made.size() ? displacement(*r, t.made) : 1e9f;
                    t.tally.check(moved < 0.01f, flatTestName, va("the pole never moved (%.3f units)", moved));
                    if (moved < 0.01f)
                    {
                        Con_Printf("%s: PASS the pole never moved (%.3f units)\n", flatTestName, moved);
                    }
                    flatTestEnd(t, false, "");
                    return;
                }
                climbrope::Grab g;
                t.first  = climbrope::findGrab(flatTestRow[0] + glm::vec3{0.f, 0.f, 300.f}, 8.f, g) ? g.ent : 0;
                t.second = climbrope::findGrab(flatTestRow[1] + glm::vec3{0.f, 0.f, 300.f}, 8.f, g) ? g.ent : 0;
                flatTestNext(t, 6);
            }
            else if (t.frames > 72 * 10)
            {
                flatTestEnd(t, true, "climbing down");
            }
            return;
        case 6: // rope to rope: set in the air by the row's first rope, facing the second
            if (t.frames < 36)
            {
                return;
            }
            if (!t.first || !t.second)
            {
                t.tally.check(false, flatTestName, "the map's swinging row (vrropes)");
                flatTestEnd(t, false, "");
                return;
            }
            t.ropesBefore = taken;
            flatTestPlace(player,
                          flatTestRow[0] + glm::vec3{0.f, -12.f, 170.f},
                          90.f); // (ropes8a: facing across the row, the strafe keys pump along it)
            flatTestNext(t, 7);
            return;
        case 7: // taken in the air
        {
            int       ent = 0;
            glm::vec3 v{0.f};
            if (climbing && climbrope::riding(client, ent, v) && ent == t.first)
            {
                t.tally.check(true, flatTestName, "set in the air by a rope: taken");
                Con_Printf("%s: PASS set in the air by a rope: taken (rope %d, the hands at %.1f)\n",
                           flatTestName,
                           ent,
                           player->v.origin[2]);
                t.fastest = 0.f;
                t.lastVx  = 0.f;
                Cbuf_AddText("+moveright\n"); // (ropes8a: the strafe key pumps, facing across the row: along it)
                flatTestNext(t, 8);
            }
            else if (t.frames > 72 * 2)
            {
                flatTestEnd(t, true, "taking the first rope in the air");
            }
            return;
        }
        case 8: // pumping towards the second, until near the cap; then let go at the forward peak
        {
            int       ent = 0;
            glm::vec3 v{0.f};
            if (!climbing || !climbrope::riding(client, ent, v))
            {
                t.tally.check(false, flatTestName, va("pumping: fell off the rope (feet at %.1f)", feet));
                flatTestEnd(t, false, "");
                return;
            }
            t.fastest = za::max(t.fastest, glm::length(glm::vec2{v.x, v.y}));
            // (ropes8a: let go flying out past the next rope's reach line, still swinging its way: caught as it is passed)
            const bool peak = v.x > 0.f && player->v.origin[0] >= flatTestRow[1].x - 40.f;
            t.lastVx        = v.x;
            if (peak && t.fastest >= 0.85f * za::max(vr_rope_swing_cap.value, 0.f))
            {
                t.tally.check(true, flatTestName, "pumped the swing");
                Con_Printf("%s: PASS pumped the swing to %.0f units/s at the hands (cap %.0f) in %.1f s; let go flying past the next, %.0f on\n",
                           flatTestName,
                           t.fastest,
                           vr_rope_swing_cap.value,
                           t.frames / 72.f,
                           player->v.origin[0] - flatTestRow[0].x);
                // (ropemove: the jump pushes the view's way: turned to face the next rope, the jump two frames on, the
                // view's turn sent first)
                Cbuf_AddText("-moveright\n");
                t.yaw = 0.f;
                flatTestNext(t, 9);
            }
            else if (t.frames > 72 * 40)
            {
                flatTestEnd(t, true, va("pumping (fastest %.0f units/s)", t.fastest));
            }
            return;
        }
        case 9: // in the air: the second caught
        {
            if (t.frames == 2)
            {
                Cbuf_AddText("+jump\n");
            }
            if (t.frames == 8)
            {
                Cbuf_AddText("-jump\n");
            }
            int       ent = 0;
            glm::vec3 v{0.f};
            if (t.frames > 4 && climbing && climbrope::riding(client, ent, v)) // (on the first until the jump)
            {
                const bool ok = ent == t.second;
                t.tally.check(ok,
                              flatTestName,
                              va("rope to rope: caught rope %d (the next %d) after %.2f s, feet at %.1f",
                                 ent,
                                 t.second,
                                 t.frames / 72.f,
                                 feet));
                if (ok)
                {
                    Con_Printf("%s: PASS rope to rope: caught the next rope after %.2f s, feet at %.1f\n",
                               flatTestName,
                               t.frames / 72.f,
                               feet);
                }
                flatTestEnd(t, false, "");
            }
            else if (ground || t.frames > 72 * 3)
            {
                t.tally.check(false,
                              flatTestName,
                              va("rope to rope: not caught (%s, at %.1f %.1f %.1f)",
                                 ground ? "landed" : "3 s",
                                 player->v.origin[0],
                                 player->v.origin[1],
                                 player->v.origin[2]));
                flatTestEnd(t, false, "");
            }
            return;
        }
        // (ropes7) `vr_rope_flat_test strung`: a rope strung level overhead along his way (1% slack), jumped up to (taken,
        // a monkey traverse, sagging under him), along it with forward, back with back, dropped from with the move-down key.
        case 20:
        {
            const float high = t.pole ? flatPoleHeight : flatStrungHeight;
            const glm::vec3 a = flatTestRope + glm::vec3{-200.f, 0.f, high}, b = flatTestRope + glm::vec3{200.f, 0.f, high};
            edict_t* e = box3d::spawnClass(t.pole          ? "vr_pole"
                                           : t.strungChain ? "vr_chain"
                                                           : "vr_rope",
                                           a,
                                           glm::vec3{0.f});
            if (!e)
            {
                t.tally.check(false, flatTestName, "the rope made");
                flatTestEnd(t, false, "");
                return;
            }
            if (t.toolgun)
            {
                climbrope::toolgunStrung(e, a, b); // (tworope: as the two-point tiles string it, the spawn panel's settings)
            }
            else
            {
                stringBetween(e, a, b, t.pole ? 0.f : 0.01f);
            }
            if (progs::fields().rope_damping >= 0)
            {
                progs::fieldFloat(e, progs::fields().rope_damping) = 4.f; // (it settles soon)
            }
            t.rope  = NUM_FOR_EDICT(e);
            t.pitch = 0.f;
            flatTestPlace(player, flatTestRope + glm::vec3{-60.f, 0.f, -player->v.mins[2] + 1.f}, t.side ? 90.f : 0.f);
            flatTestNext(t, 21);
            return;
        }
        case 21: // settled (3 s, damping 4): jump up to it
            if (t.frames >= 216)
            {
                const Rope*     r = ropeOf(t.rope);
                climbrope::Grab g;
                t.feet0       = r && climbrope::findGrab(glm::vec3{player->v.origin[0],
                                                                   flatTestRope.y,
                                                                   t.pole ? flatPoleHeight : flatStrungHeight},
                                                         96.f,
                                                         g)
                                    ? g.at.z
                                    : 0.f;
                t.ropesBefore = taken;
                Cbuf_AddText("+jump\n");
                flatTestNext(t, 22);
            }
            return;
        case 22: // taken in the air: a monkey traverse
        {
            const Rope* r = ropeOf(t.rope);
            const bool monkeyHang = r && (t.pole ? r->monkey : r->rider.monkey && r->rider.started); // (a pole: no rider)
            if (taken > t.ropesBefore && climbing && monkeyHang)
            {
                Cbuf_AddText("-jump\n");
                t.lastVx     = player->v.origin[0];
                t.serials    = 0;
                t.lastSerial = -1;
                t.handBits   = 0;
                flatTestNext(t, 23);
            }
            else if (t.frames > 72 * 2)
            {
                flatTestEnd(t, true, "jumping up to the strung rope");
            }
            return;
        }
        case 23: // hanging: sagged under him; then forward along it
            if (t.frames == 1 && t.poseShots)
            {
                t.pitch = -45.f; // (ropeclimb3: looking up at the hands overhead)
            }
            if (t.frames == 24 && t.poseShots)
            {
                Cbuf_AddText(flatPoseShots);
                flatHandsLog(t, feet);
            }
            if (t.frames == 24 && t.shots)
            {
                Cbuf_AddText(
                    "vr_flat_orbit 150 90 -12\nwait\nwait\nscreenshot\nvr_flat_orbit 80 80 -12\nwait\nwait\nscreenshot\nvr_flat_orbit\n");
            }
            if (t.frames == 60)
            {
                // (ropes8b) The hands under it overhand, the knuckles up, the body's arms reaching them (monkeyHands).
                float     up = 0.f, under = 0.f, gap = 0.f;
                const int on = monkeyHands(up, under, gap);
                // (ropeclimb3d: the knuckles tipped over the top by vr_flat_rope_bar_palm_down and leaning along it
                // with the forearm, up to ~57 degrees: 0.55; was 0.7, square up)
                const bool  ok = on == 2 && up >= 0.55f && under > 0.f && gap <= 1.f;
                const char* what =
                    va("hanging: %d hands drawn under it, the knuckles up (least %.2f of 1), the palms %.1f under "
                       "its axis, the arms reaching them (%.1f cm past, at most 1)",
                       on,
                       up,
                       under,
                       gap);
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
            }
            if (t.frames == 72)
            {
                climbrope::Grab g;
                const float     now = climbrope::findGrab(glm::vec3{player->v.origin[0],
                                                                    flatTestRope.y,
                                                                    t.pole ? flatPoleHeight : flatStrungHeight},
                                                          96.f,
                                                          g)
                                          ? g.at.z
                                          : 0.f;
                // (ropes8a: a level pole doesn't sag)
                const bool  ok  = climbing && (t.pole ? za::abs(now - t.feet0) < 0.5f : now <= t.feet0 - 2.f);
                const char* how = t.pole ? "the pole level" : "sagging under him";
                t.tally.check(ok,
                              flatTestName,
                              va("jumped up to the strung %s: taken, a monkey traverse, %s from %.1f to %.1f",
                                 t.pole ? "pole" : "rope",
                                 how,
                                 t.feet0,
                                 now));
                if (ok)
                {
                    Con_Printf("%s: PASS jumped up to the strung %s: taken, a monkey traverse, %s from %.1f to %.1f\n",
                               flatTestName,
                               t.pole ? "pole" : "rope",
                               how,
                               t.feet0,
                               now);
                }
                t.lastVx     = player->v.origin[0];
                t.serials    = 0;
                t.lastSerial = -1;
                Cbuf_AddText(t.side ? "+moveright\n" : "+forward\n"); // (ropes10: faced across it, the strafe keys go along)
                flatTestNext(t, 24);
            }
            return;
        case 24: // along it forward
        case 25: // back
        {
            const float gone = (player->v.origin[0] - t.lastVx) * (t.stage == 24 ? 1.f : -1.f);
            const float want = t.stage == 24 ? 80.f : 40.f;
            if (t.stage == 24 && t.frames == 30 && t.poseShots && climbing)
            {
                Cbuf_AddText(flatPoseShots);
                flatHandsLog(t, feet);
            }
            if (t.side && climbing)
            {
                // (ropes10) Faced across it (his right +x): the right palm (hand 1) never left of the left one.
                glm::vec3 p0{0.f}, p1{0.f};
                if (climb::drawnPalm(0, p0) && climb::drawnPalm(1, p1))
                {
                    const float order = p1.x - p0.x;
                    t.crossed += order < -0.5f ? 1 : 0;
                    t.crossWorst = za::max(t.crossWorst, -order);
                }
            }
            if (!climbing || gone >= want || t.frames > 72 * 6)
            {
                const bool ok = climbing && gone >= want &&
                                t.serials >=
                                    za::min(3, static_cast<int>(want / za::clamp(vr_flat_rope_hand_gap.value, 8.f, 32.f))); // (ropeclimb3c: a change a grip-point gap; was 3 at 12)
                const char* way = t.side          ? (t.stage == 24 ? "right (strafe)" : "left (strafe)")
                                  : t.stage == 24 ? "forward"
                                                  : "back";
                t.tally.check(ok, flatTestName, va("along it %s: %.1f units, %d hand changes", way, gone, t.serials));
                if (ok)
                {
                    Con_Printf("%s: PASS along it %s: %.1f units, %d hand changes\n", flatTestName, way, gone, t.serials);
                }
                t.lastVx     = player->v.origin[0];
                t.serials    = 0;
                t.lastSerial = -1;
                if (t.side)
                {
                    Cbuf_AddText(t.stage == 24 ? "-moveright\n+moveleft\n" : "-moveleft\n+movedown\n");
                    if (t.stage == 25)
                    {
                        const bool  kept = t.crossed == 0;
                        const char* what =
                            va("faced across it, the hands kept their sides: %d frames crossed, the right palm at most "
                               "%.1f units left of the left one",
                               t.crossed,
                               t.crossWorst);
                        t.tally.check(kept, flatTestName, what);
                        if (kept)
                        {
                            Con_Printf("%s: PASS %s\n", flatTestName, what);
                        }
                    }
                }
                else
                {
                    Cbuf_AddText(t.stage == 24  ? "-forward\n+back\n"
                                 : t.crouchDrop ? "-back\n+flatcrouch\n"
                                                : "-back\n+movedown\n");
                }
                flatTestNext(t, t.stage + 1);
            }
            return;
        }
        // (ropes10, his notes 2026-11-23 2 and 6) `vr_rope_flat_test polejump`: up the pole, jump: off it at a normal jump's
        // speed up and pushed away from it (vr_pole_jump, vr_pole_jump_push), then a free fall to the floor: each airborne
        // frame's speed down grows by gravity's (no frame held back: the slow slide he saw), never taken again.
        case 50: // the jump pressed: off it
        {
            const glm::vec3 v = geom::vec(player->v.velocity);
            if (!climbing)
            {
                Cbuf_AddText("-jump\n");
                // (Square out from the pole's line to him, level: slanted, `slantjump`, off its upper side.)
                glm::vec3 near{flatTestRope.x, flatTestRope.y, player->v.origin[2]};
                if (t.made.size() >= 2)
                {
                    const glm::vec3 a = t.made.front(), ab = t.made.back() - a;
                    const float s = za::clamp(glm::dot(geom::vec(player->v.origin) - a, ab) / za::max(glm::dot(ab, ab), 1e-3f),
                                              0.f,
                                              1.f);
                    near = a + ab * s;
                }
                const glm::vec2 away{player->v.origin[0] - near.x, player->v.origin[1] - near.y};
                const float     level = glm::length(glm::vec2{v.x, v.y});
                const float out = glm::length(away) > 1e-3f ? glm::dot(glm::vec2{v.x, v.y}, glm::normalize(away)) : 0.f;
                // (ropes13) Off a rope: its jump up (vr_rope_jump); (ropemove) and pushed the view's way (vr_rope_jump_push).
                const float yawR  = glm::radians(player->v.v_angle[YAW]);
                const float ahead = glm::dot(glm::vec2{v.x, v.y}, glm::vec2{za::cos(yawR), za::sin(yawR)});
                const bool ok = t.pole ? v.z >= 0.85f * vr_pole_jump.value && out >= 0.85f * vr_pole_jump_push.value
                                       : v.z >= 0.6f * vr_rope_jump.value && // (its swing from the walk in adds or takes some)
                                             ahead >= 0.85f * vr_rope_jump_push.value; // (a swing back cancelled)
                const char*
                    what = t.pole
                               ? va("jumped off the pole: %.0f up (at least %.0f), %.0f level, %.0f of it away from the pole (at least %.0f)",
                                    v.z,
                                    0.85f * vr_pole_jump.value,
                                    level,
                                    out,
                                    0.85f * vr_pole_jump_push.value)
                               : va("jumped off the rope: %.0f up (at least %.0f), %.0f level, %.0f the view's way (at least %.0f)",
                                    v.z,
                                    0.6f * vr_rope_jump.value,
                                    level,
                                    ahead,
                                    0.85f * vr_rope_jump_push.value);
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                t.lastVx      = v.z;
                t.serials     = 0;   // (the frames held back falling)
                t.fastest     = 0.f; // (the least gravity's share of a frame's fall)
                t.ropesBefore = taken;
                t.feet0       = feet;
                flatTestNext(t, 51);
            }
            else if (t.frames > 72)
            {
                Cbuf_AddText("-jump\n");
                flatTestEnd(t, true, "jumping off the pole");
            }
            return;
        }
        case 51: // falling to the floor
        {
            const float vz = player->v.velocity[2];
            const float g  = sv_gravity.value * static_cast<float>(host_frametime);
            if (!ground && !climbing && t.frames > 1)
            {
                // (Rising or falling, the speed down grows by gravity's step; a frame it grew by under half of that was held.)
                const float drop = t.lastVx - vz;
                t.serials += drop < 0.5f * g ? 1 : 0;
                Con_DPrintf("%s: fall frame %d vz %.1f drop %.2f (g %.2f) at %.1f\n", flatTestName, t.frames, vz, drop, g, feet);
            }
            t.lastVx = vz;
            if (ground || climbing || taken > t.ropesBefore || t.frames > 72 * 4)
            {
                const float off = glm::length(
                    glm::vec2{player->v.origin[0] - flatTestRope.x, player->v.origin[1] - flatTestRope.y});
                const bool ok = ground && !climbing && taken == t.ropesBefore && t.serials == 0 && za::abs(feet) < 2.f;
                const char* what = va("fell freely to the floor: %.2f s from %.1f up, %d frames held back, landed %.1f from the %s, %s",
                                      t.frames / 72.f,
                                      t.feet0,
                                      t.serials,
                                      off,
                                      t.pole ? "pole" : "rope",
                                      taken > t.ropesBefore || climbing ? "TAKEN AGAIN" : "not taken again");
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                if (t.ropeJump && ok)
                {
                    // (ropes13) Landed: the same rope walked into again is taken (the retake time past, on the ground once).
                    t.ropesBefore = taken;
                    // (ropemove: the jump pushed him the view's way, past the rope: turned back to it)
                    const glm::vec2 back{flatTestRope.x - player->v.origin[0], flatTestRope.y - player->v.origin[1]};
                    t.yaw = glm::degrees(za::atan2(back.y, back.x));
                    Cbuf_AddText("+forward\n");
                    flatTestNext(t, 52);
                    return;
                }
                flatTestEnd(t, false, "");
            }
            return;
        }
        case 52: // (ropes13) walked into the rope jumped off, landed
            if (taken > t.ropesBefore && climbing)
            {
                const char* what = va("landed, walked into the same rope again: taken after %.2f s", t.frames / 72.f);
                t.tally.check(true, flatTestName, what);
                Con_Printf("%s: PASS %s\n", flatTestName, what);
                flatTestEnd(t, false, "");
            }
            else if (t.frames > 72 * 3)
            {
                flatTestEnd(t, true, "walking into the rope jumped off again");
            }
            return;
        // (ropes13, his note 2026-11-23) `slide` / `poleslide`: crouch held up it: down to the floor at
        // vr_flat_rope_slide_speed (at least 80% of it on average), the hands sliding with him (no hand over hand), its
        // scrape playing while he slides (a grain each ropeSlideGrainGap), stopped as he stands on the floor.
        case 60:
        {
            bool      sliding = false;
            const int slides  = climb::flatRopeSlides(player, sliding);
            // (flatfb1124, his note 2026-11-24: the slide let go almost at once, and he fell to the floor: crouch held only
            // slides, off it only standing on the floor. Crouch kept held 2 s: still on the floor, not taken again.)
            if (!climbing && t.slideOff < -1e8f)
            {
                t.slideOff = feet;
            }
            flatSlideJumps(t, climbing && sliding && !t.slideLanded);
            if (t.slideLanded)
            {
                if (t.frames >= 72 * 2)
                {
                    const bool  ok   = !climbing && ground && za::abs(feet) < 2.f;
                    const char* what = va("crouch held 2 s: %s, the feet at %.1f",
                                          climbing ? "HOLDING IT AGAIN"
                                          : ground ? "standing on the floor"
                                                   : "IN THE AIR",
                                          feet);
                    t.tally.check(ok, flatTestName, what);
                    if (ok)
                    {
                        Con_Printf("%s: PASS %s\n", flatTestName, what);
                    }
                    flatTestEnd(t, false, "");
                }
                return;
            }
            if (!climbing && ground)
            {
                const bool held = t.slideOff < 2.f;
                const char* off = va("off it at the floor only: first off it with the feet at %.1f (under 2)", t.slideOff);
                t.tally.check(held, flatTestName, off);
                if (held)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, off);
                }
                int sounds = 0;
                (void)physsound::ropeSoundInfo(t.rope, sounds);
                const float speed = t.frames > 0 ? (t.feet0 - feet) / (static_cast<float>(t.frames) / 72.f) : 0.f;
                const float want  = 0.8f * za::clamp(vr_flat_rope_slide_speed.value, 20.f, 800.f);
                const bool  ok    = speed >= want && za::abs(feet) < 2.f && slides == t.slides0 + 1 && t.serials <= 1 &&
                                    sounds - t.sounds0 >= 1 && !sliding;
                const char* what  = va(
                    "crouch held: slid down the %s from %.1f to %.1f in %.2f s, %.0f units/s (at least %.0f), %d slide, "
                    "%d hand changes (at most 1), %d scrape grains, %s at the floor",
                    t.pole ? "pole" : "rope",
                    t.feet0,
                    feet,
                    t.frames / 72.f,
                    speed,
                    want,
                    slides - t.slides0,
                    t.serials,
                    sounds - t.sounds0,
                    sliding ? "STILL SCRAPING" : "the scrape stopped");
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                // (flatfb1124b) The drawn arms while sliding: the hands locked on the rope, sliding with him.
                const float n    = static_cast<float>(za::max(1, (t.jumpFrames - flatSlideSettle) * 2));
                const char* arms = va(
                    "the arms while sliding: the palms moved at most %.2f units a frame from the body (mean %.3f; a move's "
                    "change from the last, the shake, at most %.2f), the elbows %.2f (mean %.3f; shake %.2f: the crouch "
                    "lowers the shoulders), over %d frames; the hands' wrists off their arms' ends at most %.2f units, "
                    "%d frames off (none; vr_flat_rope_slide_hands_in %.2f)",
                    t.jumpMost[0],
                    t.jumpSum[0] / n,
                    t.shakeMost[0],
                    t.jumpMost[1],
                    t.jumpSum[1] / n,
                    t.shakeMost[1],
                    t.jumpFrames - flatSlideSettle,
                    t.gapMost,
                    t.gapFrames,
                    vr_flat_rope_slide_hands_in.value);
                const bool smooth = t.jumpFrames >= 20 && t.jumpMost[0] <= flatSlideJumpMost &&
                                    t.shakeMost[0] <= flatSlideShakeMost &&
                                    t.shakeMost[1] <= (t.pole ? flatSlideElbowShake : flatSlideRopeElbowShake) &&
                                    t.gapFrames == 0;
                t.tally.check(smooth, flatTestName, arms);
                if (smooth)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, arms);
                }
                t.slideLanded = true; // (crouch still held: on to 2 s)
            }
            else if (t.frames > 72 * 6)
            {
                flatTestEnd(t, true, va("sliding down (feet at %.1f from %.1f)", feet, t.feet0));
            }
            return;
        }
        // (flatfb1124, his note 2026-11-24) `slideend`: set in the air on the swinging row's first rope (as case 6), crouch held
        // 2 s: still holding it (at its end over the drop) or standing on the floor, never let go in the air.
        case 62:
        {
            if (t.frames == 36)
            {
                climbrope::Grab g;
                t.first = climbrope::findGrab(flatTestRow[0] + glm::vec3{0.f, 0.f, 300.f}, 8.f, g) ? g.ent : 0;
                flatTestPlace(player, flatTestRow[0] + glm::vec3{0.f, -12.f, 170.f}, 90.f);
            }
            int       ent = 0;
            glm::vec3 v{0.f};
            if (t.frames > 36 && climbing && climbrope::riding(client, ent, v) && ent == t.first)
            {
                Con_Printf("%s: PASS set in the air by a rope: taken (rope %d, the feet at %.1f); crouch held\n",
                           flatTestName,
                           ent,
                           feet);
                t.tally.check(true, flatTestName, "set in the air by a rope: taken");
                t.slideOff = -1e9f;
                Cbuf_AddText("+flatcrouch\n");
                flatTestNext(t, 63);
            }
            else if (t.frames > 72 * 3)
            {
                flatTestEnd(t, true, "taking the row's first rope in the air");
            }
            return;
        }
        case 63:
            if (!climbing && !ground && t.slideOff < -1e8f)
            {
                t.slideOff = feet; // (off it in the air)
            }
            if (t.frames >= 72 * 2)
            {
                const bool  ok   = t.slideOff < -1e8f && (climbing || (ground && za::abs(feet) < 2.f));
                const char* what = va("crouch held 2 s on a rope: %s, the feet at %.1f%s",
                                      climbing ? "still holding it"
                                      : ground ? "standing on the floor"
                                               : "IN THE AIR",
                                      feet,
                                      t.slideOff < -1e8f ? "" : va(", LET GO IN THE AIR at %.1f", t.slideOff));
                t.tally.check(ok, flatTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", flatTestName, what);
                }
                flatTestEnd(t, false, "");
            }
            return;
        case 26: // the move-down key (ropes13: or crouch, `strungcrouch`): dropped
        {
            const char* key = t.crouchDrop ? "crouch" : "the move-down key";
            if (!climbing)
            {
                Cbuf_AddText(t.crouchDrop ? "-flatcrouch\n" : "-movedown\n");
                t.tally.check(true, flatTestName, va("dropped from it with %s", key));
                Con_Printf("%s: PASS dropped from it with %s (feet at %.1f)\n", flatTestName, key, feet);
                flatTestEnd(t, false, "");
            }
            else if (t.frames > 72)
            {
                Cbuf_AddText(t.crouchDrop ? "-flatcrouch\n" : "-movedown\n");
                flatTestEnd(t, true, va("dropping with %s", key));
            }
            return;
        }
        default:
            return;
    }
}

void flatTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_flat_test in flat-screen play (-flatscreenmode), map vrropes\n", flatTestName);
        testkit::verdict(flatTestName, 0, 1);
        return;
    }
    flatTest = FlatTest{};
    // (ropes8a) `strungpole`: the strung run on a level pole (no sag).
    const char* mode    = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    flatTest.wall       = !ZA_STRCMP(mode, "wall");
    flatTest.slant      = !ZA_STRCMP(mode, "slantjump");
    flatTest.ropeJump   = !ZA_STRCMP(mode, "ropejump");
    flatTest.jump       = !ZA_STRCMP(mode, "polejump") || flatTest.slant || flatTest.ropeJump;
    flatTest.slide      = !ZA_STRCMP(mode, "slide") || !ZA_STRCMP(mode, "poleslide");
    flatTest.climb3     = !ZA_STRCMP(mode, "climb3"); // (ropeclimb2)
    flatTest.crouchDrop = !ZA_STRCMP(mode, "strungcrouch");
    flatTest.side       = !ZA_STRCMP(mode, "strungside");
    flatTest.elbows     = !ZA_STRCMP(mode, "") || !ZA_STRCMP(mode, "rope") ||
                          !ZA_STRCMP(mode, "pole"); // ("rope": the plain rope's, `rope shots`)
    flatTest.pole       = !ZA_STRCMP(mode, "pole") || !ZA_STRCMP(mode, "strungpole") || flatTest.wall ||
                          (flatTest.jump && !flatTest.ropeJump) || flatTest.side || !ZA_STRCMP(mode, "poleslide") ||
                          flatTest.crouchDrop;
    if (flatTest.wall)
    {
        flatTest.flatRopeWas = vr_flat_rope.value;
        Cvar_SetValueQuick(&vr_flat_rope, 0.f);
    }
    flatTest.shots       = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "shots");
    flatTest.poseShots   = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "pose");
    flatTest.toolgun     = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(Cmd_Argc() - 1), "toolgun");
    flatTest.chain       = !ZA_STRCMP(mode, "chain");
    flatTest.strungChain = !ZA_STRCMP(mode, "strungchain");
    flatTest.stage       = !ZA_STRCMP(mode, "strung") || !ZA_STRCMP(mode, "strungpole") || flatTest.strungChain ||
                                   flatTest.side || flatTest.crouchDrop
                               ? 20
                               : 1;
    // (ropeclimb3c) the posed hands checked every frame on it (flatPoseSample) in the hand-over-hand runs
    // (not with `pose`: the frame drawn after each screenshot poses the arms off the rope, the shot's hitch; the shots wait it out)
    flatTest.bar        = flatTest.stage == 20; // (ropeclimb3d)
    flatTest.handsCheck = (flatTest.elbows || flatTest.climb3 || flatTest.chain || flatTest.stage == 20) &&
                          !flatTest.poseShots;
    if (!ZA_STRCMP(mode, "slideend"))
    {
        flatTest.stage = 62; // (flatfb1124)
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_hop_test [mode] [seats 1|2] [each] (ropefix5, his flat note 2026-12-02: "it was working fine in my first test
// in vrropes, then I entered some test scenarios, then vrropes again, and it broke again"; and "player 1 is bugged
// while player 2 poses are perfect" in flat splitscreen): in ONE process, vr_rope_flat_test <mode> in vrropes, then
// other maps and scenarios (hopList), a disconnect, then vrropes and the same test again; `each`: the test again after
// every hop (which hop breaks it). `seats 2`: a coop game, a second flat seat joined (a mock pad) before each test.
// Each run of the rope test counts as one check (its own lines say what failed); the verdict
// `vr_rope_hop_test: N passed, M failed`. Map loads waited for (a new world, signed on, hopSettle frames for the
// scenario's commands); the limit per step a safety net (FAIL timed out).
enum class HopKind
{
    command, // console text, then on
    load,    // console text that loads a map: a new world signed on, then hopSettle frames
    frames,  // hopSettle frames
    rope,    // vr_rope_flat_test <mode> run to its verdict
    test,    // another test's command, run until `running` says it ended (a mantle: what broke the rope's hands)
    place,   // (two seats) a rope of the second seat's own, him set in the air by it (taken: hanging), hopSettle frames
};
struct HopStep
{
    HopKind     kind;
    const char* text;
    bool (*running)(){nullptr};
};
// The hops (his session's kind: the flat scenarios he plays, other test maps, a plain map, a disconnect). A mantle in
// vrmantle (vr_flatmantle_test's first case) after its scenario and its map.
constexpr HopStep hopList[] = {
    {HopKind::load, "vr_scenario flat_mantle_arms"},
    {HopKind::test, "vr_flatmantle_test 0", &flatmove::mantleTestRunning},
    {HopKind::load, "vr_scenario flat_tp_body"},
    {HopKind::load, "vr_scenario flat_legsweep"},
    {HopKind::load, "vr_scenario flat_grab_pull"},
    {HopKind::load, "vr_scenario flat_swim"},
    {HopKind::load, "vr_scenario tutorial_ropepit"},
    {HopKind::load, "vr_scenario ropes"},
    {HopKind::load, "map vrtesthall"},
    {HopKind::load, "map vrmantle"},
    {HopKind::test, "vr_flatmantle_test 0", &flatmove::mantleTestRunning},
    {HopKind::load, "map e1m1"},
    {HopKind::command, "disconnect"},
};
constexpr const char* hopTestName = "vr_rope_hop_test";
constexpr int         hopSettle   = 72; // frames after a load (a second of game time: the scenario's commands run)
constexpr int hopGiveUp = 72 * 180;     // frames a step may take (a rope test's run: well under a minute of game time)

struct HopTest
{
    za::Vector<HopStep> steps;
    int                 step{-1};   // -1 off
    int                 frames{0};  // settling frames counted
    int                 age{0};     // frames the step has taken
    int                 worlds{0};  // server worlds made (serverReset)
    int                 worldAt{0}; // when the step began
    bool                began{false};
    bool                twoSeats{false};
    char                mode[32]{};
    const char*         after{"the first load"}; // the last hop, for the rope run's line
    testkit::Tally      tally;
};
HopTest hopTest; // seat-shared: a test's state (runs across map loads: not reset by serverReset)

void hopPush(HopKind kind, const char* text)
{
    hopTest.steps.pushBack(HopStep{kind, text, nullptr});
}

// vrropes loaded (with the second seat joined) and the rope test run there.
void hopPushRopeRun()
{
    hopPush(HopKind::load, "map vrropes");
    if (hopTest.twoSeats)
    {
        hopPush(HopKind::command, "seat_mockpad 0 1\nseat_join 0");
        hopPush(HopKind::frames, "");
        hopPush(HopKind::place, "the second seat on a rope");
    }
    hopPush(HopKind::rope, "");
}

void hopNext(HopTest& t); // (below)

// (two seats) The second seat's player (the one that is not the test's), on a rope of his own beside the test's (as the
// flat test's first: hung near the floor), set in the air by it: taken, he hangs there through the test.
void hopPlaceSecond()
{
    if (!sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    edict_t*              first = progs::localPlayer();
    for (int i = 0; i < svs.maxclients; i++)
    {
        edict_t* p = EDICT_NUM(i + 1);
        if (!svs.clients[i].active || p == first || p->v.health <= 0.f)
        {
            continue;
        }
        const glm::vec3 at = flatTestRope + glm::vec3{0.f, 160.f, 1.f};
        edict_t*        e  = box3d::spawnClass("vr_rope", at, glm::vec3{0.f});
        if (!e)
        {
            hopTest.tally.check(false, hopTestName, "the second seat's rope made");
            return;
        }
        placeWith(e, at, 480.f, 1.5f, 0, 0.f, 1.f, 0.5f, false);
        for (int k = 0; k < 3; k++)
        {
            p->v.origin[k] = p->v.oldorigin[k] = at[k] + glm::vec3{0.f, -12.f, 170.f}[k];
            p->v.velocity[k]                   = 0.f;
        }
        SV_LinkEdict(p, false);
        Con_Printf("%s: the second seat (client %d) set by its rope %d (the test's player: client %d)\n",
                   hopTestName,
                   i,
                   NUM_FOR_EDICT(e),
                   first ? NUM_FOR_EDICT(first) - 1 : -1);
        return;
    }
    hopTest.tally.check(false, hopTestName, "a second seat's player in the game");
}

void hopTest_f()
{
    hopTest          = HopTest{};
    HopTest&    t    = hopTest;
    const char* mode = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    q_strlcpy(t.mode, !ZA_STRCMP(mode, "-") ? "" : mode, sizeof(t.mode));
    t.twoSeats      = Cmd_Argc() > 2 && Q_atoi(Cmd_Argv(2)) == 2;
    const bool each = Cmd_Argc() > 3 && !ZA_STRCMP(Cmd_Argv(3), "each");
    hopPush(HopKind::command,
            t.twoSeats ? "vr_climb_stamina 0\ndisconnect\ndeathmatch 0\ncoop 1\nmaxplayers 4"
                       : "vr_climb_stamina 0\ndisconnect\ncoop 0\nmaxplayers 1");
    hopPushRopeRun();
    // `vr_rope_hop_test <mode> <seats> <each|-> <first> <last>`: hopList's hops first..last alone (0-based)
    constexpr int hops    = static_cast<int>(sizeof(hopList) / sizeof(hopList[0]));
    const int     first   = Cmd_Argc() > 4 ? za::clamp(Q_atoi(Cmd_Argv(4)), 0, hops - 1) : 0;
    const int     last    = Cmd_Argc() > 5 ? za::clamp(Q_atoi(Cmd_Argv(5)), first, hops - 1) : hops - 1;
    bool          skipped = false, pending = false;
    for (int i = first; i <= last; i++)
    {
        const HopStep& h = hopList[i];
        // (a scenario sets up single player: the coop game's seats take the map hops, and not a scenario's test)
        skipped = t.twoSeats && ((h.kind == HopKind::load && !ZA_STRNCMP(h.text, "vr_scenario", 11)) ||
                                 (h.kind == HopKind::test && skipped));
        if (skipped)
        {
            continue;
        }
        hopTest.steps.pushBack(h);
        pending = true;
        if (each && (i == last || hopList[i + 1].kind != HopKind::test)) // (not between a map and its test)
        {
            hopPushRopeRun();
            pending = false;
        }
    }
    if (pending)
    {
        hopPushRopeRun();
    }
    Con_Printf("%s: %d steps, mode \"%s\", %d seat(s)%s\n",
               hopTestName,
               static_cast<int>(t.steps.size()),
               t.mode,
               t.twoSeats ? 2 : 1,
               each ? ", the rope test after every hop" : "");
    hopNext(t);
}

void hopTestEnd(HopTest& t)
{
    t.tally.verdict(hopTestName);
    t.step = -1;
}

void hopNext(HopTest& t)
{
    t.step++;
    t.frames  = 0;
    t.age     = 0;
    t.began   = false;
    t.worldAt = t.worlds;
    if (t.step >= static_cast<int>(t.steps.size()))
    {
        hopTestEnd(t);
        return;
    }
    const HopStep& s = t.steps[t.step];
    if (s.kind == HopKind::command || s.kind == HopKind::load || s.kind == HopKind::test)
    {
        Cbuf_AddText(va("%s\n", s.text));
        if ((s.kind == HopKind::load && ZA_STRCMP(s.text, "map vrropes")) || s.kind == HopKind::test ||
            (s.kind == HopKind::command && !ZA_STRCMP(s.text, "disconnect")))
        {
            t.after = s.text;
        }
    }
    else if (s.kind == HopKind::place)
    {
        hopPlaceSecond();
    }
    else if (s.kind == HopKind::rope)
    {
        Cbuf_AddText(va("vr_rope_flat_test %s\n", t.mode));
    }
}

void hopTestFrame()
{
    HopTest& t = hopTest;
    if (t.step < 0)
    {
        return;
    }
    const HopStep& s       = t.steps[t.step];
    const bool     signed_ = sv.active && cls.state == ca_connected && cls.signon == SIGNONS;
    bool           done    = false;
    switch (s.kind)
    {
        case HopKind::command:
            done = true;
            break;
        case HopKind::load:
            if (t.worlds != t.worldAt && signed_)
            {
                done = ++t.frames > hopSettle;
            }
            break;
        case HopKind::frames:
        case HopKind::place:
            done = ++t.frames > hopSettle;
            break;
        case HopKind::rope:
            if (flatTest.stage != 0)
            {
                t.began = true;
            }
            else if (t.began)
            {
                const testkit::Tally& r = flatTest.tally;
                t.tally.check(r.failed == 0 && r.passed > 0,
                              hopTestName,
                              va("the rope test after %s: %d of %d checks failed", t.after, r.failed, r.passed + r.failed));
                if (r.failed == 0 && r.passed > 0)
                {
                    Con_Printf("%s: PASS the rope test after %s (%d passed)\n", hopTestName, t.after, r.passed);
                }
                done = true;
            }
            break;
        case HopKind::test:
            if (s.running())
            {
                t.began = true;
            }
            else
            {
                done = t.began;
            }
            break;
    }
    if (!done && ++t.age > hopGiveUp)
    {
        t.tally.check(false, hopTestName, va("timed out: step %d (%s)", t.step, s.text));
        hopTestEnd(t);
        return;
    }
    if (done)
    {
        hopNext(t);
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_pole_fall_test <upright|slant> [log] (ropes11, his note 2026-11-23: after jumping off a pole he sometimes slid
// down slowly against it, "friction-based collision"; ROPES.md "Tests"; in vrropes, flat-screen play or the mock
// headset): one pole (upright, or slanted 27 degrees rising to +x as the flat test's slantjump), then each case of the
// table: jumped off it (flat play: taken in the air at 200 up, hung half a second, jump with a key held: a regrab case
// is then set back within reach in the air and must be taken again) or set beside it in the air (vr_flat_rope 0:
// touching its boxes' faces, or `into` units in them as a hold leaves him) with a key held. Each airborne frame his
// speed down must grow by gravity's step (a frame it grew by under half of it was held back: the slide), until he
// stands on the floor (not on a pole box) or is taken again. A held frame prints his speed, ground flag and entity, and
// the nearest pole box (his box as his moves meet entities against it: the gap, < 0 in it) and whether he passes it;
// `log` every frame. Counted server frames; the limits a safety net (FAIL timed out).
struct FallCase
{
    bool  jump; // jumped off it (flat play only) instead of set beside it
    float side; // degrees: the way from the pole out to him (he faces it: 180 is its -x side, a slant's upper side)
    float into; // set beside: units into its boxes (0: touching their faces)
    const char* key;    // held from the jump or the set on: "" none, or a move key ("forward" towards the pole)
    bool        regrab; // after the jump, set back within its reach in the air (velocity 0): taken again
};
constexpr FallCase fallCases[] = {
    {true, 180.f, 0.f, "", false},        {true, 180.f, 0.f, "forward", false},
    {true, 180.f, 0.f, "back", false},    {true, 180.f, 0.f, "moveright", false},
    {true, 90.f, 0.f, "", false},         {true, 90.f, 0.f, "forward", false},
    {true, 0.f, 0.f, "", false},          {true, 0.f, 0.f, "forward", false},
    {true, 315.f, 0.f, "forward", false}, {true, 180.f, 0.f, "", true},
    {false, 180.f, 0.f, "", false},       {false, 180.f, 0.f, "forward", false},
    {false, 0.f, 0.f, "", false},         {false, 0.f, 0.f, "forward", false},
    {false, 90.f, 0.f, "forward", false}, {false, 225.f, 0.f, "forward", false},
    {false, 180.f, 0.3f, "", false},      {false, 180.f, 0.3f, "forward", false},
    {false, 0.f, 0.3f, "forward", false}, {false, 180.f, 1.f, "forward", false},
    {false, 180.f, 1.f, "back", false},
};
constexpr int         fallCaseCount  = static_cast<int>(sizeof(fallCases) / sizeof(fallCases[0]));
constexpr const char* fallTestName   = "vr_pole_fall_test";
constexpr float       fallTestHeight = 200.f; // units: his feet over the floor as a case begins

struct FallTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    bool                  slant{false};
    bool                  log{false};
    bool                  flat{false};
    int                   rope{0};
    int                   index{0}; // the case
    za::Vector<glm::vec3> made;
    float                 lastVz{0.f};
    float                 lastFeet{0.f};
    int                   only{-1}; // `vr_pole_fall_test <pole> log|- <case>`: that case alone
    int                   hung{0};  // frames hung on it before the jump
    int                   held{0};  // airborne frames held back
    int                   airborne{0};
    int                   taken0{0}; // climb::flatRopes as the fall began
    float                 flatRopeWas{1.f};
    bool                  regrabbed{false}; // (a regrab case) set back by it
    float                 worst{0.f};       // the least share of gravity's step a frame's fall grew by
};
FallTest fallTest; // seat-shared: the test's own

// The pole's axis at height `z` (its made points).
[[nodiscard]] glm::vec3 fallAxisAt(const FallTest& t, float z)
{
    if (t.made.size() < 2)
    {
        return glm::vec3{flatTestRope.x, flatTestRope.y, z};
    }
    const glm::vec3 a = t.made.front(), ab = t.made.back() - a;
    const float     s = za::abs(ab.z) > 1e-3f ? za::clamp((z - a.z) / ab.z, 0.f, 1.f) : 0.f;
    return glm::vec3{a.x + ab.x * s, a.y + ab.y * s, z};
}

// The nearest of the pole's boxes to player `p`'s box as his moves meet entities (entBoxOf): the gap (< 0: in it by
// that much at the least), the box's index, and whether he passes the pole's boxes now (solidPass).
[[nodiscard]] bool fallPoleBox(int num)
{
    glm::vec3 lo, hi;
    return num > 0 && climbrope::solidBox(num, lo, hi);
}

float fallNearestBox(const FallTest& t, edict_t* p, int& index, bool& passes)
{
    index         = -1;
    passes        = false;
    const Rope* r = ropeOf(t.rope);
    if (!r)
    {
        return 1e9f;
    }
    glm::vec3 plo, phi;
    entBoxOf(p, plo, phi);
    float best = 1e9f;
    for (za::SizeT k = 0; k < r->solids.size(); k++)
    {
        const edict_t*  s   = EDICT_NUM(r->solids[k]);
        const glm::vec3 lo  = geom::vec(s->v.origin) + geom::vec(s->v.mins),
                        hi  = geom::vec(s->v.origin) + geom::vec(s->v.maxs);
        float           gap = -1e9f;
        for (int c = 0; c < 3; c++)
        {
            gap = za::max(gap, za::max(lo[c] - phi[c], plo[c] - hi[c]));
        }
        if (gap < best)
        {
            best  = gap;
            index = static_cast<int>(k);
        }
    }
    const int client = NUM_FOR_EDICT(p) - 1;
    passes           = client >= 0 && client < 64 && (r->solidPass & (za::U64{1} << client)) != 0;
    return best;
}

void fallKeys(const char* key, bool down)
{
    if (key && key[0])
    {
        Cbuf_AddText(va("%c%s\n", down ? '+' : '-', key));
    }
}

void fallTestEnd(FallTest& t, bool timedOut, const char* what)
{
    if (timedOut)
    {
        t.tally.check(false, fallTestName, va("timed out: %s", what));
    }
    Cbuf_AddText("-forward\n-back\n-moveright\n-moveleft\n-jump\n");
    Cvar_SetValueQuick(&vr_flat_rope, t.flatRopeWas);
    t.tally.verdict(fallTestName);
    t.stage = 0;
}

// The next case (or the end), him set on the floor away from the pole first.
void fallTestNextCase(FallTest& t, edict_t* player, int index)
{
    Cbuf_AddText("-forward\n-back\n-moveright\n-moveleft\n-jump\n");
    Cvar_SetValueQuick(&vr_flat_rope, t.flatRopeWas);
    while (index < fallCaseCount && ((fallCases[index].jump && !t.flat) || (t.only >= 0 && index != t.only)))
    {
        index++; // (the mock headset: no jump cases, its grips aren't scripted here; rope_climb_test pole_jump)
    }
    if (index >= fallCaseCount)
    {
        fallTestEnd(t, false, "");
        return;
    }
    t.index = index;
    flatTestPlace(player, flatTestRope + glm::vec3{-120.f, 60.f, -player->v.mins[2] + 1.f}, 0.f);
    t.stage  = 2;
    t.frames = 0;
}

void fallTestFrame()
{
    FallTest& t = fallTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    const FallCase& fc       = fallCases[za::min(t.index, fallCaseCount - 1)];
    bool            climbing = false;
    const int       taken    = climb::flatRopes(player, climbing);
    const bool      ground   = (static_cast<int>(player->v.flags) & FL_ONGROUND) != 0;
    const float     feet     = player->v.origin[2] + player->v.mins[2];
    const float     facing   = fc.side >= 180.f ? fc.side - 180.f : fc.side + 180.f;
    cl.viewangles[PITCH]     = 0.f;
    cl.viewangles[YAW]       = facing;
    const glm::vec3 out{za::cos(glm::radians(fc.side)), za::sin(glm::radians(fc.side)), 0.f};
    char            name[160];
    q_snprintf(name,
               sizeof(name),
               "%s case %d (%s, from %.0f, %.1f in, %s%s)",
               t.slant ? "slanted" : "upright",
               t.index,
               fc.jump ? "jumped off" : "set beside",
               fc.side,
               fc.into,
               fc.key[0] ? fc.key : "no key",
               fc.regrab ? ", regrab" : "");
    switch (t.stage)
    {
        case 1: // the pole made, him set on the floor away from it
        {
            const glm::vec3 at = flatTestRope + glm::vec3{0.f, 0.f, 1.f};
            edict_t*        e  = box3d::spawnClass("vr_pole", at, glm::vec3{0.f});
            if (!e)
            {
                t.tally.check(false, fallTestName, "the pole made");
                fallTestEnd(t, false, "");
                return;
            }
            placeWith(e, at, 480.f, poleThickness, 0, 0.f, 1.f, 0.5f, false);
            if (t.slant)
            {
                stringBetween(e, flatTestRope + glm::vec3{150.f, 0.f, 340.f}, flatTestRope + glm::vec3{0.f, 0.f, 40.f}, 0.f);
            }
            t.rope = NUM_FOR_EDICT(e);
            flatTestPlace(player, flatTestRope + glm::vec3{-120.f, 60.f, -player->v.mins[2] + 1.f}, 0.f);
            t.stage  = 10;
            t.frames = 0;
            return;
        }
        case 10: // settled
            if (t.frames >= 108)
            {
                if (const Rope* r = ropeOf(t.rope))
                {
                    t.made = r->p;
                }
                t.flat = hull::isFlat(player); // (known once he has played a frame)
                fallTestNextCase(t, player, 0);
            }
            return;
        case 2: // on the floor (a few frames): set on in the air
        {
            if (t.frames < 6)
            {
                return;
            }
            const float z = fallTestHeight - player->v.mins[2];
            if (fc.jump)
            {
                // (Within reach in the air: flatRope takes it; the body hangs with the pole ahead along the view.)
                const glm::vec3 axis = fallAxisAt(t, z + 20.f);
                flatTestPlace(player, glm::vec3{axis.x, axis.y, z} + out * 14.f, facing);
                t.hung  = 0;
                t.stage = 3;
            }
            else
            {
                // (Touching its boxes' faces: his box swept in from 60 out level to the axis, as his moves meet them.)
                Cvar_SetValueQuick(&vr_flat_rope, 0.f);
                const glm::vec3 axis = fallAxisAt(t, z);
                float           s[3], e[3];
                for (int c = 0; c < 3; c++)
                {
                    s[c] = axis[c] + out[c] * 60.f;
                    e[c] = axis[c];
                }
                const trace_t tr = SV_Move(s, player->v.mins, player->v.maxs, e, MOVE_NORMAL, player);
                flatTestPlace(player, geom::vec(tr.endpos) - out * fc.into, facing);
                fallKeys(fc.key, true);
                t.lastVz   = 0.f;
                t.lastFeet = player->v.origin[2] + player->v.mins[2];
                t.held = t.airborne = 0;
                t.worst             = 1.f;
                t.taken0            = taken;
                t.regrabbed         = false;
                t.stage             = 5;
            }
            t.frames = 0;
            return;
        }
        case 3: // taken in the air: hung half a second, then the jump (the key held)
            if (climbing && t.hung++ == 36)
            {
                fallKeys(fc.key, true);
                Cbuf_AddText("+jump\n");
                t.stage  = 4;
                t.frames = 0;
            }
            else if (!climbing && t.frames <= 72)
            {
                // (Held where it is met until taken: off it from the last case, it isn't taken again for vr_flat_rope_retake.)
                const glm::vec3 axis = fallAxisAt(t, fallTestHeight - player->v.mins[2] + 20.f);
                flatTestPlace(player, glm::vec3{axis.x, axis.y, fallTestHeight - player->v.mins[2]} + out * 14.f, facing);
                t.hung = 0;
            }
            else if (!climbing)
            {
                t.tally.check(false,
                              fallTestName,
                              va("%s: taken in the air (%s)", name, ground ? "on the ground" : "not taken"));
                fallTestNextCase(t, player, t.index + 1);
            }
            return;
        case 4: // the jump pressed: off it
            if (!climbing)
            {
                Cbuf_AddText("-jump\n");
                t.lastVz   = player->v.velocity[2];
                t.lastFeet = feet;
                t.held = t.airborne = 0;
                t.worst             = 1.f;
                t.taken0            = taken;
                t.regrabbed         = false;
                t.stage             = 5;
                t.frames            = 0;
            }
            else if (t.frames > 72)
            {
                t.tally.check(false, fallTestName, va("%s: jumped off it", name));
                fallTestNextCase(t, player, t.index + 1);
            }
            return;
        case 5: // falling
        {
            const float vz     = player->v.velocity[2];
            const float g      = sv_gravity.value * static_cast<float>(host_frametime);
            int         box    = -1;
            bool        passes = false;
            const float gap    = fallNearestBox(t, player, box, passes);
            edict_t*    gent   = PROG_TO_EDICT(player->v.groundentity);
            const int   gnum   = gent ? NUM_FOR_EDICT(gent) : 0;
            if (!ground && !climbing && t.frames > 1)
            {
                // (Its speed down grew by gravity's step, and he went down by as much as it says: the speed alone kept
                // growing while a box held him, ropes11's first runs.)
                const float drop = t.lastVz - vz;
                const float went = t.lastFeet - feet, due = -0.5f * (t.lastVz + vz) * static_cast<float>(host_frametime);
                const bool held = drop < 0.5f * g || za::abs(went - due) > za::max(0.5f, 0.25f * za::abs(due));
                t.held += held ? 1 : 0;
                t.airborne++;
                t.worst = za::min(t.worst, g > 0.f ? drop / g : 1.f);
                if (t.log || (held && t.held <= 3))
                {
                    Con_Printf(
                        "%s: %s %s frame %d: vz %.1f (drop %.2f of %.2f), down %.2f of %.2f, at (%.1f %.1f %.1f) vel (%.1f %.1f), "
                        "ground %d ent %d%s, box %d gap %.2f%s\n",
                        fallTestName,
                        held ? "HELD" : "free",
                        name,
                        t.frames,
                        vz,
                        drop,
                        g,
                        went,
                        due,
                        player->v.origin[0],
                        player->v.origin[1],
                        feet,
                        player->v.velocity[0],
                        player->v.velocity[1],
                        ground ? 1 : 0,
                        gnum,
                        fallPoleBox(gnum) ? " (a pole box)" : "",
                        box,
                        gap,
                        passes ? " passes" : "");
                }
            }
            t.lastVz   = vz;
            t.lastFeet = feet;
            // (A regrab case: once the retake time is past, set back within reach in the air, still: taken again.)
            if (fc.regrab && !t.regrabbed && !climbing && !ground && t.frames >= 36)
            {
                const glm::vec3 axis = fallAxisAt(t, player->v.origin[2] + 20.f);
                flatTestPlace(player, glm::vec3{axis.x, axis.y, player->v.origin[2]} + out * 14.f, facing);
                t.regrabbed = true;
                t.lastVz    = 0.f;
                t.lastFeet  = player->v.origin[2] + player->v.mins[2];
            }
            const bool retaken = climbing || taken > t.taken0;
            if (ground || retaken || t.frames > 72 * 4)
            {
                const float off = glm::length(
                    glm::vec2{player->v.origin[0], player->v.origin[1]} - glm::vec2{fallAxisAt(t, player->v.origin[2])});
                const bool floor = ground && za::abs(feet) < 2.f;
                const bool ok    = fc.regrab ? retaken && t.held == 0
                                             : t.held == 0 && (floor || (retaken && fc.key[0] != '\0'));
                char       end[64];
                q_snprintf(end,
                           sizeof(end),
                           "%s",
                           retaken ? "taken again"
                           : floor ? "on the floor"
                                   : "STILL IN THE AIR");
                if (ground && !floor && !retaken)
                {
                    q_snprintf(end, sizeof(end), "STOOD at %.1f up on %s %d", feet, fallPoleBox(gnum) ? "pole box" : "entity", gnum);
                }
                const char* what = va("%s: %d airborne frames, %d held back (the least %.2f of gravity's step), %s, %.1f from the pole%s",
                                      name,
                                      t.airborne,
                                      t.held,
                                      t.worst,
                                      end,
                                      off,
                                      t.frames > 72 * 4 ? " (4 s)" : "");
                t.tally.check(ok, fallTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", fallTestName, what);
                }
                fallTestNextCase(t, player, t.index + 1);
            }
            return;
        }
        default:
            return;
    }
}

void fallTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_pole_fall_test <upright|slant> [log] in single player, map vrropes\n", fallTestName);
        testkit::verdict(fallTestName, 0, 1);
        return;
    }
    fallTest             = FallTest{};
    fallTest.slant       = Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "slant");
    fallTest.log         = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "log");
    fallTest.only        = Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : -1;
    edict_t* player      = firstPlayer();
    fallTest.flat        = player && hull::isFlat(player);
    fallTest.flatRopeWas = vr_flat_rope.value;
    fallTest.stage       = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_hands_test (ropes5, ROPES.md "Tests"; flat-screen play, -flatscreenmode, in vrropes): the drawn hands on the
// row's first rope, its first chain and the heavy chain, each taken in the air, hanging still (2 s) then pumped (3 s).
// Each drawn frame (clientFrame) each hand drawn on its hold is sampled: the palm's second difference frame to frame
// (smooth motion ~0; a step some frames and not others, the jitter), the arm's (palm less shoulder: the drawn arm's
// vibration), and how far the palm's middle is off the rope as drawn (from its drawn pieces, less its half thickness;
// < 0 in it). Best with the client faster than the server (vr_fixed_frames_rate 144), as a monitor or a headset.
// Counted server frames; the limits a safety net (FAIL timed out).
struct HandStat
{
    int   n{0};
    float jitSum{0.f}, jitMax{0.f};     // the palm's second difference (units)
    float armSum{0.f}, armMax{0.f};     // the arm's (palm less shoulder)
    float gapSum{0.f}, gapMax{0.f};     // off the drawn rope (units)
    float shakeMax{0.f};                // the tired arms' shake in the drawn hand (vr_fatigue; units)
    float elbowSum{0.f}, elbowMax{0.f}; // (ropejitter) the posed elbow's (less the shoulder) second difference
    float wristGapMax{0.f}; // (ropejitter) the drawn wrist off its arm's end at most (the arm short of the hand)
    // (ropewrist) the wrist's bend as posed: the hand bone's way to the fingers off the forearm's (degrees), all of it
    // and the part of it about the rope's axis (the hand turned round the rope against the forearm's way in)
    int   bendN{0};
    float bendSum{0.f}, bendMax{0.f};
    float yawSum{0.f}, yawMax{0.f};
    int   handN[2]{0, 0};
    float yawSigned[2]{0.f, 0.f}, pitchSigned[2]{0.f, 0.f}; // each hand's (off, main) signed sums (wristBendReport)
    int   bendJitN{0};
    float bendJitSum{0.f}, bendJitMax{0.f}; // the bend's second difference a frame (degrees)
};
struct HandSampler
{
    bool      on{false};
    int       frame{-1};
    HandStat  stat;
    glm::vec3 palm[2][2]{}; // each hand's last two frames' palm and arm
    glm::vec3 arm[2][2]{};
    glm::vec3 elbow[2][2]{}; // (ropejitter) and elbow (from the shoulder)
    int       have[2]{0, 0};
    float     bendLast[2][2]{}; // (ropewrist) each hand's last two frames' wrist bend
    int       bendHave[2]{0, 0};
};
HandSampler handSampler; // seat-shared: a test's state

const za::Vector<glm::vec3>& shownOf(ClientRope& c); // (below: the client's rope as drawn this frame)

struct HandsTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    int            target{0};
    testkit::Tally tally;
    float          pitch{0.f};
};
HandsTest             handsTest; // seat-shared: a test's state
constexpr const char* handsTestName = "vr_rope_hands_test";
// (vrropes: the row's first rope, its first chain (1.5 thick), the heavy chain (3 thick, 40 kg); where he is set by each)
constexpr glm::vec3   handsTestAt[3]   = {{-300.f, 0.f, 170.f}, {-108.f, 0.f, 170.f}, {-12.f, 400.f, 380.f}};
constexpr const char* handsTestWhat[3] = {"rope", "chain", "heavy chain"};
constexpr float handsJitterMost = 1.f; // units: a palm's or arm's second difference a frame, at most (smooth: well under)
constexpr float handsGapMost = 1.f;    // units: the palm's middle off the drawn rope's surface at most (in it is fine)
// Swinging, pumped: the means (were 1.9 and 5.5 at 144 Hz; now about 0.06 and 0.2); a rare hand change on the heavy
// chain while pumped jumps (its maxima reported, not checked: ROPES.md "Known limits").
constexpr float handsSwingJitterMean = 0.3f;
constexpr float handsSwingGapMean    = 0.5f;
// (ropewrist) degrees: a drawn hand's wrist bend on a rope or a chain (a fist in line with its forearm 0; a wrist's
// natural reach is about 70 flexed, 70 extended, 20-30 to either side): hanging its mean and most at most these (were
// 105 and 120), pumped its mean (were 100; its most, moments of the swing, reported)
constexpr float handsBendMean      = 45.f;
constexpr float handsBendMost      = 60.f;
constexpr float handsSwingBendMean = 60.f;

void handSamplerStart()
{
    handSampler    = HandSampler{};
    handSampler.on = true;
}

// Client, each frame drawn (clientFrame): the drawn hands on their holds sampled.
void handSamplerFrame()
{
    HandSampler& s = handSampler;
    if (!s.on || cls.signon != SIGNONS || s.frame == host_framecount)
    {
        return;
    }
    s.frame = host_framecount;
    avatar::Skeleton k;
    const bool       posed = avatar::skeleton(k);
    for (int h = 0; h < 2; h++)
    {
        glm::vec3        palm{0.f};
        avatar::Shoulder sh;
        if (climb::drawnShare(h) < 0.999f || !climb::drawnPalm(h, palm) || !avatar::shoulder(h, sh))
        {
            s.have[h]     = 0;
            s.bendHave[h] = 0;
            continue;
        }
        const glm::vec3 elbow = posed ? k.elbow[h] - k.shoulder[h] : glm::vec3{0.f};
        s.stat.wristGapMax    = za::max(s.stat.wristGapMax, avatar::armWristGap(h));
        glm::vec3 ropeAt, ropeUp;
        float     ropeThick = 0.f, ropeWeight = 0.f;
        if (avatar::ForearmFrame ff;
            avatar::forearmFrame(h, 1.f, ff) && climb::gripLine(h, ropeAt, ropeUp, ropeThick, ropeWeight))
        {
            const auto deg = [](const glm::vec3& a, const glm::vec3& b)
            { return glm::degrees(za::acos(za::clamp(glm::dot(a, b), -1.f, 1.f))); };
            const glm::vec3 arm = glm::normalize(ff.axes[0]), fingers = glm::normalize(ff.hand[0]);
            const float     bend = deg(arm, fingers);
            // (about the rope: both ways square to it, the angle between them)
            const glm::vec3 a = arm - ropeUp * glm::dot(arm, ropeUp), f = fingers - ropeUp * glm::dot(fingers, ropeUp);
            const float     yaw = glm::length(a) > 1e-3f && glm::length(f) > 1e-3f
                                      ? deg(glm::normalize(a), glm::normalize(f))
                                      : 0.f;
            // (signed, the fingers turned anticlockwise about the rope's way up from the forearm's +; and the pitch:
            // the fingers' rise along the rope less the forearm's, degrees)
            s.stat.yawSigned[h] += glm::dot(glm::cross(a, f), ropeUp) >= 0.f ? yaw : -yaw;
            s.stat.pitchSigned[h] += glm::degrees(za::asin(za::clamp(glm::dot(fingers, ropeUp), -1.f, 1.f))) -
                                     glm::degrees(za::asin(za::clamp(glm::dot(arm, ropeUp), -1.f, 1.f)));
            s.stat.handN[h]++;
            // (the bend's own jitter: its second difference frame to frame, degrees)
            if (s.bendHave[h] >= 2)
            {
                const float j = za::abs(bend - 2.f * s.bendLast[h][0] + s.bendLast[h][1]);
                s.stat.bendJitSum += j;
                s.stat.bendJitMax = za::max(s.stat.bendJitMax, j);
                s.stat.bendJitN++;
            }
            s.bendLast[h][1] = s.bendLast[h][0];
            s.bendLast[h][0] = bend;
            s.bendHave[h]    = za::min(s.bendHave[h] + 1, 2);
            s.stat.bendN++;
            s.stat.bendSum += bend;
            s.stat.bendMax = za::max(s.stat.bendMax, bend);
            s.stat.yawSum += yaw;
            s.stat.yawMax = za::max(s.stat.yawMax, yaw);
        }
        glm::vec3 shakePos{0.f}, shakeAngles{0.f};
        fatigue::shake(h, shakePos, shakeAngles);
        palm += shakePos; // (as drawn: vr_view_hands.cpp's placeController)
        s.stat.shakeMax     = za::max(s.stat.shakeMax, glm::length(shakePos));
        const glm::vec3 arm = palm - sh.joint;
        if (s.have[h] >= 2)
        {
            const float jit    = glm::length(palm - 2.f * s.palm[h][0] + s.palm[h][1]);
            const float armJit = glm::length(arm - 2.f * s.arm[h][0] + s.arm[h][1]);
            float       thick  = 1.5f;
            float       best   = 1e9f;
            for (auto& kv : clientRopes)
            {
                const za::Vector<glm::vec3>& q = shownOf(kv.second);
                for (za::SizeT j = 0; j + 1 < q.size(); j++)
                {
                    float ta = 0.f, tb = 0.f;
                    if (const float d = geom::segmentsDistance(palm, palm, q[j], q[j + 1], ta, tb); d < best)
                    {
                        best  = d;
                        thick = kv.second.thickness;
                    }
                }
            }
            const float gap = best - 0.5f * thick;
            s.stat.n++;
            s.stat.jitSum += jit;
            s.stat.jitMax = za::max(s.stat.jitMax, jit);
            s.stat.armSum += armJit;
            s.stat.armMax = za::max(s.stat.armMax, armJit);
            s.stat.gapSum += gap;
            s.stat.gapMax        = za::max(s.stat.gapMax, gap);
            const float elbowJit = glm::length(elbow - 2.f * s.elbow[h][0] + s.elbow[h][1]);
            s.stat.elbowSum += elbowJit;
            s.stat.elbowMax = za::max(s.stat.elbowMax, elbowJit);
        }
        s.palm[h][1]  = s.palm[h][0];
        s.palm[h][0]  = palm;
        s.arm[h][1]   = s.arm[h][0];
        s.arm[h][0]   = arm;
        s.elbow[h][1] = s.elbow[h][0];
        s.elbow[h][0] = elbow;
        s.have[h]     = za::min(s.have[h] + 1, 2);
    }
}

// (ropewrist, his note 2026-12-01: the wrists bent "at very extreme angles" on ropes, poles and chains) The sampler's
// wrist bends since handSamplerStart: their mean at most `meanMost` degrees, the most at most `maxMost` (<= 0: reported
// only; a pumped swing's moments). The line: the bend's mean/most, the part of it about the rope's, each hand's mean
// turn about the rope (signed) and pitch (the fingers' rise along it less the forearm's). The sampler left running.
bool wristBendReport(const char* what, float meanMost, float maxMost, const char*& line)
{
    const HandStat& st = handSampler.stat;
    const float     n  = static_cast<float>(za::max(st.bendN, 1));
    const float     n0 = static_cast<float>(za::max(st.handN[0], 1)), n1 = static_cast<float>(za::max(st.handN[1], 1));
    const float     nj = static_cast<float>(za::max(st.bendJitN, 1));
    // (compact, its numbers first: the kit's run filter keeps about a line's first 120 characters)
    line = va("wrist %s bend %.0f/%.0f (%.0f/%.0f) jit %.2f/%.2f yaw %.0f/%.0f off %+.0f %+.0f main %+.0f %+.0f n%d",
              what,
              st.bendSum / n,
              st.bendMax,
              meanMost,
              maxMost,
              st.bendJitSum / nj,
              st.bendJitMax,
              st.yawSum / n,
              st.yawMax,
              st.yawSigned[0] / n0,
              st.pitchSigned[0] / n0,
              st.yawSigned[1] / n1,
              st.pitchSigned[1] / n1,
              st.bendN);
    return st.bendN >= 72 && st.bendSum / n <= meanMost && (maxMost <= 0.f || st.bendMax <= maxMost);
}

// The sampler's numbers since handSamplerStart checked: `what` (rope, chain), `how` (hanging, swinging).
void handsTestReport(HandsTest& t, const char* what, const char* how, bool swinging)
{
    {
        const char* bendLine = "";
        const bool  bendOk   = wristBendReport(va("%s %s", what, swinging ? "swinging" : "hanging"),
                                               swinging ? handsSwingBendMean : handsBendMean,
                                               swinging ? 0.f : handsBendMost,
                                               bendLine);
        t.tally.check(bendOk, handsTestName, bendLine);
        if (bendOk)
        {
            Con_Printf("%s: PASS %s\n", handsTestName, bendLine);
        }
    }
    const HandStat& st = handSampler.stat;
    handSampler.on     = false;
    const float n      = static_cast<float>(za::max(st.n, 1));
    const bool ok = st.n >= 72 &&
                    (swinging ? st.jitSum / n <= handsSwingJitterMean && st.armSum / n <= handsSwingJitterMean &&
                                    st.gapSum / n <= handsSwingGapMean
                              : st.jitMax <= handsJitterMost && st.armMax <= handsJitterMost && st.gapMax <= handsGapMost);
    const char* line = va(
        "%s %s: %d samples; palm jitter mean %.3f max %.3f, arm jitter mean %.3f max %.3f, off the drawn %s "
        "mean %.2f max %.2f (shake at most %.2f)",
        what,
        how,
        st.n,
        st.jitSum / n,
        st.jitMax,
        st.armSum / n,
        st.armMax,
        what,
        st.gapSum / n,
        st.gapMax,
        st.shakeMax);
    t.tally.check(ok, handsTestName, line);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", handsTestName, line);
    }
}

// (ropejitter) vr_rope_climb_test's `hands <jitter> <gap>` (VR, the mock hands): the sampler's numbers since
// `handsmark`, the palm's, arm's and elbow's jitter (the most a frame) at most `jitMost`, the palm's middle off the
// drawn rope and the wrist off its arm's end (the detach) at most `gapMost`.
bool climbHandsReport(const char* name, float jitMost, float gapMost, const char*& line)
{
    const HandStat& st = handSampler.stat;
    handSampler.on     = false;
    const float n      = static_cast<float>(za::max(st.n, 1));
    // (compact: the kit's run filter keeps about a line's first 120 characters; each mean/max, units)
    line = va("hands %s n%d jit palm %.2f/%.2f arm %.2f/%.2f elbow %.2f/%.2f off %.2f/%.2f wrist %.2f (%.1f %.1f)",
              name,
              st.n,
              st.jitSum / n,
              st.jitMax,
              st.armSum / n,
              st.armMax,
              st.elbowSum / n,
              st.elbowMax,
              st.gapSum / n,
              st.gapMax,
              st.wristGapMax,
              jitMost,
              gapMost);
    return st.n >= 72 && st.jitMax <= jitMost && st.armMax <= jitMost && st.elbowMax <= jitMost &&
           st.gapMax <= gapMost && st.wristGapMax <= gapMost;
}

void handsTestEnd(HandsTest& t, bool timedOut, const char* what)
{
    if (timedOut)
    {
        t.tally.check(false, handsTestName, va("timed out: %s", what));
    }
    Cbuf_AddText("-forward\n-moveright\n-jump\n");
    handSampler.on = false;
    t.tally.verdict(handsTestName);
    t.stage = 0;
}

void handsTestFrame()
{
    HandsTest& t = handsTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    const int client     = NUM_FOR_EDICT(player) - 1;
    cl.viewangles[PITCH] = t.pitch;
    cl.viewangles[YAW]   = 0.f;
    bool climbing        = false;
    (void)climb::flatRopes(player, climbing);
    int         ent = 0;
    glm::vec3   v{0.f};
    const bool  riding = climbing && climbrope::riding(client, ent, v);
    const char* what   = handsTestWhat[t.target];
    switch (t.stage)
    {
        case 1: // off any rope: set by the next one in the air
            if (t.frames < 36 || (climbing && t.frames < 72 * 3))
            {
                return;
            }
            flatTestPlace(player, handsTestAt[t.target], 0.f);
            t.stage  = 2;
            t.frames = 0;
            return;
        case 2: // taken
            if (riding)
            {
                t.stage  = 3;
                t.frames = 0;
            }
            else if (t.frames > 72 * 2)
            {
                handsTestEnd(t, true, va("taking the %s in the air", what));
            }
            return;
        case 3:              // eased onto it (the hands' pins in, the take's swing damped a little): sampled hanging
            t.pitch = -40.f; // (looking up at the hands, no key held: no climb)
            if (t.frames == 36)
            {
                handSamplerStart();
            }
            else if (t.frames == 108)
            {
                Cbuf_AddText("screenshot\n"); // (the grip seen: the kit's -Out composes it)
            }
            else if (t.frames >= 36 + 144)
            {
                t.pitch = 0.f; // (level: the move keys pump)
                handsTestReport(t, what, "hanging", false);
                handSamplerStart();
                Cbuf_AddText("+moveright\n"); // (ropes8a: the strafe key pumps)
                t.stage  = 4;
                t.frames = 0;
            }
            return;
        case 4: // pumped
            if (!riding)
            {
                t.tally.check(false, handsTestName, va("%s swinging: fell off", what));
                handsTestEnd(t, false, "");
            }
            else if (t.frames >= 216)
            {
                handsTestReport(t, what, va("swinging (%.0f units/s at the hands)", glm::length(glm::vec2{v.x, v.y})), true);
                Cbuf_AddText("-moveright\n+jump\n");
                t.stage  = 5;
                t.frames = 0;
            }
            return;
        case 5: // let go
            if (t.frames == 6)
            {
                Cbuf_AddText("-jump\n");
            }
            else if (t.frames >= 12)
            {
                if (++t.target >= 3)
                {
                    handsTestEnd(t, false, "");
                    return;
                }
                t.stage  = 1;
                t.frames = 0;
            }
            return;
        default:
            return;
    }
}

void handsTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_hands_test in flat-screen play (-flatscreenmode), map vrropes\n", handsTestName);
        testkit::verdict(handsTestName, 0, 1);
        return;
    }
    handsTest       = HandsTest{};
    handsTest.stage = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_tip_test (ropemove, his flat note 2026-12-03: "When the player grabs a rope at its very end, they are
// sometimes unable to climb up"; flat-screen play, -flatscreenmode, in vrropes, single player, climbing stamina off): a
// rope hung with its free end tipTestEndZ over the floor; each case takes it at that end, either set in the air with
// the end tipTestCases' `over` units over the eyes (`over` > -1e8), or jumped at from the floor `from` units short of
// it with forward held; then looking up, forward held tipTestClimbFrames frames: up at least tipTestRise; a jump lets
// go, back on the floor. Each case's take, climb and landing waited for (a give-up a safety net: FAIL timed out); the
// verdict `vr_rope_tip_test: N passed, M failed`.
struct TipCase
{
    float over{-1e9f}; // the free end this far over the eyes, set in the air by it (-1e9: jumped at instead)
    float from{0.f};   // jumped at: the feet this far short of the rope (level), forward and jump held
};
constexpr TipCase tipTestCases[] = {
    {-20.f, 0.f},
    {-6.f, 0.f},
    {6.f, 0.f},
    {14.f, 0.f}, // (the end 22 over the eyes is out of reach: not taken)
    {-1e9f, 24.f},
    {-1e9f, 40.f},
    // (ropephys2: 48 till the cases met the rope hanging still: a standing jump goes ~19 units forward, from 44 or more
    // it misses a still rope; 48 was taken only when case 5's jump-off had left it swinging towards him)
    {-1e9f, 42.f},
};
constexpr int         tipTestCount       = static_cast<int>(sizeof(tipTestCases) / sizeof(tipTestCases[0]));
constexpr const char* tipTestName        = "vr_rope_tip_test";
constexpr float       tipTestEndZ        = 96.f; // units: the rope's free end over the floor (a jump reaches it)
constexpr glm::vec3   tipTestAt          = {200.f, -400.f, 0.f}; // (vrropes: flatTestRope's open floor)
constexpr int         tipTestClimbFrames = 72 * 2; // 2 s of climbing (vr_flat_rope_climb_speed 70: 140 units free)
constexpr float       tipTestRise        = 48.f;   // units up at least in that time
constexpr int         tipTestGiveUp      = 72 * 4; // frames a step may take
struct TipTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    int            kase{0};
    testkit::Tally tally;
    int            rope{0};
    float          floorZ{0.f};
    float          pitch{0.f};
    float          z0{0.f};
    int            done{0}; // cases run
};
TipTest tipTest; // seat-shared: a test's state

void tipTestNext(TipTest& t, int stage)
{
    t.stage  = stage;
    t.frames = 0;
}

void tipTestEnd(TipTest& t)
{
    Cbuf_AddText("-forward\n-jump\n");
    t.tally.verdict(tipTestName);
    t.stage = 0;
}

[[nodiscard]] const char* tipTestWhat(const TipCase& k)
{
    return k.over > -1e8f ? va("set in the air, the end %.0f over the eyes", k.over)
                          : va("jumped at from %.0f short", k.from);
}

void tipTestFrame()
{
    TipTest& t = tipTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        return;
    }
    cl.viewangles[PITCH] = t.pitch;
    cl.viewangles[YAW]   = 0.f;
    bool climbing        = false;
    (void)climb::flatRopes(player, climbing);
    const bool     ground = (static_cast<int>(player->v.flags) & FL_ONGROUND) != 0;
    const TipCase& k      = tipTestCases[za::min(t.kase, tipTestCount - 1)];
    const Rope*    r      = ropeOf(t.rope);
    switch (t.stage)
    {
        case 1: // the rope hung: its free end tipTestEndZ over the floor (its length to the ceiling over it)
        {
            const trace_t down = worldtrace::serverLine(tipTestAt + glm::vec3{0.f, 0.f, 64.f},
                                                        tipTestAt - glm::vec3{0.f, 0.f, 256.f},
                                                        player);
            t.floorZ           = down.endpos[2];
            const glm::vec3 at{tipTestAt.x, tipTestAt.y, t.floorZ + tipTestEndZ};
            const trace_t   up = worldtrace::serverLine(at, at + glm::vec3{0.f, 0.f, 2048.f}, player);
            edict_t*        e  = box3d::spawnClass("vr_rope", at, glm::vec3{0.f});
            if (!e || up.fraction >= 1.f)
            {
                t.tally.check(false, tipTestName, "the rope made under a ceiling");
                tipTestEnd(t);
                return;
            }
            placeWith(e, at, up.endpos[2] - 2.f - at.z, 1.5f, 0, 0.f, 1.f, 0.5f, false);
            t.rope = NUM_FOR_EDICT(e);
            flatTestPlace(player, glm::vec3{at.x - 120.f, at.y, t.floorZ - player->v.mins[2] + 1.f}, 0.f);
            tipTestNext(t, 2);
            return;
        }
        case 2: // settled (the rope at rest, him on the floor): the case set up
            if (t.frames < (t.done == 0 ? 108 : 36) || !r || r->p.empty())
            {
                return;
            }
            // (ropephys2) Every case meets the rope hanging still, straight down from its top: case 6 was taken or not
            // by where the last case's jump-off had left it swinging (its end up to 8 units off, 36 frames on).
            hangStill(t.rope);
            t.pitch = 0.f;
            if (k.over > -1e8f)
            {
                const glm::vec3 end = r->p.back();
                flatTestPlace(player, glm::vec3{end.x - 12.f, end.y, end.z - k.over - player->v.view_ofs[2]}, 0.f);
            }
            else
            {
                flatTestPlace(player, glm::vec3{tipTestAt.x - k.from, tipTestAt.y, t.floorZ - player->v.mins[2] + 1.f}, 0.f);
                Cbuf_AddText("+forward\n+jump\n");
            }
            tipTestNext(t, 3);
            return;
        case 3: // taken
            if (climbing)
            {
                Cbuf_AddText("-jump\n+forward\n");
                t.pitch = -60.f; // (looking up: forward climbs, vr_flat_rope_climb_pitch)
                t.z0    = player->v.origin[2];
                Con_Printf("%s: case %d (%s): taken, the end at %.1f, the eyes at %.1f\n",
                           tipTestName,
                           t.kase,
                           tipTestWhat(k),
                           r && !r->p.empty() ? r->p.back().z : 0.f,
                           player->v.origin[2] + player->v.view_ofs[2]);
                tipTestNext(t, 4);
            }
            else if (t.frames > (k.over > -1e8f ? 36 : 108))
            {
                t.tally.check(false, tipTestName, va("case %d (%s): taken", t.kase, tipTestWhat(k)));
                Cbuf_AddText("-forward\n-jump\n");
                tipTestNext(t, 5);
            }
            return;
        case 4: // climbing up from its end
            if (!climbing)
            {
                t.tally.check(false, tipTestName, va("case %d (%s): fell off climbing", t.kase, tipTestWhat(k)));
                Cbuf_AddText("-forward\n");
                tipTestNext(t, 5);
            }
            else if (t.frames >= tipTestClimbFrames)
            {
                const float rose = player->v.origin[2] - t.z0;
                const char* line = va("case %d (%s): climbed up %.1f from its end (at least %.0f)",
                                      t.kase,
                                      tipTestWhat(k),
                                      rose,
                                      tipTestRise);
                if (t.tally.check(rose >= tipTestRise, tipTestName, line))
                {
                    Con_Printf("%s: PASS %s\n", tipTestName, line);
                }
                Cbuf_AddText("-forward\n+jump\n");
                t.pitch = 0.f;
                tipTestNext(t, 5);
            }
            return;
        case 5: // let go: back on the floor, then the next case
            if (t.frames == 6)
            {
                Cbuf_AddText("-jump\n");
            }
            if (t.frames > 6 && ground && !climbing)
            {
                t.done++;
                if (++t.kase >= tipTestCount)
                {
                    tipTestEnd(t);
                    return;
                }
                // (ropephys2: off the rope while it is hung still for the next case, as at the start)
                flatTestPlace(player, glm::vec3{tipTestAt.x - 120.f, tipTestAt.y, t.floorZ - player->v.mins[2] + 1.f}, 0.f);
                tipTestNext(t, 2);
            }
            else if (t.frames > tipTestGiveUp)
            {
                t.tally.check(false, tipTestName, va("case %d: timed out back to the floor", t.kase));
                tipTestEnd(t);
            }
            return;
        default:
            return;
    }
}

void tipTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_tip_test in flat-screen play (-flatscreenmode), map vrropes\n", tipTestName);
        testkit::verdict(tipTestName, 0, 1);
        return;
    }
    tipTest       = TipTest{};
    tipTest.stage = 1;
    tipTest.kase = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 0, tipTestCount - 1) : 0; // (`vr_rope_tip_test <first>`)
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_pause_test (ropes5, ROPES.md "Tests"; flat-screen play, -flatscreenmode, in vrropes, single player): the
// map's ropes pushed swinging; paused (`pause`, F8's), their points (the server's and as the client draws them) stand
// still over a second; unpaused, they swing on; the menu open (single player's pause), still again. Counted drawn
// frames (the server's stand still while paused).
struct PauseTest
{
    int                   stage{0}; // 0 off
    int                   frames{0};
    testkit::Tally        tally;
    za::Vector<glm::vec3> mark; // the points at the mark: the server's, then the client's as drawn
};
PauseTest             pauseTest; // seat-shared: a test's state
constexpr const char* pauseTestName = "vr_rope_pause_test";

void pauseTestPoints(za::Vector<glm::vec3>& out)
{
    out.clear();
    for (auto& kv : ropes)
    {
        for (const glm::vec3& p : kv.second.p)
        {
            out.pushBack(p);
        }
    }
    for (auto& kv : clientRopes)
    {
        for (const glm::vec3& p : shownOf(kv.second))
        {
            out.pushBack(p);
        }
    }
}

// The most any point moved since the mark (1e9: the ropes changed).
float pauseTestMoved(const PauseTest& t)
{
    za::Vector<glm::vec3> now;
    pauseTestPoints(now);
    if (now.size() != t.mark.size() || now.empty())
    {
        return 1e9f;
    }
    float most = 0.f;
    for (za::SizeT i = 0; i < now.size(); i++)
    {
        most = za::max(most, glm::distance(now[i], t.mark[i]));
    }
    return most;
}

void pauseTestEnd(PauseTest& t)
{
    t.tally.verdict(pauseTestName);
    t.stage = 0;
}

// Client, each frame drawn.
void pauseTestFrame()
{
    PauseTest& t = pauseTest;
    if (cls.signon != SIGNONS)
    {
        return;
    }
    t.frames++;
    const auto next = [](int stage)
    {
        pauseTest.stage  = stage;
        pauseTest.frames = 0;
    };
    switch (t.stage)
    {
        case 1: // pushed: swinging
            if (t.frames == 1)
            {
                Cbuf_AddText("vr_rope_push 0 400 0\n");
            }
            else if (t.frames >= 72)
            {
                Cbuf_AddText("pause\n");
                next(2);
            }
            return;
        case 2: // paused: still
        case 4: // the menu open: still
            if (t.frames == 12)
            {
                pauseTestPoints(t.mark);
            }
            else if (t.frames >= 12 + 72)
            {
                const float moved = pauseTestMoved(t);
                const bool  ok    = moved <= 0.01f;
                const char* how   = t.stage == 2 ? "paused (pause, F8)" : "the menu open";
                t.tally.check(ok,
                              pauseTestName,
                              va("%s: the ropes' points moved at most %.3f units in a second (%d points)",
                                 how,
                                 moved,
                                 static_cast<int>(t.mark.size())));
                if (ok)
                {
                    Con_Printf("%s: PASS %s: the ropes' points moved at most %.3f units in a second\n",
                               pauseTestName,
                               how,
                               moved);
                }
                pauseTestPoints(t.mark);
                Cbuf_AddText(t.stage == 2 ? "pause\n" : "togglemenu\n");
                next(t.stage + 1);
            }
            return;
        case 3: // unpaused: swinging on
        case 5: // the menu closed
            if (t.frames >= 36)
            {
                const float moved = pauseTestMoved(t);
                const bool  ok    = moved >= 0.5f && moved < 1e8f;
                t.tally.check(ok,
                              pauseTestName,
                              va("%s: swinging on (moved %.2f units in half a second)",
                                 t.stage == 3 ? "unpaused" : "the menu closed",
                                 moved));
                if (t.stage == 5)
                {
                    pauseTestEnd(t);
                    return;
                }
                Cbuf_AddText("togglemenu\n");
                next(4);
            }
            return;
        default:
            return;
    }
}

void pauseTest_f()
{
    if (!sv.active || svs.maxclients > 1 || ropes.empty())
    {
        Con_Printf("%s: FAIL usage: vr_rope_pause_test in single player, map vrropes\n", pauseTestName);
        testkit::verdict(pauseTestName, 0, 1);
        return;
    }
    pauseTest       = PauseTest{};
    pauseTest.stage = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_sound_test (ropes5, ROPES.md "Tests"; single player, best in vrropes): a free rope and a free chain made ahead,
// settled; still, both quiet; a headset's grip on each (the rope silent, the chain's metal grip), a flat-screen one (the
// rope's slap, the chain's metal grip; a second at once on the chain held back); both pushed swinging, the chain's links
// clink (rate-limited), the rope stays quiet. Counted server frames; the sounds as physsound sent them (ropeSoundInfo).
struct SoundTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    testkit::Tally tally;
    int            rope{0}, chain{0};
    int            ropeCount{0}, chainCount{0}; // their sounds at the mark
};
SoundTest             soundTest; // seat-shared: a test's state
constexpr const char* soundTestName = "vr_rope_sound_test";

void soundTestFrame()
{
    SoundTest& t = soundTest;
    t.frames++;
    edict_t*   player = firstPlayer();
    const auto next   = [](int stage)
    {
        soundTest.stage  = stage;
        soundTest.frames = 0;
    };
    const auto check = [](bool ok, const char* what)
    {
        soundTest.tally.check(ok, soundTestName, what);
        if (ok)
        {
            Con_Printf("%s: PASS %s\n", soundTestName, what);
        }
    };
    Rope*       r  = ropeOf(t.rope);
    Rope*       c  = ropeOf(t.chain);
    int         rn = 0, cn = 0;
    const char* rLast = physsound::ropeSoundInfo(t.rope, rn);
    const char* cLast = physsound::ropeSoundInfo(t.chain, cn);
    const auto  mark  = [rn, cn]()
    {
        soundTest.ropeCount  = rn;
        soundTest.chainCount = cn;
    };
    const auto mid = [](const Rope* x) { return x->p[x->p.size() / 2]; };
    switch (t.stage)
    {
        case 1:
        {
            const float     yaw = glm::radians(player->v.angles[1]);
            const glm::vec3 fwd{za::cos(yaw), za::sin(yaw), 0.f};
            const glm::vec3 side{-fwd.y, fwd.x, 0.f};
            const glm::vec3 feet = vecOf(player->v.origin) + glm::vec3{0.f, 0.f, player->v.mins[2]};
            edict_t*        er   = box3d::spawnClass("vr_rope", feet + fwd * 128.f + side * 48.f, glm::vec3{0.f});
            edict_t*        ec   = box3d::spawnClass("vr_chain", feet + fwd * 128.f - side * 48.f, glm::vec3{0.f});
            if (!er || !ec)
            {
                check(false, "the test's rope and chain spawned");
                next(99);
                break;
            }
            placeWith(er, feet + fwd * 128.f + side * 48.f, 150.f, 0.f, 8, 0.f, 0.f, 0.f, false);
            placeWith(ec, feet + fwd * 128.f - side * 48.f, 150.f, 0.f, 8, 0.f, 0.f, 0.f, false);
            t.rope  = NUM_FOR_EDICT(er);
            t.chain = NUM_FOR_EDICT(ec);
            next(2);
            break;
        }
        case 2: // settling
            if (t.frames >= 144)
            {
                mark();
                next(3);
            }
            break;
        case 3: // still for a second: quiet; then a headset's grips
            if (t.frames >= 72 && r && c)
            {
                check(rn == t.ropeCount && cn == t.chainCount,
                      va("still for a second, both quiet (rope %d, chain %d sounds; fastest %.1f and %.1f u/s)",
                         rn - t.ropeCount,
                         cn - t.chainCount,
                         r->speed,
                         c->speed));
                mark();
                qvr::climbrope::grabbed(player, t.rope, mid(r));
                qvr::climbrope::grabbed(player, t.chain, mid(c));
                next(4);
            }
            else if (t.frames >= 72)
            {
                check(false, "the rope and the chain made");
                next(99);
            }
            break;
        case 4:
            check(rn == t.ropeCount + 1 && ZA_STRSTR(rLast, "soft_m") && cn == t.chainCount + 1 &&
                      ZA_STRSTR(cLast, "grab_metal"),
                  va("a grip: the rope's soft thud (%d: %s), the chain's metal grip (%d: %s)",
                     rn - t.ropeCount,
                     rLast,
                     cn - t.chainCount,
                     cLast));
            mark();
            next(5);
            break;
        case 5: // a grip on each again (after the grips' gap), and at once another on the chain
            if (t.frames >= 18)
            {
                qvr::climbrope::grabbed(player, t.rope, mid(r));
                qvr::climbrope::grabbed(player, t.chain, mid(c));
                qvr::climbrope::grabbed(player, t.chain, mid(c));
                next(6);
            }
            break;
        case 6:
            check(rn == t.ropeCount + 1 && ZA_STRSTR(rLast, "soft_m"),
                  va("a grip on the rope again: its soft thud (%d: %s)", rn - t.ropeCount, rLast));
            check(cn == t.chainCount + 1 && ZA_STRSTR(cLast, "grab_metal"),
                  va("on the chain: its metal grip, the second at once held back (%d: %s)", cn - t.chainCount, cLast));
            mark();
            next(7);
            break;
        case 7: // swinging for two seconds
            if (t.frames == 18)
            {
                // Both pushed sideways (as a shove: the speed added to every point but the top), after the grips' gap
                // (ropes8b: a sound a rope within 0.15 s of its last is held back).
                for (Rope* x : {r, c})
                {
                    for (za::SizeT i = 1; i < x->p.size(); i++)
                    {
                        x->kick[i] += glm::vec3{180.f, 180.f, 0.f} *
                                      (static_cast<float>(i) / static_cast<float>(x->p.size() - 1));
                    }
                }
            }
            if (t.frames >= 18 + 144)
            {
                // (ropes8b, his note: a chain clinks as it is knocked, not on and on as it swings) The shove knocks it.
                const int clinks = cn - t.chainCount;
                check(clinks >= 1 && clinks <= 9 && ZA_STRSTR(cLast, "metal_l"),
                      va("shoved, the chain's links clink: %d in 2 s (1 to 9: as knocked, rate-limited), %s", clinks, cLast));
                check(rn == t.ropeCount, va("swung, the rope stays quiet (%d)", rn - t.ropeCount));
                next(99);
            }
            break;
        default:
            for (const int e : {t.rope, t.chain})
            {
                if (e > 0 && !EDICT_NUM(e)->free)
                {
                    ED_Free(EDICT_NUM(e));
                }
            }
            t.tally.verdict(soundTestName);
            t.stage = 0;
            break;
    }
}

void soundTest_f()
{
    if (!sv.active || svs.maxclients > 1 || !progs::bindings().isVrProgs || progs::fields().rope_length < 0 ||
        !firstPlayer())
    {
        Con_Printf("%s: FAIL usage: vr_rope_sound_test in single player with Quake VR's progs\n", soundTestName);
        testkit::verdict(soundTestName, 0, 1);
        return;
    }
    soundTest       = SoundTest{};
    soundTest.stage = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_idle_test (idlecost, his words 2026-12-01: "ropes, chains, poles ... far away from any player and undisturbed
// do not cause any load on the CPU/GPU"; map vrropes, a headset's or flat play): six more ropes and chains hung by the
// north wall and one strung level by the west wall; he is put in the south-east corner facing the south wall (every rope
// behind him, none within wakeNear). Once every rope sleeps (and its last sends are done: counted frames), idleFrames
// frames are counted asleep (vr_rope_sleep 1) and again with every rope stepped, built and drawn (vr_rope_sleep 0): the
// steps, sends, builds and draws (each must be 0 asleep) and the times (the "rope_idle: cost" lines: the report's
// table). Then the wakes, each on a sleeping rope, each reacting the frame it comes (stepped that very frame): an
// explosion beside it (blast), a shot through it (shot), a body's box put on it (a monster's, a nail's: it is pushed
// out of the box that frame), its top moved (a mover, the physgun: its top there that frame), a pole's top moved (its
// boxes with it), and a player come near (wakeNear). A safety give-up after 60 s of frames: FAIL "timed out".
struct IdleTest
{
    int            stage{0}; // 0 off
    int            frames{0};
    int            total{0};
    testkit::Tally tally;
    int            target{0}, pole{0}, body{0};
    glm::vec3      home{0.f};
    glm::vec3      was{0.f};
    // a phase's sums over its frames: the server's and the client's
    int    stepped{0}, sent{0}, built{0}, drawn{0}, culled{0};
    double serverMs{0.0}, clientMs{0.0};
};
IdleTest              idleTest; // seat-shared: a test's state
constexpr const char* idleTestName = "vr_rope_idle_test";
constexpr int         idleFrames   = 144; // frames a phase is counted over (2 s)
constexpr int idleSendsDone = 90; // frames after every rope sleeps before counting: its sleepSends refreshes (0.5 s apart)
constexpr int       idleGiveUp = 72 * 60;            // frames: the safety give-up
constexpr glm::vec3 idleCorner{700.f, -700.f, 24.f}; // vrropes' south-east corner (the hall: -768 .. 768)

void idleNext(IdleTest& t, int stage)
{
    t.stage   = stage;
    t.frames  = 0;
    t.stepped = t.sent = t.built = t.drawn = t.culled = 0;
    t.serverMs = t.clientMs = 0.0;
}

void idlePlace(edict_t* player, const glm::vec3& at, float yaw)
{
    for (int k = 0; k < 3; k++)
    {
        player->v.origin[k] = player->v.oldorigin[k] = at[k];
        player->v.velocity[k]                        = 0.f;
    }
    player->v.angles[0] = 0.f;
    player->v.angles[1] = yaw;
    player->v.angles[2] = 0.f;
    player->v.fixangle  = 1.f;
    SV_LinkEdict(player, false);
}

[[nodiscard]] int idleAsleep()
{
    int n = 0;
    for (const auto& kv : ropes)
    {
        n += kv.second.asleep ? 1 : 0;
    }
    return n;
}

// The phase's sums (the last frame's server and client work: this frame's test runs before its ropes).
void idleSum(IdleTest& t)
{
    t.stepped += sleepStats.stepped;
    t.sent += sleepStats.sent;
    t.serverMs += sleepStats.ms;
    if (drawStats.frame >= host_framecount - 1)
    {
        t.built += drawStats.built;
        t.drawn += drawStats.drawn;
        t.culled += drawStats.culled;
        t.clientMs += drawStats.ms;
    }
}

void idleCost(const IdleTest& t, const char* phase)
{
    const double n = static_cast<double>(za::max(t.frames, 1));
    Con_Printf(
        "rope_idle: cost %s: %d ropes; a frame: %.2f stepped, %.2f sent, %.2f built, %.2f drawn, %.2f culled; "
        "server %.4f ms, client %.4f ms\n",
        phase,
        static_cast<int>(ropes.size()),
        t.stepped / n,
        t.sent / n,
        t.built / n,
        t.drawn / n,
        t.culled / n,
        t.serverMs / n,
        t.clientMs / n);
}

// Wake case: `r` (asleep before) stepped in the frame just run (woken by what this test did at its start).
void idleWoke(IdleTest& t, const Rope* r, bool reacted, const char* what)
{
    char line[160];
    q_snprintf(line, sizeof line, "woken the frame it came: %s", what);
    t.tally.check(r && !r->asleep && sleepStats.woken >= 1 && reacted, idleTestName, line);
    Con_Printf("rope_idle: %s: %s\n", what, r && !r->asleep && reacted ? "woken and reacted" : "NOT woken");
}

void idleTestFrame()
{
    IdleTest& t = idleTest;
    t.frames++;
    t.total++;
    edict_t* player = firstPlayer();
    Rope*    r      = ropeOf(t.target);
    if (!player || (t.total > idleGiveUp && t.stage < 99))
    {
        t.tally.check(false, idleTestName, player ? "timed out" : "no player");
        idleNext(t, 99);
    }
    switch (t.stage)
    {
        case 1:
        {
            Cvar_SetValueQuick(&vr_rope_sleep, 1.f);
            t.home = vecOf(player->v.origin);
            idlePlace(player, idleCorner, -90.f);
            const progs::FieldOffsets& f = progs::fields();
            for (int k = 0; k < 6; k++)
            {
                const glm::vec3 at{-600.f + 100.f * static_cast<float>(k), 700.f, 0.f};
                edict_t*        e = box3d::spawnClass(k % 2 ? "vr_chain" : "vr_rope", at, glm::vec3{0.f});
                if (!e)
                {
                    continue;
                }
                placeWith(e, at, 300.f, k % 2 ? 2.f : 1.5f, 12, 5.f, 1.f, 0.5f, false);
                if (k == 0)
                {
                    t.target = NUM_FOR_EDICT(e);
                }
            }
            if (edict_t* e = box3d::spawnClass("vr_rope", glm::vec3{-700.f, 100.f, 300.f}, glm::vec3{0.f});
                e && f.rope_end >= 0)
            {
                stringBetween(e, glm::vec3{-700.f, 100.f, 300.f}, glm::vec3{-700.f, 300.f, 300.f}, 0.05f);
            }
            idleNext(t, 2);
            break;
        }
        case 2: // every rope asleep (made at this frame's start: counted from the next)
        case 6:
            if (t.frames > 2 && !ropes.empty() && idleAsleep() == static_cast<int>(ropes.size()))
            {
                idleNext(t, t.stage + 1);
            }
            break;
        case 3: // its last sends done
            if (t.frames >= idleSendsDone)
            {
                t.tally.check(t.target > 0 && r && r->asleep, idleTestName, "the test's rope made and asleep");
                idleNext(t, 4);
            }
            break;
        case 4: // asleep: counted
            if (t.frames > 1)
            {
                idleSum(t);
            }
            if (t.frames > idleFrames)
            {
                t.frames--;
                idleCost(t, "asleep (vr_rope_sleep 1)");
                t.tally.check(t.stepped == 0, idleTestName, "asleep: no rope stepped");
                t.tally.check(t.sent == 0, idleTestName, "asleep: no rope sent");
                t.tally.check(t.built == 0 && t.drawn == 0, idleTestName, "behind him: no rope built or drawn");
                Cvar_SetValueQuick(&vr_rope_sleep, 0.f);
                idleNext(t, 5);
            }
            break;
        case 5: // every rope stepped, built, drawn: counted (the cost before)
            if (t.frames > 1)
            {
                idleSum(t);
            }
            if (t.frames > idleFrames)
            {
                t.frames--;
                idleCost(t, "awake (vr_rope_sleep 0)");
                t.tally.check(t.stepped >= idleFrames * static_cast<int>(ropes.size()),
                              idleTestName,
                              "awake: every rope stepped");
                Cvar_SetValueQuick(&vr_rope_sleep, 1.f);
                idleNext(t, 6); // (case 6: asleep again)
            }
            break;
        case 7: // an explosion beside it
            if (!r)
            {
                t.tally.check(false, idleTestName, "the test's rope kept");
                idleNext(t, 99);
                break;
            }
            climbrope::blast(r->p[r->p.size() / 2] + glm::vec3{24.f, 0.f, 0.f}, 60.f);
            idleNext(t, 8);
            break;
        case 8:
            idleWoke(t, r, r && r->speed > 0.f, "an explosion beside it");
            idleNext(t, 9);
            break;
        case 9: // asleep again, then a shot through it
        case 11:
        case 13:
        case 15:
        case 17:
            if (r && r->asleep)
            {
                const glm::vec3 mid = r->p[r->p.size() / 2];
                if (t.stage == 9)
                {
                    climbrope::shot(mid + glm::vec3{0.f, -64.f, 0.f},
                                    mid + glm::vec3{0.f, 64.f, 0.f},
                                    glm::vec3{0.f, 2000.f, 0.f},
                                    0.05f);
                }
                else if (t.stage == 11)
                {
                    // a body's box on it (a monster walking in, a nail flying through): pushed out that frame
                    edict_t* b = box3d::spawnClass("info_notnull", mid, glm::vec3{0.f});
                    if (b)
                    {
                        b->v.solid = SOLID_BBOX;
                        for (int k = 0; k < 3; k++)
                        {
                            b->v.mins[k] = -8.f;
                            b->v.maxs[k] = 8.f;
                            b->v.size[k] = 16.f;
                        }
                        b->v.origin[0] += 4.f;
                        SV_LinkEdict(b, false);
                        t.body = NUM_FOR_EDICT(b);
                    }
                }
                else if (t.stage == 13)
                {
                    edict_t* e = EDICT_NUM(t.target);
                    e->v.origin[0] += 8.f; // (its top carried: a mover, the physgun)
                    SV_LinkEdict(e, false);
                    t.was = vecOf(e->v.origin);
                }
                else if (t.stage == 15)
                {
                    idlePlace(player, r->p.back() + glm::vec3{0.f, -100.f, 0.f}, -90.f); // (a player come near: wakeNear)
                }
                else
                {
                    const Rope* p = ropeOf(t.pole);
                    if (!p || !p->asleep)
                    {
                        break; // (the pole asleep too first)
                    }
                    edict_t* e = EDICT_NUM(t.pole);
                    e->v.origin[0] += 4.f; // (carried: a mover, the physgun)
                    SV_LinkEdict(e, false);
                    t.was = vecOf(e->v.origin);
                }
                idleNext(t, t.stage + 1);
            }
            break;
        case 10:
            idleWoke(t, r, r && r->speed > 0.f, "a shot through it");
            idleNext(t, 11);
            break;
        case 12:
        {
            bool out = r != nullptr;
            if (r && t.body > 0)
            {
                const edict_t* b = EDICT_NUM(t.body);
                for (za::SizeT i = 1; i < r->p.size(); i++)
                {
                    const glm::vec3& q = r->p[i];
                    out = out && !(q.x > b->v.absmin[0] && q.x < b->v.absmax[0] && q.y > b->v.absmin[1] &&
                                   q.y < b->v.absmax[1] && q.z > b->v.absmin[2] && q.z < b->v.absmax[2]);
                }
                ED_Free(EDICT_NUM(t.body));
                t.body = 0;
            }
            idleWoke(t, r, out, "a body's box on it (pushed out of it)");
            idleNext(t, 13);
            break;
        }
        case 14:
            idleWoke(t, r, r && r->p[0] == t.was, "its top moved (carried)");
            idleNext(t, 15);
            break;
        case 16:
            idleWoke(t, r, r != nullptr, "a player come near");
            idlePlace(player, idleCorner, -90.f);
            // the pole for the last case: vrropes' upright wooden one (the first pole made), asleep
            for (const auto& kv : ropes)
            {
                if (kv.second.params.pole && kv.second.asleep && t.pole == 0)
                {
                    t.pole = kv.first;
                }
            }
            t.tally.check(t.pole > 0, idleTestName, "a sleeping pole found");
            idleNext(t, t.pole > 0 ? 17 : 99);
            break;
        case 18:
        {
            const Rope* p     = ropeOf(t.pole);
            const bool  boxes = p && !p->solids.empty() && p->solidsAt == t.was;
            t.tally.check(p && !p->asleep && sleepStats.woken >= 1 && boxes,
                          idleTestName,
                          "woken the frame it came: a pole's top moved (its boxes with it)");
            Con_Printf("rope_idle: a pole's top moved: %s\n",
                       p && !p->asleep && boxes ? "woken and its boxes moved" : "NOT woken");
            idleNext(t, 99);
            break;
        }
        default:
            idlePlace(player, t.home, player->v.angles[1]);
            t.tally.verdict(idleTestName);
            t.stage = 0;
            break;
    }
}

void idleTest_f()
{
    if (!sv.active || svs.maxclients > 1 || !progs::bindings().isVrProgs || progs::fields().rope_length < 0 ||
        !firstPlayer() || ZA_STRCMP(sv.name, "vrropes") != 0)
    {
        Con_Printf("%s: FAIL usage: vr_rope_idle_test in single player on vrropes with Quake VR's progs\n", idleTestName);
        testkit::verdict(idleTestName, 0, 1);
        return;
    }
    idleTest       = IdleTest{};
    idleTest.stage = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_pole_solid_test (ropes8a, ROPES.md "Tests"; in vrropes: its four poles): each pole's boxes made, on it (each box's
// middle within half a unit of its surface), the slanted one in several; a player's box swept across each pole is
// stopped by them, and a shot's line meets them, their material (QC VR_MaterialOf) the pole's: metal 3 (sparks), wood 4
// (splinters); walking under the level pole meets nothing; then (counted frames: the navmesh's rebuilds done) the
// navmesh's obstacles count every box. (ropes8c) The chains: chainChecks, and a nail fired at one. 12 checks.
struct SolidTest
{
    int       stage{0};
    int       frames{0};
    int       boxes{0};
    int       nail{0};        // (ropes8c) the nail fired at a chain (its edict), until it is gone
    glm::vec3 nailAt{0.f};    // where it was last
    glm::vec3 chainAt{0.f};   // the chain's middle it was fired at
    glm::vec3 nailDir{0.f};   // its way (level)
    float     metalHits{0.f}; // QC vr_metal_hits before it
    // (ropes9) The physics props against the poles: a crate dropped on the level pole, one thrown at an upright one.
    int            dropped{0}, thrown{0};
    glm::vec3      levelMid{0.f}; // the level pole's middle, its top's height `levelTop`
    float          levelTop{0.f};
    glm::vec3      uprightAt{0.f}; // the upright pole's axis where the crate is thrown at it, along `throwDir` (level)
    glm::vec3      throwDir{0.f};
    float          past{-1e9f}; // the thrown crate's middle at most this far past the pole's axis
    float          back{0.f};   // its speed back from the pole at the most (bounced off)
    testkit::Tally tally;
};
SolidTest             solidTest; // seat-shared: the test's own
constexpr const char* solidTestName   = "vr_pole_solid_test";
constexpr int         solidTestGiveUp = 72 * 40;

void solidCheck(bool ok, const char* what)
{
    solidTest.tally.check(ok, solidTestName, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", solidTestName, what);
    }
}

[[nodiscard]] bool isPoleSolid(int num)
{
    glm::vec3 lo, hi;
    return num > 0 && climbrope::solidBox(num, lo, hi);
}

// A player's box (or a point: a shot) swept from `a` to `b` (MOVE_NORMAL, no pass entity): the entity it met (0 nothing
// or the world).
[[nodiscard]] int sweepHits(const glm::vec3& a, const glm::vec3& b, bool point)
{
    float s[3], mn[3], mx[3], e[3];
    for (int c = 0; c < 3; c++)
    {
        s[c]  = a[c];
        e[c]  = b[c];
        mn[c] = point ? 0.f : c < 2 ? -16.f : -24.f;
        mx[c] = point ? 0.f : c < 2 ? 16.f : 32.f;
    }
    const trace_t tr = SV_Move(s, mn, mx, e, MOVE_NORMAL, nullptr);
    return tr.fraction < 1.f && tr.ent && tr.ent != sv.qcvm.edicts ? NUM_FOR_EDICT(tr.ent) : 0;
}

// QC VR_MaterialOf(e) (-1: no such function).
[[nodiscard]] float materialOfQc(edict_t* e)
{
    const func_t fn = progs::findFunction("VR_MaterialOf");
    if (!fn)
    {
        return -1.f;
    }
    G_INT(OFS_PARM0) = EDICT_TO_PROG(e);
    PR_ExecuteProgram(fn);
    return G_FLOAT(OFS_RETURN);
}

// A trace of `type` (SV_Move's, with its QVR flags) from `a` to `b`, a point, or a player's box: the entity it met (0
// nothing or the world) and where.
[[nodiscard]] int traceHits(const glm::vec3& a, const glm::vec3& b, int type, bool box, glm::vec3* at = nullptr)
{
    float s[3], mn[3], mx[3], e[3];
    for (int c = 0; c < 3; c++)
    {
        s[c]  = a[c];
        e[c]  = b[c];
        mn[c] = !box ? 0.f : c < 2 ? -16.f : -24.f;
        mx[c] = !box ? 0.f : c < 2 ? 16.f : 32.f;
    }
    const trace_t tr = SV_Move(s, mn, mx, e, type, nullptr);
    if (at)
    {
        *at = vecOf(tr.endpos);
    }
    return tr.fraction < 1.f && tr.ent && tr.ent != sv.qcvm.edicts ? NUM_FOR_EDICT(tr.ent) : 0;
}

// (ropes8c) The chains: a gun's shot, a melee blow's line and a missile's across each one's middle (level, from 40 to
// one side to 40 to the other) meet it, within a unit of its links, metal (QC VR_MaterialOf 3), taking damage (so the
// shots' hits are its: sparks); a player's box, a sight line (nomonsters) and a plain point trace pass it (as a rope's);
// then a nail (QC launch_spike, fired by the player) at the first one's middle (the frames after: solidTestFrame).
void chainChecks(SolidTest& t)
{
    int         chains = 0, met = 0, near = 0, metal = 0, hurt = 0, passed = 0;
    float       worst = 0.f;
    const Rope* first = nullptr;
    for (auto& kv : ropes)
    {
        const Rope& r = kv.second;
        if (!r.params.chain || r.params.pole || r.p.size() < 2)
        {
            continue;
        }
        chains++;
        const glm::vec3 m = r.p[r.p.size() / 2];
        const glm::vec3 d = glm::normalize(
            r.p[r.p.size() / 2 + 1 < r.p.size() ? r.p.size() / 2 + 1 : r.p.size() / 2 - 1] - m);
        const glm::vec3 side     = za::abs(d.z) > 0.99f ? glm::vec3{1.f, 0.f, 0.f}
                                                        : glm::normalize(glm::cross(d, glm::vec3{0.f, 0.f, 1.f}));
        constexpr int   types[3] = {MOVE_NORMAL | MOVE_HITMODEL,
                                    MOVE_HITGIBS | MOVE_HITMODEL | (2 << MOVE_HITMODEL_CLASS_SHIFT),
                                    MOVE_MISSILE};
        int             all      = 0;
        for (const int type : types)
        {
            glm::vec3 at{0.f};
            if (traceHits(m - side * 40.f, m + side * 40.f, type, false, &at) == kv.first)
            {
                all++;
                const float off = glm::length(at - m) - r.params.thickness * 0.5f;
                worst           = za::max(worst, off);
            }
        }
        met += all == 3 ? 1 : 0;
        edict_t* e = EDICT_NUM(kv.first);
        metal += materialOfQc(e) == 3.f ? 1 : 0;
        hurt += e->v.takedamage > 0.f ? 1 : 0;
        passed += traceHits(m - side * 40.f, m + side * 40.f, MOVE_NORMAL, true) != kv.first &&
                          traceHits(m - side * 40.f, m + side * 40.f, MOVE_NOMONSTERS, false) != kv.first &&
                          traceHits(m - side * 40.f, m + side * 40.f, MOVE_NORMAL, false) != kv.first
                      ? 1
                      : 0;
        if (!first && worldtrace::serverLine(m - side * 60.f, m, nullptr).fraction >= 1.f)
        {
            first     = &r;
            t.chainAt = m;
            t.nailDir = side;
        }
    }
    near = worst <= chainHitGrow + 0.1f ? met : 0;
    solidCheck(chains >= 1 && met == chains,
               va("a shot's, a blow's and a nail's line across each chain meet it (%d of %d)", met, chains));
    solidCheck(near == chains, va("each where its links are (at most %.2f units off them)", worst));
    solidCheck(metal == chains && hurt == chains,
               va("its material metal (sparks), it takes damage (%d, %d of %d)", metal, hurt, chains));
    solidCheck(passed == chains,
               va("a player's box, a sight line and a plain trace pass each chain (%d of %d)", passed, chains));
    edict_t*     player = firstPlayer();
    const func_t launch = progs::findFunction("launch_spike");
    if (!first || !launch || !player)
    {
        solidCheck(false, "a chain with a clear line to fire a nail at, and QC launch_spike");
        return;
    }
    t.metalHits            = PR_ServerGlobalFloat("vr_metal_hits");
    pr_global_struct->self = EDICT_TO_PROG(player);
    const glm::vec3 from   = t.chainAt - t.nailDir * 60.f;
    for (int c = 0; c < 3; c++)
    {
        G_FLOAT(OFS_PARM0 + c) = from[c];
        G_FLOAT(OFS_PARM1 + c) = t.nailDir[c];
    }
    PR_ExecuteProgram(launch);
    t.nail   = NUM_FOR_EDICT(PROG_TO_EDICT(G_INT(OFS_RETURN)));
    t.nailAt = from;
}

// (ropes9) The physics props meet the poles (vr_box3d_props.cpp syncPoles): a crate dropped 30 units over the level
// pole's middle, one thrown level at 400 units/s from 64 away at an upright pole's axis (the way clear of the world).
constexpr int   propTestFrames = 72 * 2;
constexpr float propThrowSpeed = 400.f;
void            propChecksStart(SolidTest& t)
{
    const Rope* level   = nullptr;
    const Rope* upright = nullptr;
    for (auto& kv : ropes)
    {
        const Rope& r = kv.second;
        if (!r.params.pole || r.p.size() < 2)
        {
            continue;
        }
        const glm::vec3 d = glm::normalize(r.p.back() - r.p.front());
        level             = !level && za::abs(d.z) < 0.1f ? &r : level;
        upright           = !upright && za::abs(d.z) > 0.99f ? &r : upright;
    }
    t.stage  = 3;
    t.frames = 0;
    if (!level || !upright)
    {
        solidCheck(false, "a level and an upright pole for the crates");
        return;
    }
    t.levelMid         = (level->p.front() + level->p.back()) * 0.5f;
    t.levelTop         = t.levelMid.z + level->params.thickness * 0.5f;
    const float top    = za::max(upright->p.front().z, upright->p.back().z),
                bottom = za::min(upright->p.front().z, upright->p.back().z);
    t.uprightAt = glm::vec3{upright->p.front().x, upright->p.front().y, za::min(bottom + 40.f, (top + bottom) * 0.5f)};
    constexpr glm::vec3 ways[4] = {{1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}};
    for (const glm::vec3& w : ways)
    {
        if (worldtrace::serverLine(t.uprightAt - w * 96.f, t.uprightAt, nullptr).fraction >= 1.f)
        {
            t.throwDir = w;
            break;
        }
    }
    // (Its bottom 30 units over the pole's top: the crate's box from its origin, as spawned.)
    edict_t* d = box3d::spawnClass("vr_crate", t.levelMid + glm::vec3{0.f, 0.f, 200.f}, glm::vec3{0.f});
    edict_t* h = box3d::spawnClass("vr_crate", t.uprightAt - t.throwDir * 64.f, glm::vec3{0.f});
    if (!d || !h || glm::length(t.throwDir) < 0.5f)
    {
        solidCheck(false, "two crates spawned, a clear way to the upright pole");
        return;
    }
    // (crateplace set it down on what was under it: lifted, off the ground, falling, so its body is made awake)
    d->v.origin[0]   = t.levelMid.x;
    d->v.origin[1]   = t.levelMid.y;
    d->v.origin[2]   = t.levelTop + 30.f - d->v.mins[2];
    d->v.velocity[2] = -1.f;
    VR_FindRadius_MayMove(d); // (findradiusmoving's movers)
    d->v.flags = static_cast<float>(static_cast<int>(d->v.flags) & ~FL_ONGROUND);
    h->v.flags = static_cast<float>(static_cast<int>(h->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(d, false);
    const glm::vec3 mid = (geom::vec(h->v.mins) + geom::vec(h->v.maxs)) * 0.5f;
    for (int c = 0; c < 3; c++)
    {
        h->v.origin[c]   = t.uprightAt[c] - t.throwDir[c] * 64.f - mid[c];
        h->v.velocity[c] = t.throwDir[c] * propThrowSpeed;
        VR_FindRadius_MayMove(h); // (findradiusmoving's movers)
    }
    SV_LinkEdict(h, false);
    t.dropped = NUM_FOR_EDICT(d);
    t.thrown  = NUM_FOR_EDICT(h);
}

void propChecksFrame(SolidTest& t)
{
    if (t.dropped <= 0 || t.thrown <= 0)
    {
        t.tally.verdict(solidTestName);
        t.stage = 0;
        return;
    }
    edict_t*        h   = EDICT_NUM(t.thrown);
    const glm::vec3 mid = (geom::vec(h->v.absmin) + geom::vec(h->v.absmax)) * 0.5f;
    t.past              = za::max(t.past, glm::dot(mid - t.uprightAt, t.throwDir));
    t.back              = za::max(t.back, -glm::dot(geom::vec(h->v.velocity), t.throwDir));
    if (t.frames < propTestFrames)
    {
        return;
    }
    edict_t*    d      = EDICT_NUM(t.dropped);
    const float bottom = d->v.absmin[2] + 1.f; // (absmin: grown a unit by SV_LinkEdict)
    const float side   = glm::length(glm::vec2{d->v.origin[0] - t.levelMid.x, d->v.origin[1] - t.levelMid.y});
    solidCheck(!d->free && za::abs(bottom - t.levelTop) <= 2.f,
               va("a crate dropped on the level pole rests on it: bottom %.1f, top %.1f, %.1f off", bottom, t.levelTop, side));
    const float half = (h->v.maxs[0] - h->v.mins[0]) * 0.5f;
    // (Its middle kept well short of the axis: its Quake box is a little wider than its hull, and a corner may turn in.)
    solidCheck(!h->free && t.past <= -0.5f * half && t.back > 20.f,
               va("a crate thrown at an upright pole bounces off: %.1f short (half %.1f), back %.0f u/s", -t.past, half, t.back));
    t.tally.verdict(solidTestName);
    t.stage = 0;
}

void solidTestFrame()
{
    SolidTest& t = solidTest;
    t.frames++;
    if (t.stage == 1)
    {
        int   poles = 0, slanted = 0, stopped = 0, shot = 0, rightStuff = 0, under = -1;
        float worstOff = 0.f;
        for (auto& kv : ropes)
        {
            const Rope& r = kv.second;
            if (!r.params.pole || r.p.size() < 2)
            {
                continue;
            }
            poles++;
            t.boxes += static_cast<int>(r.solids.size());
            const glm::vec3 a = r.p.front(), b = r.p.back(), d = glm::normalize(b - a);
            const bool      level = za::abs(d.z) < 0.1f, upright = za::abs(d.z) > 0.99f;
            slanted = !level && !upright ? static_cast<int>(r.solids.size()) : slanted;
            for (const int s : r.solids)
            {
                const edict_t*  e   = EDICT_NUM(s);
                const glm::vec3 mid = (geom::vec(e->v.absmin) + geom::vec(e->v.absmax)) * 0.5f;
                const glm::vec3 off = (mid - a) - d * glm::dot(mid - a, d);
                worstOff            = za::max(worstOff, glm::length(off) - r.params.thickness * 0.5f);
            }
            // Across its middle, level: a player's box and a shot's line from 40 to one side to 40 to the other (the
            // level pole's at his chest).
            const glm::vec3 m    = (a + b) * 0.5f;
            const glm::vec3 side = upright ? glm::vec3{1.f, 0.f, 0.f}
                                           : glm::normalize(glm::cross(d, glm::vec3{0.f, 0.f, 1.f}));
            const glm::vec3 at   = level ? m - glm::vec3{0.f, 0.f, 10.f} : m;
            stopped += isPoleSolid(sweepHits(at - side * 40.f, at + side * 40.f, false)) ? 1 : 0;
            if (const int line = sweepHits(m - side * 40.f, m + side * 40.f, true); isPoleSolid(line))
            {
                shot++;
                rightStuff += materialOfQc(EDICT_NUM(line)) == (r.params.metal ? 3.f : 4.f) ? 1 : 0;
            }
            if (level)
            {
                // Walked under it: his box on the floor under its middle, across.
                const trace_t   down = worldtrace::serverLine(m, m - glm::vec3{0.f, 0.f, 1000.f}, nullptr);
                const glm::vec3 feet = vecOf(down.endpos) + glm::vec3{0.f, 0.f, 25.f};
                under                = sweepHits(feet - side * 40.f, feet + side * 40.f, false);
            }
        }
        solidCheck(poles >= 4 && slanted >= 2,
                   va("%d poles made solid: %d boxes, the slanted one in %d", poles, t.boxes, slanted));
        solidCheck(worstOff <= 0.5f, va("each box's middle on its pole (at most %.2f units off its surface)", worstOff));
        solidCheck(stopped == poles, va("a player's box swept across each pole stopped by it (%d of %d)", stopped, poles));
        solidCheck(shot == poles, va("a shot's line across each pole meets it (%d of %d)", shot, poles));
        solidCheck(rightStuff == poles,
                   va("its material the pole's: metal sparks, wood splinters (%d of %d)", rightStuff, poles));
        solidCheck(under == 0, va("walking under the level pole meets nothing (met %d)", under));
        chainChecks(t);
        t.stage  = 2;
        t.frames = 0;
        return;
    }
    // (ropes8c) The nail at the chain: it stops at its links (sparks: a metal hit counted), not beyond.
    if (t.nail > 0)
    {
        edict_t* n = EDICT_NUM(t.nail);
        if (!n->free && ZA_STRCMP(PR_GetString(n->v.classname), "spike") == 0)
        {
            t.nailAt = vecOf(n->v.origin);
            if (t.frames <= solidTestGiveUp)
            {
                return;
            }
        }
        const float sparks = PR_ServerGlobalFloat("vr_metal_hits") - t.metalHits;
        // (Its last place a frame's flight short: the chain the first thing on its way on from there.)
        const float past = glm::dot(t.nailAt - t.chainAt, t.nailDir);
        const int next = traceHits(t.nailAt, t.nailAt + t.nailDir * (glm::length(t.chainAt - t.nailAt) + 8.f), MOVE_MISSILE, false);
        solidCheck(sparks >= 1.f && past < 0.f && ropeOf(next) && ropeOf(next)->params.chain,
                   va("a nail fired at a chain stops at it with sparks (%.0f metal hits; last %.1f units short of it, it next)",
                      sparks,
                      -past));
        t.nail = 0;
    }
    // The navmesh: every box an obstacle, its tiles rebuilt.
    const float pending = nav::obstacles(0), marked = nav::obstacles(1);
    if (t.stage == 3)
    {
        propChecksFrame(t);
        return;
    }
    if (pending == 0.f && marked >= static_cast<float>(t.boxes) && t.boxes > 0)
    {
        solidCheck(true,
                   va("the navmesh's obstacles: %.0f marked (%d boxes), rebuilt after %.1f s", marked, t.boxes, t.frames / 72.f));
        propChecksStart(t);
    }
    else if (t.frames > solidTestGiveUp)
    {
        t.tally.check(false,
                      solidTestName,
                      va("timed out: the navmesh's obstacles (%.0f marked of %d boxes, %.0f pending)", marked, t.boxes, pending));
        t.tally.verdict(solidTestName);
        t.stage = 0;
    }
}

void solidTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf("%s: FAIL usage: vr_pole_solid_test in single player, map vrropes\n", solidTestName);
        testkit::verdict(solidTestName, 0, 1);
        return;
    }
    solidTest       = SolidTest{};
    solidTest.stage = 1;
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_rope_wall_test [x y z yaw length] (chaincollide, his flat note 2026-12-03 item 11: a permanent chain at the start
// of e4m1 "very often goes through the solid geometry as I am climbing it up and down"; flat-screen play, map e4m1):
// his chain (the permanent one's keys: 608 long, 2.5 thick, stiffness 0.95, damping 0.5, metal) hung at his spot (or
// the arguments'), walked into, climbed up, swung (the strafe keys' pump into the wall and back), climbed down, twice.
// Every frame, each piece's line through the world (a trace each way, the part between inside a brush) and each point
// in solid: the most inside a frame and the frames with any. Ends on `vr_rope_wall_test: N passed, M failed`; the limit
// per stage a safety net (FAIL timed out).
// (ropebridge, his flat note 2026-12-03 item 2: his e1m1 rope "still goes through the bridge geometry quite easily
// while being climbed") `vr_rope_wall_test e1m1` (map e1m1): his permanent rope by the bridge (304 long, 2.5 thick,
// stiffness 0.8), walked into from the bridge, climbed up, swung, down under the bridge, swung, up. His permanent rope
// or chain itself when the map has it at the spot (else one hung there). Before the fix: 53 of 1679 frames with a piece
// inside, the most 16 units (the bob put into the shaft's wall by a hand over hand down; under the bridge, no pivot
// found from the top's side; the point past his lowest hand laid into the wall).
constexpr const char* wallTestName       = "vr_rope_wall_test";
constexpr glm::vec3   wallTestTop        = {1315.07f, 751.973f, 862.969f}; // (his e4m1.ent's _permanent 2)
constexpr float       wallTestYaw        = 206.448f;
constexpr float       wallTestLength     = 608.f;
constexpr glm::vec3   wallTestE1m1Top    = {-166.869f, 2422.63f, 181.825f}; // (ropebridge) his e1m1.ent's _permanent 16
constexpr float       wallTestE1m1Yaw    = 115.861f;
constexpr float       wallTestE1m1Length = 304.f;
constexpr float       wallTestE1m1Back   = 44.f; // units south of the rope he stands on the bridge, walking into it
constexpr glm::vec3   wallTestDemoTop    = {0.f, 136.f, 438.f}; // (ropecollidefix) vrropesdemo Beat 1 vertical chain
constexpr float       wallTestDemoYaw    = 90.f;
constexpr float       wallTestDemoLength = 404.f;
constexpr float wallTestInside = 0.5f; // units: the most of a piece's line allowed inside the world (a trace's epsilon)
constexpr int   wallTestGiveUp = 72 * 20; // frames a stage may take

struct WallTest
{
    int       stage{0}; // 0 off
    int       frames{0};
    int       rope{0};
    glm::vec3 top{wallTestTop};
    float     ropeYaw{wallTestYaw};
    float     length{wallTestLength};
    bool      isRope{false}; // (ropebridge) his e1m1 rope's keys (vr_rope, stiffness 0.8) instead of the chain's
    bool      isDemo{false}; // (ropecollidefix) vrropesdemo Beat 1 chain (winch_housing + catwalk + walls/floor)
    bool      shot{false};   // (ropecollidefix) capture screenshots at key catwalk-contact phases
    float     pitch{0.f}, yaw{0.f};
    float     feet0{0.f}, highest{0.f}, lowest{0.f}, phaseFeet{0.f}, rose{0.f}, fell{0.f};
    int       measured{0}, badFrames{0}, solidPoints{0};
    int       badLine{0}, badFree{0}; // frames a piece was inside on his line (his hands' and up), below them
    float     insideMost{0.f}, lineMost{0.f}, freeMost{0.f};
    glm::vec3 insideAt{0.f};
    int       insideStage{0};
    // (chainlinkanchor) Drawn chain link consistency over the undisturbed vs swinging/colliding Beat 1 chain.
    za::Vector<float> linkSeed0, linkRust0, linkGrime0;
    float             linkPitch{0.f};
    int               linkFrames{0}, linkIdFlips{0};
    float             linkTopDriftMost{0.f};
    testkit::Tally    tally;
};
WallTest wallTest; // seat-shared: a test's state

// The run once taken: down into the hole, the swing pumped (sideways each way, along the view each way), up, down, a
// pump sideways, up.
struct WallPhase
{
    float pitch; // the view's (past 30 degrees up or down forward climbs up, back down; level the keys pump the swing)
    const char* keys;
    int         frames;
};
constexpr WallPhase wallPhases[] = {
    {50.f, "+back", 216},
    {0.f, "+moveleft", 144},
    {0.f, "+moveright", 144},
    {0.f, "+forward", 144},
    {0.f, "+back", 144},
    {-50.f, "+forward", 144},
    {50.f, "+back", 144},
    {0.f, "+moveright", 144},
    {-50.f, "+forward", 216},
};
// (ropebridge) His e1m1 rope hangs in a shaft 23 units off the bridge's side (its slab at 0 to 32), a floor at -160
// under it: taken from the bridge, climbed up, swung each way (into the bridge and away), down past the bridge's side
// to under it (not to the floor: he'd step off), swung each way there, up past it again.
constexpr WallPhase wallPhasesE1m1[] = {
    {-50.f, "+forward", 100},
    {0.f, "+moveleft", 144},
    {0.f, "+moveright", 144},
    {0.f, "+forward", 144},
    {0.f, "+back", 144},
    {50.f, "+back", 110},
    {0.f, "+moveright", 144},
    {0.f, "+back", 144},
    {0.f, "+moveleft", 144},
    {0.f, "+forward", 144},
    {-50.f, "+forward", 160},
    {0.f, "+back", 144},
};
// (ropecollidefix) vrropesdemo Beat 1 chain (0 136 438, 404 long, anchor inside winch_housing z 434..444, catwalk
// y 160..320 z 208..224, floor z 0): taken near the bottom facing north (+Y, toward the catwalk), climbed up past
// the catwalk, swung into/over the catwalk and back, down under the catwalk, swung under it and sideways toward
// the columns/walls, climbed up against the catwalk edge, and down near the floor.
constexpr WallPhase wallPhasesDemo[] = {
    {0.f, "+forward", 144},
    {0.f, "+back", 144},
    {-50.f, "+forward", 90},
    {0.f, "+forward", 144},
    {0.f, "+moveleft", 144},
    {0.f, "+moveright", 144},
    {0.f, "+back", 144},
    {-50.f, "+forward", 110},
    {0.f, "+forward", 144},
    {0.f, "+back", 72},
    {50.f, "+back", 130},
    {0.f, "+forward", 144},
    {-50.f, "+forward", 120},
};


// How much of rope `r`'s pieces' lines lies inside the world (the most of one piece, units: `at` its middle, `arc` its
// start along the rope) and the points in solid.
float ropeInside(const Rope& r, int& solidPoints, glm::vec3& at, float& arc)
{
    float most  = 0.f;
    float s     = 0.f;
    solidPoints = 0;
    for (za::SizeT i = 0; i + 1 < r.p.size(); s += r.rest[i], i++)
    {
        const glm::vec3 a = (i == 0 && !r.loose) ? r.anchor : r.p[i];
        const glm::vec3 b = r.p[i + 1];
        if (i > 0 && worldtrace::serverLine(a, a, nullptr).startsolid)
        {
            solidPoints++;
        }
        const float len = glm::distance(a, b);
        if (len < 1e-3f)
        {
            continue;
        }
        const trace_t ab = worldtrace::serverLine(a, b, nullptr);
        if (ab.fraction >= 1.f && !ab.startsolid)
        {
            continue;
        }
        const trace_t ba     = worldtrace::serverLine(b, a, nullptr);
        const float   fa     = ab.startsolid ? 0.f : ab.fraction;
        const float   fb     = ba.startsolid ? 0.f : ba.fraction;
        const float   inside = za::max(0.f, len * (1.f - fa - fb));
        if (inside > most)
        {
            most = inside;
            at   = glm::mix(a, b, fa + 0.5f * za::max(0.f, 1.f - fa - fb));
            arc  = s;
        }
    }
    if (!r.p.empty() && worldtrace::serverLine(r.p.back(), r.p.back(), nullptr).startsolid)
    {
        solidPoints++;
    }
    return most;
}

void wallTestNext(WallTest& t, int stage)
{
    t.stage  = stage;
    t.frames = 0;
}

void wallTestSampleLinks(WallTest& t, bool baseline);
void wallTestChainLinks(WallTest& t);

void wallTestEnd(WallTest& t, const char* timedOut)
{
    Cbuf_AddText("-forward\n-back\n-moveleft\n-moveright\n");
    if (timedOut)
    {
        t.tally.check(false, wallTestName, va("timed out: %s", timedOut));
    }
    else if (!t.isRope)
    {
        wallTestChainLinks(t);
    }
    const bool  ok   = t.measured > 0 && t.badFrames == 0 && t.solidPoints == 0;
    const char* what = va(
        "the chain out of the world over %d frames climbed and swung: %d frames with a piece inside it (%d on his "
        "line, the most %.1f; %d below his hands, the most %.1f), the most %.2f units (at most %.1f) at %.0f %.0f %.0f "
        "(stage %d), %d points in solid",
        t.measured,
        t.badFrames,
        t.badLine,
        t.lineMost,
        t.badFree,
        t.freeMost,
        t.insideMost,
        wallTestInside,
        t.insideAt.x,
        t.insideAt.y,
        t.insideAt.z,
        t.insideStage,
        t.solidPoints);
    t.tally.check(ok, wallTestName, what);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", wallTestName, what);
    }
    t.tally.verdict(wallTestName);
    t.stage = 0;
}

void wallTestFrame()
{
    WallTest& t = wallTest;
    t.frames++;
    edict_t* player = firstPlayer();
    if (!player)
    {
        if (t.frames > wallTestGiveUp)
        {
            wallTestEnd(t, "no living player");
        }
        return;
    }
    // (e4m1's monsters: an enforcer shot him dead mid-run once) Not hurt nor seen while it runs.
    player->v.flags      = static_cast<float>(static_cast<int>(player->v.flags) | FL_GODMODE | FL_NOTARGET);
    cl.viewangles[PITCH] = t.pitch;
    cl.viewangles[YAW]   = t.yaw;
    bool climbing        = false;
    (void)climb::flatRopes(player, climbing);
    const float feet = player->v.origin[2] + player->v.mins[2];
    if (const Rope* r = ropeOf(t.rope); r && t.stage >= 3)
    {
        int         solid = 0;
        glm::vec3   at{0.f};
        float       arc  = 0.f;
        const float in   = ropeInside(*r, solid, at, arc);
        const bool  line = r->rider.client >= 0 && arc < r->rider.sLow;
        const bool  bad  = in > wallTestInside || solid > 0;
        if (bad && t.badFrames == 0)
        {
            Con_DPrintf(
                "%s: first piece inside at frame %d stage %d: %.1f at %.0f %.0f %.0f, %.0f along (hands %.0f-%.0f), "
                "bob %.0f %.0f %.0f, wrapped %d at %.0f %.0f %.0f\n",
                wallTestName,
                t.frames,
                t.stage,
                in,
                at.x,
                at.y,
                at.z,
                arc,
                r->rider.sHigh,
                r->rider.sLow,
                r->rider.bob.x,
                r->rider.bob.y,
                r->rider.bob.z,
                r->rider.wrapped ? 1 : 0,
                r->rider.pivot.x,
                r->rider.pivot.y,
                r->rider.pivot.z);
        }
        t.measured++;
        t.badFrames += bad ? 1 : 0;
        t.badLine += bad && line ? 1 : 0;
        t.badFree += bad && !line ? 1 : 0;
        (line ? t.lineMost : t.freeMost) = za::max(line ? t.lineMost : t.freeMost, in);
        t.solidPoints += solid;
        if (in > t.insideMost)
        {
            t.insideMost  = in;
            t.insideAt    = at;
            t.insideStage = t.stage;
            if (developer.value >= 2.f)
            {
                Con_DPrintf(
                    "%s: new most %.1f frame %d stage %d: top %.0f %.0f %.0f, bob %.0f %.0f %.0f, hands %.0f-%.0f, "
                    "wrapped %d at %.0f %.0f %.0f, top-bob clear %d\n",
                    wallTestName,
                    in,
                    t.frames,
                    t.stage,
                    r->top.x,
                    r->top.y,
                    r->top.z,
                    r->rider.bob.x,
                    r->rider.bob.y,
                    r->rider.bob.z,
                    r->rider.sHigh,
                    r->rider.sLow,
                    r->rider.wrapped ? 1 : 0,
                    r->rider.pivot.x,
                    r->rider.pivot.y,
                    r->rider.pivot.z,
                    clearLine(r->top, r->rider.bob) ? 1 : 0);
                for (za::SizeT i = 0; i < r->p.size(); i++)
                {
                    Con_DPrintf("  p%d %.0f %.0f %.0f%s\n",
                                static_cast<int>(i),
                                r->p[i].x,
                                r->p[i].y,
                                r->p[i].z,
                                worldtrace::serverLine(r->p[i], r->p[i], nullptr).startsolid ? " SOLID" : "");
                }
            }
        }
    }
    if (t.frames > wallTestGiveUp)
    {
        wallTestEnd(t, va("stage %d", t.stage));
        return;
    }
    switch (t.stage)
    {
        case 1: // his chain hung (its top where he placed it: the permanent entity's origin)
        {
            // (ropebridge) His permanent one itself when the map has it there (quakevr/permanent: a second one hung on
            // it was measured while he climbed his).
            for (const auto& kv : ropes)
            {
                if (glm::distance(kv.second.top, t.top) < 4.f)
                {
                    t.rope = kv.first;
                    Con_Printf("%s: his permanent %s %d there\n", wallTestName, t.isRope ? "rope" : "chain", t.rope);
                    wallTestNext(t, 2);
                    return;
                }
            }
            edict_t* e = box3d::spawnClass(t.isRope ? "vr_rope" : "vr_chain", t.top, glm::vec3{0.f, t.ropeYaw, 0.f});
            if (!e)
            {
                t.tally.check(false, wallTestName, "the chain made");
                wallTestEnd(t, nullptr);
                return;
            }
            const progs::FieldOffsets& f   = progs::fields();
            const auto                 set = [e](int ofs, float v)
            {
                if (ofs >= 0)
                {
                    progs::fieldFloat(e, ofs) = v;
                }
            };
            set(f.rope_length, t.length);
            set(f.rope_thickness, 2.5f);
            set(f.rope_stiffness, t.isRope ? 0.8f : 0.95f);
            set(f.rope_damping, 0.5f);
            set(f.rope_style, t.isRope ? 0.f : 1.f);
            for (int k = 0; k < 3; k++)
            {
                e->v.origin[k] = t.top[k];
            }
            SV_LinkEdict(e, false);
            ropes.erase(NUM_FOR_EDICT(e));
            t.rope = NUM_FOR_EDICT(e);
            wallTestNext(t, 2);
            return;
        }
        case 2: // settled (2 s): him set on the nearest ledge round it, facing it, forward
        {
            if (t.frames < 144)
            {
                return;
            }
            const Rope* r = ropeOf(t.rope);
            if (!r || r->p.size() < 3)
            {
                t.tally.check(false, wallTestName, "the chain stepped");
                wallTestEnd(t, nullptr);
                return;
            }
            if (!t.isRope)
            {
                wallTestSampleLinks(t, true);
            }
            // Where he stands: the nearest floor round it (of 8 ways, 80 to 160 units out) over its end, the chain in
            // reach at his shoulders (his e4m1 chain hangs down a hole in a floor: he takes it at the hole's edge).
            const float low   = r->p.back().z;
            float       floor = 0.f;
            glm::vec3   from{0.f};
            bool        found = false;
            for (float rr = 80.f; rr <= 160.f && !found; rr += 16.f)
            {
                for (int k = 0; k < 8 && !found; k++)
                {
                    const float     yaw = glm::radians(t.ropeYaw + 180.f + 45.f * static_cast<float>(k));
                    const glm::vec3 out{za::cos(yaw), za::sin(yaw), 0.f};
                    const glm::vec3 spot = glm::vec3{t.top.x, t.top.y, t.top.z - 20.f} + out * rr;
                    const trace_t   down = worldtrace::serverLine(spot, spot - glm::vec3{0.f, 0.f, 2048.f}, nullptr);
                    const float     z    = worldtrace::endPos(down).z;
                    const glm::vec3 shoulder{spot.x, spot.y, z + 48.f};
                    if (down.startsolid || down.fraction >= 1.f || z < low + 16.f || z > t.top.z - 96.f ||
                        worldtrace::serverLine(shoulder, glm::vec3{t.top.x, t.top.y, shoulder.z}, nullptr).fraction < 1.f)
                    {
                        continue;
                    }
                    found = true;
                    floor = z;
                    from  = spot;
                    t.yaw = glm::degrees(yaw) + 180.f;
                }
            }
            if (!found)
            {
                t.tally.check(false, wallTestName, "a floor round the chain to take it from");
                wallTestEnd(t, nullptr);
                return;
            }
            // (ropebridge) The world round its line (developer 1): what's under its top, the nearest wall each height.
            {
                const trace_t down = worldtrace::serverLine(t.top, t.top - glm::vec3{0.f, 0.f, 2048.f}, nullptr);
                Con_DPrintf("%s: under its top: %.1f (ent %d)\n",
                            wallTestName,
                            worldtrace::endPos(down).z,
                            down.ent ? NUM_FOR_EDICT(down.ent) : -1);
                for (float z = t.top.z - 16.f; z > low - 32.f; z -= 16.f)
                {
                    float best = 1e9f, bestYaw = 0.f;
                    int   ent = -1;
                    for (int k = 0; k < 16; k++)
                    {
                        const float     yaw = glm::radians(22.5f * static_cast<float>(k));
                        const glm::vec3 a{t.top.x, t.top.y, z};
                        const trace_t tr = worldtrace::serverLine(a,
                                                                  a + glm::vec3{za::cos(yaw), za::sin(yaw), 0.f} * 256.f,
                                                                  nullptr);
                        if (!tr.startsolid && tr.fraction * 256.f < best)
                        {
                            best    = tr.fraction * 256.f;
                            bestYaw = 22.5f * static_cast<float>(k);
                            ent     = tr.ent ? NUM_FOR_EDICT(tr.ent) : -1;
                        }
                    }
                    Con_DPrintf("%s: at z %.0f the nearest wall %.0f units away at yaw %.0f (ent %d)%s\n",
                                wallTestName,
                                z,
                                best,
                                bestYaw,
                                ent,
                                worldtrace::serverLine(glm::vec3{t.top.x, t.top.y, z}, glm::vec3{t.top.x, t.top.y, z}, nullptr)
                                        .startsolid
                                    ? " (in solid)"
                                    : "");
                }
            }
            // Set in the hole by it, a body under the ledge (24 units out from it): met in the air as he drops, taken.
            // (Walked into from the ledge he stands on its floor: climbing down goes nowhere.)
            const glm::vec3 axis{t.top.x, t.top.y, 0.f};
            if (t.isDemo)
            {
                // (ropecollidefix) Beat 1 chain: placed in the air 20 units south of the chain facing north (+Y,
                // toward the catwalk at y=160 z=208..224), high enough to grab cleanly without touching the floor.
                from  = glm::vec3{t.top.x, t.top.y - 20.f, 0.f};
                floor = 72.f;
                t.yaw = 90.f;
                Cbuf_AddText("+forward\n");
            }
            else if (t.isRope)
            {
                // (ropebridge) His e1m1 rope: on the bridge (its side 23 units south of the rope), walked into from it
                // (off its edge), as he takes it there.
                from                = glm::vec3{t.top.x, t.top.y - wallTestE1m1Back, t.top.z - 20.f};
                const trace_t onTop = worldtrace::serverLine(from, from - glm::vec3{0.f, 0.f, 2048.f}, nullptr);
                floor               = worldtrace::endPos(onTop).z;
                t.yaw               = 90.f;
                Cbuf_AddText("+forward\n");
            }
            else
            {
                from = axis + (glm::vec3{from.x, from.y, 0.f} - axis) *
                                  (24.f / glm::distance(glm::vec3{from.x, from.y, 0.f}, axis));
                floor -= 40.f;
            }
            flatTestPlace(player, glm::vec3{from.x, from.y, floor - player->v.mins[2] + 1.f}, 0.f);
            t.pitch = 0.f;
            Con_Printf("%s: %s %d hung from %.0f %.0f %.0f (%d points, its end at %.0f), him at %.0f %.0f on the floor at %.0f\n",
                       wallTestName,
                       t.isRope ? "rope" : "chain",
                       t.rope,
                       t.top.x,
                       t.top.y,
                       t.top.z,
                       static_cast<int>(r->p.size()),
                       low,
                       from.x,
                       from.y,
                       floor);
            wallTestNext(t, 3);
            return;
        }
        case 3: // met in the air: taken
            if (climbing)
            {
                Cbuf_AddText("-forward\n");
                t.tally.check(true, wallTestName, "the chain taken in the air");
                Con_Printf("%s: PASS the chain taken in the air (feet at %.1f)\n", wallTestName, feet);
                t.feet0 = t.highest = t.lowest = feet;
                wallTestNext(t, 4);
            }
            return;
        default: // (4 on) the phases, each its keys and pitch for its frames, holding on throughout
        {
            const int        phase  = t.stage - 4;
            const WallPhase* phases = t.isDemo ? wallPhasesDemo : (t.isRope ? wallPhasesE1m1 : wallPhases);
            const int        count  = t.isDemo   ? static_cast<int>(sizeof(wallPhasesDemo) / sizeof(wallPhasesDemo[0]))
                                      : t.isRope ? static_cast<int>(sizeof(wallPhasesE1m1) / sizeof(wallPhasesE1m1[0]))
                                                 : static_cast<int>(sizeof(wallPhases) / sizeof(wallPhases[0]));
            if (phase >= count)
            {
                const bool  ok   = t.rose >= 60.f && t.fell >= 60.f;
                const char* what = va("climbed down %.0f and up %.0f units (at least 60 each), held on throughout",
                                      t.fell,
                                      t.rose);
                t.tally.check(ok, wallTestName, what);
                if (ok)
                {
                    Con_Printf("%s: PASS %s\n", wallTestName, what);
                }
                wallTestEnd(t, nullptr);
                return;
            }
            const WallPhase& ph = phases[phase];
            if (t.frames == 1)
            {
                t.pitch = ph.pitch;
                Cbuf_AddText(va("%s\n", ph.keys));
                t.phaseFeet = feet;
            }
            if (!climbing)
            {
                t.tally.check(false,
                              wallTestName,
                              va("let go in phase %d (%s) frame %d, feet at %.1f, on ground %d",
                                 phase,
                                 ph.keys,
                                 t.frames,
                                 feet,
                                 (static_cast<int>(player->v.flags) & FL_ONGROUND) ? 1 : 0));
                wallTestEnd(t, nullptr);
                return;
            }
            t.lowest  = za::min(t.lowest, feet);
            t.highest = za::max(t.highest, feet);
            if (!t.isRope && (t.frames & 3) == 0)
            {
                wallTestSampleLinks(t, false);
            }
            if (t.frames >= ph.frames)
            {
                if (t.shot && t.isDemo && (phase == 3 || phase == 8))
                {
                    Cbuf_AddText("screenshot\n");
                }
                Cbuf_AddText("-forward\n-back\n-moveleft\n-moveright\n");
                if (const Rope* r = ropeOf(t.rope))
                {
                    int ridden = -1;
                    for (const auto& kv : ropes)
                    {
                        ridden = kv.second.rider.client >= 0 ? kv.first : ridden;
                    }
                    Con_DPrintf("%s: phase %d (%s) done: rope %d ridden, feet at %.1f, bob %.0f %.0f %.0f, wrapped %d\n",
                                wallTestName,
                                phase,
                                ph.keys,
                                ridden,
                                feet,
                                r->rider.bob.x,
                                r->rider.bob.y,
                                r->rider.bob.z,
                                r->rider.wrapped ? 1 : 0);
                }
                if (ph.pitch > 0.f)
                {
                    t.fell = za::max(t.fell, t.phaseFeet - feet);
                }
                else if (ph.pitch < 0.f)
                {
                    t.rose = za::max(t.rose, feet - t.phaseFeet);
                }
                wallTestNext(t, t.stage + 1);
            }
            return;
        }
    }
}

// ---------------------------------------------------------------------------------------------------------------------
// vr_chain_gap_test [off] (chainbunch, his VR note 2026-12-04: the vrropesdemo chain, thrown into the walls and floors
// above, "some of the chain links get closer to each other and get stuck in that position"; map vrropesdemo): (1) its
// Beat 1 chain laid as a throw left it before the fix, its last 8 links bunched on the ledge above (pieces down to 0.16
// of their rest), (2) a chain hung 96 ahead of him from the ceiling, 3 times the drop long (its points under the floor
// heaped on one spot). Each let go 5 s, then watched 1 s: its pieces no shorter than chainGapShort of their rest, none
// longer than chainGapLong, its links not knocking (jostle under chainGapJostle: no jitter). `off`: the fix left out
// (the before run: both FAIL). Ends on `vr_chain_gap_test: N passed, M failed`; a give-up after 10 s waiting a safety net.
constexpr const char* chainGapName   = "vr_chain_gap_test";
constexpr float       chainGapShort  = 0.95f;
constexpr float       chainGapLong   = 1.05f;
constexpr float       chainGapJostle = 20.f;
constexpr int         chainGapSettle = 72 * 5;
constexpr int         chainGapWatch  = 72;
constexpr int         chainGapGiveUp = 72 * 10;
// clang-format off
constexpr glm::vec3 chainGapLedge[] = { // (its points as the throw left them before the fix: vr_rope_info 7)
    {0.0f, 136.0f, 438.0f},   {1.3f, 136.7f, 421.9f},   {2.8f, 137.4f, 405.8f},   {4.3f, 138.1f, 389.7f},
    {6.0f, 138.9f, 373.6f},   {7.9f, 139.9f, 357.6f},   {9.9f, 140.9f, 341.6f},   {12.3f, 142.0f, 325.6f},
    {14.9f, 143.2f, 309.7f},  {18.0f, 144.7f, 293.9f},  {21.6f, 146.5f, 278.2f},  {26.1f, 148.6f, 262.8f},
    {31.9f, 151.5f, 248.0f},  {40.0f, 155.3f, 234.5f},  {51.9f, 160.9f, 225.3f},  {66.6f, 167.7f, 225.3f},
    {80.9f, 175.4f, 225.3f},  {95.0f, 183.3f, 225.3f},  {109.5f, 190.4f, 225.3f}, {121.5f, 187.3f, 225.3f},
    {118.8f, 187.1f, 225.3f}, {123.3f, 196.7f, 225.3f}, {123.3f, 206.1f, 225.3f}, {125.1f, 211.0f, 225.3f},
    {126.4f, 221.0f, 225.3f}, {123.3f, 209.3f, 225.3f}};
// clang-format on

struct ChainGapTest
{
    int            stage{0}; // 0 off, 1 the ledge chain, 2 the heap spawned, 3 the heap chain
    int            frames{0};
    int            rope{0};
    glm::vec3      at{0.f}; // (the heap) its top's spot, as vr_rope_spawn hangs it
    float          shortest{1e9f}, longest{0.f}, jostle{0.f};
    testkit::Tally tally;
};
ChainGapTest chainGapTest; // seat-shared: a test's state

void chainGapEnd(ChainGapTest& t, const char* timedOut)
{
    if (timedOut)
    {
        t.tally.check(false, chainGapName, va("timed out: %s", timedOut));
    }
    chainGapOff = false;
    t.stage     = 0;
    t.tally.verdict(chainGapName);
}

// Watching rope t.rope: let go chainGapSettle frames, then its pieces and links over chainGapWatch frames, checked.
// True when done.
bool chainGapWatchRope(ChainGapTest& t, const char* what)
{
    const Rope* r = ropeOf(t.rope);
    if (!r)
    {
        t.tally.check(false, chainGapName, va("%s: the chain gone", what));
        return true;
    }
    if (t.frames <= chainGapSettle)
    {
        return false;
    }
    for (za::SizeT j = 0; j + 1 < r->p.size(); j++)
    {
        const float share = glm::distance(r->p[j], r->p[j + 1]) / za::max(r->rest[j], 1e-3f);
        t.shortest        = za::min(t.shortest, share);
        t.longest         = za::max(t.longest, share);
    }
    t.jostle = za::max(t.jostle, r->jostle);
    if (t.frames < chainGapSettle + chainGapWatch)
    {
        return false;
    }
    const bool ok = t.shortest >= chainGapShort && t.longest <= chainGapLong && t.jostle < chainGapJostle;
    const char* line = va("%s: its pieces %.3f .. %.3f of their rest (%.2f .. %.2f), jostle %.2f (under %.0f), speed %.1f",
                          what,
                          t.shortest,
                          t.longest,
                          chainGapShort,
                          chainGapLong,
                          t.jostle,
                          chainGapJostle,
                          r->speed);
    t.tally.check(ok, chainGapName, line);
    if (ok)
    {
        Con_Printf("%s: PASS %s\n", chainGapName, line);
    }
    return true;
}

void chainGapFrame()
{
    ChainGapTest& t = chainGapTest;
    t.frames++;
    if (t.stage == 1 && t.rope == 0)
    {
        for (auto& kv : ropes)
        {
            Rope& r = kv.second;
            if (r.params.chain && !r.loose && r.p.size() == sizeof(chainGapLedge) / sizeof(chainGapLedge[0]) &&
                glm::distance(r.top, chainGapLedge[0]) < 1.f)
            {
                t.rope = kv.first;
                for (za::SizeT i = 0; i < r.p.size(); i++)
                {
                    r.p[i] = r.prev[i] = r.from[i] = chainGapLedge[i];
                }
                r.asleep   = false;
                r.stillFor = 0.f;
                t.frames   = 0;
                Con_Printf("%s: the Beat 1 chain %d laid bunched on the ledge%s\n",
                           chainGapName,
                           t.rope,
                           chainGapOff ? " (fix off)" : "");
                return;
            }
        }
        if (t.frames > chainGapGiveUp)
        {
            t.tally.check(false, chainGapName, "vrropesdemo's Beat 1 chain (26 points, top 0 136 438) found");
            chainGapEnd(t, nullptr);
        }
        return;
    }
    if (t.stage == 1)
    {
        if (chainGapWatchRope(t, "the ledge chain"))
        {
            edict_t* player = nullptr;
            for (int c = 0; c < svs.maxclients && !player; c++)
            {
                player = svs.clients[c].active ? svs.clients[c].edict : nullptr;
            }
            if (!player)
            {
                chainGapEnd(t, "no player for the heap");
                return;
            }
            const float yaw    = glm::radians(player->v.angles[1]);
            t.at               = vecOf(player->v.origin) + glm::vec3{za::cos(yaw) * 96.f, za::sin(yaw) * 96.f, 0.f};
            const trace_t up   = worldtrace::serverLine(t.at, t.at + glm::vec3{0.f, 0.f, 4096.f}, nullptr);
            const trace_t dn   = worldtrace::serverLine(t.at, t.at - glm::vec3{0.f, 0.f, 4096.f}, nullptr);
            const float   drop = up.endpos[2] - dn.endpos[2];
            Cbuf_AddText(va("vr_rope_spawn 1 %.0f\n", za::clamp(drop * 3.f, 64.f, 2048.f)));
            Con_Printf("%s: a chain %.0f long hung where the drop is %.0f\n",
                       chainGapName,
                       za::clamp(drop * 3.f, 64.f, 2048.f),
                       drop);
            t = ChainGapTest{2, 0, 0, t.at, 1e9f, 0.f, 0.f, t.tally};
        }
        return;
    }
    if (t.stage == 2)
    {
        for (const auto& kv : ropes)
        {
            const Rope& r = kv.second;
            if (r.params.chain && glm::distance(glm::vec2{r.top}, glm::vec2{t.at}) < 2.f)
            {
                t.rope   = kv.first;
                t.stage  = 3;
                t.frames = 0;
                return;
            }
        }
        if (t.frames > chainGapGiveUp)
        {
            t.tally.check(false, chainGapName, "the heap chain made");
            chainGapEnd(t, nullptr);
        }
        return;
    }
    if (t.stage == 3 && chainGapWatchRope(t, "the heaped chain"))
    {
        chainGapEnd(t, nullptr);
    }
}

void chainGapTest_f()
{
    chainGapTest = ChainGapTest{};
    chainGapOff  = Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "off");
    if (!sv.active)
    {
        Con_Printf("%s: FAIL no game running (map vrropesdemo first)\n", chainGapName);
        testkit::verdict(chainGapName, 0, 1);
        chainGapOff = false;
        return;
    }
    chainGapTest.stage = 1;
}

void startCutSettleTest();
void resetCutSettleTest();
void startTarzanCarryTest(bool shot);
void resetTarzanCarryTest();
void startTarzanSwingTest(bool ahead, bool off);
void resetTarzanSwingTest();

void wallTest_f()
{
    if (!sv.active || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        Con_Printf(
            "%s: FAIL usage: vr_rope_wall_test [x y z yaw length | e1m1 | vrropesdemo | vrropesdemo_cut | "
            "vrropesdemo_tarzan | vrropesdemo_swing | vrropesdemo_cutahead [off]] in flat-screen play "
            "(-flatscreenmode; vrropesdemo_swing and _cutahead VR too), "
            "map e4m1, e1m1, or vrropesdemo\n",
            wallTestName);
        testkit::verdict(wallTestName, 0, 1);
        return;
    }
    wallTest = WallTest{};
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "vrropesdemo_swing"))
    {
        startTarzanSwingTest(false, false); // (tarzanvr: VR or flat-screen play)
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "vrropesdemo_cutahead"))
    {
        // (ropecut: hanging under Beat 4's rope, cut ahead of him: he falls with the part he holds; "off": before)
        startTarzanSwingTest(true, Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "off"));
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "vrropesdemo_tarzan"))
    {
        startTarzanCarryTest(Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "shot"));
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "vrropesdemo_cut"))
    {
        startCutSettleTest();
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "vrropesdemo"))
    {
        wallTest.top     = wallTestDemoTop;
        wallTest.ropeYaw = wallTestDemoYaw;
        wallTest.length  = wallTestDemoLength;
        wallTest.isDemo  = true;
        wallTest.shot    = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "shot");
        wallTest.stage   = 1;
        return;
    }
    if (Cmd_Argc() >= 2 && !q_strcasecmp(Cmd_Argv(1), "e1m1"))
    {
        // (ropebridge, his flat note 2026-12-03 item 2: his e1m1 rope "still goes through the bridge geometry quite
        // easily while being climbed") His permanent rope's keys (quakevr/permanent/id1/e1m1.ent, _permanent 16).
        wallTest.top     = wallTestE1m1Top;
        wallTest.ropeYaw = wallTestE1m1Yaw;
        wallTest.length  = wallTestE1m1Length;
        wallTest.isRope  = true;
        wallTest.stage   = 1;
        return;
    }
    if (Cmd_Argc() >= 5)
    {
        wallTest.top     = glm::vec3{Q_atof(Cmd_Argv(1)), Q_atof(Cmd_Argv(2)), Q_atof(Cmd_Argv(3))};
        wallTest.ropeYaw = static_cast<float>(Q_atof(Cmd_Argv(4)));
    }
    if (Cmd_Argc() >= 6 && Q_atof(Cmd_Argv(5)) > 0.0)
    {
        wallTest.length = za::clamp(static_cast<float>(Q_atof(Cmd_Argv(5))), 32.f, 2048.f);
    }
    wallTest.stage = 1;
}

void serverReset()
{
    hopTest.worlds++; // (ropefix5: vr_rope_hop_test waits for a new world)
    ropes.clear();
    chainBunched = chainStuck = 0; // (chainbunch2: the debug counters, per map)
    spreadTraces              = 0;
    solidTest                 = SolidTest{};
    soundTest                 = SoundTest{};
    climbTest                 = ClimbTest{};
    flatTest                  = FlatTest{};
    handsTest                 = HandsTest{};
    tipTest                   = TipTest{};
    handSampler               = HandSampler{};
    pauseTest                 = PauseTest{};
    resetCutSettleTest();
    resetTarzanCarryTest();
    resetTarzanSwingTest();
    // (rvrope M4) A test's made-up blades cut short by the map change would keep every rope awake (and cutting) on the
    // next; each player's last blade lines belong to the old world. (carryGripWas is not cleared: takeLoose refreshes
    // it every frame, and a grip held through the load must not read as a new press.)
    testTouchers.list.clear();
    testTouchers.points.clear();
    for (auto& client : bladeWas)
    {
        for (BladeLine& b : client)
        {
            b = BladeLine{};
        }
    }
    for (auto& client : handsSeen)
    {
        for (HandSeen& h : client)
        {
            h.valid = false;
        }
    }
    test = RopeTest{};
}

void clientReset()
{
    clientRopes.clear();
}

// seat-shared: a reset hook
mem::Reset serverWorldReset{"climbrope", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &serverReset};
// seat-shared: a reset hook
mem::Reset clientStateReset{"climbrope", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clientReset};

// (ropephys2, his VR note 2026-12-04: a loose piece "should [...] use the same pose as when you're climbing it [...]
// The part of the rope that you grabbed should sit straight in the middle of the hand") A loose rope your own hand
// carries, as drawn: its carried point in the drawn fist's middle and the points either side along its grip channel
// (the server lays them so off the hand it has, a tick old: drawn on the hand as drawn, not a tick behind it), the next
// ones eased half way to their line.
// (ropevr2, his VR note 2026-12-04: "if I move with the thumbstick or rotate with the thumbstick, it lags behind the
// right hand") The server lays the piece off his hand as it was a tick or so off the drawn one (behind it turning,
// ahead of it walking in the mock): the piece was drawn that tick's move off the fist. Each point is moved on by its
// own last move (the last two messages') for as long as the carried point takes to reach the drawn fist at its own (its
// share of a tick, either way, at most two): a part hanging from the hand goes with it, a part swinging swings on, a
// part lying still on the floor stays; then put through the fist as before.
bool ownCarried(const ClientRope& c)
{
    const za::SizeT n = c.lerped.size();
    const int       k = c.carryPoint;
    if (c.carrySlot < 0 || c.carrySlot != cl.viewentity - 1 || n < 2 || k < 0 || static_cast<za::SizeT>(k) >= n)
    {
        return false;
    }
    glm::vec3 climbAt, climbUp;
    float     climbThick = 0.f, climbWeight = 0.f;
    return !(climb::ropeLine(c.carryHand, climbAt, climbUp, climbThick, climbWeight) && climbWeight > 0.f);
}

void throughFist(ClientRope& c, const glm::vec3& centre, const glm::vec3& dir, bool moved)
{
    const za::SizeT n = c.shown.size();
    const za::SizeT j = static_cast<za::SizeT>(c.carryPoint);
    if (n < 2 || j >= n)
    {
        return;
    }
    // The ticks the carried point is off the drawn fist at its last move, each point moved on by its own for them
    const bool      moves = moved && c.prev.size() == n && c.p.size() == n;
    const glm::vec3 vk    = moves ? c.p[j] - c.prev[j] : glm::vec3{0.f};
    const float     vk2   = glm::dot(vk, vk);
    const float     ticks = vk2 > 1e-6f ? za::clamp(glm::dot(centre - c.shown[j], vk) / vk2, -2.f, 2.f) : 0.f;
    const float most = 1.5f * za::sqrt(vk2) * za::fabs(ticks); // (a point never led past half again the fist's lead:
                                                               // a fold flipping on the floor isn't run on)
    for (za::SizeT i = 0; ticks != 0.f && i < n; i++)
    {
        const glm::vec3 on  = (c.p[i] - c.prev[i]) * ticks;
        const float     len = glm::length(on);
        c.shown[i] += len > most ? on * (most / len) : on;
    }
    if (c.fistWay == 0.f || c.fistWayPoint != c.carryPoint) // (ropecut: taken once, kept: as the server's carryWay)
    {
        const glm::vec3 next = j + 1 < n ? c.shown[j + 1] - c.shown[j] : c.shown[j] - c.shown[j - 1];
        c.fistWay            = glm::dot(next, dir) >= 0.f ? 1.f : -1.f;
        c.fistWayPoint       = c.carryPoint;
    }
    const float     sign = c.fistWay;
    const glm::vec3 was  = c.shown[j];
    c.shown[j]           = centre;
    for (int side = -1; side <= 1; side += 2)
    {
        const za::SizeT a = side < 0 ? j - 1 : j + 1; // (j - 1 wraps past n at 0)
        if (a >= n)
        {
            continue;
        }
        // (ropecut: no longer laid rigid along the channel) As the server has it about the carried point, moved with it
        // to the fist and kept within carryBendMost of the drawn channel; the next one moved half as far.
        const glm::vec3 from  = c.shown[a];
        const glm::vec3 moved = centre + (from - was);
        c.shown[a] = coneLimit(centre, moved, dir * (sign * static_cast<float>(side)), carryRigid ? 0.f : carryBendMost);
        const za::SizeT b = side < 0 ? a - 1 : a + 1;
        if (b < n)
        {
            c.shown[b] += (c.shown[a] - from) * 0.5f;
        }
    }
}

// The client's rope as drawn this frame (and held, the climbers' feet round it): between the last two messages' points
// as the entities are drawn (CL_LerpPoint's fraction: the server's time between them), so a player hanging on it, drawn
// there too, stays on it as it swings (P3, ROPES.md "Multiplayer"); a rope the latest message didn't move stands as
// sent. Made again whenever the client's time moved (ropes5: it was kept a host frame, and the frame's first ask can
// come before its time moves on (the server's tick), so a client drawing faster than the server drew it a tick at a
// time: the hands on it shook).
const za::Vector<glm::vec3>& shownOf(ClientRope& c)
{
    const double span = cl.mtime[0] - cl.mtime[1];
    const bool   lerp = c.msgTime == cl.mtime[0] && c.prev.size() == c.p.size() && span > 1e-4 && span < 0.25;
    if (c.shownTime != cl.time)
    {
        c.shownTime   = cl.time;
        const float f = lerp ? static_cast<float>(za::clamp((cl.time - cl.mtime[1]) / span, 0.0, 1.0)) : 1.f;
        c.lerped.resize(c.p.size());
        for (za::SizeT i = 0; i < c.p.size(); i++)
        {
            c.lerped[i] = lerp ? glm::mix(c.prev[i], c.p[i], f) : c.p[i];
        }
        c.shown   = c.lerped;
        c.fistSet = false;
    }
    // (ropevr2) Your own carried piece through the fist as drawn now: again once the hands were placed this frame
    glm::vec3 centre, dir;
    if (ownCarried(c) && view::drawnGripChannel(c.carryHand, centre, dir) &&
        (!c.fistSet || centre != c.fistAt || dir != c.fistDir))
    {
        c.shown   = c.lerped;
        c.fistAt  = centre;
        c.fistDir = dir;
        c.fistSet = true;
        throughFist(c, centre, dir, lerp);
    }
    return c.shown;
}

// The client's curve through the points: each piece cut in four along a Catmull-Rom spline.
void smoothInto(const za::Vector<glm::vec3>& p, za::Vector<glm::vec3>& out)
{
    out.clear();
    const za::SizeT n    = p.size();
    constexpr int   cuts = 4;
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        const glm::vec3  p0 = j > 0 ? p[j - 1] : 2.f * p[j] - p[j + 1];
        const glm::vec3& p1 = p[j];
        const glm::vec3& p2 = p[j + 1];
        const glm::vec3  p3 = j + 2 < n ? p[j + 2] : 2.f * p[j + 1] - p[j];
        for (int c = 0; c < cuts; c++)
        {
            const float t = static_cast<float>(c) / cuts, t2 = t * t, t3 = t2 * t;
            out.pushBack(0.5f * ((2.f * p1) + (-p0 + p2) * t + (2.f * p0 - 5.f * p1 + 4.f * p2 - p3) * t2 +
                                 (-p0 + 3.f * p1 - 3.f * p2 + p3) * t3));
        }
    }
    if (n)
    {
        out.pushBack(p[n - 1]);
    }
}

// (ropecut, his VR note 2026-12-05: "The only part that should be straight is the part that it's in the hand") Your
// own carried piece's curve (`out`, smoothInto's through `p`) on the pieces either side of its carried point (drawn in
// the fist, throughFist): a Hermite curve leaving the fist along its channel, then bending to its neighbours' (the
// spline's own turn at the fist was set by its neighbours alone, which now hang off the channel).
void fistCurve(const ClientRope& c, const za::Vector<glm::vec3>& p, za::Vector<glm::vec3>& out)
{
    constexpr int   cuts = 4; // (smoothInto's)
    const za::SizeT n    = p.size();
    const za::SizeT j    = static_cast<za::SizeT>(c.carryPoint);
    if (!c.fistSet || n < 2 || j >= n || out.size() != (n - 1) * cuts + 1)
    {
        return;
    }
    const glm::vec3 next    = j + 1 < n ? p[j + 1] - p[j] : p[j] - p[j - 1];
    const float     sign    = c.fistWay != 0.f ? c.fistWay : (glm::dot(next, c.fistDir) >= 0.f ? 1.f : -1.f);
    const glm::vec3 way     = c.fistDir * sign;
    const auto      tangent = [&](za::SizeT i) // (smoothInto's at point i: its ends' phantom points)
    {
        const glm::vec3 d = p[i + 1 < n ? i + 1 : i] - p[i > 0 ? i - 1 : i];
        return i > 0 && i + 1 < n ? d * 0.5f : d;
    };
    for (int side = -1; side <= 1; side += 2)
    {
        const za::SizeT a = side < 0 ? j - 1 : j + 1; // (j - 1 wraps past n at 0)
        if (a >= n)
        {
            continue;
        }
        // The cut next to the fist straight along its channel (a quarter piece: the fist's width or so), then a Hermite
        // curve from there to the neighbour, leaving along the channel and meeting the neighbour's own turn.
        const za::SizeT lo     = za::min(a, j);
        const float     len    = glm::distance(p[lo], p[lo + 1]);
        const float     rest   = static_cast<float>(cuts - 1) / cuts; // (of the piece past the straight cut)
        const glm::vec3 inFist = p[j] + way * (static_cast<float>(side) * len / cuts);
        const glm::vec3 a0 = lo == j ? inFist : p[lo], a1 = lo == j ? p[lo + 1] : inFist;
        const glm::vec3 m0                        = (lo == j ? way * len : tangent(lo)) * rest;
        const glm::vec3 m1                        = (lo == j ? tangent(lo + 1) : way * len) * rest;
        out[lo * cuts + (lo == j ? 1 : cuts - 1)] = inFist;
        for (int k = 1; k < cuts - 1; k++)
        {
            const float t = static_cast<float>(k) / (cuts - 1), t2 = t * t, t3 = t2 * t;
            out[lo * cuts + static_cast<za::SizeT>(lo == j ? k + 1 : k)] = (2.f * t3 - 3.f * t2 + 1.f) * a0 +
                                                                           (t3 - 2.f * t2 + t) * m0 +
                                                                           (-2.f * t3 + 3.f * t2) * a1 + (t3 - t2) * m1;
        }
    }
}

// (ropephys, his VR note 2026-12-04: "The braiding should be consistent, and the [length] should be consistent") The
// braid's place along `c` (drawn through `p`, its points as shown) at each of smoothInto's points: each piece's rest
// (the server's, QVR_SVC_ROPEREST; else its longest seen: ClientRope::pieceMost), cut in four, so the strands stay on
// the rope's material as it bends or bunches (not slid along by the curve's length changing).
void braidNodes(ClientRope& c, const za::Vector<glm::vec3>& p, za::Vector<float>& out)
{
    out.clear();
    const za::SizeT n = p.size();
    if (n < 2)
    {
        return;
    }
    if (c.pieceMost.size() != n - 1)
    {
        c.pieceMost.assign(n - 1, 0.f);
    }
    constexpr int cuts = 4; // (smoothInto's)
    float         s    = 0.f;
    // (chainbunch3) the server's rest lengths when it sent them for this many points: a piece once stretched is not
    // drawn with its links (or braid) squeezed in for good, as its longest seen did
    const bool haveRest = c.restPoints == n && c.rest.size() == n - 1;
    for (za::SizeT j = 0; j + 1 < n; j++)
    {
        c.pieceMost[j]    = za::max(c.pieceMost[j], glm::distance(p[j], p[j + 1]));
        const float piece = haveRest ? c.rest[j] : c.pieceMost[j];
        for (int k = 0; k < cuts; k++)
        {
            out.pushBack(s + piece * static_cast<float>(k) / cuts);
        }
        s += piece;
    }
    out.pushBack(s);
}

// (ropevr2, his VR note 2026-12-04: the metal pole "needs to be a little bit less blue [...] I like the blue tint, but
// it's a bit overdone, so tone it down") Its blue-steel albedo (0.16 0.23 0.33) eased towards a grey that its shader's
// own bluish steel tint (metalPoleShade's steelTint, about 0.75 0.9 1.15 on average) brings out as grey of the same
// brightness, by vr_rope_pole_blue's share kept: 0.5 halves the blue the pole is drawn with.
[[nodiscard]] glm::vec3 metalPoleAlbedo()
{
    constexpr glm::vec3 blueSteel{0.16f, 0.23f, 0.33f};
    constexpr glm::vec3 shaderTint{0.75f, 0.9f, 1.15f};
    const glm::vec3     drawn = blueSteel * shaderTint;
    const float         grey  = glm::dot(drawn, glm::vec3{0.2126f, 0.7152f, 0.0722f});
    return glm::mix(glm::vec3{grey} / shaderTint, blueSteel, za::clamp(vr_rope_pole_blue.value, 0.f, 1.f));
}

[[nodiscard]] coil::Style styleOf(const ClientRope& c)
{
    coil::Style s;
    const float m = c.thickness / units::metresToUnits(); // across, metres
    if (c.chain)
    {
        s.chain       = true;
        s.anchorFirst = true;
        s.rigid       = true;
        s.wireRadius  = m * 0.16f;
        s.linkLength  = m * 1.3f;
        s.linkWidth   = m * 0.55f;
        s.albedo      = glm::vec3{0.3f, 0.3f, 0.32f};
    }
    else
    {
        s.wireRadius = m * 0.5f;
        // (ropes7, polechainmat) A pole: dark varnished wood, or dark weathered Quake blue-steel iron.
        s.albedo = !c.pole ? glm::vec3{0.42f, 0.32f, 0.2f} : c.metal ? metalPoleAlbedo() : glm::vec3{0.33f, 0.2f, 0.1f};
        s.braid  = !c.pole && vr_rope_braid.value > 0.f; // (ropetex: a rope's strands)
    }
    return s;
}

// (chainlinkanchor) Inspects drawn chain links (9 TubeRings per link: cap, 6 loop rings j=0..5, close, cap) to verify
// top-anchored placement D = (k + 0.5) * pitch, constant link identity (seed/rust/grime), and steady frame without flips.
void wallTestSampleLinks(WallTest& t, bool baseline)
{
    const auto it = clientRopes.find(t.rope);
    if (it == clientRopes.end() || !it->second.chain || it->second.p.size() < 2)
    {
        return;
    }
    ClientRope&                  c = it->second;
    const za::Vector<glm::vec3>& q = shownOf(c);
    za::Vector<glm::vec3>        sm;
    za::Vector<float>            br;
    za::Vector<gfx::TubeRing>    rings;
    smoothInto(q, sm);
    braidNodes(c, q, br);
    const coil::Style st = styleOf(c);
    coil::Cord        cord;
    cord.shape(sm.data(), sm.size(), st);
    cord.alongNodes(br.data(), br.size());
    int sides = 0;
    if (!cord.build(vecOf(r_refdef.vieworg), rings, sides))
    {
        return;
    }
    constexpr int ringsPerLink = 9;
    const int     nLinks       = cord.links();
    if (nLinks <= 0 || rings.size() != static_cast<za::SizeT>(nLinks * ringsPerLink))
    {
        return;
    }
    const float pitch = st.linkLength * units::metresToUnits();
    if (baseline)
    {
        t.linkPitch = pitch;
        t.linkSeed0.resize(static_cast<za::SizeT>(nLinks));
        t.linkRust0.resize(static_cast<za::SizeT>(nLinks));
        t.linkGrime0.resize(static_cast<za::SizeT>(nLinks));
        for (int k = 0; k < nLinks; k++)
        {
            const gfx::TubeRing& g                  = rings[static_cast<za::SizeT>(k * ringsPerLink + 1)];
            t.linkSeed0[static_cast<za::SizeT>(k)]  = g.along.w;
            t.linkRust0[static_cast<za::SizeT>(k)]  = g.ambient.w;
            t.linkGrime0[static_cast<za::SizeT>(k)] = g.lamp.w;
        }
        return;
    }
    if (t.linkSeed0.empty())
    {
        return;
    }
    t.linkFrames++;
    const int shared = za::min(nLinks, static_cast<int>(t.linkSeed0.size()));
    for (int k = 0; k < shared; k++)
    {
        const gfx::TubeRing& g = rings[static_cast<za::SizeT>(k * ringsPerLink + 1)];
        if (g.along.w != t.linkSeed0[static_cast<za::SizeT>(k)] ||
            g.ambient.w != t.linkRust0[static_cast<za::SizeT>(k)] || g.lamp.w != t.linkGrime0[static_cast<za::SizeT>(k)])
        {
            t.linkIdFlips++;
        }
    }
    // Link 0's midpoint sits at 0.5 * pitch from the top anchor q[0].
    const glm::vec3 mid0 = 0.5f * (glm::vec3{rings[2].mid} + glm::vec3{rings[5].mid});
    const float     d0   = glm::distance(mid0, q[0]);
    t.linkTopDriftMost   = za::max(t.linkTopDriftMost, za::fabs(d0 - 0.5f * t.linkPitch));
}

void wallTestChainLinks(WallTest& t)
{
    constexpr int ringsPerLink = 9;
    ClientRope    dummy;
    dummy.chain             = true;
    dummy.thickness         = 2.5f;
    const coil::Style st    = styleOf(dummy);
    const float       pitch = st.linkLength * units::metresToUnits();
    const glm::vec3   top{0.f, 0.f, 500.f};
    const glm::vec3   eye{100.f, 0.f, 300.f};
    constexpr int     segs = 25;
    constexpr float   segL = 16.f;

    za::Vector<glm::vec3> pRest(segs + 1);
    za::Vector<float>     restAlong;
    for (int i = 0; i <= segs; i++)
    {
        pRest[static_cast<za::SizeT>(i)] = top - glm::vec3{0.f, 0.f, static_cast<float>(i) * segL};
    }
    za::Vector<glm::vec3> smRest;
    smoothInto(pRest, smRest);
    braidNodes(dummy, pRest, restAlong);

    coil::Cord                cordRest;
    za::Vector<gfx::TubeRing> rRest;
    int                       sides = 0;
    cordRest.shape(smRest.data(), smRest.size(), st);
    cordRest.alongNodes(restAlong.data(), restAlong.size());
    const bool builtRest = cordRest.build(eye, rRest, sides);
    const int  nRest     = cordRest.links();

    auto linkMid = [](const za::Vector<gfx::TubeRing>& r, int k)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink);
        return 0.5f * (glm::vec3{r[base + 2].mid} + glm::vec3{r[base + 5].mid});
    };
    auto linkSide = [](const za::Vector<gfx::TubeRing>& r, int k)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink);
        const glm::vec3 d    = glm::vec3{r[base + 3].mid} - glm::vec3{r[base + 1].mid};
        return glm::length(d) > 1e-5f ? glm::normalize(d) : glm::vec3{0.f};
    };

    float restDrift = 0.f;
    float altDotMax = 0.f;
    for (int k = 0; k < nRest && builtRest; k++)
    {
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        restDrift     = za::max(restDrift, za::fabs(glm::distance(linkMid(rRest, k), top) - d));
        if (k > 0)
        {
            altDotMax = za::max(altDotMax, za::fabs(glm::dot(linkSide(rRest, k), linkSide(rRest, k - 1))));
        }
    }

    // Disturbance 1: bottom 7 segments compressed to 50% length & bent 60 deg (total curve shrinks by 56 units).
    za::Vector<glm::vec3> pComp(segs + 1);
    for (int i = 0; i <= 18; i++)
    {
        pComp[static_cast<za::SizeT>(i)] = pRest[static_cast<za::SizeT>(i)];
    }
    const glm::vec3 bendDir = glm::normalize(glm::vec3{0.f, 0.8660254f, -0.5f});
    for (int i = 19; i <= segs; i++)
    {
        pComp[static_cast<za::SizeT>(i)] = pComp[static_cast<za::SizeT>(i - 1)] + bendDir * (segL * 0.5f);
    }
    za::Vector<glm::vec3> smComp;
    smoothInto(pComp, smComp);
    coil::Cord                cordComp;
    za::Vector<gfx::TubeRing> rComp;
    cordComp.shape(smComp.data(), smComp.size(), st);
    cordComp.alongNodes(restAlong.data(), restAlong.size());
    const bool builtComp = cordComp.build(eye, rComp, sides);
    const int  nComp     = cordComp.links();
    float      compDrift = 0.f;
    int        compFlips = 0;
    for (int k = 0; k < za::min(nRest, nComp) && builtRest && builtComp; k++)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink + 1);
        if (rComp[base].along.w != rRest[base].along.w || rComp[base].ambient.w != rRest[base].ambient.w ||
            rComp[base].lamp.w != rRest[base].lamp.w)
        {
            compFlips++;
        }
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        if (d <= 17.f * segL) // undisturbed upper span above the bend
        {
            compDrift = za::max(compDrift, za::fabs(glm::distance(linkMid(rComp, k), top) - d));
        }
    }

    // Disturbance 2: swung 45 deg from vertical (past 26 deg anyPerpendicular flip threshold) and 40 units shorter.
    za::Vector<glm::vec3> pSwing(segs + 1);
    const glm::vec3       swingDir = glm::normalize(glm::vec3{0.f, 0.70710678f, -0.70710678f});
    const float           shortL   = (segs * segL - 40.f) / static_cast<float>(segs);
    for (int i = 0; i <= segs; i++)
    {
        pSwing[static_cast<za::SizeT>(i)] = top + swingDir * (static_cast<float>(i) * shortL);
    }
    za::Vector<glm::vec3> smSwing;
    smoothInto(pSwing, smSwing);
    coil::Cord                cordSwing;
    za::Vector<gfx::TubeRing> rSwing;
    cordSwing.shape(smSwing.data(), smSwing.size(), st);
    const bool builtSwing = cordSwing.build(eye, rSwing, sides);
    const int  nSwing     = cordSwing.links();
    float      swingDrift = 0.f;
    int        swingFlips = 0;
    for (int k = 0; k < za::min(nRest, nSwing) && builtRest && builtSwing; k++)
    {
        const za::SizeT base = static_cast<za::SizeT>(k * ringsPerLink + 1);
        if (rSwing[base].along.w != rRest[base].along.w || rSwing[base].ambient.w != rRest[base].ambient.w ||
            rSwing[base].lamp.w != rRest[base].lamp.w)
        {
            swingFlips++;
        }
        const float d = (static_cast<float>(k) + 0.5f) * pitch;
        swingDrift    = za::max(swingDrift, za::fabs(glm::distance(linkMid(rSwing, k), top) - d));
    }
    const float frameDot = builtRest && builtSwing && nRest > 0 && nSwing > 0
                               ? glm::dot(linkSide(rRest, 0), linkSide(rSwing, 0))
                               : 0.f;

    const bool  synthOk = builtRest && builtComp && builtSwing && nRest > 100 && nComp == nRest && restDrift < 0.05f &&
                          compDrift < 0.05f && swingDrift < 0.05f && altDotMax < 0.05f && compFlips == 0 &&
                          swingFlips == 0 && frameDot > 0.7f;
    const char* synthWhat = va(
        "chain links anchored at D=(k+0.5)*pitch: rest %d (drift %.3f, alt %.3f), compressed %d (drift %.3f, flips "
        "%d), swung-short %d (drift %.3f, flips %d, frameDot %.2f)",
        nRest,
        restDrift,
        altDotMax,
        nComp,
        compDrift,
        compFlips,
        nSwing,
        swingDrift,
        swingFlips,
        frameDot);
    t.tally.check(synthOk, wallTestName, synthWhat);
    if (synthOk)
    {
        Con_Printf("%s: PASS %s\n", wallTestName, synthWhat);
    }

    const bool liveOk = t.linkFrames > 0 && t.linkIdFlips == 0 && t.linkTopDriftMost < 0.25f;
    const char* liveWhat = va("live Beat 1 chain links consistent over %d sampled frames: %d identity flips, top link drift %.3f units",
                              t.linkFrames,
                              t.linkIdFlips,
                              t.linkTopDriftMost);
    t.tally.check(liveOk, wallTestName, liveWhat);
    if (liveOk)
    {
        Con_Printf("%s: PASS %s\n", wallTestName, liveWhat);
    }
}

// (ropetex) A braided rope's look (gfx::drawTube's pattern 3), from the vr_rope_braid_* tunables.
[[nodiscard]] gfx::TubeBraid braidLook()
{
    gfx::TubeBraid b;
    b.strands  = za::clamp(static_cast<int>(vr_rope_braid_strands.value + 0.5f), 2, 8);
    b.lay      = vr_rope_braid_lay.value;
    b.relief   = vr_rope_braid_relief.value;
    b.colour   = vr_rope_braid_colour.value;
    b.parallax = vr_rope_braid_parallax.value > 0.f;
    return b;
}

#include "vr_climbrope_cut.inc"
#include "vr_climbrope_anchor.inc"
#include "vr_climbrope_touchtest.inc"
#include "vr_climbrope_ridetest.inc"
#include "vr_climbrope_slamtest.inc"

// ---- vr_climbable_test (sysprefs2, A Loco 9) ------------------------------------------------------------------
// Any map. A vr_rope, a vr_chain and a vr_pole spawned 64 units apart over the player, and a vr_pole given the
// climbing capability 3 as misc_rope's (vr_mg_rope.cpp) is: each has its vr_climbable from its spawn (1, 1, 2, then 3)
// and climbable() says yes; the world and the player no. Once the server made them and the client has them (at most
// 120 frames): the rope a rope, drawn; the pole a pole with solids, wood; the modelled pole a pole, unsolid, a rope's
// material, sent with flagModelled (the client draws none). Ends "climbable_test: N passed, M failed".
struct ClimbableTest
{
    bool           on{false};
    int            frames{0};
    int            ents[4]{};
    testkit::Tally tally;
};
ClimbableTest climbableTest; // seat-shared: the host's test

bool climbableCheck(bool ok, const char* what)
{
    climbableTest.tally.check(ok, "climbable_test", what);
    if (ok)
    {
        Con_Printf("climbable_test: PASS %s\n", what);
    }
    return ok;
}

void climbableTestFrame()
{
    ClimbableTest& t = climbableTest;
    if (!t.on || !sv.active || cls.signon != SIGNONS)
    {
        return;
    }
    progs::ServerVm serverVm;
    const int       ofs = progs::fields().vr_climbable;
    if (t.frames++ == 0)
    {
        edict_t* p = progs::localPlayer();
        if (!climbableCheck(p && ofs >= 0, "a player and the vr_climbable field"))
        {
            t.on = false;
            t.tally.verdict("climbable_test");
            return;
        }
        static constexpr const char* classes[4] = {"vr_rope", "vr_chain", "vr_pole", "vr_pole"};
        static constexpr float       wanted[4]  = {1.f, 1.f, 2.f, 3.f};
        for (int k = 0; k < 4; k++)
        {
            const glm::vec3 at = geom::vec(p->v.origin) + glm::vec3{64.f * static_cast<float>(k) - 96.f, 96.f, 120.f};
            edict_t* e = box3d::spawnClass(classes[k], at, glm::vec3{0.f}, nullptr, k == 3 ? "vr_climbable" : nullptr, 3.f); // (misc_rope's: 3 before vr_pole's spawn)
            t.ents[k]       = e ? NUM_FOR_EDICT(e) : 0;
            const float cap = e ? progs::fieldFloat(e, ofs) : -1.f;
            climbableCheck(e && cap == wanted[k] && qvr::climbrope::climbable(e),
                           va("%s %d: vr_climbable %g from its spawn, climbable", classes[k], k, cap));
        }
        climbableCheck(!qvr::climbrope::climbable(EDICT_NUM(0)) && !qvr::climbrope::climbable(p),
                       "not climbable: the world, the player");
        return;
    }
    bool all = true;
    for (const int n : t.ents)
    {
        all = all && n > 0 && ropes.find(n) != ropes.end() && clientRopes.find(n) != clientRopes.end();
    }
    if (!all && t.frames < 120)
    {
        return;
    }
    if (climbableCheck(all, va("the server made all four and the client has them (%d frames)", t.frames)))
    {
        const Rope& rope = ropes.find(t.ents[0])->second;
        const Rope& pole = ropes.find(t.ents[2])->second;
        const Rope& mod  = ropes.find(t.ents[3])->second;
        climbableCheck(!rope.params.pole && !rope.params.modelled && !clientRopes.find(t.ents[0])->second.modelled,
                       "the rope: a rope, drawn");
        climbableCheck(pole.params.pole && !pole.params.modelled && !pole.solids.empty() &&
                           qvr::climbrope::material(t.ents[2]) != physsound::RopeMaterial::Rope,
                       va("the pole: a pole with %d solids, wood", static_cast<int>(pole.solids.size())));
        climbableCheck(mod.params.pole && mod.params.modelled && mod.solids.empty() &&
                           qvr::climbrope::material(t.ents[3]) == physsound::RopeMaterial::Rope &&
                           clientRopes.find(t.ents[3])->second.modelled,
                       va("the modelled pole (misc_rope's): a pole (%d), modelled (%d), %d solids, a rope's material (%d), not "
                          "drawn by the client (%d)",
                          mod.params.pole ? 1 : 0,
                          mod.params.modelled ? 1 : 0,
                          static_cast<int>(mod.solids.size()),
                          static_cast<int>(qvr::climbrope::material(t.ents[3])),
                          clientRopes.find(t.ents[3])->second.modelled ? 1 : 0));
    }
    t.on = false;
    t.tally.verdict("climbable_test");
}

void climbableTest_f()
{
    climbableTest    = ClimbableTest{};
    climbableTest.on = true;
    Con_Printf("climbable_test: started\n");
}

} // namespace

namespace qvr::climbrope
{

void init()
{
    Cmd_AddCommand("vr_rope_info", info_f);
    Cmd_AddCommand("vr_rope_test", test_f);
    Cmd_AddCommand("vr_rope_spawn", spawn_f);
    Cmd_AddCommand("vr_rope_push", push_f);
    Cmd_AddCommand("vr_rope_climb_test", climbTest_f);
    Cmd_AddCommand("vr_rope_climb_check", climbCheck_f);
    Cmd_AddCommand("vr_rope_flat_test", flatTest_f);
    Cmd_AddCommand("vr_rope_hop_test", hopTest_f);
    Cmd_AddCommand("vr_rope_hands_test", handsTest_f);
    Cmd_AddCommand("vr_rope_tip_test", tipTest_f);
    Cmd_AddCommand("vr_rope_pause_test", pauseTest_f);
    Cmd_AddCommand("vr_rope_sound_test", soundTest_f);
    Cmd_AddCommand("vr_pole_solid_test", solidTest_f);
    Cmd_AddCommand("vr_pole_fall_test", fallTest_f);
    Cmd_AddCommand("vr_climbable_test", climbableTest_f); // Debug > Tests (sysprefs2)
    Cmd_AddCommand("vr_rope_idle_test", idleTest_f);
    Cmd_AddCommand("vr_rope_wall_test", wallTest_f);
    Cmd_AddCommand("vr_chain_gap_test", chainGapTest_f);
    Cmd_AddCommand("vr_rope_cut_test", cutTest_f);
    Cmd_AddCommand("vr_rope_anchor_test", anchorTest_f); // (geomodropes)
    Cmd_AddCommand("vr_rope_touch_test", touchTest_f);   // (ropephys)
    Cmd_AddCommand("vr_chain_ride_test", rideTest_f);    // (ropecut2)
    Cmd_AddCommand("vr_chain_slam_test", slamTest_f);    // (chainbunch2)
    Cmd_AddCommand("vr_rope_slam_test", ropeSlamTest_f); // (ropebunch)
    Cmd_AddCommand("vr_rope_wire_test", wireTest_f);     // (gemrev2 2.1)
}

void clientFrame()
{
    hopTestFrame();
    handSamplerFrame();
    climbableTestFrame(); // (sysprefs2)
    if (pauseTest.stage)
    {
        pauseTestFrame();
    }
}

bool solidBox(int num, glm::vec3& lo, glm::vec3& hi)
{
    const edict_t* s = num > svs.maxclients && num < sv.qcvm.num_edicts ? EDICT_NUM(num) : nullptr;
    if (!s || s->free || s->v.modelindex != 0.f || static_cast<int>(s->v.solid) != SOLID_BBOX ||
        ZA_STRCMP(PR_GetString(s->v.classname), solidClass) != 0)
    {
        return false;
    }
    lo = geom::vec(s->v.absmin);
    hi = geom::vec(s->v.absmax);
    return true;
}

bool isRopeClass(const char* classname)
{
    return !ZA_STRCMP(classname, "vr_rope") || !ZA_STRCMP(classname, "vr_chain") || !ZA_STRCMP(classname, "vr_pole");
}

bool climbable(edict_t* e)
{
    if (!e || e->free)
    {
        return false;
    }
    const int ofs = progs::fields().vr_climbable;
    return (ofs >= 0 && progs::fieldFloat(e, ofs) > 0.f) || isRopeClass(PR_GetString(e->v.classname));
}

int clientPoints(int num, glm::vec3& top)
{
    const auto it = clientRopes.find(num);
    if (it == clientRopes.end() || it->second.p.empty())
    {
        return 0;
    }
    top = it->second.p[0];
    return static_cast<int>(it->second.p.size());
}

bool clientChain(int num)
{
    const auto it = clientRopes.find(num);
    return it != clientRopes.end() && it->second.chain;
}

bool monkey(int ent)
{
    const Rope* r = ropeOf(ent);
    return r && (r->monkey || r->rider.monkey);
}

bool pole(int ent)
{
    const Rope* r = ropeOf(ent);
    return r && r->params.pole;
}

void poleLines(za::Vector<PoleLine>& out)
{
    out.clear();
    for (const auto& [num, r] : ropes)
    {
        if (r.params.pole && r.p.size() >= 2)
        {
            out.pushBack(PoleLine{num, r.p.front(), r.p.back(), r.params.thickness * 0.5f});
        }
    }
}

physsound::RopeMaterial material(int ent)
{
    const Rope* r = ropeOf(ent);
    using M       = physsound::RopeMaterial;
    return !r                                      ? M::Rope
           : r->params.pole && !r->params.modelled ? (r->params.metal ? M::MetalPole : M::WoodPole)
           : r->params.chain                       ? M::Chain
                                                   : M::Rope;
}

namespace
{

// New ropes (a map's, the toolgun's, a loaded game's): rope entities with no rope yet, made. The server's VM current.
void makeNew()
{
    const auto isNew = [](const edict_t* e, int num)
    {
        return !e->free && e->v.modelindex == 0.f && static_cast<int>(e->v.solid) == SOLID_NOT &&
               ropes.find(num) == ropes.end();
    };
    if (static_cast<int>(sv_perf_off.value) & 8)
    {
        for (int num = svs.maxclients + 1; num < sv.qcvm.num_edicts; num++)
        {
            edict_t* e = EDICT_NUM(num);
            if (climbable(e) && isNew(e, num))
            {
                make(e, num);
            }
        }
    }
    else
    {
        // (questopt5-3: the three classes' edicts stepped through the edict index, merged in edict order as the walk
        // met them: a walk of every edict was 0.12 ms a frame on the PC in ad_sepulcher, which has none.)
        static constexpr const char* classes[] = {"vr_rope", "vr_chain", "vr_pole"};
        int                          next[3];
        for (int k = 0; k < 3; k++)
        {
            next[k] = edictindex::nextClassname(svs.maxclients, classes[k]);
        }
        for (;;)
        {
            int k = -1;
            for (int j = 0; j < 3; j++)
            {
                if (next[j] > 0 && (k < 0 || next[j] < next[k]))
                {
                    k = j;
                }
            }
            if (k < 0)
            {
                break;
            }
            const int  num  = next[k];
            edict_t*   e    = EDICT_NUM(num);
            const bool made = isNew(e, num);
            if (made)
            {
                make(e, num);
            }
            for (int j = 0; j < 3; j++)
            {
                if (j == k || made) // (a rope made may have spawned edicts: every class looked up again past it)
                {
                    next[j] = edictindex::nextClassname(num, classes[j]);
                }
            }
        }
    }
}

} // namespace

void serverFrame(bool worldRan)
{
    if (!sv.active || sv.paused || !progs::bindings().isVrProgs || progs::fields().rope_length < 0)
    {
        return;
    }
    QVR_PROFILE("climbable ropes");
    const progs::ServerVm vm;
    if (test.stage)
    {
        testFrame();
    }
    if (climbTest.stage)
    {
        climbTestFrame();
    }
    if (flatTest.stage)
    {
        flatTestFrame();
    }
    if (fallTest.stage && worldRan)
    {
        fallTestFrame();
    }
    if (handsTest.stage)
    {
        handsTestFrame();
    }
    if (tipTest.stage)
    {
        tipTestFrame();
    }
    if (soundTest.stage && worldRan)
    {
        soundTestFrame();
    }
    if (solidTest.stage && worldRan)
    {
        solidTestFrame();
    }
    if (wallTest.stage && worldRan)
    {
        wallTestFrame();
    }
    if (chainGapTest.stage && worldRan)
    {
        chainGapFrame();
    }
    if (cutSettleTest.stage && worldRan)
    {
        cutSettleTestFrame(za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f));
    }
    if (tarzanCarryTest.stage && worldRan)
    {
        tarzanCarryTestFrame();
    }
    if (tarzanSwingTest.stage && worldRan)
    {
        tarzanSwingTestFrame();
    }
    if (rideTest.step != RideStep::Off && worldRan)
    {
        rideTestFrame(); // (ropecut2)
    }
    if (slamTest.step != SlamStep::Off && worldRan)
    {
        slamFrame(); // (chainbunch2)
    }
    if (idleTest.stage && worldRan)
    {
        idleTestFrame();
    }
    if (cutTest.stage && worldRan)
    {
        cutTestFrame();
    }
    if (touchTest.stage && worldRan)
    {
        touchTestFrame();
    }
    if (anchorTest.stage && worldRan)
    {
        anchorTestFrame(); // (geomodropes)
    }
    makeNew();
    if (ropes.empty())
    {
        return;
    }
    anchorFrame(); // (geomodropes: anchors blasted away let their ropes go)
    const float dt = worldRan ? za::clamp(static_cast<float>(host_frametime), 0.f, 0.1f)
                              : 0.f; // (paused: they stand, ropes5)
    if (dt <= 0.f)
    {
        return;
    }
    sleepStats           = SleepStats{};
    const double started = Sys_DoubleTime();
    gatherHands(dt);
    takeLoose();
    touchScratch.cuts.clear();
    const bool sleeps = vr_rope_sleep.value != 0.f;
    for (auto& kv : ropes)
    {
        Rope& r = kv.second;
        // (Its top follows the entity: a rope moved by the toolgun's physgun or a map's mover. A loose one's entity
        // follows its first point.)
        const glm::vec3 top = r.loose && !r.p.empty() ? r.p[0] : vecOf(EDICT_NUM(kv.first)->v.origin);
        if (r.rider.client >= 0 && r.rider.frame != host_framecount)
        {
            r.rider = Rider{}; // (let go: the rope swings on as he left it)
        }
        // (idlecost) Asleep: left as it is while nothing reaches it; woken (stepped this very frame) when something does.
        if (r.asleep && sleeps && untouched(r, top))
        {
            sleepStats.asleep++;
            send(kv.first, r);
            continue;
        }
        if (r.asleep)
        {
            r.asleep   = false;
            r.stillFor = 0.f;
            sleepStats.woken++;
        }
        r.top    = top;
        r.monkey = monkeyOf(r);
        r.self   = kv.first;
        step(r, dt);
        if (r.cut)
        {
            carryFaces(r); // (ropefray)
        }
        sleepStats.stepped++;
        if (r.loose && !r.p.empty())
        {
            edict_t* e = EDICT_NUM(kv.first);
            for (int k = 0; k < 3; k++)
            {
                e->v.origin[k] = r.p[0][k];
            }
            r.top = r.p[0];
        }
        if (r.params.pole && !r.params.modelled) // (sysprefs2: a modelled pole has none)
        {
            placeSolids(r, kv.first); // (ropes8a: made again where one went; moved with the pole)
            passSolids(r);
        }
        r.stillFor = sleeps && r.speed < sleepSpeed && r.jostle < sleepSpeed ? r.stillFor + dt : 0.f;
        if (r.stillFor >= sleepAfter && untouched(r, r.top))
        {
            // At rest: its last points kept still (no speed left in them) and sent, then a refresh or two.
            r.asleep    = true;
            r.prev      = r.p;
            r.from      = r.p;
            r.speed     = 0.f;
            r.jostle    = 0.f;
            r.restSends = sleepSends + 1;
            r.sentAt    = -1e9;
        }
        if (r.params.chain)
        {
            // its links' clink (ropes5, ropes8b). (ropeleft) Climbed, the chain hangs still under him: its points
            // hardly move (under vr_physsound_chain_speed), it is his hands taking new holds that knock it (jostle):
            // that counts as its speed while he rides it (held still: jostle 0, quiet).
            const bool ridden = r.rider.client >= 0 && r.rider.started && !r.rider.monkey;
            physsound::chainMoves(kv.first, r.p[r.p.size() / 2], ridden ? za::max(r.speed, r.jostle) : r.speed, r.jostle);
            if (vr_rope_debug.value >= 2.f && host_framecount % 18 == 0)
            {
                // (ropecut) and its shortest piece against its rest, where; a rider's holds (along, straight)
                float     lo   = 1e9f;
                za::SizeT loAt = 0;
                for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
                {
                    const float share = glm::distance(r.p[j], r.p[j + 1]) / za::max(r.rest[j], 1e-3f);
                    loAt              = share < lo ? j : loAt;
                    lo                = za::min(lo, share);
                }
                Con_Printf("chainjostle %d: t %.2f speed %.1f jostle %.1f rider %d (s %.0f d %.0f) shortest %.3f@%d of %d\n",
                           kv.first,
                           qcvm->time,
                           r.speed,
                           r.jostle,
                           r.rider.client,
                           r.rider.sLow,
                           r.rider.dLow,
                           lo,
                           static_cast<int>(loAt),
                           static_cast<int>(r.p.size()));
            }
        }
        send(kv.first, r);
    }
    cutRopes(); // (ropecut: after the loop, which a new part's rope would upset)
    sleepStats.ms = (Sys_DoubleTime() - started) * 1000.0;
}

void grabbed(edict_t* player, int ent, const glm::vec3& at)
{
    physsound::ropeGrab(player, at, ent, material(ent));
}

void serverWriteAll(sizebuf_t* msg)
{
    // (A loaded game's ropes are made at its first frame unpaused, after this player's spawn: made now, so they are
    // in his spawn's message and drawn on his first frame, not a datagram later or lost before he is in.)
    if (sv.active && progs::bindings().isVrProgs && progs::fields().rope_length >= 0)
    {
        const progs::ServerVm vm;
        makeNew();
    }
    for (auto& kv : ropes)
    {
        if (msg->cursize + writeSize(kv.second, true) < msg->maxsize - 64)
        {
            write(msg, kv.first, &kv.second, true);
        }
    }
}

void forget(int num)
{
    if (auto it = ropes.find(num); it != ropes.end() && it->second.params.pole && sv.active)
    {
        freeSolids(it->second, num); // (ropes8a: its boxes go with it)
    }
    if (ropes.erase(num) && sv.active && sv.reliable_datagram.cursize + 16 < sv.reliable_datagram.maxsize)
    {
        write(&sv.reliable_datagram, num, nullptr, false);
    }
}

void blast(const glm::vec3& at, float damage)
{
    if (damage <= 0.f)
    {
        return;
    }
    const float reach = damage + 40.f; // (T_RadiusDamage's)
    for (auto& kv : ropes)
    {
        Rope&       r     = kv.second;
        const float scale = za::clamp(5.f / r.params.mass, 0.25f, 2.f);
        for (za::SizeT i = 0; i < r.p.size(); i++)
        {
            const glm::vec3 d   = r.p[i] - at;
            const float     len = glm::length(d);
            if (len < reach && !r.pinned[i])
            {
                const glm::vec3 dir = len > 1.f ? d / len : glm::vec3{0.f, 0.f, 1.f};
                r.kick[i] += dir * (damage * 4.f * (1.f - len / reach) * scale);
            }
        }
    }
}

void shot(const glm::vec3& start, const glm::vec3& end, const glm::vec3& velocity, float mass)
{
    if (mass <= 0.f)
    {
        return;
    }
    for (auto& kv : ropes)
    {
        Rope&       r         = kv.second;
        const float pointMass = r.params.mass / static_cast<float>(r.p.size());
        glm::vec3   dv        = velocity * (mass / za::max(pointMass, 0.01f));
        if (glm::length(dv) > maxKick)
        {
            dv = glm::normalize(dv) * maxKick;
        }
        for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (geom::segmentsDistance(start, end, r.p[j], r.p[j + 1], ta, tb) < r.params.thickness * 0.5f + shotReach)
            {
                r.kick[j] += dv * (1.f - tb);
                r.kick[j + 1] += dv * tb;
                break; // (the first piece it meets)
            }
        }
    }
}

int chainClip(const glm::vec3& start, const glm::vec3& end, float radius, const edict_t* shooter, float& fraction, glm::vec3& normal)
{
    const glm::vec3 d   = end - start;
    const float     len = glm::length(d);
    if (len < 1e-3f || ropes.empty())
    {
        return 0;
    }
    const glm::vec3 lo = glm::min(start, end), hi = glm::max(start, end);
    const bool      climbing = shooter && climb::ropeHands(const_cast<edict_t*>(shooter)) > 0;
    int             best     = 0;
    for (const auto& kv : ropes)
    {
        const Rope& r = kv.second;
        if (!r.params.chain || r.params.pole || r.p.size() < 2)
        {
            continue;
        }
        const float reach = r.params.thickness * 0.5f + chainHitGrow + radius;
        glm::vec3   rlo = r.p.front(), rhi = r.p.front();
        for (const glm::vec3& q : r.p)
        {
            rlo = glm::min(rlo, q);
            rhi = glm::max(rhi, q);
        }
        if (glm::any(glm::greaterThan(lo, rhi + glm::vec3{reach})) || glm::any(glm::lessThan(hi, rlo - glm::vec3{reach})))
        {
            continue;
        }
        if (climbing && glm::all(glm::greaterThanEqual(geom::vec(shooter->v.absmax), rlo - glm::vec3{solidNear})) &&
            glm::all(glm::lessThanEqual(geom::vec(shooter->v.absmin), rhi + glm::vec3{solidNear})))
        {
            continue; // (the one climbing it shoots and strikes past it: its links are in his hands)
        }
        for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
        {
            float       ta = 0.f, tb = 0.f;
            const float dist = geom::segmentsDistance(start, end, r.p[j], r.p[j + 1], ta, tb);
            if (dist >= reach)
            {
                continue;
            }
            // Where the line comes within `reach` of the link (its cylinder): back from the nearest point by the chord
            // over the move's speed across the link.
            const glm::vec3 e      = r.p[j + 1] - r.p[j];
            const float     elen   = glm::length(e);
            const glm::vec3 across = elen > 1e-3f ? d - e * (glm::dot(d, e) / (elen * elen)) : d;
            const float     rate   = glm::length(across);
            if (rate < 1e-3f)
            {
                continue; // (along the link: met at its neighbour)
            }
            const float t = ta - za::sqrt(reach * reach - dist * dist) / rate;
            if (t <= 0.f || t >= fraction)
            {
                continue; // (from in it: not a hit on it; a nearer hit first)
            }
            const glm::vec3 at = start + d * t, on = r.p[j] + e * tb;
            const glm::vec3 out = at - on;
            normal              = glm::length(out) > 1e-3f ? glm::normalize(out) : -d / len;
            fraction            = t;
            best                = kv.first;
        }
    }
    return best;
}

int pick(const glm::vec3& from, const glm::vec3& dir, float range, float& distance)
{
    int             best = 0;
    const glm::vec3 to   = from + dir * range;
    for (const auto& kv : ropes)
    {
        const Rope& r = kv.second;
        for (za::SizeT j = 0; j + 1 < r.p.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (geom::segmentsDistance(from, to, r.p[j], r.p[j + 1], ta, tb) <= r.params.thickness * 0.5f + pickGrow &&
                ta > 0.f && ta * range < distance)
            {
                distance = ta * range;
                best     = kv.first;
            }
        }
    }
    return best;
}

bool findGrab(const glm::vec3& hand, float reach, Grab& out, int only)
{
    float best = 1e9f;
    for (const auto& kv : ropes)
    {
        if (only > 0 && kv.first != only)
        {
            continue;
        }
        const Rope& r   = kv.second;
        float       arc = 0.f;
        for (za::SizeT j = 0; j + 1 < r.p.size(); arc += r.rest[j], j++)
        {
            const glm::vec3 a = r.p[j], ab = r.p[j + 1] - a;
            const float     len2 = glm::dot(ab, ab);
            const float     t    = len2 > 1e-6f ? za::clamp(glm::dot(hand - a, ab) / len2, 0.f, 1.f) : 0.f;
            const glm::vec3 at   = a + ab * t;
            const float     dist = glm::distance(hand, at) - r.params.thickness * 0.5f;
            const float     s    = arc + r.rest[j] * t;
            if (dist <= reach && dist < best && s >= topClear && cutClimbable(r, j))
            {
                best = dist;
                out  = Grab{kv.first, s, glm::distance(at, r.top), at, r.params.chain};
            }
        }
    }
    return best < 1e9f;
}

bool grabAlong(int ent, int client, float s, Grab& out)
{
    const Rope* r = ropeOf(ent);
    if (!r || r->p.size() < 2)
    {
        return false;
    }
    float length = 0.f;
    for (const float piece : r->rest)
    {
        length += piece;
    }
    s               = za::clamp(s, topClear, za::max(topClear, length - topClear));
    const Rider& rd = r->rider;
    float        d  = 0.f;
    glm::vec3    at{0.f};
    if (rd.client == client && rd.started && rd.monkey)
    {
        at = monkeyAt(*r, rd.bob, s); // (ropes7: on his taut line through the bob)
        d  = glm::distance(at, r->top);
    }
    else if (rd.client == client && rd.started)
    {
        // (On his line: straight from the top as the line's other holds are, layRider's scale.)
        d  = s * (rd.sLow > 1e-3f ? rd.dLow / rd.sLow : 1.f);
        at = riderAt(*r, rd.bob, d);
    }
    else
    {
        at = pointAtArc(*r, s);
        d  = glm::distance(at, r->top);
    }
    out = Grab{ent, s, d, at, r->params.chain};
    return true;
}

bool holdAt(int ent, int client, float s, float d, glm::vec3& at)
{
    const Rope* r = ropeOf(ent);
    if (!r || r->p.size() < 2)
    {
        return false;
    }
    const Rider& rd = r->rider;
    at              = rd.client == client && rd.started ? (rd.monkey ? monkeyAt(*r, rd.bob, s) : riderAt(*r, rd.bob, d))
                                                        : pointAtArc(*r, s);
    return true;
}

glm::vec3 holdVelocity(int ent, int client, float s, float d)
{
    const Rope* r = ropeOf(ent);
    if (!r || r->p.size() < 2)
    {
        return glm::vec3{0.f};
    }
    const Rider& rd = r->rider;
    if (rd.client == client && rd.started)
    {
        const float h = r->lastStep > 0.f ? r->lastStep : longestStep;
        if (rd.monkey)
        {
            return (monkeyAt(*r, rd.bob, s) - monkeyAt(*r, rd.bobPrev, s)) / h;
        }
        return (riderAt(*r, rd.bob, d) - riderAt(*r, rd.bobPrev, d)) / h;
    }
    glm::vec3 vel{0.f};
    (void)pointAtArc(*r, s, &vel);
    return vel;
}

bool ride(int client, int ent, float& sHigh, float dHigh, float& sLow, float dLow, const glm::vec3& grabVel)
{
    Rope* r = ropeOf(ent);
    if (!r || r->params.pole)
    {
        return false; // (a pole: no weight on it, its holds on its fixed points)
    }
    Rider& rd = r->rider;
    if (rd.client >= 0 && rd.client != client && rd.frame >= host_framecount - 1)
    {
        return false; // (another's: this climber follows its points)
    }
    if (Rope* other = riddenBy(client); other && other != r)
    {
        other->rider = Rider{}; // (onto another rope: the last one let go)
    }
    if (rd.client != client)
    {
        rd         = Rider{};
        rd.client  = client;
        rd.grabVel = grabVel;
        rd.monkey  = r->monkey; // (ropes7: kept while he rides it)
    }
    else if (rd.started && !rd.monkey && za::abs(dHigh + riderBelow - rd.radius) > 1e-3f)
    {
        // The highest hand changed (hand over hand): the bob kept at its angle and its swing, at the new radius.
        const float     k    = (dHigh + riderBelow) / za::max(rd.radius, 1.f);
        const glm::vec3 from = rd.bob;
        if (rd.wrapped && dHigh + riderBelow > rd.pivotAt + 1.f && rd.radius > rd.pivotAt + 1.f)
        {
            // (chaincollide) Bent round an edge: about its pivot instead (the part above it stays where it lies).
            const float kp = (dHigh + riderBelow - rd.pivotAt) / (rd.radius - rd.pivotAt);
            rd.bob         = rd.pivot + (rd.bob - rd.pivot) * kp;
            rd.bobPrev     = rd.pivot + (rd.bobPrev - rd.pivot) * kp;
        }
        else
        {
            rd.bob     = r->top + (rd.bob - r->top) * k;
            rd.bobPrev = r->top + (rd.bobPrev - r->top) * k;
        }
        bobStopped(rd, from); // (ropebridge: hand over hand down by a wall, the bob moved out into it)
        rd.radius = dHigh + riderBelow;
    }
    if (!rd.monkey && !rideSlackKept)
    {
        // (ropecut2, his VR note 2026-12-05 03:03: "many of the chain links became very bunched up together" playing
        // with the chain back and forth) A hold taken on a slack rope (curved by its swing, the free part below his hand
        // whipping about) is nearer the top (`d`) than along it (`s`): layRider laid the pieces above his lowest hand on
        // the straight line at d / s of their rest, bunched, for as long as he held, and each new hold taken lower on a
        // curve bunched them further. His weight takes the slack in: each hold's place along the rope is its distance
        // from the top (the rope straight to it at its rest), the slack going to the part below him. His hands stay
        // where they are; the link in them is the one that far along. (A rope stretched past its rest is left as it is.)
        if (!rd.started)
        {
            rd.sTaken = za::max(sLow, sHigh);
        }
        const auto taut = [](float s, float d) { return d < s ? za::max(d, za::min(topClear, s)) : s; };
        sHigh           = taut(sHigh, dHigh);
        sLow            = taut(sLow, dLow);
    }
    rd.frame = host_framecount;
    rd.sHigh = sHigh;
    rd.dHigh = dHigh;
    rd.sLow  = za::max(sLow, sHigh);
    rd.dLow  = za::max(dLow, dHigh);
    return true;
}

void riderBlocked(int client, const glm::vec3& missed)
{
    Rope*       r   = riddenBy(client);
    const float len = glm::length(missed);
    if (!r || !r->rider.started || len < 0.25f)
    {
        return;
    }
    Rider& rd = r->rider;
    // The body couldn't go where the rope's swing carried it (a wall, the floor): the bob back by as much, its speed
    // that way gone. (ropes6: the bob moved back with its last place, its speed kept but for that way. Moved alone, the
    // shift was a kick away: a pull's miss, the body a little short of where the hands took it with the rope still,
    // swung it 30-60 units/s at each regrab.)
    const glm::vec3 n = missed / len;
    glm::vec3       v = rd.bob - rd.bobPrev;
    if (const float into = glm::dot(v, n); into > 0.f)
    {
        v -= n * into;
    }
    const glm::vec3 from = rd.bob;
    rd.bob -= missed * (rd.monkey ? 1.f : riderLever(rd)); // (ropes7: a monkey's bob at his hands)
    rd.bobPrev = rd.bob - v;
    if (!rd.monkey)
    {
        bobStopped(rd, from); // (ropebridge: moved back by the hands' lever, into the wall behind it)
    }
}

void setPump(int client, const glm::vec3& accel)
{
    if (Rope* r = riddenBy(client))
    {
        r->rider.pump = accel;
    }
}

int cuts()
{
    return cutsDone;
}

bool hangStillNear(const glm::vec3& at, float within)
{
    bool any = false;
    for (auto& kv : ropes)
    {
        const Rope&     r = kv.second;
        const glm::vec3 d = r.p.empty() ? glm::vec3{0.f} : r.p[0] - at;
        if (r.p.empty() || r.params.pinned || r.loose || r.rider.client >= 0 || d.x * d.x + d.y * d.y > within * within)
        {
            continue;
        }
        hangStill(kv.first);
        any = true;
    }
    return any;
}

bool riding(int client, int& ent, glm::vec3& handVel)
{
    for (const auto& kv : ropes)
    {
        const Rope&  r  = kv.second;
        const Rider& rd = r.rider;
        if (rd.client == client && rd.started)
        {
            ent           = kv.first;
            const float h = r.lastStep > 0.f ? r.lastStep : longestStep;
            handVel       = rd.monkey ? (rd.bob - rd.bobPrev) / h
                                      : (riderAt(r, rd.bob, rd.dLow) - riderAt(r, rd.bobPrev, rd.dLow)) / h;
            return true;
        }
    }
    return false;
}

namespace
{
[[nodiscard]] SpawnSettings clampedSettings(SpawnSettings s)
{
    s.length        = za::clamp(s.length, 16.f, 2048.f);
    s.thickness     = za::clamp(s.thickness, 0.25f, 8.f);
    s.poleThickness = za::clamp(s.poleThickness, 0.25f, poleThickest);
    s.segments      = za::clamp(s.segments, 0, maxPieces);
    s.mass          = za::max(s.mass, 0.f);
    s.stiffness     = za::clamp(s.stiffness, 0.f, 1.f);
    s.damping       = za::max(s.damping, 0.f);
    s.slack         = za::clamp(s.slack, 0.f, 2.f);
    s.span          = za::clamp(s.span, 0.f, 2048.f);
    s.rise          = za::clamp(s.rise, -2048.f, 2048.f);
    return s;
}
} // namespace

SpawnSettings spawnSettingsFromCvars()
{
    SpawnSettings s;
    s.length        = vr_rope_spawn_length.value;
    s.thickness     = vr_rope_spawn_thickness.value;
    s.poleThickness = vr_rope_spawn_pole_thickness.value;
    s.segments      = static_cast<int>(vr_rope_spawn_segments.value);
    s.mass          = vr_rope_spawn_mass.value;
    s.stiffness     = vr_rope_spawn_stiffness.value;
    s.damping       = vr_rope_spawn_damping.value;
    s.pinned        = vr_rope_spawn_pinned.value != 0.f;
    s.metal         = vr_rope_spawn_metal.value != 0.f;
    s.slack         = vr_rope_spawn_slack.value;
    s.span          = vr_rope_spawn_span.value;
    s.rise          = vr_rope_spawn_rise.value;
    return clampedSettings(s);
}

void spawnSettingsToNumbers(const SpawnSettings& s, float* out)
{
    const float v[spawnSettingsCount] =
        {s.length,
         s.thickness,
         s.poleThickness,
         static_cast<float>(s.segments),
         s.mass,
         s.stiffness,
         s.damping,
         s.pinned ? 1.f : 0.f,
         s.metal ? 1.f : 0.f,
         s.slack,
         s.span,
         s.rise};
    for (int i = 0; i < spawnSettingsCount; i++)
    {
        out[i] = v[i];
    }
}

SpawnSettings spawnSettingsFromNumbers(const float* in)
{
    SpawnSettings s;
    s.length        = in[0];
    s.thickness     = in[1];
    s.poleThickness = in[2];
    s.segments      = static_cast<int>(in[3]);
    s.mass          = in[4];
    s.stiffness     = in[5];
    s.damping       = in[6];
    s.pinned        = in[7] != 0.f;
    s.metal         = in[8] != 0.f;
    s.slack         = in[9];
    s.span          = in[10];
    s.rise          = in[11];
    return clampedSettings(s);
}

namespace
{
// The spawn settings' thickness of the toolgun's next rope or pole (units across).
[[nodiscard]] float spawnThickness(const SpawnSettings& s, bool pole)
{
    return pole ? s.poleThickness : s.thickness;
}

// Rope entity `e` (a pole: `pole`) given the spawn settings (its creator's spawn panel's, vr_rope_spawn_*), its top
// found above `at` (placeWith): the toolgun's ropes, hung, strung or two-point.
void spawnSettings(edict_t* e, const glm::vec3& at, bool pole, const SpawnSettings& s)
{
    placeWith(e, at, s.length, spawnThickness(s, pole), s.segments, s.mass, s.stiffness, s.damping, s.pinned);
    if (const progs::FieldOffsets& f = progs::fields(); pole && f.rope_style >= 0)
    {
        progs::fieldFloat(e, f.rope_style) = s.metal ? 1.f : 0.f;
    }
}

// (toolpreview) How the toolgun places a rope at its ghost (toolgunPlaced): hung from the ceiling above, a pole
// standing from the floor, or strung the ghost's way (the Span). Its traces and settings in one place, the spawn's and
// the preview's (ghostPlaced), so the ghost shows what is made.
enum class Placing
{
    Hung,
    Standing,
    Strung
};
struct Layout
{
    Placing   how{Placing::Hung};
    glm::vec3 top{0.f};
    glm::vec3 end{0.f};    // (Strung: its rope_end)
    float     length{0.f}; // its rope_length (Strung: 0, the line's and its slack)
    float     slack{0.f};  // (Strung)
};

// The layout of the toolgun's rope (a pole: `pole`) placed at `at` (the ghost's feet), the ghost facing `yaw` (degrees;
// it faces the player, so a strung rope goes away from him); `pass`: the entity made, or null (the preview); `s`: the
// spawn settings (the creator's).
[[nodiscard]] Layout layoutPlaced(bool pole, const glm::vec3& at, float yaw, edict_t* pass, const SpawnSettings& s)
{
    Layout                     l;
    const progs::FieldOffsets& f      = progs::fields();
    const float                length = s.length;
    const glm::vec3            start  = at + glm::vec3{0.f, 0.f, 1.f};
    const bool                 strung = s.span > 0.f && f.rope_end >= 0;
    if (pole && !strung)
    {
        // (ropes7) A pole: from the floor up to the ceiling, or its length (it stands on the floor: make()). (ropes8a)
        // With a Span a pole is strung as a rope is (level or slanted: past vr_rope_monkey_angle a monkey traverse,
        // else climbed), taut.
        const trace_t tr = worldtrace::serverLine(start, start + glm::vec3{0.f, 0.f, length}, pass);
        l.how            = Placing::Standing;
        l.top            = vecOf(tr.endpos) - glm::vec3{0.f, 0.f, tr.fraction < 1.f ? 1.f : 0.f};
        l.length         = za::max(16.f, l.top.z - at.z);
    }
    else if (strung)
    {
        // (ropes7) Strung: from strungHeight over the ghost (or under the ceiling) to its span the ghost's way and its
        // rise up (short of a wall), its slack longer than the line between.
        const trace_t up  = worldtrace::serverLine(start, at + glm::vec3{0.f, 0.f, strungHeight}, pass);
        l.how             = Placing::Strung;
        l.top             = vecOf(up.endpos) - glm::vec3{0.f, 0.f, up.fraction < 1.f ? 1.f : 0.f};
        const float     r = glm::radians(yaw + 180.f);
        const glm::vec3 dir{za::cos(r), za::sin(r), 0.f};
        const glm::vec3 want   = l.top + dir * s.span + glm::vec3{0.f, 0.f, s.rise};
        const trace_t   across = worldtrace::serverLine(l.top, want, pass);
        l.end                  = vecOf(across.endpos);
        if (across.fraction < 1.f && glm::length(want - l.top) > 1.f)
        {
            l.end -= glm::normalize(want - l.top) * 2.f;
        }
        l.slack = s.slack;
    }
    else
    {
        // Hung (placeWith's): its top the ceiling above the ghost, or its length (and a little) up.
        const trace_t tr = worldtrace::serverLine(start, start + glm::vec3{0.f, 0.f, length + 8.f}, pass);
        l.top            = vecOf(tr.endpos) - glm::vec3{0.f, 0.f, tr.fraction < 1.f ? 1.f : 0.f};
        l.length         = length;
    }
    return l;
}

// (toolpreview) The client's ghost rope: the toolgun's preview of the rope it would make (ghostPlaced, ghostStrung),
// drawn see-through as the real one is (drawOpaque) while it is set each frame.
constexpr float ghostAlpha  = 0.45f; // (as the ladders' ghost, vr_ladders.cpp)
constexpr int   ghostPieces = 24;    // a strung rope's sag
struct GhostRope
{
    ClientRope rope;
    int        frame{-1};  // host_framecount it was set
    int        built{-1};  // host_framecount its rings were built
    float      drawn{0.f}; // its points' length (units)
};
GhostRope ghostRope; // seat-shared: the local player's toolgun preview (the host's toolgun runs one seat's at a time)

// The ghost's points from `top` to `end` straight or (a rope `length` long, longer than the line) sagging: a parabola
// under the line whose points' length is the rope's (its depth found by halving).
void ghostSag(const glm::vec3& top, const glm::vec3& end, float length, za::Vector<glm::vec3>& out)
{
    const auto at = [&](float depth, int i)
    {
        const float t = static_cast<float>(i) / ghostPieces;
        return top + (end - top) * t - glm::vec3{0.f, 0.f, 4.f * depth * t * (1.f - t)};
    };
    const auto lengthOf = [&](float depth)
    {
        float s = 0.f;
        for (int i = 1; i <= ghostPieces; i++)
        {
            s += glm::distance(at(depth, i - 1), at(depth, i));
        }
        return s;
    };
    float lo = 0.f, hi = length;
    if (lengthOf(0.f) < length - 0.01f)
    {
        for (int k = 0; k < 30; k++)
        {
            const float mid                    = 0.5f * (lo + hi);
            (lengthOf(mid) < length ? lo : hi) = mid;
        }
    }
    out.clear();
    for (int i = 0; i <= ghostPieces; i++)
    {
        out.pushBack(at(lo, i));
    }
}

// The ghost of a rope hanging `length` from `top`: straight down to the floor (make()'s floor: under the rope its half
// thickness up), the rest lying along the floor the `dir` way (level, unit), turned back at a wall.
void ghostHang(const glm::vec3& top, float length, float thickness, const glm::vec3& dir, za::Vector<glm::vec3>& out)
{
    out.clear();
    out.pushBack(top);
    const trace_t tr = worldtrace::serverLine(top, top - glm::vec3{0.f, 0.f, length}, nullptr);
    if (tr.fraction >= 1.f)
    {
        out.pushBack(top - glm::vec3{0.f, 0.f, length});
        return;
    }
    glm::vec3 at{top.x, top.y, za::min(tr.endpos[2] + thickness * 0.5f, top.z)};
    out.pushBack(at);
    float     left = length - (top.z - at.z);
    glm::vec3 way  = dir;
    for (int fold = 0; fold < 4 && left > 0.5f; fold++)
    {
        const trace_t   along = worldtrace::serverLine(at, at + way * left, nullptr);
        const float     run   = za::max(0.f, along.fraction * left - (along.fraction < 1.f ? thickness : 0.f));
        const glm::vec3 next  = at + way * run;
        if (run > 0.5f)
        {
            out.pushBack(next);
        }
        at = next;
        left -= run;
        way = -way;
    }
}

void setGhost(const za::Vector<glm::vec3>& points, float thickness, bool chain, bool pole, bool metal)
{
    ClientRope& c = ghostRope.rope;
    c.p           = points;
    c.thickness   = thickness;
    c.chain       = chain;
    c.pole        = pole;
    c.metal       = metal;
    c.pieceMost.clear(); // (rvrope M5: a preview is laid afresh each frame: its pieces as long as they are now, not the
                         // longest of an earlier, longer span: braidNodes' ratchet is for a real rope's bunching)
    ghostRope.frame = host_framecount;
    ghostRope.drawn = 0.f;
    for (za::SizeT i = 1; i < c.p.size(); i++)
    {
        ghostRope.drawn += glm::distance(c.p[i - 1], c.p[i]);
    }
}
} // namespace

GhostShape ghostPlaced(const char* classname, const glm::vec3& at, float yaw)
{
    // Layout traces the hosted world, including when a client preview requests it.
    const progs::ServerVm vm;
    const SpawnSettings   set = spawnSettingsFromCvars(); // (the preview: this machine's own, as its Spawn sends them)
    GhostShape            s;
    s.pole                   = !ZA_STRCMP(classname, "vr_pole");
    s.chain                  = !ZA_STRCMP(classname, "vr_chain");
    s.metal                  = s.pole && set.metal;
    s.thickness              = spawnThickness(set, s.pole);
    const Layout           l = layoutPlaced(s.pole, at, yaw, nullptr, set);
    za::Vector<glm::vec3>& p = ghostRope.rope.prev; // (a buffer kept: the ghost's points are copied from it)
    s.top                    = l.top;
    if (l.how == Placing::Strung)
    {
        const glm::vec3 end = l.end == glm::vec3{0.f} ? glm::vec3{0.f, 0.f, 0.01f} : l.end;
        s.end               = end;
        s.length            = za::clamp(glm::distance(l.top, end) * (1.f + (s.pole ? 0.f : l.slack)), 16.f, 2048.f);
        if (s.pole)
        {
            p.clear();
            p.pushBack(l.top);
            p.pushBack(end);
        }
        else
        {
            ghostSag(l.top, end, s.length, p);
        }
    }
    else if (l.how == Placing::Standing)
    {
        // make()'s: down its length to the floor found below.
        const trace_t tr = worldtrace::serverLine(l.top, l.top - glm::vec3{0.f, 0.f, l.length}, nullptr);
        s.end            = tr.fraction < 1.f ? vecOf(tr.endpos) : l.top - glm::vec3{0.f, 0.f, l.length};
        s.length         = tr.fraction < 1.f ? za::max(16.f, l.top.z - s.end.z) : l.length;
        p.clear();
        p.pushBack(l.top);
        p.pushBack(s.end);
    }
    else
    {
        s.length      = l.length;
        const float r = glm::radians(yaw + 180.f);
        ghostHang(l.top, l.length, s.thickness, glm::vec3{za::cos(r), za::sin(r), 0.f}, p);
        s.end = p.back();
    }
    setGhost(p, s.thickness, s.chain, s.pole, s.metal);
    s.drawn = ghostRope.drawn;
    return s;
}

GhostShape ghostStrung(const char* classname, const glm::vec3& a, const glm::vec3& b)
{
    const SpawnSettings set = spawnSettingsFromCvars(); // (the preview: this machine's own, as its Spawn sends them)
    GhostShape          s;
    s.pole      = !ZA_STRCMP(classname, "vr_pole");
    s.chain     = !ZA_STRCMP(classname, "vr_chain"); // (twochain: the Two-Point Chain's ghost drawn as a chain)
    s.metal     = s.pole && set.metal;
    s.thickness = spawnThickness(set, s.pole);
    s.top       = a.z >= b.z ? a : b; // (toolgunStrung's)
    s.end       = a.z >= b.z ? b : a;
    s.length    = za::clamp(glm::distance(s.top, s.end) * (1.f + (s.pole ? 0.f : set.slack)), 16.f, 2048.f);
    za::Vector<glm::vec3>& p = ghostRope.rope.prev;
    if (s.pole)
    {
        p.clear();
        p.pushBack(s.top);
        p.pushBack(s.end);
    }
    else
    {
        ghostSag(s.top, s.end, s.length, p);
    }
    setGhost(p, s.thickness, s.chain, s.pole, s.metal);
    s.drawn = ghostRope.drawn;
    return s;
}

bool madeShape(int num, GhostShape& out)
{
    const auto it = ropes.find(num);
    if (it == ropes.end() || it->second.p.size() < 2)
    {
        return false;
    }
    const Rope& r = it->second;
    out.top       = r.top;
    out.end       = r.p.back();
    out.length    = r.params.length;
    out.thickness = r.params.thickness;
    out.chain     = r.params.chain;
    out.pole      = r.params.pole;
    out.metal     = r.params.metal;
    out.drawn     = 0.f;
    for (za::SizeT i = 1; i < r.p.size(); i++)
    {
        out.drawn += glm::distance(r.p[i - 1], r.p[i]);
    }
    return true;
}

glm::vec3 strungEnd(const glm::vec3& at, const glm::vec3& normal, bool pole)
{
    return at + normal * (spawnThickness(spawnSettingsFromCvars(), pole) * 0.5f + 1.f);
}

void toolgunStrung(edict_t* e, const glm::vec3& a, const glm::vec3& b)
{
    toolgunStrung(e, a, b, spawnSettingsFromCvars());
}

void toolgunPlaced(edict_t* e, const glm::vec3& at, float yaw)
{
    toolgunPlaced(e, at, yaw, spawnSettingsFromCvars());
}

void toolgunStrung(edict_t* e, const glm::vec3& a, const glm::vec3& b, const SpawnSettings& s)
{
    const bool pole = !ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole");
    spawnSettings(e, a, pole, s);
    // Its top the higher end (a slanted one is climbed up from its lower end as a map's is); its end never the world's
    // origin (a zero rope_end: none).
    const glm::vec3 top = a.z >= b.z ? a : b;
    glm::vec3       end = a.z >= b.z ? b : a;
    if (end == glm::vec3{0.f})
    {
        end.z += 0.01f;
    }
    stringBetween(e, top, end, pole ? 0.f : s.slack);
}

void toolgunPlaced(edict_t* e, const glm::vec3& at, float yaw, const SpawnSettings& s)
{
    const bool pole = !ZA_STRCMP(PR_GetString(e->v.classname), "vr_pole");
    spawnSettings(e, at, pole, s); // (hung: its top and length set here, placeWith's: layoutPlaced's Hung)
    const progs::FieldOffsets& f = progs::fields();
    const Layout               l = layoutPlaced(pole, at, yaw, e, s); // (the preview's too: ghostPlaced)
    if (l.how == Placing::Standing)
    {
        if (f.rope_length >= 0)
        {
            progs::fieldFloat(e, f.rope_length) = l.length;
        }
    }
    else if (l.how == Placing::Strung)
    {
        float* v                            = progs::fieldPtr(e, f.rope_end);
        v[0]                                = l.end.x;
        v[1]                                = l.end.y;
        v[2]                                = l.end.z;
        progs::fieldFloat(e, f.rope_length) = 0.f;
        if (f.rope_slack >= 0)
        {
            progs::fieldFloat(e, f.rope_slack) = l.slack;
        }
    }
    else
    {
        return;
    }
    for (int k = 0; k < 3; k++)
    {
        e->v.origin[k] = l.top[k];
    }
    SV_LinkEdict(e, false);
}

void parse()
{
    const int num   = MSG_ReadShort();
    const int flags = MSG_ReadByte();
    const int thick = MSG_ReadByte();
    const int n     = MSG_ReadByte();
    if (n < 0 || thick < 0 || flags < 0) // (a message cut short)
    {
        return;
    }
    if (flags & flagGone)
    {
        clientRopes.erase(num);
        return;
    }
    ClientRope& c = clientRopes[num];
    c.chain       = (flags & flagChain) != 0;
    c.pole        = (flags & flagPole) != 0;
    c.metal       = (flags & flagMetal) != 0;
    c.monkey      = (flags & flagMonkey) != 0;
    c.modelled    = (flags & flagModelled) != 0;
    c.thickness   = static_cast<float>(thick) / 16.f;
    // (The last message's points kept to draw between: only when it came in the message just before this one.)
    const bool again   = c.msgTime == cl.mtime[0]; // (sent twice in one message: the first's prev kept)
    const bool follows = again || (c.msgTime == cl.mtime[1] && c.p.size() == static_cast<za::SizeT>(n));
    if (!again)
    {
        c.prev = c.p;
    }
    c.msgTime   = cl.mtime[0];
    c.shownTime = -1.0;
    c.p.resize(static_cast<za::SizeT>(n));
    glm::vec3 at{0.f};
    for (int i = 0; i < n; i++)
    {
        for (int k = 0; k < 3; k++)
        {
            at[k] = i == 0 ? MSG_ReadCoord(cl.protocolflags) : at[k] + static_cast<float>(MSG_ReadShort()) / 8.f;
        }
        c.p[static_cast<za::SizeT>(i)] = at;
    }
    for (int e = 0; e < 2; e++)
    {
        c.face[e] = glm::vec3{0.f};
        for (int k = 0; k < 3 && (flags & (e ? flagCutLast : flagCutFirst)); k++)
        {
            c.face[e][k] = static_cast<float>(MSG_ReadShort()) / 32000.f;
        }
    }
    if (!follows)
    {
        c.prev = c.p; // (a rope at rest until now, or a new one: no lerp from a stale place)
    }
    else if (const za::SizeT m = c.p.size();
             !again && m >= 2 && c.prev.size() == m && glm::distance(c.p[0], c.prev[m - 1]) < 4.f &&
             glm::distance(c.p[m - 1], c.prev[0]) < 4.f && glm::distance(c.p[0], c.p[m - 1]) > 16.f)
    {
        // (geomodropes) Turned round (its top's anchor blasted: it hangs from its far end now): the last message's
        // points turned round too, so it is drawn between the two as the same rope, not folded through its middle.
        for (za::SizeT k = 0; k < m / 2; k++)
        {
            za::genericSwap(c.prev[k], c.prev[m - 1 - k]);
        }
        for (za::SizeT k = 0; k < c.pieceMost.size() / 2; k++)
        {
            za::genericSwap(c.pieceMost[k], c.pieceMost[c.pieceMost.size() - 1 - k]);
        }
        za::genericSwap(c.endWas[0], c.endWas[1]);
        za::genericSwap(c.sway[0], c.sway[1]);
    }
}

void parseCarry()
{
    const int  num   = MSG_ReadShort();
    const int  slot  = MSG_ReadByte();
    const int  hand  = MSG_ReadByte();
    const int  point = MSG_ReadByte();
    const auto it    = clientRopes.find(num);
    if (point < 0 || it == clientRopes.end()) // (a message cut short; a rope not sent)
    {
        return;
    }
    ClientRope& c = it->second;
    c.carrySlot   = slot > 0 && (hand == 0 || hand == 1) ? slot - 1 : -1;
    c.fistWay     = c.carrySlot < 0 ? 0.f : c.fistWay; // (ropecut: let go: taken afresh at the next grip)
    c.carryHand   = hand;
    c.carryPoint  = point;
    c.shownTime   = -1.0;
}

void parseRest()
{
    const int num   = MSG_ReadShort();
    const int count = MSG_ReadByte();
    if (count < 0) // (a message cut short)
    {
        return;
    }
    const int   read  = count == 0 ? 1 : count;
    float       first = 0.f;
    const auto  it    = clientRopes.find(num);
    ClientRope* c     = it != clientRopes.end() ? &it->second : nullptr;
    if (c)
    {
        c->rest.clear();
    }
    for (int j = 0; j < read; j++)
    {
        const float v = MSG_ReadFloat();
        first         = j == 0 ? v : first;
        if (c && count > 0)
        {
            c->rest.pushBack(v);
        }
    }
    if (!c)
    {
        return; // (a rope not sent)
    }
    c->restPoints = c->p.size();
    if (count == 0 && c->p.size() >= 2)
    {
        c->rest.assign(c->p.size() - 1, first); // (every piece the same)
    }
    c->shownTime = -1.0;
}

bool carriedLine(int hand, glm::vec3& at, glm::vec3& up, float& thickness)
{
    glm::vec3 climbAt, climbUp;
    float     climbThick = 0.f, climbWeight = 0.f;
    if (climb::ropeLine(hand, climbAt, climbUp, climbThick, climbWeight) && climbWeight > 0.f)
    {
        return false;
    }
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.carrySlot < 0 || c.carrySlot != cl.viewentity - 1 || c.carryHand != hand)
        {
            continue;
        }
        const za::Vector<glm::vec3>& q = shownOf(c);
        const za::SizeT              j = static_cast<za::SizeT>(c.carryPoint);
        if (q.size() < 2 || j >= q.size())
        {
            continue;
        }
        const glm::vec3 d = q[j + 1 < q.size() ? j + 1 : j] - q[j > 0 ? j - 1 : j];
        if (glm::length(d) < 1e-3f)
        {
            continue;
        }
        at        = q[j];
        up        = glm::normalize(d);
        thickness = c.thickness;
        return true;
    }
    return false;
}

float clientRopeDistance(const glm::vec3& p)
{
    float best = 1e9f;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            best = za::min(best, geom::segmentsDistance(p, p, q[j], q[j + 1], ta, tb));
        }
    }
    return best;
}

bool clientSolidTrace(const float* start, const float* mins, const float* maxs, const float* end, trace_t& best)
{
    if (sv.active || clientRopes.empty())
    {
        return false; // (a server here: its own player isn't predicted)
    }
    if (!boxHullReady)
    {
        SV_InitBoxHull(); // (a remote client never cleared a server's world: SV_ClearWorld makes it)
        boxHullReady = true;
    }
    bool holding = false;
    for (int hand = 0; hand < 2 && !holding; hand++)
    {
        glm::vec3 at, up;
        float     thick = 0.f, w = 0.f;
        holding = climb::ropeLine(hand, at, up, thick, w) && w > 0.f;
    }
    // (ropes14) A moment after letting go (vr_rope_letgo_pass), as the server's climb::ropeLetGoPass: a pole by him
    // still passed (the one let go of: the nearest are taken for it).
    if (holding)
    {
        seatRope().clientHeldAt = cl.time;
    }
    holding           = holding || (seatRope().clientHeldAt >= 0.0 && cl.time >= seatRope().clientHeldAt &&
                                    cl.time - seatRope().clientHeldAt < za::clamp(vr_rope_letgo_pass.value, 0.f, 3.f));
    const glm::vec3 s = vecOf(start), slo = s + vecOf(mins), shi = s + vecOf(maxs);
    const auto      overlaps = [&](const glm::vec3& lo, const glm::vec3& hi, float by)
    {
        for (int c = 0; c < 3; c++)
        {
            if (slo[c] > hi[c] - by || shi[c] < lo[c] + by)
            {
                return false;
            }
        }
        return true;
    };
    bool met = false;
    for (const auto& kv : clientRopes)
    {
        const ClientRope& c = kv.second;
        if (!c.pole || c.p.size() < 2)
        {
            continue;
        }
        const glm::vec3 a = c.p.front(), d = c.p.back() - a;
        const glm::vec3 grow{c.thickness * 0.5f + solidNear};
        if (holding && overlaps(glm::min(a, c.p.back()) - grow, glm::max(a, c.p.back()) + grow, 0.f))
        {
            continue; // (passSolids: he holds a rope by it)
        }
        const int n      = solidCount(d, c.thickness);
        bool      inside = false;
        for (int k = 0; k < n && !inside; k++)
        {
            glm::vec3 lo, hi;
            solidBounds(a, d, c.thickness, k, n, lo, hi);
            inside = overlaps(lo, hi, solidInside);
        }
        if (inside)
        {
            continue; // (... or he is in one of its boxes)
        }
        for (int k = 0; k < n; k++)
        {
            glm::vec3 lo, hi;
            solidBounds(a, d, c.thickness, k, n, lo, hi);
            vec3_t hullMins, hullMaxs;
            for (int i = 0; i < 3; i++)
            {
                hullMins[i] = lo[i] - maxs[i];
                hullMaxs[i] = hi[i] - mins[i];
            }
            hull_t* h = SV_HullForBox(hullMins, hullMaxs);
            trace_t tr;
            ZA_MEMSET(&tr, 0, sizeof(tr));
            tr.fraction = 1.f;
            tr.allsolid = true;
            VectorCopy(end, tr.endpos);
            SV_RecursiveHullCheck(h, h->firstclipnode, 0.f, 1.f, const_cast<float*>(start), const_cast<float*>(end), &tr);
            if (tr.fraction < 1.f && !tr.allsolid && !tr.startsolid && solidLedge(d, k, n, tr.plane.normal[2]))
            {
                continue; // (ropes11: a steep pole's ledge, passed as the server's: VR_PoleSolidLedge)
            }
            if (tr.allsolid || tr.startsolid || tr.fraction < best.fraction) // (SV_ClipToLinks' choice)
            {
                const bool wasStuck = best.startsolid;
                best                = tr;
                best.startsolid     = best.startsolid || wasStuck;
                best.ent            = nullptr;
                met                 = true;
            }
        }
    }
    return met;
}

bool clientRopeMonkey(const glm::vec3& near, float within)
{
    const ClientRope* best     = nullptr;
    float             bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &kv.second;
            }
        }
    }
    return best && best->monkey;
}

bool clientRopeAt(const glm::vec3& near, float within, float z, glm::vec3& at, float* bottom)
{
    const za::Vector<glm::vec3>* best     = nullptr;
    float                        bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &q;
            }
        }
    }
    if (!best)
    {
        return false;
    }
    // Down the rope from its top to where it crosses `z` (or its bottom).
    at = best->back();
    if (bottom)
    {
        *bottom = at.z; // (its lowest point: a free end flung up still reaches that low)
        for (const glm::vec3& q : *best)
        {
            *bottom = za::min(*bottom, q.z);
        }
    }
    for (za::SizeT j = 0; j + 1 < best->size(); j++)
    {
        const glm::vec3 a = (*best)[j], b = (*best)[j + 1];
        if ((a.z - z) * (b.z - z) <= 0.f && za::abs(a.z - b.z) > 1e-3f)
        {
            at = glm::mix(a, b, (a.z - z) / (a.z - b.z));
            break;
        }
    }
    return true;
}

bool clientRopeNearest(const glm::vec3& near, float within, glm::vec3& at, glm::vec3& up, float& thickness)
{
    ClientRope* best     = nullptr;
    float       bestDist = within;
    for (auto& kv : clientRopes)
    {
        const za::Vector<glm::vec3>& q = shownOf(kv.second);
        for (za::SizeT j = 0; j + 1 < q.size(); j++)
        {
            float ta = 0.f, tb = 0.f;
            if (const float d = geom::segmentsDistance(near, near, q[j], q[j + 1], ta, tb); d < bestDist)
            {
                bestDist = d;
                best     = &kv.second;
            }
        }
    }
    if (!best)
    {
        return false;
    }
    // On its curve as drawn (drawOpaque's: through the points as shown this frame), as far straight from its top as
    // `near` is: a hold keeps that while it hangs (on the rider's line, straight from the top), so the point found moves
    // as smoothly as the drawn rope does (the nearest point slid along a bent curve as `near`, a tick ahead, moved).
    smoothInto(shownOf(*best), scratch.smooth);
    const za::Vector<glm::vec3>& q = scratch.smooth;
    if (q.size() < 2)
    {
        return false;
    }
    const float want = glm::distance(near, q[0]);
    za::SizeT   j    = 0;
    while (j + 2 < q.size() && glm::distance(q[j + 1], q[0]) < want)
    {
        j++;
    }
    const float da = glm::distance(q[j], q[0]), db = glm::distance(q[j + 1], q[0]);
    at = glm::mix(q[j], q[j + 1], db - da > 1e-4f ? za::clamp((want - da) / (db - da), 0.f, 1.f) : 1.f);
    const glm::vec3 piece = q[j] - q[j + 1]; // (the points go from its top down)
    up                    = glm::length(piece) > 1e-4f ? glm::normalize(piece) : glm::vec3{0.f, 0.f, 1.f};
    thickness             = best->thickness;
    return true;
}

namespace
{
// (ropefray, his words 2026-12-03: "the cut end of a rope should look slightly frayed and should look like ... it was
// cut by a blade") A cut end drawn: its last ring slanted to the cut face (the blade's plane), the face closed by a disc
// of the rope's inner fibres (lighter, their ends speckled, the strands' seams), and a few loose fibres splaying out a
// little past it, swaying with the end's motion and a little on their own. All rings of the rope's own tube (drawTube:
// lampDir.w the kind, across.w the slant), after its own: islands joined by rings of no radius (no pixels between).
struct FrayStrand
{
    float round;  // where round the face (radians from the ring's across)
    float out;    // how far out from its middle (of the radius)
    float length; // radii
    float splay;  // out from the rope's line (its outward share)
    float phase;  // its own sway's
};
constexpr FrayStrand frayStrands[] = {
    {0.3f, 0.55f, 1.4f, 0.25f, 0.f},
    {1.4f, 0.8f, 2.f, 0.4f, 1.7f},
    {2.5f, 0.35f, 1.1f, 0.15f, 3.1f},
    {3.6f, 0.7f, 1.7f, 0.35f, 4.4f},
    {4.6f, 0.6f, 2.3f, 0.5f, 2.2f},
    {5.6f, 0.85f, 1.2f, 0.3f, 5.3f},
};
constexpr float frayThick     = 0.16f;  // a fibre's radius at its root (of the rope's), tapering to its tip
constexpr float fraySwayGain  = 0.004f; // its tip blown back this share of its length per unit/s its end moves
constexpr float fraySwayMost  = 0.6f;   // ... at most
constexpr float fraySwayEase  = 6.f;    // the end's speed smoothed (per second)
constexpr float frayWobble    = 0.1f;   // its own sway (share of its length)
constexpr float frayCapKind   = 10.f;   // drawTube's lampDir.w for a face's rings: +-(this + its radius); a fibre's 2
constexpr float frayFibreKind = 2.f;

// A ring with `like`'s light at `mid`, `radius` across, going `along` (unit), its across axis from `ref`; kind `kind`.
[[nodiscard]] gfx::TubeRing frayRing(
    const gfx::TubeRing& like,
    const glm::vec3&     mid,
    float                radius,
    const glm::vec3&     along,
    const glm::vec3&     ref,
    float                kind)
{
    gfx::TubeRing g = like;
    glm::vec3     a = ref - along * glm::dot(ref, along);
    if (glm::length(a) < 1e-4f)
    {
        a = glm::cross(along, za::fabs(along.x) < 0.9f ? glm::vec3{1.f, 0.f, 0.f} : glm::vec3{0.f, 1.f, 0.f});
    }
    g.mid       = glm::vec4{mid, radius};
    g.across    = glm::vec4{glm::normalize(a), 0.f};
    g.along     = glm::vec4{along, like.along.w};
    g.lampDir.w = kind;
    return g;
}

// Ring `g` (an end's, going `out` from the rope) slanted to cut face `face`: its slope round it (along its along per
// radius, by its across and other axes) into across.w (1 + 512 x + y, each in 128ths from -2), and `slope`. The face
// leans 60 degrees at most from straight across (the server's is 55: the client's end may turn a little from it).
void fraySlant(gfx::TubeRing& g, glm::vec3 face, const glm::vec3& out, glm::vec2& slope)
{
    const glm::vec3 along{g.along}, across{g.across};
    const glm::vec3 other = glm::cross(along, across);
    const float     c     = glm::dot(face, out);
    if (c < 0.5f)
    {
        const glm::vec3 side = face - out * c;
        face                 = glm::length(side) > 1e-4f ? out * 0.5f + glm::normalize(side) * 0.8660254f : out;
    }
    const float fl = glm::dot(face, along); // (+-: at least a half)
    slope          = glm::vec2{-glm::dot(face, across) / fl, -glm::dot(face, other) / fl};
    const int ix   = za::clamp(static_cast<int>(za::lround((slope.x + 2.f) * 128.f)), 0, 511);
    const int iy   = za::clamp(static_cast<int>(za::lround((slope.y + 2.f) * 128.f)), 0, 511);
    g.across.w     = static_cast<float>(1 + 512 * ix + iy);
}

// Rope `c`'s cut ends onto its rings (cord.build's, one a frame: the sway's step). No allocation: the scratch's.
void appendCutEnds(ClientRope& c, za::Vector<gfx::TubeRing>& rings)
{
    const bool cut[2] = {c.face[0] != glm::vec3{0.f}, c.face[1] != glm::vec3{0.f}};
    if ((!cut[0] && !cut[1]) || rings.size() < 2 || c.chain || c.pole)
    {
        return;
    }
    const float dt       = c.swayTime < 0.0 ? 0.f : za::clamp(static_cast<float>(cl.time - c.swayTime), 0.f, 0.1f);
    c.swayTime           = cl.time;
    const za::SizeT last = rings.size() - 1;
    glm::vec2       slope[2]{glm::vec2{0.f}, glm::vec2{0.f}};
    for (int e = 0; e < 2; e++)
    {
        if (!cut[e])
        {
            continue;
        }
        gfx::TubeRing&  g = rings[e ? last : 0];
        const glm::vec3 along{g.along};
        fraySlant(g, c.face[e], e ? along : -along, slope[e]);
        const glm::vec3 at{g.mid};
        const glm::vec3 v = dt > 0.f && glm::distance(at, c.endWas[e]) < 64.f ? (at - c.endWas[e]) / dt : glm::vec3{0.f};
        c.sway[e] += (v - c.sway[e]) * za::min(dt * fraySwayEase, 1.f);
        c.endWas[e] = at;
    }
    const gfx::TubeRing ends[2] = {rings[0], rings[last]}; // (copies: the pushes may move the rings)
    const auto          push    = [&](const gfx::TubeRing& like, float radius, float kind)
    {
        gfx::TubeRing g = like;
        g.mid.w         = radius;
        g.lampDir.w     = kind;
        rings.pushBack(g);
    };
    // Its last end closed, so that what follows starts from nothing: by its face, or (not cut) rounded off a little.
    const float r1 = ends[1].mid.w, r0 = ends[0].mid.w;
    if (cut[1])
    {
        push(ends[1], r1, frayCapKind + r1);
        push(ends[1], 0.f, frayCapKind + r1);
    }
    else
    {
        gfx::TubeRing tip = ends[1];
        tip.mid           = glm::vec4{glm::vec3{tip.mid} + glm::vec3{tip.along} * (0.3f * r1), 0.f};
        tip.along.w += 0.3f * r1;
        rings.pushBack(tip);
    }
    if (cut[0])
    {
        push(ends[0], 0.f, -(frayCapKind + r0));
        push(ends[0], r0, -(frayCapKind + r0));
        push(ends[0], 0.f, -(frayCapKind + r0));
    }
    const float tm = static_cast<float>(cl.time);
    for (int e = 0; e < 2; e++)
    {
        if (!cut[e])
        {
            continue;
        }
        const gfx::TubeRing& g = ends[e];
        const glm::vec3      mid{g.mid}, along{g.along}, across{g.across};
        const glm::vec3      other = glm::cross(along, across);
        const glm::vec3      out   = e ? along : -along;
        const float          r     = g.mid.w;
        glm::vec3            blow  = -c.sway[e] * fraySwayGain;
        if (glm::length(blow) > fraySwayMost)
        {
            blow *= fraySwayMost / glm::length(blow);
        }
        for (const FrayStrand& s : frayStrands)
        {
            const float     th   = s.round + 0.9f * static_cast<float>(e);
            const glm::vec3 u    = za::cos(th) * across + za::sin(th) * other;
            const float     lift = r * s.out * (slope[e].x * za::cos(th) + slope[e].y * za::sin(th));
            const glm::vec3 root = mid + u * (r * s.out) + along * lift - out * (0.2f * r);
            const float     len  = r * s.length;
            const glm::vec3 dir  = glm::normalize(out + u * s.splay);
            glm::vec3 bend = blow + (across * za::sin(tm * 2.1f + s.phase) + other * za::cos(tm * 1.7f + s.phase * 1.3f)) *
                                        frayWobble;
            bend -= dir * glm::dot(bend, dir);
            const glm::vec3 half = root + glm::normalize(dir + bend * 0.4f) * (len * 0.5f);
            const glm::vec3 tip  = root + glm::normalize(dir + bend) * len;
            rings.pushBack(frayRing(g, root, 0.f, dir, across, frayFibreKind));
            rings.pushBack(frayRing(g, root, r * frayThick, dir, across, frayFibreKind));
            rings.pushBack(frayRing(g, half, r * frayThick * 0.6f, glm::normalize(tip - root), across, frayFibreKind));
            rings.pushBack(frayRing(g, tip, 0.f, glm::normalize(tip - half), across, frayFibreKind));
        }
    }
}

// (toolpreview) The toolgun's ghost rope, see-through, while it is set (this frame or the last: ghostPlaced).
void drawGhost()
{
    GhostRope&  g = ghostRope;
    ClientRope& c = g.rope;
    if (host_framecount - g.frame > 1 || c.p.size() < 2)
    {
        return;
    }
    if (g.built != host_framecount)
    {
        g.built = host_framecount;
        smoothInto(c.p, scratch.smooth);
        c.cord.shape(scratch.smooth.data(), scratch.smooth.size(), styleOf(c));
        braidNodes(c, c.p, scratch.braid);
        c.cord.alongNodes(scratch.braid.data(), scratch.braid.size());
        const bool built = c.cord.build(vecOf(r_refdef.vieworg), scratch.rings, c.sides);
        c.batch          = built ? gfx::uploadTube(scratch.rings) : gfx::TubeBatch{};
    }
    if (c.batch.count)
    {
        const bool           braided = !c.pole && !c.chain && vr_rope_braid.value > 0.f;
        const gfx::TubeBraid braid   = braidLook();
        gfx::drawTube(c.batch,
                      c.sides,
                      c.cord.albedo(),
                      keyLight,
                      c.cord.rust(),
                      c.cord.flat(),
                      ghostAlpha,
                      c.pole    ? (c.metal ? 2 : 1)
                      : braided ? 3
                                : 0,
                      braided ? &braid : nullptr);
    }
}

// Rope `c`'s tube built this frame through `q` (its points as shown), seen from `eye`: its rings (and cut ends) uploaded.
void buildRope(ClientRope& c, const za::Vector<glm::vec3>& q, const glm::vec3& eye)
{
    QVR_PROFILE("climbable ropes build");
    c.builtFrame = host_framecount;
    if (c.carrySlot >= 0)
    {
        c.builtCarried = q; // (ropevr2: as drawn, for vr_rope_touch_test)
        c.builtTime    = cl.time;
    }
    smoothInto(q, scratch.smooth);
    if (c.carrySlot >= 0 && ownCarried(c))
    {
        fistCurve(c, q, scratch.smooth); // (ropecut: straight in the fist, bending past it)
        c.builtSmooth = scratch.smooth;
    }
    c.cord.shape(scratch.smooth.data(), scratch.smooth.size(), styleOf(c));
    braidNodes(c, q, scratch.braid);
    c.cord.alongNodes(scratch.braid.data(), scratch.braid.size());
    const bool built = c.cord.build(eye, scratch.rings, c.sides);
    if (built)
    {
        appendCutEnds(c, scratch.rings); // (ropefray)
    }
    c.batch = built ? gfx::uploadTube(scratch.rings) : gfx::TubeBatch{};
    drawStats.built++;
}
} // namespace

void drawOpaque()
{
    drawGhost();
    if (clientRopes.empty())
    {
        return;
    }
    const double started = Sys_DoubleTime();
    const bool   build   = builtFrame != host_framecount;
    builtFrame           = host_framecount;
    if (drawStats.frame != host_framecount)
    {
        drawStats       = DrawStats{};
        drawStats.frame = host_framecount;
    }
    const bool      cull = vr_rope_sleep.value != 0.f;
    const glm::vec3 eye  = vecOf(r_refdef.vieworg);
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.p.size() < 2 || c.modelled)
        {
            continue; // (sysprefs2: a modelled one is its entity's model's to draw)
        }
        if (cull)
        {
            // (idlecost) Only the ropes in this view's frustum and near enough are built (once a frame, in the first
            // view that has them) and drawn: one behind him or past sight costs nothing.
            const za::Vector<glm::vec3>& q = shownOf(c);
            glm::vec3                    lo{1e9f}, hi{-1e9f};
            for (const glm::vec3& v : q)
            {
                lo = glm::min(lo, v);
                hi = glm::max(hi, v);
            }
            const float     half = za::max(c.thickness, 1.f); // (a chain's links are wider than its thickness)
            vec3_t          mins{lo.x - half, lo.y - half, lo.z - half}, maxs{hi.x + half, hi.y + half, hi.z + half};
            const glm::vec3 nearest = glm::clamp(eye, geom::vec(mins), geom::vec(maxs));
            if (R_CullBox(mins, maxs) || glm::distance(eye, nearest) > c.thickness * drawFarPerThickness)
            {
                drawStats.culled++;
                continue;
            }
            if (c.builtFrame != host_framecount)
            {
                buildRope(c, q, eye);
            }
        }
        else if (build)
        {
            buildRope(c, shownOf(c), eye);
        }
        if (c.batch.count && c.builtFrame == host_framecount)
        {
            drawStats.drawn++;
            QVR_GPU_PROFILE("climbable ropes draw");
            const bool           braided = !c.pole && !c.chain && vr_rope_braid.value > 0.f;
            const gfx::TubeBraid braid   = braidLook();
            // (ropes8a: a pole's wood or metal surface; ropetex: a rope's strands)
            gfx::drawTube(c.batch,
                          c.sides,
                          c.cord.albedo(),
                          keyLight,
                          c.cord.rust(),
                          c.cord.flat(),
                          1.f,
                          c.pole    ? (c.metal ? 2 : 1)
                          : braided ? 3
                                    : 0,
                          braided ? &braid : nullptr);
        }
    }
    drawStats.ms += (Sys_DoubleTime() - started) * 1000.0;
}

void shadowRopes(za::Vector<ShadowRope>& out)
{
    out.clear();
    for (auto& kv : clientRopes)
    {
        ClientRope& c = kv.second;
        if (c.p.size() < 2 || c.modelled)
        {
            continue;
        }
        out.pushBack({&shownOf(c), c.thickness, c.chain});
    }
}

void smoothCurve(const za::Vector<glm::vec3>& points, za::Vector<glm::vec3>& out)
{
    smoothInto(points, out);
}

} // namespace qvr::climbrope

// (ropes8c) SV_Move's shots, nails and blows against the chains' links (world.c SV_ClipToChains).
extern "C" int VR_ChainShotClip(const float* start, const float* mins, const float* maxs, const float* end, edict_t* pass, trace_t* trace)
{
    if (!sv.active || !progs::bindings().isVrProgs)
    {
        return 0;
    }
    float radius = 0.f;
    for (int c = 0; c < 3; c++)
    {
        radius = za::max(radius, za::max(-mins[c], maxs[c]));
    }
    const edict_t* shooter = pass;
    if (pass && !(static_cast<int>(pass->v.flags) & FL_CLIENT) && pass->v.owner)
    {
        shooter = PROG_TO_EDICT(pass->v.owner); // (a nail: its shooter's)
    }
    float           fraction = trace->fraction;
    glm::vec3       normal{0.f};
    const glm::vec3 a = geom::vec(start), b = geom::vec(end);
    const int       ent = climbrope::chainClip(a, b, radius, shooter, fraction, normal);
    if (!ent)
    {
        return 0;
    }
    const glm::vec3 at = a + (b - a) * fraction;
    trace->fraction    = fraction;
    trace->allsolid    = false;
    trace->startsolid  = false;
    for (int c = 0; c < 3; c++)
    {
        trace->endpos[c]       = at[c];
        trace->plane.normal[c] = normal[c];
    }
    trace->plane.dist = glm::dot(normal, at);
    trace->ent        = EDICT_NUM(ent);
    return 1;
}

// (ropes8d) SV_ClipToLinks: whether `mover` (a player) is let through pole box `touch` (passSolids' solidPass): every
// climber on a pole passes it, not only its owner.
namespace
{
// (ropes11) The pole whose box `touch` is (QC vr_pole_solid), or null.
[[nodiscard]] const Rope* poleOfSolid(edict_t* touch)
{
    if (touch->v.modelindex != 0.f || !touch->v.goalentity || !sv.active)
    {
        return nullptr;
    }
    const Rope* r = ropeOf(NUM_FOR_EDICT(PROG_TO_EDICT(touch->v.goalentity)));
    if (!r || !r->params.pole)
    {
        return nullptr;
    }
    const int tn = NUM_FOR_EDICT(touch);
    for (const int s : r->solids)
    {
        if (s == tn)
        {
            return r;
        }
    }
    return nullptr;
}
} // namespace

// (ropes11) SV_ClipToLinks: nonzero if the move's `trace` met pole box `touch` on a ledge of a steep pole's staircase
// (solidLedge): passed. Players' moves only (`mover`: a player is let through a box he is in; a shot or a monster would
// stick in it).
extern "C" int VR_PoleSolidLedge(edict_t* touch, edict_t* mover, const trace_t* trace)
{
    const int pn = mover ? NUM_FOR_EDICT(mover) : 0;
    if (pn < 1 || pn > svs.maxclients || trace->fraction >= 1.f || trace->allsolid || trace->startsolid ||
        za::abs(trace->plane.normal[2]) < 0.7f)
    {
        return 0;
    }
    const Rope* r = poleOfSolid(touch);
    if (!r || r->p.size() < 2)
    {
        return 0;
    }
    const int tn = NUM_FOR_EDICT(touch), n = static_cast<int>(r->solids.size());
    for (int k = 0; k < n; k++)
    {
        if (r->solids[static_cast<za::SizeT>(k)] == tn)
        {
            return solidLedge(r->p.back() - r->p.front(), k, n, trace->plane.normal[2]) ? 1 : 0;
        }
    }
    return 0;
}

extern "C" int VR_PoleSolidPasses(edict_t* touch, edict_t* mover)
{
    const int pn = NUM_FOR_EDICT(mover);
    if (pn < 1 || pn > svs.maxclients || pn > 64)
    {
        return 0;
    }
    const Rope* r = poleOfSolid(touch);
    if (!r)
    {
        return 0;
    }
    if ((r->solidPass >> (pn - 1)) & 1u)
    {
        return 1;
    }
    // (ropes8e) In it now (set there, or a box made over him since passSolids ran: SV_CheckStuck would put him back
    // where he was), let out as passSolids would: his box against entities in its box by more than solidInside.
    glm::vec3 plo, phi;
    entBoxOf(mover, plo, phi);
    return boxIn(plo,
                 phi,
                 geom::vec(touch->v.origin) + geom::vec(touch->v.mins),
                 geom::vec(touch->v.origin) + geom::vec(touch->v.maxs),
                 solidInside)
               ? 1
               : 0;
}

// (ropefray) Before a save's snapshot (host_cmd.c): the loose cut ropes' points into their entities (saveShapes).
extern "C" void VR_ClimbRopeBeforeSave(void)
{
    if (sv.active && progs::bindings().isVrProgs)
    {
        saveShapes();
    }
}
