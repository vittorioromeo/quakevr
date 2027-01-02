// vr_startup.cpp -- where the start-up and each map's load spend their time: marks at the end of each stage
// (VR_TimeMark), printed by vr_startup_times; and vr_walltime, the wall clock for test runs (docs/vr-port/TESTING.md).
// Stages: the engine's Host_Init calls, the first frame (the configs, the autoexec), the VR backend's start, the
// first frame drawn; a map's load from its command (map, changelevel, restart, load: VR_TimeLoadCommand), else from
// SV_SpawnServer (or the client's server info), to its first frame drawn. A load that ends while a benchmark records
// (vr_bench_begin) goes into its JSON too (bench::loadDone: the stages, the work, the frames to the signon).

#include "vr_process.hpp"
#include "vr_load_events.hpp"
#include "vr_local_sink.hpp"
#include "vr_crtheap.h"
#include "vr_diskcache.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "cvars/vr_cvars_misc_b.hpp"
#include "console.h"
#include "host.h"
#include "vr_files.hpp"
#include "vr_startlog.hpp"
#include "vr_testkit.hpp"
#include "vr_tracy.h"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Chrono/Time.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"

#include "vr_platform.h" // (includes10: no <windows.h>)

#include <stdlib.h>

namespace qvr::timing
{
namespace
{
seat::LocalSink<View> progress;
}
void attach(const View& hooks)
{
    progress.attach(hooks);
}
const View* view()
{
    return progress.get();
}
} // namespace qvr::timing

namespace
{
using qvr::timing::Mark;
using qvr::timing::Work;

// The time the app was paused (VR_AppPoll: Android's pause, the headset asleep or taken off; vr_debug_app_pause) inside a
// group: no stage's work. Each wait is taken out of the stage it ended in and shown on a line of its own under it
// (pausedLine), and left out of the totals (warmload: a warm e1m1 load's "first frame drawn" was 4.2 s on an unworn
// Quest 3 against 0.7 s cold: the runtime's sleep, and the test harness's wake-up 8 s after the launch, not the load).
struct Paused
{
    double totalMs   = 0.0; // taken out of the stages so far
    double pendingMs = 0.0; // not yet: the next stage that ends at or after pendingAt takes it
    double pendingAt = 0.0; // Sys_DoubleTime of the last resume
};
constexpr const char* pausedLine = "  (the app paused in it, not counted)";

struct Group
{
    za::String       title;
    za::Vector<Mark> marks;
    Paused           paused;
    double           start    = 0.0; // Sys_DoubleTime
    double           last     = 0.0;
    double           nestedMs = 0.0; // map loads inside it (a start-up whose autoexec loads a map)
    za::Vector<Work> sums;           // VR_TimeAdd: kinds of work, across the stages
    bool             open = false;
    za::String       what;               // a load's: its command and spawn ("map e1m2: e1m2", "client")
    int              frames       = 0;   // a load's frames ended before it signed on
    double           lastFrameEnd = 0.0; // the last of them's end
};

// A load's command (VR_TimeLoadCommand) until its spawn opens the load: its start, its stages so far (the map package,
// the campaign, the old server shut down), its name. Dropped at the frame's end when no load opened (a refused map).
struct Command
{
    double           start = -1.0;
    double           last  = 0.0;
    za::String       what;
    za::Vector<Mark> marks;
    Paused           paused;
};
// The app's pause as SDL's polls see it (VR_AppPoll), vr_debug_app_pause's armed one, and vr_startup_times_check's
// check of the next load (the test of the pause's lines).
struct AppPause
{
    bool   background = false; // SDL's "entered the background" returned, its "foreground" not yet
    double longest    = 0.0;   // s: the longest poll since (the one that waited for the resume)
    double debugMs    = 0.0;   // vr_debug_app_pause: the next VR_AppPollBegin waits this long, as if paused
    bool   checkArmed = false; // vr_startup_times_check: the next load's lines checked at its end
    double checkMs    = 0.0;   // ... and the pause it must show (vr_debug_app_pause's, armed after it)
};
struct Timings
{
    double                 processStart = -1.0; // Sys_DoubleTime of the process's creation
    double                 lastWall     = -1.0; // vr_walltime's previous call
    double                 lastCpu      = 0.0;
    Group                  startup;
    Group                  load;
    za::Vector<za::String> loads; // every load's one-line summary
    Command                command;
    AppPause               appPause; // seat-shared: the process's one event pump and its loads
    // The quit (VR_TimeQuitBegin .. VR_TimeQuitEnd): its stages, printed as each is done and kept for the next
    // session's vr_startup_times (quitPath: the previous session's, read at VR_TimeInit).
    Group      quit;
    za::String lastQuit; // the previous session's quit, as printed
};
qvr::mem::Process<Timings> timings;

// The quit's bound (VR_QuitBound). Its thread is made at the start and sleeps: at the quit a new one might not begin,
// for the loader lock that the quit itself waits for.
struct QuitBound
{
    za::Atomic<int> ms{0}; // 0: no such quit
#ifdef __ANDROID__
    za::Atomic<const char*> stage{"nothing"}; // last completed stage for logcat (a literal)
#endif
};
constinit qvr::mem::Process<QuitBound> quitBound;

za::String quitPath()
{
    return za::String{com_gamedir} + "/cache/quit_times.txt";
}

double sinceProcess(double t)
{
    return t - timings.processStart;
}

Group* current()
{
    return timings.load.open ? &timings.load : timings.startup.open ? &timings.startup : nullptr;
}

// A stage ended at `now`: its time since the last, less a pause that ended in it (then on a line of its own).
void addStage(za::Vector<Mark>& marks, double& last, Paused& p, const char* stage, double now)
{
    const double ms     = (now - last) * 1000.0;
    double       paused = 0.0;
    if (p.pendingMs > 0.0 && p.pendingAt <= now)
    {
        paused      = za::min(p.pendingMs, ms); // (never more than the stage's own time)
        p.pendingMs = 0.0;
        p.totalMs += paused;
    }
    marks.pushBack({stage, ms - paused, sinceProcess(now)});
    if (paused > 0.0)
    {
        marks.pushBack({pausedLine, paused, sinceProcess(now)});
    }
    last = now;
}

void mark(Group& g, const char* stage, double now)
{
    addStage(g.marks, g.last, g.paused, stage, now);
}

void print(const Group& g)
{
    Con_Printf("%s\n", g.title.cStr());
    for (const Mark& m : g.marks)
    {
        Con_Printf("  %-40s %8.1f ms  (at %.3f s)\n", m.name.cStr(), m.ms, m.at);
    }
    if (!g.sums.empty())
    {
        Con_Printf("  work across the stages (the lines indented under a line are part of it):\n");
        for (const Work& w : g.sums)
        {
            Con_Printf("    %-50s %8.1f ms  (%d)\n", w.what.cStr(), w.ms, w.count);
        }
    }
    if (!g.marks.empty())
    {
        const double total = (g.last - g.start) * 1000.0 - g.paused.totalMs;
        const char* more = g.paused.totalMs > 0.0 ? va("; the app paused %.1f ms more, not counted", g.paused.totalMs) : "";
        if (g.nestedMs > 0.0)
        {
            Con_Printf("  %-40s %8.1f ms  (of which the map load %.1f%s)\n", "total", total, g.nestedMs, more);
        }
        else
        {
            Con_Printf("  %-40s %8.1f ms%s%s%s\n", "total", total, *more ? "  (" : "", *more ? more + 2 : "", *more ? ")" : "");
        }
    }
}

void times_f()
{
    print(timings.startup);
    if (!timings.load.marks.empty())
    {
        print(timings.load);
    }
    for (const za::String& s : timings.loads)
    {
        Con_Printf("%s\n", s.cStr());
    }
    if (!timings.lastQuit.empty())
    {
        Con_Printf("%s", timings.lastQuit.cStr());
    }
}

// vr_walltime [label]: seconds since the process started and since the last vr_walltime (the wall clock, whatever the
// game's clock does: vr_fixed_frames, vr_mock_fast).
void walltime_f()
{
    const double now = Sys_DoubleTime();
    const double cpu = qvr::plat::processCpuSeconds(); // the process's CPU time (all its threads): what a frame cap's waiting costs
    Con_Printf("vr_walltime %s: %.3f s since start, %.3f s since the last (cpu %.3f s)\n",
               Cmd_Argc() > 1 ? Cmd_Args() : "",
               sinceProcess(now),
               timings.lastWall < 0.0 ? 0.0 : now - timings.lastWall,
               timings.lastWall < 0.0 ? 0.0 : cpu - timings.lastCpu);
    timings.lastWall = now;
    timings.lastCpu  = cpu;
}

// The start-up trace's summary: the group's four costliest kinds of work (VR_TimeAdd), a line.
za::String workLine(const Group& g)
{
    za::Vector<const Work*> top;
    for (const Work& w : g.sums)
    {
        top.pushBack(&w);
    }
    za::insertionSort(top.begin(), top.end(), [](const Work* a, const Work* b) { return a->ms > b->ms; });
    za::String line;
    for (za::SizeT i = 0; i < top.size() && i < 4; i++)
    {
        const char* what = top[i]->what.cStr();
        while (*what == ' ')
        {
            what++;
        }
        line += va("%s%s %.0f ms (%d)", i ? ", " : "", what, top[i]->ms, top[i]->count);
    }
    return line;
}

// The app was paused `seconds` (VR_AppPoll, VR_AppPollBegin): the stage it ended in leaves it out (addStage).
void appPaused(double seconds, const char* why)
{
    const double ms = seconds * 1000.0;
    Paused*      p  = timings.command.start >= 0.0 ? &timings.command.paused
                      : timings.load.open          ? &timings.load.paused
                      : timings.startup.open       ? &timings.startup.paused
                                                   : nullptr;
    if (p)
    {
        p->pendingMs += ms;
        p->pendingAt = Sys_DoubleTime();
    }
    Con_SafePrintf("VR: the app was paused %.0f ms (%s)%s\n",
                   ms,
                   why,
                   p ? ": not counted in the load's or the start-up's times (vr_startup_times)" : "");
}

[[nodiscard]] bool near(double a, double b, double tolerance)
{
    return a - b < tolerance && b - a < tolerance;
}

// vr_startup_times_check (armed): the load that just ended (`ms`: its time as reported): its lines add up to its wall
// time with the pauses on their own lines, none negative, the time leaves the pauses out, and an armed
// vr_debug_app_pause shows as the pause (its wait, up to 250 ms more: the sleep's granularity). A verdict line.
void checkLoad(double ms)
{
    if (!timings.appPause.checkArmed)
    {
        return;
    }
    timings.appPause.checkArmed = false;
    constexpr const char* name  = "vr_startup_times_check";
    qvr::testkit::Tally   tally;
    auto                  check = [&](bool ok, const char* what)
    {
        Con_Printf("%s: %s: %s\n", name, ok ? "PASS" : "FAIL", what);
        tally.check(ok);
    };
    double stages = 0.0, pausedMs = 0.0;
    bool   negative = false;
    for (const Mark& m : timings.load.marks)
    {
        (m.name == pausedLine ? pausedMs : stages) += m.ms;
        negative = negative || m.ms < 0.0;
    }
    const double wall = (timings.load.last - timings.load.start) * 1000.0;
    check(near(stages + pausedMs, wall, 0.01),
          va("the lines add up to the wall time (%.3f + %.3f paused = %.3f ms)", stages, pausedMs, wall));
    check(near(pausedMs, timings.load.paused.totalMs, 0.001), va("the pause lines are its total (%.3f ms)", pausedMs));
    check(near(ms, wall - pausedMs, 0.001), va("the load's time leaves the pause out (%.1f ms)", ms));
    check(!negative, "no line negative");
    if (timings.appPause.checkMs > 0.0)
    {
        check(pausedMs >= timings.appPause.checkMs - 0.5 && pausedMs <= timings.appPause.checkMs + 250.0,
              va("the armed pause shown (%.0f ms armed, %.1f ms shown)", timings.appPause.checkMs, pausedMs));
    }
    tally.verdict(name);
}

// vr_debug_app_pause [ms]: the next event poll waits this long (default 2000), as Android's pause would (the headset
// asleep): the load's or start-up's lines then show it apart. A test aid (Debug > Profiling and Memory).
void debugAppPause_f()
{
    const double ms = Cmd_Argc() > 1 ? za::max(1.0, za::min(30000.0, static_cast<double>(Q_atof(Cmd_Argv(1))))) : 2000.0;
    timings.appPause.debugMs = ms;
    timings.appPause.checkMs = timings.appPause.checkArmed ? ms : timings.appPause.checkMs;
    Con_Printf("vr_debug_app_pause: the next event poll waits %.0f ms, as if the app were paused\n", ms);
}

// vr_startup_times_check: the next load's lines checked at its end (checkLoad); then vr_debug_app_pause for its pause.
void startupTimesCheck_f()
{
    timings.appPause.checkArmed = true;
    timings.appPause.checkMs    = 0.0;
    Con_Printf("vr_startup_times_check: armed: the next map load's lines are checked at its end\n");
}

} // namespace

extern "C" void VR_AppPollBegin()
{
    if (timings.appPause.debugMs <= 0.0)
    {
        return;
    }
    const double ms          = timings.appPause.debugMs;
    timings.appPause.debugMs = 0.0;
    const double t0          = Sys_DoubleTime();
    Sys_Sleep(static_cast<unsigned long>(ms));
    appPaused(Sys_DoubleTime() - t0, "vr_debug_app_pause: as if Android paused it");
}

extern "C" void VR_AppPoll(double seconds, int what)
{
    if (what == 1) // (SDL_APP_DIDENTERBACKGROUND: the next polls block until the resume)
    {
        timings.appPause.background = true;
        timings.appPause.longest    = 0.0;
        return;
    }
    if (!timings.appPause.background)
    {
        return;
    }
    timings.appPause.longest = za::max(timings.appPause.longest, seconds);
    if (what == 2) // (SDL_APP_DIDENTERFOREGROUND: resumed; the longest poll since was the wait)
    {
        timings.appPause.background = false;
        if (timings.appPause.longest > 0.001)
        {
            appPaused(timings.appPause.longest, "Android: the headset asleep or taken off");
        }
        timings.appPause.longest = 0.0;
    }
}

extern "C" void VR_TimeStart()
{
    const double now     = Sys_DoubleTime();
    timings.processStart = now;
    // The time before main (the loader, the DLLs, the C runtime): the process's creation time on the same clock.
    if (const double before = qvr::plat::processAgeSeconds(); before > 0.0 && before < 60.0)
    {
        timings.processStart = now - before;
    }
    timings.startup       = Group{};
    timings.startup.title = "vr_startup_times: start-up, process start to the first frame drawn";
    timings.startup.start = timings.processStart;
    timings.startup.last  = timings.processStart;
    timings.startup.open  = true;
    mark(timings.startup, "before main (loader, DLLs, C runtime)", now);
    VR_FileCacheEnable(1);
    qvr::startlog::start(timings.processStart); // the start-up trace (vr_startlog.cpp)
}

namespace
{
void quitWatch(); // below
}

extern "C" void VR_TimeInit()
{
    qvr::startlog::init();
    Cmd_AddCommand("vr_startup_times", times_f);
    Cmd_AddCommand("vr_walltime", walltime_f);
    Cmd_AddCommand("vr_debug_app_pause", debugAppPause_f);
    Cmd_AddCommand("vr_startup_times_check", startupTimesCheck_f);
    (void)qvr::files::readText(quitPath().cStr(), timings.lastQuit); // (none: no line)
    if (!isDedicated)
    {
        za::Thread{[] { quitWatch(); }}.detach();
    }
}

// quit (Host_Quit_f), or Host_Shutdown for any other way out: the quit's timing starts (once).
extern "C" void VR_TimeQuitBegin()
{
    qvr::startlog::quit();
    if (timings.quit.open)
    {
        return;
    }
    timings.quit = Group{};
    timings.quit.title = "vr_startup_times: the last session's quit, from the command to the log's close (then the process's exit)";
    timings.quit.start = timings.quit.last = Sys_DoubleTime();
    timings.quit.open                      = true;
}

extern "C" void VR_TimeQuitMark(const char* stage)
{
    if (timings.quit.open)
    {
        mark(timings.quit, stage, Sys_DoubleTime());
        // (as it goes: the log of a quit that never ends shows the last stage done; never a redraw)
        Con_SafePrintf("quit: %-40s %8.1f ms\n", stage, timings.quit.marks.back().ms);
        LOG_Flush();
#ifdef __ANDROID__
        quitBound.stage.storeRelease(stage);
        // (logcat as it goes: a quit that never ends, e.g. the activity's destroy, shows the last stage done)
        VR_AndroidLog(va("quit: %s done\n", stage));
#endif
    }
}

// Host_Shutdown's end (the log still open): the quit's total printed, its stages kept for the next session (a temporary
// file of this copy's own, then renamed: parallel test runs share the folder). Not after an error (its shutdown is not a quit).
extern "C" void VR_TimeQuitEnd(int error)
{
    if (!timings.quit.open)
    {
        return;
    }
    timings.quit.open = false;
    za::String text   = timings.quit.title + "\n";
    for (const Mark& m : timings.quit.marks)
    {
        text += va("  %-40s %8.1f ms\n", m.name.cStr(), m.ms);
    }
    text += va("  %-40s %8.1f ms\n", "total", (timings.quit.last - timings.quit.start) * 1000.0);
    Con_Printf("quit: %-40s %8.1f ms\n", "total", (timings.quit.last - timings.quit.start) * 1000.0);
    if (error)
    {
        return;
    }
    qvr::files::createDirectories((za::String{com_gamedir} + "/cache").cStr());
    const za::String path = quitPath(),
                     tmp  = path + va(".%u.tmp", static_cast<unsigned>(Sys_DoubleTime() * 1e6) & 0xffffffu);
    if (qvr::files::writeText(tmp.cStr(), text))
    {
        qvr::files::rename(tmp.cStr(), path.cStr());
    }
}

extern "C" int VR_QuitBounded()
{
    return quitBound.ms.loadAcquire() != 0;
}

// Host_Shutdown, the config and the save written. A compile, the driver, the loader lock or Windows' kernel can hold
// the rest up (quithang: 45 s), the Quest's sound too: past `ms` the process ends where it is.
extern "C" void VR_QuitBound(int ms)
{
#ifdef _WIN32
    // Allow VTune to finalize the captured stacks during process detach. A
    // five-second timeout truncates the collection even after a normal quit.
    if (qvr::vr_bench_profiler.value && getenv("INTEL_LIBITTNOTIFY64"))
        ms = 30000;
#endif
    quitBound.ms.storeRelease(ms);
    quitBound.ms.notifyAll();
}

namespace
{
void quitWatch()
{
    quitBound.ms.waitUntilAcquire([](int ms) { return ms != 0; });
    const int ms = quitBound.ms.loadAcquire();
    za::ThisThread::sleepFor(za::milliseconds(ms));
    // The main thread flushes each stage. It can already be in CRT teardown here:
    // even printing to stdout can fault, and the game's own log lock may be held.
#ifdef __ANDROID__
    char text[256];
    q_snprintf(text,
               sizeof(text),
               "quit: held up after the stage \"%s\": the process ends now (%d ms), its files are written\n",
               quitBound.stage.loadAcquire(),
               ms);
    VR_AndroidLog(text);
#endif
    qvr::plat::endProcess(0);
}
} // namespace

// On the main thread, in such a quit.
extern "C" void VR_QuitNow(const char* why)
{
    Con_SafePrintf("quit: %s: the process ends here, its files are written\n", why);
    VR_TimeQuitMark("video: not closed");
    VR_TimeQuitEnd(0);
    LOG_Close();
    qvr::plat::endProcess(0);
}

extern "C" int VR_PreferFastCores()
{
    if (COM_CheckParm("-nocpupreference"))
    {
        return 0;
    }
    qvr::plat::aheadOfWorkers();
    return qvr::plat::preferFastCores();
}

extern "C" void VR_ThreadsNormalPriority()
{
    qvr::plat::threadsNormalPriority();
}

extern "C" void VR_TimeMark(const char* stage)
{
    if (const auto* view = qvr::timing::view())
        view->mark(stage);
    qvr::startlog::mark(stage, Sys_DoubleTime());
    if (timings.command.start >= 0.0)
    {
        addStage(timings.command.marks, timings.command.last, timings.command.paused, stage, Sys_DoubleTime());
        return;
    }
    if (Group* g = current())
    {
        mark(*g, stage, Sys_DoubleTime());
    }
}

extern "C" void VR_TimeAdd(const char* what, double seconds)
{
    if (const auto* view = qvr::timing::view())
        view->work(what, seconds);
    Group* const g = current();
    if (!g)
    {
        return;
    }
    for (Work& w : g->sums)
    {
        if (w.what == what)
        {
            w.ms += seconds * 1000.0;
            w.count++;
            return;
        }
    }
    g->sums.pushBack({what, seconds * 1000.0, 1});
}

extern "C" void VR_TimeLoadBegin(const char* what)
{
    if (timings.load.open && !ZA_STRCMP(what, "client"))
    {
        return; // (a server's load, then its own client's: one load; a server's load always starts anew)
    }
    const double now = Sys_DoubleTime();
    if (timings.startup.open)
    {
        mark(timings.startup,
             "(until the map load)",
             timings.command.start >= 0.0 ? timings.command.start : now); // (its command: the load's)
    }
    timings.load       = Group{};
    timings.load.what  = what;
    timings.load.title = za::String("vr_startup_times: the last map load (") + what + "), to its first frame drawn";
    timings.load.start = timings.load.last = now;
    if (timings.command.start >= 0.0)
    {
        // From the command: its stages before the spawn, then the rest of it to here.
        timings.load.what   = timings.command.what + ": " + what;
        timings.load.title  = za::String("vr_startup_times: the last map load (") + timings.load.what +
                              "), from the command to its first "
                              "frame drawn";
        timings.load.start  = timings.command.start;
        timings.load.marks  = static_cast<za::Vector<Mark>&&>(timings.command.marks);
        timings.load.last   = timings.command.last;
        timings.load.paused = timings.command.paused;
        mark(timings.load, "command: the rest, to the spawn", now);
        timings.command = Command{};
    }
    timings.load.open = true;
    if (const auto* view = qvr::timing::view())
        view->begin(timings.load.start); // (a command's load: already begun at the command; kept)
    qvr::startlog::loadBegin(timings.load.what.cStr(), now);
    VR_FileCacheEnable(1);
    VR_CrtHeapLoadHold(1, static_cast<long>(qvr::vr_heap_load_hold.value));
}

extern "C" void VR_TimeLoadCommand(const char* what)
{
    qvr::diskcache::setInPlay(false); // a load from here: the cache's misses aren't "in play" (vr_diskcache.cpp)
    timings.command       = Command{};
    timings.command.start = timings.command.last = Sys_DoubleTime();
    timings.command.what                         = what;
    if (const auto* view = qvr::timing::view())
    {
        view->begin(timings.command.start);
        view->command(what);
    }
}

extern "C" void VR_TimeFrameEnd(int signedOn, int idle, int signon)
{
    const auto*  view = qvr::timing::view();
    const double now  = Sys_DoubleTime();
    qvr::startlog::frameEnd();
    if (timings.command.start >= 0.0)
    {
        timings.command = Command{}; // (a command that loaded nothing: refused, or a map not found)
        if (view)
            view->stopProfiler();
        if (view && !timings.load.open)
        {
            view->end();
        }
    }
    if (timings.load.open && idle)
    {
        timings.load.open = false; // a load that failed (Host_Error): not timed; the file lookups ask the file system again
        if (view)
            view->end();
        qvr::startlog::loadEnd(now, true, "");
        if (view)
            view->stopProfiler();
        timings.load.marks.clear();
        timings.load.sums.clear();
        if (timings.startup.open) // (its pauses: still none of the start-up's stages)
        {
            timings.startup.paused.pendingMs += timings.load.paused.totalMs + timings.load.paused.pendingMs;
            timings.startup.paused.pendingAt = now;
        }
        VR_FileCacheEnable(timings.startup.open ? 1 : 0);
        VR_CrtHeapLoadHold(0, 0);
    }
    if (timings.load.open && !signedOn && !idle)
    {
        timings.load.frames++;
        timings.load.lastFrameEnd = now;
        qvr::startlog::loadFrame(timings.load.frames, signon); // (the heartbeat: a load stuck before its signon)
    }
    else if (timings.load.open && signedOn)
    {
        // The frames before the signon (the load's own and the handshake's) apart from the first one drawn (its
        // shaders' and textures' first use; and a frame cap's wait before it).
        if (timings.load.frames > 0 && timings.load.lastFrameEnd > timings.load.last)
        {
            mark(timings.load,
                 va("frames to the signon (%d), the rest of them", timings.load.frames),
                 timings.load.lastFrameEnd);
        }
        mark(timings.load, "first frame drawn", now);
        timings.load.open = false;
        QVR_TRACY_SCOPE(loadEndZone, "load end"); // (deeppc2: was the first frame's unzoned 8.5 ms, the heap's purge)
        if (view)
            view->end();
        qvr::startlog::loadEnd(now, false, workLine(timings.load).cStr());
        if (view)
        {
            view->stopProfiler();
            view->finishPrefetch();
        }
        VR_FileCacheEnable(0);
        VR_CrtHeapLoadHold(0, 0); // (nothing now: VR_SignonPrewarm let it go; a load without signon 3's prewarm here)
        const double ms = (timings.load.last - timings.load.start) * 1000.0 -
                          timings.load.paused.totalMs; // (the pauses: no stage's)
        const za::String more = timings.load.paused.totalMs > 0.0
                                    ? za::String{va("; the app paused %.1f ms more, not counted", timings.load.paused.totalMs)}
                                    : za::String{};
        timings.loads.pushBack(va("vr_startup_times: load %d: %.1f ms (%s)%s",
                                  static_cast<int>(timings.loads.size()) + 1,
                                  ms,
                                  timings.load.title.cStr() + timings.load.title.find('('),
                                  more.cStr()));
        checkLoad(ms);
        if (view)
            view->report(timings.load.what.cStr(), ms, timings.load.frames, timings.load.marks, timings.load.sums);
        if (timings.startup.open)
        {
            timings.startup.nestedMs += ms;
            timings.startup.paused.totalMs += timings.load.paused.totalMs; // (inside its "map load (below)": out of its total too)
            timings.startup.last = now;
            timings.startup.marks.pushBack({"map load (below)", ms, sinceProcess(now)});
        }
        if (developer.value)
        {
            print(timings.load);
        }
    }
    if (timings.startup.open && !timings.load.open)
    {
        QVR_TRACY_SCOPE(startupEndZone, "startup end");
        mark(timings.startup, "first frame drawn", now);
        timings.startup.open = false;
        qvr::startlog::startupEnd(now,
                                  (workLine(timings.startup) +
                                   (timings.startup.nestedMs > 0.0 ? " | the map load's: " + workLine(timings.load)
                                                                   : za::String{}))
                                      .cStr());
        VR_FileCacheEnable(0);
        if (developer.value)
        {
            print(timings.startup);
        }
    }
}
