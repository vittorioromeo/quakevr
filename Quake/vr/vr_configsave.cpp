// vr_configsave.cpp -- the config's and tunables.cfg's disk writes, at once or on a job (vr_configsave.hpp).

#include "vr_configsave.hpp"
#include <stdarg.h>
#include <stdio.h>
#include "q_defs.h"
#include "common.h"
#include "console.h"
#include "sys.h"
#include "host.h"
#include "cfgtext.h"
#include "vr_api_client.h"
#include "vr_jobs.hpp"
#include "vr_propose_defaults.hpp"
#include "Zancle/Container/Vector.hpp"

// The config's text in memory (cfgtext.h): one at a time (Host_WriteConfigurationToFile isn't re-entered).
struct cfgtext_s
{
    za::String text;
};

namespace qvr::configsave
{
namespace
{

cfgtext_s configText; // seat-shared: the one config the game writes

// A Save Default under way: its files gathered (saveSoon), then written on its job.
struct Saving
{
    bool               gathering{false}; // Host_WriteConfiguration's files queued, not written (saveSoon)
    za::Vector<File>   files;            // the job's while it runs
    jobs::Future<void> job;
    void (*done)(bool ok){nullptr};
    bool gatheredOk{true}; // Host_WriteConfiguration's own answer (-noconfigwrite, not loaded: false)
};
Saving saving; // seat-shared: the one config the game writes

// The disk's part (any thread: no console, no game state).
[[nodiscard]] Outcome perform(const File& f)
{
    if (f.remove)
    {
        if (Sys_FileType(f.path.cStr()) != FS_ENT_FILE)
        {
            return Outcome::Absent;
        }
        Sys_remove(f.path.cStr());
        return Outcome::Removed;
    }
    const za::String tmp = f.path + ".tmp";
    FILE* const      fp  = Sys_fopen(tmp.cStr(), "w"); // (text mode, as fprintf wrote it: the same bytes)
    if (!fp)
    {
        return Outcome::NotOpened;
    }
    // (each step taken whatever the one before said: the file closed even after a short write)
    const bool shortWrite = fwrite(f.text.data(), 1, f.text.size(), fp) != f.text.size();
    const bool failed     = ferror(fp) != 0;
    const bool notClosed  = fclose(fp) != 0;
    if (shortWrite || failed || notClosed || Sys_ReplaceFile(tmp.cStr(), f.path.cStr()) != 0)
    {
        Sys_remove(tmp.cStr());
        return Outcome::NotWritten;
    }
    return Outcome::Written;
}

// The save's job done: each file's report, then the save's (main thread).
void take()
{
    if (saving.job.valid())
    {
        saving.job.get();
    }
    bool ok = saving.gatheredOk;
    for (const File& f : saving.files)
    {
        ok = ok && succeeded(f.outcome);
        if (f.report)
        {
            f.report(f);
        }
    }
    saving.files.clear();
    if (auto* const done = saving.done)
    {
        saving.done = nullptr;
        done(ok);
    }
}

// The config's: "Wrote ironwail.cfg." (a link), or why not; the game folder's config tracked as written.
void reportConfig(const File& f)
{
    switch (f.outcome)
    {
        case Outcome::Written:
            if (f.count)
            {
                VR_ConfigWritten(f.path.cStr());
            }
            Con_SafePrintf("Wrote ");
            Con_LinkPrintf(f.path.cStr(), "%s", f.name.cStr());
            Con_SafePrintf(".\n");
            break;
        case Outcome::NotOpened:
            Con_Printf("Couldn't write %s.\n", f.name.cStr());
            break;
        default:
            Con_Printf(
                "\x02"
                "Couldn't write %s (the disk full?): the file was kept as it was\n",
                f.name.cStr());
            break;
    }
}

} // namespace

bool write(File f)
{
    if (saving.gathering)
    {
        saving.files.pushBack(ZA_MOVE(f));
        return true;
    }
    f.outcome = perform(f);
    if (f.report)
    {
        f.report(f);
    }
    return succeeded(f.outcome);
}

void saveSoon(void (*done)(bool ok))
{
    VR_ConfigSaveWait(1); // (a save under way, and a review file still to write, finished first)
    saving.gathering  = true;
    saving.gatheredOk = Host_WriteConfiguration() != 0; // (its files queued: write)
    saving.gathering  = false;
    saving.done       = done;
    if (saving.files.empty())
    {
        take(); // (nothing to write: -noconfigwrite, the config not loaded)
        return;
    }
    saving.job = jobs::async([]
    {
        for (File& f : saving.files)
        {
            f.outcome = perform(f);
        }
    });
}

void poll()
{
    if (saving.job.valid() && saving.job.ready())
    {
        take();
    }
}

void wait()
{
    if (saving.job.valid())
    {
        take();
    }
}

bool pending()
{
    return saving.job.valid();
}

} // namespace qvr::configsave

extern "C" void CfgText_Printf(cfgtext_t* t, const char* format, ...)
{
    char    line[512];
    va_list args;
    va_start(args, format);
    va_list again;
    va_copy(again, args);
    const int n = vsnprintf(line, sizeof(line), format, args);
    va_end(args);
    if (n > 0 && static_cast<za::SizeT>(n) < sizeof(line))
    {
        t->text.append(line, static_cast<za::SizeT>(n));
    }
    else if (n > 0) // (a long line: formatted again straight into the text)
    {
        const za::SizeT at = t->text.size();
        t->text.resize(at + static_cast<za::SizeT>(n));
        vsnprintf(t->text.data() + at, static_cast<za::SizeT>(n) + 1, format, again);
    }
    va_end(again);
}

extern "C" cfgtext_t* VR_CfgTextNew()
{
    qvr::configsave::configText.text.clear();
    return &qvr::configsave::configText;
}

extern "C" int VR_ConfigFileWrite(cfgtext_t* text, const char* name, const char* path, int mainconfig)
{
    using namespace qvr::configsave;
    File f;
    f.path   = path;
    f.name   = name;
    f.text   = ZA_MOVE(text->text);
    f.count  = mainconfig ? 1 : 0;
    f.report = reportConfig;
    return write(ZA_MOVE(f)) ? 1 : 0;
}

extern "C" void VR_ConfigSaveWait(int review)
{
    if (review)
    {
        qvr::proposedefaults::finish(); // (a review file still to write: vr_propose_defaults)
    }
    qvr::configsave::wait();
}
