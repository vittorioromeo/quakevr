#include "vr_api_core.h"
#include "vr_coopmarkers_hosted.hpp"
#include "vr_connection.hpp"
#include "vr_progs.hpp"
#include "vr_api_proto.h"
#include "vr_protocol.hpp"
#include "vr_playercolour.hpp"
#include "vr_playerscheme.hpp"
#include "vr_geom.hpp"
#include "tunables/vr_tunables_misc_c.hpp"
#include "protocol.h"
#include "world.h"
#include "net.h"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Math/Clamp.hpp"
using namespace qvr;
namespace
{
struct MarkerSchedule
{
    double last{};
    int    next{};
};
seat::PerConnection<MarkerSchedule, seat::Replication::Authoritative> schedules{"coop marker cadence"};
// A server slot's player in the game: a client spawned, or a bot (no connection: in the game once made).
[[nodiscard]] bool inGame(const client_t& c)
{
    return c.active && c.edict && !c.edict->free && (c.spawned || !c.netconnection);
}


} // namespace
// SV_SendClientDatagram: the other players' places, vr_coop_markers_sendhz a second, to every client (the loopback's
// too: the seats' markers of the players out of their sight); never in deathmatch (no seeing through walls there).
extern "C" void VR_WritePlayerPositions(sizebuf_t* msg, client_s* client)
{
    const int slot = static_cast<int>(client - svs.clients);
    if (!(sv.protocolflags & PRFL_QUAKEVR) || deathmatch.value != 0.f || svs.maxclients < 2 || slot < 0 ||
        slot >= MAX_SCOREBOARD || !client->spawned)
    {
        return;
    }
    auto&        schedule = schedules.get(slot);
    double&      lastSent = schedule.last;
    const double now      = sv.qcvm.time;
    const double every    = 1.0 / za::clamp(static_cast<double>(vr_coop_markers_sendhz.value), 0.5, 72.0);
    if (now >= lastSent && now - lastSent < every - 1e-6)
    {
        return;
    }
    constexpr int recBytes = 1 + 3 * 4 + 4;
    const int     room     = (msg->maxsize - msg->cursize - 3) / recBytes;
    if (room <= 0)
        return;
    const int start   = msg->cursize;
    int       written = 0;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PLAYERPOS2); // (fxhsl; QVR_SVC_PLAYERPOS, without the colour, only read)
    MSG_WriteByte(msg, 0);
    const int slots = svs.maxclients < MAX_SCOREBOARD ? svs.maxclients : MAX_SCOREBOARD;
    for (int j = 0; j < slots && written < room; ++j)
    {
        const int i       = schedule.next % slots;
        schedule.next     = (i + 1) % slots;
        const client_t& c = svs.clients[i];
        if (i == slot || !inGame(c))
        {
            continue;
        }
        MSG_WriteByte(msg, i);
        // (a co-op arena's fallen player: their body's place, not their camera's: vr_fallencam.hpp)
        const progs::FieldOffsets& f = progs::fields();
        const bool      fallen       = progs::fieldFloatOr(c.edict, f.vr_fallen, 0.f) != 0.f && f.vr_fallen_at >= 0;
        const glm::vec3 at           = fallen ? progs::fieldVec(c.edict, f.vr_fallen_at) : geom::vec(c.edict->v.origin);
        for (int k = 0; k < 3; k++)
        {
            MSG_WriteCoord(msg, at[k], sv.protocolflags);
        }
        MSG_WriteByte(msg, playercolour::hueByte(i));    // (his Player Effects Hue: his marker's colour; 255 none)
        MSG_WriteByte(msg, playerscheme::schemeByte(i)); // (nameicons: his control scheme, his marker's icon; 0 none)
        MSG_WriteByte(msg, playercolour::satByte(i));    // (fxhsl: his saturation and lightness; 255 none)
        MSG_WriteByte(msg, playercolour::lightByte(i));
        ++written;
    }
    if (!written)
        msg->cursize = start;
    else
        msg->data[start + 2] = static_cast<byte>(written);
    lastSent = now;
}

namespace qvr::coopmarkers::hosted
{
[[nodiscard]] edict_t* slotEdict(const int slot)
{
    if (!sv.active || slot < 0 || slot >= svs.maxclients || !svs.clients[slot].active)
    {
        return nullptr;
    }
    return svs.clients[slot].edict;
}


Player playerAt(int slot)
{
    const auto* e = slotEdict(slot);
    if (!e || e->free)
        return {};
    return {geom::vec(e->v.origin), e->v.health, progs::loopbackSeat(e), true};
}
// A player's box fits at p (the server's world).
[[nodiscard]] bool fits(const glm::vec3& p)
{
    const progs::ServerVm vm;
    vec3_t                a{p.x, p.y, p.z}, mins{-16.f, -16.f, -24.f}, maxs{16.f, 16.f, 32.f};
    const trace_t         t = SV_Move(a, mins, maxs, a, MOVE_NOMONSTERS, nullptr);
    return !t.startsolid && !t.allsolid;
}

// The server's world's line of sight (hull 0), and how far along a..b it is clear.
[[nodiscard]] float sightFraction(const glm::vec3& a, const glm::vec3& b)
{
    if (!sv.active || !sv.worldmodel)
        return 0.f;
    trace_t trace;
    ZA_MEMSET(&trace, 0, sizeof trace);
    trace.fraction = 1.f;
    vec3_t from{a.x, a.y, a.z};
    vec3_t to{b.x, b.y, b.z};
    SV_RecursiveHullCheck(sv.worldmodel->hulls, 0, 0.f, 1.f, from, to, &trace);
    return trace.allsolid ? 0.f : trace.fraction;
}

void pin(const int slot, const glm::vec3& p)
{
    const progs::ServerVm vm;
    edict_t*              e = slotEdict(slot);
    if (!e)
    {
        return;
    }
    VectorCopy(&p.x, e->v.origin);
    e->v.velocity[0] = e->v.velocity[1] = e->v.velocity[2] = 0.f;
    SV_LinkEdict(e, false);
}

// clothhue: the server's team (trousers' row) of `slot`, as its "color" command sets it (Host_Color_f's server half).
void setTeamRow(const int slot, const int row)
{
    if (!slotEdict(slot) || row < 0 || row > 15)
    {
        return;
    }
    client_t& c     = svs.clients[slot];
    c.colors        = row * 16 + row;
    c.edict->v.team = static_cast<float>(row + 1);
    MSG_WriteByte(&sv.reliable_datagram, svc_updatecolors);
    MSG_WriteByte(&sv.reliable_datagram, slot);
    MSG_WriteByte(&sv.reliable_datagram, c.colors);
}

} // namespace qvr::coopmarkers::hosted
