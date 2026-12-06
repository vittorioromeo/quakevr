// vr_servertick.cpp -- the server tick's order and the audit for a tick on a worker (svthread1; docs/vr-port/
// SERVER_THREAD.md, the kit's review/perf_1207/audit1a.md: stages S0 and S1).
//
// A listen server's tick (Host_ServerFrame: QuakeC, SV_Physics, Box3D) could run on a worker while the main thread
// draws the previous one, if nothing on either side touched the other's state while they overlap.
//
//   vr_server_thread 2         the threaded order on the main thread: the frame's last tick and the client's read of
//                              it after the screen (host.c), so the world is drawn a frame later (the head, the hands
//                              and what they hold still this frame's): his latency verdict before any thread is paid for.
//   vr_server_thread_check 1   notes, by the frame's phase and the caller's stack, the server's state touched from the
//                              main thread outside the tick (its VM made current, a trace, a link, the Box3D world's
//                              queries, the ragdolls the step publishes) and the main thread's state or services used
//                              inside the tick (the console, cvars, the command buffer, the zone, sounds, particles,
//                              decals, the hands' state, a seat switch). Only the phases a threaded tick overlaps
//                              (screen, particles) race for the first kind; every one of the second does.
//   vr_server_thread_check 2   the same, and every read or write of the client's `cl` inside the tick (Windows: its
//                              pages made inaccessible during the tick, each fault noted and stepped over).
//   vr_server_thread_report [races] [reset]   the sites found (console), the most frequent first.
//
// Off (both 0, the defaults) each check point tests one int (vr_servertick_checking).

#include "vr_servertick.hpp"
#include "q_types.h"
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "progs.h"
#include "server.h"
#include "client.h"
#include "vr_api_runtime.h"
#include "vr_api_fs.h"
#include "cvars/vr_cvars_misc_s.hpp"
#include "Zancle/Algorithm/StableSort.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Concurrency/AtomicMutex.hpp"
#include "Zancle/Concurrency/LockGuard.hpp"
#include <stdio.h>
#include "Zancle/Container/Array.hpp"

#include <stdint.h>
#include <string.h>

#ifdef _WIN32
    #include "q_windows.h"
#endif

extern "C" int vr_servertick_checking = 0; // vr_server_thread_check's value (vr_api_runtime.h's macros test it)

namespace qvr::servertick
{

namespace
{

enum class Kind : unsigned char
{
    ServerOutside, // the server's state from the main thread, outside the tick
    ServerWorker,  // the server's state from a pool worker, outside the tick (a job of the main thread's phase)
    MainInTick,    // a main-thread service or state from inside the tick
    ClientInTick,  // the client's `cl` inside the tick (check 2's page guard)
};

constexpr int maxSites  = 1024;
constexpr int maxPcs    = 8;
constexpr int tableSize = 4096; // (a power of two, over twice maxSites)

struct Site
{
    unsigned    key{0};
    Kind        kind{Kind::ServerOutside};
    const char* what{""};
    const char* phase{""};
    int         count{0};
    int         pcCount{0};
    void*       pcs[maxPcs]{};
    char        callers[256]{}; // (described at the first note where the stack can't be kept: not Windows)
};

struct State
{
    bool                      inTick{false};
    const char*               phase{"other"};
    za::Array<Site, maxSites> sites{};
    int                       siteCount{0};
    za::Array<int, tableSize> table{}; // site index + 1 by key (open addressing)
    int                       dropped{0};
    int                       ticks{0};
    int                       frames{0};
    int                       deferredFrames{0};
    za::Atomic<int>           offMain{0}; // the server's state from another thread outside the tick
    za::AtomicMutex           lock;       // (the sites: pool workers note too)
    za::Array<int, maxSites>  order{};    // (the report's)
};

State st; // seat-shared: the audit of the one server tick and the frame (not a seat's)

[[nodiscard]] bool racePhase(const char* phase)
{
    return !strcmp(phase, "screen") || !strcmp(phase, "particles");
}

[[nodiscard]] bool isRace(const Site& s)
{
    return (s.kind != Kind::ServerOutside && s.kind != Kind::ServerWorker) || racePhase(s.phase);
}

[[nodiscard]] unsigned keyOf(Kind kind, const char* what, const char* phase, void* const* pcs, int n)
{
    unsigned   h   = 2166136261u ^ (static_cast<unsigned>(kind) * 0x9e3779b9u);
    const auto mix = [&h](uintptr_t v) { h = (h ^ static_cast<unsigned>(v ^ (v >> 32))) * 16777619u; };
    mix(reinterpret_cast<uintptr_t>(what));
    mix(reinterpret_cast<uintptr_t>(phase));
    for (int i = 0; i < n; i++)
    {
        mix(reinterpret_cast<uintptr_t>(pcs[i]));
    }
    return h ? h : 1u;
}

// The site of (kind, what, the phase, the stack) counted once more; made on its first note. No allocation (check 2's
// fault handler notes too).
void noteStack(Kind kind, const char* what, void* const* pcs, int n, bool describeHere)
{
    za::LockGuard  lock{st.lock}; // (pool workers note too)
    const unsigned key = keyOf(kind, what, st.phase, pcs, n);
    for (unsigned probe = 0; probe < static_cast<unsigned>(tableSize); probe++)
    {
        int& slot = st.table[static_cast<za::SizeT>((key + probe) & (tableSize - 1))];
        if (slot == 0)
        {
            if (st.siteCount >= maxSites)
            {
                st.dropped++;
                return;
            }
            Site& s   = st.sites[static_cast<za::SizeT>(st.siteCount)];
            s         = Site{};
            s.key     = key;
            s.kind    = kind;
            s.what    = what;
            s.phase   = st.phase;
            s.count   = 1;
            s.pcCount = n < maxPcs ? n : maxPcs;
            for (int i = 0; i < s.pcCount; i++)
            {
                s.pcs[i] = pcs[i];
            }
            if (describeHere && !VR_DescribeCallers(s.callers, sizeof(s.callers), 3, 6))
            {
                q_strlcpy(s.callers, "(no stack)", sizeof(s.callers));
            }
            slot = ++st.siteCount;
            return;
        }
        Site& s = st.sites[static_cast<za::SizeT>(slot - 1)];
        if (s.key == key && s.kind == kind && s.what == what && s.phase == st.phase)
        {
            s.count++;
            return;
        }
    }
    st.dropped++;
}

void note(Kind kind, const char* what)
{
#ifdef _WIN32
    void*        pcs[maxPcs];
    const USHORT n = CaptureStackBackTrace(2, maxPcs, pcs, nullptr); // (above note and VR_ServerAccess / VR_MainAccess)
    noteStack(kind, what, pcs, n, false);
#else
    noteStack(kind, what, nullptr, 0, true);
#endif
}

#ifdef _WIN32
// Check 2: the current seat's `cl` (client_state_t) made inaccessible while the tick runs. A fault inside it on the
// main thread is noted (its stack from the faulting instruction on); any fault in its pages is stepped over (the pages
// opened for one instruction, then closed again: the trap flag's single step).
struct ClGuard
{
    bool      armed{false};
    uintptr_t lo{0}, hi{0};         // cl's bytes
    uintptr_t pageLo{0}, pageHi{0}; // the pages they span
    void*     handler{nullptr};
    int       faults{0};
};

ClGuard guard; // seat-shared: the tick's guard of the current seat's cl
thread_local bool stepping = false; // seat-shared: per thread, not per seat (this thread's fault stepped over: close the pages at its single step)

void protect(DWORD how)
{
    DWORD old = 0;
    VirtualProtect(reinterpret_cast<void*>(guard.pageLo), static_cast<SIZE_T>(guard.pageHi - guard.pageLo), how, &old);
}

LONG CALLBACK onFault(EXCEPTION_POINTERS* ep)
{
    const DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code == EXCEPTION_SINGLE_STEP && stepping)
    {
        stepping = false;
        if (guard.armed)
        {
            protect(PAGE_NOACCESS);
        }
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    if (code != EXCEPTION_ACCESS_VIOLATION || !guard.armed || ep->ExceptionRecord->NumberParameters < 2)
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    const uintptr_t at = static_cast<uintptr_t>(ep->ExceptionRecord->ExceptionInformation[1]);
    if (at < guard.pageLo || at >= guard.pageHi)
    {
        return EXCEPTION_CONTINUE_SEARCH;
    }
    if (at >= guard.lo && at < guard.hi && VR_OnMainThread())
    {
        guard.faults++;
        // The stack from the faulting instruction (its address + 1: described as a return address is, less one).
        void*        raw[24];
        const USHORT n = CaptureStackBackTrace(0, 24, raw, nullptr);
        void*        pcs[maxPcs];
        int          count = 0;
        pcs[count++]       = static_cast<char*>(ep->ExceptionRecord->ExceptionAddress) + 1;
        bool past          = false;
        for (USHORT i = 0; i < n && count < maxPcs; i++)
        {
            if (past)
            {
                pcs[count++] = raw[i];
            }
            past = past || raw[i] == ep->ExceptionRecord->ExceptionAddress;
        }
        noteStack(Kind::ClientInTick, ep->ExceptionRecord->ExceptionInformation[0] ? "cl written" : "cl read", pcs, count, false);
    }
    protect(PAGE_READWRITE);
    stepping = true;
    ep->ContextRecord->EFlags |= 0x100; // (the trap flag: one instruction, then EXCEPTION_SINGLE_STEP)
    return EXCEPTION_CONTINUE_EXECUTION;
}

void guardArm()
{
    if (guard.armed || vr_servertick_checking < 2 || !cl_seat)
    {
        return;
    }
    if (!guard.handler)
    {
        guard.handler = AddVectoredExceptionHandler(1, onFault);
    }
    SYSTEM_INFO si;
    GetSystemInfo(&si);
    const uintptr_t page = si.dwPageSize;
    guard.lo             = reinterpret_cast<uintptr_t>(&cl);
    guard.hi             = guard.lo + sizeof(cl);
    guard.pageLo         = guard.lo & ~(page - 1);
    guard.pageHi         = (guard.hi + page - 1) & ~(page - 1);
    guard.armed          = true;
    protect(PAGE_NOACCESS);
}

void guardDisarm()
{
    if (!guard.armed)
    {
        return;
    }
    guard.armed = false;
    protect(PAGE_READWRITE);
}

void guardRemove()
{
    guardDisarm();
    if (guard.handler)
    {
        RemoveVectoredExceptionHandler(guard.handler);
        guard.handler = nullptr;
    }
}
#else
void guardArm()
{
}
void guardDisarm()
{
}
void guardRemove()
{
}
#endif

void onCheck(cvar_t* var)
{
    vr_servertick_checking = static_cast<int>(var->value);
    st.inTick              = false;
    if (vr_servertick_checking < 2)
    {
        guardRemove();
    }
}

void reset()
{
    st.siteCount      = 0;
    st.dropped        = 0;
    st.ticks          = 0;
    st.frames         = 0;
    st.deferredFrames = 0;
    st.offMain.storeRelaxed(0);
    for (int& t : st.table)
    {
        t = 0;
    }
#ifdef _WIN32
    guard.faults = 0;
#endif
}

[[nodiscard]] const char* kindName(Kind k)
{
    return k == Kind::ServerOutside  ? "server state"
           : k == Kind::ServerWorker ? "server worker"
           : k == Kind::MainInTick   ? "main thread"
                                     : "client cl";
}

void report_f()
{
    bool racesOnly = false;
    for (int i = 1; i < Cmd_Argc(); i++)
    {
        if (!q_strcasecmp(Cmd_Argv(i), "reset"))
        {
            reset();
            Con_Printf("vr_server_thread_report: cleared\n");
            return;
        }
        racesOnly = racesOnly || !q_strcasecmp(Cmd_Argv(i), "races");
    }
    za::LockGuard lock{st.lock};
    char          path[MAX_OSPATH];
    q_snprintf(path, sizeof(path), "%s/svtick_report.txt", com_gamedir); // (the whole lines: the console wraps them)
    FILE*     file = fopen(path, "w");
    const int n    = st.siteCount;
    for (int i = 0; i < n; i++)
    {
        st.order[static_cast<za::SizeT>(i)] = i;
    }
    za::stableSort(st.order.begin(),
                   st.order.begin() + n,
                   [](int a, int b)
    {
        const Site& x = st.sites[static_cast<za::SizeT>(a)];
        const Site& y = st.sites[static_cast<za::SizeT>(b)];
        return isRace(x) != isRace(y) ? isRace(x) : x.count > y.count;
    });
    int raceSites = 0, raceCalls = 0, calls = 0;
    for (int i = 0; i < n; i++)
    {
        const Site& s = st.sites[static_cast<za::SizeT>(i)];
        calls += s.count;
        raceSites += isRace(s) ? 1 : 0;
        raceCalls += isRace(s) ? s.count : 0;
    }
    Con_Printf("vr_server_thread_report: %d frames (%d in the threaded order), %d ticks; %d sites (%d dropped), %d calls\n",
               st.frames,
               st.deferredFrames,
               st.ticks,
               n,
               st.dropped,
               calls);
    Con_Printf("vr_server_thread_report: RACE %d sites, %d calls; %d server accesses from other threads outside the tick\n",
               raceSites,
               raceCalls,
               st.offMain.loadRelaxed());
    for (int i = 0; i < n; i++)
    {
        Site& s = st.sites[static_cast<za::SizeT>(st.order[static_cast<za::SizeT>(i)])];
        if (racesOnly && !isRace(s))
        {
            continue;
        }
#ifdef _WIN32
        if (!s.callers[0] && !VR_DescribeAddresses(s.callers, sizeof(s.callers), s.pcs, s.pcCount))
        {
            q_strlcpy(s.callers, "(no stack)", sizeof(s.callers));
        }
#endif
        Con_Printf("svtick %s %-8d %-12s %-11s %s | %s\n",
                   isRace(s) ? "RACE" : "ok  ",
                   s.count,
                   kindName(s.kind),
                   s.phase,
                   s.what,
                   s.callers);
        if (file)
        {
            fprintf(file, "%s\t%d\t%s\t%s\t%s\t%s\n", isRace(s) ? "RACE" : "ok", s.count, kindName(s.kind), s.phase, s.what, s.callers);
        }
    }
    if (file)
    {
        fclose(file);
        Con_Printf("vr_server_thread_report: written to %s\n", path);
    }
    Con_Printf("vr_server_thread_report: end\n");
}

} // namespace

void registerCommands()
{
    Cvar_SetCallback(&vr_server_thread_check, onCheck);
    vr_servertick_checking = static_cast<int>(vr_server_thread_check.value);
    Cmd_AddCommand("vr_server_thread_report", report_f);
}

} // namespace qvr::servertick

using namespace qvr::servertick;

extern "C" void VR_ServerTickPhase(const char* phase)
{
    if (!strcmp(phase, "input"))
    {
        st.frames++;
        st.inTick = false; // (a Host_Error out of a tick never reached its end)
        guardDisarm();
    }
    st.phase = phase;
}

extern "C" void VR_ServerTickBegin(void)
{
    st.inTick = true;
    st.ticks++;
    guardArm();
}

extern "C" void VR_ServerTickEnd(void)
{
    guardDisarm();
    st.inTick = false;
}

extern "C" void VR_ServerAccess(const char* what)
{
    if (st.inTick)
    {
        return;
    }
    if (!VR_OnMainThread())
    {
        st.offMain.fetchAddRelaxed(1);
        note(Kind::ServerWorker, what);
        return;
    }
    note(Kind::ServerOutside, what);
}

extern "C" void VR_MainAccess(const char* what)
{
    if (st.inTick && VR_OnMainThread())
    {
        note(Kind::MainInTick, what);
    }
}

extern "C" int VR_ServerTickDefer(void)
{
    const bool defer = qvr::vr_server_thread.value == 2.f && sv.active && cls.state == ca_connected &&
                       cls.signon == SIGNONS && !cls.demoplayback;
    st.deferredFrames += defer && vr_servertick_checking ? 1 : 0;
    return defer ? 1 : 0;
}
