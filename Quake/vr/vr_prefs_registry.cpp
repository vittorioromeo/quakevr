// Process-wide metadata for publishers and receivers. Each player's values
// and measurements belong to its own seat or server connection.
#include "vr_prefs_wire.hpp"
#include "vr_local_pose.hpp"
#include "vr_process.hpp"
#include "vr_cvars_util.hpp"
#include "vr_tunables_api.hpp"
#include "cvars/vr_cvars_net.hpp"
#include "sys.h"
#include "console.h"

namespace qvr::clientprefs
{
using namespace wire;
namespace
{
struct Registry
{
    Catalogue       settings;
    const Receiver* receiver{};
};
mem::Process<Registry> registry;
} // namespace

void attach(const Receiver& receiver)
{
    registry.receiver = &receiver;
}

const Receiver& localReceiver()
{
    if (!registry.receiver)
        Sys_Error("Pose receiver unavailable before host initialization");
    return *registry.receiver;
}

const Catalogue& catalogue()
{
    auto& prefs = registry.settings;
    if (prefs.resolved)
    {
        return prefs;
    }
    for (int i = 0; i < prefCount; i++)
    {
        const cvar_t* var = Cvar_FindVar(prefNames[i]);
        prefs.vars[i]     = var ? var : tunableFind(prefNames[i]);
    }
    prefs.resolved = true;
    // The list against the settings' kinds (vr_cvars.inc's QVR_PREF): each setting of it says QVR_PREF (a tuning
    // constant has no row to say it), and none says it that is not in it.
    for (int i = 0; i < prefCount; i++)
    {
        if (prefs.vars[i] && Cvar_FindVar(prefNames[i]) && cvars::kindOf(prefs.vars[i]) != cvars::Kind::Pref)
        {
            Con_Warning("vr_clientprefs: %s is a per-player preference, but its vr_cvars.inc row says %s\n",
                        prefNames[i],
                        cvars::kindName(cvars::kindOf(prefs.vars[i])));
        }
    }
    cvars::forEachWithKind([&](const cvar_t* var, cvars::Kind kind)
    {
        bool listed = false;
        for (int i = 0; i < prefCount && !listed; i++)
        {
            listed = prefs.vars[i] == var;
        }
        if (kind == cvars::Kind::Pref && !listed)
        {
            Con_Warning("vr_clientprefs: %s says QVR_PREF in vr_cvars.inc but is not in the preferences sent (prefNames)\n",
                        var->name);
        }
    });

    return prefs;
}
int indexOf(const cvar_t* var)
{
    if (var == &vr_net_rate)
    {
        return netRatePref; // (the per-frame one: no search)
    }
    const auto& prefs = catalogue();
    for (int i = 0; i < prefCount; i++)
    {
        if (var && prefs.vars[i] == var)
        {
            return i;
        }
    }
    return -1;
}
} // namespace qvr::clientprefs
