#include "vr_portals_scene.hpp"
#pragma once

// vr_portals_internal.hpp -- what vr_portals.cpp (see vr_portals.hpp) shares with its part vr_portals_gates.cpp
// (crossing a gate: players, monsters, thrown things and their pulls, the AI's images through gates). Internal:
// included by those two alone. What was the file's first anonymous namespace is portals::detail: its types here, its
// functions and variables declared here and defined in the file that owns them.

#include "q_types.h"
#include "vr_portals.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include "q_defs.h"
#include "edict.h"
#include "gl_model.h"
#include "world.h"
#include "vr_files.hpp"
#include "vr_gfx.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_main.hpp"
#include "vr_mem.hpp"
#include "vr_move.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_server.hpp"
#include "vr_stereo.hpp"
#include "vr_geom.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Tan.hpp"

namespace qvr::portals::detail
{
struct PortalScratch
{
    za::Vector<byte>      sourcePvs;
    za::Vector<glm::vec3> added;
    za::Vector<int>       seen, nextSeen; // VR_PortalAddPVS: the sides whose rooms are sent, a gate deeper each round
    za::Vector<byte>      hopPvs;
    auto                  members()
    {
        return mem::list(sourcePvs, added, seen, nextSeen, hopPvs);
    }
};


// (No cooldown after a crossing: one of 0.5 s let a player who stepped straight back into the gate he had just come out
// of, or walked on into the one he had just backed out of, take his torso past its plane uncarried - the split body
// lets it go there - and at 24 units past it the split ended, leaving him inside the wall behind the gate: the
// softlock pushing a crate in, archive/ROUND21.md "Teleporters: shooting yourself, stuck behind a gate". A carried body
// comes out in front of the exit's plane moving away from it, so nothing bounces back; one crossing a tick at most.)

// Each client's last seamless crossing (and each monster's: vr_portals_monsters).
struct ClientState
{
    double    crossed     = -1e9;
    int       generation  = -1;
    int       leavingSide = -1; // until the trailing half has cleared the destination plane
    glm::vec3 lastTorso{0.f};   // a monster's torso at its last look (VR_PortalMonsterCross: which way it went)
    bool      torsoKnown  = false;
    bool      turnPending = false;
    float     turnYaw     = 0.f; // including a straight crossing (zero turn still preserves lean)

    // A monster touching a trigger whose opening its box doesn't fit (VR_PortalHandles): which, since when it made no
    // headway into the gate, how near its plane it got (vr_portals_monster_giveup); givingUp while Quake's teleport
    // is run for it.
    int    touchTrigger = -1;
    double touchSince   = -1e9;
    float  touchBest    = 1e9f;
    bool   givingUp     = false;

    // (telecarve) In the surface of a gate with its surroundings carved (carvedOutOfReach): since when, last seen so.
    double carvedSince = -1e9, carvedSeen = -1e9;

    // (telecarve) Just through a teleporter (crossed, or left to Quake's teleport), and the trigger it then stood in
    // (settleArrival), -1 none: not sent on by that one before it has left it. Since when.
    bool   arrived     = false;
    int    heldTrigger = -1;
    double heldSince   = -1e9;

    // (telecarve) Kept out of a gate (its trigger, -1 none) by rubble in its exit (exitBlocked): since when, last seen so.
    int    blockedTrigger = -1;
    double blockedSince = -1e9, blockedSeen = -1e9;
};


// gates (vr_portals_gates.cpp)
inline constexpr float kCross = 24.f; // how near the plane the body is watched for its crossing
} // namespace qvr::portals::detail

namespace qvr::portals::detail
{

// vr_portals.cpp
[[nodiscard]] bool                 enabled();
extern mem::Scratch<PortalScratch> scratch;
bool                               hostedMap(const qmodel_t* world);
struct ServerGates : GateSet
{
    const qmodel_t* builtFor        = nullptr;
    int             builtGeneration = -1;
    float           builtPairExits  = -1.f;
    unsigned        builds          = 0;
    unsigned        state           = 0;
    // The last published trigger flags. The renderer can refresh its
    // own openForModels between sends without consuming network changes.
    za::Vector<byte> flags;
    auto             members()
    {
        return mem::list(sides, exits, builtFor, builtGeneration, builtPairExits, builds, state, flags);
    }
};
extern mem::Cache<ServerGates> gateWorld;
void                           build();
[[nodiscard]] bool             current();
[[nodiscard]] glm::vec3        nearestPoint(const Side& sd, const glm::vec3& p);

// vr_portals_gates.cpp
ClientState&            crossingState(edict_t* ent);
[[nodiscard]] bool      walkOn();
[[nodiscard]] bool      monsterWalks(edict_t* ent);
[[nodiscard]] bool      triggerActive(const edict_t* trig);
[[nodiscard]] bool      overlaps(const edict_t* a, const edict_t* b);
[[nodiscard]] bool      boxOverlapsAt(const edict_t* a, const glm::vec3& origin, const edict_t* b);
[[nodiscard]] glm::vec3 carried(const Side& sd, const glm::vec3& p);
[[nodiscard]] Side      reverseSide(const Side& entry);
[[nodiscard]] bool      onGate(const Side& sd, const glm::vec3& onPlane, float margin);
[[nodiscard]] glm::vec3 headOf(edict_t* ent);
[[nodiscard]] glm::vec3 torsoOf(edict_t* ent);
[[nodiscard]] bool      engineCarries(int t);
void                    plainTeleporters(za::Vector<teleport::PlainTeleporter>& out); // (`out` cleared by the caller)
[[nodiscard]] float     reachOf(edict_t* ent, const Side& sd, const glm::vec3& origin, float d);
[[nodiscard]] bool      bodyFitsGateAt(edict_t* ent, const Side& sd, const glm::vec3& origin);
[[nodiscard]] bool      inFrontOfOpposite(const Side& sd, const glm::vec3& p);
void                    setVec(float* out, const glm::vec3& v);
void               portalCrossed(edict_t* ent, const Side& sd, edict_t* trig, const glm::vec3& from, int returnSide);
void               crossPlayer(edict_t* ent, const Side& sd, edict_t* trig, ClientState& cs, int returnSide = -1);
[[nodiscard]] bool solidAt(edict_t* ent, const glm::vec3& p);
bool               unstick(edict_t* ent, ClientState& cs);
void               crossMonster(edict_t* ent, const Side& sd, edict_t* trig, ClientState& cs, int returnSide = -1);
[[nodiscard]] int  stuckInGate(edict_t* ent, float* dOut);
bool               unstickMonster(edict_t* ent, ClientState& cs);
[[nodiscard]] bool aiGateSide(int gate, Side& out);

} // namespace qvr::portals::detail

namespace qvr::portals
{
bool      reportReach(int seat);
glm::vec3 hostedPull(const glm::vec3&, const glm::vec3&);

// vr_portals_gates.cpp
void stuck_f();
void turnedTest_f(); // vr_portals_turned_test (vr_portals_gates.cpp)
// The part of a box (lo..hi, about from) carried through gate `sd` that is past the destination's plane, moved in the
// room the gate leads to: the box turned with the gate, not its turned bound (which for 45 degrees is 41% wider each
// way, and could not fit a narrow exit the body fits).
[[nodiscard]] trace_t destHalf(
    const detail::Side& sd,
    const glm::vec3&    from,
    const glm::vec3&    to,
    const float*        lo,
    const float*        hi,
    int                 type,
    edict_t*            ent,
    const float*        plane,
    int                 body); // PORTAL_BODY_... (world.h)
glm::vec3 aiMap(int gate, const glm::vec3& value, bool direction);
int       aiGateCount();
int       aiGateFlags(int gate);
int       aiGateFace(int gate);
glm::vec3 aiGateVec(int gate, int what, const glm::vec3& p);
int aiImage(edict_t* observer, edict_t* target, const glm::vec3& from, const glm::vec3& point, int gate, glm::vec3& image);
void      pullSearchOrigins(const glm::vec3& from, za::Vector<glm::vec3>& out, float range);
glm::vec3 pullImage(const glm::vec3& from, const glm::vec3& point, int* gate);
int       aiRoute(edict_t* entity);

} // namespace qvr::portals
