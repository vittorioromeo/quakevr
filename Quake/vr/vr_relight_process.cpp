// vr_relight_process.cpp -- the in-game relighting's light processes (vr_relight.cpp): ericw-tools' light run with the
// arguments given, below normal priority, without a console window, its output (stdout and stderr) into a log file
// the relighting reads its progress from. Up to maxSlots at once (a batch's maps side by side), each in its slot. On
// Windows each is put in a job object that ends it when the game's process ends (a crash too), so that none outlives
// the game. The processes themselves: vr_platform.h's spawn (bs3headers: <windows.h> only in vr_platform_win.cpp).

#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include "vr_platform.h"

namespace qvr::relight::process
{

constexpr int maxSlots = 8; // (vr_relight.cpp's own copy: vr_relight_parallel's most)

namespace
{
// The light processes, a slot each (main thread).
void* process[maxSlots]{};
int   exitCode[maxSlots]{};

[[nodiscard]] bool validSlot(int slot)
{
    return slot >= 0 && slot < maxSlots;
}
} // namespace

bool start(int                           slot,
           const za::String&             exe,
           const za::Vector<za::String>& args,
           const za::String&             cwd,
           const za::String&             log,
           za::String&                   error)
{
    if (!validSlot(slot))
    {
        error = "no such slot";
        return false;
    }
    if (process[slot])
    {
        error = "already running";
        return false;
    }
    za::Vector<const char*> argv;
    for (const za::String& a : args)
    {
        argv.pushBack(a.cStr());
    }
    argv.pushBack(nullptr);
    plat::Spawn s;
    s.exe         = exe.cStr();
    s.args        = argv.data();
    s.cwd         = cwd.cStr(); // (elsewhere ignored: the paths given are absolute)
    s.log         = log.cStr();
    s.belowNormal = true;
    s.noWindow    = true;
    s.endWithUs   = true;
    char why[96];
    process[slot] = plat::spawn(s, why, sizeof(why));
    if (!process[slot])
    {
        error = why;
        return false;
    }
    exitCode[slot] = 0;
    return true;
}

bool running(int slot)
{
    if (!validSlot(slot) || !process[slot])
    {
        return false;
    }
    if (plat::spawnRunning(process[slot], exitCode[slot]))
    {
        return true;
    }
    process[slot] = nullptr;
    return false;
}

int lastExitCode(int slot)
{
    return validSlot(slot) ? exitCode[slot] : -1;
}

int processId(int slot)
{
    return validSlot(slot) && process[slot] ? plat::spawnId(process[slot]) : 0;
}

// Every slot's process ended (all told to end first, then each waited for: a batch's stop is as quick as one), and,
// with `closeJob`, the job object closed (the game is quitting).
void stopAll(bool closeJob)
{
    for (void* p : process)
    {
        if (p)
        {
            plat::spawnKill(p);
        }
    }
    for (int i = 0; i < maxSlots; i++)
    {
        if (process[i])
        {
            plat::spawnStop(process[i]);
            process[i]  = nullptr;
            exitCode[i] = 1;
        }
    }
    if (closeJob)
    {
        plat::spawnCloseJob();
    }
}

// The executable `name` on PATH ("light.exe"), or empty.
za::String onPath(const char* name)
{
    char found[1024];
    return plat::findOnPath(name, found, sizeof(found)) ? za::String{found} : za::String{};
}

} // namespace qvr::relight::process
