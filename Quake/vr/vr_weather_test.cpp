#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
// vr_weather_test.cpp -- the weather's own test (vr_weather_test.hpp).

#include "tunables/vr_tunables_rain.hpp"
#include "vr_weather_test.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"

#include "Zancle/Base/Macros.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"
#include "vr_drips.hpp"
#include "vr_geom.hpp"
#include "vr_lightning.hpp"
#include "vr_puddles.hpp"
#include "vr_rain.hpp"
#include "vr_rainmap.hpp"
#include "vr_rainsound.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather.hpp"
#include "vr_wind.hpp"
#include "vr_windsound.hpp"
#include "vr_weatherstudio.hpp"
#include "vr_wetlights.hpp"

#include <string.h>

namespace qvr::weathertest
{
namespace
{

constexpr const char* testName = "weather_test";
constexpr const char* testFile = "data/weather_test.txt";
constexpr int         GRID     = 96;  // places looked at, a side of the map
constexpr int         LONGEST  = 400; // frames waited for anything

// A roof: where a fall ends on it, and the room under it.
struct Roof
{
    glm::vec3 top{0.f};   // on the fall, at the roof's top
    glm::vec3 under{0.f}; // ... a little under its ceiling
    float     thick{0.f};
};

// vr_weathermode_test's (below).
struct ModeTest
{
    int            step{0};
    float          players{1.f}, seed{0.f};
    testkit::Tally tally;
};

struct Test
{
    ModeTest         mode; // (kept when vr_weather_test starts)
    int              step{0}, frames{0}, tries{0};
    testkit::Tally   tally;
    za::Vector<Roof> roofs;
    Roof             blown;
    float            players{1.f}; // his vr_rain
    int              clicked{0};
    weather::Weather before;
    float            gustMost{0.f}, gustApart{0.f}; // watched: the strongest at the middle; the shaders' from the CPU's
    double           gustTime{0.0}, gustBegan{0.0};
    glm::vec2        gustWas{0.f};
    glm::dvec2       gustSum{0.0}, gustFrom{0.0}, gustFar{0.0}; // carried: summed by frame, and as told
    bool             gustShelter{false};
    double           started{0.0}, wetAt{0.0}; // cl.time put there; s until wet
};
Test test; // seat-shared: one test at a time

// A map of one's own, fully in, not a demo's.
[[nodiscard]] bool onMap()
{
    return cl.worldmodel && cls.signon == SIGNONS && !cls.demoplayback;
}

void next()
{
    ++test.step;
    test.frames = 0;
}

void check(const bool ok, const char* what)
{
    test.tally.check(ok, testName, what);
}

// The place on p's fall at height z.
[[nodiscard]] glm::vec3 onFall(const glm::vec3& p, const float z)
{
    return glm::vec3{glm::vec2{p} + rainmap::slope() * (p.z - z), z};
}

void data()
{
    using namespace weather;
    useFile(testFile);
    forget(false);
    forget(true);
    check(!hasEntry() && now().rain == 0.f && !raining(), "no line: no rain");
    glm::vec2 dir;
    float     strength = 0.f;
    check(wetDark() == vr_rain_wet_dark.value && wetLights() == vr_rain_wet_lights.value, "no line: everyone's wet look");
    check(!wind(dir, strength) && windCode() == 0.f && windStrength(0.7f) == 0.7f, "no line: everyone's own wind");
    gusts::frame(glm::vec2{0.f});
    float d[6][4];
    VR_WindFrame(d);
    check(!gusts::gusty() && gusts::at(glm::vec2{0.f}) == glm::vec2{0.f} && d[0][2] == 0.f && d[4][2] == 0.f && !windHeard(),
          "no line: no gusts, the trees still, no wind heard");
    Weather a;
    a.rain  = 2.f;
    a.angle = 10.f;
    a.other = " snow 1";
    set(a);
    check(save(true) && hasEntry() && !ownEntry(), "saved for the campaign");
    Weather b;
    b.rain      = 1.25f;
    b.wind      = 0.5f;
    b.wet       = 0.75f;
    b.wetDark   = 0.25f;
    b.wetLights = 0.f;
    set(b);
    check(save(false) && ownEntry(), "saved for the map");
    set(Weather{});
    reload();
    check(now().rain == 1.25f && now().wind == 0.5f && now().wet == 0.75f && ownEntry(),
          "read again: the map's line over the campaign's");
    check(wetDark() == 0.25f && wetLights() == 0.f, "the map's own wet look, none of the reflections too");
    check(wind(dir, strength) && windCode() != 0.f && za::fabs(windStrength(1.f) - 0.5f) < 1e-4f, "the map's wind");
    const Entry* all = find(campaign(), "*");
    check(all && all->weather.rain == 2.f && all->weather.angle == 10.f && strstr(all->weather.other.cStr(), "snow 1"),
          "the campaign's line as saved, with a key not known yet");
    check(forget(false) && now().rain == 2.f && !ownEntry(), "the map's line out: the campaign's");
    check(wetDark() == vr_rain_wet_dark.value && wetLights() == vr_rain_wet_lights.value, "... with everyone's wet look");
    check(forget(true) && !raining(), "both out: no rain");
    Weather w;
    w.rain    = 1.f;
    w.angle   = 7.f;
    w.wind    = 1.f;
    w.gust    = 0.3f;
    w.puddles = 0.6f;
    set(w);
}

void sayWrong(const rain::Count& c)
{
    if (c.wrong > 0)
    {
        Con_Printf("weather_test: wrong: %d, the first at %.1f %.1f %.1f, clear for %.1f up; the map: %.1f down to %.1f\n",
                   c.wrong,
                   static_cast<double>(c.wrongAt.x),
                   static_cast<double>(c.wrongAt.y),
                   static_cast<double>(c.wrongAt.z),
                   static_cast<double>(c.wrongClear),
                   static_cast<double>(c.wrongTop),
                   static_cast<double>(c.wrongBottom));
    }
}

// The place (x, y) of the grid (from 0) at the map's top.
[[nodiscard]] glm::vec3 gridHigh(const float x, const float y)
{
    const qmodel_t& m = *cl.worldmodel;
    return glm::vec3{m.mins[0] + (m.maxs[0] - m.mins[0]) * x / static_cast<float>(GRID),
                     m.mins[1] + (m.maxs[1] - m.mins[1]) * y / static_cast<float>(GRID),
                     m.maxs[2]};
}

// Up to `most` roofs with a room under them.
void findRoofs(za::Vector<Roof>& roofs, const za::SizeT most)
{
    for (int i = 0; i < GRID * GRID && roofs.size() < most; ++i)
    {
        const glm::vec3 high = gridHigh(static_cast<float>(i % GRID), static_cast<float>(i / GRID));
        rainmap::Fall   f;
        if (i % GRID == 0 || i < GRID || !rainmap::fallAt(high, f) || f.liquid)
        {
            continue;
        }
        for (float down = 8.f; down <= 40.f; down += 8.f)
        {
            const glm::vec3 ceiling = onFall(high, f.bottom - down);
            if (worldtrace::clientSolid(ceiling))
            {
                continue;
            }
            const glm::vec3 under = onFall(high, f.bottom - down - 24.f);
            if (worldtrace::line(ceiling, onFall(high, f.bottom - down - 90.f)) >= 1.f)
            {
                roofs.pushBack(Roof{onFall(high, f.bottom), under, down});
            }
            break;
        }
    }
}

// The drops counted over places in the open and under roofs.
void shelter()
{
    int   open = 0, shown = 0, wrong = 0, edge = 0, dryEyes = 0;
    float lowest = 1e9f;
    findRoofs(test.roofs, 40);
    for (int y = 1; y < GRID; ++y)
    {
        for (int x = 1; x < GRID; ++x)
        {
            const glm::vec3 high = gridHigh(static_cast<float>(x), static_cast<float>(y));
            rainmap::Fall   f;
            if (!rainmap::fallAt(high, f) || f.liquid)
            {
                continue;
            }
            const glm::vec3 eye = onFall(high, f.bottom + 60.f);
            if (f.top - f.bottom > 200.f && open < 12 && (x * 7 + y * 13) % 29 == 0)
            {
                ++open;
                const rain::Count c = rain::count(eye);
                sayWrong(c);
                shown += c.shown;
                wrong += c.wrong;
                edge += c.edge;
                lowest = za::min(lowest, c.lowest);
            }
        }
    }
    check(open > 0 && shown > open * 200, "rain in the open");
    int rained = 0;
    for (const Roof& r : test.roofs)
    {
        rained += rainmap::rainsAt(r.under) ? 1 : 0;
        if (dryEyes < 10)
        {
            ++dryEyes;
            const rain::Count c = rain::count(r.under);
            sayWrong(c);
            shown += c.shown;
            wrong += c.wrong;
            edge += c.edge;
            lowest = za::min(lowest, c.lowest);
        }
    }
    Con_Printf(
        "weather_test: %d drops from %d open places and %d under roofs: %d under a roof, %d within a cell of its edge, the "
        "lowest %.1f over where it lands; %d roofs\n",
        shown,
        open,
        dryEyes,
        wrong,
        edge,
        static_cast<double>(lowest),
        static_cast<int>(test.roofs.size()));
    check(!test.roofs.empty(), "a roof found");
    check(rained == 0, "no rain under any roof");
    check(wrong == 0 && lowest > -0.1f, "no drop under a roof or through the ground");
}

// The next roof blown open (the server's command: a moment later); false: no more.
[[nodiscard]] bool blow()
{
    if (test.tries >= 12 || static_cast<za::SizeT>(test.tries * 3) >= test.roofs.size())
    {
        return false;
    }
    test.blown             = test.roofs[static_cast<za::SizeT>(test.tries++ * 3)];
    const glm::vec3 middle = test.blown.top - glm::vec3{0.f, 0.f, test.blown.thick * 0.5f};
    Cbuf_AddText(va("vr_test_carve_world sphere 60 8 2 %.1f %.1f %.1f\n",
                    static_cast<double>(middle.x),
                    static_cast<double>(middle.y),
                    static_cast<double>(middle.z)));
    return true;
}

// The gusts as the weather's line asks: many drawn at once.
void gustsDrawn()
{
    weather::Weather w = weather::now();
    w.gust             = 0.8f;
    w.gustMin          = 3.f;
    w.gustMax          = 9.f;
    w.gustLength       = 4.f;
    w.gustTurn         = 30.f;
    weather::set(w);
    gusts::Gust lo = gusts::sample(), hi = lo;
    for (int i = 0; i < 400; ++i)
    {
        const gusts::Gust g = gusts::sample();
        lo.start            = za::min(lo.start, g.start);
        hi.start            = za::max(hi.start, g.start);
        lo.length           = za::min(lo.length, g.length);
        hi.length           = za::max(hi.length, g.length);
        lo.share            = za::min(lo.share, g.share);
        hi.share            = za::max(hi.share, g.share);
        lo.turn             = za::min(lo.turn, g.turn);
        hi.turn             = za::max(hi.turn, g.turn);
    }
    Con_Printf("weather_test: 400 gusts: %.1f to %.1f s between, %.1f to %.1f s long, strength %.2f to %.2f, %.0f to %.0f degrees off\n",
               lo.start,
               hi.start,
               static_cast<double>(lo.length),
               static_cast<double>(hi.length),
               static_cast<double>(lo.share * w.gust),
               static_cast<double>(hi.share * w.gust),
               static_cast<double>(lo.turn),
               static_cast<double>(hi.turn));
    check(lo.start >= 3.0 && hi.start <= 9.0 && hi.start - lo.start > 5.0, "gusts: the pauses in their range, all over it");
    check(lo.length >= 4.f * gusts::LENGTH_LEAST - 0.01f && hi.length <= 4.f * gusts::LENGTH_MOST + 0.01f &&
              hi.length - lo.length > 2.f,
          "gusts: the lengths in theirs");
    check(lo.share >= gusts::SHARE_LEAST && hi.share <= 1.f && hi.share - lo.share > 0.3f, "gusts: the strengths in theirs");
    check(lo.turn >= -30.f && hi.turn <= 30.f && hi.turn - lo.turn > 45.f, "gusts: the ways in theirs");
}

// What the shaders make of the frame's data (QVR_WIND_GLSL's QvrGust) at `p`.
[[nodiscard]] glm::vec2 shaderGust(const float d[6][4], const glm::vec2& p)
{
    glm::vec2 sum{0.f};
    for (int i = 0; i < 2 && d[0][2] != 0.f; ++i)
    {
        const float* const a    = d[1 + i * 2];
        const float* const b    = d[2 + i * 2];
        const float        late = (p.x - d[0][0]) * b[0] + (p.y - d[0][1]) * b[1];
        sum += glm::vec2{a[0], a[1]} * gusts::shape((a[2] - za::clamp(late, -d[0][2], d[0][2])) * a[3]);
    }
    return sum;
}

// A frame of a gust: the same for the shaders as for the rain, the dust and the sound.
void gustWatched()
{
    float d[6][4];
    VR_WindFrame(d);
    const glm::vec2 middle{d[0][0], d[0][1]};
    for (int i = 0; i < 5; ++i)
    {
        const float     k = static_cast<float>(i - 2) * 900.f;
        const glm::vec2 p = middle + glm::vec2{k, -0.7f * k};
        test.gustApart    = za::max(test.gustApart, glm::length(shaderGust(d, p) - gusts::at(p)));
    }
    const glm::dvec2 far = gusts::carried(middle);
    const double     now = static_cast<double>(d[5][2]);
    const double     dt  = now - test.gustTime;
    if (test.gustTime > 0.0)
    {
        test.gustSum += glm::dvec2{(gusts::at(middle) + test.gustWas) * 0.5f} * dt;
    }
    else
    {
        test.gustFrom = far;
    }
    test.gustWas  = gusts::at(middle);
    test.gustTime = now;
    test.gustFar  = far - test.gustFrom;
    if (gusts::strongNow() > test.gustMost)
    {
        test.gustMost = gusts::strongNow();
    }
}

// The four textures he measured (2026-12-20), by the height under which each 15th of their texels lie: at the slider's
// BEST each stands at the level he liked (rock3_2 a little under it), drier below it, dry at 0, flooded at 1.
void puddles()
{
    constexpr int TEXELS = 4096;
    struct Ground
    {
        const char* name;
        int         steps[16];
        float       from, to;
    };
    constexpr Ground grounds[4] = {
        {"qvr_hubstone2", {128, 131, 162, 192, 203, 209, 212, 215, 218, 220, 223, 225, 228, 231, 236, 255}, 0.60f, 0.70f},
        {"woodflr1_2", {53, 106, 121, 124, 126, 128, 129, 130, 132, 133, 134, 135, 136, 138, 141, 160}, 0.40f, 0.45f},
        {"wswamp2_1", {53, 59, 82, 93, 101, 106, 110, 114, 118, 121, 125, 128, 132, 136, 141, 169}, 0.26f, 0.39f},
        {"rock3_2", {12, 37, 46, 52, 57, 62, 66, 69, 73, 77, 81, 85, 90, 96, 103, 128}, 0.24f, 0.34f},
    };
    za::Vector<byte> rgba;
    for (const Ground& g : grounds)
    {
        rgba.clear();
        rgba.resize(static_cast<za::SizeT>(TEXELS) * 4, 0);
        for (int i = 0; i < TEXELS; ++i)
        {
            const float u  = 15.f * static_cast<float>(i) / static_cast<float>(TEXELS);
            const int   k  = static_cast<int>(u);
            const float lo = static_cast<float>(g.steps[k]), hi = static_cast<float>(g.steps[k + 1]);
            rgba[static_cast<za::SizeT>(i) * 4 + 3] = static_cast<byte>(lo + (hi - lo) * (u - static_cast<float>(k)) + 0.5f);
        }
        float out[4];
        VR_PuddleLevels(rgba.data(), TEXELS, out);
        const puddles::Levels l{out[0], out[1], out[2], out[3]};
        float                 wet[5]{};
        for (int v = 0; v < 5; ++v)
        {
            const float level = puddles::levelAt(l,
                                                 v == 0 ? 0.f
                                                        : (v == 1 ? 0.3f : (v == 2 ? puddles::BEST : (v == 3 ? 0.8f : 1.f))));
            for (int i = 0; i < TEXELS && level > 0.f; ++i)
            {
                wet[v] += puddles::wetness(static_cast<float>(rgba[static_cast<za::SizeT>(i) * 4 + 3]) / 255.f, level, 0.5f) /
                          static_cast<float>(TEXELS);
            }
        }
        Con_Printf("weather_test: puddles on %s: level %.3f at %.2f (he liked %.2f to %.2f); %.2f %.2f %.2f %.2f %.2f wet at 0, 0.3, 0.61, 0.8, 1\n",
                   g.name,
                   static_cast<double>(l.best),
                   static_cast<double>(puddles::BEST),
                   static_cast<double>(g.from),
                   static_cast<double>(g.to),
                   static_cast<double>(wet[0]),
                   static_cast<double>(wet[1]),
                   static_cast<double>(wet[2]),
                   static_cast<double>(wet[3]),
                   static_cast<double>(wet[4]));
        check(l.best > g.from && l.best < g.to, "Puddles stands at the texture's best level");
        check(wet[0] == 0.f && wet[1] < 0.2f && wet[2] > 0.2f && wet[2] < 0.5f && wet[3] > wet[2] + 0.1f && wet[4] > 0.85f,
              "Puddles runs from dry to flooded");
    }
}

// The shader's WetReach (vr_glsl_wet.h), on level ground at p.
[[nodiscard]] float hash(const glm::vec2& p)
{
    glm::vec3 p3 = glm::fract(glm::vec3{p.x, p.y, p.x} * 0.1031f);
    p3 += glm::dot(p3, glm::vec3{p3.y, p3.z, p3.x} + 33.33f);
    return glm::fract((p3.x + p3.y) * p3.z);
}

[[nodiscard]] float noise(const glm::vec2& p)
{
    const glm::vec2 i = glm::floor(p);
    glm::vec2       f = p - i;
    f                 = f * f * (3.f - 2.f * f);
    return glm::mix(glm::mix(hash(i), hash(i + glm::vec2{1.f, 0.f}), f.x),
                    glm::mix(hash(i + glm::vec2{0.f, 1.f}), hash(i + glm::vec2{1.f}), f.x),
                    f.y);
}

[[nodiscard]] float reachAt(const glm::vec3& at)
{
    const glm::vec2 q = glm::vec2{at} + at.z * glm::vec2{0.61f, 0.47f};
    const glm::vec2 y{q.y, q.x};
    glm::vec3       p = at;
    p += glm::vec3{(glm::vec2{noise(q / 26.f), noise(y / 26.f + 37.f)} - 0.5f) * 26.f +
                       (glm::vec2{noise(q / 8.f), noise(y / 8.f + 71.f)} - 0.5f) * 9.f,
                   0.f};
    const float     cell = rainmap::stats().cell;
    const glm::vec3 m    = rainmap::cellMiddle(p);
    const glm::vec2 t    = (glm::vec2{p} - glm::vec2{m}) / cell;
    const glm::vec2 to{t.x < 0.f ? -cell : cell, t.y < 0.f ? -cell : cell};
    const glm::vec2 k   = glm::abs(t);
    const auto      wet = [&](const float dx, const float dy)
    {
        rainmap::Fall   f;
        const glm::vec3 c = onFall(glm::vec3{m.x + dx, m.y + dy, at.z}, at.z + 14.f);
        return rainmap::fallAt(c, f) && c.z >= f.bottom ? 1.f : 0.f;
    };
    const float r   = glm::mix(glm::mix(wet(0.f, 0.f), wet(to.x, 0.f), k.x),
                               glm::mix(wet(0.f, to.y), wet(to.x, to.y), k.x),
                               k.y);
    const auto  tap = [&](const float dx, const float dy)
    {
        rainmap::Fall   f;
        const glm::vec3 c = onFall(glm::vec3{p.x + dx, p.y + dy, at.z}, at.z + 14.f);
        return rainmap::fallAt(c, f) && c.z >= f.bottom ? 1.f : 0.f;
    };
    return (2.f * r + tap(12.f, 0.f) + tap(-12.f, 0.f) + tap(0.f, 12.f) + tap(0.f, -12.f)) / 6.f;
}

// The floors under the roofs: wet only near where the rain falls, and not through a wall.
void edges()
{
    int looked = 0, wet = 0, through = 0, spilt = 0;
    for (const Roof& r : test.roofs)
    {
        for (int i = 0; i < 33 * 33; ++i)
        {
            const glm::vec3 from = r.under + glm::vec3{static_cast<float>(i % 33 - 16) * 6.f,
                                                       static_cast<float>(i / 33 - 16) * 6.f,
                                                       0.f};
            if (worldtrace::line(r.under, from) < 1.f)
            {
                continue;
            }
            const float     down  = worldtrace::line(from, from - glm::vec3{0.f, 0.f, 400.f}) * 400.f;
            const glm::vec3 floor = from - glm::vec3{0.f, 0.f, down - 0.5f};
            if (down >= 400.f || rainmap::rainsAt(floor + glm::vec3{0.f, 0.f, 2.f}))
            {
                continue;
            }
            ++looked;
            if (reachAt(floor) < 0.4f) // (below it: at most damp)
            {
                continue;
            }
            ++wet;
            bool open = false, any = false;
            for (int k = 0; k < 16 * 4 && !open; ++k)
            {
                const float     a  = static_cast<float>(k % 16) * 0.39269908f;
                const glm::vec3 up = floor + glm::vec3{0.f, 0.f, 8.f};
                const glm::vec3 to = up + glm::vec3{za::cos(a), za::sin(a), 0.f} * (8.f + 9.f * static_cast<float>(k / 16));
                const bool rained = rainmap::rainsAt(to);
                any               = any || rained;
                open              = rained && worldtrace::line(up, to) >= 1.f;
            }
            spilt += any ? 0 : 1;
            through += any && !open ? 1 : 0;
        }
    }
    Con_Printf("weather_test: %d places on floors under roofs: %d wet at the rain's edge, %d of them through a wall, %d with no rain near\n",
               looked,
               wet,
               through,
               spilt);
    check(looked > 100 && spilt * 50 <= looked, "under a roof wet only near the rain");
    check(through * 100 <= looked, "... and dry behind the walls");
}

void stand(const glm::vec3& at)
{
    Cbuf_AddText(va("god 1;noclip 1;setpos %.1f %.1f %.1f\n",
                    static_cast<double>(at.x),
                    static_cast<double>(at.y),
                    static_cast<double>(at.z)));
    test.started = cl.time;
    test.wetAt   = 0.0;
}

} // namespace

// The first such place of the grid.
bool openPlace(glm::vec3& at)
{
    for (int i = 0; i < GRID * GRID; ++i)
    {
        const glm::vec3 high = gridHigh(static_cast<float>(i % GRID) + 0.5f, static_cast<float>(i / GRID) + 0.5f);
        rainmap::Fall   f;
        if (!rainmap::fallAt(high, f) || f.liquid || f.top - f.bottom < 200.f)
        {
            continue;
        }
        at         = onFall(high, f.bottom + 40.f);
        bool clear = true;
        for (int k = 0; k < 8; ++k)
        {
            const float     a  = static_cast<float>(k) * 0.78539816f;
            const glm::vec3 to = at + glm::vec3{za::cos(a), za::sin(a), 0.f} * 64.f;
            clear              = clear && rainmap::rainsAt(to) && worldtrace::line(at, to) >= 1.f;
        }
        if (clear)
        {
            return true;
        }
    }
    return false;
}

bool dryPlace(glm::vec3& at)
{
    za::Vector<Roof> roofs;
    findRoofs(roofs, GRID * GRID); // (a slanting rain comes in under the small ones)
    for (const Roof& r : roofs)
    {
        bool dry = true;
        for (int k = 0; k < 8; ++k)
        {
            const float a = static_cast<float>(k) * 0.78539816f;
            dry           = dry && !rainmap::rainsAt(r.under + glm::vec3{za::cos(a), za::sin(a), 0.f} * 60.f);
        }
        if (dry && !rainmap::rainsAt(r.under + glm::vec3{0.f, 0.f, 20.f}) &&
            !worldtrace::isLiquid(worldtrace::clientLiquidContents(r.under - glm::vec3{0.f, 0.f, 40.f})))
        {
            at = r.under - glm::vec3{0.f, 0.f, 50.f}; // (the hands below the ceiling too)
            return true;
        }
    }
    return false;
}

namespace
{

void standOut()
{
    glm::vec3  at;
    const bool found = openPlace(at);
    check(found, "a place in the open");
    if (found)
    {
        stand(at);
    }
}

void standUnder()
{
    glm::vec3  at;
    const bool found = dryPlace(at);
    check(found, "a dry room");
    if (found)
    {
        stand(at);
    }
}

// Whether a taken torch's light is among the mirrored ones' lamps, at the torch.
void torchThere(const char* what)
{
    float off = 1e9f, away = 0.f;
    for (int i = 0; i < wetlights::count(); ++i)
    {
        const wetlights::View v = wetlights::view(i);
        if (v.taken && v.entity > 0)
        {
            const glm::vec3 torch = geom::vec(cl_entities[v.entity].origin);
            off                   = za::min(off, glm::distance(v.at, torch));
            away                  = glm::distance(torch, geom::vec(r_refdef.vieworg));
        }
    }
    Con_Printf("weather_test: the taken torch %.0f units off you, its light %.0f off it\n",
               static_cast<double>(away),
               static_cast<double>(off));
    check(off < 40.f, what);
}

void finish()
{
    weatherstudio::show(false);
    weather::useFile(nullptr);
    weather::reload();
    Cvar_SetValueQuick(&vr_rain, test.players);
    test.step = 0;
    test.roofs.clear();
    test.tally.verdict(testName);
}

// A widget clicked; true when it is done.
[[nodiscard]] bool clicked(const char* name)
{
    bool found = false;
    if (!weatherstudio::click(name, found))
    {
        return false;
    }
    if (!found)
    {
        Con_Printf("weather_test: no widget \"%s\"\n", name);
    }
    return true;
}

void test_f()
{
    if (!onMap())
    {
        Con_Printf("vr_weather_test: a map of your own first\n");
        testkit::Tally t;
        t.check(false, testName, "no map");
        t.verdict(testName);
        return;
    }
    ModeTest mode = ZA_MOVE(test.mode);
    test          = Test{};
    test.mode     = ZA_MOVE(mode);
    test.players  = vr_rain.value;
    test.step     = 1;
    Cvar_SetValueQuick(&vr_rain, 1.f);
}

} // namespace

namespace
{
void modeFrame(); // (vr_weathermode_test, below)
} // namespace

void frame()
{
    modeFrame();
    if (test.step == 0)
    {
        return;
    }
    if (!onMap())
    {
        check(false, "the map went");
        finish();
        return;
    }
    const int f = test.frames++;
    switch (test.step)
    {
        case 1:
            data();
            next();
            break;
        case 2: // (the rain map made for this slant)
            if ((f > 20 && rainmap::ready() && rainmap::stats().waiting == 0) || f > LONGEST)
            {
                const rainmap::Stats& s = rainmap::stats();
                Con_Printf("weather_test: the rain map: %d x %d cells of %.1f units in %.1f ms, its light in %.1f ms\n",
                           s.nx,
                           s.ny,
                           static_cast<double>(s.cell),
                           s.bakeMs,
                           s.lightMs);
                check(rainmap::ready(), "the rain map made");
                check(s.bakeMs + s.lightMs < 500.0, "made in under half a second");
                check(s.mainMs + s.lightMs < 100.0, "... under a tenth of one on the main thread");
                check(rainmap::bakeDiffers() == 0, "the tiles' cells the same as column by column");
                check(rainmap::reachWrong() == 0, "each cell's reach leaves out no cell near it");
                check(rain::lastDrops() > 0, "drops drawn");
                shelter();
                gustsDrawn();
                puddles();
                edges();
                next();
                test.step = 20;
            }
            break;
        case 20: // a gust, from its start to its end: one blown now, the map's shortest pause before it
            if (f == 0)
            {
                weather::Weather w = weather::now();
                w.gust             = 1.f;
                w.gustMin = w.gustMax = 1.f;
                w.gustLength          = 2.f;
                weather::set(w);
                test.gustBegan = gusts::count();
                break;
            }
            if (f == 2)
            {
                gusts::blowNow();
            }
            if (f > 2)
            {
                gustWatched();
            }
            if (gusts::strongNow() > 0.55f && !test.gustShelter)
            {
                Con_Printf("weather_test: in a gust of %.2f:\n", static_cast<double>(gusts::strongNow()));
                test.gustShelter = true;
                test.roofs.clear();
                shelter();
            }
            if (gusts::count() - test.gustBegan >= 2.0 || f > LONGEST * 3)
            {
                Con_Printf("weather_test: %d gusts watched, the strongest %.2f; the shaders' apart by %.4f; carried %.3f, summed %.3f\n",
                           static_cast<int>(gusts::count() - test.gustBegan),
                           static_cast<double>(test.gustMost),
                           static_cast<double>(test.gustApart),
                           glm::length(test.gustFar),
                           glm::length(test.gustSum));
                check(gusts::count() - test.gustBegan >= 2.0, "gusts: they come");
                check(test.gustMost >= gusts::SHARE_LEAST * 0.95f && test.gustMost <= 1.f,
                      "gusts: as strong as they should be");
                check(test.gustShelter, "gusts: the rain looked at in one");
                check(test.gustApart < 0.005f, "gusts: the same for the shaders, the rain, the dust and the sound");
                check(glm::length(test.gustFar - test.gustSum) < 0.02 + 0.02 * glm::length(test.gustSum),
                      "gusts: what they carry is what blew");
                data();
                standOut();
                next();
                test.step = 3;
            }
            break;
        case 3: // in the open, a torch in the hand
            if (f == 0)
            {
                drips::clear(); // (the gust before this was watched in the rain: from dry)
            }
            if (f == 5)
            {
                Cbuf_AddText("vr_physics_spawn light_torch_small_walltorch 48 0\n");
            }
            if (f == 30)
            {
                Cbuf_AddText("vr_test_walltorch_shot 24\n");
            }
            if (f == 60)
            {
                torchThere("a torch just taken mirrored where it is");
            }
            test.wetAt = drips::ownWet() > 0.4f && test.wetAt == 0.0 ? cl.time - test.started : test.wetAt;
            if (f > 60 && (cl.time - test.started > 12.0 || test.wetAt > 0.0))
            {
                const float wet = drips::ownWet();
                Con_Printf("weather_test: in the rain: %.2f wet after %.1f s\n",
                           static_cast<double>(wet),
                           cl.time - test.started);
                check(wet > 0.4f && wet < 0.75f, "wet in the rain, less than from a swim");
                check(test.wetAt > 3.0, "... over some seconds");
                torchThere("a taken torch mirrored where it is");
                standUnder();
                next();
            }
            break;
        case 4:
            if (f == 600)
            {
                Cbuf_AddText("vr_drips_info;vr_rain_info\n");
            }
            if (f > 10 && (drips::ownWet() <= 0.f || f > 700))
            {
                Con_Printf("weather_test: under a roof: %.2f wet after %.1f s\n",
                           static_cast<double>(drips::ownWet()),
                           cl.time - test.started);
                check(drips::ownWet() <= 0.f && cl.time - test.started < 10.0, "dry again soon under a roof");
                standOut();
                next();
            }
            break;
        case 5: // the rain off: nothing gets wet
            if (f == 1)
            {
                Cvar_SetValueQuick(&vr_rain, 0.f);
            }
            if (f == 100)
            {
                check(drips::ownWet() <= 0.f, "Rain off: nothing gets wet in the open");
                Cvar_SetValueQuick(&vr_rain, 1.f);
                next();
            }
            break;
        case 6: // (the map is made again)
            if ((f > 20 && rainmap::ready() && rainmap::stats().waiting == 0) || f > LONGEST)
            {
                next();
            }
            break;
        case 7:
            check(blow(), "a roof to blow open");
            next();
            break;
        case 8:
            if (f < 20 || (rainmap::stats().waiting > 0 && f < LONGEST))
            {
                break;
            }
            if (!rainmap::rainsAt(test.blown.under) && blow())
            {
                test.frames = 0; // (that roof had more under it: another)
                break;
            }
            Con_Printf(
                "weather_test: the hole at %.0f %.0f %.0f: rain through it, %d cells traced again, the worst frame %.2f ms (carves %.2f, "
                "brushes %.2f, traces %.2f)\n",
                static_cast<double>(test.blown.top.x),
                static_cast<double>(test.blown.top.y),
                static_cast<double>(test.blown.top.z),
                rainmap::stats().retraced,
                rainmap::stats().worstMs,
                rainmap::stats().worstPart[0],
                rainmap::stats().worstPart[1],
                rainmap::stats().worstPart[2]);
            check(rainmap::rainsAt(test.blown.under), "rain through the hole");
            // (wall time: one may be another program's; 45 ms once on a loaded machine, 0.9 alone)
            check(rainmap::stats().slowFrames <= 3, "its work spread over the frames");
            Cvar_SetValueQuick(&vr_rain, 0.f);
            next();
            break;
        case 9: // (the wind alone looks round by its own traces, a few a look)
            if (f >= 30 && (windsound::now().files == 0 || windsound::now().voices > 0 || f > LONGEST))
            {
                check(!weather::raining() && !weather::mapWanted() && weather::wetGate() == 0.f &&
                          rain::lastDrops() == 0 && rain::lastSplashes() == 0,
                      "off: nothing drawn");
                check(rainsound::now().voices == 0, "off: nothing heard");
                const windsound::Now& s = windsound::now();
                Con_Printf("weather_test: the wind without rain: %d sound files, %d voices, open %.2f\n",
                           s.files,
                           s.voices,
                           static_cast<double>(s.open));
                check(s.files == 0 || s.voices > 0, "the rain off: the wind still heard");
                Cvar_SetValueQuick(&vr_rain, 1.f);
                next();
            }
            break;
        case 10: // (the map is made again by the job, its light over some frames)
            if ((f >= 60 && rain::lastDrops() > 0 && (rainsound::now().files == 0 || rainsound::now().voices > 0)) ||
                f > LONGEST)
            {
                check(rain::lastDrops() > 0, "on again: drops drawn");
                const rainsound::Now& s = rainsound::now();
                Con_Printf("weather_test: %d sound files, %d voices, open %.2f, roof %.2f\n",
                           s.files,
                           s.voices,
                           static_cast<double>(s.open),
                           static_cast<double>(s.roof));
                check(s.files == 0 || s.voices > 0, "on again: heard");
                if (VR_IsActive())
                {
                    Con_Printf("weather_test: the Weather Studio is for the flat screen: not tried\n");
                    finish();
                    return;
                }
                weatherstudio::show(true);
                test.before = weather::now();
                next();
            }
            break;
        case 11:
            if (f == 0)
            {
                check(weatherstudio::open(), "the studio open");
            }
            if (f > 5 && clicked("Light Rain"))
            {
                check(weather::now().rain == 1.f && weather::now().angle == 0.f, "Light Rain pressed: live");
                next();
            }
            break;
        case 12:
            if (clicked("Undo"))
            {
                check(weather::same(weather::now(), test.before), "Undo pressed: as it was");
                check(!weather::hasEntry(), "nothing written without Save");
                next();
            }
            break;
        case 13:
            if (clicked("Save for This Map"))
            {
                check(weather::ownEntry(), "Save for This Map pressed: written");
                weather::set(weather::Weather{});
                weather::reload();
                check(weather::same(weather::now(), test.before), "... and read again the same");
                next();
            }
            break;
        case 14:
            if (clicked("Save for the Campaign"))
            {
                check(weather::find(weather::campaign(), "*") != nullptr, "Save for the Campaign pressed: written");
                int dry = 0, wet = 0;
                weatherstudio::mapCounts(dry, wet);
                check(wet > 0, "the map from above drawn");
                weather::forget(true);
                weather::forget(false);
                finish();
            }
            break;
        default:
            finish();
            break;
    }
    if (test.step != 0 && test.frames > LONGEST * 2)
    {
        check(false, "stuck");
        finish();
    }
}

// vr_weathermode_test (weathermode, his request 2026-12-21): Weather Effects' four choices and the random weather's
// seed, on the map loaded: the draw the same for the same seed and map, varied over seeds and maps (clear about a third);
// on a map with weather of its own Authored + Random and Authored Only both give its own, Always Random a draw; on one
// without, Authored + Random a draw (none in a test session without a seed) and Authored Only none; Off: no rain or
// storm. `vr_weathermode_test report`: one "weathermode:" line of what is here (mp_test's weathermode compares them).
namespace
{

constexpr const char* modeTestName = "weathermode_test";


void modeCheck(const bool ok, const char* what)
{
    test.mode.tally.check(ok, modeTestName, what);
}

void modeReport()
{
    const weather::Weather& w = weather::now();
    Con_Printf(
        "weathermode: map=%s mode=%d random=%d name=%s seed=%u rain=%.2f wind=%.2f winddir=%.0f gust=%.2f "
        "lightning=%.2f wet=%.2f puddles=%.2f raining=%d stormy=%d\n",
        weather::map(),
        static_cast<int>(vr_rain.value),
        weather::randomNow() ? 1 : 0,
        weather::randomNow() ? weather::randomName() : "-",
        static_cast<unsigned>(weather::randomSeed()),
        static_cast<double>(w.rain),
        static_cast<double>(w.wind),
        static_cast<double>(w.windDir),
        static_cast<double>(w.gust),
        static_cast<double>(w.lightning),
        static_cast<double>(w.wet),
        static_cast<double>(w.puddles),
        weather::raining() ? 1 : 0,
        lightning::stormy() ? 1 : 0);
}

// The draws alone: no map needed.
void modeDraws()
{
    using weather::Weather;
    Weather     a, b;
    const char* na = weather::pick(4242u, "e1m3", a);
    const char* nb = weather::pick(4242u, "e1m3", b);
    modeCheck(na != nullptr && nb != nullptr && !strcmp(na, nb) && weather::same(a, b),
              "the same seed and map: the same weather");
    int           clear = 0, kinds = 0, storms = 0;
    const char*   seen[16]{};
    constexpr int SEEDS = 600;
    for (int s = 1; s <= SEEDS; s++)
    {
        Weather     w;
        const char* n = weather::pick(static_cast<za::U32>(s) * 7919u, "e1m3", w);
        clear += n && !strcmp(n, "clear") && w.rain == 0.f && w.lightning == 0.f ? 1 : 0;
        storms += w.lightning > 0.f ? 1 : 0;
        bool known = false;
        for (int k = 0; k < kinds; k++)
        {
            known = known || (n && !strcmp(seen[k], n));
        }
        if (n && !known && kinds < 16)
        {
            seen[kinds++] = n;
        }
    }
    Con_Printf("weathermode_test: %d seeds on e1m3: %d kinds, %d clear, %d with a storm\n", SEEDS, kinds, clear, storms);
    modeCheck(kinds >= 6, "other seeds: other kinds of weather (6 or more of the 7)");
    modeCheck(clear > SEEDS / 4 && clear < SEEDS * 45 / 100, "clear about a third of the time");
    modeCheck(storms > 0, "storms among them");
    int differ = 0;
    for (const char* m : {"e1m2", "e1m4", "e1m5", "e1m6", "e2m1", "e2m5", "e3m2", "e4m1", "start", "dm3"})
    {
        Weather w;
        weather::pick(4242u, m, w);
        differ += weather::same(w, a) ? 0 : 1;
    }
    modeCheck(differ >= 7, "the same seed, other maps: other weather");
}

void modeFinish()
{
    Cvar_SetValueQuick(&vr_rain, test.mode.players);
    Cvar_SetValueQuick(&vr_weather_seed, test.mode.seed);
    test.mode.step = 0;
    test.mode.tally.verdict(modeTestName);
}

void modeTest_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "report"))
    {
        modeReport();
        return;
    }
    glm::vec3 at;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "open")) // (pictures: a place in the open, the rain map made)
    {
        const bool found = openPlace(at);
        if (found)
        {
            Cbuf_InsertText(va("god 1;noclip 1;setpos %.1f %.1f %.1f -8 %s 0\n",
                               static_cast<double>(at.x),
                               static_cast<double>(at.y),
                               static_cast<double>(at.z),
                               Cmd_Argc() > 2 ? Cmd_Argv(2) : "0"));
        }
        Con_Printf("weathermode: %s\n", found ? "stood in the open" : "no place in the open here");
        return;
    }
    if (!onMap())
    {
        testkit::Tally t;
        t.check(false, modeTestName, "a map of your own first");
        t.verdict(modeTestName);
        return;
    }
    test.mode         = ModeTest{};
    test.mode.players = vr_rain.value;
    test.mode.seed    = vr_weather_seed.value;
    test.mode.step    = 1;
    modeDraws();
}

// Each step sets a choice, the next frame (weather::frame has picked again by then) looks.
void modeFrame()
{
    if (test.mode.step == 0)
    {
        return;
    }
    if (!onMap())
    {
        modeCheck(false, "the map went");
        modeFinish();
        return;
    }
    const weather::Entry* own = weather::find(weather::campaign(), weather::map());
    const weather::Entry* all = weather::find(weather::campaign(), "*");
    const weather::Entry* e   = own ? own : all;
    weather::Weather      drawn;
    const za::U32         seed = 777u;
    switch (test.mode.step++)
    {
        case 1:
            Cvar_SetValueQuick(&vr_rain, 2.f);
            break;
        case 2:
            modeReport();
            modeCheck(!weather::randomNow() && (e ? weather::same(weather::now(), e->weather)
                                                  : weather::same(weather::now(), weather::Weather{})),
                      e ? "Authored Only: the map's own weather" : "Authored Only, no weather of its own: none");
            Cvar_SetValueQuick(&vr_weather_seed, 0.f);
            Cvar_SetValueQuick(&vr_rain, 1.f);
            break;
        case 3:
            modeReport();
            if (e)
            {
                modeCheck(!weather::randomNow() && weather::same(weather::now(), e->weather),
                          "Authored + Random: the map's own weather wins");
            }
            else
            {
                modeCheck(!weather::randomNow() && weather::same(weather::now(), weather::Weather{}),
                          "Authored + Random in a test session without a seed: none (the tests' maps as before)");
            }
            Cvar_SetValueQuick(&vr_weather_seed, static_cast<float>(seed));
            break;
        case 4:
            modeReport();
            weather::pick(seed, weather::map(), drawn);
            if (e)
            {
                modeCheck(!weather::randomNow() && weather::same(weather::now(), e->weather),
                          "Authored + Random with a seed: still the map's own");
            }
            else
            {
                modeCheck(weather::randomNow() && weather::randomSeed() == seed && weather::same(weather::now(), drawn),
                          "Authored + Random, no weather of its own: the seed's draw");
            }
            Cvar_SetValueQuick(&vr_rain, 3.f);
            break;
        case 5:
            modeReport();
            weather::pick(seed, weather::map(), drawn);
            modeCheck(weather::randomNow() && weather::same(weather::now(), drawn), "Always Random: the seed's draw");
            Cvar_SetValueQuick(&vr_weather_seed, static_cast<float>(seed + 1u));
            break;
        case 6:
            modeReport();
            weather::pick(seed + 1u, weather::map(), drawn);
            modeCheck(weather::randomNow() && weather::randomSeed() == seed + 1u && weather::same(weather::now(), drawn),
                      "the server's seed changes: drawn again");
            Cvar_SetValueQuick(&vr_weather_seed, static_cast<float>(seed));
            break;
        case 7:
        {
            // (a stormy draw: Off must take away its rain and its storm)
            za::U32 stormy = 1u;
            while (stormy < 5000u && (weather::pick(stormy, weather::map(), drawn), drawn.lightning <= 0.f))
            {
                stormy++;
            }
            Cvar_SetValueQuick(&vr_weather_seed, static_cast<float>(stormy));
            break;
        }
        case 8:
            modeReport();
            modeCheck(weather::randomNow() && weather::now().lightning > 0.f && weather::raining() && lightning::stormy(),
                      "a stormy draw: rain and storm");
            Cvar_SetValueQuick(&vr_rain, 0.f);
            break;
        case 9:
            modeReport();
            modeCheck(!weather::randomNow() && !weather::raining() && !lightning::stormy() && !weather::mapWanted() &&
                          weather::wetGate() == 0.f,
                      "Off: no rain, wet look or storm");
            modeFinish();
            break;
        default:
            modeFinish();
            break;
    }
}

} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_weather_test", test_f);
    Cmd_AddCommand("vr_weathermode_test", modeTest_f);
}

} // namespace qvr::weathertest
