#include "vr_mapcheck_files.hpp"
#include "vr_svstatus.hpp"
#include "common.h"
#include "host.h"
#include "server.h"
#include "cmd.h"
#include "vr_permanent_path.hpp"
#include "vr_shared_world.hpp"
#include "vr_protocol.hpp"
namespace qvr::mapcheck
{
namespace
{
// Compute the immutable BSP digest when loading a multiplayer world, before any join.
struct ServerCache
{
    bool    valid{false};
    za::U64 map{none};
};
seat::SharedWorld<ServerCache, seat::Replication::Replicated> cache{"mapcheck"};
// "vr_mapcheck_ask": a joining client's, after his "spawn" (which clears his reliable message); the answer follows its
// signon 3 in it, read before his "begin" puts him in the game.
void ask_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !sv.name[0])
    {
        return;
    }
    const auto& serverCache = cache.get();
    if (!serverCache.valid)
        prepareServerMap();
    char path[MAX_OSPATH];
    permanent::companionPath(sv.name, path);
    const za::U64 companion = companionHash(path); // (read again: the toolgun rewrites it in play)
    sizebuf_t*    msg       = &host_client->message;
    MSG_WriteByte(msg, protocol::svc_quakevr);
    MSG_WriteByte(msg, protocol::QVR_SVC_MAPCHECK);
    MSG_WriteString(msg, sv.name);
    MSG_WriteLong(msg, static_cast<int>(static_cast<za::U32>(serverCache.map)));
    MSG_WriteLong(msg, static_cast<int>(static_cast<za::U32>(serverCache.map >> 32)));
    MSG_WriteLong(msg, static_cast<int>(static_cast<za::U32>(companion)));
    MSG_WriteLong(msg, static_cast<int>(static_cast<za::U32>(companion >> 32)));
}

// vr_mapcheck [map] on a dedicated server, which has no client to register its own (vr_mapcheck.cpp).
void mapcheck_f()
{
    printHashes(Cmd_Argc() > 1 ? Cmd_Argv(1) : svstatus::local().mapOr(""));
}

} // namespace
void prepareServerMap()
{
    auto& serverCache = cache.get();
    serverCache.map   = mapHash(va("maps/%s.bsp", sv.name));
    serverCache.valid = true;
}

void registerServer()
{
    if (isDedicated)
    {
        Cmd_AddCommand("vr_mapcheck", mapcheck_f);
    }
    Cmd_AddCommand_ClientCommand("vr_mapcheck_ask", ask_f);
}
} // namespace qvr::mapcheck
