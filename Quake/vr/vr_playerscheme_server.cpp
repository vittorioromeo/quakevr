#include "vr_playerscheme.hpp"
#include "q_types.h"
#include "q_limits.h"
#include "common.h"
#include "cmd.h"
#include "server.h"
#include "vr_connection.hpp"

namespace qvr::playerscheme
{
namespace
{
seat::PerConnection<int, seat::Replication::Replicated> schemes{"control schemes"};
static_assert(None == 0);
// "vr_scheme <n>": a client's control scheme, kept for his slot (sent on with the places: QVR_SVC_PLAYERPOS)
void scheme_f()
{
    if (cmd_source != src_client || !sv.active || !host_client || Cmd_Argc() < 2)
    {
        return;
    }
    const int slot = static_cast<int>(host_client - svs.clients);
    const int s    = Q_atoi(Cmd_Argv(1));
    if (slot >= 0 && slot < MAX_SCOREBOARD)
    {
        schemes.get(slot) = s > None && s < schemeCount ? s : None;
    }
}

} // namespace
int schemeByte(const int slot)
{
    if (slot < 0 || slot >= MAX_SCOREBOARD || !svs.clients || slot >= svs.maxclients || !svs.clients[slot].active)
    {
        return None;
    }
    return schemes.get(slot);
}

void init()
{
    Cmd_AddCommand_ClientCommand("vr_scheme", scheme_f);
}

} // namespace qvr::playerscheme
