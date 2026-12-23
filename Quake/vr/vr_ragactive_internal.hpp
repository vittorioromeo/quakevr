#pragma once

// vr_ragactive_internal.hpp -- what vr_ragactive.cpp (active ragdolls; see vr_ragactive.hpp) shares with its parts:
// vr_ragactive_swim.cpp (liquids: swimming, flailing in lava or slime), vr_ragactive_hold.cpp (grabbing others,
// climbing a ledge) and vr_ragactive_cut.cpp (dismemberment: stumps held, balance on one leg). Internal: included by
// those four alone. What was the file's anonymous namespace and more than one of them uses is namespace
// qvr::ragactive::detail: its constants here, its functions and state declared here and defined where they stood.

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/gtc/quaternion.hpp>
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Array.hpp"
#include "vr_ragdoll.hpp"
#include "vr_ragactive.hpp"

#include "vr_b3glm.hpp"
#include "vr_geom.hpp"
#include "vr_lines.hpp"
#include "vr_ragpose.hpp"

#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


#include "vr_ledges.hpp"

namespace qvr::ragactive
{

namespace detail
{

using b3glm::b3v;
using b3glm::fromB3;
using b3glm::glmv;
using b3glm::toB3;
using geom::smooth01;

constexpr float stumbleTau = 0.4f; // s: a stumble's carried motion dies away so

constexpr float handThick = 2.f; // units: a hand on a wound, off its surface

constexpr float liquidWindow = 6.f; // s since the death: a body falling in later is a corpse, it doesn't swim

constexpr float twoPi = 6.2831853f;

// The parts the swim looks at besides the pelvis: the chest and the head (-1: none, or cut off).
struct SwimParts
{
    int chest{-1}, head{-1};
};

constexpr float slipTime = 0.25f; // s: a hold at its most this long slips off

constexpr int   climbRetries = 4; // its free hand reaches up for the lip again at most this often (hanging or pulling)
constexpr float hangBefore   = 0.45f; // s: it hangs this (and up to as much again) before it pulls
constexpr float pullTime     = 0.9f;  // s: its pelvis carried up under the lip over this,
constexpr float overUp       = 0.5f;  // then up over the lip over this,
constexpr float overIn       = 0.6f;  // and in onto the top over this
constexpr float climbPin     = 3.f;   // body weights: its pelvis's pin at most
constexpr float climbHertz   = 8.f;   // its spring (on its pelvis alone: its muscles hold its weight, climbLift)
constexpr float climbLift = 0.9f; // its weight held up by its muscles as it pulls and goes over (a share, on every part)
constexpr float climbInPin   = 8.f;  // body weights: its pelvis's pin going in onto the top (its hands let go)
constexpr float climbInHertz = 15.f; // its spring then
constexpr float climbInLift  = 1.2f; // its weight held up by its muscles then (a share: its legs hanging over the drop)
constexpr float climbArms    = 0.3f; // its arms' strength as it pulls and goes over (holding: 0.9)
constexpr float climbChestPull = 0.8f; // body weights: its chest led along at most (climbChest)
constexpr float climbLag = 0.3f; // (of its arm's length) its pelvis this far behind its way: the way slows to a quarter
constexpr float climbSlack = 1.5f; // s: a step of it (up under the lip, over it, in) this much later than its time: it gives up

// vr_ragactive.cpp
[[nodiscard]] int         sideOf(const char* name);
[[nodiscard]] za::U32     hash(za::U32 a, za::U32 b);
[[nodiscard]] float       roll(za::U32 seed, za::U32 what);
[[nodiscard]] bool        cut(const Parts& p, int b);
void                      pushPart(const Parts& p, int b, const glm::vec3& f);
[[nodiscard]] int         chestOf(const Parts& p);
[[nodiscard]] bool        onBone(const ragdoll::Rig& rig, int b, int top);
[[nodiscard]] bool        drivable(const State& s, const Parts& p, int b);
[[nodiscard]] glm::quat   bodyRot(const Parts& p, int b);
[[nodiscard]] glm::vec3   worldPoint(const Parts& p, int b, const glm::vec3& rest);
void                      dropPin(Pin& pin);
[[nodiscard]] glm::vec3   limbEnd(const State& s, const Parts& p, int limb);
[[nodiscard]] float       limbLength(const State& s, const Parts& p, int limb);
[[nodiscard]] bool        limbWhole(const State& s, const Parts& p, int limb);
[[nodiscard]] float       floorAt(const Context& c, const glm::vec3& at, float above, float fallback);
[[nodiscard]] const char* armName(int arm);
void                      letGo(State& s, int arm, const Context* c, const char* why);
void                      holdOn(State& s, const Parts& p, const Context& c, int arm, const glm::vec3& at, float cap);
[[nodiscard]] glm::vec3   shoulderOf(const State& s, const Parts& p, int arm);
void                      livingLedge(State& s, const Parts& p, const Context& c);
void                      struggleGivesWay(State& s);

// vr_ragactive_swim.cpp
[[nodiscard]] SwimParts swimParts(const Parts& p);
[[nodiscard]] bool      liquidsOn();
[[nodiscard]] Liquid    enteredLiquid(const Parts& p, const Context& c, const SwimParts& sp);
void                    startSwim(State& s, const Parts& p, const Context& c, Liquid l, float t);
void                    swimFrame(State& s, const Parts& p, const Context& c, float t);
[[nodiscard]] glm::vec3 massCentre(const Parts& p, glm::vec3* vel = nullptr);
[[nodiscard]] glm::vec3 level(const glm::vec3& v);
void turnWhole(const Parts& p, const Context& c, const glm::quat& want, float rate, float most, float k);
void holdLevel(const Parts& p, const Context& c, const glm::vec3& anchor);

// vr_ragactive_hold.cpp
bool findGrab(State& s, const Parts& p, const Context& c, const glm::vec3& chestAt, const glm::vec3& v, float L);
void keepGrab(State& s, const Parts& p, const Context& c, int arm, float L);
void climbFrame(State& s, const Parts& p, const Context& c, float L);

// vr_ragactive_cut.cpp
void dismemberFrame(State& s, const Parts& p, const Context& c, float t);

// Procedural deaths, the airborne flail, twitches, fire and poison deaths (vr_ragactive_death.cpp): set up after
// beginDeath's own (its fades, the wound's hand); each frame after deathFrame's stumble and wound; whether one still
// needs the drive (its strengths faded).
void               procBegin(State& s, const Parts& p, const DeathInfo& di, double now);
void               procFrame(State& s, const Parts& p, const Context& c, float t);
[[nodiscard]] bool deathPending(const State& s, double now);
// A dying stagger (deaths2) gives way (staggerOutcome: its steps taken, sagging, tipped, off a ledge; a limb cut off):
// his death's collapse from here (`why` for vr_debug_ragdoll). Left any other way (beheaded, a swim): ended, no pin and
// no support (dyingStaggerEnds). His head lost (beheaded, popped): a collapse that twitches once down (headLost).
void staggerDies(State& s, const Parts& p, const Context& c, float t, const char* why);
void dyingStaggerEnds(State& s);
void headLost(State& s);
// (vr_ragactive.cpp's, for it: a cockroach's flail on his back, the airborne flail's limbs.)
void deathBackFlail(State& s, const Parts& p, const Context& c);
void deathFlailLimbs(State& s, const Parts& p, float k, float since);

// (vr_ragactive.cpp, shared with the goals) A limb's reach (two-bone IK) to its Reach's goal as its bones' targets; a
// way in a bone's rest axes as {bend, twist} and back; a bone's turn kept within its joint's range.
void reachTargets(const State& s, const Parts& p, int limb, za::Array<glm::quat, ragdoll::maxBones>& target);
[[nodiscard]] glm::vec2 bendTwistTo(const glm::vec3& d, bool prone);
[[nodiscard]] glm::quat bendTwist(float bend, float twist);
[[nodiscard]] glm::quat withinJoint(const State& s, const Parts& p, int b, const glm::quat& q);
// The aimed arm's way from its shoulder so its gun's line (Aim::local) meets `want` with its wrist centred.
[[nodiscard]] glm::vec3 aimArmWay(const State& s, const Parts& p, int arm, const glm::vec3& shoulder, const glm::vec3& want);

// Ragdoll goals (vr_raggoals.cpp; docs/vr-port/RAGDOLL_GOALS.md): the aim turned into goals (vr_raggoals 1; drive's
// frames, after aimFrame), the goals solved into joint targets, motor speeds and strengths (where aimBody runs), and
// the aim's measures (each drive: its joints' jitter, the goals' errors, the solve's cost).
void aimGoals(State& s, const Parts& p, const Context& c);
// How far (rad) past half its range the wrist of aiming arm `arm` would have to turn its gun onto `want` (world, unit)
// with the arm reaching along `way` from `shoulder` (0: within it, or no wrist).
[[nodiscard]] float aimWristOver(const State&     s,
                                 const Parts&     p,
                                 int              arm,
                                 const glm::vec3& shoulder,
                                 const glm::vec3& way,
                                 const glm::vec3& want);
void                goalsSolve(State&                                   s,
                               const Parts&                             p,
                               const Context&                           c,
                               za::Array<glm::quat, ragdoll::maxBones>& target,
                               za::Array<glm::vec3, ragdoll::maxBones>& spin);
void                aimMeasure(State& s, const Parts& p, const Context& c, double solveSeconds);

} // namespace detail

using namespace detail;

} // namespace qvr::ragactive
