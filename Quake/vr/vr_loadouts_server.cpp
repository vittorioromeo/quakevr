// vr_loadouts_server.cpp -- the Loadout Rules window's odds (vr_loadouts.hpp oddsFrame): the game's own pick, many times.

#include "vr_loadouts.hpp"

#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"

#include "vr_progs.hpp"

namespace qvr::loadouts
{

void oddsFrame()
{
    OddsDesk& desk = oddsDesk();
    if (!desk.asked)
    {
        return;
    }
    desk.asked = false;
    if (!progs::edictAt(1))
    {
        return;
    }
    if (!(desk.answered == desk.request) || desk.answeredRevision != desk.revision)
    {
        desk.answered         = desk.request;
        desk.answeredRevision = desk.revision;
        for (Odds& o : desk.odds)
        {
            o = Odds{};
        }
    }
    constexpr int         rollsAFrame = 60; // (a skill)
    const progs::ServerVm vm;
    for (int s = 0; s < skillCount; s++)
    {
        if (desk.odds[s].rolls < oddsRolls)
        {
            qc::VR_AGR_Odds(desk.answered.kind, s, desk.answered.map, desk.answered.arms, rollsAFrame, desk.odds[s]);
        }
    }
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
