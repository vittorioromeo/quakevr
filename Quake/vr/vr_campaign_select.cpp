// Process-wide campaign selection and game directory mounting. Map loading stays on the server.
#include "vr_campaign_hosted.hpp"
#include "vr_campaign_files.hpp"
#include "vr_campaign_registry.hpp"
#include "vr_gamepaths.hpp"
#include "vr_ad.hpp"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "cvar.h"
#include "vr_api_fs.h"
#include "vr_api_content.h"
namespace
{
using qvr::catalog::Campaign;
using qvr::catalog::campaignAt;
using qvr::catalog::campaignStatus;
using qvr::catalog::missingLanguage;
using qvr::catalog::missingRequirement;
using qvr::catalog::publishCampaign;
using qvr::catalog::soloOnly;
using qvr::files::gameDirAlreadyAdded;
using qvr::files::vrGameDir;
} // namespace
namespace qvr::campaign
{

bool selectCampaign(int selected, bool developer, bool start, bool syncHub)
{
    if (selected < 0 || selected >= qvr::catalog::count)
    {
        return false;
    }
    Campaign& c = campaignAt(selected);
    if (c.status != 1)
    {
        Con_Printf("VR: %s is %s. Supply its complete owned data in <basedir>/%s; detected source %s.\n",
                   c.folder,
                   campaignStatus(selected),
                   c.folder,
                   c.root[0] ? c.root : "none");
        return false;
    }
    if (const char* need = missingRequirement(selected))
    {
        Con_Printf("VR: %s needs %s too (it plays by its rules): %s is %s here (<basedir>/%s).\n",
                   c.title,
                   need,
                   need,
                   campaignStatus(qvr::ad::campaignIndex),
                   campaignAt(qvr::ad::campaignIndex).folder);
        return false;
    }
    if (soloOnly(selected) && campaignMultiplayerRequested())
    {
        Con_Printf("VR: %s native readiness covers single-player. Multiplayer context/join/respawn behavior is not accepted; set coop 0, deathmatch 0 and maxplayers 1 before starting.\n",
                   c.title);
        if (!developer)
        {
            return false;
        }
    }
    const char* firstMissing    = "none";
    const int   languageMissing = selected >= 3 ? missingLanguage(selected, &firstMissing) : 0;
    if (languageMissing)
    {
        Con_Printf("VR: %s language data incomplete: %d missing identifiers (first %s). Supply updated owned rerelease id1/pak*.pak via -basedir, or enable store discovery. Local translations override supplied strings.\n",
                   c.folder,
                   languageMissing,
                   firstMissing);
        if (!developer)
        {
            return false;
        }
    }
    if (!c.nativeReady && !developer)
    {
        Con_Printf("VR: %s native support in progress; campaign play is not ready. Developer testing: vr_campaign_native %s.\n",
                   c.folder,
                   c.folder);
        return false;
    }
    if (!c.nativeReady)
    {
        Con_Printf("VR: developer native launch of %s: support in progress, gameplay/progression incomplete.\n", c.folder);
    }
    const bool changed = VR_ActiveCampaign() != selected;
    qvr::catalog::select(selected);
    qvr::catalog::setDeveloperNative(developer && selected >= 3); // (only the native campaigns have gates it opens)
    publishCampaign(syncHub);
    if (changed || !gameDirAlreadyAdded(vrGameDir))
    {
        VR_ReloadVRGameKeepCampaign();
    }
    if (start)
    {
        Cbuf_InsertText(va("map %s\n", Cmd_Quote(c.start)));
    }
    return true;
}

} // namespace qvr::campaign
using qvr::campaign::campaignMultiplayerRequested;
using qvr::campaign::selectCampaign;

extern "C" void VR_SelectCampaign(int index)
{
    selectCampaign(index, false, true);
}
extern "C" int VR_SelectCampaignNoMap(int index)
{
    return !VR_CampaignUnavailable(index) && selectCampaign(index, false, false, false) ? 1 : 0;
}
// (vr_scenario's add-on maps: an experimental campaign is selected the developer's way, as `vr_campaign_native` and a
// -game start do; VR_SelectCampaignNoMap refuses it, so once another campaign was selected AD's maps were never found.)
extern "C" int VR_SelectCampaignNoMapNative(int index)
{
    return VR_CampaignInstalled(index) && selectCampaign(index, index >= 3 && !campaignAt(index).nativeReady, false, false)
               ? 1
               : 0;
}
