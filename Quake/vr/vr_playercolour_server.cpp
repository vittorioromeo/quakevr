#include "vr_api_core.h"
#include "vr_playercolour.hpp"
#include "vr_playerscheme.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "protocol.h"
#include "cmd.h"
#include "server.h"
#include "vr_connection.hpp"
#include "vr_protocol.hpp"
#include "vr_shared_world.hpp"
#include "Zancle/Base/Memcmp.hpp"
#include "Zancle/Math/Lround.hpp"
namespace qvr::playercolour
{
namespace
{
// The server's QVR_SVC_PLAYERCOLOURS as last sent (its bytes; none yet: empty): sent again when they change.
struct SentTable
{
    unsigned char bytes[2 + MAX_SCOREBOARD * 5]{};
    int           size{-1};
};
seat::SharedWorld<SentTable, seat::Replication::Replicated> previous{"colour broadcasts"};
struct Received
{
    Colour value{-1.f, 1.f, 0.5f};
    int    clothes{-1};
};
seat::PerConnection<Received, seat::Replication::Replicated> received{"player colours"};
// "vr_hue ...": a client's colour, kept for his slot (published in QVR_SVC_PLAYERCOLOURS).
void hue_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() < 2)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        received.get(slot).value = colourFromArgs();
        // (clothhue: his clothes flag, the fourth; a client before it sends none)
        received.get(slot).clothes = Cmd_Argc() > 4 ? (Q_atoi(Cmd_Argv(4)) != 0 ? 1 : 0) : -1;
    }
}


const Colour* serverColour(int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !svs.clients || slot >= svs.maxclients || !svs.clients[slot].active)
        return nullptr;
    auto& c = received.get(slot).value;
    return c.hue < 0.f ? nullptr : &c;
}
void serverWriteTable(sizebuf_t* msg)
{
    int count = 0;
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        count += svs.clients[i].active && svs.clients[i].spawned ? 1 : 0;
    }
    static_assert(playerscheme::schemeCount <= 4);
    MSG_WriteByte(msg, 2 | (deathmatch.value != 0.f && teamplay.value != 0.f ? 1 : 0));
    MSG_WriteByte(msg, count);
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        if (!svs.clients[i].active || !svs.clients[i].spawned)
        {
            continue;
        }
        MSG_WriteByte(msg, i);
        MSG_WriteByte(msg, hueByte(i));
        MSG_WriteByte(msg, satByte(i));
        MSG_WriteByte(msg, lightByte(i));
        const int clothes = serverColour(i) && received.get(i).clothes == 1 ? 1 : 0;
        MSG_WriteByte(msg, clothes | (playerscheme::schemeByte(i) << 1));
    }
}

} // namespace
void registerHue()
{
    Cmd_AddCommand_ClientCommand("vr_hue", hue_f);
}
void serverFrame()
{
    auto& sentTable = previous.get();
    if (!sv.active || !(sv.protocolflags & PRFL_QUAKEVR) || svs.maxclients < 2)
    {
        sentTable.size = -1;
        return;
    }
    SentTable now;
    sizebuf_t buf{};
    buf.data    = now.bytes;
    buf.maxsize = sizeof(now.bytes);
    serverWriteTable(&buf);
    now.size = buf.cursize;
    if (now.size == sentTable.size && !ZA_MEMCMP(now.bytes, sentTable.bytes, static_cast<za::SizeT>(now.size)))
    {
        return;
    }
    if (sv.reliable_datagram.cursize + now.size + 2 >= sv.reliable_datagram.maxsize)
    {
        return; // (no room this frame: the next)
    }
    sentTable = now;
    MSG_WriteByte(&sv.reliable_datagram, protocol::svc_quakevr);
    MSG_WriteByte(&sv.reliable_datagram, protocol::QVR_SVC_PLAYERCOLOURS);
    SZ_Write(&sv.reliable_datagram, now.bytes, now.size);
}

void serverWriteAll(sizebuf_t* msg)
{
    if (!sv.active || svs.maxclients < 2 || msg->cursize + 2 + 2 + MAX_SCOREBOARD * 5 >= msg->maxsize)
    {
        return;
    }
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_PLAYERCOLOURS);
    serverWriteTable(msg);
}

int hueByte(const int slot)
{
    const Colour* c = serverColour(slot);
    return c ? static_cast<int>(za::lround(c->hue * 0.5f)) % 180 : 255;
}

int satByte(const int slot)
{
    const Colour* c = serverColour(slot);
    return c ? satByteOf(c->saturation) : 255;
}

int lightByte(const int slot)
{
    const Colour* c = serverColour(slot);
    return c ? lightByteOf(c->lightness) : 255;
}

} // namespace qvr::playercolour
