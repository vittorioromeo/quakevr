// vr_gatepictures.cpp -- see vr_gatepictures.hpp.

#include "vr_gatepictures.hpp"

#include "vr_api_content.h"
#include "vr_api_fs.h"
#include "vr_diskcache.hpp"
#include "vr_files.hpp"
#include "vr_gatepicture.hpp"
#include "vr_platform.h"
#include "vr_device.hpp"
#include "vr_serverrules.hpp"
#include "vr_svstatus.hpp"
#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_relight.hpp"

#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "sys.h"

#include <stdio.h>

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr::gatepictures
{
namespace
{

constexpr double pollSeconds = 0.25;

struct Job
{
    void*      process = nullptr;
    za::String progressPath;
    za::SizeT  read     = 0; // the progress file's characters taken
    double     began    = 0.0;
    double     nextPoll = 0.0;
    int        made = 0, kept = 0, failed = 0;
    bool       done = false; // its last line came
    char       status[160]{};
};
mem::Device<Job> job;

void say(const char* text)
{
    q_strlcpy(job.status, text, sizeof(job.status));
    Con_Printf("Hub pictures: %s\n", text);
}

// A line of the copy's progress file (vr_prepare.hpp).
void take(const char* line)
{
    char folder[32], how[32];
    int  i = 0, n = 0;
    if (sscanf(line, "step pictures %d %d %31s", &i, &n, folder) == 3)
    {
        say(va("%d of %d: %s", i, n, gatepicture::choiceTitle(gatepicture::choiceNamed(folder))));
    }
    else if (sscanf(line, "picture %31s %31s", folder, how) == 2)
    {
        const int choice = gatepicture::choiceNamed(folder);
        if (!ZA_STRCMP(how, "made"))
        {
            job.made++;
            gatepicture::refresh(choice);
        }
        else if (!ZA_STRCMP(how, "kept"))
        {
            job.kept++;
        }
        else
        {
            job.failed++;
            Con_Printf("Hub pictures: %s's could not be made (its first map didn't load, or has no start to take it from)\n",
                       gatepicture::choiceTitle(choice));
        }
    }
    else if (!ZA_STRCMP(line, "done"))
    {
        job.done = true;
    }
}

void readProgress()
{
    za::String text;
    if (!files::readText(job.progressPath.cStr(), text))
    {
        return;
    }
    while (job.read < text.size())
    {
        const char* at  = text.cStr() + job.read;
        const char* end = ZA_STRCHR(at, '\n');
        if (!end)
        {
            return; // (a line not finished yet)
        }
        take(za::String{at, static_cast<za::SizeT>(end - at)}.cStr());
        job.read += static_cast<za::SizeT>(end - at) + 1;
    }
}

void start(const char* mode, const char* folder)
{
    Job fresh;
    fresh.progressPath = diskcache::root() + "/gate_pictures.txt";
    files::remove(fresh.progressPath.cStr());

    // The + commands first (the engine keeps only the command line's first 256 characters for them), then Setup's
    // switches (GamePreparation.cs), then where this game's files are.
    za::Vector<za::String>
        args{"+vr_backend", "mock", "+vr_relit_maps", vr_relit_maps.string, "+vr_relight_use", vr_relight_use.string};
    const char* cacheDir = Cvar_VariableString("vr_cache_dir");
    if (cacheDir[0])
    {
        args.emplaceBack("+vr_cache_dir");
        args.emplaceBack(cacheDir);
    }
    args.emplaceBack("-prepare");
    args.pushBack(fresh.progressPath);
    args.emplaceBack("-preparepictures");
    args.pushBack(za::String{"only,"} + mode + (folder[0] ? "," : "") + folder);
    for (const char* flag :
         {"-evalcopy", "-noconfigwrite", "-noautoexec", "-nosound", "-nomapindex", "-noaddons", "-window", "-width", "640", "-height", "360"})
    {
        args.emplaceBack(flag);
    }
    bool baseDir = false;
    for (int i = 1; i < com_argc; i++)
    {
        const bool base = !q_strcasecmp(com_argv[i], "-basedir");
        if ((base || !q_strcasecmp(com_argv[i], "-game")) && i + 1 < com_argc)
        {
            baseDir = baseDir || base;
            args.emplaceBack(com_argv[i]);
            args.emplaceBack(com_argv[++i]);
        }
        else if (!q_strcasecmp(com_argv[i], "-nosteam") || !q_strcasecmp(com_argv[i], "-nogog") ||
                 !q_strcasecmp(com_argv[i], "-noepic"))
        {
            args.emplaceBack(com_argv[i]); // (where the campaigns are looked for)
        }
    }
    if (!baseDir)
    {
        args.emplaceBack("-basedir");
        args.emplaceBack(com_basedirs[com_numbasedirs - 1]);
    }
    za::Vector<const char*> argv;
    for (const za::String& a : args)
    {
        argv.pushBack(a.cStr());
    }
    argv.pushBack(nullptr);
    // No window, no network, no dialog.
    const char* const env[] = {"QVR_TEST_HIDDEN=1", "QVR_TEST_BACKGROUND=1", "QVR_NO_ERROR_DIALOG=1", nullptr};
    plat::Spawn       s;
    s.args        = argv.data(); // (s.exe nullptr: this executable)
    s.env         = env;
    s.belowNormal = true;
    s.noActivate  = true;
    s.endWithUs   = true;
    char why[96];
    fresh.process = plat::spawn(s, why, sizeof(why));
    if (!fresh.process)
    {
        say(va("can't start the second copy of the game: %s", why));
        return;
    }
    fresh.began            = Sys_DoubleTime();
    static_cast<Job&>(job) = ZA_MOVE(fresh);
    say("starting");
    Con_Printf(
        "A second copy of the game, hidden, loads the campaigns' first maps and takes their pictures. Play on (it "
        "may stutter meanwhile): your game, saves and settings are not touched. vr_gate_pictures cancel stops it.\n");
}

void stop()
{
    plat::spawnStop(job.process);
    job.process = nullptr;
}

void command_f()
{
    const char* arg = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    if (!q_strcasecmp(arg, "cancel"))
    {
        if (!job.process)
        {
            Con_Printf("vr_gate_pictures: nothing to cancel\n");
            return;
        }
        stop();
        readProgress();
        say(va("cancelled; %d made before that stay", job.made));
        return;
    }
    if (job.process)
    {
        Con_Printf("vr_gate_pictures: under way already (%s); vr_gate_pictures cancel stops it\n", job.status);
        return;
    }
    if (!gatepicture::possible() || !VR_ChildProcesses())
    {
        say("none on this device: the arch keeps its shimmer here");
        return;
    }
    const svstatus::Status server = svstatus::local();
    if (serverrules::remote() || (server.active && !server.singlePlayer()))
    {
        say("not in multiplayer: leave the game first");
        return;
    }
    const bool missing = !q_strcasecmp(arg, "missing");
    const int  one     = arg[0] && !missing ? gatepicture::choiceNamed(arg) : -1;
    if (arg[0] && !missing && !gatepicture::choiceOffered(one))
    {
        Con_Printf("vr_gate_pictures [missing | cancel | <campaign>]: no campaign \"%s\" installed. Installed:", arg);
        for (int c = gatepicture::choiceAfter(-1); c >= 0; c = gatepicture::choiceAfter(c))
        {
            Con_Printf(" %s", gatepicture::choiceName(c));
        }
        Con_Printf("\n");
        return;
    }
    start(missing ? "missing" : "all", one >= 0 ? gatepicture::choiceName(one) : "");
}

} // namespace

void init()
{
    Cmd_AddCommand("vr_gate_pictures", command_f);
}

void frame()
{
    if (!job.process || Sys_DoubleTime() < job.nextPoll)
    {
        return;
    }
    job.nextPoll       = Sys_DoubleTime() + pollSeconds;
    int        code    = 0;
    const bool running = plat::spawnRunning(job.process, code);
    readProgress(); // (after the look at the process: its last lines are there by then)
    if (running)
    {
        return;
    }
    job.process = nullptr;
    if (job.done)
    {
        say(va("%d made, %d kept, %d not made, in %.1f s", job.made, job.kept, job.failed, Sys_DoubleTime() - job.began));
    }
    else
    {
        say(va("the second copy of the game stopped early (exit code %d); %d made before that stay", code, job.made));
    }
}

void shutdown()
{
    if (job.process)
    {
        stop();
    }
}

const char* statusLine()
{
    return job.status[0] ? job.status : "The pictures the hub's arch shows of the campaigns.";
}

} // namespace qvr::gatepictures
