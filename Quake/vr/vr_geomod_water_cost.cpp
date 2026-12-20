// Flood profiling is main-thread only. Worker timings arrive with completed results.
#include "q_types.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "host.h"
#include "vr_process.hpp"
#include "vr_frame_history.hpp"
#include "vr_geomod_water.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::geomodwater
{
namespace
{
// (floodtime) The floods' cost a carve (costAdd; `vr_geomod_water cost`).
struct CarveCost
{
    double ms[static_cast<int>(CostStep::Count)] = {};
    double frameWorst = 0.0, frameSum = 0.0; // the main thread's most in one frame; the frame's so far
    int    frame = -1, meshBuilds = 0, cells = 0, polys = 0;
    // Its frames in the profiler's history (their periods and our CPU), from its first main-thread step to its last,
    // folded in as they end (costFold): all of them, and those with a step of the flood's.
    unsigned long long                       first = 0, last = 0, folded = 0;
    za::InPlaceVector<unsigned long long, 8> stepFrames;
    int                                      frames = 0, late = 0, stepLate = 0;
    float                                    periodWorst = 0.f, stepPeriodWorst = 0.f, stepCpuWorst = 0.f;
};
constexpr za::SizeT costKept = 256;
struct FloodDiagnostics
{
    za::Vector<CarveCost> rows;
    bool                  enabled{}, full{}, off{};
};
mem::Process<FloodDiagnostics> recording;

// A carve's frames that have ended since the last call folded into its row (late: over one and a half display periods,
// a missed refresh; the mock headset tells no period: 72 Hz's).
void costFold(CarveCost& c)
{
    const unsigned long long next = profile::nextFrameSerial();
    if (c.first == 0 || next == 0)
    {
        return;
    }
    const unsigned long long recorded = next - 1;
    const unsigned long long hist     = static_cast<unsigned long long>(profile::frameHistorySize);
    const unsigned long long oldest   = recorded >= hist ? recorded - hist + 1 : 0;
    const unsigned long long end      = za::min(recorded, c.last);
    const double             display  = profile::displayPeriodMs();
    const float              lateMs   = static_cast<float>((display > 0.0 ? display : 1000.0 / 72.0) * 1.5);
    for (unsigned long long s = za::max(za::max(c.folded + 1, c.first), oldest); s <= end; ++s)
    {
        c.folded = s;
        profile::FrameSample fs;
        if (recorded - s >= hist || !profile::frameSample(static_cast<int>(recorded - s), fs))
        {
            continue;
        }
        ++c.frames;
        c.periodWorst = za::max(c.periodWorst, fs.periodMs);
        c.late += fs.periodMs > lateMs ? 1 : 0;
        bool step = false;
        for (const unsigned long long f : c.stepFrames)
        {
            step |= f == s;
        }
        if (step)
        {
            c.stepPeriodWorst = za::max(c.stepPeriodWorst, fs.periodMs);
            c.stepCpuWorst    = za::max(c.stepCpuWorst, fs.cpuMs);
            c.stepLate += fs.periodMs > lateMs ? 1 : 0;
        }
    }
    if (c.folded < end)
    {
        c.folded = end;
    }
}

[[nodiscard]] constexpr bool costOnMain(const CostStep s)
{
    return s < CostStep::Job;
}

// `vr_geomod_water cost [on|off|clear]`: a row a carve (ms), then the most over them.
void cost()
{
    if (Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "off"))
    {
        recording.enabled = false;
        return;
    }
    if (Cmd_Argc() > 2 && (!q_strcasecmp(Cmd_Argv(2), "clear") || !q_strcasecmp(Cmd_Argv(2), "on")))
    {
        recording.enabled = true;
        recording.rows.clear();
        recording.full = false;
        return;
    }
    if (!recording.enabled && recording.rows.empty())
    {
        Con_Printf("Use vr_geomod_water cost on before carving to record flood costs.\n");
        return;
    }
    double worstMain = 0.0, worstFrame = 0.0, worstJob = 0.0, worstMesh = 0.0;
    int    n = 0;
    for (CarveCost& c : recording.rows)
    {
        costFold(c);
        double main = 0.0;
        for (int s = 0; s < static_cast<int>(CostStep::Count); ++s)
        {
            main += costOnMain(static_cast<CostStep>(s)) ? c.ms[s] : 0.0;
        }
        const auto at = [&c](const CostStep s) { return c.ms[static_cast<int>(s)]; };
        Con_Printf(
            "geomodwater_cost: carve %d main %.4f frame %.4f gather %.4f apply %.4f (cells %.4f dry %.4f "
            "brushes %.4f) models %.4f take %.4f "
            "swap %.4f job %.3f mesh %.3f builds %d cells %d polys %d\n",
            ++n,
            main,
            c.frameWorst,
            at(CostStep::Gather),
            at(CostStep::Apply),
            at(CostStep::ApplyCells),
            at(CostStep::ApplyDry),
            at(CostStep::ApplyBrushes),
            at(CostStep::Models),
            at(CostStep::MeshTake),
            at(CostStep::MeshSwap),
            at(CostStep::Job),
            at(CostStep::MeshBuild),
            c.meshBuilds,
            c.cells,
            c.polys);
        Con_Printf(
            "geomodwater_cost: carve %d frames %d worst period %.2f late %d; with a flood step %d worst period "
            "%.2f late %d cpu worst %.2f\n",
            n,
            c.frames,
            static_cast<double>(c.periodWorst),
            c.late,
            static_cast<int>(c.stepFrames.size()),
            static_cast<double>(c.stepPeriodWorst),
            c.stepLate,
            static_cast<double>(c.stepCpuWorst));
        worstMain  = za::max(worstMain, main);
        worstFrame = za::max(worstFrame, c.frameWorst);
        worstJob   = za::max(worstJob, at(CostStep::Job));
        worstMesh  = za::max(worstMesh, at(CostStep::MeshBuild));
    }
    Con_Printf(
        "geomodwater_cost: %d carves; the most a carve: main thread %.3f ms (%.3f in one frame), the pool: "
        "the floods %.2f ms, the wave mesh %.2f ms\n",
        n,
        worstMain,
        worstFrame,
        worstJob,
        worstMesh);
}

} // namespace

void costAdd(const CostStep step, const double ms, int cells, int polys)
{
    if (!recording.enabled)
    {
        return;
    }
    if (step == CostStep::Gather)
    {
        if (recording.rows.size() >= costKept)
        {
            recording.full = true;
            return;
        }
        if (!recording.rows.empty())
        {
            costFold(recording.rows.back());
        }
        recording.rows.emplaceBack();
    }
    else if (recording.full)
    {
        return;
    }
    else if (recording.rows.empty())
    {
        recording.rows.emplaceBack();
    }
    CarveCost& c = recording.rows.back();
    c.ms[static_cast<int>(step)] += ms;
    c.meshBuilds += step == CostStep::MeshBuild ? 1 : 0;
    if (costOnMain(step))
    {
        if (c.frame != host_framecount)
        {
            c.frame    = host_framecount;
            c.frameSum = 0.0;
        }
        c.frameSum += ms;
        c.frameWorst                    = za::max(c.frameWorst, c.frameSum);
        const unsigned long long serial = profile::nextFrameSerial();
        c.first                         = c.first == 0 ? serial : c.first;
        c.last                          = za::max(c.last, serial);
        if (c.stepFrames.size() < c.stepFrames.capacity() && (c.stepFrames.empty() || c.stepFrames.back() != serial))
        {
            c.stepFrames.pushBack(serial);
        }
        costFold(c);
    }
    if (step == CostStep::Apply)
    {
        c.cells = cells;
        c.polys = polys;
    }
}

bool floodsDisabled()
{
    return recording.off;
}

bool handleCostCommand()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "cost"))
    {
        cost();
        return true;
    }
    if (Cmd_Argc() > 1 && (!q_strcasecmp(Cmd_Argv(1), "off") || !q_strcasecmp(Cmd_Argv(1), "on")))
    {
        // (a cost run's control: the same craters with no flood worked out, drawn or swum; not saved)
        recording.off = !q_strcasecmp(Cmd_Argv(1), "off");
        Con_Printf("geomodwater: floods %s\n", recording.off ? "off (craters stay dry)" : "on");
        return true;
    }
    return false;
}
} // namespace qvr::geomodwater
