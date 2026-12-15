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
