#pragma once
#include "vr_profile.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vk/qvk.h"

namespace qvr::profile
{
// A pass's GPU time in a frame, all of its name together; or that of work outside passes (VR_ProfileWorkBegin).
struct PassMs
{
    const char* name; // (lasts as long as the program)
    double      ms;
};
// One of them where it lay in the frame, on the passes' clock (ns).
struct GpuPiece
{
    const char* name;
    za::U64     from, to;
    bool        present; // the core's own last pass, which waits for the display to give an image back
};
// A frame's GPU times. Neither passes nor work overlap: spanMs - passesMs is what the GPU did that nobody named
// (barriers and, on a tiler, work outside passes). Idle intervals are reported separately.
struct GpuTimes
{
    const double (&phases)[PhaseCount];
    double                    spanMs;   // from the first one's begin to the last one's end, without waitMs or idleMs
    double                    waitMs;   // the GPU idle for an image of the window's swapchain, before the last pass
    double                    idleMs;   // measured queue gaps between render submissions
    double                    passesMs; // their sum
    double                    eyesMs;
    const za::Vector<PassMs>& passes;
    bool                      kept; // its frame in the sums (no hitch); else for the perf recorder alone
};

using PassTimeLine = void (*)(void* ctx, const char* name, qvk_stream s, uint64_t from, uint64_t to);

// Installed once before sampling on interactive hosts (a dedicated server has no Vulkan core).
struct View
{
    const char* (*beginFrame)();
    bool (*inVR)();
    void (*appendContext)(za::String&);
    void (*labelBegin)(qvk_cmd*, const char*);
    void (*labelEnd)(qvk_cmd*);
    bool (*scopeTimers)(); // timestamps inside a pass mean something: no tiler
    qvk_query (*timeBegin)(qvk_cmd*, const char*);
    void (*timeEnd)(qvk_cmd*, qvk_query);
    bool (*timeDone)(qvk_query, double& ms, za::U64& from); // `from`: on the passes' clock
    za::U64 (*frameNumber)();
    za::U64 (*submissionIdle)();
    za::U64 (*passTimes)(PassTimeLine line, void* ctx);
    int (*tagOf)(const char*);
    bool (*scopeBegin)(int);
    void (*scopeEnd)(int, za::I64);
    bool (*recording)();
    bool (*sampleAll)();
    void (*cpuFrame)(za::U64, double, double, double, double, const za::I64 (&)[PhaseCount], bool);
    void (*gpuFrame)(za::U64, const GpuTimes*); // nullptr: this frame's times were lost
};
void attachView(const View& view);

const char* currentMarker();
const char* currentScope();

// The newest frame read back, in the order of time (vr_gl_passes), and the core's number of it.
const za::Vector<GpuPiece>& gpuPieces();
za::U64                     gpuPiecesFrame();
} // namespace qvr::profile
