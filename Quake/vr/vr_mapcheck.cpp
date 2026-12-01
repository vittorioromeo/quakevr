// vr_mapcheck.cpp -- the map check (vr_mapcheck.hpp): a joining client compares the server's map files with its own.
//
// Why the two parts weigh differently: the map's .bsp is loaded on both sides (its collision, its brush models, its
// lighting): another copy plays another level, so a different one refuses the join (vr_mp_mapcheck 1). The permanent
// entities (vr_permanent.cpp) are read and spawned by the server only and reach its clients as entities: a client's own
// companion file is never read in a game it joins, so a different one is only a warning (it matters when he hosts).
// An older Quake VR server never answers the ask (an unknown client command: its developer console only): the client
// says so in one line when it signs on, and joins unchecked. An older client never asks: the server sends it nothing.

#include "vr_mapcheck.hpp"

#include "vr_api.h"
#include "cvars/vr_cvars_mp.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "server.h"
#include "client.h"
#include "host.h"
#include "screen.h"
#include "vr_alloccount.h"
#include "vr_files.hpp"
#include "vr_mem.hpp"
#include "vr_permanent.hpp"
#include "vr_protocol.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::mapcheck
{

namespace
{

constexpr za::U64 none     = 0; // no file (a hash is never 0: hashBytes)
constexpr za::U64 fnvStart = 14695981039346656037ull;
constexpr za::U64 fnvPrime = 1099511628211ull;

[[nodiscard]] za::U64 fnvBytes(za::U64 h, const unsigned char* p, za::U64 n)
{
    for (za::U64 i = 0; i < n; i++)
    {
        h = (h ^ p[i]) * fnvPrime;
    }
    return h;
}

// 8 bytes as a little-endian word (whatever this machine's order).
[[nodiscard]] za::U64 le64(const unsigned char* p)
{
    za::U64 v = 0;
    for (int k = 7; k >= 0; k--)
    {
        v = (v << 8) | p[k];
    }
    return v;
}

void putLe64(unsigned char* out, za::U64 v)
{
    for (int k = 0; k < 8; k++)
    {
        out[k] = static_cast<unsigned char>(v >> (8 * k));
    }
}

// A file's bytes: four lanes of xxHash64's round over 32-byte blocks of little-endian words (a large map in a few ms),
// then FNV-1a of the lanes, the tail and the length, each as little-endian bytes: the same on every platform.
[[nodiscard]] za::U64 hashBytes(const unsigned char* p, za::U64 n)
{
    constexpr za::U64 p1 = 0x9E3779B185EBCA87ull, p2 = 0xC2B2AE3D27D4EB4Full;
    za::U64           lanes[4] = {fnvStart + p1 + p2, fnvStart + p2, fnvStart, fnvStart - p1};
    za::U64           i        = 0;
    for (; i + 32 <= n; i += 32)
    {
        for (int k = 0; k < 4; k++)
        {
            lanes[k] += le64(p + i + 8 * k) * p2;
            lanes[k] = (lanes[k] << 31) | (lanes[k] >> 33);
            lanes[k] *= p1;
        }
    }
    unsigned char words[40];
    for (int k = 0; k < 4; k++)
    {
        putLe64(words + 8 * k, lanes[k]);
    }
    putLe64(words + 32, n);
    za::U64 h = fnvBytes(fnvStart, words, 32);
    h         = fnvBytes(h, p + i, n - i);
    h         = fnvBytes(h, words + 32, 8);
    return h == none ? 1 : h;
}

// A map's .bsp ("maps/e1m1.bsp") as this game's folders find it (the file itself: not a relit copy). none: not found.
[[nodiscard]] za::U64 mapHash(const char* file)
{
    unsigned int pathId = 0;
    byte*        buf    = COM_LoadMallocFile(file, &pathId);
    if (!buf)
    {
        return none;
    }
    const za::U64 size = static_cast<za::U64>(com_filesize);
    if (qvr::vr_mp_test_mapcheck_alter.value != 0.f && size > 0)
    {
        buf[size - 1] ^= 0x5a; // (tests: a modified copy)
    }
    const za::U64 h = hashBytes(buf, size);
    VR_HeapFree(buf);
    return h;
}

// The companion file canonically: each line without its line ending and trailing whitespace, ended by one LF, the empty
// lines at its end dropped (a CRLF checkout and an LF install the same). none: no file, or nothing in it.
[[nodiscard]] za::U64 companionHash(const char* path)
{
    za::String text;
    if (!files::readText(path, text, files::Mode::Binary))
    {
        return none;
    }
    za::String  canon;
    const char* s   = text.cStr();
    const char* end = s + text.size();
    while (s < end)
    {
        const char* eol = s;
        while (eol < end && *eol != '\n')
        {
            eol++;
        }
        const char* last = eol;
        while (last > s && (last[-1] == ' ' || last[-1] == '\t' || last[-1] == '\r'))
        {
            last--;
        }
        canon.append(s, static_cast<za::SizeT>(last - s));
        canon += "\n";
        s = eol < end ? eol + 1 : end;
    }
    while (!canon.empty() && canon.cStr()[canon.size() - 1] == '\n')
    {
        canon.popBack();
    }
    if (canon.empty())
    {
        return none;
    }
    return hashBytes(reinterpret_cast<const unsigned char*>(canon.cStr()), canon.size());
}

struct Hashes
{
    za::U64 map{none};
    za::U64 companion{none};
};

[[nodiscard]] Hashes hashesOf(const char* map)
{
    Hashes h;
    h.map = mapHash(va("maps/%s.bsp", map));
    char path[MAX_OSPATH];
    permanent::companionPath(map, path, sizeof(path));
    h.companion = companionHash(path);
    return h;
}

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

// The server's map's .bsp hash, made at the first ask (a large map's file read once, not at each join).
struct ServerCache
{
    bool    valid{false};
    za::U64 map{none};
};
ServerCache serverCache; // seat-shared: the server's (one server)

void forgetServerMap()
{
    serverCache = ServerCache{};
}

// seat-shared: the server's reset hook
mem::Reset serverWorldReset{"mapcheck", mem::ResetEvent::ServerWorld, mem::ResetPhase::World, &forgetServerMap};

// The client's ask this connection (seat 0's: the seats join one server, from one game's folders).
struct Asked
{
    bool asked{false};
    bool answered{false};
};
Asked asked; // seat-shared: seat 0's connection asks for every seat

// "vr_mapcheck_ask": a joining client's, after his "spawn" (which clears his reliable message); the answer follows its
// signon 3 in it, read before his "begin" puts him in the game.
void ask_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || !sv.name[0])
    {
        return;
    }
    if (!serverCache.valid)
    {
        serverCache.map   = mapHash(va("maps/%s.bsp", sv.name));
        serverCache.valid = true;
    }
    char path[MAX_OSPATH];
    permanent::companionPath(sv.name, path, sizeof(path));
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

[[nodiscard]] za::U64 readHash()
{
    const za::U64 lo = static_cast<za::U32>(MSG_ReadLong());
    const za::U64 hi = static_cast<za::U32>(MSG_ReadLong());
    return lo | (hi << 32);
}

// vr_mapcheck [map]: this game's hashes of a map's files (the map in play when none is named): two machines compared.
void mapcheck_f()
{
    const char* map = Cmd_Argc() > 1 ? Cmd_Argv(1) : sv.active ? sv.name : cl.mapname;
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
    Cmd_AddCommand_ClientCommand("vr_mapcheck_ask", ask_f);
    Cmd_AddCommand("vr_mapcheck", mapcheck_f);
}

void parse()
{
    const za::String map{MSG_ReadString()};
    const za::U64    serverMap       = readHash();
    const za::U64    serverCompanion = readHash();
    asked.answered                   = true;
    if (sv.active || cls.demoplayback || map.empty())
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
    qvr::mapcheck::asked = qvr::mapcheck::Asked{};
    if (cls.demoplayback || sv.active || CL_SeatIndex() != 0 || !(cl.protocolflags & PRFL_QUAKEVR))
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
    if (qvr::mapcheck::asked.asked && !qvr::mapcheck::asked.answered)
    {
        Con_Printf("mapcheck: the server did not answer the map check (an older Quake VR): its map files not compared\n");
    }
    qvr::mapcheck::asked = qvr::mapcheck::Asked{};
}
