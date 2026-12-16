#include "vr_scenario_view.hpp"
#include "vr_scenario.hpp"
#include "vr_checklist.hpp"
#include "client.h"
#include "keys_seat.h"
#include "keys.h"
#include "screen.h"
#include "vr_setup.hpp"
#include "vr_main.hpp"
#include "vr_toolgun.hpp"
#include "common.h"
#include "console.h"
namespace qvr::scenario
{
namespace
{
void showHint(const char* text, float seconds, bool initial)
{
    if (!text[0] || (!initial && key_dest != key_game))
        return;
    if (vrActive())
    {
        if (!initial)
            setup::drawViewText(text, 0.35f);
    }
    else if (initial || SCR_SeatHud()->centertime_off <= 0.f)
        SCR_CenterPrintFor(text, seconds);
}
int validateSelection(int (*findEntry)(const char*))
{
    // Each available toolgun entry found by its name while it is the toolgun's selection (the panel's label then has
    // "> " before it: his beta4 pass's "not started"). The selection put back.
    const int wasSelected = toolgun::selectedSpawnable();
    int       lookups = 0, lost = 0;
    for (int i = 0; i < toolgun::spawnableCount(); i++)
    {
        if (!toolgun::spawnableAvailable(i))
        {
            continue;
        }
        toolgun::selectSpawnable(i, false);
        const int found = findEntry(toolgun::spawnableName(i));
        lookups++;
        if (found < 0 || q_strcasecmp(toolgun::spawnableName(found), toolgun::spawnableName(i)) != 0)
        {
            lost++;
            Con_Printf("SCNERR|toolgun|0|\"%s\" not found while selected\n", toolgun::spawnableName(i));
        }
    }
    toolgun::selectSpawnable(wasSelected, false); // (a picked thing not in the list comes back as nothing)

    Con_Printf("SCNSEL|%d entries found while selected|%d not\n", lookups - lost, lost);
    return lost ? 1 : 0;
}
} // namespace
void frame()
{
    update(cls.state == ca_connected, cls.signon == SIGNONS, showHint);
}
Validation validateView(int (*findEntry)(const char*), bool (*exists)(const char*))
{
    const int bad = validateSelection(findEntry);
    checklist::refresh(true);
    int tags = 0, missing = 0;
    for (int i = 0; i < checklist::itemCount(); i++)
    {
        const char* id = checklist::scenario(i);
        if (!*id)
        {
            continue;
        }
        tags++;
        if (!exists(id))
        {
            missing++;
            Con_Printf("SCNERR|%s|0|checklist item %d's tag: no file scenarios/%s.txt\n", id, i, id);
        }
    }
    return {bad, tags, missing};
}
} // namespace qvr::scenario
