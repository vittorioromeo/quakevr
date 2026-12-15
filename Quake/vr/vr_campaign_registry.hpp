#pragma once
#include "q_defs.h"
#include "Zancle/Base/SizeT.hpp"

// Private discovery interface. Readers use the queries in vr_api_content.h.
namespace qvr::catalog
{
inline constexpr int count = 9;
// A third-party campaign's own checks (AD's, Dwell's, Quoth's): which release it is, the files its folder must not supply.
struct CampaignChecks
{
    const char* alias{};                  // a second folder name it is found under ("dwellv2p2": the zip's), or null
    int (*version)(const char* folder){}; // 1: the release played; 3: another version (refused, said once)
    bool (*skipInFolder)(const char* file){}; // its folder does not supply this file (its progs, quake.rc, id's files)
    bool experimental{};                      // played from Select Campaign after a notice (its own developer launch)
    bool (*skipOutside)(const char* file){};  // its content in every campaign while installed: what its folder does not
                                             // supply in another (its models, sounds only); null: mounted as the campaign only
    const char* release = nullptr; // the release played, for "another version" ("v2.2")
};
struct Campaign
{
    const char*        folder{};
    const char*        title{};
    const char*        start{};
    int                schema{};
    bool               nativeReady{};
    const char* const* resources{};
    za::SizeT          resourceCount{};
    int                status{};
    char               root[MAX_OSPATH]{};
    CampaignChecks     checks;
    char               dir[16]{}; // the folder it was found under (folder, or checks.alias): its search path's name
};

[[nodiscard]] Campaign&   campaignAt(int index);
[[nodiscard]] bool        soloOnly(int index);
[[nodiscard]] const char* missingRequirement(int index);
void                      select(int index);
} // namespace qvr::catalog
