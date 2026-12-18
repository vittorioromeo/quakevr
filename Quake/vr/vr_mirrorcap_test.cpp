// vr_mirrorcap_test.cpp -- vr_mirrorcap_test: the unfocused window's rule (vr_mirrorcap.cpp) against an acted-out
// headset and GPU driver, on a clock of its own: the same numbers however busy the PC is, at once. (With the game's own
// frames and swaps: Misc/quakevr/unfocused_rate_test.sh.) The rule starts anew after it.

#include "vr_mirrorcap.hpp"
#include "q_stdinc.h"
#include "common.h"
#include "console.h"
#include "vr_testkit.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::mirrorcap
{

namespace
{

constexpr const char* name = "mirrorcap_test";

struct Hitch
{
    double at{0.0};  // the first swap from then on (s) takes
    double ms{0.0};  // this much longer,
    int    swaps{0}; // and the ones after it, so many in all
};

// What is acted out, and what came of it.
struct Scene
{
    double headsetHz{72.0};
    double driverHz{0.0};    // the cap on a background window (0: none)
    double driverUntil{1e9}; // lifted then
    bool   inEnd{false};     // its wait shows in the next frame's end call, not in the swap
    int    every{1};         // the focused window's rule: a present each so many frames
    double workMs{4.0};      // the game's frame
    double gpuMs{0.0};       // a slow GPU: each frame takes this long, and the swap waits for it
    double refocus{1e9};     // the focus back for a second then
    Hitch  hitch;
    double seconds{130.0};
};
struct Result
{
    int    waits{0};      // times the driver made the game wait
    int    waitsFound{0}; // ... until the cap was first found
    double foundAt{-1.0}; // s
    int    late{0};       // headset refreshes missed
    int    lateFound{0};  // ... until then
    int    lateRun{0};    // the most at once after it
    int    presents{0};   // in the last ten seconds
    int    frames{0};
    double fullAgain{-1.0}; // the cap lifted: s until the presents came at the full rate for half a second
    int    told{0};
};

[[nodiscard]] Result act(const Scene& s)
{
    Result       r;
    const double T        = 1.0 / s.headsetHz;
    double       now      = 1000.0;
    const double start    = now;
    double       refresh  = now;
    double       allowed  = 0.0; // the driver lets the next present through
    double       endUntil = 0.0; // ... and holds the next end call until
    double       gpuDone  = 0.0;
    int          since    = 0;
    int          swapsHit = 0;
    int          inRow    = 0;
    const int    toldWas  = told();
    forget();
    while (now - start < s.seconds)
    {
        // xrWaitFrame: the next refresh; a late frame waits for the one after.
        const double steps = za::max(1.0, za::ceil((now - refresh) / T - 1e-6));
        refresh += steps * T;
        now                 = refresh;
        const int  missed   = static_cast<int>(steps) - 1;
        const bool wasFound = r.foundAt >= 0.0;
        r.late += missed;
        if (wasFound)
        {
            r.lateRun = za::max(r.lateRun, missed);
        }

        now += s.workMs * 0.001;
        const double endAt = now;
        if (endUntil - now > 0.0005)
        {
            r.waits++; // (only what the headset feels: a wait that ends in the runtime's own costs nothing)
        }
        now      = za::max(now, endUntil) + 0.0003;
        endUntil = 0.0;
        frameEnded((now - endAt) * 1000.0, now);

        const double t       = now - start;
        const bool   focused = t >= s.refocus && t < s.refocus + 1.0;
        const Pace   pace    = frame(now, !focused);
        const bool   capped  = s.driverHz > 0.0 && t < s.driverUntil && !focused;
        if (!wasFound && capHz() > 0.0)
        {
            r.foundAt    = t;
            r.waitsFound = r.waits;
            r.lateFound  = r.late;
        }
        since++;
        const bool present = pace == Pace::Present || (pace == Pace::Rule && since >= s.every);
        if (s.gpuMs > 0.0)
        {
            gpuDone = za::max(gpuDone, now) + s.gpuMs * 0.001;
        }
        if (present)
        {
            since                = 0;
            const double swap    = now;
            const double through = capped ? za::max(now, allowed) : now;
            if (!s.inEnd && through - now > 0.0005)
            {
                r.waits++;
            }
            if (s.inEnd)
            {
                endUntil = through;
            }
            else
            {
                now = through;
            }
            allowed = capped ? through + 1.0 / s.driverHz : 0.0;
            if (s.hitch.swaps > swapsHit && t >= s.hitch.at)
            {
                swapsHit++;
                now += s.hitch.ms * 0.001;
            }
            now = za::max(now, gpuDone - T) + 0.0001; // (a slow GPU: a frame queued at most)
            presented(swap, now);
        }
        else
        {
            now = za::max(now, gpuDone - T);
        }
        if (t >= s.seconds - 10.0)
        {
            r.frames++;
            r.presents += present ? 1 : 0;
        }
        if (t >= s.driverUntil && r.fullAgain < 0.0)
        {
            inRow = pace == Pace::Rule ? inRow + 1 : 0;
            if (inRow * T >= 0.5)
            {
                r.fullAgain = t - s.driverUntil - 0.5;
            }
        }
    }
    r.told = told() - toldWas;
    (void)frame(now, false);
    return r;
}

void say(const char* what, const Scene& s, const Result& r)
{
    Con_Printf(
        "%s: %s, headset %.0f Hz, driver %.0f Hz%s: found after %.0f ms (%d held, %d refreshes missed), then %d "
        "held and %d missed in %.0f s; %.1f presents a second; told %d; lifted, full again after %.1f s\n",
        name,
        what,
        s.headsetHz,
        s.driverHz,
        s.inEnd ? " (end call)" : "",
        r.foundAt * 1000.0,
        r.waitsFound,
        r.lateFound,
        r.waits - r.waitsFound,
        r.late - r.lateFound,
        s.seconds,
        r.presents / 10.0,
        r.told,
        r.fullAgain);
}

void caps(testkit::Tally& t)
{
    static constexpr double headsets[] = {72.0, 90.0, 120.0};
    static constexpr double drivers[]  = {10.0, 30.0, 60.0};
    for (const double headset : headsets)
    {
        for (const double driver : drivers)
        {
            for (int end = 0; end < 2; end++)
            {
                Scene s;
                s.headsetHz        = headset;
                s.driverHz         = driver;
                s.inEnd            = end != 0;
                Result r           = act(s);
                Scene  lifted      = s;
                lifted.driverUntil = 30.0;
                const Result up    = act(lifted);
                r.fullAgain        = up.fullAgain;
                say("cap", s, r);
                t.check(r.foundAt > 0.0, name, "the cap is found");
                t.check(r.waitsFound <= 4, name, "after 3 held presents (4 with a small first one)");
                // (in the end call the waits add up unseen for a few frames first)
                const double unseen = s.inEnd ? 0.1 : 0.0;
                t.check(r.foundAt <= 4.0 / driver + 8.0 / headset + 0.02 + unseen,
                        name,
                        "within 4 of its periods and 8 frames");
                // (the probes at 1, 61 and 121 s)
                t.check(r.waits - r.waitsFound <= 4, name, "then only the probes' presents wait, one a minute");
                t.check(r.lateRun <= 2, name, "a probe costs the headset 2 refreshes at most");
                t.check(r.presents <= driver * 10.0 && r.presents >= 0.5 * driver * 10.0, name, "presents just under the cap");
                t.check(r.told == 1, name, "the player is told once");
                t.check(up.fullAgain >= 0.0 && up.fullAgain <= 32.0, name, "lifted: the full rate at the next probe");
                t.check(up.presents == up.frames, name, "lifted: a present each frame");
            }
        }
    }
    Scene s;
    s.driverHz     = 10.0;
    s.refocus      = 20.0;
    s.driverUntil  = 20.0;
    s.seconds      = 40.0;
    const Result r = act(s);
    say("lifted while focused", s, r);
    t.check(r.fullAgain <= 1.5, name, "the focus back and lost again: the full rate within half a second");
    s.driverUntil   = 1e9;
    const Result on = act(s);
    say("focused and back", s, on);
    s                = Scene{};
    s.driverHz       = 30.0;
    s.driverUntil    = 30.0;
    s.hitch          = Hitch{61.0, 800.0, 1};
    const Result hit = act(s);
    say("lifted, a hitch in the probe", s, hit);
    t.check(hit.fullAgain >= 0.0 && hit.fullAgain <= 34.0, name, "a hitch in the probe: asked again a second later");
    t.check(on.waits - on.waitsFound <= 3, name, "the focus back and lost again under a cap: one probe, no search");
}

void noCaps(testkit::Tally& t)
{
    struct Case
    {
        const char* what;
        Scene       scene;
        bool        mayFind; // (a hitch that looks like a cap for its length: gone at the first probe)
    };
    Scene plain, one, alike, twelve, load, slow, slower, above;
    one.hitch          = Hitch{5.0, 150.0, 1};
    alike.hitch        = Hitch{5.0, 40.0, 3};
    twelve.hitch       = Hitch{5.0, 40.0, 12};
    load.hitch         = Hitch{5.0, 600.0, 4};
    slow.gpuMs         = 20.0;
    slower.gpuMs       = 45.0;
    above.driverHz     = 120.0;
    const Case cases[] = {
        {"nothing", plain, false},
        {"one slow swap", one, false},
        {"three alike", alike, true},
        {"twelve alike", twelve, true},
        {"a load", load, false},
        {"a slow GPU, 20 ms", slow, false},
        {"a slow GPU, 45 ms", slower, false},
        {"a cap over the headset's rate", above, false},
    };
    for (const Case& c : cases)
    {
        const Result r = act(c.scene);
        say(c.what, c.scene, r);
        t.check(c.mayFind || r.foundAt < 0.0, name, va("%s: no cap", c.what));
        t.check(r.told == 0, name, va("%s: nothing told", c.what));
        t.check(r.presents >= r.frames - 6, name, va("%s: a present each frame", c.what));
    }
}

} // namespace

void test()
{
    testkit::Tally t;
    caps(t);
    noCaps(t);
    forget();
    t.verdict(name);
}

} // namespace qvr::mirrorcap
