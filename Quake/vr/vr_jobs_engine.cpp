// vr_jobs_engine.cpp -- the game's thread pool (vr_jobs.hpp) on the engine's side: made at VR_Init, joined at
// VR_Shutdown; vr_jobs_threads, vr_jobs_parallel, vr_jobs_info, vr_jobs_sites (each parallelFor site's counters),
// vr_jobs_bench (a small parallelFor split against the caller alone) and vr_jobs_test (its self-test: pools made and
// joined, every index covered once, the calling thread taking part, every worker busy, nested waits, results
// independent of the thread count, a pool destroyed with work queued, the game's pool: one line per check, then the
// totals).

#include "cvar_type.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "Zancle/Base/SizeT.hpp"
#include "cvars/vr_cvars_misc_j.hpp"
#include "vr_jobs.hpp"

#include "Zancle/Concurrency/Thread.hpp"
#include "Zancle/Concurrency/ThreadPool.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "vr_api_runtime.h"

namespace qvr::jobs
{

namespace
{

// vr_jobs_threads: the pool made again with that many workers (0: the hardware's threads less one), whatever is
// queued run first.
void onThreads(cvar_t* var)
{
    if (pool())
    {
        restart(za::clamp(static_cast<int>(var->value), 0, 64));
        Con_Printf("vr_jobs: %d workers\n", workers());
    }
}

void onParallel(cvar_t* var)
{
    setParallel(var->value != 0.f);
}

// vr_jobs_spin: Zancle's worker spin (every pool; from each worker's next wait), at most its default 2 workers at once.
void onSpin(cvar_t* var)
{
    za::ThreadPool::setWorkerSpin(za::clamp(static_cast<int>(var->value), 0, 10'000),
                                  za::ThreadPool::defaultMaxSpinningWorkers);
}

} // namespace

// `+vr_jobs_threads <n>` on the command line: the pool's workers from the start (read here, before the `+` commands
// apply; the cvar itself is read after the pool is made, its callback remaking it).
namespace
{
za::ThreadId mainThread; // (start's: VR_Init runs on the main thread)

// A parallelFor's caller alone over a second (setStallReport): developer 1 prints it, from the main thread only (the
// console is the main thread's; a worker's nested call says nothing).
void printStall(const char* line)
{
    if (VR_OnMainThread())
    {
        Con_DPrintf("%s\n", line);
    }
}
} // namespace

void start()
{
    mainThread = za::ThisThread::getId();
    setStallReport(printStall);
    const int i = COM_CheckParm("+vr_jobs_threads");
    init(i && i + 1 < com_argc ? za::clamp(Q_atoi(com_argv[i + 1]), 0, 64) : 0);
}

void registerCommands()
{
    Cvar_SetCallback(&vr_jobs_threads, onThreads);
    Cvar_SetCallback(&vr_jobs_parallel, onParallel);
    setParallel(vr_jobs_parallel.value != 0.f);
    Cvar_SetCallback(&vr_jobs_spin, onSpin);
    onSpin(&vr_jobs_spin);
    registerDiagCommands(); // vr_jobs_info, vr_jobs_test, vr_jobs_sites, vr_jobs_bench (vr_jobs_diag.cpp)
}

} // namespace qvr::jobs

namespace
{
qvr::jobs::Site surfacesSite{"map load: faces' extents and bounds"}; // (VR_ParallelFor's sites: vr_jobs_sites)
qvr::jobs::Site aliasSkinsSite{"model load: alias skins"};
} // namespace

extern "C" void VR_ParallelFor(int site, int count, int chunk, void (*body)(int begin, int end, void* ctx), void* ctx)
{
    if (count <= 0)
    {
        return;
    }
    qvr::jobs::parallelFor(site == VR_PF_ALIASSKINS ? aliasSkinsSite : surfacesSite,
                           static_cast<za::SizeT>(count),
                           static_cast<za::SizeT>(chunk > 0 ? chunk : 0),
                           [&](za::SizeT begin, za::SizeT end)
    { body(static_cast<int>(begin), static_cast<int>(end), ctx); });
}

extern "C" int VR_OnMainThread(void)
{
    // (before VR_Init, only the main thread runs)
    return qvr::jobs::mainThread == za::ThreadId{} || za::ThisThread::getId() == qvr::jobs::mainThread;
}
