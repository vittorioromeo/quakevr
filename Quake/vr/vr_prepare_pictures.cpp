// vr_prepare_pictures.cpp -- see vr_prepare_pictures.hpp.

#include "vr_prepare_pictures.hpp"

#include "vr_api_content.h"
#include "vr_api_host.h"
#include "vr_device.hpp"
#include "vr_main.hpp" // (worldGeneration)
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_relight.hpp"

#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include <stdio.h>
#include "bspfile.h"
#include "cvar.h"
#include "sys.h"

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"

namespace qvr::prepare::pictures
{
namespace
{

constexpr double pictureTimeout = 120.0; // the map's load, then its picture taken, packed and written: passed over then
constexpr double downSeconds    = 2.0;   // no server for this long: the map failed to load
constexpr double campaignClock = 1000.0; // realtime at each campaign's start: this, times its number from 1 (Arena Mode: 101)

enum class Step
{
    Off,
    Next, // the next campaign made the active one, its first map's command given
    Wait, // the map in play, then its picture
};

struct Walk
{
    Step step                = Step::Off;
    void (*say)(const char*) = nullptr;
    za::Vector<int> choices; // campaigns, and Arena Mode (VR_HUB_ARENA)
    za::SizeT       at         = 0;
    int             generation = 0;    // the world before this campaign's
    double          began      = 0.0;  // the whole run's
    double          since      = 0.0;  // this campaign's
    double          downSince  = -1.0; // no server
    int             made = 0, kept = 0, failed = 0;
};
mem::Device<Walk> walk;

// Every saved setting at its default (the run writes no config), and the test runs' fixed clock.
void pinSettings()
{
    for (cvar_t* var = Cvar_FindVarAfter("", CVAR_ARCHIVE); var; var = Cvar_FindVarAfter(var->name, CVAR_ARCHIVE))
    {
        if (var != &vr_relit_maps && var != &vr_relight_use)
        {
            Cvar_SetQuick(var, var->default_string);
        }
    }
    Cvar_Set("vr_fixed_frames", "1");
    Cvar_Set("vr_particle_seed", "1");
    Cvar_Set("developer", "0"); // (AD's start then has a place of its own, for its makers)
    Cvar_Set("vr_tips", "0");   // (one shown here would be marked seen)
}

// Whether a map's file is a whole one, by its header: the engine ends the process (Sys_Error) over one that isn't, and
// with it the campaigns still to come.
bool mapIsWhole(const char* map)
{
    FILE*     file   = nullptr;
    const int length = COM_FOpenFile(va("maps/%s.bsp", map), &file, nullptr);
    if (!file)
    {
        return false;
    }
    dheader_t  header{};
    const bool read = fread(&header, sizeof(header), 1, file) == 1;
    fclose(file);
    const int version = LittleLong(header.version);
    if (!read || (version != BSPVERSION && version != BSP2VERSION_2PSB && version != BSP2VERSION_BSP2 &&
                  version != BSPVERSION_QUAKE64))
    {
        return false;
    }
    for (const lump_t& lump : header.lumps)
    {
        const int at = LittleLong(lump.fileofs), size = LittleLong(lump.filelen);
        if (at < 0 || size < 0 || at > length || size > length - at)
        {
            return false;
        }
    }
    return true;
}

void concluded(const char* how, int& count)
{
    walk.say(va("picture %s %s %.1f", gatepicture::choiceName(walk.choices[walk.at]), how, Sys_DoubleTime() - walk.since));
    count++;
    walk.at++;
    walk.step = Step::Next;
}

void next()
{
    const int choice   = walk.choices[walk.at];
    const int campaign = gatepicture::choiceCampaign(choice);
    walk.since         = Sys_DoubleTime();
    walk.downSince     = -1.0;
    walk.say(va("step pictures %d %d %s",
                static_cast<int>(walk.at) + 1,
                static_cast<int>(walk.choices.size()),
                gatepicture::choiceName(choice)));
    if (VR_ActiveCampaign() != campaign && !VR_SelectCampaignNoMapNative(campaign)) // (AD, Dwell, Quoth: experimental)
    {
        concluded("failed", walk.failed);
        return;
    }
    if (!mapIsWhole(gatepicture::firstMap(choice)))
    {
        concluded("failed", walk.failed);
        return;
    }
    // ("start" is the hub's choice's among the campaigns that share their folders: VR_CanLoadCampaignMap)
    Cvar_SetValueQuick(&vr_activestartpaknameidx, static_cast<float>(choice));
    Host_ClockTo(campaignClock * (choice + 1)); // (the same picture alone, or after others)
    walk.generation = worldGeneration();
    Cbuf_AddText(va("vr_bench_seed 1; maxplayers 1; deathmatch 0; coop 0; skill 1; map %s\n",
                    Cmd_Quote(gatepicture::firstMap(choice))));
    walk.step = Step::Wait;
}

void wait()
{
    const double now    = Sys_DoubleTime();
    const int    choice = walk.choices[walk.at];
    if (worldGeneration() != walk.generation && svstatus::local().onMap(gatepicture::firstMap(choice)) &&
        VR_ActiveCampaign() == gatepicture::choiceCampaign(choice))
    {
        switch (gatepicture::looked())
        {
            case gatepicture::Looked::Made:
                concluded("made", walk.made);
                return;
            case gatepicture::Looked::Kept:
                concluded("kept", walk.kept);
                return;
            case gatepicture::Looked::None:
                concluded("failed", walk.failed);
                return;
            case gatepicture::Looked::Pending:
                break;
        }
    }
    if (svstatus::local().active)
    {
        walk.downSince = -1.0;
    }
    else if (walk.downSince < 0.0)
    {
        walk.downSince = now;
    }
    if (now - walk.since > pictureTimeout || (walk.downSince >= 0.0 && now - walk.downSince > downSeconds))
    {
        concluded("failed", walk.failed);
    }
}

} // namespace

void begin(gatepicture::Taking taking, int only, void (*say)(const char*))
{
    static_cast<Walk&>(walk) = Walk{};
    walk.say                 = say;
    walk.began               = Sys_DoubleTime();
    walk.step                = Step::Next;
    gatepicture::setTaking(taking);
    pinSettings();
    if (gatepicture::possible())
    {
        for (int c = gatepicture::choiceAfter(-1); c >= 0; c = gatepicture::choiceAfter(c))
        {
            if (only < 0 || only == c)
            {
                walk.choices.pushBack(c);
            }
        }
    }
}

bool frame()
{
    if (walk.step == Step::Wait)
    {
        wait();
    }
    else if (walk.step == Step::Next && walk.at < walk.choices.size())
    {
        next();
    }
    else if (walk.step == Step::Next)
    {
        walk.say(va("result pictures made=%d kept=%d failed=%d %.1f",
                    walk.made,
                    walk.kept,
                    walk.failed,
                    Sys_DoubleTime() - walk.began));
        walk.step = Step::Off;
    }
    return walk.step != Step::Off;
}

} // namespace qvr::prepare::pictures
