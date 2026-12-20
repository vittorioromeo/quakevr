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

#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Fabs.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "cvars/vr_cvars_misc_r.hpp"
#include "vr_api_host.h"
#include "vr_geom.hpp"
#include "vr_rain.hpp"
#include "vr_rainmap.hpp"
#include "vr_rainsound.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather.hpp"
#include "vr_weatherstudio.hpp"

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

struct Test
{
    int              step{0}, frames{0}, tries{0};
    testkit::Tally   tally;
    za::Vector<Roof> roofs;
    Roof             blown;
    float            players{1.f}; // his vr_rain
    int              clicked{0};
    weather::Weather before;
};
Test test; // seat-shared: one test at a time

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
    w.rain  = 1.f;
    w.angle = 7.f;
    w.wind  = 1.f;
    w.gust  = 0.3f;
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

// The drops counted over places in the open and under roofs.
void shelter()
{
    const qmodel_t& m    = *cl.worldmodel;
    int             open = 0, shown = 0, wrong = 0, edge = 0, dryEyes = 0;
    float           lowest = 1e9f;
    for (int y = 1; y < GRID; ++y)
    {
        for (int x = 1; x < GRID; ++x)
        {
            const glm::vec3 high{m.mins[0] + (m.maxs[0] - m.mins[0]) * static_cast<float>(x) / static_cast<float>(GRID),
                                 m.mins[1] + (m.maxs[1] - m.mins[1]) * static_cast<float>(y) / static_cast<float>(GRID),
                                 m.maxs[2]};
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
            for (float down = 8.f; down <= 40.f && test.roofs.size() < 40; down += 8.f)
            {
                const glm::vec3 ceiling = onFall(high, f.bottom - down);
                if (worldtrace::clientSolid(ceiling))
                {
                    continue;
                }
                const glm::vec3 under = onFall(high, f.bottom - down - 24.f);
                if (worldtrace::line(ceiling, onFall(high, f.bottom - down - 90.f)) >= 1.f)
                {
                    test.roofs.pushBack(Roof{onFall(high, f.bottom), under, down});
                }
                break;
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
    if (!cl.worldmodel || cls.signon != SIGNONS || cls.demoplayback)
    {
        Con_Printf("vr_weather_test: a map of your own first\n");
        testkit::Tally t;
        t.check(false, testName, "no map");
        t.verdict(testName);
        return;
    }
    test         = Test{};
    test.players = vr_rain.value;
    test.step    = 1;
    Cvar_SetValueQuick(&vr_rain, 1.f);
}

} // namespace

void frame()
{
    if (test.step == 0)
    {
        return;
    }
    if (!cl.worldmodel || cls.signon != SIGNONS)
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
                check(rain::lastDrops() > 0, "drops drawn");
                shelter();
                next();
            }
            break;
        case 3:
            check(blow(), "a roof to blow open");
            next();
            break;
        case 4:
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
        case 5:
            if (f >= 30)
            {
                check(!weather::raining() && !weather::mapWanted() && weather::wetGate() == 0.f &&
                          rain::lastDrops() == 0 && rain::lastSplashes() == 0,
                      "off: nothing drawn");
                check(rainsound::now().voices == 0, "off: nothing heard");
                Cvar_SetValueQuick(&vr_rain, 1.f);
                next();
            }
            break;
        case 6: // (the map is made again by the job, its light over some frames)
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
        case 7:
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
        case 8:
            if (clicked("Undo"))
            {
                check(weather::same(weather::now(), test.before), "Undo pressed: as it was");
                check(!weather::hasEntry(), "nothing written without Save");
                next();
            }
            break;
        case 9:
            if (clicked("Save for This Map"))
            {
                check(weather::ownEntry(), "Save for This Map pressed: written");
                weather::set(weather::Weather{});
                weather::reload();
                check(weather::same(weather::now(), test.before), "... and read again the same");
                next();
            }
            break;
        case 10:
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

void registerCommands()
{
    Cmd_AddCommand("vr_weather_test", test_f);
}

} // namespace qvr::weathertest
