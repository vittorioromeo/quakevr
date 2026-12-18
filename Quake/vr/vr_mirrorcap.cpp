// vr_mirrorcap.cpp -- see vr_mirrorcap.hpp.

#include "vr_mirrorcap.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "q_stdinc.h"
#include "sys.h"
#include "common.h"
#include "cmd.h"
#include "console.h"
#include "vr_api_host.h"
#include "vr_main.hpp"
#include "vr_process.hpp"

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::mirrorcap
{

namespace
{

constexpr double heldMs       = 2.0; // a present that waited this long was held (one that doesn't takes 0.1 to 0.5 ms)
constexpr int    heldNeeded   = 3;   // held presents in a row before a cap is suspected
constexpr int    trialFrames  = 6;   // frames without a present, the first not counted (the last present's wait)
constexpr int    trialSamples = trialFrames - 1;
constexpr double trialGain  = 1.08; // a cap: the presents came this much slower than the frames alone would bring them
constexpr int    heldUneven = 6;    // ... unevenly spaced (a busy PC)
constexpr double quietFirst = 1.0;  // s without a suspicion after a trial found no cap, doubled each time up to
constexpr double quietLongest = 160.0; // this
constexpr double probeFirst   = 1.0;   // s from a cap found to its first probe, which confirms it
constexpr double probeEvery   = 60.0;  // s between the later ones
constexpr double probeLongest = 300.0; // ... when the cap kept coming back (below)
constexpr double returnedSoon = 30.0;  // s: a cap found again this soon after a probe said gone: probes rarer
constexpr double probeSooner  = 0.003; // s: a probe comes at least this much sooner than the cap allows
constexpr double probeOverdue = 5.0;   // s a probe waits for its moment
constexpr int    probeMost    = 16;    // presents a probe takes at most (a cap near the headset's own rate)
constexpr double slowestGap   = 0.25;  // s: never fewer than 4 presents a second
constexpr double slowestCap = 0.15; // s: the longest period a driver's cap has (10 fps the lowest seen); slower: hitches
constexpr double longFrame = 0.5;   // s: a frame this long (a load) says nothing about presents

enum class State
{
    Off, // the window focused, VR off, or another setting
    Watching,
    Trial,
    Capped,
};

struct Watch
{
    State  state{State::Off};
    double lastFrame{-1.0}; // frame()'s last call
    // The last present, judged at the next frame() (its end call came in between)
    bool   pending{false};
    double start{0.0};
    double done{0.0};
    double doneBefore{0.0}; // the present before it (0: none since the state began)
    double swapMs{0.0};
    double endMs{0.0};         // the longest end call since,
    double endAt{0.0};         // and when it was done
    double ordinaryEndMs{0.0}; // an end call without presents before it (a trial's median)
    int    framesSince{0};     // frames since the last present
    int    every{1};           // the frames from the one before to it
    // Watching
    int    held{0};         // held presents in a row
    double gaps[2]{};       // the last two held ones' time since the one before
    double holdSum{0.0};    // the row's waits (ms)
    double quietUntil{0.0}; // no suspicion before (a trial found no cap)
    double quiet{quietFirst};
    double tolerated{0.0}; // the waits then (ms): only far longer ones count while quiet
    // Trial
    int    trial{0};
    double frameMs[trialSamples]{};
    double frameEndMs[trialSamples]{};
    // The cap
    double cap{0.0};    // s between presents the driver allows (0: none known); kept through a focus change
    double gap{0.0};    // s between ours
    double frameS{0.0}; // a frame without presents (the trial's median)
    double nextProbe{0.0};
    double probeDelay{probeFirst};
    bool   probing{false};   // the pending present is a probe
    int    probePresents{0}; // ... the presents it took so far
    double allowed{0.0};     // ... and when the cap would let the next through
    bool   inEnd{false};     // the waits show in the end call, not in the swap
    double probeWait{0.0};   // ... and how long the cap would make it wait (s)
    double gone{-1e9};       // when a probe last found no cap
    int    heldSlow{0};      // Capped presents held in a row all the same
    int    told{0};          // announcements since the start
    double announced{0.0};   // the cap told to the player (s)
    // Since the focus was lost (debugLine)
    double lost{0.0};
    int    heldCount{0};
    double heldLongest{0.0};
    double foundIn{-1.0}; // s from the first held present to Capped
    double firstHeld{0.0};
    int    probes{0};
    int    trials{0};
};
constinit mem::Process<Watch> watch;

struct DebugCap
{
    double allowed{0.0}; // when the acted-out driver lets the next present through
    double endUntil{0.0};
    double hitchMs{0.0};
    int    hitches{0};
    int    waits{0}; // the presents it made wait since the start, and for how long (debugLine)
    double waitedMs{0.0};
};
constinit mem::Process<DebugCap> debugCap;

struct Lines
{
    char status[96]{};
    char advice[96]{};
    char debug[256]{};
};
constinit mem::Process<Lines> text;

// The at-th shortest.
[[nodiscard]] double ordered(const double (&values)[trialSamples], int which)
{
    double v[trialSamples];
    for (int i = 0; i < trialSamples; i++)
    {
        int at = i;
        for (; at > 0 && v[at - 1] > values[i]; at--)
        {
            v[at] = v[at - 1];
        }
        v[at] = values[i];
    }
    return v[which];
}

void startWatching()
{
    Watch& w     = watch;
    w.state      = State::Watching;
    w.held       = 0;
    w.holdSum    = 0.0;
    w.doneBefore = 0.0;
    w.probing    = false;
}

// The time between presents a cap never makes wait.
[[nodiscard]] double cappedGap()
{
    return za::min(watch.cap * 1.06 + 0.0005, slowestGap);
}

void startCapped(double now, double firstProbe)
{
    Watch& w    = watch;
    w.state     = State::Capped;
    w.gap       = cappedGap();
    w.heldSlow  = 0;
    w.probing   = false;
    w.nextProbe = now + firstProbe;
}

void announce()
{
    Watch& w = watch;
    if (w.announced > 0.0 && za::fabs(w.cap - w.announced) < 0.2 * w.announced)
    {
        return;
    }
    w.announced = w.cap;
    w.told++;
    Con_Printf(
        "The GPU driver holds the game's window to about %.0f fps while another window has the focus; in VR the "
        "window now shows about %.0f fps, so that the headset stays smooth.\nFor a smooth recording, click the "
        "game's window, or turn the driver's limit off: NVIDIA Control Panel > Manage 3D settings > Background "
        "Application Max Frame Rate: Off.\n",
        1.0 / w.cap,
        presentHz());
}

// The pending present's wait (ms), its end call and all.
[[nodiscard]] double pendingHold()
{
    const Watch& w = watch;
    return za::max(w.swapMs, w.endMs - w.ordinaryEndMs);
}

void judgeWatching(double now, double hold)
{
    Watch&     w     = watch;
    const bool quiet = now < w.quietUntil;
    if (!quiet)
    {
        w.tolerated = 0.0;
    }
    const bool hitch = hold > slowestCap * 1000.0; // (longer than any cap's wait)
    if (hold < heldMs || hitch || (quiet && hold < 2.0 * w.tolerated + 5.0))
    {
        w.held    = 0;
        w.holdSum = 0.0;
        return;
    }
    w.gaps[0] = w.gaps[1];
    w.gaps[1] = w.doneBefore > 0.0 ? w.done - w.doneBefore : 0.0;
    w.holdSum += hold;
    if (w.held++ == 0)
    {
        w.firstHeld = w.start;
    }
    // A cap lets a present through every so often, evenly, and none is slower than slowestCap.
    const double longer  = za::max(w.gaps[0], w.gaps[1]);
    const double shorter = za::min(w.gaps[0], w.gaps[1]);
    const bool   even    = longer <= slowestCap && longer - shorter <= 0.05 * longer + 0.0015;
    if ((w.held >= heldNeeded && even) || (w.held >= heldUneven && shorter > 0.0 && shorter <= slowestCap))
    {
        w.state = State::Trial;
        w.trial = 0;
        w.inEnd = w.endMs - w.ordinaryEndMs > w.swapMs;
        w.cap   = za::min(w.gaps[0], w.gaps[1]);
        w.trials++;
    }
}

// Presents wait, but not for a cap: no new suspicion for a while.
void noCap(double now, double hold)
{
    Watch& w     = watch;
    w.cap        = 0.0;
    w.tolerated  = hold;
    w.quietUntil = now + w.quiet;
    w.quiet      = za::min(w.quiet * 2.0, quietLongest);
    startWatching();
}

// A trial's mean frame, the hitches left out (three times the median; a slow GPU's frames alternate between one and two
// of the headset's refreshes).
[[nodiscard]] double trialFrameMs()
{
    const double longest = 3.0 * ordered(watch.frameMs, trialSamples / 2);
    double       sum     = 0.0;
    int          n       = 0;
    for (const double ms : watch.frameMs)
    {
        if (ms <= longest)
        {
            sum += ms;
            n++;
        }
    }
    return sum / n;
}

// A trial's frame done (seconds since the one before it): the last one settles it.
void judgeTrial(double now, double frame)
{
    Watch& w = watch;
    if (frame > longFrame)
    {
        w.trial = 0; // (a load in between: from the start)
        return;
    }
    if (w.trial > 0)
    {
        w.frameMs[w.trial - 1]    = frame * 1000.0;
        w.frameEndMs[w.trial - 1] = w.endMs;
    }
    w.endMs = 0.0;
    if (++w.trial < trialFrames)
    {
        return;
    }
    w.frameS           = trialFrameMs() * 0.001;
    w.ordinaryEndMs    = ordered(w.frameEndMs, trialSamples / 2);
    const double alone = w.frameS * w.every; // as the presents would have come
    if (w.cap > alone * trialGain && w.cap - alone > 0.001)
    {
        w.foundIn    = now - w.firstHeld;
        w.probeDelay = now - w.gone < returnedSoon ? za::min(w.probeDelay * 4.0, probeLongest) : probeFirst;
        startCapped(now, w.probeDelay);
        return;
    }
    noCap(now, w.holdSum / w.held);
}

void judgeProbe(double now, double hold)
{
    Watch& w = watch;
    if (hold > 2000.0 * w.probeWait + 10.0)
    {
        w.probing   = false; // (far longer than the cap would hold it: a hitch, which says nothing; asked again)
        w.nextProbe = now + probeFirst;
        return;
    }
    if (hold >= za::max(500.0 * w.probeWait, 1.0))
    {
        w.probing = false;
        w.probes++;
        w.nextProbe = now + za::max(probeEvery, w.probeDelay);
        w.gap       = cappedGap(); // (made longer on a busy PC: tried anew)
        w.heldSlow  = 0;
        announce();
        return;
    }
    if (w.probeWait < heldMs * 0.001 && ++w.probePresents < probeMost)
    {
        return; // (no wait to be seen yet: another present at once)
    }
    w.probing = false;
    w.probes++;
    Con_DPrintf("mirrorcap: the cap of %.1f Hz is gone\n", 1.0 / w.cap);
    w.gone = now;
    w.cap  = 0.0;
    startWatching();
}

void judgeCapped(double now, double hold)
{
    Watch& w = watch;
    if (w.probing)
    {
        judgeProbe(now, hold);
        return;
    }
    w.heldSlow = hold >= heldMs && hold <= slowestCap * 1000.0 ? w.heldSlow + 1 : 0;
    if (w.heldSlow < heldNeeded)
    {
        return;
    }
    w.heldSlow = 0;
    if (w.gap <= cappedGap())
    {
        w.gap = za::min(w.gap * 1.5, slowestGap); // (the period misjudged?)
        return;
    }
    noCap(now, hold); // a cap never holds presents this far apart: something else does (a slow GPU)
}

// A probe: a present sooner than the cap allows, from the last frame that makes its wait at least probeSooner. Where
// the wait shows in the next frame's end call, it is seen only past the time the headset's pacing leaves idle anyway,
// a frame: a present sooner by that, or a few in consecutive frames, whose waits add up. probeWait: what would be seen.
[[nodiscard]] bool probeNow(double now)
{
    Watch&       w    = watch;
    const double lead = probeSooner + (w.inEnd ? w.frameS : 0.0);
    if (!w.probing)
    {
        const double since = now - w.done;
        if (w.doneBefore <= 0.0 || since + w.frameS <= w.cap - lead || since > w.cap - 0.001)
        {
            return false;
        }
        w.probing       = true;
        w.probePresents = 0;
        w.allowed       = w.done + w.cap;
    }
    const double wait = za::max(0.0, w.allowed - now);
    w.probeWait       = za::max(0.0, wait - (w.inEnd ? w.frameS : 0.0));
    w.allowed         = now + wait + w.cap;
    return true;
}

} // namespace

Pace frame(double now, bool on)
{
    Watch& w = watch;
    if (!on)
    {
        w.state   = State::Off;
        w.pending = false;
        return Pace::Rule;
    }
    const double frame = w.lastFrame >= 0.0 ? now - w.lastFrame : 0.0;
    w.lastFrame        = now;
    if (w.state == State::Off)
    {
        w.lost        = now;
        w.heldCount   = 0;
        w.heldLongest = 0.0;
        w.foundIn     = -1.0;
        w.probes      = 0;
        w.trials      = 0;
        w.quietUntil  = 0.0;
        w.quiet       = quietFirst;
        w.framesSince = 0;
        startWatching();
        if (w.cap > 0.0)
        {
            startCapped(now, 0.0); // (known from the last time: one probe says whether it still holds)
        }
    }
    w.framesSince++;

    if (w.pending)
    {
        w.pending         = false;
        const double hold = pendingHold();
        if (hold >= heldMs && hold > w.swapMs)
        {
            w.done = w.endAt; // (held in the end call: the driver let it through only then)
        }
        if (hold >= heldMs)
        {
            w.heldCount++;
            w.heldLongest = za::max(w.heldLongest, hold);
        }
        if (w.state == State::Watching)
        {
            judgeWatching(now, hold);
        }
        else if (w.state == State::Capped)
        {
            judgeCapped(now, hold);
        }
        w.endMs = 0.0;
    }
    else if (w.state == State::Trial)
    {
        judgeTrial(now, frame);
    }
    if (frame > longFrame && w.state == State::Watching)
    {
        w.held       = 0;
        w.holdSum    = 0.0;
        w.doneBefore = 0.0;
    }

    switch (w.state)
    {
        case State::Trial:
            return Pace::Skip;
        case State::Capped:
            if ((w.probing || now >= w.nextProbe) && probeNow(now))
            {
                return Pace::Present;
            }
            if (now >= w.nextProbe + probeOverdue)
            {
                // (the frames now come slower than the cap: it holds none of them)
                w.cap = 0.0;
                startWatching();
                return Pace::Rule;
            }
            // (a probe due waits for its own moment, between two ordinary presents)
            return now - w.done >= w.gap ? Pace::Present : Pace::Skip;
        default:
            return Pace::Rule;
    }
}

void presented(double start, double done)
{
    Watch& w = watch;
    if (w.state == State::Off)
    {
        return;
    }
    w.pending     = true;
    w.doneBefore  = w.done;
    w.start       = start;
    w.done        = done;
    w.swapMs      = (done - start) * 1000.0;
    w.endMs       = 0.0;
    w.every       = za::max(w.framesSince, 1);
    w.framesSince = 0;
}

void frameEnded(double endMs, double now)
{
    Watch& w = watch;
    if (endMs > w.endMs)
    {
        w.endMs = endMs;
        w.endAt = now;
    }
}

double capHz()
{
    return watch.state == State::Capped ? 1.0 / watch.cap : 0.0;
}

double presentHz()
{
    const Watch& w = watch;
    if (w.state != State::Capped)
    {
        return 0.0;
    }
    // (whole frames: the first one past the gap)
    const double frames = w.frameS > 0.0 ? za::max(1.0, static_cast<double>(static_cast<int>(w.gap / w.frameS) + 1)) : 1.0;
    return 1.0 / za::max(w.gap, frames * w.frameS);
}

const char* statusLine()
{
    const Watch& w = watch;
    if (vr_window_unfocused_rate.value != 0.f)
    {
        q_strlcpy(text.status, "Not focused: as set above", sizeof(text.status));
    }
    else if (w.cap > 0.0 && w.state != State::Trial)
    {
        q_snprintf(text.status, sizeof(text.status), "Not focused: the GPU driver allows about %.0f fps", 1.0 / w.cap);
    }
    else
    {
        q_strlcpy(text.status, "Not focused: no limit by the GPU driver seen", sizeof(text.status));
    }
    return text.status;
}

const char* adviceLine()
{
    const Watch& w    = watch;
    const bool   held = vr_window_unfocused_rate.value == 0.f && w.cap > 0.0 && w.state != State::Trial;
    q_strlcpy(text.advice, held ? "NVIDIA: Background Application Max Frame Rate: Off" : "", sizeof(text.advice));
    return text.advice;
}

const char* debugLine()
{
    const Watch& w     = watch;
    const char*  state = w.state == State::Off        ? "off"
                         : w.state == State::Watching ? "none"
                         : w.state == State::Trial    ? "trial"
                                                      : "found";
    q_snprintf(text.debug,
               sizeof(text.debug),
               "driver cap %s %.1f Hz, %d held (longest %.1f ms), found in %.0f ms, %d trials, %d probes; acted out: %d waits, %.1f ms",
               state,
               w.cap > 0.0 ? 1.0 / w.cap : 0.0,
               w.heldCount,
               w.heldLongest,
               w.foundIn * 1000.0,
               w.trials,
               w.probes,
               debugCap.waits,
               debugCap.waitedMs);
    return text.debug;
}

double waitUntil(double until)
{
    double now = Sys_DoubleTime();
    if (now < until && !VR_HiResSleepUntil(until, &now))
    {
        now = Sys_DoubleTime();
    }
    while (now < until)
    {
        now = Sys_DoubleTime();
    }
    return now;
}

void forget()
{
    const int was              = watch.told;
    static_cast<Watch&>(watch) = Watch{};
    watch.told                 = was;
}

int told()
{
    return watch.told;
}

void debugProbe()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "forget"))
    {
        forget();
        return;
    }
    watch.nextProbe = Sys_DoubleTime();
}

void debugSwapWait()
{
    DebugCap& d = debugCap;
    if (d.hitches > 0)
    {
        d.hitches--;
        waitUntil(Sys_DoubleTime() + d.hitchMs * 0.001);
    }
    const double hz = vr_debug_mirror_bgcap.value;
    if (hz == 0.0 || !headsetUp() || !windowUnfocused() || VR_Unpaced())
    {
        d.allowed = d.endUntil = 0.0;
        return;
    }
    // (the driver sleeps until the last present it let through is a period old)
    const double now     = Sys_DoubleTime();
    const double through = za::max(now, d.allowed);
    if (through - now > 0.0002)
    {
        d.waits++;
        d.waitedMs += (through - now) * 1000.0;
    }
    if (hz > 0.0)
    {
        waitUntil(through);
    }
    else
    {
        d.endUntil = through;
    }
    d.allowed = through + 1.0 / za::clamp(za::fabs(hz), 5.0, 1000.0);
}

void debugEndWait()
{
    DebugCap& d = debugCap;
    if (d.endUntil > 0.0)
    {
        waitUntil(d.endUntil);
        d.endUntil = 0.0;
    }
}

void debugHitch(double ms, int swaps)
{
    debugCap.hitchMs = za::clamp(ms, 0.0, 1000.0);
    debugCap.hitches = za::clamp(swaps, 0, 1000);
}

} // namespace qvr::mirrorcap
