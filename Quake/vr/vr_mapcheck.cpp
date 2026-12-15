// vr_mapcheck.cpp -- the map check (vr_mapcheck.hpp): a joining client compares the server's map files with its own.
//
// Why the two parts weigh differently: the map's .bsp is loaded on both sides (its collision, its brush models, its
// lighting): another copy plays another level, so a different one refuses the join (vr_mp_mapcheck 1). The permanent
// entities (vr_permanent.cpp) are read and spawned by the server only and reach its clients as entities: a client's own
// companion file is never read in a game it joins, so a different one is only a warning (it matters when he hosts).
// An older Quake VR server never answers the ask (an unknown client command: its developer console only): the client
// says so in one line when it signs on, and joins unchecked. An older client never asks: the server sends it nothing.

#include "vr_mapcheck_files.hpp"
#include "vr_svstatus.hpp"
#include "vr_mapcheck.hpp"

#include "vr_api.h"
#include "cvars/vr_cvars_mp.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "host.h"
#include "screen.h"
#include "vr_permanent.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::mapcheck
{

namespace
{

// 16 hex digits, or "none".
struct Hex
{
    char text[20]{};
    explicit Hex(za::U64 h)
    {
        if (h == none)
        {
            q_strlcpy(text, "none", sizeof(text));
        }
        else
        {
            q_snprintf(text, sizeof(text), "%08x%08x", static_cast<unsigned>(h >> 32), static_cast<unsigned>(h));
        }
    }
};

// The client's ask this connection (seat 0's: the seats join one server, from one game's folders).
struct Asked
{
    bool asked{false};
    bool answered{false};
};
Asked asked; // seat-shared: seat 0's connection asks for every seat

[[nodiscard]] za::U64 readHash()
{
    const za::U64 lo = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 hi = static_cast<za::U32>(MSG_ReadLong());
    return lo | (hi << 32);
}

// vr_mapcheck [map]: this game's hashes of a map's files (the map in play when none is named): two machines compared.
void mapcheck_f()
{
    const auto  server = svstatus::local();
    const char* map    = Cmd_Argc() > 1 ? Cmd_Argv(1) : server.active ? server.mapName : cl.mapname;
    if (!map || !map[0])
    {
        Con_Printf(
            "vr_mapcheck [map]: this game's hashes of a map's .bsp and its permanent entities' file (no map in play)\n");
        return;
    }
    const Hashes h = hashesOf(map);
    char         path[MAX_OSPATH];
    permanent::companionPath(map, path, sizeof(path));
    Con_Printf("vr_mapcheck: %s map %s permanent %s (%s)\n", map, Hex{h.map}.text, Hex{h.companion}.text, path);
}

} // namespace

void init()
{
    registerServer();
    Cmd_AddCommand("vr_mapcheck", mapcheck_f);
}

void parse()
{
    const za::String map{MSG_ReadString()};
    const za::U64    serverMap       = readHash();
    const za::U64    serverCompanion = readHash();
    if (CL_SeatIndex() == 0)
        asked.answered = true;
    if (qvr::svstatus::local().active || cls.demoplayback || map.empty())
    {
        return; // (hosting: the server's own files; a demo: recorded where they were compared)
    }
    const Hashes own = hashesOf(map.cStr());
    if (own.map != serverMap)
    {
        Con_Printf("mapcheck: maps/%s.bsp differs from the server's (yours %s, the server's %s)%s\n",
                   map.cStr(),
                   Hex{own.map}.text,
                   Hex{serverMap}.text,
                   vr_mp_mapcheck.value != 0.f ? ": not joining (vr_mp_mapcheck 0 joins anyway)"
                                               : ": joining anyway (vr_mp_mapcheck 0)");
        if (vr_mp_mapcheck.value != 0.f)
        {
            SCR_CenterPrint(va("Can't join: your copy of\nmaps/%s.bsp\nis not the server's\n(see the console)", map.cStr()));
            Host_EndGame("the server's map file differs from this game's");
        }
    }
    if (own.companion != serverCompanion)
    {
        Con_Printf(
            "mapcheck: %s's permanent entities file differs from the server's (yours %s, the server's %s): the "
            "server's are played (it spawns them); yours is kept\n",
            map.cStr(),
            Hex{own.companion}.text,
            Hex{serverCompanion}.text);
    }
    if (own.map == serverMap && own.companion == serverCompanion)
    {
        Con_Printf("mapcheck: %s is the server's (map %s, permanent %s)\n",
                   map.cStr(),
                   Hex{own.map}.text,
                   Hex{own.companion}.text);
    }
}

} // namespace qvr::mapcheck

// CL_SignonReply's second step (after "spawn"): a Quake VR server's map files asked for (seat 0, not a demo, not the
// host's own client).
extern "C" void VR_MapCheckAsk(void)
{
    if (CL_SeatIndex() != 0)
        return;
    qvr::mapcheck::asked = qvr::mapcheck::Asked{};
    if (cls.demoplayback || qvr::svstatus::local().active || !(cl.protocolflags & PRFL_QUAKEVR))
    {
        return;
    }
    MSG_WriteByte(&cls.message, clc_stringcmd);
    MSG_WriteString(&cls.message, "vr_mapcheck_ask");
    qvr::mapcheck::asked.asked = true;
}

// CL_SignonReply's last step: an ask the server never answered (a Quake VR before the map check) said once.
extern "C" void VR_MapCheckSignedOn(void)
{
    if (CL_SeatIndex() != 0)
        return;
    if (qvr::mapcheck::asked.asked && !qvr::mapcheck::asked.answered)
    {
        Con_Printf("mapcheck: the server did not answer the map check (an older Quake VR): its map files not compared\n");
    }
    qvr::mapcheck::asked = qvr::mapcheck::Asked{};
}
