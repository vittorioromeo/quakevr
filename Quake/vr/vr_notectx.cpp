#include "vr_svstatus.hpp"
#include "cvar_type.h"
// vr_notectx.cpp -- see vr_notectx.hpp.

#include "vr_notectx.hpp"
#include "vr_notectx_client.hpp"

#include "vr_checklist.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "vr_seat.hpp"
#include "client.h"
#include "common.h"
#include "host.h"
#include "vr_motion.hpp"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"
#include "vr_api_runtime.h"

#include <stdio.h>

namespace qvr::notectx
{
namespace
{
// The console's lines (Con_Printf's chunks, each with its time): a ring of the last ones.
constexpr int consoleCap = 2048;
ConsoleLine   consoleRing[consoleCap];
int           consoleNext  = 0;
int           consoleCount = 0;

// The host frames' times: a ring (30 s at 144 Hz and more).
constexpr int frameCap = 8192;
FrameTime     frameRing[frameCap];
int           frameNext  = 0;
int           frameCount = 0;
int           framesSeen = 0; // since the start: the settings are watched from the third (after the config's exec)

// The settings changed this session (archived cvars): the value before the first change, the latest, how many, when.
struct Change
{
    const cvar_s* var{nullptr};
    int           seatIndex{-1}; // -1 for process-wide settings
    za::String    first;
    za::String    latest;
    int           count{0};
    double        at{0.0};
};
za::Vector<Change> changes;

// The checklist's last Test.
za::String lastTest;
double     lastTestAt = -1.0;

} // namespace

void frame()
{
    FrameTime& t = frameRing[frameNext];
    t.realtime   = realtime;
    t.dt         = static_cast<float>(
        motion::wallFrameTime()); // (the wall clock's: vr_display_clock's steps are even, a frame late or not)
    frameNext  = (frameNext + 1) % frameCap;
    frameCount = za::min(frameCount + 1, frameCap);
    framesSeen++;
}

void testRun(const char* scenario)
{
    lastTest   = scenario ? scenario : "";
    lastTestAt = realtime;
}

void describe(za::String& out, int seatIndex)
{
    // The checklist.
    za::String text, section;
    int        item = -1;
    double     when = 0.0;
    if (checklist::lastHovered(text, section, item, when))
    {
        const int mark = item < 0 ? checklist::Untested : checklist::mark(item);
        out += va("checklist: %s%s%s%s (%s%s%s), under the cursor %.0f s before the note\n",
                  section.empty() ? "" : "[",
                  section.cStr(),
                  section.empty() ? "" : "] ",
                  text.cStr(),
                  item < 0                    ? "no longer listed"
                  : mark == checklist::Passed ? "passed"
                  : mark == checklist::Failed ? "failed"
                                              : "open (untested)",
                  item >= 0 && *checklist::scenario(item) ? ", test scene " : "",
                  item >= 0 ? checklist::scenario(item) : "",
                  realtime - when);
    }
    else
    {
        out += "checklist: none under the cursor this session\n";
    }
    if (lastTestAt >= 0.0)
    {
        out += va("last test: %s (%.0f s before the note)\n", lastTest.cStr(), realtime - lastTestAt);
    }

    qvr::svstatus::queries().describe(out, seatIndex);

    // The settings changed (the latest first).
    za::Vector<const Change*> order;
    for (const Change& c : changes)
    {
        if (c.seatIndex < 0 || c.seatIndex == seatIndex)
            order.pushBack(&c);
    }
    za::quickSort(order.begin(), order.end(), [](const Change* a, const Change* b) { return a->at > b->at; });
    for (const Change* c : order)
    {
        out += va("setting: %s %s -> %s (%d change%s, the last %.0f s before the note)%s\n",
                  c->var->name,
                  c->first.cStr(),
                  c->latest.cStr(),
                  c->count,
                  c->count == 1 ? "" : "s",
                  realtime - c->at,
                  c->first == c->latest ? ", back as it was" : "");
    }
    if (order.empty())
    {
        out += "setting: none changed this session\n";
    }
}

Logs takeLogs(double seconds)
{
    Logs l;
    l.noteAt          = realtime;
    const double from = realtime - seconds;
    for (int k = 0; k < consoleCount; k++)
    {
        const ConsoleLine& c = consoleRing[(consoleNext - consoleCount + k + consoleCap) % consoleCap];
        if (c.realtime >= from)
        {
            l.console.pushBack(c);
        }
    }
    for (int k = 0; k < frameCount; k++)
    {
        const FrameTime& t = frameRing[(frameNext - frameCount + k + frameCap) % frameCap];
        if (t.realtime >= from)
        {
            l.frames.pushBack(t);
        }
    }
    return l;
}

namespace
{
// The median frame time, and the frames over twice it and over 20 ms (the hitches).
[[nodiscard]] float medianDt(const Logs& logs)
{
    za::Vector<float> dts;
    for (const FrameTime& t : logs.frames)
    {
        dts.pushBack(t.dt);
    }
    if (dts.empty())
    {
        return 0.f;
    }
    za::quickSort(dts.begin(), dts.end());
    return dts[dts.size() / 2];
}

[[nodiscard]] bool hitch(float dt, float median)
{
    return dt > 2.f * median && dt > 0.020f;
}
} // namespace

za::String frameSummary(const Logs& logs)
{
    const float      median  = medianDt(logs);
    int              hitches = 0;
    const FrameTime* worst   = nullptr;
    for (const FrameTime& t : logs.frames)
    {
        hitches += hitch(t.dt, median) ? 1 : 0;
        worst = !worst || t.dt > worst->dt ? &t : worst;
    }
    if (!worst)
    {
        return "no frames";
    }
    return va(
        "%d frames, median %.1f ms, worst %.1f ms (%.1f s before the note), %d hitch%s (over twice the median and "
        "20 ms)",
        static_cast<int>(logs.frames.size()),
        median * 1000.f,
        worst->dt * 1000.f,
        logs.noteAt - worst->realtime,
        hitches,
        hitches == 1 ? "" : "es");
}

bool writeConsole(const za::String& path, const Logs& logs)
{
    FILE* f = fopen(path.cStr(), "wb");
    if (!f)
    {
        return false;
    }
    fputs("# Quake VR voice note: the console's last lines before the note, each with its time before it (seconds)\n", f);
    bool lineStart = true;
    for (const ConsoleLine& c : logs.console)
    {
        for (const char* p = c.text.cStr(); *p; p++)
        {
            if (lineStart)
            {
                fprintf(f, "[-%6.2f] ", logs.noteAt - c.realtime);
                lineStart = false;
            }
            // (The console's colour markers and the high half's characters, as they are: the reader strips them.)
            fputc(*p, f);
            lineStart = *p == '\n';
        }
    }
    if (!lineStart)
    {
        fputc('\n', f);
    }
    const bool ok = !ferror(f);
    return fclose(f) == 0 && ok;
}

bool writeFrames(const za::String& path, const Logs& logs)
{
    FILE* f = fopen(path.cStr(), "wb");
    if (!f)
    {
        return false;
    }
    const float median = medianDt(logs);
    fprintf(f,
            "# Quake VR voice note: the host frames before the note (t: seconds before it; dt: the frame time)\n# %s\n",
            frameSummary(logs).cStr());
    fputs("t,dt_ms,hitch\n", f);
    for (const FrameTime& t : logs.frames)
    {
        fprintf(f, "%.4f,%.2f,%d\n", logs.noteAt - t.realtime, t.dt * 1000.f, hitch(t.dt, median) ? 1 : 0);
    }
    const bool ok = !ferror(f);
    return fclose(f) == 0 && ok;
}

void stats(za::String& out)
{
    za::SizeT bytes = 0;
    int       rows = 0, ents = 0;
    double    seconds = 0.0;
    motion::replayStats(bytes, rows, ents, seconds);
    za::SizeT consoleBytes = sizeof(consoleRing);
    for (const ConsoleLine& c : consoleRing)
    {
        consoleBytes += c.text.capacity();
    }
    double rowMicros = 0.0, serverMicros = 0.0;
    motion::replayCost(rowMicros, serverMicros);
    out = va("cost: %.1f us a host frame, %.1f us a server frame; ", rowMicros, serverMicros);
    out += va(
        "instant replay: %d rows (%.1f s), %d entity snapshots, %.2f MB; console ring %d lines %.2f MB; frame ring "
        "%d frames %.2f MB; %d settings changed",
        rows,
        seconds,
        ents,
        static_cast<double>(bytes) / (1024.0 * 1024.0),
        consoleCount,
        static_cast<double>(consoleBytes) / (1024.0 * 1024.0),
        frameCount,
        static_cast<double>(sizeof(frameRing)) / (1024.0 * 1024.0),
        static_cast<int>(changes.size()));
}

} // namespace qvr::notectx

extern "C" void VR_NoteConsolePrint(const char* text)
{
    using namespace qvr::notectx;
    if (!text || !text[0] || qvr::vr_notes.value == 0.f)
    {
        return;
    }
    ConsoleLine& c = consoleRing[consoleNext];
    c.realtime     = realtime;
    c.text         = text;
    consoleNext    = (consoleNext + 1) % consoleCap;
    consoleCount   = za::min(consoleCount + 1, consoleCap);
}

void qvr::notectx::settingChanged(cvar_s* var, const char* value)
{
    using namespace qvr::notectx;
    // Archived settings only (his), from the third frame (the config's exec before), not a take's playback's own.
    if (!var || !(var->flags & CVAR_ARCHIVE) || !var->string || framesSeen < 3 || qvr::motion::playing() ||
        qvr::motion::evaluating())
    {
        return;
    }
    const int seatIndex = seat::lookVar(var) ? CL_SeatIndex() : -1;
    for (Change& c : changes)
    {
        if (c.var == var && c.seatIndex == seatIndex)
        {
            c.latest = value;
            c.count++;
            c.at = realtime;
            return;
        }
    }
    Change c;
    c.seatIndex = seatIndex;
    c.var       = var;
    c.first     = var->string;
    c.latest    = value;
    c.count     = 1;
    c.at        = realtime;
    changes.pushBack(ZA_MOVE(c));
}
