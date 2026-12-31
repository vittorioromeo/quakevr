// vr_portals_gates.cpp -- part of vr_portals.cpp (see vr_portals.hpp, vr_portals_internal.hpp): crossing a gate (players,
// monsters and what flies, the split body, unsticking), the AI's images and routes through gates, pulls and tosses.

#include <stdlib.h>
#include "q_types.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include <glm/trigonometric.hpp>
#include <glm/vector_relational.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "gl_model.h"
#include "world.h"
#include "host.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/String/String.hpp"
#include "vr_geom.hpp"
#include "vr_hull.hpp"
#include "vr_connection.hpp"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "vr_mem_reset.hpp"
#include "vr_move.hpp"
#include "vr_physics.hpp"
#include "vr_progs.hpp"
#include "vr_server.hpp"
#include "vr_trace_server.hpp"
#include "vr_portals_internal.hpp"
#include "vr_teleport_aim.hpp"
#include "vr_testkit.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_prop.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_progs.h"
#include "vr_api_phys.h"

using namespace qvr;

extern "C" void SV_AddToFatPVS(vec3_t org, mnode_t* node, qmodel_t* worldmodel); // sv_main.c

namespace qvr::portals
{
using namespace detail;

namespace detail
{

seat::PerConnection<ClientState, seat::Replication::Authoritative> clients{"portal crossings"};

int unstuckCount  = 0; // times a player was got out of the wall behind a gate (vr_portals_stuck prints it)
int playerCarries = 0; // players carried through a gate (vr_portals_walktest counts its trials' crossings)
// seat-shared: the server's count, one for the whole game (vr_portals_turned_test's trips)
int playerTeleports = 0;                      // players a teleporter's trigger left to Quake's teleport
int monsterCarries = 0, monsterTeleports = 0; // monsters walked through a gate / left to Quake's teleport (vr_nav_teletest)
// seat-shared: the server's count, one for the whole game (unstickMonster; vr_monster_check prints it)
int monsterUnstuck = 0; // monsters got out of a gate they stood in uncarried

za::Vector<ClientState> monsters; // by edict number

ClientState& crossingState(edict_t* ent)
{
    const int num = NUM_FOR_EDICT(ent);
    // (All of a server's edicts at once: the callers hold the reference while the game's code runs, which can spawn others.)
    if (num > svs.maxclients)
    {
        if (const za::SizeT edicts = static_cast<za::SizeT>(qcvm->max_edicts); monsters.size() < edicts)
        {
            monsters.resize(edicts);
        }
    }
    ClientState& state = num > svs.maxclients ? monsters[static_cast<za::SizeT>(num)] : clients.get(num - 1);
    if (state.generation != mem::serverWorldGeneration())
    {
        state            = {};
        state.generation = mem::serverWorldGeneration();
    }
    return state;
}

[[nodiscard]] bool walkOn()
{
    return enabled() && vr_portals.value > 0.f && vr_portals_walk.value > 0.f && sv.active && sv.state == ss_active &&
           sv.worldmodel;
}

// The gates, made for the map as it is now, if players walk through them.
[[nodiscard]] bool prepareWalkable()
{
    if (!walkOn())
    {
        return false;
    }
    if (!current())
    {
        build();
    }
    return true;
}

// A living monster (not a player) walking (vr_portals_monsters): it goes through gates as a player does (every gate),
// else by Quake's teleport.
[[nodiscard]] bool monsterWalks(edict_t* ent)
{
    return vr_portals_monsters.value > 0.f && !ent->free && NUM_FOR_EDICT(ent) > svs.maxclients &&
           (static_cast<int>(ent->v.flags) & FL_MONSTER) && ent->v.health > 0.f &&
           static_cast<int>(ent->v.solid) == SOLID_SLIDEBOX && static_cast<int>(ent->v.movetype) == MOVETYPE_STEP;
}

// A trigger that takes only who touches it in the moment it is fired (a targetname, not IGNORE_TARGETNAME;
// teleport_use: 0.2 seconds).
[[nodiscard]] bool opensWhenFired(const edict_t* trig)
{
    const bool official             = vr_campaign.value >= 3.f && vr_campaign.value <= 5.f;
    const int  ignoreTargetnameFlag = official ? 4 : 8;
    return PR_GetString(trig->v.targetname)[0] && !(static_cast<int>(trig->v.spawnflags) & ignoreTargetnameFlag);
}

// As teleport_touch: a trigger waiting to be fired is shut until then.
[[nodiscard]] bool triggerActive(const edict_t* trig)
{
    return !trig->free && static_cast<int>(trig->v.solid) == SOLID_TRIGGER &&
           (!opensWhenFired(trig) || trig->v.nextthink >= qcvm->time);
}

[[nodiscard]] bool overlaps(const edict_t* a, const edict_t* b)
{
    for (int i = 0; i < 3; i++)
    {
        if (a->v.absmin[i] > b->v.absmax[i] + 1.f || a->v.absmax[i] < b->v.absmin[i] - 1.f)
        {
            return false;
        }
    }
    return true;
}

// overlaps() for `a`'s box were it at `origin` (linked as SV_LinkEdict links it: a unit out every way).
[[nodiscard]] bool boxOverlapsAt(const edict_t* a, const glm::vec3& origin, const edict_t* b)
{
    for (int i = 0; i < 3; i++)
    {
        if (origin[i] + a->v.mins[i] - 1.f > b->v.absmax[i] + 1.f || origin[i] + a->v.maxs[i] + 1.f < b->v.absmin[i] - 1.f)
        {
            return false;
        }
    }
    return true;
}

// (telecarve) The far side of a gate blasted: pieces of it lie in the exit, and the half of the body already over there
// would start inside one, so every step in is refused (a grunt stood 14 units short of the trigger). Noted by
// VR_PortalBodyMove; kept out this long, it is left to Quake's teleport, which lands at the marker, out in the room.
void noteBlocked(ClientState& cs, int trigger, double now)
{
    constexpr double apart = 0.25; // seconds without a refused step for a new try (a walker thinks each 0.1)
    if (cs.blockedTrigger != trigger || now - cs.blockedSeen > apart)
    {
        cs.blockedSince = now;
    }
    cs.blockedTrigger = trigger;
    cs.blockedSeen    = now;
}

[[nodiscard]] bool exitBlocked(const ClientState& cs, double now)
{
    constexpr double tries = 0.3, apart = 0.25;
    return cs.blockedTrigger >= 0 && now - cs.blockedSeen <= apart && now - cs.blockedSince >= tries;
}

// (telecarve) Each tick, before what can send `ent` through a gate: where a teleporter has just put it, the gate's
// trigger it stands in (the exit's, or a destination marker in one); let go once it has left that.
void settleArrival(const edict_t* ent, ClientState& cs, double now)
{
    if (cs.arrived)
    {
        cs.arrived        = false;
        cs.blockedTrigger = -1;
        cs.heldTrigger    = -1;
        cs.heldSince      = now;
        for (const Side& sd : gateWorld.geometry.sides)
        {
            if (overlaps(ent, EDICT_NUM(sd.trigger)))
            {
                cs.heldTrigger = sd.trigger;
                return;
            }
        }
    }
    else if (cs.heldTrigger >= 0 && (cs.heldTrigger >= qcvm->num_edicts || EDICT_NUM(cs.heldTrigger)->free ||
                                     !overlaps(ent, EDICT_NUM(cs.heldTrigger))))
    {
        cs.heldTrigger = -1;
    }
}

Side reverseSide(const Side& entry)
{
    return reversed(gateWorld.geometry, entry);
}

// The player's head (the client's, from its box; else Quake's view).
[[nodiscard]] glm::vec3 headOf(edict_t* ent)
{
    const VrMove*   move   = server::clientMove(ent);
    const glm::vec3 origin = vec(ent->v.origin);
    return move ? origin + (move->headPos - move->origin) : origin + vec(ent->v.view_ofs);
}

// The player's torso, as his collision box has it: the point on the body's own axis where its middle plane is, the
// plane that halves the box (his feet to the top of his head). A gate takes the player when that plane is through its
// plane: leaning in, reaching with the hands, or brushing the aperture does not cross. The box and not the head,
// because the box is what the world stops: what he collides with and what goes through are then the same thing.
[[nodiscard]] glm::vec3 torsoOf(edict_t* ent)
{
    return vec(ent->v.origin) + glm::vec3{0.f, 0.f, 0.5f * (ent->v.mins[2] + ent->v.maxs[2])};
}

// A recognised gate owns its player trigger even at its frame or below its sill. Waiting there must never bypass
// collision through QuakeC's old teleport. Triggers with no teleporter faces retain Quake's behaviour.
[[nodiscard]] bool engineCarries(int t)
{
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (sd.trigger == t)
        {
            return true;
        }
    }
    return false;
}

// His box swept at the gate's plane: how near that plane his torso's middle plane can be brought (a sill, a ledge or
// bars just past the plane stop the box short). 0 or under: it reaches it and goes through.
[[nodiscard]] float reachOf(edict_t* ent, const Side& sd, const glm::vec3& origin, float d)
{
    if (d <= 0.f)
    {
        return 0.f;
    }
    vec3_t          start{origin.x, origin.y, origin.z};
    const glm::vec3 to = origin - sd.normal * (d + 1.f);
    vec3_t          end{to.x, to.y, to.z};
    const trace_t   tr = SV_Move(start, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
    return tr.startsolid ? d : d - tr.fraction * (d + 1.f);
}

// The effective collision box's footprint on the gate plane must fit inside the opening. A centre inside it is not
// enough: the shoulders may still overlap the frame. Use the same narrowed box as SV_Move, including its hull height.
[[nodiscard]] bool bodyFitsGateAt(edict_t* ent, const Side& sd, const glm::vec3& origin)
{
    vec3_t mins, maxs;
    if (!VR_HullMoveBox(ent, ent->v.mins, ent->v.maxs, mins, maxs))
    {
        VectorCopy(ent->v.mins, mins);
        VectorCopy(ent->v.maxs, maxs);
    }
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 corner    = origin + glm::vec3{(c & 1) ? maxs[0] : mins[0],
                                                       (c & 2) ? maxs[1] : mins[1],
                                                       (c & 4) ? maxs[2] : mins[2]};
        const glm::vec3 projected = corner - sd.normal * (glm::dot(sd.normal, corner) - sd.dist);
        if (!onGate(sd, projected, 0.03125f)) // the hull trace's 1/32-unit contact tolerance
        {
            return false;
        }
    }
    return true;
}

// The box at `p` clear of the world, without the split body (SV_Move's gate halves left out).
[[nodiscard]] bool clearOfWorld(edict_t* ent, const glm::vec3& p)
{
    vec3_t o{p.x, p.y, p.z};
    return !SV_MovePortalHalf(o, ent->v.mins, ent->v.maxs, o, MOVE_NOMONSTERS, ent, nullptr, PORTAL_BODY_NONE).startsolid;
}

// Whether the body at `origin` may go through `sd`: its box fits the opening (a gate in a wall: the split body carries
// it past the plane), or the gate stands free where it passes, the box clear of the world both where it is and carried
// to the exit (dm5's sheets: 4 units thick, a 48-wide opening, its bottom 4 units over the plinth; the box needn't fit an
// opening nothing frames: it went past the sheet uncarried, archive/ROUND25.md "Seamless teleporters: dm5, monsters").
[[nodiscard]] bool crossFits(edict_t* ent, const Side& sd, const glm::vec3& origin)
{
    return bodyFitsGateAt(ent, sd, origin) || (clearOfWorld(ent, origin) && clearOfWorld(ent, carried(sd, origin)));
}

// Whether a monster's box can walk into an upright gate's opening: its bottom at most a step (Quake's STEPSIZE) over
// the floor just in front of it, and the opening as tall as the box from there. e1m1's teleporter (unpaired) has its
// opening on a bar 23 units over the floor: a walker pressed against the bar, never got in, and stood there
// (archive/ROUND25.md "onewaytele"). Monsters walk through every gate (paired or not, as a player); this decides which
// they step into. A gate in the floor or the ceiling, or one standing free where the box would pass it a step up
// (`atPlane`: its origin carried onto the plane; dm5's sheets): yes (as before).
[[nodiscard]] bool monsterCanStepIn(edict_t* ent, const Side& sd, const glm::vec3& atPlane)
{
    constexpr float stepSize = 18.f; // (sv_move.c's STEPSIZE)
    const glm::vec2 n{sd.normal.x, sd.normal.y};
    if (glm::length(n) < 0.7f || crossFits(ent, sd, atPlane + glm::vec3{0.f, 0.f, stepSize}))
    {
        return true;
    }
    // The floor `out` units in front of the opening's bottom middle (64 under it at most); none: startsolid.
    const glm::vec2 mid     = glm::vec2{sd.mins.x + sd.maxs.x, sd.mins.y + sd.maxs.y} * 0.5f;
    const auto      floorAt = [&](float out, float& z)
    {
        const glm::vec2 at = mid + glm::normalize(n) * out;
        vec3_t          start{at.x, at.y, sd.mins.z + 1.f}, end{at.x, at.y, sd.mins.z - 64.f}, none{0.f, 0.f, 0.f};
        const trace_t   tr = SV_Move(start, none, none, end, MOVE_NOMONSTERS, ent);
        z                  = tr.endpos[2];
        return !tr.startsolid;
    };
    // Two steps at most: onto what is just in front of the plane (a sill, a frame's bar), from where its box stands
    // in front of that (or where its feet are, if higher). e1m1: the bar's top is the opening's bottom, 23 over the floor.
    const float reach = za::max(za::max(-ent->v.mins[0], ent->v.maxs[0]), za::max(-ent->v.mins[1], ent->v.maxs[1])) + 4.f;
    float sill = 0.f, before = 0.f;
    if (!floorAt(1.f, sill) || !floorAt(reach, before))
    {
        return true; // (no floor to tell from: as before)
    }
    before          = za::max(before, ent->v.origin[2] + ent->v.mins[2]);
    const float top = za::max(sd.mins.z, sill);
    return top - sill <= stepSize + 0.5f && sill - before <= stepSize + 0.5f &&
           sd.maxs.z - top >= ent->v.maxs[2] - ent->v.mins[2];
}

// A two-sided sheet: whether `p` is in front of the other face of `sd`'s gate (its side turned the other way).
[[nodiscard]] bool inFrontOfOpposite(const Side& sd, const glm::vec3& p)
{
    for (const Side& o : gateWorld.geometry.sides)
    {
        if (&o != &sd && o.trigger == sd.trigger && glm::dot(o.normal, sd.normal) < -0.99f &&
            glm::dot(o.normal, p) - o.dist > 0.f)
        {
            return true;
        }
    }
    return false;
}

void setVec(float* out, const glm::vec3& v)
{
    geom::store(v, out);
}

// Keep the exact transform; the split body trace checks exit clearance without a forward or sideways snap.
// What Quake's teleport does besides moving `ent` (QuakeC's VR_Portal_Crossed: the trigger's targets, what the hands
// carry, the stealth AI's points carried along): where it came from, whether it went back out of the side it was
// leaving (`returnSide`), the gate's yaw, the face it went into and the face in the new room that leads back
// (aiGateFace's numbering; 0 none).
void portalCrossed(edict_t* ent, const Side& sd, edict_t* trig, const glm::vec3& from, int returnSide)
{
    const func_t fn = progs::findFunction("VR_Portal_Crossed");
    if (!fn)
    {
        return;
    }
    const int count = static_cast<int>(gateWorld.geometry.sides.size());
    const int index = returnSide >= 0 ? returnSide : static_cast<int>(&sd - gateWorld.geometry.sides.data());
    int       face = 0, back = 0;
    if (index >= 0 && index < count)
    {
        const int pair  = gateWorld.geometry.sides[index].paired ? gateWorld.geometry.sides[index].pair : -1;
        const int other = pair >= 0 && pair < count ? pair + 1 : 0;
        face            = returnSide >= 0 ? other : index + 1;
        back            = returnSide >= 0 ? index + 1 : other;
    }
    const int oldSelf       = pr_global_struct->self;
    const int oldOther      = pr_global_struct->other;
    pr_global_struct->self  = EDICT_TO_PROG(trig);
    pr_global_struct->other = EDICT_TO_PROG(ent);
    pr_global_struct->time  = qcvm->time;
    setVec(G_VECTOR(OFS_PARM0), from);
    G_FLOAT(OFS_PARM1) = returnSide >= 0 ? 1.f : 0.f;
    G_FLOAT(OFS_PARM2) = sd.yaw;
    G_FLOAT(OFS_PARM3) = static_cast<float>(face);
    G_FLOAT(OFS_PARM4) = static_cast<float>(back);
    PR_ExecuteProgram(fn);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
}

void crossPlayer(edict_t* ent, const Side& sd, edict_t* trig, ClientState& cs, int returnSide)
{
    const double    now  = qcvm->time;
    const glm::vec3 from = vec(ent->v.origin);
    glm::vec3       to   = carried(sd, from);
    // (Several between sends, a teleport's aim through a row of them: one turn for the client, the sum.)
    const float turn = sd.yaw + (cs.turnPending ? cs.turnYaw : 0.f);
    // Entry collision already tested both body halves. Keep the exact mapping and retain the split at the exit
    // until the trailing half clears it; a backing wall must not force a forward jump after the torso crosses.

    setVec(ent->v.origin, to);
    setVec(ent->v.oldorigin, to);
    setVec(ent->v.velocity, sd.turn * vec(ent->v.velocity));
    const float* head = server::clientHeadAngles(ent);
    const float  yaw  = head ? head[YAW] + turn : ent->v.v_angle[YAW] + sd.yaw;
    // (A headset's view is its own, this only faces the play space. A flat-screen player's view IS this: the pitch he
    // looks at stays. The client continues from its current view, VR_FlatPortalAngle.)
    ent->v.angles[PITCH] = progs::fieldFloatOr(ent, progs::fields().vr_flatscreen, 0.f) != 0.f ? ent->v.v_angle[PITCH] : 0.f;
    ent->v.angles[ROLL] = 0.f;
    ent->v.angles[YAW]  = anglemod(yaw);
    ent->v.v_angle[YAW] = anglemod(ent->v.v_angle[YAW] + sd.yaw);
    ent->v.fixangle     = 1;
    ent->v.flags        = static_cast<float>(static_cast<int>(ent->v.flags) & ~FL_ONGROUND);
    SV_LinkEdict(ent, true);
    cs.crossed     = now;
    cs.arrived     = true;
    cs.leavingSide = returnSide >= 0 ? -1 : static_cast<int>(&sd - gateWorld.geometry.sides.data());
    ++playerCarries;
    Con_DPrintf("VR portal: carried edict %d through side %d: %.0f %.0f %.0f -> %.0f %.0f %.0f\n",
                NUM_FOR_EDICT(ent),
                returnSide >= 0 ? returnSide : cs.leavingSide,
                from.x,
                from.y,
                from.z,
                to.x,
                to.y,
                to.z);

    // Send at the same instant as fixangle, to the crossing player only.
    cs.turnYaw     = za::remainder(turn, 360.f);
    cs.turnPending = true;

    // What Quake's teleport does besides moving him (QuakeC: its targets, what the hands carry).
    portalCrossed(ent, sd, trig, from, returnSide);
}

// A box swept past `ent` (his own box: a gate's split body included, SV_Move takes each half in its room).
[[nodiscard]] trace_t swept(edict_t*         ent,
                            const glm::vec3& from,
                            const glm::vec3& mins,
                            const glm::vec3& maxs,
                            const glm::vec3& to,
                            int              type)
{
    vec3_t a{from.x, from.y, from.z}, lo{mins.x, mins.y, mins.z}, hi{maxs.x, maxs.y, maxs.z}, b{to.x, to.y, to.z};
    return SV_Move(a, lo, hi, b, type, ent);
}

// The player's box in the world's solid at `p`.
[[nodiscard]] bool solidAt(edict_t* ent, const glm::vec3& p)
{
    return swept(ent, p, vec(ent->v.mins), vec(ent->v.maxs), p, MOVE_NOMONSTERS).startsolid;
}

// The safety net (vr_portals_unstick): a player found in the wall behind a gate - his box in the world's solid where he
// stands, his torso by a gate's plane (in front of it by less than his box's half depth, or behind it, up to his box's
// depth and a step more) over its aperture - is got out at once: carried on through if his torso is past the plane and
// he fits at the far side (a little further on if the exit's floor or the wall behind it holds him), else put back in
// front of the plane, else carried on after all. Never left in the wall, however he got there.
bool unstick(edict_t* ent, ClientState& cs)
{
    if (vr_portals_unstick.value <= 0.f || static_cast<int>(ent->v.movetype) != MOVETYPE_WALK)
    {
        return false; // (noclip goes through walls: let it)
    }
    const glm::vec3 origin = vec(ent->v.origin), torso = torsoOf(ent), size = vec(ent->v.maxs) - vec(ent->v.mins);
    const Side*     best  = nullptr;
    float           bestD = 0.f, bestHalf = 0.f;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const float d    = glm::dot(sd.normal, torso) - sd.dist;
        const float half = 0.5f * glm::dot(glm::abs(sd.normal), size);
        if (d > half || d < -(2.f * half + 32.f) || !onGate(sd, torso - sd.normal * d, 8.f) ||
            (best && za::fabs(d) >= za::fabs(bestD)))
        {
            continue;
        }
        best     = &sd;
        bestD    = d;
        bestHalf = half;
    }
    if (!best || !solidAt(ent, origin))
    {
        return false;
    }
    const Side&     sd         = *best;
    const int       index      = static_cast<int>(&sd - gateWorld.geometry.sides.data());
    const glm::vec3 exitNormal = sd.turn * -sd.normal;
    const auto      complete   = [&]() -> bool
    {
        const int oldLeaving = cs.leavingSide;
        cs.leavingSide       = index; // (its trailing half behind the exit's plane is split as a crossing's is)
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float k = 0.f; k <= 2.f * bestHalf + 32.f; k += 2.f)
        {
            const glm::vec3 to = carried(sd, origin) + exitNormal * k;
            if (!solidAt(ent, to))
            {
                crossPlayer(ent, sd, EDICT_NUM(sd.trigger), cs);
                setVec(ent->v.origin, to);
                setVec(ent->v.oldorigin, to);
                SV_LinkEdict(ent, true);
                Con_DPrintf("VR portal: unstuck edict %d: carried on through side %d (%.0f on)\n", NUM_FOR_EDICT(ent), index, k);
                return true;
            }
        }
        cs.leavingSide = oldLeaving;
        return false;
    };
    const auto revert = [&]() -> bool
    {
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): a k/16 step: no drift that changes the count
        for (float k = za::max(-bestD, 0.f) + 1.f; k <= za::max(-bestD, 0.f) + bestHalf + 32.f; k += 2.f)
        {
            const glm::vec3 to = origin + sd.normal * k;
            if (!solidAt(ent, to))
            {
                setVec(ent->v.origin, to);
                setVec(ent->v.oldorigin, to);
                SV_LinkEdict(ent, true);
                Con_DPrintf("VR portal: unstuck edict %d: back out of side %d (%.0f)\n", NUM_FOR_EDICT(ent), index, k);
                return true;
            }
        }
        return false;
    };
    const bool open = triggerActive(EDICT_NUM(sd.trigger)); // (one not fired yet takes nobody)
    const bool done = bestD < 0.f ? ((open && complete()) || revert()) : (revert() || (open && complete()));
    if (done)
    {
        unstuckCount++;
    }
    else
    {
        Con_DPrintf("VR portal: edict %d stuck by side %d (torso %.1f): no way out found\n", NUM_FOR_EDICT(ent), index, bestD);
    }
    return done;
}

// A monster carried through (VR_PortalMonsterCross): where it is, how it moves, where it faces and means to (ideal_yaw)
// turned and shifted by the side's mapping; then what Quake's teleport does besides moving it (VR_Portal_Crossed: the
// trigger's targets). No flash, no telefrag: it walked through.
void crossMonster(edict_t* ent, const Side& sd, edict_t* trig, ClientState& cs, int returnSide)
{
    const glm::vec3 from = vec(ent->v.origin);
    const glm::vec3 to   = carried(sd, from);
    setVec(ent->v.origin, to);
    setVec(ent->v.oldorigin, to);
    setVec(ent->v.velocity, sd.turn * vec(ent->v.velocity));
    ent->v.angles[YAW] = anglemod(ent->v.angles[YAW] + sd.yaw);
    ent->v.ideal_yaw   = anglemod(ent->v.ideal_yaw + sd.yaw);
    SV_LinkEdict(ent, true);
    cs.crossed     = qcvm->time;
    cs.arrived     = true;
    cs.leavingSide = returnSide >= 0 ? -1 : static_cast<int>(&sd - gateWorld.geometry.sides.data());
    cs.lastTorso   = torsoOf(ent);
    ++monsterCarries;
    Con_DPrintf("VR portal: carried monster %d through side %d: %.1f %.1f %.1f -> %.1f %.1f %.1f\n",
                NUM_FOR_EDICT(ent),
                returnSide >= 0 ? returnSide : cs.leavingSide,
                from.x,
                from.y,
                from.z,
                to.x,
                to.y,
                to.z);
    portalCrossed(ent, sd, trig, from, returnSide);
}

// A monster stuck in a gate: its torso behind a gate's plane (by up to its box's depth and a step more) over the
// opening, and its box through the plane or in the world's solid where it stands, uncarried. The gate shows the part of
// it past the plane at the far side while its body stays here: seen in part there, unhittable there (ogreinvis). Never
// a monster's state for more than its crossing's tick; -1 if not stuck, else the side (`dOut`: its torso's distance).
[[nodiscard]] int stuckInGate(edict_t* ent, float* dOut)
{
    const glm::vec3 torso = torsoOf(ent), size = vec(ent->v.maxs) - vec(ent->v.mins);
    int             best  = -1;
    float           bestD = 0.f;
    for (int i = 0; i < static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        const Side& sd   = gateWorld.geometry.sides[static_cast<za::SizeT>(i)];
        const float d    = glm::dot(sd.normal, torso) - sd.dist;
        const float half = 0.5f * glm::dot(glm::abs(sd.normal), size);
        // (Behind one face of a two-sided sheet is in front of its other: entering that one, not stuck in this.)
        if (d >= 0.f || d < -(2.f * half + 32.f) || !onGate(sd, torso - sd.normal * d, 8.f) ||
            (best >= 0 && za::fabs(d) >= za::fabs(bestD)) || inFrontOfOpposite(sd, torso))
        {
            continue;
        }
        best  = i;
        bestD = d;
    }
    if (best < 0)
    {
        return -1;
    }
    const Side& sd   = gateWorld.geometry.sides[static_cast<za::SizeT>(best)];
    const float half = 0.5f * glm::dot(glm::abs(sd.normal), size);
    if (bestD <= -half && !solidAt(ent, vec(ent->v.origin)))
    {
        return -1; // (wholly behind the plane in the open: behind a gate standing free, not in it)
    }
    if (dOut)
    {
        *dOut = bestD;
    }
    return best;
}

// The safety net for monsters (vr_portals_unstick), as unstick is for players: a monster stuck in a gate (stuckInGate:
// a step past its trigger, a save from before this net) is carried on through if it fits at the far side (a little
// further on if the exit's floor or the wall behind it holds it) and the trigger is active, else put back in front of
// the plane. Runs from VR_PortalMonsterCross, so a loaded save's stuck monster is got out at its first tick.
bool unstickMonster(edict_t* ent, ClientState& cs)
{
    if (vr_portals_unstick.value <= 0.f)
    {
        return false;
    }
    float     d     = 0.f;
    const int index = stuckInGate(ent, &d);
    if (index < 0)
    {
        return false;
    }
    const Side&     sd     = gateWorld.geometry.sides[static_cast<za::SizeT>(index)];
    edict_t*        trig   = EDICT_NUM(sd.trigger);
    const glm::vec3 origin = vec(ent->v.origin), size = vec(ent->v.maxs) - vec(ent->v.mins);
    const float     half = 0.5f * glm::dot(glm::abs(sd.normal), size);
    if (triggerActive(trig))
    {
        const glm::vec3 exitNormal = sd.turn * -sd.normal;
        const int       oldLeaving = cs.leavingSide;
        cs.leavingSide             = index; // (its trailing half behind the exit's plane is split as a crossing's is)
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float k = 0.f; k <= 2.f * half + 32.f; k += 2.f)
        {
            const glm::vec3 to = carried(sd, origin) + exitNormal * k;
            if (!solidAt(ent, to))
            {
                crossMonster(ent, sd, trig, cs);
                setVec(ent->v.origin, to);
                setVec(ent->v.oldorigin, to);
                SV_LinkEdict(ent, true);
                cs.lastTorso = torsoOf(ent);
                ++monsterUnstuck;
                Con_DPrintf("VR portal: unstuck monster %d: carried on through side %d (%.0f on)\n",
                            NUM_FOR_EDICT(ent),
                            index,
                            k);
                return true;
            }
        }
        cs.leavingSide = oldLeaving;
    }
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): a k/16 step: no drift that changes the count
    for (float k = -d + 1.f; k <= -d + half + 32.f; k += 2.f)
    {
        const glm::vec3 to = origin + sd.normal * k;
        if (!solidAt(ent, to))
        {
            setVec(ent->v.origin, to);
            setVec(ent->v.oldorigin, to);
            SV_LinkEdict(ent, true);
            cs.lastTorso = torsoOf(ent);
            ++monsterUnstuck;
            Con_DPrintf("VR portal: unstuck monster %d: back out of side %d (%.0f)\n", NUM_FOR_EDICT(ent), index, k);
            return true;
        }
    }
    Con_DPrintf("VR portal: monster %d stuck in side %d (torso %.1f): no way out found\n", NUM_FOR_EDICT(ent), index, d);
    return false;
}
} // namespace detail
} // namespace qvr::portals

// Keep the relative turn and absolute angle together even on packet loss or in a recorded demo.
extern "C" void VR_WritePortalTurn(sizebuf_t* msg, edict_t* ent)
{
    const int slot = progs::clientSlot(ent);
    if (slot < 0 || slot >= MAX_SCOREBOARD)
        return;
    auto& cs = portals::detail::clients.get(slot);
    if (!cs.turnPending)
        return;
    cs.turnPending = false;
    if (cs.generation != mem::serverWorldGeneration() || !ent->v.fixangle)
        return;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PORTALTURN);
    MSG_WriteFloat(msg, cs.turnYaw);
}

// SV_Move: while straddling a gate, each half of the body collides in its own room. The normal, intact world trace
// remains the fallback outside a fully fitting aperture, and the gate's rim limits lateral motion during entry.
// A monster's too (vr_portals_monsters), at every gate.
extern "C" int VR_PortalBodyMove(
    edict_t*     ent,
    const float* start,
    const float* mins,
    const float* maxs,
    const float* end,
    int          type,
    trace_t*     trace)
{
    using namespace qvr::portals;
    if (!ent || !walkOn() || (type != MOVE_NORMAL && type != MOVE_NOMONSTERS) || NUM_FOR_EDICT(ent) < 1 ||
        (NUM_FOR_EDICT(ent) > svs.maxclients && !monsterWalks(ent)) || ent->v.health <= 0.f ||
        vec(mins) != vec(ent->v.mins) || vec(maxs) != vec(ent->v.maxs))
    {
        return 0;
    }
    if (!current())
    {
        build();
    }
    const glm::vec3 a = vec(start), b = vec(end);
    const glm::vec3 torso = a + glm::vec3{0.f, 0.f, 0.5f * (mins[2] + maxs[2])};
    const Side*     gate  = nullptr;
    Side            exitGate;
    ClientState&    state = crossingState(ent);
    if (state.leavingSide >= 0 && state.leavingSide < static_cast<int>(gateWorld.geometry.sides.size()))
    {
        const Side& entry = gateWorld.geometry.sides[state.leavingSide];
        exitGate          = reverseSide(entry);
        vec3_t lo, hi;
        if (!VR_HullMoveBox(ent, mins, maxs, lo, hi))
        {
            VectorCopy(mins, lo);
            VectorCopy(maxs, hi);
        }
        bool clear = true;
        for (int c = 0; c < 8; c++)
        {
            const glm::vec3 p = a + glm::vec3{(c & 1) ? hi[0] : lo[0], (c & 2) ? hi[1] : lo[1], (c & 4) ? hi[2] : lo[2]};
            clear &= glm::dot(exitGate.normal, p) - exitGate.dist > 0.03125f;
        }
        if (clear || !bodyFitsGateAt(ent, exitGate, a))
        {
            state.leavingSide = -1;
        }
        else
        {
            gate = &exitGate;
        }
    }
    float nearest = kCross;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (gate == &exitGate)
        {
            break;
        }
        const float d = glm::dot(sd.normal, torso) - sd.dist;
        if (d < -kCross || za::fabs(d) >= nearest || !triggerActive(EDICT_NUM(sd.trigger)) || !bodyFitsGateAt(ent, sd, a))
        {
            continue;
        }
        // Do not enter a sheet's opposite face while leaving it: the body in front of the sheet's other face (the same
        // gate's side turned the other way) walking into that face. (Any torso behind a plane walking back out of it
        // was taken for that, and a player half through a gate in a wall, not carried yet, could not back out of it:
        // he stood frozen in the wall, archive/ROUND21.md "Teleporters: shooting yourself, stuck behind a gate".)
        if (d < 0.f && glm::dot(sd.normal, b - a) > 0.f && inFrontOfOpposite(sd, torso))
        {
            continue;
        }
        nearest = za::fabs(d);
        gate    = &sd;
    }
    if (!gate)
    {
        return 0;
    }
    const Side& sd    = *gate;
    float       limit = 1.f;
    if (!bodyFitsGateAt(ent, sd, b))
    {
        float lo = 0.f, hi = 1.f;
        for (int i = 0; i < 24; i++)
        {
            const float mid = (lo + hi) * 0.5f;
            if (bodyFitsGateAt(ent, sd, glm::mix(a, b, mid)))
            {
                lo = mid;
            }
            else
            {
                hi = mid;
            }
        }
        limit = lo;
    }
    const glm::vec3 stop = glm::mix(a, b, limit);
    vec3_t          boxLo, boxHi;
    if (!VR_HullMoveBox(ent, mins, maxs, boxLo, boxHi))
    {
        VectorCopy(mins, boxLo);
        VectorCopy(maxs, boxHi);
    }
    vec3_t          from{a.x, a.y, a.z}, to{stop.x, stop.y, stop.z};
    float           sourcePlane[4]{sd.normal.x, sd.normal.y, sd.normal.z, sd.dist};
    trace_t         source = SV_MovePortalHalf(from, boxLo, boxHi, to, type, ent, sourcePlane, PORTAL_BODY_HERE);
    const glm::vec3 ahead  = sd.turn * -sd.normal;
    const float     destPlane[4]{ahead.x, ahead.y, ahead.z, glm::dot(ahead, sd.to)};
    trace_t dest = destHalf(sd, carried(sd, a), carried(sd, stop), boxLo, boxHi, type, ent, destPlane, PORTAL_BODY_THERE);
    const bool destHit = dest.fraction < source.fraction;
    *trace             = destHit ? dest : source;
    if (destHit)
    {
        const glm::vec3 normal = glm::transpose(sd.turn) * vec(dest.plane.normal);
        setVec(trace->plane.normal, normal);
        trace->plane.dist = dest.plane.dist - glm::dot(vec(dest.plane.normal), sd.to) + glm::dot(normal, sd.from);
    }
    trace->startsolid = source.startsolid || dest.startsolid;
    trace->allsolid   = source.allsolid || dest.allsolid;
    if (gate != &exitGate && dest.ent && !ZA_STRCMP(PR_GetString(dest.ent->v.classname), "func_qvr_brush") &&
        (dest.startsolid || (destHit && dest.fraction < 0.05f && glm::dot(b - a, sd.normal) < 0.f)))
    {
        noteBlocked(state, sd.trigger, pr_global_struct->time);
    }
    trace->fraction *= limit;
    if (limit < 1.f && trace->fraction >= limit && !trace->startsolid)
    {
        const glm::vec3 tangent = (b - a) - sd.normal * glm::dot(sd.normal, b - a);
        if (glm::length(tangent) > 1e-6f)
        {
            setVec(trace->plane.normal, -glm::normalize(tangent));
        }
        trace->ent = qcvm->edicts;
    }
    setVec(trace->endpos, glm::mix(a, b, trace->fraction));
    return 1;
}

namespace qvr::portals
{
trace_t destHalf(const detail::Side& sd,
                 const glm::vec3&    from,
                 const glm::vec3&    to,
                 const float*        lo,
                 const float*        hi,
                 int                 type,
                 edict_t*            ent,
                 const float*        plane,
                 int                 body)
{
    glm::vec3 boundLo{1e9f}, boundHi{-1e9f};
    for (int c = 0; c < 8; c++)
    {
        const glm::vec3 p = sd.turn * glm::vec3{(c & 1) ? hi[0] : lo[0], (c & 2) ? hi[1] : lo[1], (c & 4) ? hi[2] : lo[2]};
        boundLo = glm::min(boundLo, p);
        boundHi = glm::max(boundHi, p);
    }
    vec3_t a{from.x, from.y, from.z}, b{to.x, to.y, to.z};
    vec3_t mins{boundLo.x, boundLo.y, boundLo.z}, maxs{boundHi.x, boundHi.y, boundHi.z};
    bool   square = true; // a whole number of right angles: that bound is the box
    for (int axis = 0; axis < 3; axis++)
    {
        const glm::vec3 column = glm::abs(sd.turn[axis]);
        square &= za::max(column.x, za::max(column.y, column.z)) > 0.9999f;
    }
    if (square)
    {
        return SV_MovePortalHalf(a, mins, maxs, b, type, ent, plane, body);
    }
    const float turned[12]{sd.turn[0].x,
                           sd.turn[0].y,
                           sd.turn[0].z,
                           sd.turn[1].x,
                           sd.turn[1].y,
                           sd.turn[1].z,
                           sd.turn[2].x,
                           sd.turn[2].y,
                           sd.turn[2].z,
                           (hi[0] - lo[0]) * 0.5f,
                           (hi[1] - lo[1]) * 0.5f,
                           (hi[2] - lo[2]) * 0.5f};
    return SV_MovePortalTurned(a, mins, maxs, b, type, ent, plane, turned, body);
}

namespace
{
struct TurnedTally : testkit::Tally
{
    int tripsAt = 0, mtripsAt = 0; // its "mark"
};
TurnedTally turnedTally; // vr_portals_turned_test's
} // namespace

namespace detail
{
[[nodiscard]] edict_t* gateWalker(const char* classname); // (below)
}

// vr_portals_turned_test start | at <label> <x> <y> <most> | past <label> <x> <y> <yaw> <least> | end
// (Misc/quakevr/teleporters/turned_exit_test.sh): "at": the player is within <most> units of x y; "past": at least
// <least> units along yaw beyond x y. "end" prints "vr_portals_turned_test: N passed, M failed". And (telecarve):
//   lock <side> | fire <side>          the side's trigger given a targetname (shut until fired), and fired (teleport_use)
//   dest <side> <x> <y>                its destination marker moved there
//   mark | trips <label> <n>           the player went through teleporters n times since the mark (walked or Quake's)
//   mat <label> <x> <y> <most> | mtrips <label> <n>    "at" and "trips" of the map's first live grunt
// What "lock", "fire" and "dest" do to the side's entities; false: no such step, or side.
[[nodiscard]] bool gateStep(const char* step)
{
    if (!current())
    {
        build();
    }
    const int side = Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : -1;
    if (side < 0 || side >= static_cast<int>(gateWorld.geometry.sides.size()))
    {
        return false;
    }
    edict_t* const trig = EDICT_NUM(gateWorld.geometry.sides[static_cast<za::SizeT>(side)].trigger);
    if (!ZA_STRCMP(step, "lock"))
    {
        trig->v.targetname = PR_SetEngineString("qvr_locked");
        trig->v.nextthink  = 0.f;
        return true;
    }
    if (!ZA_STRCMP(step, "fire"))
    {
        const func_t use = progs::findFunction("teleport_use");
        if (use)
        {
            const int oldSelf      = pr_global_struct->self;
            pr_global_struct->self = EDICT_TO_PROG(trig);
            PR_ExecuteProgram(use);
            pr_global_struct->self = oldSelf;
        }
        return use != 0;
    }
    for (int i = 1; !ZA_STRCMP(step, "dest") && Cmd_Argc() > 4 && i < qcvm->num_edicts; i++)
    {
        edict_t* const e = EDICT_NUM(i);
        if (!e->free && PR_GetString(trig->v.target)[0] &&
            !ZA_STRCMP(PR_GetString(e->v.targetname), PR_GetString(trig->v.target)))
        {
            e->v.origin[0] = Q_atof(Cmd_Argv(3));
            e->v.origin[1] = Q_atof(Cmd_Argv(4));
            SV_LinkEdict(e, false);
            return true;
        }
    }
    return false;
}

void turnedTest_f()
{
    const bool            running = sv.active;
    constexpr const char* name    = "vr_portals_turned_test";
    const char*           step    = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!ZA_STRCMP(step, "start"))
    {
        turnedTally.reset();
        return;
    }
    if (!ZA_STRCMP(step, "end"))
    {
        turnedTally.verdict(name);
        return;
    }
    if (running && (!ZA_STRCMP(step, "lock") || !ZA_STRCMP(step, "fire") || !ZA_STRCMP(step, "dest")))
    {
        const progs::ServerVm serverVm;
        turnedTally.check(gateStep(step), name, va("%s: no such side, or nothing to change", step));
        return;
    }
    if (!ZA_STRCMP(step, "mark"))
    {
        turnedTally.tripsAt  = playerCarries + playerTeleports;
        turnedTally.mtripsAt = monsterCarries + monsterTeleports;
        return;
    }
    const bool walker = step[0] == 'm';
    if ((!ZA_STRCMP(step, "trips") || !ZA_STRCMP(step, "mtrips")) && Cmd_Argc() > 3)
    {
        const int walked = walker ? monsterCarries : playerCarries, quake = walker ? monsterTeleports : playerTeleports;
        const int trips = walked + quake - (walker ? turnedTally.mtripsAt : turnedTally.tripsAt);
        Con_Printf("%s: %s: %d trips (since the map: %d walked, %d Quake's)\n", name, Cmd_Argv(2), trips, walked, quake);
        turnedTally.check(trips == Q_atoi(Cmd_Argv(3)), name, va("%s: %d trips, not %s", Cmd_Argv(2), trips, Cmd_Argv(3)));
        return;
    }
    const progs::ServerVm serverVm;
    edict_t* const        player = !running ? nullptr
                                   : walker ? gateWalker("monster_army")
                                            : progs::placementPlayer(Cmd_LocalSeat());
    if (!player || Cmd_Argc() < 6)
    {
        turnedTally.check(false, name, "no player, or too few arguments");
        return;
    }
    const glm::vec2 at{player->v.origin[0], player->v.origin[1]};
    const glm::vec2 point{Q_atof(Cmd_Argv(3)), Q_atof(Cmd_Argv(4))};
    if (!ZA_STRCMP(step, "at") || !ZA_STRCMP(step, "mat"))
    {
        const float off = glm::distance(at, point);
        Con_Printf("%s: %s: the player at %.1f %.1f, %.1f units from %.1f %.1f\n",
                   name,
                   Cmd_Argv(2),
                   static_cast<double>(at.x),
                   static_cast<double>(at.y),
                   static_cast<double>(off),
                   static_cast<double>(point.x),
                   static_cast<double>(point.y));
        turnedTally.check(off <= Q_atof(Cmd_Argv(5)), name, va("%s: not there", Cmd_Argv(2)));
    }
    else if (!ZA_STRCMP(step, "past") && Cmd_Argc() > 6)
    {
        const float yaw   = glm::radians(Q_atof(Cmd_Argv(5)));
        const float along = glm::dot(at - point, glm::vec2{ZA_MATH_COSF(yaw), ZA_MATH_SINF(yaw)});
        Con_Printf("%s: %s: the player at %.1f %.1f, %.1f units beyond %.1f %.1f\n",
                   name,
                   Cmd_Argv(2),
                   static_cast<double>(at.x),
                   static_cast<double>(at.y),
                   static_cast<double>(along),
                   static_cast<double>(point.x),
                   static_cast<double>(point.y));
        turnedTally.check(along >= Q_atof(Cmd_Argv(6)), name, va("%s: not through", Cmd_Argv(2)));
    }
}
} // namespace qvr::portals

namespace qvr::portals
{
namespace
{
// The gate his body stands in the middle of: the side whose plane his torso's middle plane is nearest to (a sheet's two
// sides: the one his body is in, not the one behind it), his torso past it over its aperture, his box fitting it. Its
// trigger touched and active, as Quake's teleport would need it. `inward`: moving into its face (a walk:
// VR_PortalClientCross); else however he got there (a teleport's arrival: VR_PortalTeleportArrive).
// VR_PortalTeleportArrive: the player a teleport landed in a gate's trigger below its opening, and when (that tick
// Quake's teleport takes him: portalHandles).
struct TeleportArrival
{
    const edict_t* who{nullptr};
    double         time{-1.0};
};
TeleportArrival teleportArrival; // seat-shared: the server's (one a server tick)

[[nodiscard]] const Side* enteredSide(edict_t* ent, bool inward)
{
    const glm::vec3 torso = torsoOf(ent);
    const Side*     best  = nullptr;
    float           bestD = kCross;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const edict_t* trig = EDICT_NUM(sd.trigger);
        if (!triggerActive(trig) || !overlaps(ent, trig))
        {
            continue;
        }
        const float d = glm::dot(sd.normal, torso) - sd.dist;
        // A thick two-sided sheet has another face behind this one. Being behind that opposite face is not entry:
        // the body must move into this face, rather than away from it or merely jump in front of the sheet.
        if (d > 0.f || za::fabs(d) >= bestD || (inward && glm::dot(sd.normal, vec(ent->v.velocity)) >= 0.f) ||
            !onGate(sd, torso - sd.normal * d, kAperture) || !crossFits(ent, sd, vec(ent->v.origin)))
        {
            continue;
        }
        best  = &sd;
        bestD = za::fabs(d);
    }
    return best;
}
} // namespace
} // namespace qvr::portals

// VR_ClientSpecialMove (SV_Physics_Client, before the move): the player carried through a seamless teleporter (its
// trigger touched, active) once his torso reaches the plane and his collision box fits the aperture.
extern "C" void VR_PortalClientCross(edict_t* ent)
{
    using namespace qvr::portals;
    if (!walkOn())
    {
        return;
    }
    if (!current())
    {
        build();
    }
    const int num = NUM_FOR_EDICT(ent) - 1;
    if (gateWorld.geometry.sides.empty() || num < 0 || num >= MAX_SCOREBOARD || ent->v.health <= 0.f)
    {
        return;
    }
    ClientState& cs  = crossingState(ent);
    const double now = qcvm->time;
    settleArrival(ent, cs, now);
    if (cs.leavingSide >= 0 && cs.leavingSide < static_cast<int>(gateWorld.geometry.sides.size()))
    {
        const int  index    = cs.leavingSide;
        const Side exitGate = reverseSide(gateWorld.geometry.sides[index]);
        if (glm::dot(exitGate.normal, torsoOf(ent)) < exitGate.dist && crossFits(ent, exitGate, vec(ent->v.origin)))
        {
            crossPlayer(ent, exitGate, EDICT_NUM(exitGate.trigger), cs, index);
            return;
        }
    }
    if (cs.crossed == now || unstick(ent, cs)) // (one crossing a tick; out of a gate's wall)
    {
        return;
    }
    const Side* best = enteredSide(ent, true);
    if (!best)
    {
        return;
    }
    // Collision must let the torso actually reach the plane. A frame or sill stopping the box is never permission
    // to cross; raised openings require a jump into them.
    crossPlayer(ent, *best, EDICT_NUM(best->trigger), cs);
}

// ---- A teleport's aim through teleporters (throughgate; vr_teleport_aim.hpp)

namespace qvr::teleport
{
using namespace portals;
using namespace portals::detail;

namespace
{
struct PlainScratch
{
    za::Vector<PlainTeleporter> list;
};
mem::Scratch<PlainScratch> plainScratch{"server teleport plain teleporters"}; // seat-shared: rebuilt before each use
} // namespace

Aim serverResolve(edict_t* ent, const glm::vec3& end)
{
    PlainScratch& plain = plainScratch;
    plain.list.clear();
    portals::detail::plainTeleporters(plain.list);
    const auto move =
        [ent](const glm::vec3& from, const glm::vec3& mins, const glm::vec3& maxs, const glm::vec3& to, int type)
    { return za::makeOptional(swept(ent, from, mins, maxs, to, type)); };
    const auto open = [](const Side& side) { return triggerActive(EDICT_NUM(side.trigger)); };
    return resolveIn({move, prepareWalkable() ? &gateWorld.geometry : nullptr, open, plain.list},
                     vec(ent->v.mins),
                     vec(ent->v.maxs),
                     vec(ent->v.origin),
                     end);
}

bool serverPassages(edict_t* ent, const Aim& aim)
{
    ClientState& cs = crossingState(ent);
    for (int i = 0; i < aim.through; i++)
    {
        const Passage& p = aim.passages[i];
        if (p.side < 0 || p.side >= static_cast<int>(gateWorld.geometry.sides.size()))
        {
            return false;
        }
        const Side& sd = gateWorld.geometry.sides[p.side];
        // Into the opening first, touching what one walking in touches (the start map's skill triggers).
        setVec(ent->v.origin, p.in);
        setVec(ent->v.oldorigin, p.in);
        SV_LinkEdict(ent, true);
        if (ent->free || ent->v.health <= 0.f || vec(ent->v.origin) != p.in)
        {
            return false;
        }
        crossPlayer(ent, sd, EDICT_NUM(sd.trigger), cs);
        if (ent->free || ent->v.health <= 0.f || glm::distance(vec(ent->v.origin), p.out) > 1.f)
        {
            return false;
        }
    }
    cs.leavingSide = -1; // (he stands clear of the last exit: nothing trails behind its plane)
    return true;
}

void serverWriteAll(sizebuf_t* msg)
{
    MSG_WriteByte(msg, svc_stufftext);
    MSG_WriteString(msg, "//vr_aimthrough 1\n");
}
} // namespace qvr::teleport

// VR_ClientTeleport (teleport2): a player teleported to a spot past a gate's plane (the aim goes through a teleporter's
// trigger: the start map's skill gates aimed into) is carried through it as walking into it would carry him (QuakeC's
// teleport_touch leaves players to the gates). Linked where he now is.
extern "C" void VR_PortalTeleportArrive(edict_t* ent)
{
    using namespace qvr::portals;
    if (!walkOn())
    {
        return;
    }
    if (!current())
    {
        build();
    }
    const int num = NUM_FOR_EDICT(ent) - 1;
    if (gateWorld.geometry.sides.empty() || num < 0 || num >= MAX_SCOREBOARD || ent->v.health <= 0.f)
    {
        return;
    }
    ClientState& cs = crossingState(ent);
    if (cs.crossed == qcvm->time)
    {
        return;
    }
    // Touching a gate's trigger he can't enter as he stands (its opening over a sill he would jump into: the start
    // map's skill gates, 32 units up): Quake's teleport takes him as the post-think links him (portalHandles: none for
    // him this tick), as it did before the see-through gates.
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (triggerActive(EDICT_NUM(sd.trigger)) && overlaps(ent, EDICT_NUM(sd.trigger)) && !enteredSide(ent, false))
        {
            Con_DPrintf("teleport: arrived in gate side %d's trigger, not into its opening: Quake's teleport\n",
                        static_cast<int>(&sd - gateWorld.geometry.sides.data()));
            teleportArrival = {ent, qcvm->time};
            return;
        }
    }
    if (const Side* sd = enteredSide(ent, false))
    {
        Con_DPrintf("teleport: arrived past gate side %d: carried through it\n",
                    static_cast<int>(sd - gateWorld.geometry.sides.data()));
        crossPlayer(ent, *sd, EDICT_NUM(sd->trigger), cs);
    }
}

namespace qvr::portals
{

// vr_portals_stuck (Debug > Teleporters): whether the local player's box is in the world's solid where he stands (a
// gate's split body included: each half in its own room), the gate side nearest his torso and how far his torso is in
// front of its plane (under 0: behind it), and how many times he was got out of the wall behind a gate.
void stuck_f()
{
    edict_t* ent = progs::placementPlayer(Cmd_LocalSeat());
    if (!ent || !enabled())
    {
        Con_Printf("portal stuck: no server, or teleporters off\n");
        return;
    }
    progs::ServerVm serverVm;
    if (!current())
    {
        build();
    }
    vec3_t          o{ent->v.origin[0], ent->v.origin[1], ent->v.origin[2]};
    const trace_t   tr       = SV_Move(o, ent->v.mins, ent->v.maxs, o, MOVE_NOMONSTERS, ent);
    const glm::vec3 torso    = torsoOf(ent);
    int             nearest  = -1;
    float           nearestD = 1e9f;
    for (int i = 0; i < static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        const Side& sd = gateWorld.geometry.sides[static_cast<za::SizeT>(i)];
        const float d  = glm::dot(sd.normal, torso) - sd.dist;
        if (za::fabs(d) < za::fabs(nearestD) && onGate(sd, torso - sd.normal * d, 16.f))
        {
            nearest  = i;
            nearestD = d;
        }
    }
    Con_Printf("portal stuck: %d at %.1f %.1f %.1f, side %d torso %.1f, unstuck %d\n",
               tr.startsolid ? 1 : 0,
               o[0],
               o[1],
               o[2],
               nearest,
               nearest >= 0 ? nearestD : 0.f,
               unstuckCount);
}

void monsterCrossings(int& walked, int& teleported)
{
    walked     = monsterCarries;
    teleported = monsterTeleports;
}

namespace detail
{
// The first live monster that walks through gates (vr_portals_monsters), of `classname` if one is given.
[[nodiscard]] edict_t* gateWalker(const char* classname)
{
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (!e->free && (static_cast<int>(e->v.flags) & FL_MONSTER) && e->v.health > 0.f &&
            static_cast<int>(e->v.movetype) == MOVETYPE_STEP && monsterWalks(e) &&
            (!classname[0] || !q_strcasecmp(PR_GetString(e->v.classname), classname)))
        {
            return e;
        }
    }
    return nullptr;
}

// Where a box at the middle of `sd`'s opening, `lane` of the way to its edge (-1..1, the box kept inside), stands with
// its torso `d` in front of the plane (under 0: behind it), dropped onto the floor; false if there is none or it is in
// a wall.
[[nodiscard]] bool gateSpot(edict_t* ent, const Side& sd, float lane, float d, glm::vec3& out)
{
    const glm::vec3 n = glm::normalize(glm::vec3{sd.normal.x, sd.normal.y, 0.f});
    const glm::vec3 across{-n.y, n.x, 0.f};
    const float     halfGap = 0.5f * za::fabs(glm::dot(sd.maxs - sd.mins, across));
    const float     halfBox = 0.5f * (ent->v.maxs[0] - ent->v.mins[0]);
    const glm::vec3 middle  = 0.5f * (sd.mins + sd.maxs);
    glm::vec3       p       = middle + across * (lane * za::max(halfGap - halfBox, 0.f));
    p                       = p + sd.normal * (d - (glm::dot(sd.normal, p) - sd.dist));
    p.z                     = sd.mins.z - ent->v.mins[2] + 1.f;
    vec3_t        start{p.x, p.y, p.z}, end{p.x, p.y, p.z - 64.f};
    const trace_t down = SV_Move(start, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
    if (down.allsolid || down.fraction >= 1.f)
    {
        return false;
    }
    out = vec(down.endpos);
    return true;
}

void placeWalker(edict_t* ent, const glm::vec3& at)
{
    ClientState& cs = crossingState(ent);
    cs              = ClientState{};
    cs.generation = mem::serverWorldGeneration(); // (else the next look takes it for a new world's and forgets its last torso)
    setVec(ent->v.origin, at);
    setVec(ent->v.oldorigin, at);
    VectorCopy(vec3_origin, ent->v.velocity);
    ent->v.flags        = static_cast<float>(static_cast<int>(ent->v.flags) | FL_ONGROUND);
    ent->v.groundentity = EDICT_TO_PROG(sv.qcvm.edicts);
    SV_LinkEdict(ent, false); // (no touches: the step's)
    cs.lastTorso  = torsoOf(ent);
    cs.torsoKnown = true;
}
} // namespace detail

// vr_monster_check [name]: the live-monster invariant (Debug > Teleporters; ogreinvis_test): every live monster
// (FL_MONSTER, health over 0) is drawn and hittable where it is drawn. Flagged: no model yet solid, or a model and not
// solid (SOLID_NOT: a lying zombie excepted), unlinked from the world, or stuck in a gate (stuckInGate: the gate shows
// part of it at the far side while its body stands here; his e3m2 ogre). One dormant (no model, not solid: a spawner's
// monster not yet in) is not flagged. A `monchk|` line a flagged monster, a summary; with a name, a test's verdict line
// (`<name>: N passed, M failed`, a check a live monster).
void monsterCheck_f()
{
    if (!sv.active)
    {
        Con_Printf("vr_monster_check: no server\n");
        return;
    }
    const progs::ServerVm serverVm;
    if (walkOn() && !current())
    {
        build();
    }
    int live = 0, flagged = 0;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || !(static_cast<int>(e->v.flags) & FL_MONSTER) || e->v.health <= 0.f)
        {
            continue;
        }
        const int  solid   = static_cast<int>(e->v.solid);
        const bool model   = e->v.modelindex > 0.f;
        const bool notHard = solid == SOLID_NOT || solid == SOLID_TRIGGER;
        if (!model && solid == SOLID_NOT)
        {
            continue; // (dormant)
        }
        ++live;
        const char* why  = nullptr;
        float       d    = 0.f;
        int         gate = -1;
        if (!model)
        {
            why = "solid with no model (hit, not seen)";
        }
        else if (notHard && q_strcasecmp(PR_GetString(e->v.classname), "monster_zombie"))
        {
            why = "seen, not solid (shots pass through)";
        }
        else if (!e->area.prev)
        {
            why = "not linked into the world (shots pass through)";
        }
        else if (walkOn() && (gate = stuckInGate(e, &d)) >= 0)
        {
            why = "stuck in a gate (seen in part at the far side, its body here)";
        }
        if (!why)
        {
            continue;
        }
        ++flagged;
        Con_Printf("monchk|edict %d|%s|at %.1f %.1f %.1f|%s",
                   i,
                   PR_GetString(e->v.classname),
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   why);
        if (gate >= 0)
        {
            Con_Printf("|side %d torso %.1f", gate, d);
        }
        Con_Printf("\n");
    }
    Con_Printf("monchk|%d live monsters, %d flagged (%d got out of a gate this session)\n", live, flagged, monsterUnstuck);
    if (Cmd_Argc() > 1)
    {
        testkit::verdict(Cmd_Argv(1), live - flagged, flagged); // (a test's: each live monster a check)
    }
}

// vr_portals_monster_stick [classname] [side 0] [depth 18] (Debug > Teleporters; ogreinvis_test): the map's first live
// walker of the class put stuck in a gate as his e3m2 ogre was: its torso `depth` behind the side's plane at the middle
// of the opening, uncarried. Its next tick gets it out (vr_portals_unstick); a save made now keeps it stuck for a load.
void monsterStick_f()
{
    if (!sv.active || !walkOn())
    {
        Con_Printf("vr_portals_monster_stick: no server, or vr_portals_walk off\n");
        return;
    }
    const progs::ServerVm serverVm;
    if (!current())
    {
        build();
    }
    edict_t*    ent   = gateWalker(Cmd_Argc() > 1 ? Cmd_Argv(1) : "");
    const int   side  = Cmd_Argc() > 2 ? atoi(Cmd_Argv(2)) : 0;
    const float depth = Cmd_Argc() > 3 ? static_cast<float>(atof(Cmd_Argv(3))) : 18.f;
    if (!ent || side < 0 || side >= static_cast<int>(gateWorld.geometry.sides.size()))
    {
        Con_Printf("vr_portals_monster_stick: no walker, or no side %d\n", side);
        return;
    }
    const Side&     sd  = gateWorld.geometry.sides[static_cast<za::SizeT>(side)];
    const glm::vec3 n   = glm::normalize(glm::vec3{sd.normal.x, sd.normal.y, 0.f});
    const glm::vec3 mid = 0.5f * (sd.mins + sd.maxs);
    glm::vec3       at  = mid + sd.normal * (-depth - (glm::dot(sd.normal, mid) - sd.dist));
    at.z                = sd.mins.z - ent->v.mins[2] + 0.03125f;
    placeWalker(ent, at);
    crossingState(ent).torsoKnown = false; // (as after a load)
    ent->v.angles[YAW]            = glm::degrees(glm::atan(-n.y, -n.x));
    Con_Printf("vr_portals_monster_stick: edict %d (%s) at %.1f %.1f %.1f, torso %.1f behind side %d\n",
               NUM_FOR_EDICT(ent),
               PR_GetString(ent->v.classname),
               at.x,
               at.y,
               at.z,
               depth,
               side);
}

// vr_portals_monster_steptest <name> [classname] (Debug > Teleporters; ogreinvis_test): the map's first live walker of
// the class stepped into every upright gate side whose trigger is active: 3 lanes across the opening, its torso 1-20
// units in front of the plane, steps of 4-32 units (Quake's walkmove, as its run takes them: an ogre's 22). Each step must
// end carried through by the crossing, teleported, or still in front of the plane: never stuck in the gate (stuckInGate),
// nor got out of it by the safety net (unstickMonster: the step went in uncarried, as before ogreinvis). Then the same
// walker put stuck in each gate (18 behind, as his save had it, a fresh crossing state as after a load) must be got out
// at its next look (VR_PortalMonsterCross). A `pmst|` line a failure, the verdict line. The walker is put back after.
void monsterStepTest_f()
{
    if (Cmd_Argc() < 2 || !sv.active || !walkOn())
    {
        Con_Printf("vr_portals_monster_steptest <name> [classname] (a map with gates, vr_portals_walk on)\n");
        return;
    }
    const progs::ServerVm serverVm;
    if (!current())
    {
        build();
    }
    const char* name = Cmd_Argv(1);
    edict_t*    ent  = gateWalker(Cmd_Argc() > 2 ? Cmd_Argv(2) : "");
    if (!ent)
    {
        Con_Printf("pmst|no walker of that class\n");
        testkit::verdict(name, 0, 1);
        return;
    }
    const glm::vec3 keepOrigin = vec(ent->v.origin), keepAngles = vec(ent->v.angles);
    const float     keepFlags = ent->v.flags, keepIdeal = ent->v.ideal_yaw;
    const int       keepGround = ent->v.groundentity;
    // clang-format off
    static constexpr float kSteps[]  = {4.f, 9.f, 13.f, 16.f, 22.f, 24.f, 32.f};
    static constexpr float kStarts[] = {1.f, 4.f, 8.f, 12.f, 16.f, 20.f};
    static constexpr float kLanes[]  = {-0.5f, 0.f, 0.5f};
    // clang-format on
    int passed = 0, failed = 0, carried = 0, netted = 0, teleported = 0, short_ = 0, skipped = 0, repaired = 0;
    for (int s = 0; s < static_cast<int>(gateWorld.geometry.sides.size()); s++)
    {
        const Side& sd = gateWorld.geometry.sides[static_cast<za::SizeT>(s)];
        if (za::fabs(sd.normal.z) >= 0.3f || !triggerActive(EDICT_NUM(sd.trigger)))
        {
            continue;
        }
        const glm::vec3 n = glm::normalize(glm::vec3{sd.normal.x, sd.normal.y, 0.f});
        for (const float lane : kLanes)
        {
            for (const float start : kStarts)
            {
                glm::vec3 at;
                if (!gateSpot(ent, sd, lane, start, at))
                {
                    skipped += static_cast<int>(sizeof(kSteps) / sizeof(kSteps[0]));
                    continue;
                }
                for (const float step : kSteps)
                {
                    placeWalker(ent, at);
                    ent->v.angles[YAW]  = glm::degrees(glm::atan(-n.y, -n.x));
                    const int carriesAt = monsterCarries, unstuckAt = monsterUnstuck;
                    vec3_t    move{-n.x * step, -n.y * step, 0.f};
                    SV_movestep(ent, move, true);
                    VR_PortalMonsterCross(ent);
                    float     d     = 0.f;
                    const int stuck = stuckInGate(ent, &d);
                    if (monsterUnstuck != unstuckAt)
                    {
                        ++netted; // (the safety net's, not the crossing's: a step the crossing should have taken)
                    }
                    else if (monsterCarries != carriesAt)
                    {
                        ++carried;
                    }
                    else if (glm::length(vec(ent->v.origin) - at) > step + 64.f)
                    {
                        ++teleported;
                    }
                    else if (stuck < 0)
                    {
                        ++short_;
                    }
                    if (stuck >= 0)
                    {
                        ++failed;
                        Con_Printf("pmst|side %d|lane %.1f|start %.0f|step %.0f|stuck in side %d, torso %.1f behind\n",
                                   s,
                                   lane,
                                   start,
                                   step,
                                   stuck,
                                   -d);
                    }
                    else if (monsterUnstuck != unstuckAt)
                    {
                        ++failed; // (got out by the safety net: the step went into the gate uncarried)
                        Con_Printf("pmst|side %d|lane %.1f|start %.0f|step %.0f|into the gate uncarried (the net got it out)\n",
                                   s,
                                   lane,
                                   start,
                                   step);
                    }
                    else
                    {
                        ++passed;
                    }
                }
            }
        }
        // His save's state: stuck 18 behind the plane, a fresh crossing state as after a load.
        glm::vec3 at;
        if (gateSpot(ent, sd, 0.f, -18.f, at))
        {
            placeWalker(ent, at);
            crossingState(ent).torsoKnown = false;
            VR_PortalMonsterCross(ent);
            float d = 0.f;
            if (stuckInGate(ent, &d) >= 0)
            {
                ++failed;
                Con_Printf("pmst|side %d|stuck as loaded|not got out, torso %.1f behind\n", s, -d);
            }
            else
            {
                ++passed;
                ++repaired;
            }
        }
    }
    placeWalker(ent, keepOrigin);
    crossingState(ent) = ClientState{};
    setVec(ent->v.angles, keepAngles);
    ent->v.flags        = keepFlags;
    ent->v.ideal_yaw    = keepIdeal;
    ent->v.groundentity = keepGround;
    Con_Printf(
        "pmst|%s %d: steps %d carried, %d by the safety net, %d teleported, %d short of the plane; %d got out of "
        "a gate as loaded; %d skipped\n",
        PR_GetString(ent->v.classname),
        NUM_FOR_EDICT(ent),
        carried,
        netted,
        teleported,
        short_,
        repaired,
        skipped);
    testkit::verdict(name, passed, failed);
}

// vr_portals_walktest <name> [lanes 5] [angles 5] [speeds 4] (Debug > Teleporters): the player walked into every wall
// side (an upright face) of every gate in the map, `lanes` lines across its opening (the torso's line meeting the plane
// over the opening, 0.85 of its half-width out at the edges), `angles` headings (-50..50 degrees off straight in) and
// `speeds` speeds (120..450 units a second), from 64 units out (a start in a wall or with no floor skipped). Each trial
// ends as he is carried through (passed), his torso 40 units past the plane uncarried (walked through: failed) or 3 s
// gone (blocked: failed if his line left his box room in the opening, else the frame stopped it: not counted). A
// `pwt|...` line a trial, a summary, the verdict line (archive/ROUND25.md, "Seamless teleporters: dm5, monsters").
struct WalkTest
{
    za::String      name;
    bool            armed = false, active = false;
    int             lanes = 5, angles = 5, speeds = 4;
    za::Vector<int> gateSides;
    int             trial = -1, carriesAt = 0, side = -1;
    double          since = 0.0;
    glm::vec3       dir{0.f}, lastOrigin{0.f};
    float           speed = 0.f, angle = 0.f, lane = 0.f;
    bool roomy  = true; // the trial's line leaves the box room in the opening (else the frame may stop it: not failed)
    int  passed = 0, walkedThrough = 0, blocked = 0, framed = 0, jumped = 0, skipped = 0;
};
WalkTest walkTest;

void walkTest_f()
{
    if (Cmd_Argc() < 2 || !sv.active || !enabled())
    {
        Con_Printf("vr_portals_walktest <name> [lanes 5] [angles 5] [speeds 4]\n");
        return;
    }
    const progs::ServerVm serverVm;
    if (!current())
    {
        build();
    }
    walkTest        = WalkTest{};
    walkTest.name   = Cmd_Argv(1);
    walkTest.lanes  = Cmd_Argc() > 2 ? za::max(atoi(Cmd_Argv(2)), 1) : 5;
    walkTest.angles = Cmd_Argc() > 3 ? za::max(atoi(Cmd_Argv(3)), 1) : 5;
    walkTest.speeds = Cmd_Argc() > 4 ? za::max(atoi(Cmd_Argv(4)), 1) : 4;
    for (int i = 0; i < static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        if (za::fabs(gateWorld.geometry.sides[static_cast<za::SizeT>(i)].normal.z) < 0.3f)
        {
            walkTest.gateSides.pushBack(i);
        }
    }
    walkTest.armed = true;
    Con_Printf("vr_portals_walktest %s: %d sides, %d trials each\n",
               walkTest.name.cStr(),
               static_cast<int>(walkTest.gateSides.size()),
               walkTest.lanes * walkTest.angles * walkTest.speeds);
}

namespace detail
{
[[nodiscard]] float spreadOf(int i, int count, float lo, float hi)
{
    return count > 1 ? lo + (hi - lo) * static_cast<float>(i) / static_cast<float>(count - 1) : 0.5f * (lo + hi);
}

void walkTestStart(edict_t* ent)
{
    WalkTest& t       = walkTest;
    const int perSide = t.lanes * t.angles * t.speeds;
    t.side            = t.gateSides[static_cast<za::SizeT>(t.trial / perSide)];
    const Side& sd    = gateWorld.geometry.sides[static_cast<za::SizeT>(t.side)];
    const int   k     = t.trial % perSide;
    t.lane            = spreadOf(k / (t.angles * t.speeds), t.lanes, -0.85f, 0.85f);
    t.angle           = t.angles > 1 ? spreadOf((k / t.speeds) % t.angles, t.angles, -50.f, 50.f) : 0.f;
    t.speed           = spreadOf(k % t.speeds, t.speeds, 120.f, 450.f);
    const glm::vec3 n = glm::normalize(glm::vec3{sd.normal.x, sd.normal.y, 0.f});
    const glm::vec3 across{-n.y, n.x, 0.f};
    const float     half   = 0.5f * za::fabs(glm::dot(sd.maxs - sd.mins, across));
    const glm::vec3 middle = 0.5f * (sd.mins + sd.maxs);
    const glm::vec3 meet   = middle + across * (t.lane * half);
    vec3_t          lo, hi;
    if (!VR_HullMoveBox(ent, ent->v.mins, ent->v.maxs, lo, hi))
    {
        VectorCopy(ent->v.mins, lo);
        VectorCopy(ent->v.maxs, hi);
    }
    t.roomy       = za::fabs(t.lane) * half + 0.5f * (hi[0] - lo[0]) <= half + 0.5f;
    const float a = glm::radians(t.angle);
    t.dir         = glm::vec3{-n.x * glm::cos(a) + n.y * glm::sin(a), -n.x * glm::sin(a) - n.y * glm::cos(a), 0.f};
    // (The torso's line meets the plane at `meet`: the feet start 64 units back along it, dropped onto the floor.)
    const glm::vec3 torsoUp{0.f, 0.f, 0.5f * (ent->v.mins[2] + ent->v.maxs[2])};
    const glm::vec3 above = meet - t.dir * (64.f / za::max(glm::dot(-t.dir, n), 0.2f)) - torsoUp;
    vec3_t          start{above.x, above.y, above.z}, end{above.x, above.y, above.z - 256.f};
    const trace_t   down = SV_Move(start, ent->v.mins, ent->v.maxs, end, MOVE_NOMONSTERS, ent);
    if (down.startsolid || down.allsolid || down.fraction >= 1.f)
    {
        Con_Printf("pwt|side %d|lane %.2f|angle %.0f|speed %.0f|skipped (%s at %.0f %.0f %.0f)\n",
                   t.side,
                   t.lane,
                   t.angle,
                   t.speed,
                   down.fraction >= 1.f ? "no floor" : "in a wall",
                   above.x,
                   above.y,
                   above.z);
        ++t.skipped;
        return;
    }
    ClientState& cs = crossingState(ent);
    cs.leavingSide  = -1;
    cs.crossed      = -1e9;
    VectorCopy(down.endpos, ent->v.origin);
    VectorCopy(down.endpos, ent->v.oldorigin);
    setVec(ent->v.velocity, t.dir * t.speed);
    SV_LinkEdict(ent, false); // (no touches: the next move's)
    t.active     = true;
    t.since      = qcvm->time;
    t.carriesAt  = playerCarries;
    t.lastOrigin = vec(ent->v.origin);
}

void walkTestEnd(const char* outcome, int& count)
{
    WalkTest& t = walkTest;
    ++count;
    t.active = false;
    Con_Printf("pwt|side %d|lane %.2f|angle %.0f|speed %.0f|%s %.2f s\n",
               t.side,
               t.lane,
               t.angle,
               t.speed,
               outcome,
               qcvm->time - t.since);
}
} // namespace detail

// SV_Physics_Client, before the crossing and the move: the walk test's player walked at its trial's speed and heading.
void walkTestTick(edict_t* ent)
{
    WalkTest& t = walkTest;
    if (!t.armed || NUM_FOR_EDICT(ent) != 1)
    {
        return;
    }
    const int total = static_cast<int>(t.gateSides.size()) * t.lanes * t.angles * t.speeds;
    if (!t.active)
    {
        if (++t.trial >= total)
        {
            t.armed = false;
            VectorCopy(vec3_origin, ent->v.velocity);
            Con_Printf(
                "walktest %s: %d trials (%d skipped): %d carried, %d walked through, %d blocked, %d jumped; %d stopped "
                "by the frame (not counted: the box wider than the room its line left)\n",
                t.name.cStr(),
                total,
                t.skipped,
                t.passed,
                t.walkedThrough,
                t.blocked,
                t.jumped,
                t.framed);
            testkit::verdict(t.name.cStr(), t.passed, t.walkedThrough + t.blocked + t.jumped);
            return;
        }
        walkTestStart(ent);
        return;
    }
    const Side&     sd     = gateWorld.geometry.sides[static_cast<za::SizeT>(t.side)];
    const glm::vec3 origin = vec(ent->v.origin);
    const bool      jump   = glm::length(origin - t.lastOrigin) > 64.f;
    t.lastOrigin           = origin;
    if (playerCarries != t.carriesAt)
    {
        walkTestEnd("carried", t.passed);
    }
    else if (jump)
    {
        walkTestEnd("JUMPED (teleported, not carried)", t.jumped);
    }
    else if (glm::dot(sd.normal, torsoOf(ent)) - sd.dist < -40.f)
    {
        walkTestEnd("WALKED THROUGH", t.walkedThrough);
    }
    else if (qcvm->time - t.since > 3.0)
    {
        if (t.roomy)
        {
            walkTestEnd("BLOCKED", t.blocked);
        }
        else
        {
            walkTestEnd("stopped by the frame (box wider than the room left)", t.framed);
        }
    }
    else
    {
        const glm::vec3 v  = t.dir * t.speed;
        ent->v.velocity[0] = v.x;
        ent->v.velocity[1] = v.y;
        VR_FindRadius_MayMove(ent); // (findradiusmoving's movers)
    }
    if (!t.active)
    {
        VectorCopy(vec3_origin, ent->v.velocity);
    }
}
} // namespace qvr::portals

extern "C" void VR_PortalWalkTestTick(edict_t* ent)
{
    qvr::portals::walkTestTick(ent);
}

namespace qvr::portals
{

glm::vec3 aiMap(int gate, const glm::vec3& value, bool direction)
{
    if (!walkOn() || !vr_portals_ai.value)
    {
        return value;
    }
    if (!current())
    {
        build();
    }
    if (gate <= 0 || gate > 2 * static_cast<int>(gateWorld.geometry.sides.size()))
    {
        return value;
    }
    const int  count = static_cast<int>(gateWorld.geometry.sides.size());
    const Side sd    = gate <= count ? gateWorld.geometry.sides[gate - 1]
                                     : reverseSide(gateWorld.geometry.sides[gate - count - 1]);
    if (!triggerActive(EDICT_NUM(sd.trigger)))
    {
        return value;
    }
    const Side inverse = reverseSide(sd);
    return direction ? inverse.turn * value : carried(inverse, value);
}

bool teleporterOpen(const edict_s* trigger)
{
    return trigger && detail::triggerActive(trigger);
}

bool teleporterWalked(int trigger)
{
    if (!walkOn() || vr_portals_monsters.value <= 0.f)
    {
        return false;
    }
    if (!current())
    {
        build();
    }
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (sd.trigger == trigger) // (every gate, paired or not)
        {
            return true;
        }
    }
    return false;
}

bool teleporterPaired(int trigger)
{
    if (!current())
    {
        build();
    }
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (sd.trigger == trigger && sd.paired)
        {
            return true;
        }
    }
    return false;
}

// The stealth AI's gates (QC vr_stealth.qc), numbered as aiImage's: 1..count the sides' own faces, count+1..2 count
// their exits.
int aiGateCount()
{
    if (!walkOn() || !vr_portals_ai.value)
    {
        return 0;
    }
    if (!current())
    {
        build();
    }
    return static_cast<int>(gateWorld.geometry.sides.size());
}

namespace detail
{

[[nodiscard]] bool aiGateSide(int gate, Side& out)
{
    const int count = aiGateCount();
    if (gate <= 0 || gate > 2 * count)
    {
        return false;
    }
    out = gate <= count ? gateWorld.geometry.sides[gate - 1] : reverseSide(gateWorld.geometry.sides[gate - count - 1]);
    return true;
}
} // namespace detail

int aiGateFlags(int gate)
{
    Side sd;
    if (!aiGateSide(gate, sd))
    {
        return 0;
    }
    const int      count = static_cast<int>(gateWorld.geometry.sides.size());
    const edict_t* trig  = EDICT_NUM(sd.trigger);
    if (!triggerActive(trig))
    {
        return 0;
    }
    int flags = 1;
    if (!sd.paired)
    {
        return flags;
    }
    flags |= 2;
    // The face a monster walks into: this side's own, or (an exit) its pair's, which carries it back.
    const int face = gate <= count ? gate - 1 : sd.pair;
    if (face < 0 || face >= count)
    {
        return flags;
    }
    const edict_t* faceTrig = EDICT_NUM(gateWorld.geometry.sides[face].trigger);
    if (vr_portals_monsters.value > 0.f && gateWorld.geometry.sides[face].paired && triggerActive(faceTrig) &&
        !(static_cast<int>(faceTrig->v.spawnflags) & 1))
    {
        flags |= 4;
    }
    return flags;
}

int aiGateFace(int gate)
{
    Side sd;
    if (!aiGateSide(gate, sd))
    {
        return 0;
    }
    const int count = static_cast<int>(gateWorld.geometry.sides.size());
    if (gate <= count)
    {
        return gate;
    }
    return sd.paired && sd.pair >= 0 && sd.pair < count ? sd.pair + 1 : 0;
}

glm::vec3 aiGateVec(int gate, int what, const glm::vec3& p)
{
    Side sd;
    if (!aiGateSide(gate, sd))
    {
        return p;
    }
    switch (what)
    {
        case 0:
            return (sd.mins + sd.maxs) * 0.5f;
        case 1:
            return sd.normal;
        case 2:
            return glm::clamp(p - sd.normal * (glm::dot(sd.normal, p) - sd.dist), sd.mins, sd.maxs);
        default:
            return carried(sd, p);
    }
}

int aiImage(edict_t* observer, edict_t* target, const glm::vec3& from, const glm::vec3& point, int gate, glm::vec3& image)
{
    image = point;
    if (!walkOn() || !vr_portals_ai.value || !target || target->free ||
        !(static_cast<int>(target->v.flags) & FL_CLIENT) || target->v.health <= 0.f)
    {
        return 0;
    }
    if (!current())
    {
        build();
    }
    float best   = 1e30f;
    int   picked = 0;
    for (int i = 0; i < 2 * static_cast<int>(gateWorld.geometry.sides.size()); i++)
    {
        if (gate > 0 && gate != i + 1)
        {
            continue;
        }
        const int  count = static_cast<int>(gateWorld.geometry.sides.size());
        const Side sd    = i < count ? gateWorld.geometry.sides[i] : reverseSide(gateWorld.geometry.sides[i - count]);
        if (!triggerActive(EDICT_NUM(sd.trigger)) || (static_cast<int>(EDICT_NUM(sd.trigger)->v.spawnflags) & 1))
        {
            continue;
        }
        const Side      inverse   = reverseSide(sd);
        const glm::vec3 candidate = carried(inverse, point);
        const float     a = glm::dot(sd.normal, from) - sd.dist, b = glm::dot(sd.normal, candidate) - sd.dist;
        const float     distance = glm::distance(from, candidate);
        if (a <= 0.f || b >= 0.f || distance >= best)
        {
            continue;
        }
        const glm::vec3 entry = glm::mix(from, candidate, a / (a - b));
        if (!onGate(sd, entry, 1.f))
        {
            continue;
        }
        const glm::vec3 exit = carried(sd, entry);
        const glm::vec3 ray  = point - exit;
        if (glm::length(ray) < 0.01f)
        {
            continue;
        }
        const glm::vec3 farStart = exit + glm::normalize(ray) * 0.05f;
        // Ordinary traces in each room: they cannot accidentally recurse through another gate.
        const trace_t nearTrace = worldtrace::serverLine(from, entry, observer, MOVE_NORMAL);
        if (nearTrace.startsolid || nearTrace.fraction < 0.999f)
        {
            continue;
        }
        const trace_t farTrace = worldtrace::serverLine(farStart, point, observer, MOVE_NORMAL);
        if (farTrace.startsolid || (farTrace.fraction < 0.999f && farTrace.ent != target))
        {
            continue;
        }
        // *teleport shimmer reports water at the entry plane; it is not a water boundary.
        // Attack traces keep their ordinary contents checks in the reached room.
        image  = candidate;
        best   = distance;
        picked = i + 1;
    }
    return picked;
}

void pullSearchOrigins(const glm::vec3& from, za::Vector<glm::vec3>& out, float range)
{
    out.clear();
    out.pushBack(from);
    if (!walkOn())
    {
        return;
    }
    if (!current())
    {
        build();
    }
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (!triggerActive(EDICT_NUM(sd.trigger)) || (static_cast<int>(EDICT_NUM(sd.trigger)->v.spawnflags) & 1) ||
            glm::dot(sd.normal, from) - sd.dist < 0.f)
        {
            continue;
        }
        // A gate whose aperture is out of reach takes nothing to the hand (pullImage's line from the hand crosses the
        // aperture within the range): its room is not searched (range < 0: every gate).
        if (range >= 0.f && glm::distance(nearestPoint(sd, from), from) > range + 1.f)
        {
            continue;
        }
        out.pushBack(carried(sd, from));
    }
}

glm::vec3 pullImage(const glm::vec3& from, const glm::vec3& point, int* gate)
{
    if (gate)
    {
        *gate = 0;
    }
    if (!walkOn())
    {
        return point;
    }
    if (!current())
    {
        build();
    }
    return projectedPull(gateWorld.geometry,
                         from,
                         point,
                         gate,
                         [&](const Side& sd)
    { return triggerActive(EDICT_NUM(sd.trigger)) && !(static_cast<int>(EDICT_NUM(sd.trigger)->v.spawnflags) & 1); },
                         [](const glm::vec3& a, const glm::vec3& b)
    {
        const auto tr = worldtrace::serverLine(a, b);
        return !tr.startsolid && tr.fraction >= 0.999f;
    });
}

glm::vec3 hostedPull(const glm::vec3& from, const glm::vec3& point)
{
    if (!walkOn())
    {
        return point;
    }
    progs::ServerVm serverVm;
    const glm::vec3 image = pullImage(from, point);
    return image;
}
} // namespace qvr::portals

// A force grab homes in the destination room until it crosses the exit aperture,
// then maps its position, angles and velocities back to the player's room.
extern "C" void VR_PortalPullTarget(edict_t* ent, const float hand[3], int begin, float out[3])
{
    using namespace qvr::portals;
    const int field = qvr::progs::fields().fg_portal;
    setVec(out, vec(hand));
    if (field < 0)
    {
        return;
    }
    eval_t* state = GetEdictFieldValue(ent, field);
    if (begin)
    {
        int gate = 0;
        pullImage(vec(hand), physics::modelCentre(ent), &gate);
        state->_float = static_cast<float>(gate);
    }
    const int index = static_cast<int>(state->_float) - 1;
    if (index < 0)
    {
        return;
    }
    if (!walkOn() || index >= static_cast<int>(gateWorld.geometry.sides.size()))
    {
        state->_float = -1.f;
        return;
    }
    const Side& sd = gateWorld.geometry.sides[index];
    if (!triggerActive(EDICT_NUM(sd.trigger)))
    {
        state->_float = -1.f;
        return;
    }
    const Side      exit     = reverseSide(sd);
    const glm::vec3 middle   = physics::modelCentre(ent);
    const float     distance = glm::dot(exit.normal, middle) - exit.dist;
    if (distance <= 0.f)
    {
        // A moving hand can pull the trajectory outside the aperture. Drop
        // the object where it is rather than catching it through a wall.
        if (!onGate(exit, middle - exit.normal * distance, 2.f))
        {
            state->_float = -1.f;
            return;
        }
        setVec(ent->v.origin, carried(exit, vec(ent->v.origin)));
        setVec(ent->v.oldorigin, vec(ent->v.origin));
        setVec(ent->v.velocity, exit.turn * vec(ent->v.velocity));
        ent->v.angles[YAW] = anglemod(ent->v.angles[YAW] + exit.yaw);
        state->_float      = 0.f;
        SV_LinkEdict(ent, false);
        Con_DPrintf("force grab: crossed teleporter %d\n", index + 1);
        return;
    }
    setVec(out, carried(sd, vec(hand)));
}

namespace qvr::portals
{

int aiRoute(edict_t* entity)
{
    if (!entity || !vr_portals_ai.value)
    {
        return 0;
    }
    const int offset = progs::fields().vr_ai_gate;
    return offset >= 0 ? static_cast<int>(GetEdictFieldValue(entity, offset)->_float) : 0;
}
} // namespace qvr::portals

// SV_Physics_Toss, before the move: what flies (missiles, grenades, gibs) carried through a seamless teleporter as this
// frame's path crosses its plane over the gate (from the front, nothing in the way), its speed and heading turned with it.
extern "C" void VR_PortalToss(edict_t* ent)
{
    using namespace qvr::portals;
    if (!walkOn())
    {
        return;
    }
    if (!current())
    {
        build();
    }
    const glm::vec3 v     = vec(ent->v.velocity);
    const bool      debug = vr_portals_debug_split.value != 0.f;
    // No gate, or still (a body asleep): nothing to carry, and its middle not worked out (rigidtoss: every rigid body a
    // tick asked its drawn middle, gates or none, moving or not).
    const bool idle = gateWorld.geometry.sides.empty() || glm::dot(v, v) < 1.f;
    if (idle && !debug)
    {
        return;
    }
    // Its middle's path (a box's origin is at its foot: one sliding on a floor under a gate's sill is in its gate): a
    // model's drawn middle (a rigid body's box is its model's, not its Quake box: physics::modelCentre), else its box's.
    const glm::vec3 mid = physics::modelCentre(ent) - vec(ent->v.origin);
    const glm::vec3 o   = vec(ent->v.origin) + mid;
    if (debug)
    {
        Con_Printf("toss %d: middle %.1f %.1f %.1f velocity %.1f %.1f %.1f\n", NUM_FOR_EDICT(ent), o.x, o.y, o.z, v.x, v.y, v.z);
    }
    if (idle)
    {
        return;
    }
    const glm::vec3 e     = o + v * static_cast<float>(host_frametime);
    const int       count = static_cast<int>(gateWorld.geometry.sides.size());
    const int       route = aiRoute(ent);
    for (int i = -1; i < count; i++)
    {
        if (i < 0 && (route <= count || route > 2 * count))
        {
            continue;
        }
        const Side  sd = i < 0 ? reverseSide(gateWorld.geometry.sides[route - count - 1]) : gateWorld.geometry.sides[i];
        const float d0 = glm::dot(sd.normal, o) - sd.dist, d1 = glm::dot(sd.normal, e) - sd.dist;
        // Already past the plane, still straddling it and moving in (a frame it found no room in the destination, or
        // pushed in slowly by Box3D, whose copy at the destination lets it past the wall behind: else it went on
        // into that wall, uncarried): carried now.
        const float halfDepth = 0.5f * glm::dot(glm::abs(sd.normal), vec(ent->v.maxs) - vec(ent->v.mins));
        const bool  behind    = d0 < 0.f && d0 > -halfDepth && glm::dot(sd.normal, v) < 0.f;
        if (!behind && (d0 < 0.f || d1 >= 0.f))
        {
            continue;
        }
        const glm::vec3 c    = behind ? o - sd.normal * d0 : o + (e - o) * (d0 / (d0 - d1));
        edict_t*        trig = EDICT_NUM(sd.trigger);
        if (!onGate(sd, c, 2.f) || !triggerActive(trig) || (static_cast<int>(trig->v.spawnflags) & 1)) // PLAYER_ONLY
        {
            continue;
        }
        // Its middle's way to the plane clear (its box, wider than the gate's brush, would reach the wall behind it).
        const trace_t tr = behind ? trace_t{} : worldtrace::serverLine(o, c, ent);
        if (!behind && (tr.startsolid || tr.fraction < 1.f))
        {
            if (debug)
            {
                Con_Printf("toss %d: blocked on the way (%.2f)\n", NUM_FOR_EDICT(ent), tr.fraction);
            }
            continue; // it hits something on the way
        }
        // Its middle carried through (its box's offset kept: it is axis-aligned), a little further on where it does not fit.
        const glm::vec3 dir = sd.turn * v;
        glm::vec3       to  = carried(sd, vec(ent->v.origin));
        // A small thing (a nail, a rocket: its box shallower than its middle's way to the plane) would come out wholly
        // behind the exit's plane, inside the wall there, and strike it: its middle put just out of the plane instead
        // (where its path crossed, carried), the frame's move going on from there.
        if (!behind && halfDepth < d0)
        {
            const Side out = reverseSide(sd);
            to             = carried(sd, c) + out.normal * (halfDepth + 0.5f) - sd.turn * mid;
        }
        // Keep the straddling placement. Only its destination half needs to
        // clear the level; the trailing half belongs to the original room.
        const Side  exit = reverseSide(sd);
        const float plane[4]{exit.normal.x, exit.normal.y, exit.normal.z, exit.dist};
        vec3_t      at{to.x, to.y, to.z};
        // Its box turned with it (a gate turning 90 degrees swaps a long box's sides), 4 units in from each face: a prop
        // sliding on the floor rests on it (its Quake box a little round its model, under the floor), not a wall in the way.
        glm::vec3 lo{1e9f}, hi{-1e9f};
        for (int c = 0; c < 8; c++)
        {
            const glm::vec3 p = sd.turn * glm::vec3{(c & 1) ? ent->v.maxs[0] : ent->v.mins[0],
                                                    (c & 2) ? ent->v.maxs[1] : ent->v.mins[1],
                                                    (c & 4) ? ent->v.maxs[2] : ent->v.mins[2]};
            lo                = glm::min(lo, p);
            hi                = glm::max(hi, p);
        }
        const glm::vec3 inset = glm::min(glm::vec3{4.f}, (hi - lo) * 0.25f); // (a Quake box a little round its model)
        lo += inset;
        hi -= inset;
        vec3_t boxLo{lo.x, lo.y, lo.z}, boxHi{hi.x, hi.y, hi.z};
        const trace_t placement = SV_MovePortalHalf(at, boxLo, boxHi, at, MOVE_NOMONSTERS, ent, plane, PORTAL_BODY_NONE);
        if (placement.startsolid || placement.allsolid)
        {
            if (debug)
            {
                Con_Printf("toss %d: no room at %.1f %.1f %.1f (box %.1f %.1f %.1f .. %.1f %.1f %.1f, %s)\n",
                           NUM_FOR_EDICT(ent),
                           to.x,
                           to.y,
                           to.z,
                           lo.x,
                           lo.y,
                           lo.z,
                           hi.x,
                           hi.y,
                           hi.z,
                           placement.allsolid ? "all solid" : "start solid");
            }
            continue;
        }
        setVec(ent->v.origin, to);
        setVec(ent->v.oldorigin, to);
        setVec(ent->v.velocity, dir);
        ent->v.angles[YAW]  = anglemod(ent->v.angles[YAW] + sd.yaw);
        const int spinField = progs::fields().vr_spin; // a rigid body's spin (rad/s, the world's axes)
        if (spinField >= 0)
        {
            eval_t* spin = GetEdictFieldValue(ent, spinField);
            setVec(spin->vector, sd.turn * vec(spin->vector));
        }
        const int gateField = progs::fields().vr_ai_gate;
        if (gateField >= 0)
        {
            GetEdictFieldValue(ent, gateField)->_float = 0.f;
        }
        // Come out of a gate, it meets its owner (VR_PortalHitsOwner): your nail at your own image hits you.
        if (progs::fields().vr_gate_crossed >= 0)
        {
            progs::fieldFloat(ent, progs::fields().vr_gate_crossed) = za::max(static_cast<float>(qcvm->time), 0.001f);
        }
        SV_LinkEdict(ent, false);
        return;
    }
}

// QuakeC (portal_handles, teleport_touch): 1 if the engine carries this player through the trigger's teleporter
// (vr_portals_walk), so that Quake's teleport leaves him be until the body enters the opening.
namespace qvr::portals::detail
{
float portalHandles(edict_t* trig, edict_t* who, int num);
}

extern "C" float VR_PortalHandles(edict_t* trig, edict_t* who)
{
    using namespace qvr::portals;
    const int   num     = NUM_FOR_EDICT(who) - 1;
    const float handled = portalHandles(trig, who, num);
    if (num >= svs.maxclients && handled == 0.f)
    {
        ++monsterTeleports; // (QuakeC teleports it now: alive and solid, its own checks before this)
    }
    // (The trigger's own touch, not QuakeC only asking: mgtriggertest.)
    if (handled == 0.f && num >= 0 && PROG_TO_EDICT(pr_global_struct->self) == trig &&
        PROG_TO_EDICT(pr_global_struct->other) == who)
    {
        playerTeleports += num < svs.maxclients ? 1 : 0;
        ClientState& cs = crossingState(who);
        cs.arrived      = true;  // (wherever Quake's teleport puts it: settleArrival)
        cs.torsoKnown   = false; // (a monster did not walk there: no gate between was crossed)
    }
    return handled;
}

namespace qvr::portals::detail
{
// (telecarve) Whether anything round the gate was carved: within a box's width of its opening (the ground it is entered
// from, its frame, the wall behind).
[[nodiscard]] bool carvedRound(const Side& sd)
{
    constexpr float round = 32.f;
    return hull::carvedReach(sd.mins - round, sd.maxs + round);
}

// (telecarve) A gate whose frame, floor or wall was blasted away: the player `ent` touching trigger `t` with
// its box in the gate's surface, but not able to go through it as it stands. Its opening is the map's, the ground is
// not any more: from a crater its box hangs under the opening, beside a gone frame it overlaps the edge, behind a gone
// wall it comes in where the map drew no face. The engine's crossing took it through none of those and kept Quake's
// teleport from it as well (engineCarries): the gate did nothing. Quake's teleport then. A gate nothing was carved
// round keeps its own rules (a sill is jumped into, its frame stops you).
[[nodiscard]] bool carvedOutOfReach(edict_t* ent, int t, double now)
{
    constexpr float  deep  = 16.f; // how far behind its face a gate is still met (its sheet's depth, from behind)
    constexpr double tries = 0.3;  // seconds it may try to step up into the opening
    constexpr double apart = 0.2;  // seconds without touching it for a new try
    ClientState&     cs    = crossingState(ent);
    const glm::vec3  o = vec(ent->v.origin), lo = o + vec(ent->v.mins), hi = o + vec(ent->v.maxs), torso = torsoOf(ent);
    bool             met = false, step = false;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const glm::vec3 back = -sd.normal * deep;
        if (sd.trigger != t || glm::any(glm::greaterThan(lo, glm::max(sd.maxs, sd.maxs + back))) ||
            glm::any(glm::lessThan(hi, glm::min(sd.mins, sd.mins + back))) || !carvedRound(sd))
        {
            continue;
        }
        const float d = glm::dot(sd.normal, torso) - sd.dist;
        if (d <= 0.f && inFrontOfOpposite(sd, torso))
        {
            continue; // (a sheet's other face is the one it is at)
        }
        // (as enteredSide has it: its torso over the opening, its box through it, moving in)
        const auto goes = [&](const glm::vec3& up)
        {
            return onGate(sd, torso + up - sd.normal * d, kAperture) &&
                   (d > 0.f ? crossFits(ent, sd, o + up - sd.normal * d) && reachOf(ent, sd, o + up, d) <= 0.f
                            : glm::dot(sd.normal, vec(ent->v.velocity)) <= 0.f && crossFits(ent, sd, o + up));
        };
        if (goes(glm::vec3{0.f}))
        {
            return false;
        }
        met = true;
        step |= d > 0.f && goes(glm::vec3{0.f, 0.f, 18.f}); // (sv_move.c's STEPSIZE)
    }
    if (!met)
    {
        return false;
    }
    if (now - cs.carvedSeen > apart)
    {
        cs.carvedSince = now;
    }
    cs.carvedSeen = now;
    return cs.leavingSide < 0 && (!step || now - cs.carvedSince >= tries); // (its trailing half out of a gate first)
}

float portalHandles(edict_t* trig, edict_t* who, int num)
{
    if (!walkOn() || num < 0 || (num >= svs.maxclients && !monsterWalks(who)) ||
        (num < svs.maxclients && num >= MAX_SCOREBOARD))
    {
        return 0.f;
    }
    if (!current())
    {
        build();
    }
    const double now = qcvm->time;
    const int    t   = NUM_FOR_EDICT(trig);
    if (num < svs.maxclients)
    {
        if (who == teleportArrival.who && now == teleportArrival.time)
        {
            return 0.f; // (a teleport landed him in the trigger below the opening: Quake's teleport)
        }
        if (!engineCarries(t))
        {
            return 0.f;
        }
    }
    // (telecarve) Just through a teleporter, its exit or marker in this trigger: not sent on (back, at a pair) before
    // it has left it, unless this one is fired while it stands here. Fired, a trigger takes who touches it now, in
    // front of the opening or in it: there is no later.
    ClientState& cs = crossingState(who);
    if (cs.arrived)
    {
        return 1.f;
    }
    constexpr double firedFor = 0.2; // (teleport_use)
    const bool       fired    = opensWhenFired(trig);
    if (cs.heldTrigger == t && !(fired && cs.heldSince < static_cast<double>(trig->v.nextthink) - firedFor))
    {
        cs.touchTrigger = -1;
        return 1.f;
    }
    if (fired || (cs.blockedTrigger == t && exitBlocked(cs, now)))
    {
        return 0.f;
    }
    if (num < svs.maxclients)
    {
        return carvedOutOfReach(who, t, now) ? 0.f : 1.f;
    }
    // A monster (vr_portals_monsters): the engine carries it as its torso goes through the opening
    // (VR_PortalMonsterCross), as a player is, at every gate (paired, or out at a destination marker). Its box goes
    // into the opening as it stands, a step up (a sill) or already straddling, or the gate stands free (nothing frames
    // the opening: crossFits): always the engine's. Else (its box wider than the opening, or off to the side of it) the
    // engine's too while it makes headway into the gate, unless the opening is over a sill it can't step onto or too
    // low for it (monsterCanStepIn: Quake's teleport at once, as the navmesh plans it); one making none for
    // vr_portals_monster_giveup seconds (a shambler at a player's gate, caught on the frame) is left to Quake's
    // teleport, so none is stuck there. (Deciding at the first touch, as this did, sent most to Quake's teleport: a box
    // not fitting the opening yet as it touched a trigger reaching out in front of the gate, or a dog wider than dm5's
    // 48-unit opening.) At a gate blasted round (telecarve) one that fits is watched as well while it faces into it: a
    // crater's edge can hold it there, straddling or in front.
    const glm::vec3 o   = vec(who->v.origin);
    const float     yaw = glm::radians(who->v.angles[YAW]);
    const glm::vec3 facing{za::cos(yaw), za::sin(yaw), 0.f};
    float           nearest = 1e9f;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (sd.trigger != t)
        {
            continue;
        }
        const float d   = glm::dot(sd.normal, torsoOf(who)) - sd.dist;
        float       low = 1e9f, high = -1e9f;
        for (int c = 0; c < 8; c++)
        {
            const glm::vec3 p  = o + glm::vec3{(c & 1) ? who->v.maxs[0] : who->v.mins[0],
                                               (c & 2) ? who->v.maxs[1] : who->v.mins[1],
                                               (c & 4) ? who->v.maxs[2] : who->v.mins[2]};
            const float     pd = glm::dot(sd.normal, p) - sd.dist;
            low                = za::min(low, pd);
            high               = za::max(high, pd);
        }
        const bool straddling = low < 0.f && high > 0.f && d > -kCross;
        if (straddling || bodyFitsGateAt(who, sd, o) || bodyFitsGateAt(who, sd, o + glm::vec3{0.f, 0.f, 18.f}) ||
            crossFits(who, sd, o - sd.normal * d))
        {
            if (cs.leavingSide < 0 && glm::dot(facing, sd.normal) < 0.f && carvedRound(sd))
            {
                nearest = za::min(nearest, za::fabs(d));
                continue;
            }
            cs.touchTrigger = -1; // (never given up: it goes in, or stands free of any frame)
            return 1.f;
        }
        // An opening over a sill it can't step onto, or too low for it: Quake's teleport at the touch (it would only
        // press against the sill till the give-up; meanwhile the navmesh's walker backed off, which restarted it).
        if (!monsterCanStepIn(who, sd, o - sd.normal * d))
        {
            continue;
        }
        nearest = za::min(nearest, za::fabs(d));
    }
    if (nearest >= 1e9f)
    {
        return 0.f; // (no gate of this trigger it walks through, or none it can walk into)
    }
    // (Watched each frame from here on while it touches the trigger, moving or not: VR_PortalMonsterCross, giveUp.)
    if (cs.givingUp)
    {
        return 0.f;
    }
    if (cs.touchTrigger != t)
    {
        cs.touchTrigger = t;
        cs.touchBest    = nearest;
        cs.touchSince   = now;
    }
    return 1.f;
}

// A monster given to Quake's teleport: the trigger's own touch, run now.
void leaveToQuake(edict_t* ent, edict_t* trig, ClientState& cs, double now)
{
    cs.touchTrigger         = -1;
    cs.givingUp             = true;
    const int oldSelf       = pr_global_struct->self;
    const int oldOther      = pr_global_struct->other;
    pr_global_struct->self  = EDICT_TO_PROG(trig);
    pr_global_struct->other = EDICT_TO_PROG(ent);
    pr_global_struct->time  = static_cast<float>(now);
    PR_ExecuteProgram(trig->v.touch);
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    cs.givingUp             = false;
}

// VR_PortalMonsterCross, each frame: a monster touching a trigger whose opening its box doesn't fit (portalHandles)
// that made no headway into the gate for vr_portals_monster_giveup seconds is given to Quake's teleport after all (the
// trigger's own touch, QuakeC's teleport_touch, run now: standing still, the monster touches nothing by itself).
void giveUp(edict_t* ent, ClientState& cs)
{
    if (cs.touchTrigger < 0)
    {
        return;
    }
    edict_t* trig = EDICT_NUM(cs.touchTrigger);
    if (!triggerActive(trig) || !overlaps(ent, trig) || !trig->v.touch)
    {
        cs.touchTrigger = -1; // (it left the trigger, or the trigger shut)
        return;
    }
    const double    now     = qcvm->time;
    const glm::vec3 torso   = torsoOf(ent);
    float           nearest = 1e9f;
    bool            carved  = false;
    for (const Side& sd : gateWorld.geometry.sides)
    {
        if (sd.trigger == cs.touchTrigger)
        {
            nearest = za::min(nearest, za::fabs(glm::dot(sd.normal, torso) - sd.dist));
            carved  = carved || carvedRound(sd);
        }
    }
    if (nearest < cs.touchBest - 1.f)
    {
        cs.touchBest  = nearest;
        cs.touchSince = now;
    }
    // (telecarve) At a gate blasted round, a crater's edge holds it: no long push against it.
    constexpr float carvedLimit = 0.3f;
    const float limit = carved ? za::min(vr_portals_monster_giveup.value, carvedLimit) : vr_portals_monster_giveup.value;
    if (limit <= 0.f || now - cs.touchSince < static_cast<double>(limit))
    {
        return;
    }
    leaveToQuake(ent, trig, cs, now);
}
} // namespace qvr::portals::detail

// SV_Physics_Step, after its think (its walk, a leap): a monster (vr_portals_monsters) carried through a gate (any)
// as its torso's middle plane goes in through the plane over the aperture, its box fitting it or the gate free (as a
// player is: VR_PortalClientCross), kept where it is and how it moves and faces relative to the gate. Stepping back out
// through the exit before its trailing half cleared it carries it back.
extern "C" void VR_PortalMonsterCross(edict_t* ent)
{
    using namespace qvr::portals;
    if (!walkOn() || !monsterWalks(ent))
    {
        return;
    }
    if (!current())
    {
        build();
    }
    if (gateWorld.geometry.sides.empty())
    {
        return;
    }
    ClientState& cs  = crossingState(ent);
    const double now = qcvm->time;
    settleArrival(ent, cs, now);
    const glm::vec3 torso = torsoOf(ent);
    const glm::vec3 was   = cs.torsoKnown ? cs.lastTorso : torso;
    cs.lastTorso          = torso;
    cs.torsoKnown         = true;
    const glm::vec3 moved = torso - was;
    if (cs.leavingSide >= 0 && cs.leavingSide < static_cast<int>(gateWorld.geometry.sides.size()))
    {
        const int  index    = cs.leavingSide;
        const Side exitGate = reverseSide(gateWorld.geometry.sides[index]);
        if (glm::dot(exitGate.normal, torso) < exitGate.dist && glm::dot(exitGate.normal, moved) < 0.f &&
            crossFits(ent, exitGate, vec(ent->v.origin)))
        {
            crossMonster(ent, exitGate, EDICT_NUM(exitGate.trigger), cs, index);
            return;
        }
    }
    if (cs.crossed == now) // (one crossing a tick)
    {
        return;
    }
    const Side* best  = nullptr;
    float       bestD = kCross;
    // The trigger touched over the whole step, where it began as well as where it ended: e3m2's trigger stands 20
    // units in front of its gate's plane, so the box overlaps it with the torso past the plane over 3 units only, and an
    // ogre's 22-unit run step went over both: it stood in the gate uncarried, drawn in part at the exit, its body
    // unhittable below (ogreinvis, docs/vr-port/archive/ROUND26.md).
    const glm::vec3 wasOrigin = vec(ent->v.origin) + (was - torso);
    for (const Side& sd : gateWorld.geometry.sides)
    {
        const edict_t* trig = EDICT_NUM(sd.trigger);
        if (!triggerActive(trig) || (!overlaps(ent, trig) && !boxOverlapsAt(ent, wasOrigin, trig)))
        {
            continue;
        }
        const float d = glm::dot(sd.normal, torso) - sd.dist;
        // A long step (a dog's run: up to 64 units a think) can take the torso from in front of the plane to more than
        // kCross past it: then where its step went through the plane is what must be over the opening.
        const float dWas  = glm::dot(sd.normal, was) - sd.dist;
        const bool  swept = dWas > 0.f && d <= 0.f;
        const float score = swept ? za::min(za::fabs(d), kCross * 0.5f) : za::fabs(d);
        glm::vec3   at    = swept ? glm::mix(was, torso, dWas / (dWas - d)) : torso - sd.normal * d;
        at = at - sd.normal * (glm::dot(sd.normal, at) - sd.dist); // (onto the plane: the mix's rounding off
                                                                   // a wall gate's flat axis)
        if (d > 0.f || score >= bestD || glm::dot(sd.normal, moved) >= 0.f || !onGate(sd, at, kAperture) ||
            !crossFits(ent, sd, vec(ent->v.origin)))
        {
            continue;
        }
        best  = &sd;
        bestD = score;
    }
    if (best)
    {
        crossMonster(ent, *best, EDICT_NUM(best->trigger), cs);
        cs.touchTrigger = -1;
        return;
    }
    if (unstickMonster(ent, cs))
    {
        cs.touchTrigger = -1;
        return;
    }
    if (exitBlocked(cs, now))
    {
        edict_t* const trig = EDICT_NUM(cs.blockedTrigger);
        if (triggerActive(trig) && trig->v.touch)
        {
            leaveToQuake(ent, trig, cs, now);
            return;
        }
    }
    giveUp(ent, cs);
}
