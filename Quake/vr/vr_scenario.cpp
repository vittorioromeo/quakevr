// vr_scenario.cpp -- the checklist's test scenes (vr_scenario.hpp): a scenario file read and checked, its settings set
// before its map loads, the rest placed once the map is in (you, your hands' weapons, what stands around you), its
// settings put back when the test ends; vr_scenario validate and runall check every file headless.

#include "vr_scenario_view.hpp"
#include "vr_toolgun_server.hpp"
#include "vr_toolgun_catalog.hpp"
#include "vr_scenario.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include <ctype.h>
#include <stdlib.h>
#include "vr_geom.hpp"
#include "vr_box3d.hpp"
#include "vr_agarmor.hpp"
#include "q_limits.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "world.h"
#include "host.h"
extern "C"
{
#include "host_local.h"
}
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Swap.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_files.hpp"
#include "vr_mapindex.hpp"
#include "vr_mapinstall.hpp"
#include "vr_mem.hpp"
#include "vr_local_events.hpp"
#include "vr_progs.hpp"
#include "vr_toolact.hpp"
#include "vr_shared_world.hpp"
#include "vr_rules.hpp"
#include "vr_testbatch.hpp"
#include "vr_trace_server.hpp"
#include "vr_tunables_api.hpp"

#include "Zancle/Algorithm/Find.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "Zancle/String/StringView.hpp"

#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>

#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_toolgun.hpp"
#include "vr_api_content.h"

#include <stdio.h>

namespace qvr::scenario
{
static bool launch(const char* id, const char* hint);

namespace
{

struct Spawn
{
    za::String what;
    int        entry{-1}; // the toolgun's spawn list entry (-1: a classname)
    float      fwd{0.f}, left{0.f}, up{0.f}, yaw{0.f};
    bool       hasYaw{false};
    bool       armed{false}; // `spawnarmed`: `what` a classname, made with its right hand's weapon code and its left's
    float      code{0.f}, code2{0.f};
    int        line{0};
};

struct Give
{
    za::String what;
    int        entry{-1};
    int        hand{1}; // QC cVR_MainHand (1) or cVR_OffHand (0)
    int        line{0};
};

struct Setting
{
    za::String name;
    za::String value;
};

// A `bot` line: a FrikBot added once the map is in, put at fwd/left facing you, a toolgun Weapons entry in a hand.
struct Bot
{
    float fwd{0.f}, left{0.f};
    Give  weapon; // entry -1: none (its own loadout)
    int   line{0};
};

enum class Mp : int
{
    None, // single player
    Coop,
    Dm
};

// `bot passive`: stands still, presses nothing (no attack, no parry), takes hits, put back at its spot when it
// respawns; `bot active`: plays as a bot does (coop: a teammate that moves with you and fights monsters; dm: hunts you).
enum class BotMode : int
{
    Passive,
    Active
};

struct Scenario
{
    za::String id, title, map, hint;
    bool       hasStart{false};
    bool campaignSet{false}; // a `campaign <folder>` line: that campaign made the active one while the file is read
    // `package <sha256 prefix> <name>`: the map is in that Map Library package (Quoth's metmon in metmon1d); its full
    // sha when installed, "" when not (packageMissing: the package line said so, the map line adds nothing).
    za::String packageSha;
    bool       packageMissing{false};
    // Errors that are only an add-on not here (its `campaign` not installed, its `package` not installed): a scene with
    // no other error is skipped by validate and runall (SCNSKIP, SCNRUN SKIP), not failed (ROUND26 "basefix1").
    int     notInstalled{0};
    bool    campaignMissing{false}; // the `campaign` line's campaign is not installed: the map line adds nothing
    int     badNames{0};            // spawn lines naming no toolgun entry nor classname
    float   start[3]{};
    float   startYaw{0.f};
    bool    hasStartYaw{false};
    bool    god{false}, notarget{false};
    float   health{0.f};
    Mp      mp{Mp::None}; // `mp coop|dm`: a local multiplayer game (local seats and bots, no network listener)
    BotMode botMode{BotMode::Passive};
    za::Vector<Give>       gives;
    za::Vector<Spawn>      spawns;
    za::Vector<Bot>        bots;
    za::Vector<Setting>    cvars;
    za::Vector<za::String> cmds;
};

// A bot as placed: its edict, its spot and facing, the weapon it was given (runall: still there, still holding it;
// a passive one put back at its spot after a respawn).
struct PlacedBot
{
    int       num{0};
    int       line{0};
    int       weaponEntry{-1};
    int       hand{1};
    glm::vec3 at{0.f};
    float     yaw{0.f};
    float     weapon{-1.f}; // its main hand's weapon once given (-1: none given)
    bool      dead{false};
};

// An `mp` scene's game: at least this many client slots (one seat and up to three bots), with `listen 0` kept (no socket opened).
static constexpr int mpSlots = 4;

// A spawn line's entity as placed: runall checks it is still there (or, freed, that what it made stands at its spot:
// a func_weapon_grabbable makes its weapon as a new entity).
struct Placed
{
    int       num{0};
    int       line{0};
    int       classname{0}; // its string_t then
    glm::vec3 at{0.f};
};

// The scenario running (or the last), the settings it changed (their values before), the errors of the last file read.
struct ScenarioState
{
    za::Vector<Placed>      placed; // the current placing's spawn lines' entities
    za::Vector<PlacedBot>   bots;   // and its bot lines' bots
    Scenario                run;
    za::String              lastHint; // Reset Test's hint (the checklist line's)
    testbatch::CvarSnapshot saved;    // each setting changed: its value before (put back; the tests' one snapshot)
    testbatch::CvarSnapshot before; // every setting at its start: a test toggle its commands left changed (SCNLEAK) put back
    za::Vector<za::String> errors; // the last file read's errors ("<line>|<message>")
    za::Vector<za::String> notes;  // the last placing's problems (an entry not available, a spot in a wall)
    za::String requested;         // A file can start a generated scene (pose_lineup). Report the queued file in SCNRUN.
    za::Vector<za::String> queue; // vr_scenario runall's ids still to run
    za::String             error; // the most recent launch error
    za::String             hint;  // the hint shown
    za::String skipWhy;           // runall: why the current one is skipped (an add-on it needs not here), "" to run it
    Status     status;
    double     phaseSince{}, hintUntil{}, placedAt{};
    float      givenWeapon[2] = {-1.f, -1.f}; // off, main hand after giving
    struct Interrupted
    {
        za::String id, why;
    } interrupted;                         // runall resumes next frame if another map interrupts a test
    za::String generatedId, generatedText; // the generated pose line-up
    int        slotsBefore{};              // restored after the local bot scene
    int        runAllCount{}, runAllFailed{}, runAllSkipped{}, runAllFrames{};
    int        runAllStill{}; // frames in a row the game's clock stood still (a menu page the scene opened)
    double     runAllClock{}; // the clock then
    bool       runAll{}, runAllQuit{}, reloaded{}, startNotInstalled{};
    auto       members()
    {
        return qvr::mem::list(placed,
                              bots,
                              run,
                              lastHint,
                              saved,
                              before,
                              errors,
                              notes,
                              requested,
                              queue,
                              error,
                              hint,
                              skipWhy,
                              status,
                              phaseSince,
                              hintUntil,
                              placedAt,
                              givenWeapon,
                              generatedId,
                              generatedText,
                              interrupted.id,
                              interrupted.why,
                              slotsBefore,
                              runAllCount,
                              runAllFailed,
                              runAllSkipped,
                              runAllFrames,
                              runAllStill,
                              runAllClock,
                              runAll,
                              runAllQuit,
                              reloaded,
                              startNotInstalled);
    }
};
mem::Cache<ScenarioState> state{"scenario", mem::Never};

// runall: each scene runs this long in game time; a hand given a weapon must still hold it then (it stays until let go).
static constexpr double runAllHoldSeconds = 3.0;
// A scene that opens a menu page pauses a single-player game: its clock still for this many frames, it was held enough.
static constexpr int runAllStillFrames = 216;

[[nodiscard]] za::String dirPath()
{
    return za::String{com_gamedir} + "/scenarios";
}

// A scene's map. A scene without a `campaign` line runs in Quake's campaign when the map is there (a scene after an
// Arcane Dimensions one used to load AD's own "start" for `map start`: the checklist's Test buttons landed on AD's
// start map), else in the add-on campaign (Arcane Dimensions, Quoth, Dwell: rows 3 and up) that has the map, made the
// active one first (no map started: the scene's own `map` follows). So a scene never depends on the campaign the scene
// before it left running. `campaignExplicit`: the scene's `campaign` line chose it already (only the map's presence is
// checked). A map in an installed Map Library package counts too: the scene's `map` mounts its folder as the Map
// Library's Play does (Host_Map_f's VR_AddonForMapCommand), in whichever campaign is active then.
bool mapFoundOrCampaignSelected(const char* map, bool campaignExplicit)
{
    const za::String file = za::String{"maps/"} + map + ".bsp"; // (a copy: va()'s buffer is reused by the switch)
    if (campaignExplicit)
    {
        return COM_FileExists(file.cStr(), nullptr) || !mapinstall::packageFor(map).empty();
    }
    if (VR_ActiveCampaign() >= 3)
    {
        VR_SelectCampaignNoMap(0); // (Quake's first: its maps, `start`, the VR maps)
    }
    if (COM_FileExists(file.cStr(), nullptr) || !mapinstall::packageFor(map).empty())
    {
        return true;
    }
    for (int i = 3; i < VR_CampaignCount(); ++i)
    {
        if (VR_CampaignInstalled(i) && VR_SelectCampaignNoMapNative(i) && COM_FileExists(file.cStr(), nullptr))
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] za::String filePath(const char* id)
{
    return dirPath() + "/" + id + ".txt";
}

[[nodiscard]] bool isSpace(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

// A line's words: separated by blanks, a "quoted" one taken whole.
void words(za::StringView l, za::Vector<za::String>& out)
{
    out.clear();
    za::SizeT i = 0;
    while (i < l.size())
    {
        while (i < l.size() && isSpace(l[i]))
        {
            i++;
        }
        if (i >= l.size())
        {
            break;
        }
        za::String w;
        if (l[i] == '"')
        {
            i++;
            while (i < l.size() && l[i] != '"')
            {
                w += l[i++];
            }
            i++; // (the closing quote)
        }
        else
        {
            while (i < l.size() && !isSpace(l[i]))
            {
                w += l[i++];
            }
        }
        out.pushBack(ZA_MOVE(w));
    }
}

// The rest of the line after its first word, trimmed (and its quotes taken off, if the whole of it is quoted).
[[nodiscard]] za::String rest(za::StringView l)
{
    za::SizeT i = 0;
    while (i < l.size() && isSpace(l[i]))
    {
        i++;
    }
    while (i < l.size() && !isSpace(l[i]))
    {
        i++;
    }
    while (i < l.size() && isSpace(l[i]))
    {
        i++;
    }
    za::SizeT e = l.size();
    while (e > i && isSpace(l[e - 1]))
    {
        e--;
    }
    if (e - i >= 2 && l[i] == '"' && l[e - 1] == '"')
    {
        i++;
        e--;
    }
    return za::String{l.substrByPosLen(i, e - i)};
}

[[nodiscard]] bool number(const za::String& w, float& out)
{
    char* end = nullptr;
    out       = strtof(w.cStr(), &end);
    return end && end != w.cStr() && *end == '\0';
}

// A `package` line's sha256 prefix: 8 to 64 hex digits (the Map Library's packages go by their zip's sha256).
[[nodiscard]] bool packagePrefix(const za::String& w)
{
    if (w.size() < 8 || w.size() > 64)
    {
        return false;
    }
    for (za::SizeT i = 0; i < w.size(); i++)
    {
        if (!isxdigit(static_cast<unsigned char>(w[i])))
        {
            return false;
        }
    }
    return true;
}

// The installed Map Library package whose sha256 starts with `prefix` ("" : none installed).
[[nodiscard]] za::String installedPackage(const za::String& prefix)
{
    for (const mapinstall::Installed& p : mapinstall::installedList())
    {
        if (!q_strncasecmp(p.sha.cStr(), prefix.cStr(), prefix.size()))
        {
            return p.sha;
        }
    }
    return za::String{};
}

// What a scene says when its package is not installed: which one, and where to get it (the Map Library; the console's
// maps_install when the index has it). Nothing is downloaded from a scene: that stays the player's choice.
[[nodiscard]] za::String packageMissingText(const za::String& prefix, const za::String& name)
{
    const mapindex::Entry* e     = mapindex::find(prefix);
    const char*            title = e ? mapindex::index().field(e->title) : "";
    za::String             text  = za::String{"the Download Maps package "} + (name.empty() ? prefix : name);
    if (title[0] && q_strcasecmp(title, name.cStr()))
    {
        text += za::String{" (\""} + title + "\")";
    }
    text += za::String{" is not installed: install it from Download Maps"};
    if (e)
    {
        text += za::String{" (or maps_install "} + za::String{za::StringView{prefix}.substrByPosLen(0, 8)} +
                " at the console)";
    }
    return text + ", then start this test again";
}

void error(int line, const char* text)
{
    state.errors.pushBack(za::String{va("%d|%s", line, text)});
}

// The toolgun's spawn list entry with that label (any case), or else the first one of that classname with no key set
// (the plain one); -1 none. By its plain name: spawnableLabel() is the panel's text, "> " before the toolgun's selected
// entry (his beta4 pass, 2026-10-26: the entry he had picked, "Nailgun", then "AD Widowmaker", failed every scene
// naming it; validate's selection check guards it).
[[nodiscard]] int findEntry(const char* what)
{
    for (int i = 0; i < toolgun::spawnableCount(); i++)
    {
        if (!q_strcasecmp(toolgun::spawnableName(i), what))
        {
            return i;
        }
    }
    for (int i = 0; i < toolgun::spawnableCount(); i++)
    {
        if (!q_strcasecmp(toolgun::spawnableClass(i), what))
        {
            return i;
        }
    }
    return -1;
}

// A classname some ruleset spawns, in the server's progs: the scene's own map and campaign decide which when it is
// placed, not the game running now (Arcane Dimensions' monster_hogre is ad_monster_hogre there: a scene naming it was
// refused from a running game and only started from the menu). With no server running (validate from the menu or
// console, a scene started before any map: no progs loaded), anything shaped like a classname (an underscore). The
// server's VM made current for the lookup: the console runs with none (qcvm null).
[[nodiscard]] bool gameRunning()
{
    return sv.active && sv.qcvm.progs;
}

[[nodiscard]] bool isClassname(const char* what)
{
    if (!gameRunning())
    {
        return ZA_STRCHR(what, '_') != nullptr && ZA_STRCHR(what, ' ') == nullptr;
    }
    const progs::ServerVm vm;
    return rules::spawnedByAny(what);
}

// A console command's first word: a command, an alias or a setting.
[[nodiscard]] bool knownCommand(const za::String& line)
{
    za::Vector<za::String> w;
    words(line, w);
    if (w.empty())
    {
        return false;
    }
    za::String      first = w[0];
    const za::SizeT semi  = first.find(';');
    if (semi != za::StringView::nPos)
    {
        first = za::String{first.substrByPosLen(0, semi)};
    }
    return Cmd_Exists(first.cStr()) || Cmd_AliasExists(first.cStr()) || Cvar_FindVar(first.cStr());
}

// Reads and checks quakevr/scenarios/<id>.txt into `out`; the errors in state.errors. False: errors.
// Update Highlights probes while the game is live. Mounting even a temporary campaign disconnects the server.
bool read(const char* id, Scenario& out, bool preview = false)
{
    state.errors.clear();
    out    = Scenario{};
    out.id = id;
    za::String text;
    if (id[0] && !state.generatedId.empty() && state.generatedId == id)
    {
        text = state.generatedText; // (a scene made by code: startText)
    }
    else if (!id[0] || !files::readText(filePath(id).cStr(), text))
    {
        error(0, va("no file scenarios/%s.txt", id));
        return false;
    }
    za::Vector<za::String> w;
    int                    lineNo = 0;
    files::forLines(text,
                    [&](za::StringView raw)
    {
        lineNo++;
        za::String l = za::String{raw};
        while (!l.empty() && isSpace(l.back()))
        {
            l.popBack();
        }
        words(l, w);
        if (w.empty() || w[0][0] == '#' || (w[0].size() >= 2 && w[0][0] == '/' && w[0][1] == '/'))
        {
            return;
        }
        const char* d = w[0].cStr();
        float       n[5]{};
        if (!q_strcasecmp(d, "title"))
        {
            out.title = rest(l);
        }
        else if (!q_strcasecmp(d, "hint"))
        {
            out.hint = rest(l);
        }
        else if (!q_strcasecmp(d, "campaign"))
        {
            // campaign <folder>: ad, quoth, dwell, ... made the active one (before the `map` line): a package map
            // (Quoth's metmon) found in any campaign still runs by its own campaign's rules.
            const int idx = w.size() == 2 ? VR_CampaignIndexOf(w[1].cStr()) : -1;
            if (idx < 0)
            {
                error(lineNo, "campaign <folder> (id1, hipnotic, rogue, ad, dwell, quoth...)");
                return;
            }
            if (VR_ActiveCampaign() != idx && !(preview ? VR_CampaignInstalled(idx) : VR_SelectCampaignNoMapNative(idx)))
            {
                error(lineNo,
                      VR_CampaignInstalled(idx)
                          ? va("this test needs %s, which cannot be played here", VR_CampaignTitle(idx))
                          : va("this test needs %s, which is not installed: add its folder (%s) to the game's, then start "
                               "this test again",
                               VR_CampaignTitle(idx),
                               VR_CampaignFolder(idx)));
                out.campaignMissing = true;
                out.notInstalled++;
                return;
            }
            out.campaignSet = true;
        }
        else if (!q_strcasecmp(d, "package"))
        {
            // package <sha256 prefix> <name> (before the `map` line): the map is in this Map Library package, not in a
            // game folder (Quoth's metmon, lpqsp1, ne_marb). Installed: the `map` plays it from the package's folder, as
            // the Map Library's Play does. Not installed: the scene says which package to install (it never downloads).
            if (w.size() < 3 || !packagePrefix(w[1]))
            {
                error(lineNo, "package <sha256 prefix, 8+ hex digits> <name>");
                return;
            }
            out.packageSha     = installedPackage(w[1]);
            out.packageMissing = out.packageSha.empty();
            if (out.packageMissing)
            {
                error(lineNo, packageMissingText(w[1], rest(rest(l))).cStr());
                out.notInstalled++;
            }
        }
        else if (!q_strcasecmp(d, "map"))
        {
            if (w.size() != 2)
            {
                error(lineNo, "map <name>");
                return;
            }
            out.map = w[1];
            if (out.packageMissing || out.campaignMissing)
            {
                return; // (the package or campaign line said what to install)
            }
            if (out.packageSha.size() && mapinstall::packageFor(w[1].cStr()) != out.packageSha)
            {
                error(lineNo, va("the package %.16s has no map maps/%s.bsp", out.packageSha.cStr(), w[1].cStr()));
            }
            else if (out.packageSha.empty() && !mapFoundOrCampaignSelected(w[1].cStr(), preview || out.campaignSet))
            {
                // (an AD map is found only while Arcane Dimensions is the running campaign: Play > Official Campaigns)
                error(lineNo,
                      va("no map maps/%s.bsp%s",
                         w[1].cStr(),
                         !q_strncasecmp(w[1].cStr(), "ad_", 3) ? " (start Arcane Dimensions first)" : ""));
            }
        }
        else if (!q_strcasecmp(d, "start"))
        {
            if ((w.size() != 4 && w.size() != 5) || !number(w[1], n[0]) || !number(w[2], n[1]) || !number(w[3], n[2]) ||
                (w.size() == 5 && !number(w[4], n[3])))
            {
                error(lineNo, "start <x> <y> <z> [yaw]");
                return;
            }
            out.hasStart    = true;
            out.start[0]    = n[0];
            out.start[1]    = n[1];
            out.start[2]    = n[2];
            out.hasStartYaw = w.size() == 5;
            out.startYaw    = n[3];
        }
        else if (!q_strcasecmp(d, "god"))
        {
            out.god = true;
        }
        else if (!q_strcasecmp(d, "notarget"))
        {
            out.notarget = true;
        }
        else if (!q_strcasecmp(d, "health"))
        {
            if (w.size() != 2 || !number(w[1], out.health) || out.health <= 0.f)
            {
                error(lineNo, "health <n>");
            }
        }
        else if (!q_strcasecmp(d, "give"))
        {
            Give g;
            g.line = lineNo;
            if (w.size() < 2 || w.size() > 3 ||
                (w.size() == 3 && q_strcasecmp(w[2].cStr(), "main") && q_strcasecmp(w[2].cStr(), "off")))
            {
                error(lineNo, "give <weapon> [main|off]");
                return;
            }
            g.what  = w[1];
            g.hand  = w.size() == 3 && !q_strcasecmp(w[2].cStr(), "off") ? 0 : 1;
            g.entry = findEntry(g.what.cStr());
            if (g.entry < 0 || ZA_STRCMP(toolgun::spawnableSection(g.entry), "Weapons") != 0)
            {
                error(lineNo, va("\"%s\" is not a toolgun Weapons entry", g.what.cStr()));
                return;
            }
            out.gives.pushBack(ZA_MOVE(g));
        }
        else if (!q_strcasecmp(d, "spawn"))
        {
            Spawn s;
            s.line         = lineNo;
            const int nums = static_cast<int>(w.size()) - 2;
            bool      ok   = w.size() >= 3 && w.size() <= 6;
            for (int k = 0; ok && k < nums; k++)
            {
                ok = number(w[2 + k], n[k]);
            }
            if (!ok)
            {
                error(lineNo, "spawn <entry> <fwd> [left] [up] [yaw]");
                return;
            }
            s.what   = w[1];
            s.fwd    = n[0];
            s.left   = n[1];
            s.up     = n[2];
            s.yaw    = n[3];
            s.hasYaw = nums >= 4;
            s.entry  = findEntry(s.what.cStr());
            if (s.entry < 0 && !isClassname(s.what.cStr()))
            {
                out.badNames++;
                error(lineNo, va("\"%s\" is no toolgun spawn entry nor classname", s.what.cStr()));
                return;
            }
            out.spawns.pushBack(ZA_MOVE(s));
        }
        else if (!q_strcasecmp(d, "spawnarmed"))
        {
            Spawn s;
            s.line         = lineNo;
            const int nums = static_cast<int>(w.size()) - 4;
            bool      ok   = w.size() >= 5 && w.size() <= 8;
            float     code[2]{};
            ok = ok && number(w[2], code[0]) && number(w[3], code[1]);
            for (int k = 0; ok && k < nums; k++)
            {
                ok = number(w[4 + k], n[k]);
            }
            if (!ok)
            {
                error(lineNo, "spawnarmed <classname> <weapon> <weapon2> <fwd> [left] [up] [yaw]");
                return;
            }
            s.what   = w[1];
            s.armed  = true;
            s.code   = code[0];
            s.code2  = code[1];
            s.fwd    = n[0];
            s.left   = n[1];
            s.up     = n[2];
            s.yaw    = n[3];
            s.hasYaw = nums >= 4;
            if (!isClassname(s.what.cStr()))
            {
                out.badNames++;
                error(lineNo, va("\"%s\" is not a spawn function", s.what.cStr()));
                return;
            }
            out.spawns.pushBack(ZA_MOVE(s));
        }
        else if (!q_strcasecmp(d, "mp"))
        {
            if (w.size() != 2 || (q_strcasecmp(w[1].cStr(), "coop") && q_strcasecmp(w[1].cStr(), "dm")))
            {
                error(lineNo, "mp coop|dm");
                return;
            }
            out.mp = !q_strcasecmp(w[1].cStr(), "dm") ? Mp::Dm : Mp::Coop;
        }
        else if (!q_strcasecmp(d, "bot"))
        {
            // bot passive|active <fwd> <left> ["<weapon>" [main|off]]
            Bot b;
            b.line             = lineNo;
            const bool passive = w.size() >= 2 && !q_strcasecmp(w[1].cStr(), "passive");
            const bool active  = w.size() >= 2 && !q_strcasecmp(w[1].cStr(), "active");
            if (w.size() < 4 || w.size() > 6 || (!passive && !active) || !number(w[2], b.fwd) || !number(w[3], b.left) ||
                (w.size() == 6 && q_strcasecmp(w[5].cStr(), "main") && q_strcasecmp(w[5].cStr(), "off")))
            {
                error(lineNo, "bot passive|active <fwd> <left> [<weapon> [main|off]]");
                return;
            }
            const BotMode mode = passive ? BotMode::Passive : BotMode::Active;
            if (!out.bots.empty() && mode != out.botMode)
            {
                error(lineNo, "every bot of a scene in the same mode (vr_bot_freeze is the game's)");
                return;
            }
            out.botMode = mode;
            if (w.size() >= 5)
            {
                b.weapon.what  = w[4];
                b.weapon.line  = lineNo;
                b.weapon.hand  = w.size() == 6 && !q_strcasecmp(w[5].cStr(), "off") ? 0 : 1;
                b.weapon.entry = findEntry(w[4].cStr());
                if (b.weapon.entry < 0 || ZA_STRCMP(toolgun::spawnableSection(b.weapon.entry), "Weapons") != 0)
                {
                    error(lineNo, va("\"%s\" is not a toolgun Weapons entry", w[4].cStr()));
                    return;
                }
            }
            if (static_cast<int>(out.bots.size()) + 1 >= mpSlots)
            {
                error(lineNo, va("at most %d bots (%d slots)", mpSlots - 1, mpSlots));
                return;
            }
            out.bots.pushBack(ZA_MOVE(b));
        }
        else if (!q_strcasecmp(d, "cvar"))
        {
            if (w.size() != 3)
            {
                error(lineNo, "cvar <name> <value>");
                return;
            }
            if (!settingByName(w[1].cStr()) &&
                !tunableFind(w[1].cStr())) // (a tuning constant too: set live in a development build)
            {
                error(lineNo, va("no setting %s", w[1].cStr()));
                return;
            }
            out.cvars.pushBack(Setting{w[1], w[2]});
        }
        else if (!q_strcasecmp(d, "cmd"))
        {
            za::String c = rest(l);
            if (!knownCommand(c))
            {
                error(lineNo, va("unknown command in \"%s\"", c.cStr()));
                return;
            }
            out.cmds.pushBack(ZA_MOVE(c));
        }
        else
        {
            error(lineNo, va("unknown directive \"%s\"", d));
        }
    });
    if (out.map.empty())
    {
        error(0, "no map line");
    }
    if (!out.bots.empty() && out.mp == Mp::None)
    {
        error(0, "bot lines need an mp line (coop or dm)");
    }
    if (out.mp != Mp::None)
    {
        // The game's rules and the bots' mode set first (the file's own cvar lines after them win), put back after.
        za::Vector<Setting> implied;
        implied.pushBack(Setting{za::String{"deathmatch"}, za::String{out.mp == Mp::Dm ? "1" : "0"}});
        implied.pushBack(Setting{za::String{"coop"}, za::String{out.mp == Mp::Coop ? "1" : "0"}});
        const bool passive = !out.bots.empty() && out.botMode == BotMode::Passive;
        implied.pushBack(Setting{za::String{"vr_bot_freeze"}, za::String{passive ? "1" : "0"}});
        if (passive)
        {
            implied.pushBack(Setting{za::String{"vr_bot_parry_chance"}, za::String{"0"}});
        }
        for (Setting& c : out.cvars)
        {
            implied.pushBack(ZA_MOVE(c));
        }
        out.cvars = ZA_MOVE(implied);
    }
    return state.errors.empty();
}

void printErrors(const char* id)
{
    for (const za::String& e : state.errors)
    {
        Con_Printf("SCNERR|%s|%s\n", id, e.cStr());
    }
}

// An error of state.errors without its line number, as the player is told it.
[[nodiscard]] const char* plainError(const za::String& e)
{
    const char* bar = ZA_STRCHR(e.cStr(), '|');
    return bar ? bar + 1 : e.cStr();
}

// The file just read failed only because an add-on it needs is not here (its campaign or Map Library package not
// installed): validate and runall skip it instead of failing it; a Test started by hand still says what to install.
[[nodiscard]] bool onlyNotInstalled(const Scenario& s)
{
    return s.notInstalled > 0 && s.notInstalled == static_cast<int>(state.errors.size());
}

// The settings changed put back.
void restoreSettings()
{
    state.saved.restore();
    if (!state.saved.empty())
    {
        Con_Printf("vr_scenario: %d setting%s put back\n", state.saved.size(), state.saved.size() == 1 ? "" : "s");
    }
    state.saved.clear();
}

// A test toggle the scene's commands left changed (its `cmd` lines' tests and studios: vr_agrunt_freeze, a test cvar, a
// measuring tag...; not its `cvar` lines, put back above): each non-archived vr_ setting that differs from the scene's
// start, printed (SCNLEAK: runall counts it failed) and put back, so the next scene starts clean (his note of
// 2026-11-23 23:03:39). The archived ones are his settings (a change made in the menus during a test stays).
// Not toggles: the game's own state (the run's seed, the blood tallies), the menus' shown presets (a run set-up's new game
// sets Handedness and Gore, kept as his) and the studios' panels' mirrors of their
// subject (a grip's fields: setting one back would write it into his grips); the view's readouts for the tests
// (vr_test_handblood / vr_test_attachblood, vr_wounds.cpp: set every frame, -1 with no weapon drawn in the main hand;
// testdebt3: 31 of a shard's 49 scenes "leaked" it).
constexpr const char* leakNotToggles[] =
    {"vr_run_seed",
     "vr_blood_tally",
     "vr_handedness",
     "vr_gore_preset",
     "vr_menu_",
     "vr_agrunt_grip_",
     "vr_armourstudio_",
     "vr_humstudio_",
     "vr_test_handblood",
     "vr_test_attachblood"};

// The leaked toggles: printed and put back (restore), or only counted (runall's verdict, before it prints its line: a
// leak fails the scene on its own SCNRUN line, so SCNRUNSUM's "failed" matches the FAIL lines).
int checkLeaks(const bool restore)
{
    int leaked = 0;
    for (const testbatch::CvarSnapshot::Saved& v : state.before.saved())
    {
        cvar_t* var = v.var;
        if (!var || !var->name || (var->flags & (CVAR_ARCHIVE | CVAR_ROM)) || q_strncasecmp(var->name, "vr_", 3) != 0 ||
            !ZA_STRCMP(var->string, v.value.cStr()))
        {
            continue;
        }
        bool toggle = true;
        for (const char* prefix : leakNotToggles)
        {
            toggle = toggle && q_strncasecmp(var->name, prefix, static_cast<int>(ZA_STRLEN(prefix))) != 0;
        }
        for (const testbatch::CvarSnapshot::Saved& own : state.saved.saved())
        {
            toggle = toggle && own.var != var; // (its `cvar` lines: put back by restoreSettings, not a leak)
        }
        if (!toggle)
        {
            continue;
        }
        leaked++;
        if (restore)
        {
            Con_Printf("SCNLEAK|%s|%s|%s|%s (put back)\n", state.run.id.cStr(), var->name, v.value.cStr(), var->string);
            Cvar_SetQuick(var, v.value.cStr());
        }
    }
    return leaked;
}

// (runall counted a leak at its verdict already: a scene that failed or was skipped before it isn't failed twice)
void restoreLeaks()
{
    checkLeaks(true);
    state.before.clear();
}

void end()
{
    restoreSettings();
    restoreLeaks();
    state.status.phase = Idle;
    state.hintUntil    = 0.0;
}

// A func_weapon_grabbable spawner makes a separate weapon entity in the same frame.
static edict_t* spawnedWeapon(edict_t* p, edict_t* spawner, const za::Vector<int>& taken)
{
    const int handtouch = progs::fields().handtouch;
    if (handtouch < 0)
        return nullptr;
    // The weapon made now (QC CreateThrownWeapon: its vr_drop_born this frame's time; any free slot, below the
    // spawner's too), a hand able to take it; else the spawner itself (an upgrade's prop). The nearest to it.
    const int born = progs::fields().vr_drop_born;
    edict_t*  w    = nullptr;
    float     best = 1e9f;
    for (int n = 1; n < qcvm->num_edicts; n++)
    {
        edict_t* e = EDICT_NUM(n);
        if (e->free || e == p || za::find(taken.begin(), taken.end(), n) != taken.end() ||
            progs::fieldInt(e, handtouch) == 0 ||
            (e != spawner && (born < 0 || progs::fieldFloat(e, born) != static_cast<float>(qcvm->time))))
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->v.origin), geom::vec(spawner->v.origin));
        if (d < best)
        {
            best = d;
            w    = e;
        }
    }
    return w;
}

// Takes the weapon a toolgun Weapons entry made (`spawner`: a func_weapon_grabbable makes the weapon itself as a new
// entity, or an AD upgrade's prop is one) into `hand` of `p`, as a grab does (QC VR_ADMelee_Take: either hand, any
// grabbable weapon). False: none found that a hand can take.
bool takeIntoHand(edict_t* p, edict_t* spawner, int hand, za::Vector<int>& taken)
{
    const func_t fn        = progs::findFunction("VR_ADMelee_Take");
    const int    handtouch = progs::fields().handtouch;
    if (!fn || handtouch < 0)
    {
        return false;
    }
    edict_t* w = spawnedWeapon(p, spawner, taken);
    if (!w)
    {
        return false;
    }
    const int oldSelf      = pr_global_struct->self;
    const int oldOther     = pr_global_struct->other;
    pr_global_struct->time = qcvm->time;
    G_INT(OFS_PARM0)       = EDICT_TO_PROG(p);
    G_INT(OFS_PARM1)       = EDICT_TO_PROG(w);
    G_FLOAT(OFS_PARM2)     = static_cast<float>(hand);
    PR_ExecuteProgram(fn);
    if (!w->free)
    {
        taken.pushBack(NUM_FOR_EDICT(
            w)); // (still an entity: the next give mustn't take it again; a freed slot may be the next weapon's)
    }
    pr_global_struct->self  = oldSelf;
    pr_global_struct->other = oldOther;
    return true;
}

void note(const char* text)
{
    state.notes.pushBack(za::String{text});
    Con_Printf("vr_scenario: %s\n", text);
}

// runall: the hands' counters (the visor's reserve, the gun's ammo screen) as the game sets them from the pools now
// (QC updateAmmoCounters run again): a scene's `give s 50` read 0 until the first reload (fixes1206). SCNCOUNT line.
void checkCounters(edict_t* p)
{
    const int    c[2] = {progs::fields().ammocounter, progs::fields().ammocounter2};
    const func_t fn   = progs::findFunction("updateAmmoCounters");
    if (c[0] < 0 || c[1] < 0 || !fn)
    {
        return;
    }
    const float was[2]     = {progs::fieldFloat(p, c[0]), progs::fieldFloat(p, c[1])};
    const int   oldSelf    = pr_global_struct->self;
    pr_global_struct->self = EDICT_TO_PROG(p);
    pr_global_struct->time = qcvm->time;
    PR_ExecuteProgram(fn);
    pr_global_struct->self = oldSelf;
    const float now[2]     = {progs::fieldFloat(p, c[0]), progs::fieldFloat(p, c[1])};
    const bool  same       = was[0] == now[0] && was[1] == now[1];
    Con_Printf("SCNCOUNT|%s|%s|main %.0f (from the pools %.0f)|off %.0f (from the pools %.0f)\n",
               state.run.id.cStr(),
               same ? "OK" : "STALE",
               was[0],
               now[0],
               was[1],
               now[1]);
    if (!same)
    {
        note(va("the hands' ammo counters were stale: main %.0f, off %.0f (the pools: %.0f, %.0f)",
                was[0],
                was[1],
                now[0],
                now[1]));
    }
}

// A bot put at its spot facing `faceYaw`, still, given its weapon (again: after a respawn it has its own loadout).
void putBot(edict_t* b, PlacedBot& pb)
{
    for (int k = 0; k < 3; k++)
    {
        b->v.origin[k]    = pb.at[k];
        b->v.oldorigin[k] = pb.at[k];
        b->v.velocity[k]  = 0.f;
    }
    b->v.angles[PITCH] = b->v.angles[ROLL] = 0.f;
    b->v.angles[YAW]                       = pb.yaw;
    b->v.v_angle[PITCH] = b->v.v_angle[ROLL] = 0.f;
    b->v.v_angle[YAW]                        = pb.yaw;
    SV_LinkEdict(b, true);
    if (pb.weaponEntry < 0)
    {
        return;
    }
    za::Vector<int> taken;
    edict_t*        w = toolgun::spawnEntryAt(b, pb.weaponEntry, pb.at, pb.yaw);
    if (!w || !takeIntoHand(b, w, pb.hand, taken))
    {
        note(va("line %d: the bot's \"%s\" not given", pb.line, toolgun::spawnableName(pb.weaponEntry)));
        return;
    }
    const int weapon2 = progs::fields().weapon2;
    pb.weapon         = pb.hand == 1 ? b->v.weapon : weapon2 >= 0 ? progs::fieldFloat(b, weapon2) : -1.f;
}

// The scene's bots added (QC BotConnect, as `impulse 100` does: you its connecting player), each put at its spot.
void placeBots(edict_t* p, const glm::vec3& feet, const glm::vec3& fwd, const glm::vec3& left)
{
    state.bots.clear();
    const Scenario& s       = state.run;
    const func_t    connect = progs::findFunction("BotConnect");
    const func_t    next    = progs::findFunction("ClientNextAvailable");
    if (s.bots.empty())
    {
        return;
    }
    if (!connect || !next)
    {
        note("no bots in these progs (BotConnect)");
        return;
    }
    for (const Bot& bl : s.bots)
    {
        // The slot BotConnect takes (QC ClientNextAvailable: the highest free one, -1 full), its entity the slot's + 1.
        const int oldSelf      = pr_global_struct->self;
        pr_global_struct->time = qcvm->time;
        pr_global_struct->self = EDICT_TO_PROG(p);
        PR_ExecuteProgram(next);
        const int slot = static_cast<int>(G_FLOAT(OFS_RETURN));
        if (slot >= 0)
        {
            pr_global_struct->self = EDICT_TO_PROG(p);
            G_FLOAT(OFS_PARM0)     = 0.f;
            G_FLOAT(OFS_PARM1)     = 0.f;
            G_FLOAT(OFS_PARM2)     = skill.value;
            PR_ExecuteProgram(connect);
        }
        pr_global_struct->self = oldSelf;
        edict_t* b             = slot >= 0 && slot + 1 < qcvm->num_edicts ? EDICT_NUM(slot + 1) : nullptr;
        if (b && (b->free || ZA_STRCMP(PR_GetString(b->v.classname), "player") != 0))
        {
            b = nullptr;
        }
        if (!b)
        {
            note(va("line %d: no bot joined (the game full: %d slots?)", bl.line, svs.maxclients));
            continue;
        }
        glm::vec3     at = feet + fwd * bl.fwd + left * bl.left;
        vec3_t        zero{0.f, 0.f, 0.f};
        vec3_t        from{at.x, at.y, feet.z + 64.f}, down{at.x, at.y, feet.z - 1024.f};
        const trace_t tr = SV_Move(from, zero, zero, down, MOVE_NOMONSTERS, p);
        if (tr.startsolid || tr.allsolid)
        {
            note(va("line %d: the bot placed in a wall (fwd %.0f, left %.0f)", bl.line, bl.fwd, bl.left));
        }
        at.z = (tr.fraction < 1.f && !tr.startsolid ? tr.endpos[2] : feet.z) - b->v.mins[2] + 1.f;
        PlacedBot pb;
        pb.num         = NUM_FOR_EDICT(b);
        pb.line        = bl.line;
        pb.weaponEntry = bl.weapon.entry;
        pb.hand        = bl.weapon.hand;
        pb.at          = at;
        pb.yaw         = glm::degrees(glm::atan(feet.y - at.y, feet.x - at.x));
        putBot(b, pb);
        state.bots.pushBack(pb);
        Con_DPrintf("vr_scenario: line %d: bot (edict %d) at %.0f %.0f %.0f\n", bl.line, pb.num, at.x, at.y, at.z);
    }
}

// A passive bot that died and respawned elsewhere put back at its spot (with its weapon), for the next try.
void keepBots()
{
    if (state.run.botMode != BotMode::Passive || state.bots.empty() || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    for (PlacedBot& pb : state.bots)
    {
        edict_t* b = pb.num < qcvm->num_edicts ? EDICT_NUM(pb.num) : nullptr;
        if (!b || b->free)
        {
            continue;
        }
        if (b->v.health < 1.f)
        {
            pb.dead = true;
        }
        else if (pb.dead && b->v.deadflag == 0.f)
        {
            pb.dead = false;
            putBot(b, pb);
            Con_DPrintf("vr_scenario: line %d: the bot respawned, put back at its spot\n", pb.line);
        }
    }
}

// The yaw of the spawn spot the player was just put at (the nearest info_player_*: start, coop, deathmatch), else the
// player's own (a map with none).
[[nodiscard]] float spawnSpotYaw(const edict_t* p)
{
    float best = -1.f;
    float yaw  = p->v.angles[YAW];
    for (int n = 1; n < qcvm->num_edicts; n++)
    {
        const edict_t* e = EDICT_NUM(n);
        if (e->free || e == p || ZA_STRNCMP(PR_GetString(e->v.classname), "info_player_", 12) != 0)
        {
            continue;
        }
        const float d = glm::distance(geom::vec(e->v.origin), geom::vec(p->v.origin));
        if (best < 0.f || d < best)
        {
            best = d;
            yaw  = e->v.angles[YAW];
        }
    }
    return yaw;
}

// Everything placed: you, your hands, what stands around you, the commands; the hint shown.
void scenarioPlace(ShowHint showHint)
{
    const progs::ServerVm vm;
    const Scenario&       s = state.run;
    state.notes.clear();
    state.skipWhy.clear();
    edict_t* p = progs::loopbackPlayer(0);
    if (!p)
    {
        note("no player");
        return;
    }
    // vr_scenario runall: a scene naming a toolgun entry this game can't make (an add-on's: Dwell's, Arcane
    // Dimensions'... not installed or not in play) is skipped with the toolgun's reason, nothing placed: not a failure.
    for (const Give& g : s.gives)
    {
        if (state.runAll && state.skipWhy.empty() && !toolgun::spawnableAvailable(g.entry))
        {
            state.skipWhy = va("line %d: \"%s\": %s", g.line, g.what.cStr(), toolgun::spawnableUnavailableWhy(g.entry));
        }
    }
    for (const Spawn& sp : s.spawns)
    {
        if (state.runAll && state.skipWhy.empty() && !sp.armed && sp.entry >= 0 && !toolgun::spawnableAvailable(sp.entry))
        {
            state.skipWhy = va("line %d: \"%s\": %s", sp.line, sp.what.cStr(), toolgun::spawnableUnavailableWhy(sp.entry));
        }
    }
    if (!state.skipWhy.empty())
    {
        return;
    }
    // Facing: the `start` line's yaw, else the map's spawn spot's (the scene's spawns are laid out from it), never the
    // player's own: the client keeps its turn across a map load with snap turning on, so a scene run after another
    // (vr_scenario runall, or one Test after another) faced wherever the last left you (ROUND26 "lanescene": monsters
    // placed in vrtesthall's walls).
    const float yaw = s.hasStartYaw ? s.startYaw : spawnSpotYaw(p);
    if (s.hasStart)
    {
        for (int k = 0; k < 3; k++)
        {
            p->v.origin[k]    = s.start[k];
            p->v.oldorigin[k] = s.start[k];
            p->v.velocity[k]  = 0.f;
        }
    }
    p->v.angles[PITCH] = p->v.angles[ROLL] = 0.f;
    p->v.angles[YAW]                       = yaw;
    p->v.v_angle[PITCH] = p->v.v_angle[ROLL] = 0.f;
    p->v.v_angle[YAW]                        = yaw;
    p->v.fixangle                            = 1;
    SV_LinkEdict(p, true);
    int flags = static_cast<int>(p->v.flags);
    flags |= s.god ? FL_GODMODE : 0;
    flags |= s.notarget ? FL_NOTARGET : 0;
    p->v.flags = static_cast<float>(flags);
    if (s.health > 0.f)
    {
        p->v.health = s.health;
    }

    za::Vector<int> taken;
    bool            gaveTo[2] = {false, false};
    for (const Give& g : s.gives)
    {
        edict_t* w = toolgun::spawnEntryAt(p, g.entry, geom::vec(p->v.origin), yaw);
        if (!w)
        {
            note(va("line %d: \"%s\" not available here (its pack's data missing?)", g.line, g.what.cStr()));
            continue;
        }
        if (!takeIntoHand(p, w, g.hand, taken))
        {
            note(va("line %d: \"%s\" left at your feet (no weapon a hand can take found)", g.line, g.what.cStr()));
            continue;
        }
        gaveTo[g.hand == 0 ? 0 : 1] = true;
    }
    const int weapon2 = progs::fields().weapon2;
    // Held as if just grabbed: in the hand until its grip is let go there (QC VR_Scene_HoldGiven), whatever the grip mode.
    const func_t hold = progs::findFunction("VR_Scene_HoldGiven");
    for (const int h : {0, 1})
    {
        state.givenWeapon[h] = !gaveTo[h]     ? -1.f
                               : h == 1       ? p->v.weapon
                               : weapon2 >= 0 ? progs::fieldFloat(p, weapon2)
                                              : -1.f;
        if (gaveTo[h] && hold)
        {
            pr_global_struct->time = qcvm->time;
            G_INT(OFS_PARM0)       = EDICT_TO_PROG(p);
            G_FLOAT(OFS_PARM1)     = static_cast<float>(h);
            PR_ExecuteProgram(hold);
        }
    }
    state.placedAt = qcvm->time;

    const glm::vec3 feet{p->v.origin[0], p->v.origin[1], p->v.origin[2] + p->v.mins[2]};
    state.placed.clear();
    const float     a = glm::radians(yaw);
    const glm::vec3 fwd{glm::cos(a), glm::sin(a), 0.f};
    const glm::vec3 left{-fwd.y, fwd.x, 0.f};
    int             made = 0;
    for (const Spawn& sp : s.spawns)
    {
        glm::vec3     at = feet + fwd * sp.fwd + left * sp.left;
        vec3_t        zero{0.f, 0.f, 0.f};
        vec3_t        from{at.x, at.y, feet.z + 64.f}, down{at.x, at.y, feet.z - 1024.f};
        const trace_t tr = SV_Move(from, zero, zero, down, MOVE_NOMONSTERS, p);
        if (tr.startsolid || tr.allsolid)
        {
            // In a wall at your height, but with an `up`: a spot on a ledge above you (a ledge's face is solid there):
            // it lands on what is under its raised point instead.
            vec3_t        high{at.x, at.y, feet.z + sp.up + 32.f};
            const trace_t hi = SV_Move(high, zero, zero, down, MOVE_NOMONSTERS, p);
            if (sp.up > 0.f && !hi.startsolid && !hi.allsolid && hi.fraction < 1.f)
            {
                at.z = hi.endpos[2];
            }
            else
            {
                note(va("line %d: \"%s\" placed in a wall (fwd %.0f, left %.0f)", sp.line, sp.what.cStr(), sp.fwd, sp.left));
                at.z = feet.z + sp.up;
            }
        }
        else
        {
            at.z = (tr.fraction < 1.f ? tr.endpos[2] : feet.z) + sp.up;
        }
        const float faceYaw = sp.hasYaw ? yaw + sp.yaw : glm::degrees(glm::atan(feet.y - at.y, feet.x - at.x));
        edict_t*    e       = nullptr;
        if (sp.armed)
        {
            e = box3d::spawnClass(sp.what.cStr(),
                                  at + glm::vec3{0.f, 0.f, 25.f},
                                  glm::vec3{0.f, faceYaw, 0.f},
                                  nullptr,
                                  "weapon",
                                  sp.code,
                                  false,
                                  0.f,
                                  "weapon2",
                                  sp.code2);
            if (e)
            {
                (void)agarmor::giveFor(p, NUM_FOR_EDICT(e), 0, 0); // (the same scene every time: not the skill's armour roll)
            }
        }
        else if (sp.entry >= 0)
        {
            // As a map makes it (asMap): a Grunt the armed one the settings make, as in a game and as before toolsync
            // (the waterdrips scene's armed grunts: vr_saveload_test); the armed entries and `spawnarmed` their own.
            e = toolgun::spawnEntryAt(p, sp.entry, at, faceYaw, false, true);
        }
        else
        {
            const float lift = !ZA_STRNCMP(sp.what.cStr(), "monster_", 8) ? 25.f : 1.f;
            e = box3d::spawnClass(sp.what.cStr(), at + glm::vec3{0.f, 0.f, lift}, glm::vec3{0.f, faceYaw, 0.f});
        }
        if (!e)
        {
            note(va("line %d: \"%s\" not made (not available here?)", sp.line, sp.what.cStr()));
            continue;
        }
        // An armed humanoid wears the toolgun's Armed Humanoid armour when the scene sets one (`cvar
        // vr_toolgun_armed_armor 2`); otherwise its own roll, as a map gives it. (Its spawn names it monster_army and
        // the like: what was asked for says it is armed.)
        const char* asked = sp.armed ? sp.what.cStr() : sp.entry >= 0 ? toolgun::spawnableClass(sp.entry) : "";
        if (vr_toolgun_armed_armor.value != 0.f && !ZA_STRNCMP(asked, "monster_vr_", 11))
        {
            Con_DPrintf("vr_scenario: line %d: the toolgun's armour on edict %d\n", sp.line, NUM_FOR_EDICT(e));
            toolgun::armArmedSpawn(p, e);
        }
        made++;
        state.placed.pushBack(Placed{NUM_FOR_EDICT(e), sp.line, e->v.classname, geom::vec(e->v.origin)});
        Con_DPrintf("vr_scenario: line %d: \"%s\" (edict %d) at %.0f %.0f %.0f\n",
                    sp.line,
                    sp.what.cStr(),
                    NUM_FOR_EDICT(e),
                    e->v.origin[0],
                    e->v.origin[1],
                    e->v.origin[2]);
    }

    placeBots(p, feet, fwd, left);

    // The scene's commands next, in order, ahead of what the console buffer still holds: added at its end they waited
    // behind a test script's "vr_scenario X;wait9000;quit" and never ran (nav_lift_down's reach test: no verdict).
    za::String cmds;
    for (const za::String& c : s.cmds)
    {
        cmds += c;
        cmds += "\n";
    }
    if (!cmds.empty())
    {
        Cbuf_InsertText(cmds.cStr());
    }

    state.hint      = !s.hint.empty() ? s.hint : !state.lastHint.empty() ? state.lastHint : s.title;
    state.hintUntil = realtime + static_cast<double>(vr_scenario_hint_time.value);
    showHint(state.hint.cStr(), vr_scenario_hint_time.value, true);
    Con_Printf("SCNPLACED|%s|%d of %d spawned|%d given|%d problems|hands: main %.0f, off %.0f|facing yaw %.0f\n",
               s.id.cStr(),
               made,
               static_cast<int>(s.spawns.size()),
               static_cast<int>(s.gives.size()),
               static_cast<int>(state.notes.size()),
               p->v.weapon,
               weapon2 >= 0 ? progs::fieldFloat(p, weapon2) : -1.f,
               yaw);
    if (s.mp != Mp::None)
    {
        Con_Printf("SCNMP|%s|%s|%d slots|deathmatch %.0f coop %.0f|%d of %d bots %s\n",
                   s.id.cStr(),
                   s.mp == Mp::Dm ? "dm" : "coop",
                   svs.maxclients,
                   deathmatch.value,
                   coop.value,
                   static_cast<int>(state.bots.size()),
                   static_cast<int>(s.bots.size()),
                   s.botMode == BotMode::Passive ? "passive" : "active");
    }
}

void runNext()
{
    if (state.queue.empty())
    {
        state.runAll = false;
        end();
        Con_Printf("SCNRUNSUM|%d run|%d failed|%d skipped\n", state.runAllCount, state.runAllFailed, state.runAllSkipped);
        if (state.runAllQuit)
        {
            Cbuf_AddText("toggleconsole\nquit\n");
        }
        return;
    }
    state.requested      = state.queue.front();
    const za::String& id = state.requested;
    state.queue.erase(state.queue.begin());
    state.runAllFrames = 0;
    state.runAllCount++;
    if (!launch(id.cStr(), ""))
    {
        if (state.startNotInstalled)
        {
            state.runAllSkipped++;
            Con_Printf("SCNRUN|%s|SKIP|%s\n", id.cStr(), state.error.cStr());
        }
        else
        {
            state.runAllFailed++;
            Con_Printf("SCNRUN|%s|FAIL|%s\n", id.cStr(), state.error.cStr());
        }
        runNext();
    }
}

// Every scenario file's id, sorted.
void allIds(za::Vector<za::String>& out)
{
    out.clear();
    files::forEachEntry(dirPath().cStr(),
                        [&](const char* name, bool isDir)
    {
        const za::SizeT n = ZA_STRLEN(name);
        if (!isDir && n > 4 && !q_strcasecmp(name + n - 4, ".txt"))
        {
            out.pushBack(za::String{za::StringView{name, n - 4}});
        }
    });
    for (za::SizeT i = 1; i < out.size(); i++) // (a few dozen: an insertion sort)
    {
        for (za::SizeT j = i; j > 0 && ZA_STRCMP(out[j - 1].cStr(), out[j].cStr()) > 0; j--)
        {
            za::genericSwap(out[j - 1], out[j]);
        }
    }
}

// vr_scenario validate: every file read and checked, and every checklist tag's file there.
void validate(CheckView checkView)
{
    za::Vector<za::String> ids;
    allIds(ids);
    int      bad = 0, notHere = 0;
    Scenario s;
    // From a running game first, as the checklist's Test button reads a file (previewed: a campaign mounted ends the
    // game): each spawn line's classname known there too, whichever campaign's it is.
    if (gameRunning())
    {
        int badLive = 0;
        for (const za::String& id : ids)
        {
            (void)read(id.cStr(), s, true);
            if (s.badNames > 0)
            {
                badLive++;
                printErrors(id.cStr());
            }
        }
        bad += badLive;
        Con_Printf("SCNLIVE|%d files|%d with unknown classnames in a running game\n", static_cast<int>(ids.size()), badLive);
    }
    for (const za::String& id : ids)
    {
        if (read(id.cStr(), s))
        {
            Con_Printf("SCNOK|%s|%s|%d spawns|%d gives|%d cvars|%d cmds\n",
                       id.cStr(),
                       s.map.cStr(),
                       static_cast<int>(s.spawns.size()),
                       static_cast<int>(s.gives.size()),
                       static_cast<int>(s.cvars.size()),
                       static_cast<int>(s.cmds.size()));
        }
        else if (onlyNotInstalled(s))
        {
            notHere++;
            for (const za::String& e : state.errors)
            {
                Con_Printf("SCNSKIP|%s|%s\n", id.cStr(), e.cStr());
            }
        }
        else
        {
            bad++;
            printErrors(id.cStr());
        }
    }
    Validation ui;
    if (checkView)
        ui = checkView(findEntry, [](const char* id) { return files::isFile(filePath(id).cStr()); });
    else
        Con_Printf("vr_scenario: dedicated validation skips tool selection and checklist tags.\n");
    Con_Printf("SCNSUM|%d files|%d with errors|%d not installed|%d checklist tags|%d missing\n",
               static_cast<int>(ids.size()),
               bad + ui.bad,
               notHere,
               ui.tags,
               ui.missing);
}

// vr_scenario where: where you stand and face (a start line), how far the walls are, the nearest water.
void where()
{
    const progs::ServerVm vm;
    edict_t*              p = progs::loopbackPlayer(0);
    if (!p)
    {
        Con_Printf("vr_scenario where: no game running\n");
        return;
    }
    const float yaw = p->v.v_angle[YAW];
    Con_Printf("SCNWHERE|start %.0f %.0f %.0f %.0f|map %s\n", p->v.origin[0], p->v.origin[1], p->v.origin[2], yaw, sv.name);
    const char* names[4] = {"ahead", "left", "behind", "right"};
    for (int k = 0; k < 4; k++)
    {
        const float   a = glm::radians(yaw + 90.f * static_cast<float>(k));
        vec3_t        zero{0.f, 0.f, 0.f};
        vec3_t        from{p->v.origin[0], p->v.origin[1], p->v.origin[2]};
        vec3_t        to{from[0] + glm::cos(a) * 4096.f, from[1] + glm::sin(a) * 4096.f, from[2]};
        const trace_t tr = SV_Move(from, zero, zero, to, MOVE_NOMONSTERS, p);
        Con_Printf("SCNWHERE|%s %.0f\n", names[k], tr.fraction * 4096.f);
    }
    float     best = 1e9f;
    glm::vec3 water{0.f};
    // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
    for (float dx = -1536.f; dx <= 1536.f; dx += 32.f)
    {
        // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
        for (float dy = -1536.f; dy <= 1536.f; dy += 32.f)
        {
            // NOLINTNEXTLINE(bugprone-float-loop-counter,clang-analyzer-security.FloatLoopCounter): exact: k/16 start and step, no drift
            for (float dz = -128.f; dz <= 32.f; dz += 16.f)
            {
                vec3_t      q{p->v.origin[0] + dx, p->v.origin[1] + dy, p->v.origin[2] + dz};
                const int   c = SV_PointContents(q);
                const float d = dx * dx + dy * dy + dz * dz;
                if (worldtrace::isLiquid(c) && d < best)
                {
                    best  = d;
                    water = geom::vec(q);
                }
            }
        }
    }
    if (best < 1e9f)
    {
        // Its surface (up from there) and its extent at that height, along x and y (16-unit steps).
        vec3_t    q{water.x, water.y, water.z};
        const int kind = SV_PointContents(q);
        while (q[2] < water.z + 512.f && SV_PointContents(q) == kind)
        {
            q[2] += 1.f;
        }
        const float surface = q[2] - 1.f;
        float       ext[4]{};
        for (int k = 0; k < 4; k++)
        {
            vec3_t      r{water.x, water.y, surface - 4.f};
            const int   axis = k / 2;
            const float step = k % 2 ? 16.f : -16.f;
            while (glm::abs(r[axis] - (axis ? water.y : water.x)) < 4096.f && SV_PointContents(r) == kind)
            {
                r[axis] += step;
            }
            ext[k] = r[axis] - step;
        }
        // Its depth in the middle of that extent (the floor under it).
        vec3_t        zero{0.f, 0.f, 0.f};
        vec3_t        mid{(ext[0] + ext[1]) * 0.5f, (ext[2] + ext[3]) * 0.5f, surface - 1.f};
        vec3_t        deep{mid[0], mid[1], surface - 1024.f};
        const trace_t tr = SV_Move(mid, zero, zero, deep, MOVE_NOMONSTERS, p);
        Con_Printf(
            "SCNWHERE|liquid %d nearest at %.0f %.0f %.0f (%.0f away), surface z %.0f, x %.0f..%.0f, y %.0f..%.0f, "
            "%.0f deep in its middle\n",
            kind,
            water.x,
            water.y,
            water.z,
            glm::sqrt(best),
            surface,
            ext[0],
            ext[1],
            ext[2],
            ext[3],
            surface - tr.endpos[2]);
    }
}

} // namespace

static bool launch(const char* id, const char* hint)
{
    Scenario s;
    state.startNotInstalled = false;
    if (!read(id, s))
    {
        state.error             = state.errors.empty() ? za::String{"errors"} : state.errors.front();
        state.startNotInstalled = onlyNotInstalled(s);
        if (state.runAll && state.startNotInstalled)
        {
            return false; // (runNext says SCNRUN SKIP with the reason)
        }
        if (state.startNotInstalled) // (an add-on to install, said in plain words: no fault of the file's)
        {
            for (const za::String& e : state.errors)
            {
                Con_Printf("Test %s not started: %s\n", id, plainError(e));
            }
            return false;
        }
        printErrors(id);
        Con_Printf("vr_scenario: %s not started: %s\n", id, state.error.cStr());
        return false;
    }
    end(); // (the one before: its settings back first)
    state.error.clear();
    state.run      = ZA_MOVE(s);
    state.lastHint = hint ? hint : "";
    state.before.takeAll(); // (every setting as the scene starts: restoreLeaks)
    for (const Setting& c : state.run.cvars)
    {
        cvar_t* var = settingByName(c.name.cStr()); // (a tuning constant's stand-in sets it live; none in a release build)
        if (!var)
        {
            continue;
        }
        state.saved.take(var); // (its first value kept: the one before the scenario)
        Cvar_SetQuick(var, c.value.cStr());
    }
    state.status.id    = state.run.id.cStr();
    state.status.phase = Loading;
    state.reloaded     = false;
    state.phaseSince   = realtime;
    Con_Printf("vr_scenario: %s: loading %s\n", id, state.run.map.cStr());
    // An mp scene: reserve a slot per local player and bot, set while no server runs (`vr_scenario slots`: as maxplayers does,
    // but no `listen 1`: nothing opened on the network; the bots are in-process). The slots before come back with the
    // next single-player scene, or once no game runs.
    // FrikBot brings a coop game's bots back on the next map (their slots in scratch1, QC BotInit): a scene starts with
    // only its own (a bot coming back into a slot a scene's bot took respawned it at the map's start).
    if (cvar_t* const saved = Cvar_FindVar("scratch1"); saved && saved->value != 0.f)
    {
        Cvar_SetQuick(saved, "0");
    }
    int slots = state.slotsBefore;
    if (state.run.mp != Mp::None)
    {
        const host_local_t* local = Host_LocalClient();
        const int           seats = local ? local->seatsPlaying() : 1;
        slots                     = za::max(mpSlots, seats + static_cast<int>(state.run.bots.size()));
    }
    if (slots > 0 && slots != svs.maxclients)
    {
        if (state.run.mp != Mp::None && state.slotsBefore == 0)
        {
            state.slotsBefore = svs.maxclients;
        }
        else if (state.run.mp == Mp::None)
        {
            state.slotsBefore = 0;
        }
        Cbuf_InsertText(va("disconnect\nvr_scenario slots %d\nmap %s\n", slots, Cmd_Quote(state.run.map.cStr())));
    }
    else
    {
        if (state.run.mp == Mp::None)
        {
            state.slotsBefore = 0;
        }
        Cbuf_InsertText(va("map %s\n", Cmd_Quote(state.run.map.cStr()))); // (next: before the rest of a script)
    }
    // The editor holds simulation time even across map changes. Close it
    // before the next automated map starts, leaving interactive runs alone.
    if (state.runAll && state.runAllCount > 1)
        Cbuf_InsertText("vr_waveeditor_close\n");
    if (!state.runAll)
    {
        localEvents::testRun(state.run.id.cStr()); // (named in the voice notes that follow)
    }
    return true;
}

static bool startLocal(const char* id, const char* text, const char* hint)
{
    if (!text)
        return launch(id, hint);
    state.generatedId   = id;
    state.generatedText = text;
    return launch(id, hint);
}

static bool availableLocal(const char* id)
{
    Scenario s;
    return read(id, s, true);
}

static bool resetLocal()
{
    if (state.run.id.empty())
    {
        Con_Printf("vr_scenario reset: no test run yet\n");
        return false;
    }
    const za::String id   = state.run.id;
    const za::String hint = state.lastHint;
    return launch(id.cStr(), hint.cStr());
}

static void stopLocal()
{
    if (state.status.phase != Idle)
    {
        Con_Printf("vr_scenario: %s ended\n", state.run.id.cStr());
    }
    end();
}

void worldReset()
{
    if (state.status.phase == Loading)
    {
        state.reloaded = true; // (its own load)
        return;
    }
    if (state.status.phase == Active)
    {
        Con_Printf("vr_scenario: %s ended (another map or a load)\n", state.run.id.cStr());
        if (state.runAll)
        {
            state.interrupted = {state.run.id, za::String{"ended by another map or a load before its verdict"}};
        }
        end();
    }
}

namespace
{
// Ended with the server's world (vr_mem.hpp's resets), last: its settings put back run their change hooks, which find
// every other system's world forgotten.
mem::Reset serverWorldReset{"scenario", mem::ResetEvent::ServerWorld, mem::ResetPhase::Settings, &worldReset};
} // namespace

void endBeforeRun()
{
    if (state.status.phase == Active)
    {
        Con_Printf("vr_scenario: %s ended (a run starts: its settings put back before the run's)\n", state.run.id.cStr());
        if (state.runAll)
        {
            state.interrupted = {state.run.id,
                                 za::String{"ended by a new game started meanwhile (a map's button?) before its verdict"}};
        }
        // splitfix: the game's own rules the new game set since the scene set them (the splitscreen join screen's and
        // Multiplayer > New Game's deathmatch, coop, skill, queued before its `map`) are the new game's: kept, not put
        // back to their values from before the scene (his first splitscreen deathmatch after split_coop was a coop 0
        // deathmatch 0 game: one spawn, everyone telefragged). The scene's vr_ settings all go back as before.
        za::Vector<Setting> kept;
        const auto&         set = state.run.cvars;
        for (int i = 0; i < static_cast<int>(set.size()); i++)
        {
            const Setting& c     = set[i];
            bool           later = false; // (the file's own line after an implied one: the scene's value is the last)
            for (int j = i + 1; j < static_cast<int>(set.size()) && !later; j++)
            {
                later = !q_strcasecmp(set[j].name.cStr(), c.name.cStr());
            }
            const cvar_t* var = later ? nullptr : settingByName(c.name.cStr());
            if (var && q_strncasecmp(var->name, "vr_", 3) != 0 && ZA_STRCMP(var->string, c.value.cStr()) != 0)
            {
                kept.pushBack(Setting{c.name, za::String{var->string}});
            }
        }
        end();
        for (const Setting& k : kept)
        {
            if (cvar_t* var = settingByName(k.name.cStr()))
            {
                Cvar_SetQuick(var, k.value.cStr());
                Con_Printf("vr_scenario: %s %s kept (the new game's)\n", var->name, var->string);
            }
        }
    }
}

void dropSlots()
{
    state.slotsBefore = 0;
}

static void updateLocal(bool connected, bool signedOn, ShowHint showHint)
{
    if (state.status.phase == Loading)
    {
        if (realtime - state.phaseSince > 60.0 ||
            (state.reloaded && !sv.active && !connected && realtime - state.phaseSince > 5.0))
        {
            state.error = "the map didn't load";
            Con_Printf("vr_scenario: %s: %s\n", state.run.id.cStr(), state.error.cStr());
            end();
            if (state.runAll)
            {
                state.runAllFailed++;
                Con_Printf("SCNRUN|%s|FAIL|%s\n", state.requested.cStr(), state.error.cStr());
                runNext();
            }
            return;
        }
        if (state.reloaded && sv.active && signedOn && q_strcasecmp(sv.name, state.run.map.cStr()) != 0)
        {
            Con_Printf("vr_scenario: %s abandoned: %s loaded instead\n", state.run.id.cStr(), sv.name);
            end(); // (another map asked for meanwhile: the settings back)
            if (state.runAll)
            {
                // (A Host_Error in its map's load falls back to the start map: a failure, and runall goes on instead of
                // waiting for its timeout.)
                state.runAllFailed++;
                Con_Printf("SCNRUN|%s|FAIL|abandoned: %s loaded instead (a Host_Error in the load?)\n",
                           state.requested.cStr(),
                           sv.name);
                runNext();
            }
            return;
        }
        if (state.reloaded && sv.active && signedOn && !q_strcasecmp(sv.name, state.run.map.cStr()) && sv.qcvm.time >= 1.5)
        {
            state.status.phase = Active;
            state.phaseSince   = realtime;
            scenarioPlace(showHint);
        }
        return;
    }
    if (state.status.phase == Idle && state.slotsBefore > 0 && !sv.active && !connected)
    {
        svs.maxclients = state.slotsBefore; // (an mp scene's slots back once no game runs: a new game's own maxplayers after)
        state.slotsBefore = 0;
    }
    if (state.status.phase == Idle && state.runAll && !state.interrupted.id.empty())
    {
        // (the scene ended under it: a FAIL, never a wait for a verdict that can't come: beta7's 900 s timeout)
        state.runAllFailed++;
        Con_Printf("SCNRUN|%s|FAIL|%s\n", state.interrupted.id.cStr(), state.interrupted.why.cStr());
        state.interrupted = {};
        runNext();
        return;
    }
    if (state.status.phase != Active)
    {
        return;
    }
    keepBots();
    if (state.runAll && !state.skipWhy.empty())
    {
        state.runAllSkipped++;
        Con_Printf("SCNRUN|%s|SKIP|%s\n", state.requested.cStr(), state.skipWhy.cStr());
        runNext();
        return;
    }
    const double clock = sv.active ? sv.qcvm.time : -1.0; // (-1: no game)
    if (state.runAll)
    {
        state.runAllStill = clock == state.runAllClock ? state.runAllStill + 1 : 0;
        state.runAllClock = clock;
    }
    if (state.runAll && ++state.runAllFrames >= 30 &&
        (clock < 0.0 || clock - state.placedAt >= runAllHoldSeconds || state.runAllStill >= runAllStillFrames))
    {
        // The hands given a weapon still hold it (nothing let go of it: the grips stay unpressed throughout).
        bool held = true;
        if (sv.active)
        {
            const progs::ServerVm vm;
            edict_t*              p       = progs::loopbackPlayer(0);
            const int             weapon2 = progs::fields().weapon2;
            const float           now[2]  = {!p             ? -1.f
                                             : weapon2 >= 0 ? progs::fieldFloat(p, weapon2)
                                                            : -1.f,
                                             !p ? -1.f : p->v.weapon};
            held                          = state.givenWeapon[0] == now[0] || state.givenWeapon[0] < 0.f;
            held                          = held && (state.givenWeapon[1] == now[1] || state.givenWeapon[1] < 0.f);
            Con_Printf("SCNHANDS|%s|%s|after %.1f s|main given %.0f now %.0f|off given %.0f now %.0f\n",
                       state.run.id.cStr(),
                       held ? "HELD" : "LOST",
                       sv.qcvm.time - state.placedAt,
                       state.givenWeapon[1],
                       now[1],
                       state.givenWeapon[0],
                       now[0]);
            // Where the scene landed: the map, the player's spot (against its `start`), and the live monsters within
            // 1200 units (the audit of "the Test took me to the wrong place": a scene whose commands or spawns made
            // nothing near you, or a player that strayed from its start).
            if (p)
            {
                int near = 0;
                for (int n = 1; n < qcvm->num_edicts; n++)
                {
                    const edict_t* o = EDICT_NUM(n);
                    near += (!o->free && o != p && o->v.health > 0.f &&
                             !ZA_STRNCMP(PR_GetString(o->v.classname), "monster_", 8) &&
                             glm::distance(geom::vec(o->v.origin), geom::vec(p->v.origin)) < 1200.f)
                                ? 1
                                : 0;
                }
                const float strayed = state.run.hasStart
                                          ? glm::distance(geom::vec(p->v.origin),
                                                          glm::vec3{state.run.start[0], state.run.start[1], state.run.start[2]})
                                          : -1.f;
                Con_Printf("SCNAT|%s|map %s|at %.0f %.0f %.0f|%d monsters within 1200|%d spawn lines|start strayed %.0f\n",
                           state.run.id.cStr(),
                           sv.name,
                           p->v.origin[0],
                           p->v.origin[1],
                           p->v.origin[2],
                           near,
                           static_cast<int>(state.run.spawns.size()),
                           strayed);
                if (q_strcasecmp(sv.name, state.run.map.cStr()) != 0)
                {
                    note(va("landed on %s, not %s", sv.name, state.run.map.cStr()));
                }
                checkCounters(p);
            }
            // What the spawn lines placed is still there: the same entity, or (freed: it made another) something else
            // standing within 64 units of its spot.
            int there = 0;
            for (const Placed& pl : state.placed)
            {
                const edict_t* e  = pl.num < qcvm->num_edicts ? EDICT_NUM(pl.num) : nullptr;
                bool           ok = e && !e->free && e->v.classname == pl.classname;
                for (int n = 1; !ok && n < qcvm->num_edicts; n++)
                {
                    const edict_t* o = EDICT_NUM(n);
                    ok = !o->free && o != p && o->v.modelindex != 0.f && glm::distance(geom::vec(o->v.origin), pl.at) < 64.f;
                }
                there += ok ? 1 : 0;
                if (!ok)
                {
                    note(va("line %d: what it placed is gone after %.1f s", pl.line, sv.qcvm.time - state.placedAt));
                }
            }
            Con_Printf("SCNKEPT|%s|%d of %d placed still there\n",
                       state.run.id.cStr(),
                       there,
                       static_cast<int>(state.placed.size()));
            // Each bot still in the game; a passive one where it was put (it stood still) with its weapon in hand.
            for (const PlacedBot& pb : state.bots)
            {
                edict_t*    b       = pb.num < qcvm->num_edicts ? EDICT_NUM(pb.num) : nullptr;
                const bool  in      = b && !b->free && !ZA_STRCMP(PR_GetString(b->v.classname), "player");
                const float moved   = in ? glm::distance(geom::vec(b->v.origin), pb.at) : 0.f;
                const float hand    = !in            ? -1.f
                                      : pb.hand == 1 ? b->v.weapon
                                      : weapon2 >= 0 ? progs::fieldFloat(b, weapon2)
                                                     : -1.f;
                const bool  passive = state.run.botMode == BotMode::Passive;
                Con_Printf("SCNBOT|%s|line %d|%s|moved %.0f|weapon given %.0f now %.0f\n",
                           state.run.id.cStr(),
                           pb.line,
                           !in       ? "GONE"
                           : passive ? "passive"
                                     : "active",
                           moved,
                           pb.weapon,
                           hand);
                if (!in)
                {
                    note(va("line %d: the bot left the game", pb.line));
                }
                else if (passive && moved > 32.f)
                {
                    note(va("line %d: the passive bot moved %.0f units", pb.line, moved));
                }
                else if (passive && pb.weapon >= 0.f && hand != pb.weapon)
                {
                    note(va("line %d: the passive bot's weapon left its hand (%.0f, now %.0f)", pb.line, pb.weapon, hand));
                }
            }
        }
        if (!held)
        {
            state.notes.pushBack(za::String{"a given weapon left its hand"});
        }
        if (const int leaked = checkLeaks(false); leaked > 0)
        {
            state.notes.pushBack(za::String{va("left %d test setting(s) changed (SCNLEAK lines follow)", leaked)});
        }
        const bool ok = state.notes.empty() && sv.active; // (a QC error ends the server)
        state.runAllFailed += ok ? 0 : 1;
        Con_Printf("SCNRUN|%s|%s|%d problems%s%s\n",
                   state.requested.cStr(),
                   ok ? "OK" : "FAIL",
                   static_cast<int>(state.notes.size()),
                   ok ? "" : "|",
                   ok           ? ""
                   : !sv.active ? "the server stopped (a QC error?)"
                                : state.notes.front().cStr());
        runNext();
        return;
    }
    if (realtime < state.hintUntil)
        showHint(state.hint.cStr(), static_cast<float>(state.hintUntil - realtime), false);
}

static void commandLocal(CheckView checkView)
{
    const char* a = Cmd_Argc() >= 2 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(a, "reset"))
    {
        resetLocal();
    }
    else if (!q_strcasecmp(a, "stop"))
    {
        stopLocal();
    }
    else if (!q_strcasecmp(a, "hint"))
    {
        state.hintUntil = realtime + static_cast<double>(vr_scenario_hint_time.value);
        Con_Printf("vr_scenario: %s\n", state.hint.cStr());
    }
    else if (!q_strcasecmp(a, "list"))
    {
        za::Vector<za::String> ids;
        allIds(ids);
        Scenario s;
        for (const za::String& id : ids)
        {
            const bool ok = read(id.cStr(), s);
            Con_Printf("SCNLIST|%s|%s|%s\n", id.cStr(), ok ? "ok" : "errors", s.title.cStr());
        }
    }
    else if (!q_strcasecmp(a, "validate"))
    {
        validate(checkView);
    }
    else if (!q_strcasecmp(a, "runall"))
    {
        // vr_scenario runall [quit] [<id>...]: every file (or those), the game quit after the last (headless tests).
        state.runAllQuit = Cmd_Argc() >= 3 && !q_strcasecmp(Cmd_Argv(2), "quit");
        state.queue.clear();
        for (int k = state.runAllQuit ? 3 : 2; k < Cmd_Argc(); k++)
        {
            state.queue.pushBack(za::String{Cmd_Argv(k)});
        }
        if (state.queue.empty())
        {
            allIds(state.queue);
        }
        state.runAll      = true;
        state.interrupted = {};
        state.runAllCount = state.runAllFailed = state.runAllSkipped = 0;
        runNext();
    }
    else if (!q_strcasecmp(a, "where"))
    {
        where();
    }
    else if (!q_strcasecmp(a, "slots"))
    {
        // (an mp scene's: the client slots while no server runs, the network left as it is)
        if (sv.active || Cmd_Argc() < 3)
        {
            Con_Printf("vr_scenario slots <n>: only while no game runs (now %d)\n", svs.maxclients);
            return;
        }
        svs.maxclients = za::clamp(Q_atoi(Cmd_Argv(2)), 1, svs.maxclientslimit);
    }
    else if (a[0] && a[0] != '?')
    {
        launch(a, Cmd_Argc() >= 3 ? Cmd_Argv(2) : "");
    }
    else
    {
        Con_Printf(
            "vr_scenario <id> [hint] | reset | stop | hint | list | validate | runall | where | slots <n>: a test "
            "scene (quakevr/scenarios/<id>.txt) run, the last run again, ended (its settings put back), its hint "
            "shown again; the files listed, checked (SCNOK/SCNERR/SCNSUM), each run in turn (SCNRUN); where you "
            "stand (a start line, the walls, the nearest liquid); an mp scene's client slots (no game running). "
            "Now: %s\n",
            state.status.phase == Idle ? "none" : state.run.id.cStr());
    }
}

#include "vr_spillway.inc"

void registerRunner()
{
    if (!isDedicated)
        Cmd_AddCommand("vr_spill", spillwayCommand);
    install({&state.status, &state.saved, startLocal, availableLocal, resetLocal, stopLocal, commandLocal, updateLocal});
    if (isDedicated)
        Cmd_AddCommand("vr_scenario", [] { commandLocal(nullptr); });
}
} // namespace qvr::scenario
