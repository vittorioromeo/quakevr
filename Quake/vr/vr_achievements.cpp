// vr_achievements.cpp -- Quake's Steam achievements earned in Quake VR: listed, and passed to Steam when it may be
// contacted (vr_achievements.hpp).

#include "vr_achievements.hpp"

#include "vr_device.hpp"
#include "vr_motion.hpp"
#include "vr_platform.h"
#include "vr_scenario.hpp"
#include "vr_startmode.hpp"

#include "q_stdinc.h"
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "steam.h"
#include "strl_fn.h"
#include "vr_api_fs.h"
#include "vr_api_host.h"

#include "vr_cvars.hpp" // (vr_backend)

#include "SDL_stdinc.h"

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::achievements
{
namespace
{

// Every achievement the rerelease's game code (id's quakec) awards: a server's message naming anything else is ignored.
constexpr const char* known[] = {
    // any campaign
    "ACH_FIND_SECRET",
    "ACH_FRIENDLY_FIRE",
    "ACH_CLOSE_SHAVE",
    "ACH_SHAMBLER_DANCE",
    "ACH_SURVIVE_DISCHARGE",
    // Quake
    "ACH_PACIFIST",
    "ACH_PAINLESS_MAZE",
    "ACH_FIND_DOPEFISH",
    "ACH_COMPLETE_E1M7",
    "ACH_COMPLETE_E2M6",
    "ACH_COMPLETE_E3M6",
    "ACH_COMPLETE_E4M7",
    "ACH_FIND_E1M8",
    "ACH_FIND_E2M7",
    "ACH_FIND_E3M7",
    "ACH_FIND_E4M8",
    "ACH_DEFEAT_SHUB",
    "ACH_DEFEAT_SHUB_NIGHTMARE",
    // Scourge of Armagon
    "ACH_FIND_SUPPOSED_BE_HERE",
    "ACH_COMPLETE_HIP1M4",
    "ACH_COMPLETE_HIP2M5",
    "ACH_FIND_HIP1M5",
    "ACH_FIND_HIP2M6",
    "ACH_FIND_HIPDM1",
    "ACH_COMPLETE_HIPEND",
    "ACH_COMPLETE_HIPEND_NIGHTMARE",
    // Dissolution of Eternity
    "ACH_COMPLETE_R1M7",
    "ACH_COMPLETE_R2M8",
    "ACH_COMPLETE_R2M8_NIGHTMARE",
    // Dimension of the Machine
    "ACH_COMPLETE_E5END",
    "ACH_COMPLETE_E5END_NIGHTMARE",
    "ACH_COMPLETE_MGEND",
    "ACH_COMPLETE_MGEND_NIGHTMARE",
    "ACH_FIND_E5M8",
    "ACH_FIND_MGE1M3",
    // Dawn of the Machine
    "ACH_COMPLETE_MG3",
    "ACH_COMPLETE_MG3_NIGHTMARE",
    "ACH_FIND_MG3_SECRET",
};
constexpr int knownCount = static_cast<int>(sizeof(known) / sizeof(known[0]));

// The session: one for the game (one Steam account whatever the seats).
struct Session
{
    bool        checked   = false;             // Steam contacted, or decided against
    bool        connected = false;             // Steam_Init succeeded
    const char* without   = "not checked yet"; // not connected: why
    int         times[knownCount]{};           // how often each came in
    int         order[knownCount]{};           // the first `count`: which, as they first came
    int         count = 0;
    const char* unsent[knownCount]{}; // why Steam hasn't taken it; null: it has
};
mem::Device<Session> session;

[[nodiscard]] bool mockHeadset()
{
    return !ZA_STRCMP(vr_backend.string, "mock");
}

// Why this run never contacts Steam: nobody plays it. Null: a player's.
[[nodiscard]] const char* nobodyPlays()
{
    if (isDedicated)
    {
        return "a dedicated server";
    }
    if (VR_Android())
    {
        return "a standalone headset";
    }
    if (const char* why = startmode::automatedRun())
    {
        return why;
    }
    for (const char* flag : {"-vrmock", "-ragtool", "+vr_startmode_test"})
    {
        if (COM_CheckParm(flag))
        {
            return flag;
        }
    }
    const int named = COM_CheckParm("+vr_backend");
    if (mockHeadset() || (named && named + 1 < com_argc && ZA_STRCMP(com_argv[named + 1], "openxr")))
    {
        return "the mock headset";
    }
    return nullptr;
}

// `dir`, or without one a Quake folder in use, is Steam's own copy of the game: `game` filled in. (Steam's lists of its
// games are read, text files: Steam isn't contacted.)
[[nodiscard]] bool steamCopy(steamgame_t& game, const char* dir = nullptr)
{
    char install[MAX_OSPATH];
    if (!Steam_FindGame(&game, QUAKE_STEAM_APPID) || !Steam_ResolvePath(install, sizeof(install), &game))
    {
        return false;
    }
    const za::String rerelease = za::String{install} + "/rerelease";
    for (int i = 0; i < (dir ? 1 : com_numbasedirs); i++)
    {
        const char* folder = dir ? dir : com_basedirs[i];
        if (COM_SamePath(folder, install) || COM_SamePath(folder, rerelease.cStr()))
        {
            return true;
        }
    }
    return false;
}

// Steam_Init, and the environment as it was: SteamAPI_Init is told the app by SteamAppId (Quake's), which SteamVR's own
// libraries read too (its vrclient, vrserver: "SteamAppId", "SteamGameId", "steam.app."). It must not take Quake VR for
// Quake, with other controller bindings and settings: gone again before a VR runtime starts.
[[nodiscard]] bool connect(const steamgame_t& game)
{
    constexpr const char* names[] = {"SteamAppId", "SteamGameId", "SteamOverlayGameId"};
    za::String            before[3];
    for (int i = 0; i < 3; i++)
    {
        const char* value = SDL_getenv(names[i]);
        before[i]         = za::String{value ? value : ""};
    }
    const bool ok = Steam_Init(&game);
    for (int i = 0; i < 3; i++)
    {
        plat::setEnvironment(names[i], before[i].cStr());
    }
    return ok;
}

void decide()
{
    const char* why = nobodyPlays(); // (first: a test sees that its run is refused without the flag too)
    if (!why && COM_CheckParm("-nosteamapi"))
    {
        why = "-nosteamapi";
    }
    if (why)
    {
        steam_blocked   = why;
        session.without = why;
        return;
    }
    steamgame_t game{};
    if (!steamCopy(game))
    {
        steam_blocked   = "the Quake folder in use isn't Steam's";
        session.without = steam_blocked;
        return;
    }
    steam_blocked     = nullptr;
    session.connected = connect(game);
    session.without   = "Steam isn't running, or refused the game when it started";
}

// Why an achievement that came in now isn't passed on; null: it may be.
[[nodiscard]] const char* keptHere()
{
    if (!session.connected)
    {
        return session.without;
    }
    if (scenario::active())
    {
        return "a test scene";
    }
    return motion::playing() || motion::evaluating() ? "a recording played back" : nullptr;
}

// vr_achievements: the list. vr_achievements <folder>: whether that is Steam's copy of Quake.
void list_f()
{
    if (Cmd_Argc() > 1)
    {
        steamgame_t game{};
        Con_Printf("achievements: %s: %s\n", Cmd_Argv(1), steamCopy(game, Cmd_Argv(1)) ? "Steam's copy" : "not Steam's copy");
        return;
    }
    Con_Printf("achievements: %d this session; Steam %s%s%s\n",
               session.count,
               session.connected ? "connected" : "not connected (",
               session.connected ? "" : session.without,
               session.connected ? "" : ")");
    for (int i = 0; i < session.count; i++)
    {
        const int   a      = session.order[i];
        const char* unsent = session.unsent[a];
        Con_Printf("  %s x%d: %s%s\n", known[a], session.times[a], unsent ? "not sent: " : "sent to Steam", unsent ? unsent : "");
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_achievements", list_f);
}

void start()
{
    if (!session.checked)
    {
        session.checked = true;
        decide();
    }
}

void frame()
{
    if (session.connected && mockHeadset())
    {
        steam_blocked     = "the mock headset";
        session.without   = steam_blocked;
        session.connected = false;
        Steam_Shutdown();
        Con_Printf("Steam: let go for the rest of this run (%s)\n", steam_blocked);
    }
}

} // namespace qvr::achievements

extern "C" void VR_AchievementAwarded(const char* name)
{
    using namespace qvr::achievements;

    for (int a = 0; a < knownCount; a++)
    {
        if (ZA_STRCMP(name, known[a]))
        {
            continue;
        }
        const bool sent = session.times[a] && !session.unsent[a];
        if (!session.times[a]++)
        {
            session.order[session.count++] = a;
        }
        if (!sent) // (Steam keeps the first; each secret would ask it again)
        {
            const char* why   = keptHere();
            session.unsent[a] = why ? why : Steam_SetAchievement(name) ? nullptr : "Steam didn't take it";
        }
        Con_DPrintf("achievement: %s (%s)\n", name, session.unsent[a] ? session.unsent[a] : "Steam has it");
        return;
    }
    Con_DPrintf("achievement: \"%s\" isn't one of Quake's: ignored\n", name);
}
