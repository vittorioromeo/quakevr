// vr_loadouts_server.cpp -- the Loadout Rules window's odds (vr_loadouts.hpp roll): the game's own pick, many times.

#include "vr_loadouts.hpp"

#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"

#include "vr_progs.hpp"

namespace qvr::loadouts
{

void roll(int kind, int skill, int map, Arms arms, int count, Odds& out)
{
    if (!progs::edictAt(1))
    {
        return;
    }
    const progs::ServerVm vm;
    qc::VR_AGR_Odds(kind, skill, map, arms, count, out);
}

void registerServerCommands()
{
    Cmd_AddCommand("vr_loadouts_map",
                   []
    {
        if (progs::edictAt(1))
        {
            const progs::ServerVm vm;
            qc::VR_AGR_Census();
        }
    });
}

} // namespace qvr::loadouts
