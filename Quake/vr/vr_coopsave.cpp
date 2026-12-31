#include "vr_api_coopsave.h"
#include "vr_clientworld.hpp"
#include "vr_diskcache.hpp"
#include "vr_protocol.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "vr_api_proto.h"
// vr_coopsave.cpp -- coop saves (docs/vr-port/MP_PLAN.md, B4): a save made in a game of more than one player carries
// per-player blocks, versioned, as comment lines of its header (COM_Parse skips them; vr_progs.cpp's VR_ReadSaveInfo
// reads them):
//
//   // qvr_player_state <format> <slot> <profile> <size> <hex>  (also in single player, profile zero)
//   // qvr_coop <format> <maxclients> <coop>
//   // qvr_coopslot <slot> <in> [<count> <parm1..parm16> <parm17..> <name>]   (count: the parms that follow)
//
// `in`: 1 for a player in the game when it was saved (his edict, slot + 1, is a live player's), 0 for an empty slot.
// The parms are his level-start spawn parms (what a coop respawn gives him: QC's setspawnparms; a single player save
// has player 0's alone, in its header). The load (Host_Loadgame_f) plays the save with its own number of players (the
// edicts after the players' are numbered from it), keeps the players connected when that is the game's number already
// (they reconnect, as at a changelevel, each in his slot), gives each slot its parms, and spawns a player into a slot
// that was empty in the save as a new one (ClientConnect, PutClientInServer) instead of into the blank edict there.
//
// A single player save (no `qvr_coop` line) loads as before: slot 0's edict is the loaded player's for as long as the
// loaded level lasts.

#include "vr_api_progs.h"

#include "cvars/vr_cvars_mp.hpp"
#include "Zancle/Base/InitializerList.hpp"
#include "Zancle/Base/Strcspn.hpp"
#include "q_limits.h"
#include "strl_fn.h"
#include "common.h"
#include "net.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "host.h"
#include "vr_progs.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"

#include <stdio.h>
#include <stdlib.h>

namespace
{

constexpr int coopFormat = 2; // the `qvr_coop` lines' format (goes up when they change; a newer one is refused)

struct Slot
{
    bool                in{false};                           // a player in the game when it was saved
    float               parms[NUM_SPAWN_PARMS]{};            // his level-start parm1..parm16
    float               ext[qvr::progs::numExtSpawnParms]{}; // parm17..parm77
    char                name[32]{};
    bool                record{};
    za::U64             owner{};
    qvr::PlayerSnapshot snapshot;
};

// The save being loaded (read before the old game ends: VR_ReadSaveInfo), and the loaded game's slots not yet spawned.
struct Load
{
    int  format{0}; // 0: a single player save (no `qvr_coop` line)
    int  maxclients{1};
    int  coop{0};
    Slot slots[MAX_SCOREBOARD];

    [[nodiscard]] int findProfile(za::U64 id) const
    {
        if (id)
            for (const Slot& s : slots)
                if (s.in && s.owner == id)
                    return static_cast<int>(&s - slots);
        return -1;
    }
    bool coopLoaded{false};         // the level now played was loaded from a coop save
    bool pending[MAX_SCOREBOARD]{}; // its slot's edict is a loaded player's not yet spawned into
};
struct Channel
{
    qvr::PlayerSnapshot state;
    unsigned            generation{};
};
struct SaveSession
{
    Load    current, reading;
    Channel channels[MAX_SCOREBOARD];
};
SaveSession load;

// The lines a save writes (valid until the next save's fill: SaveData_Fill waits for the last save written).
za::String saveText;

// (B15) A player who left a game in progress (his game quit, crashed or lost its link): what he had, given back when
// a player with his game's key joins the same game again (vr_mp_rejoin_keep). Kept through level changes
// (what he had is what a level change carries: QC's SetChangeParms; his level-start parms become those,
// VR_CoopLevelChangeParms), forgotten when the server shuts down (a new game, a load) or a coop save is loaded; the
// oldest overwritten when the table is full.
struct Leaver
{
    bool   used{false};
    char   name[32]{};
    char   key[24]{};  // his game's vr_mp_clientkey (net_defs.h qvrKey; never "")
    bool   bot{false}; // a bot's (VR_CoopNoteBots): found by its name, never by a client
    double left{0.0};  // realtime when he left (the oldest goes first when the table is full)
    int    slot{-1};   // the slot he left (his again if it is free)
    float  changeParms[NUM_SPAWN_PARMS]{};
    float  startParms[NUM_SPAWN_PARMS]{}; // his level-start parms (a coop respawn's: setspawnparms)
    float  startExt[qvr::progs::numExtSpawnParms]{};
    float  nowParms[NUM_SPAWN_PARMS]{}; // SetChangeParms as he left: his weapons, ammo, health, armour
    float  nowExt[qvr::progs::numExtSpawnParms]{};
};
Leaver leavers[MAX_SCOREBOARD];
int    rejoining[MAX_SCOREBOARD]; // a slot's player back as a leaver: his leavers[] index + 1 until he spawns (0: none)

[[nodiscard]] bool keepsLeavers()
{
    return sv.active && svs.maxclients > 1 && deathmatch.value == 0.f && qvr::vr_mp_rejoin_keep.value != 0.f &&
           qvr::progs::bindings().isVrProgs;
}

// The leaver of this game key (another game under his name is a new player: REVIEW_MP_2026-11-18 finding 8).
// A client's needs his key: a request without one (every client of this network version sends one; a forged request
// could leave it out) finds none (review A11). A bot's record (`bot`) is found by its name alone, and only by a bot.
[[nodiscard]] int leaverOf(const char* name, const char* key, bool bot = false)
{
    if (!name || !*name || (!bot && (!key || !*key)))
    {
        return -1;
    }
    for (int i = 0; i < MAX_SCOREBOARD; i++)
    {
        if (leavers[i].used && leavers[i].bot == bot &&
            (bot ? !ZA_STRCMP(leavers[i].name, name) : !ZA_STRCMP(leavers[i].key, key)))
        {
            return i;
        }
    }
    return -1;
}

// A loaded coop game's slot still waiting for its saved player (his saved edict, his saved parms): not a leaver's.
[[nodiscard]] bool slotPending(int slot)
{
    return sv.loadgame && load.current.coopLoaded && slot >= 0 && slot < MAX_SCOREBOARD && load.current.pending[slot];
}

using Snapshot = qvr::PlayerSnapshot;

// A profile identifier, not a credential. Never put the connection key in
// a save. Profiles are independent of the display name and server slot.
za::U64 profile(const char* key)
{
    if (!key || !*key)
        return 0;
    return qvr::diskcache::fnv(qvr::diskcache::fnvStart, key, za::min(ZA_STRLEN(key), za::SizeT{23}));
}

za::U64 ownerOf(const client_t& c)
{
    return c.netconnection ? profile(NET_QSocketGetQvrKey(c.netconnection)) : 0;
}

void appendPlayer(int slot, za::U64 owner, const Snapshot& state)
{
    const char digits[] = "0123456789abcdef";
    char       prefix[96];
    q_snprintf(prefix,
               sizeof(prefix),
               "// qvr_player_state 1 %d %016llx %u ",
               slot,
               static_cast<unsigned long long>(owner),
               unsigned(state.size));
    saveText += prefix;
    for (int i = 0; i < state.size; ++i)
    {
        saveText += digits[state.bytes[i] >> 4];
        saveText += digits[state.bytes[i] & 15];
    }
    saveText += '\n';
}

bool readPlayers(const char* text, Load& game)
{
    constexpr char prefix[] = "\n// qvr_player_state ";
    for (const char* p = ZA_STRSTR(text, prefix); p; p = ZA_STRSTR(p + 1, prefix))
    {
        const char*        at = p + sizeof(prefix) - 1;
        int                version, slot, size, offset = 0;
        unsigned long long owner;
        if (sscanf(at, "%3d %4d %16llx %4d%n", &version, &slot, &owner, &size, &offset) != 4 || version != 1 ||
            slot < 0 || slot >= game.maxclients || size < 0 || size > Snapshot::capacity)
            return false;
        const auto length = ZA_STRCSPN(at, "\r\n");
        if (length != static_cast<za::SizeT>(offset + 1 + 2 * size) || at[offset] != ' ')
            return false;
        Slot& s = game.slots[slot];
        if (s.record || (game.format && !s.in))
            return false;
        s.record         = true;
        s.owner          = owner;
        s.snapshot.size  = static_cast<za::U16>(size);
        const auto digit = [](char c)
        {
            return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? 10 + c - 'a' : -1;
        };
        at += offset + 1;
        for (int i = 0; i < size; ++i)
        {
            const int a = digit(*at++), b = digit(*at++);
            if (a < 0 || b < 0)
                return false;
            s.snapshot.bytes[i] = static_cast<za::U8>(a * 16 + b);
        }
        if (size && !s.snapshot.valid())
            return false;
    }
    for (const Slot& s : game.slots)
        if (game.format >= 2 && s.in && !s.record)
            return false;
    return true;
}

Snapshot currentPlayer(int slot, const client_t& c)
{
    const int seat = c.netconnection ? NET_QSocketLocalSeat(c.netconnection) : -1;
    if (seat >= 0)
    {
        Snapshot out;
        if (const auto* view = qvr::clientworld::local(); view && view->capturePlayer(seat, out))
            return out;
    }
    return load.channels[slot].state;
}

void appendFloat(za::String& out, float v)
{
    char buf[32];
    // (%.9g: exact. %g's 6 digits broke a packed parm past a million: parm76, the weapon variants and owned kinds)
    q_snprintf(buf, sizeof(buf), " %.9g", static_cast<double>(v));
    out += buf;
}

} // namespace

// The sender never selects a player. Only the server's connection supplies
// the slot. A stale reliable message from the previous map cannot overwrite
// the loaded state while the connection is being reused.
extern "C" int VR_ReadPlayerSave(int slot, int spawned)
{
    const auto generation = static_cast<unsigned>(MSG_ReadLong());
    const int  size       = MSG_ReadShort();
    Snapshot   s;
    if (msg_badread || size <= 0 || size > Snapshot::capacity || slot < 0 || slot >= MAX_SCOREBOARD)
        return 0;
    s.size = static_cast<za::U16>(size);
    for (int i = 0; i < size; ++i)
        s.bytes[i] = static_cast<za::U8>(MSG_ReadByte());
    if (msg_badread || !s.valid())
        return 0;
    Channel& ch = load.channels[slot];
    if (spawned && generation && generation == ch.generation)
        ch.state = s;
    return 1;
}

extern "C" void VR_WritePlayerSave(int slot, int loaded, sizebuf_t* msg)
{
    Channel& ch = load.channels[slot];
    if (++ch.generation == 0)
        ++ch.generation;
    // A normal reconnect starts with live controls. Only a loaded player
    // resumes saved posture and world-space gear.
    ch.state = loaded ? load.current.slots[slot].snapshot : Snapshot{};
    MSG_WriteByte(msg, qvr::protocol::svc_quakevr);
    MSG_WriteByte(msg, qvr::protocol::QVR_SVC_PLAYER_SAVE);
    MSG_WriteLong(msg, static_cast<int>(ch.generation));
    MSG_WriteShort(msg, ch.state.size);
    SZ_Write(msg, ch.state.bytes, ch.state.size);
}

extern "C" const char* VR_SaveCoopLines(void)
{
    saveText.clear();
    if (!svs.clients)
        return "";
    if (svs.maxclients <= 1)
    {
        appendPlayer(0, 0, currentPlayer(0, svs.clients[0]));
        return saveText.cStr();
    }
    char buf[128];
    q_snprintf(buf, sizeof(buf), "// qvr_coop %d %d %d\n", coopFormat, svs.maxclients, coop.value != 0.f ? 1 : 0);
    saveText += buf;
    for (int i = 0; i < svs.maxclients; i++)
    {
        const client_t& c       = svs.clients[i];
        const bool      waiting = slotPending(i);
        const bool      in      = (c.active && c.spawned) || waiting;
        const Slot&     saved   = load.current.slots[i];
        q_snprintf(buf, sizeof(buf), "// qvr_coopslot %d %d", i, in ? 1 : 0);
        saveText += buf;
        if (in)
        {
            q_snprintf(buf, sizeof(buf), " %d", NUM_SPAWN_PARMS + qvr::progs::numExtSpawnParms);
            saveText += buf;
            for (int j = 0; j < NUM_SPAWN_PARMS; j++)
            {
                appendFloat(saveText, waiting ? saved.parms[j] : c.spawn_parms[j]);
            }
            const float* ext = qvr::progs::clientExtParms(i);
            for (int j = 0; j < qvr::progs::numExtSpawnParms; j++)
            {
                appendFloat(saveText, waiting ? saved.ext[j] : ext[j]);
            }
            saveText += ' ';
            for (const char* p = waiting ? saved.name : c.name; *p; ++p)
            {
                saveText += (*p == '\n' || *p == '\r') ? ' ' : *p;
            }
        }
        saveText += '\n';
        if (in)
            appendPlayer(i, waiting ? saved.owner : ownerOf(c), waiting ? saved.snapshot : currentPlayer(i, c));
    }
    return saveText.cStr();
}

extern "C" int VR_ReadCoopLines(const char* text, const char* relname)
{
    Load& game      = load.reading;
    game.format     = 0;
    game.maxclients = 1;
    game.coop       = 0;
    for (Slot& s : game.slots)
    {
        s = Slot{};
    }
    const char* line = text ? ZA_STRSTR(text, "\n// qvr_coop ") : nullptr;
    if (!line)
    {
        if (text && readPlayers(text, game))
            return 1;
        Con_Printf("Invalid saved player record in %s\n", relname);
        return 0;
    }
    int format = 0, maxclients = 0, isCoop = 0;
    if (sscanf(line + 1, "// qvr_coop %d %d %d", &format, &maxclients, &isCoop) != 3 || maxclients < 2 ||
        maxclients > MAX_SCOREBOARD)
    {
        Con_Printf("ERROR: %s has a broken \"// qvr_coop\" line: not loaded\n", relname);
        return 0;
    }
    if (format < 1 || format > coopFormat)
    {
        Con_Printf("ERROR: %s is a coop save of a newer format (%d; this build reads up to %d): not loaded\n",
                   relname,
                   format,
                   coopFormat);
        return 0;
    }
    game.format     = format;
    game.maxclients = maxclients;
    game.coop       = isCoop;
    for (const char* p = ZA_STRSTR(line + 1, "\n// qvr_coopslot "); p; p = ZA_STRSTR(p + 1, "\n// qvr_coopslot "))
    {
        const char* at   = p + 1 + 16; // ("// qvr_coopslot ")
        char*       end  = nullptr;
        const long  slot = strtol(at, &end, 10);
        if (end == at || slot < 0 || slot >= maxclients)
        {
            continue;
        }
        at            = end;
        const long in = strtol(at, &end, 10);
        if (end == at || in != 1)
        {
            continue;
        }
        Slot& s = game.slots[slot];
        if (s.in)
            return 0;
        at               = end;
        const long count = strtol(at, &end, 10);
        bool       ok    = end != at && count >= NUM_SPAWN_PARMS && count < 1024;
        for (long j = 0; j < count && ok; j++)
        {
            at            = end;
            const float v = strtof(at, &end);
            ok            = end != at;
            if (j < NUM_SPAWN_PARMS)
            {
                s.parms[j] = v;
            }
            else if (j - NUM_SPAWN_PARMS < qvr::progs::numExtSpawnParms)
            {
                s.ext[j - NUM_SPAWN_PARMS] = v; // (a newer build's further parms are skipped; fewer: the rest 0)
            }
        }
        if (!ok)
        {
            Con_Printf("ERROR: %s: the coop save's slot %ld has broken parms: not loaded\n", relname, slot);
            return 0;
        }
        if (*end == ' ')
        {
            end++;
        }
        const za::SizeT n = ZA_STRCSPN(end, "\r\n");
        q_strlcpy(s.name, end, za::min(n + 1, sizeof(s.name)));
        s.in = true;
    }
    if (!readPlayers(text, game))
    {
        Con_Printf("Invalid saved player record in %s\n", relname);
        return 0;
    }
    if (!isDedicated && format >= 2 && game.findProfile(profile(NET_PlayerKey())) < 0)
    {
        for (int i = 0; i < maxclients; ++i)
            if (!game.slots[i].in)
                return 1;
        Con_Printf("Cannot load %s: all slots belong to other profiles.\n", relname);
        return 0;
    }
    return 1;
}

extern "C" int VR_CoopCanKeepClients()
{
    const auto& game = load.reading;
    for (const Slot& s : game.slots)
    {
        const auto i = &s - game.slots;
        if (i >= game.maxclients)
            break;
        const auto& c = svs.clients[i];
        if (!c.active)
            continue;
        const auto id    = ownerOf(c);
        const int  saved = game.findProfile(id);
        if (game.format >= 2 && s.in && !s.owner && ZA_STRCMP(s.name, c.name))
            return 0;
        if ((s.in && s.owner && s.owner != id) || (saved >= 0 && saved != i))
            return 0;
    }
    return 1;
}

extern "C" int VR_CoopSaveClients(void)
{
    return load.reading.format ? load.reading.maxclients : 0;
}

extern "C" int VR_CoopSaveIsCoop(void)
{
    return load.reading.coop;
}

extern "C" void VR_CoopApplyLoad(void)
{
    load.current            = load.reading;
    load.current.coopLoaded = load.current.format != 0;
    for (int i = 0; i < MAX_SCOREBOARD; i++)
    {
        load.current.pending[i] = false;
    }
    if (!load.current.coopLoaded)
    {
        return;
    }
    // (a load with the players kept, no shutdown: what the leavers had belongs to the game left behind; each saved one
    // is back by his saved block, and the leaver path is open again in the loaded level)
    VR_CoopForgetLeavers();
    int players = 0;
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        const Slot& s           = load.current.slots[i];
        load.current.pending[i] = s.in;
        if (!s.in)
        {
            if (svs.clients[i].active)
            {
                PR_ExecuteProgram(pr_global_struct->SetNewParms);
                for (int j = 0; j < NUM_SPAWN_PARMS; ++j)
                    svs.clients[i].spawn_parms[j] = (&pr_global_struct->parm1)[j];
                VR_StoreSpawnParms(i);
            }
            continue;
        }
        if (svs.clients[i].active)
            VR_ClientLoadedBits(&svs.clients[i]);
        players++;
        ZA_MEMCPY(svs.clients[i].spawn_parms, s.parms, sizeof(s.parms));
        float* ext = qvr::progs::clientExtParms(i);
        ZA_MEMCPY(ext, s.ext, sizeof(s.ext));
    }
    Con_Printf("coop save: %d players of %d slots, each back in his slot\n", players, svs.maxclients);
}

extern "C" int VR_CoopSlotLoaded(int slot)
{
    if (!sv.loadgame)
    {
        return 0;
    }
    if (!load.current.coopLoaded)
    {
        return 1; // (a single player save: as before)
    }
    return slot >= 0 && slot < MAX_SCOREBOARD && load.current.pending[slot] ? 1 : 0;
}

extern "C" int VR_CoopSlotDropped(int slot)
{
    if (!sv.loadgame || !load.current.coopLoaded || slot < 0 || slot >= MAX_SCOREBOARD || !load.current.pending[slot])
    {
        return 0;
    }
    // (his slot stays pending: back later, he takes his saved edict; the game runs once no other is still connecting)
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        if (load.current.pending[i] && svs.clients[i].active)
        {
            return 0;
        }
    }
    return 1;
}

extern "C" int VR_CoopSlotSpawned(int slot)
{
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        load.current.pending[slot] = false;
    }
    if (!load.current.coopLoaded)
    {
        return 1;
    }
    // (the loaded game paused until every saved player still connected is back in: none fights alone meanwhile)
    for (int i = 0; i < svs.maxclients && i < MAX_SCOREBOARD; i++)
    {
        if (load.current.pending[i] && svs.clients[i].active)
        {
            return 0;
        }
    }
    return 1;
}

namespace
{

// Slots a and b's saved blocks (name, level-start parms) swapped, each into its slot's parms; their saved edicts stay
// where they are (the bodies: what each had on him at the save).
void swapSaved(int a, int b)
{
    const Slot t            = load.current.slots[a];
    load.current.slots[a]   = load.current.slots[b];
    load.current.slots[b]   = t;
    const bool p            = load.current.pending[a];
    load.current.pending[a] = load.current.pending[b];
    load.current.pending[b] = p;
    for (const int i : {a, b})
    {
        ZA_MEMCPY(svs.clients[i].spawn_parms, load.current.slots[i].parms, sizeof(load.current.slots[i].parms));
        ZA_MEMCPY(qvr::progs::clientExtParms(i), load.current.slots[i].ext, sizeof(load.current.slots[i].ext));
    }
}

} // namespace

extern "C" int VR_CoopPickSlot(const char* name, const char* key, int isLocal)
{
    if (!svs.clients)
    {
        return -1;
    }
    const int slots = za::min(svs.maxclients, MAX_SCOREBOARD);
    // New saves reserve bodies by profile. Legacy saves below used names and pinned the host to slot zero.
    const bool loaded = sv.loadgame && load.current.coopLoaded;
    const auto id     = profile(key);
    if (loaded && load.current.format >= 2)
    {
        const int saved = load.current.findProfile(id);
        if (saved >= 0 && saved < slots && load.current.pending[saved] && !svs.clients[saved].active)
            return saved;
        if (isLocal && !load.current.pending[0] && !svs.clients[0].active)
            return 0;
    }
    if (isLocal && (!loaded || load.current.format < 2) && !svs.clients[0].active)
    {
        if (sv.loadgame && load.current.coopLoaded && load.current.pending[0] && name &&
            ZA_STRCMP(load.current.slots[0].name, name) != 0)
        {
            int own = -1;
            for (int i = 1; i < slots && own < 0 && *name; i++)
            {
                own = !svs.clients[i].active && load.current.pending[i] && !ZA_STRCMP(load.current.slots[i].name, name)
                          ? i
                          : -1;
            }
            Con_Printf("coop save: the host %s takes slot 0, saved for %s (%s)\n",
                       name,
                       load.current.slots[0].name,
                       own >= 0 ? va("his own saved slot %d swapped with it", own) : "he has no saved slot of his own");
            if (own >= 0)
            {
                swapSaved(0, own);
            }
        }
        return 0;
    }
    // A format 1 game re-saved before a guest returns still has no profile for
    // that guest. Keep name matching only for these unclaimed legacy slots.
    if (loaded && name && *name && key && *key)
    {
        for (int i = 0; i < slots; i++)
        {
            const auto& saved = load.current.slots[i];
            if (!svs.clients[i].active && load.current.pending[i] && !saved.owner && !saved.snapshot.size &&
                !ZA_STRCMP(saved.name, name))
            {
                Con_Printf("coop save: %s back in his saved slot %d\n", name, i);
                return i;
            }
        }
    }
    // (B15) a player back in a game he left (a loaded level too, once his slot no longer waits for a saved player): his
    // old slot if it is free (his entity number and colours again)
    const int k    = keepsLeavers() ? leaverOf(name, key) : -1;
    const int slot = k >= 0 ? leavers[k].slot : -1;
    if (slot >= 0 && slot < slots && !svs.clients[slot].active && !slotPending(slot))
    {
        return slot;
    }
    if (!loaded)
    {
        return -1; // (the first free)
    }
    // Not a saved player still to come: a free slot no saved player waits for (a new player there), else the first free.
    for (int i = 0; i < slots; i++)
    {
        if (!svs.clients[i].active && !load.current.pending[i])
        {
            return i;
        }
    }
    // Never hand an absent player's body to an unrelated connection.
    return load.current.format >= 2 ? slots : -1;
}

extern "C" void VR_CoopNoteLeave(int slot)
{
    if (!keepsLeavers() || slot < 0 || slot >= svs.maxclients || slot >= MAX_SCOREBOARD)
    {
        return;
    }
    client_t& c = svs.clients[slot];
    if (!c.active || !c.spawned || !c.edict || !c.name[0] || !ZA_STRCMP(c.name, "unconnected"))
    {
        return;
    }
    const char* key = c.netconnection ? NET_QSocketGetQvrKey(c.netconnection) : "";
    if (!key || !*key)
    {
        return; // (review A11: no key, no record: a keyless one would be anyone's who names himself so)
    }
    int k = leaverOf(c.name, key);
    for (int i = 0; i < MAX_SCOREBOARD && k < 0; i++)
    {
        k = leavers[i].used ? -1 : i;
    }
    if (k < 0)
    {
        // Full: the one who left longest ago makes room (not one back in a slot and still to spawn: rejoining[]).
        for (int i = 0; i < MAX_SCOREBOARD; i++)
        {
            bool spawning = false;
            for (int j = 0; j < MAX_SCOREBOARD; j++)
            {
                spawning = spawning || rejoining[j] == i + 1;
            }
            if (!spawning && (k < 0 || leavers[i].left < leavers[k].left))
            {
                k = i;
            }
        }
        if (k < 0)
        {
            return;
        }
        Con_Printf("coop: what %s had (left %.0f s ago) is forgotten for %s's: the leavers' table is full\n",
                   leavers[k].name,
                   realtime - leavers[k].left,
                   c.name);
    }
    Leaver& l = leavers[k];
    l         = Leaver{};
    l.used    = true;
    l.slot    = slot;
    l.left    = realtime;
    q_strlcpy(l.name, c.name, sizeof(l.name));
    q_strlcpy(l.key, key, sizeof(l.key));
    ZA_MEMCPY(l.startParms, c.spawn_parms, sizeof(l.startParms));
    float* ext = qvr::progs::clientExtParms(slot);
    ZA_MEMCPY(l.startExt, ext, sizeof(l.startExt));

    // What he has now, as a level change carries it (QC's SetChangeParms on his player; dead: a new player's).
    const qvr::progs::ServerVm vm;
    const int                  self         = pr_global_struct->self;
    const float                healthBefore = c.edict->v.health; // (SetChangeParms raises it to its floor in place)
    pr_global_struct->time                  = qcvm->time;
    pr_global_struct->self                  = EDICT_TO_PROG(c.edict);
    PR_ExecuteProgram(pr_global_struct->SetChangeParms);
    pr_global_struct->self = self;
    for (int j = 0; j < NUM_SPAWN_PARMS; j++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): parm1..parm16 are contiguous (Quake's parms)
        l.nowParms[j] = (&pr_global_struct->parm1)[j];
    }
    ZA_MEMCPY(l.changeParms, l.nowParms, sizeof(l.changeParms));
    // A return is not a level change: no floors (B17). A level change carries at least 25 shells and half the health
    // capacity (id's SetChangeParms), which here would be a top-up for leaving and coming back (B15's "a magazine more":
    // 17 shells back as 25). The cap above (the health capacity) stays; a dead player's new parms are left alone.
    if (healthBefore > 0.f)
    {
        if (l.nowParms[1] > healthBefore)
        {
            l.nowParms[1] = healthBefore;
        }
        const float shells = c.edict->v.ammo_shells; // (after SetChangeParms: a shell in his hand back in the reserve)
        if (l.nowParms[3] > shells && l.nowParms[3] <= 25.f)
        {
            l.nowParms[3] = shells;
        }
    }
    VR_StoreSpawnParms(slot); // (the globals parm17.. into his slot's store, read back here, then his own again)
    ZA_MEMCPY(l.nowExt, ext, sizeof(l.nowExt));
    ZA_MEMCPY(ext, l.startExt, sizeof(l.startExt));
    Con_Printf("coop: %s left; what he had is kept for his return (health %g, items %d)\n",
               l.name,
               static_cast<double>(l.nowParms[1]),
               static_cast<int>(l.nowParms[0]));
}

extern "C" void VR_CoopRejoinParms(int slot, const char* name, const char* key)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD)
    {
        return;
    }
    rejoining[slot] = 0;
    // (not into a loaded coop game's slot still waiting for its saved player: his saved parms and edict are his)
    const int k = keepsLeavers() && !slotPending(slot) ? leaverOf(name, key) : -1;
    if (k < 0)
    {
        return;
    }
    // His level-start parms for a respawn (setspawnparms); what he had goes to his spawn (VR_CoopRejoinSpawn).
    ZA_MEMCPY(svs.clients[slot].spawn_parms, leavers[k].startParms, sizeof(leavers[k].startParms));
    ZA_MEMCPY(qvr::progs::clientExtParms(slot), leavers[k].startExt, sizeof(leavers[k].startExt));
    rejoining[slot] = k + 1;
}

extern "C" void VR_CoopRejoinSpawn(int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !rejoining[slot])
    {
        return;
    }
    Leaver& l       = leavers[rejoining[slot] - 1];
    rejoining[slot] = 0;
    if (!l.used)
    {
        return;
    }
    for (int j = 0; j < NUM_SPAWN_PARMS; j++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): parm1..parm16 are contiguous (Quake's parms)
        (&pr_global_struct->parm1)[j] = l.nowParms[j];
    }
    float* ext = qvr::progs::clientExtParms(slot);
    ZA_MEMCPY(ext, l.nowExt, sizeof(l.nowExt));
    VR_RestoreSpawnParms(slot); // (parm17.. from his slot's store into the globals)
    ZA_MEMCPY(ext, l.startExt, sizeof(l.startExt));
    Con_Printf("coop: %s is back with what he had when he left (health %g, items %d)\n",
               svs.clients[slot].name,
               static_cast<double>(l.nowParms[1]),
               static_cast<int>(l.nowParms[0]));
    l = Leaver{};
}

extern "C" void VR_CoopLevelChangeParms(void)
{
    // A level change: each leaver's level-start parms are what he carries into the new level (what he had when he left,
    // as a level change carries it), as the players' own become theirs (SV_SaveSpawnparms): a respawn after his return
    // gives those, not the level he left from's start.
    for (Leaver& l : leavers)
    {
        if (l.used)
        {
            if (!l.bot)
                ZA_MEMCPY(l.nowParms, l.changeParms, sizeof(l.nowParms));
            ZA_MEMCPY(l.startParms, l.nowParms, sizeof(l.startParms));
            ZA_MEMCPY(l.startExt, l.nowExt, sizeof(l.startExt));
        }
    }
}

// (MP bots phase 1) A coop game's bots follow a level change by the leavers' rules: FrikBot puts them back on the next
// level (bot_return, its scratch cvars), each a new player; what each had (QC's SetChangeParms on it, as on a player at
// the change) is kept here by its name and given back as it connects (VR_CoopBotParms). A bot's slot is never active
// (its player is FrikBot's), so SV_SaveSpawnparms' loop leaves it out.
extern "C" void VR_CoopNoteBots(void)
{
    if (!keepsLeavers())
    {
        return;
    }
    for (int slot = 0; slot < svs.maxclients && slot < MAX_SCOREBOARD; slot++)
    {
        edict_t* e = EDICT_NUM(slot + 1);
        if (svs.clients[slot].active || e->free || ZA_STRCMP(PR_GetString(e->v.classname), "player") != 0 || !e->v.netname)
        {
            continue;
        }
        const char* name = PR_GetString(e->v.netname);
        int k = name[0] ? leaverOf(name, "", true) : -2; // (a bot's record: found by its name alone, by bots only)
        for (int i = 0; i < MAX_SCOREBOARD && k == -1; i++)
        {
            k = leavers[i].used ? -1 : i;
        }
        if (k < 0)
        {
            continue;
        }
        Leaver& l = leavers[k];
        l         = Leaver{};
        l.used    = true;
        l.bot     = true;
        l.slot    = slot;
        l.left    = realtime; // (its age in the table: the oldest makes room when it is full)
        q_strlcpy(l.name, name, sizeof(l.name));
        const int self         = pr_global_struct->self;
        pr_global_struct->self = EDICT_TO_PROG(e);
        PR_ExecuteProgram(pr_global_struct->SetChangeParms);
        pr_global_struct->self = self;
        for (int j = 0; j < NUM_SPAWN_PARMS; j++)
        {
            // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): parm1..parm16 are contiguous (Quake's parms)
            l.nowParms[j] = l.startParms[j] = (&pr_global_struct->parm1)[j];
        }
        float* ext = qvr::progs::clientExtParms(slot);
        float  keep[qvr::progs::numExtSpawnParms];
        ZA_MEMCPY(keep, ext, sizeof(keep));
        VR_StoreSpawnParms(slot); // (the globals parm17.. into its slot's store, read back here, then the store as it was)
        ZA_MEMCPY(l.nowExt, ext, sizeof(l.nowExt));
        ZA_MEMCPY(l.startExt, ext, sizeof(l.startExt));
        ZA_MEMCPY(ext, keep, sizeof(keep));
        Con_Printf("coop: bot %s's things kept for the next level (health %g, items %d)\n",
                   l.name,
                   static_cast<double>(l.nowParms[1]),
                   static_cast<int>(l.nowParms[0]));
    }
}

extern "C" int VR_CoopBotParms(int slot, const char* name)
{
    const int k = keepsLeavers() && slot >= 0 && slot < MAX_SCOREBOARD ? leaverOf(name, "", true) : -1;
    if (k < 0)
    {
        return 0;
    }
    Leaver& l = leavers[k];
    for (int j = 0; j < NUM_SPAWN_PARMS; j++)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): parm1..parm16 are contiguous (Quake's parms)
        (&pr_global_struct->parm1)[j] = l.nowParms[j];
    }
    float* ext = qvr::progs::clientExtParms(slot);
    float  keep[qvr::progs::numExtSpawnParms];
    ZA_MEMCPY(keep, ext, sizeof(keep));
    ZA_MEMCPY(ext, l.nowExt, sizeof(l.nowExt));
    VR_RestoreSpawnParms(slot); // (parm17.. from its slot's store into the globals)
    ZA_MEMCPY(ext, keep, sizeof(keep));
    Con_Printf("coop: bot %s is back with what it had (health %g, items %d)\n",
               l.name,
               static_cast<double>(l.nowParms[1]),
               static_cast<int>(l.nowParms[0]));
    l = Leaver{};
    return 1;
}

extern "C" void VR_CoopForgetLeavers(void)
{
    for (int i = 0; i < MAX_SCOREBOARD; i++)
    {
        leavers[i]   = Leaver{};
        rejoining[i] = 0;
    }
}
