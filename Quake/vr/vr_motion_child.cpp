// vr_motion_child.cpp -- a second copy of the game, run in the background for the review's Re-evaluate
// (vr_motion_review.cpp): this executable again, with the arguments given, below normal priority, without taking
// the focus (QVR_TEST_BACKGROUND) and without an error dialog (QVR_NO_ERROR_DIALOG). The process itself:
// vr_platform.h's spawn (bs3headers: <windows.h> only in vr_platform_win.cpp).

#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

#include "vr_platform.h"

namespace qvr::motion::child
{

namespace
{
// seat-shared: the review's background game process (one at a time)
void* process = nullptr;
// seat-shared: the review's background game process (one at a time)
int exitCode = 0;
} // namespace

bool start(const za::Vector<za::String>& args, za::String& error)
{
    if (process)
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
    // This process's environment and the two test switches (only the copy's).
    const char* const env[] = {"QVR_TEST_BACKGROUND=1", "QVR_NO_ERROR_DIALOG=1", nullptr};
    plat::Spawn       s;
    s.args        = argv.data(); // (s.exe nullptr: this executable)
    s.env         = env;
    s.belowNormal = true;
    s.noActivate  = true;
    char why[96];
    process = plat::spawn(s, why, sizeof(why));
    if (!process)
    {
        error = why;
        return false;
    }
    exitCode = 0;
    return true;
}

bool running()
{
    if (!process)
    {
        return false;
    }
    if (plat::spawnRunning(process, exitCode))
    {
        return true;
    }
    process = nullptr;
    return false;
}

int lastExitCode()
{
    return exitCode;
}

void stop()
{
    if (process)
    {
        plat::spawnStop(process);
        process  = nullptr;
        exitCode = 1;
    }
}

} // namespace qvr::motion::child
