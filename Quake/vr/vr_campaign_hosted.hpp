#pragma once
namespace qvr::campaign
{
bool loadNeedsDisconnect();
bool campaignMultiplayerRequested();
bool selectCampaign(int selected, bool developer, bool start, bool syncHub = true);
} // namespace qvr::campaign
