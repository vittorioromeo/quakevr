// Render timing is optional. Simulation budgets and diagnostics share this host clock.
#include "vr_frame_history.hpp"
#include "vr_process.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Base/IntTypes.hpp"

namespace qvr::profile
{
namespace
{
struct History
{
    FrameSample samples[frameHistorySize];
    za::U64     serial{};
    double      displayPeriod{};
};
mem::Process<History> history;
} // namespace

unsigned long long recordFrame(const FrameSample& frame)
{
    history.samples[history.serial % frameHistorySize] = frame;
    return ++history.serial;
}

void recordGpuTime(unsigned long long serial, float ms)
{
    if (serial != 0 && serial <= history.serial && history.serial - serial < frameHistorySize)
        history.samples[(serial - 1) % frameHistorySize].gpuMs = ms;
}

void noteDisplayPeriod(double ms)
{
    history.displayPeriod = ms;
}

double displayPeriodMs()
{
    return history.displayPeriod;
}

unsigned long long nextFrameSerial()
{
    return static_cast<unsigned long long>(history.serial) + 1;
}

bool frameSample(int back, FrameSample& out)
{
    if (back < 0 || back >= frameHistorySize || static_cast<za::U64>(back) >= history.serial)
    {
        return false;
    }
    out = history.samples[(history.serial - 1 - static_cast<za::U64>(back)) % frameHistorySize];
    return true;
}

double nowSeconds()
{
    return static_cast<double>(za::Clock::nowNanoseconds()) / 1e9;
}

} // namespace qvr::profile
