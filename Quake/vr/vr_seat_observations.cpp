#include "vr_world_probes.hpp"
#include "vr_map_authority.h"
#include "vr_explosiondebris.hpp"
#include "vr_explosiondebris_detail.hpp"
#include "vr_debris.hpp"
#include "vr_stealth_observation.hpp"
#include "vr_voicerelay.hpp"
#include "vr_mock_targets.hpp"
#include "vr_srvrandom.hpp"
#include "vr_grassslide_hosted.hpp"
#include "vr_pushfloat_test.hpp"
#include "vr_magholster_test.hpp"
#include "vr_lootbeams_hosted.hpp"
#include "vr_weaponwheel_pick.hpp"
#include "vr_restocktest.hpp"
#include "vr_climb_stats.hpp"
#include "vr_ledgeshow.hpp"
#include "vr_hull.hpp"
#include "vr_nav.hpp"
#include "host.h"
#include "vr_climb.hpp"
#include "console.h"
#include "vr_weapon_ids.h"
#include "Zancle/Math/MinMax.hpp"
#include "vr_hand.hpp"
#include "vr_api_progs.h"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "glm/trigonometric.hpp"
#include "vr_trace_server.hpp"
#include "vr_blastcarve.hpp"
#include "vr_heldpose.hpp"
#include "vr_seat_observations.hpp"
#include "vr_timescale_hosted.hpp"
#include "vr_motion_target.hpp"
#include "vr_seatsync_hosted.hpp"
#include "vr_progs.hpp"
#include "vr_move.hpp"
#include "vr_server.hpp"
#include "vr_geom.hpp"
#include "protocol.h"
#include "common.h"
#include <glm/geometric.hpp>
namespace qvr::seatobs
{
namespace
{
client_t* clientOfSeat(int s)
{
    const int slot = seat::serverSlot(s);
    return slot >= 0 && svs.clients[slot].active ? &svs.clients[slot] : nullptr;
}
void sendPrint(client_t* c, const int svc, const char* text)
{
    MSG_WriteByte(&c->message, svc);
    MSG_WriteString(&c->message, text);
}

} // namespace
bool sendLookMessages()
{
    client_t* c0 = clientOfSeat(0);
    client_t* c1 = clientOfSeat(1);
    if (!c0 || !c1 || !c1->spawned) // (spawned: the broadcast reaches it)
    {
        return false;
    }
    sendPrint(c1, svc_print, "seatlook: seat 2 got the cells\n");
    sendPrint(c0, svc_print, "seatlook: seat 1 got the shells\n");
    sendPrint(c1, svc_centerprint, "seatlook centre 2");
    SV_BroadcastPrintf("seatlook: to everyone\n");
    return true;
}
bool localHands(int seat, int entity)
{
    const auto* c = clientOfSeat(seat);
    if (!c || !c->edict || c - svs.clients + 1 != entity)
        return false;
    for (int h = 0; h < 2; ++h)
    {
        const auto* hand = heldpose::slotHand(c->edict, h);
        if (!hand || !hand->placed)
            return false;
    }
    return true;
}
bool playing()
{
    return sv.state == ss_active;
}
bool sameWorld(const qmodel_s* world)
{
    return sv.worldmodel == world;
}
bool slotActive(int slot)
{
    return svs.clients && slot >= 0 && slot < svs.maxclients && svs.clients[slot].active;
}
Mode mode()
{
    return {deathmatch.value, coop.value};
}
Spawn spawn(int s)
{
    const auto* p = progs::loopbackPlayer(s);
    if (!p)
        return {};
    return {p->v.health, p->v.deadflag, geom::vec(p->v.origin)};
}
void place(int seat, glm::vec3 pos, bool stop)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        progs::ServerVm vm;
        for (int i = 0; i < 3; i++)
        {
            p->v.origin[i] = pos[i];
            if (stop)
                p->v.velocity[i] = 0.f;
        }
        SV_LinkEdict(p, false);
    }
}
void setShoulder(int seat, float weapon, float flags, float* previous)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        progs::ServerVm vm;
        const auto&     f = progs::fields();
        if (previous)
        {
            previous[0] = progs::fieldFloatOr(p, f.holsterweapon0, 0.f);
            previous[1] = progs::fieldFloatOr(p, f.holsterweaponflags0, 0.f);
        }
        progs::setFieldFloat(p, f.holsterweapon0, weapon);
        progs::setFieldFloat(p, f.holsterweaponflags0, flags);
    }
}
int moveType(int seat)
{
    const auto* p = progs::loopbackPlayer(seat);
    return p ? static_cast<int>(p->v.movetype) : -1;
}
void setNoclip(int seat, bool enabled)
{
    if (auto* p = progs::loopbackPlayer(seat))
        p->v.movetype = static_cast<float>(enabled ? MOVETYPE_NOCLIP : MOVETYPE_WALK);
}
void walk(int seat)
{
    if (auto* p = progs::loopbackPlayer(seat); p && static_cast<int>(p->v.movetype) == static_cast<int>(MOVETYPE_NOCLIP))
    {
        p->v.movetype = static_cast<float>(MOVETYPE_WALK);
    }
}
bool onRungs(int seat)
{
    bool climbing = false;
    if (auto* p = progs::loopbackPlayer(seat))
    {
        progs::ServerVm vm;
        (void)climb::flatLadders(p, climbing);
    }
    return climbing;
}
void protect(int s)
{
    if (auto* p = progs::loopbackPlayer(s))
        p->v.flags = static_cast<float>(static_cast<int>(p->v.flags) | FL_NOTARGET | FL_GODMODE);
}
bool teleport(int s, glm::vec3& target)
{
    constexpr int teleportBit = 1 << 0; // (vrBits0: vr_client.cpp VRBITS0_TELEPORTING)
    auto*         player      = progs::loopbackPlayer(s);
    const auto*   m           = player ? server::clientMove(player) : nullptr;
    if (!m || !(m->vrBits0 & teleportBit))
        return false;
    target = m->teleportTarget;
    return true;
}
void maintainHealth(int s)
{
    if (auto* p = progs::loopbackPlayer(s); p && p->v.health < 40.f)
        p->v.health = 95.f;
}
constexpr double boreRadius = 12.0;
// Seat `s` bores into the first wall round it that takes a hole.
[[nodiscard]] bool boreBy(const int s)
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(s);
    if (!p)
    {
        return false;
    }
    const glm::vec3 eye{p->v.origin[0], p->v.origin[1], p->v.origin[2] + 22.f};
    constexpr int   turns = 16;
    for (int k = 0; k < turns; k++)
    {
        const float     yaw = glm::radians(360.f * static_cast<float>(k) / turns + 90.f * static_cast<float>(s));
        const glm::vec3 dir{glm::cos(yaw), glm::sin(yaw), 0.f};
        const trace_t   tr = worldtrace::serverLine(eye, eye + dir * 2048.f, p);
        if (tr.fraction >= 1.f || tr.startsolid)
        {
            continue;
        }
        const glm::dvec3 at{tr.endpos[0], tr.endpos[1], tr.endpos[2]};
        const glm::dvec3 normal{tr.plane.normal[0], tr.plane.normal[1], tr.plane.normal[2]};
        if (blastcarve::bore(at, normal, boreRadius) == blastcarve::Outcome::Queued)
        {
            return true;
        }
    }
    return false;
}

constexpr float gruntAt[2] = {616.f, 72.f};
void            setHealth(const int s, const float h)
{
    if (edict_t* p = progs::loopbackPlayer(s))
    {
        p->v.health = h;
    }
}

// The start's grunt: the monster_army nearest its spot (0: none).
[[nodiscard]] int findGrunt()
{
    const progs::ServerVm vm;
    int                   best  = 0;
    float                 bestD = 128.f;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || ZA_STRCMP(PR_GetString(e->v.classname), "monster_army") != 0 || e->v.health <= 0.f)
        {
            continue;
        }
        const float dx = e->v.origin[0] - gruntAt[0], dy = e->v.origin[1] - gruntAt[1];
        const float d = dx * dx + dy * dy;
        if (d < bestD * bestD)
        {
            bestD = za::sqrt(d);
            best  = i;
        }
    }
    return best;
}

namespace
{
// QC's T_Damage of `target` by `attacker` (vr_seatsync.cpp's way: its wound and gore broadcast).
void damage(edict_t* target, edict_t* attacker, const float amount)
{
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!fn || !target || !attacker)
    {
        return;
    }
    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(target);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(target);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(attacker);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(attacker);
    G_FLOAT(OFS_PARM3)     = amount;
    server::commandBroadcastBegin();
    PR_ExecuteProgram(fn);
    server::commandBroadcastEnd();
}

} // namespace
void gibGrunt(int grunt)
{
    const progs::ServerVm vm;
    if (grunt > 0 && grunt < qcvm->num_edicts && !EDICT_NUM(grunt)->free)
        damage(EDICT_NUM(grunt), qcvm->edicts, 400.f);
}
namespace
{
// The players in the game (signed on and spawned), local seats and remote clients alike.
int spawnedPlayers(edict_t** out)
{
    int n = 0;
    for (int i = 0; sv.active && svs.clients && i < svs.maxclients; i++)
    {
        if (svs.clients[i].active && svs.clients[i].spawned && svs.clients[i].edict)
        {
            out[n++] = svs.clients[i].edict;
        }
    }
    return n;
}

// Units from `org` to the nearest player start (info_player_start, info_player_coop); a big number with none.
float startDistance(const glm::vec3& org)
{
    float best = 1e9f;
    for (int e = 1; e < qcvm->num_edicts; e++)
    {
        const edict_t* ed = EDICT_NUM(e);
        if (ed->free)
        {
            continue;
        }
        const char* kind = PR_GetString(ed->v.classname);
        if (ZA_STRCMP(kind, "info_player_start") != 0 && ZA_STRCMP(kind, "info_player_coop") != 0)
        {
            continue;
        }
        best = za::min(best, glm::length(org - glm::vec3{ed->v.origin[0], ed->v.origin[1], ed->v.origin[2]}));
    }
    return best;
}

} // namespace
int spawned(Spawn* out)
{
    edict_t*  who[MAX_SCOREBOARD]{};
    const int n = spawnedPlayers(who);
    if (out && n)
    {
        const progs::ServerVm vm;
        for (int i = 0; i < n; ++i)
        {
            const auto& v      = who[i]->v;
            const auto  origin = geom::vec(v.origin);
            out[i]             = {v.health, v.deadflag, origin, startDistance(origin)};
        }
    }
    return n;
}
void knock(int seat)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        const float dir[3] = {0.f, 1.f, 0.f};
        server::sendHandImpact(p, HAND_MAIN, 4.f, dir);
        server::sendHandImpact(p, HAND_OFF, 4.f, dir);
    }
}
void buzz(int seat)
{
    if (auto* p = progs::loopbackPlayer(seat))
        server::sendHaptic(p, HAND_MAIN, 30.f, 0.1f, 160.f, 0.5f);
}
void damageEntity(int num, int attacker, float amount)
{
    const progs::ServerVm vm;
    if (num > 0 && num < qcvm->num_edicts)
        damage(EDICT_NUM(num), progs::loopbackPlayer(attacker), amount);
}
void hit(int seat, int attacker)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        p->v.health = za::max(p->v.health, 500.f);
        damage(p, progs::loopbackPlayer(attacker), 10.f);
    }
}
void setSpeed(int seat, float speed)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        p->v.velocity[0] = speed;
        p->v.velocity[1] = 0.f;
        if (speed != 0.f)
            VR_FindRadius_MayMove(p);
    }
}
Player player(int seat)
{
    Player out;
    if (const auto* e = progs::loopbackPlayer(seat))
    {
        const auto& v = e->v;
        VectorCopy(v.origin, out.origin);
        VectorCopy(v.velocity, out.velocity);
        VectorCopy(v.mins, out.mins);
        VectorCopy(v.maxs, out.maxs);
        VectorCopy(v.angles, out.angles);
        VectorCopy(v.view_ofs, out.view_ofs);
        VectorCopy(v.v_angle, out.v_angle);
        out.ammo_rockets = v.ammo_rockets;
        out.health       = v.health;
        out.ammo_nails   = v.ammo_nails;
        out.ammo_shells  = v.ammo_shells;
        out.items        = v.items;
        out.weapon       = v.weapon;
        out.god          = (static_cast<int>(v.flags) & FL_GODMODE) != 0;
        out.present      = true;
        out.grounded     = (static_cast<int>(v.flags) & FL_ONGROUND) != 0;
        out.walking      = static_cast<int>(v.movetype) == MOVETYPE_WALK;
        out.action       = v.button0 != 0.f || v.button2 != 0.f || v.impulse != 0.f;
    }
    return out;
}
// Diagnostic for the legacy scoped tool dispatch. Expected slot comes from the explicit seat.
int playerSlot(int seat)
{
    return progs::clientSlot(progs::loopbackPlayer(seat));
}
void setInventory(int seat, float health, float nails)
{
    if (auto* p = progs::loopbackPlayer(seat))
    {
        p->v.health     = health;
        p->v.ammo_nails = nails;
    }
}
void placeBeside(int anchor, int visitor)
{
    auto* p0 = progs::loopbackPlayer(anchor);
    auto* p1 = progs::loopbackPlayer(visitor);
    if (!p0 || !p1)
        return;
    const progs::ServerVm vm; // (the server's world: SV_Move, SV_LinkEdict)
    constexpr float       sides[4][2] = {{56.f, 0.f}, {-56.f, 0.f}, {0.f, 56.f}, {0.f, -56.f}};
    for (const auto& side : sides)
    {
        vec3_t        to = {p0->v.origin[0] + side[0], p0->v.origin[1] + side[1], p0->v.origin[2]};
        const trace_t tr = SV_Move(p0->v.origin, p1->v.mins, p1->v.maxs, to, MOVE_NORMAL, p0);
        if (tr.fraction == 1.f && !tr.startsolid && !tr.allsolid)
        {
            VectorCopy(to, p1->v.origin);
            SV_LinkEdict(p1, false);
            break;
        }
    }
}
bool obituary(int from, int to)
{
    auto*                 p0 = progs::loopbackPlayer(from);
    auto*                 p1 = progs::loopbackPlayer(to);
    const progs::ServerVm vm;
    const func_t          fn = progs::findFunction("T_Damage");
    if (!p0 || !p1 || !fn)
        return false;
    const float weaponWas = p0->v.weapon;
    p0->v.weapon          = WID_REVOLVER;

    pr_global_struct->time = qcvm->time;
    pr_global_struct->self = EDICT_TO_PROG(p1);
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(p1);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(p0);
    G_INT(OFS_PARM2)       = EDICT_TO_PROG(p0);
    G_FLOAT(OFS_PARM3)     = 1000.f;
    PR_ExecuteProgram(fn);
    p0->v.weapon = weaponWas;

    return true;
}
bool enterExit(int seat)
{
    auto*    p1   = progs::loopbackPlayer(seat);
    edict_t* exit = nullptr;
    {
        const progs::ServerVm vm;
        for (int i = 1; i < qcvm->num_edicts && !exit; i++)
        {
            edict_t* e = EDICT_NUM(i);
            if (!e->free && !ZA_STRCMP(PR_GetString(e->v.classname), "trigger_changelevel"))
            {
                exit = e;
            }
        }
        if (exit && p1)
        {
            for (int k = 0; k < 3; k++)
            {
                p1->v.origin[k] = (exit->v.absmin[k] + exit->v.absmax[k]) * 0.5f;
            }
            SV_LinkEdict(p1, false);
        }
    }

    return exit && p1;
}
void printGear()
{
    const progs::ServerVm vm;
    for (int s = 0; s < 2; ++s)
    {
        const auto* c = clientOfSeat(s);
        const auto* m = c && c->spawned && c->edict ? server::clientMove(c->edict) : nullptr;
        Con_Printf("seat_view_test: the server's move of seat %d: %s, its gear %04x\n",
                   s + 1,
                   m ? "got" : "none",
                   m ? m->gear.shown : 0);
    }
}
Identity identity(int s)
{
    Identity out;
    if (const auto* c = clientOfSeat(s))
    {
        out.entity = static_cast<int>(c - svs.clients) + 1;
        out.colors = c->colors;
        static_assert(sizeof(out.name) == sizeof(c->name));
        q_strlcpy(out.name, c->name, sizeof(out.name));
    }
    return out;
}
float shells(int s)
{
    const auto* e = progs::loopbackPlayer(s);
    return e ? e->v.ammo_shells : -1.f;
}
bool lamp(int s, float& distance)
{
    auto*       player = progs::loopbackPlayer(s);
    const auto* move   = player ? server::clientMove(player) : nullptr;
    if (!move || !move->lampLit)
        return false;
    distance = glm::distance(move->lampLens, geom::vec(player->v.origin));
    return true;
}

} // namespace qvr::seatobs
namespace qvr::gameplaypresets
{
bool classicRules();
}
namespace qvr::seatobs
{
void registerFixtures()
{
    namespace actors = grass::slidetest::fixture;
    static constexpr actors::Actors grassActors{actors::body, actors::nearest, actors::damage, actors::placeOther, actors::gibs};
    static constexpr mocktargets::Targets targets{mocktargets::origin,
                                                  mocktargets::nearestMonster,
                                                  mocktargets::ragdoll,
                                                  mocktargets::nearest,
                                                  mocktargets::walkTarget,
                                                  mocktargets::weaponPoint,
                                                  mocktargets::weaponSpot};
    static constexpr WorldProbes
        probes{{blastcarve::pending,
                blastcarve::pendingStep,
                [] { return blastcarve::stats().carved; },
                [] { return VR_HostsWorld() ? debris::hostedPlanKey().h : za::U64{}; }},
               {explosiondebris::serverClear, explosiondebris::noteBroadcast, explosiondebris::printStats},
               {stealth::liftDirection, stealth::sampleRide, stealth::meters},
               voicechat::serverSelftest};
    static constexpr Fixture
        host{.probeClimb       = climb::stats::probeCommand,
             .tryHold          = climb::stats::tryHoldCommand,
             .drawNav          = nav::debugDraw,
             .drawHoles        = hull::holesDebugDraw,
             .drawLedgeZones   = ledgeshow::draw,
             .timeProbe        = timescale::probeServer,
             .timeEntity       = timescale::probeEntity,
             .studioRate       = timescale::studioMoveSpeedup,
             .boreBy           = boreBy,
             .buzz             = buzz,
             .clip             = clip,
             .damageEntity     = damageEntity,
             .deskMove         = deskMove,
             .enterExit        = enterExit,
             .findGrunt        = findGrunt,
             .forwardMove      = forwardMove,
             .gibGrunt         = gibGrunt,
             .hit              = hit,
             .identity         = identity,
             .knock            = knock,
             .lamp             = lamp,
             .localHands       = localHands,
             .maintainHealth   = maintainHealth,
             .mode             = mode,
             .moveType         = moveType,
             .movement         = movement,
             .obituary         = obituary,
             .onRungs          = onRungs,
             .place            = place,
             .placeBeside      = placeBeside,
             .player           = player,
             .playerSlot       = playerSlot,
             .playing          = playing,
             .printGear        = printGear,
             .protect          = protect,
             .sameWorld        = sameWorld,
             .sendLookMessages = sendLookMessages,
             .setHealth        = setHealth,
             .setInventory     = setInventory,
             .setNoclip        = setNoclip,
             .setShoulder      = setShoulder,
             .setSpeed         = setSpeed,
             .shells           = shells,
             .slotActive       = slotActive,
             .spawn            = spawn,
             .spawnPickup      = spawnPickup,
             .spawned          = spawned,
             .speed            = speed,
             .teleport         = teleport,
             .toolsUse         = toolsUse,
             .walk             = walk,
             .jump             = walljump::serverFixture,
             .teleportTests    = teleportfixture::serverFixture,
             .ledges           = ledges::serverFixture,
             .rope             = climbrope::serverFixture,
             .flatMove         = flatmove::probe::serverFixture,
             .recorder         = motion::serverRecorder,
             .stage            = motion::stage::serverStage,
             .ghostTarget      = motion::review::ghostTarget,
             .sync             = seatsync::serverFixture,
             .grassActors      = grassActors,
             .spreadFrame      = seat::spreadTestFrame,
             .restockFrame     = restocktest::frame,
             .pushFrame        = pushfloat::testFrame,
             .magFrame         = magholstertest::stepFrame,
             .classicRules     = gameplaypresets::classicRules,
             .carrierOf        = lootbeams::carrierOf,
             .heldCode         = weaponwheel::heldCode,
             .stowCode         = weaponwheel::stowCode,
             .world            = probes,
             .mock             = targets,
             .seedNextMap      = srvrandom::seedNextMap,
             .seedNow          = srvrandom::seedNow};
    attach(host);
}
} // namespace qvr::seatobs
