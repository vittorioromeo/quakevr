#pragma once
namespace qvr::catalog
{
const char* missingDataRoot();
bool        developerNative();
void        setDeveloperNative(bool value);
void        publishCampaign(bool syncHub = false);
void        publishPackStatus();
int         missingLanguage(int index, const char** first = nullptr);
const char* campaignStatus(int index);
void        reportPackStatus();
} // namespace qvr::catalog
