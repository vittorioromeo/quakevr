#include "vr_studio_world.hpp"
#include "vr_scenario_view.hpp"
#include "vr_mem.hpp"
#include "vr_map_authority.h"
#include "vr_api_config.h"
#include "vr_testbatch.hpp"
#include "cvar_type.h"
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
#include "cmd.h"
namespace qvr::studio
{
bool canOpen(const char* tool)
{
    const auto& connection = cls;
    if (connection.state != ca_connected || VR_HostsWorld() || connection.demoplayback)
        return true;
    Con_Printf("%s: disconnect before opening a local scene\n", tool);
    return false;
}
} // namespace qvr::studio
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
namespace
{
bool canLaunch()
{
    return runner() && studio::canOpen("vr_scenario");
}
} // namespace
bool start(const char* id, const char* hint)
{
    return canLaunch() && runner()->start(id, nullptr, hint);
}
bool startText(const char* id, const char* text, const char* hint)
{
    return canLaunch() && runner()->start(id, text, hint);
}
bool available(const char* id)
{
    return runner() && runner()->available(id);
}
bool reset()
{
    return canLaunch() && runner()->reset();
}
void stop()
{
    if (const auto* r = runner())
        r->stop();
}
void command(CheckView checkView)
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "stop"))
    {
        stop();
        return;
    }
    if (canLaunch())
        runner()->command(checkView);
}
void frame()
{
    const auto* r = runner();
    if (!r)
        return;
    const auto& connection = cls;
    if (connection.state == ca_connected && !VR_HostsWorld() && !connection.demoplayback)
    {
        if (r->status->phase != Idle)
            r->stop();
        return;
    }
    r->update(connection.state == ca_connected, connection.signon == SIGNONS, showHint);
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

namespace qvr::scenario
{
namespace
{
struct ConfigSwap
{
    bool                    swapped{};
    za::Vector<const char*> live;
    auto                    members()
    {
        return mem::list(live, swapped);
    }
};
mem::Cache<ConfigSwap> config{"scenario config", mem::Never};
} // namespace
} // namespace qvr::scenario
// Host_WriteConfigurationToFile, around Cvar_WriteVariables: a test's settings written as they were before it (each
// one's string swapped for the saved value while the file is written, no callback run).
extern "C" void VR_ScenarioConfigWrite(int begin)
{
    using namespace qvr::scenario;
    const Runner* r = runner();
    if (!r || (begin != 0) == config.swapped)
    {
        return;
    }
    if (begin)
    {
        config.live.clear();
        for (const auto& s : r->previous->saved())
        {
            config.live.pushBack(s.var->string);
            s.var->string = s.value.cStr();
        }
    }
    else
    {
        const auto& saved = r->previous->saved();
        for (za::SizeT i = 0; i < saved.size() && i < config.live.size(); i++)
        {
            if (config.live[i])
            {
                saved[i].var->string = config.live[i];
            }
        }
        config.live.clear();
    }
    config.swapped = begin != 0;
}
