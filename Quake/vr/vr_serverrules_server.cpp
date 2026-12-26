// Server rule snapshots and incremental broadcasts.
#include "vr_serverrules.hpp"
#include "vr_rule_catalogue.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "host.h"
extern "C"
{
#include "host_local.h"
}
#include "server.h"
#include "vr_shared_world.hpp"
#include "vr_protocol.hpp"
#include "Zancle/Base/Strlen.hpp"
namespace qvr::serverrules
{
namespace
{
// Even a single slot can be a remote player on a dedicated server.
bool localSolo()
{
    return svs.maxclients <= 1 && Host_LocalClient() != nullptr;
}

struct Broadcast
{
    bool                built{};
    za::Vector<cvar_t*> list;
    // Server: the values the clients were last sent; serverFrame's changed ones (kept: no allocation a frame).
    za::Vector<float> sent;
    za::Vector<int>   changed;
    void              build()
    {
        if (built)
            return;
        gatherRules(list);
        sent.resize(list.size());
        changed.reserve(list.size());
        built = true;
    }
};
seat::SharedWorld<Broadcast, seat::Replication::Replicated> broadcast{"rule broadcasts"};
constexpr int                                               chunkBytes = 1000;
constexpr int                                               chunkMost  = 255;

void writeRules(const Broadcast& state, sizebuf_t* msg, const int* which, int count, bool all)
{
    int  k     = 0;
    bool first = true;
    while (k < count || first)
    {
        // As many as fit in a chunk.
        int n     = 0;
        int bytes = 4;
        while (k + n < count && n < chunkMost)
        {
            const cvar_t* var  = state.list[which[k + n]];
            const int     size = static_cast<int>(ZA_STRLEN(var->name) + ZA_STRLEN(var->string)) + 2;
            if (n > 0 && bytes + size > chunkBytes)
            {
                break;
            }
            bytes += size;
            n++;
        }
        MSG_WriteByte(msg, protocol::svc_quakevr);
        MSG_WriteByte(msg, protocol::QVR_SVC_RULES);
        MSG_WriteByte(msg, all && first ? flagAll : 0);
        MSG_WriteByte(msg, n);
        for (int j = 0; j < n; j++)
        {
            const cvar_t* var = state.list[which[k + j]];
            MSG_WriteString(msg, var->name);
            MSG_WriteString(msg, var->string);
        }
        k += n;
        first = false;
    }
}

} // namespace
void serverWriteAll(sizebuf_t* msg)
{
    auto& state = broadcast.get();
    if (localSolo())
    {
        return; // (single player: its own rules)
    }
    state.build();
    za::Vector<int> which;
    for (za::SizeT i = 0; i < state.list.size(); i++)
    {
        if (state.list[i]->value != defaultOf(state.list[i]))
        {
            which.pushBack(static_cast<int>(i));
        }
    }
    writeRules(state, msg, which.data(), static_cast<int>(which.size()), true);
}

void serverFrame()
{
    auto& state = broadcast.get();
    if (!state.built || localSolo())
    {
        return; // (serverReset builds them with the map)
    }
    za::Vector<int>& which = state.changed;
    which.clear();
    for (za::SizeT i = 0; i < state.list.size(); i++)
    {
        if (state.list[i]->value != state.sent[i])
        {
            state.sent[i] = state.list[i]->value;
            which.pushBack(static_cast<int>(i));
        }
    }
    if (which.size() > 0)
    {
        writeRules(state, &sv.reliable_datagram, which.data(), static_cast<int>(which.size()), false);
    }
}

void serverReset()
{
    auto& state = broadcast.get();
    if (localSolo())
    {
        return; // (single player: nothing to send, nothing gathered)
    }
    state.build();
    for (za::SizeT i = 0; i < state.list.size(); i++)
    {
        state.sent[i] = state.list[i]->value;
    }
}

namespace
{
// vr_serverrules [cvar...] on a dedicated server: the client's report (vr_serverrules.cpp list_f) of a host whose own
// rules govern. No "unset": the rule pages it checks are the menus', a client's.
void serverList_f()
{
    za::Vector<cvar_t*> list;
    gatherRules(list);
    Con_Printf("mp_rules: count=%d remote=0 shadowed=0 (this server's govern)\n", static_cast<int>(list.size()));
    for (int a = 1; a < Cmd_Argc(); a++)
    {
        const cvar_t* var = Cvar_FindVar(Cmd_Argv(a));
        if (!var)
        {
            Con_Printf("mp_rule: name=%s none\n", Cmd_Argv(a));
            continue;
        }
        const cvars::Kind kind = cvars::kindOf(var);
        Con_Printf("mp_rule: name=%s rule=%d kind=%s value=%s own=%s locked=0\n",
                   var->name,
                   kind == cvars::Kind::Rule ? 1 : 0,
                   cvars::kindName(kind),
                   var->string,
                   var->string);
    }
    if (Cmd_Argc() > 1)
    {
        return;
    }
    for (const cvar_t* var : list)
    {
        if (var->value != defaultOf(var))
        {
            Con_Printf("  %-32s %s\n", var->name, var->string);
        }
    }
}
} // namespace

void registerServerCommands()
{
    if (isDedicated) // (a host with a client has the client's: registerCommands)
    {
        Cmd_AddCommand("vr_serverrules", serverList_f);
    }
}

} // namespace qvr::serverrules
