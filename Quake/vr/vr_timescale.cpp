// The process has one simulation clock. Only the host advances it, before any seat runs.
#include "vr_process.hpp"
#include "vr_timescale.hpp"
#include "vr_timescale_hosted.hpp"
#include "vr_api_host.h"
#include "host.h"
#include "Zancle/Math/Fabs.hpp"

extern "C"
{
    double vr_gametime = 0.0; // realtime, slowed by the time scale (vr_api.h)
}

namespace qvr::timescale
{
namespace
{

// The time scale in effect, eased towards the one asked for; whether the player runs in its own time (Sandevistan);
// and how far vr_gametime has fallen behind realtime.
struct Clock
{
    float  scale       = 1.f;
    bool   sandevistan = false;
    double behind      = 0.0;
    double offset      = 0.0; // the time the single player's simulation has gained on the world
    double studioSpeed = 1.0;
};
qvr::mem::Process<Clock> scaleClock;

} // namespace

float current()
{
    return scaleClock.scale;
}

float handScale()
{
    return scaleClock.sandevistan ? 1.f : scaleClock.scale;
}

bool sandevistan()
{
    return scaleClock.sandevistan;
}

void setStudioPause(float scale)
{
    scaleClock.studioSpeed = scale > 0.f ? 1.0 / static_cast<double>(scale) : 1.0;
}

double requestedStudioSpeed()
{
    return scaleClock.studioSpeed;
}

double playerOffset()
{
    return scaleClock.offset;
}

// Only the authoritative physics step advances the player's clock in Sandevistan.
void advancePlayer(double world)
{
    scaleClock.offset += world * (1.0 / static_cast<double>(scaleClock.scale) - 1.0);
}

void advance(double dt, float target, float ramp, bool fullSpeedPlayer, bool paused, bool hostActive)
{
    if (!hostActive)
        scaleClock.offset = 0.0;

    if (scaleClock.scale != target)
    {
        const float most = ramp > 0.f ? static_cast<float>(dt) / ramp : 1.f;
        const float gap  = target - scaleClock.scale;
        scaleClock.scale = za::fabs(gap) <= most ? target : scaleClock.scale + (gap > 0.f ? most : -most);
    }
    scaleClock.sandevistan = scaleClock.scale < 1.f && fullSpeedPlayer;
    if (paused)
    {
        scaleClock.behind += dt; // (menupause: the player's animations stand with the world)
    }
    else if (scaleClock.scale != 1.f && !scaleClock.sandevistan)
    {
        scaleClock.behind += dt * (1.0 - static_cast<double>(scaleClock.scale));
    }
    vr_gametime = scaleClock.behind != 0.0 ? realtime - scaleClock.behind : realtime;
}
} // namespace qvr::timescale

extern "C" double VR_TimeScale(void)
{
    return qvr::timescale::current();
}
