// vr_lightning_test.cpp -- the storm's own test (vr_lightning_test.hpp). Ends "lightning_test: N passed, M failed".

#include "vr_lightning_test.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "glquake.h"
#include "render.h"
#include "console.h"
#include "cvar.h"

#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "vr_api_host.h"
#include "vr_api_render.h"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_glsl_flash.h"
#include "vr_lightning.hpp"
#include "vr_rainmap.hpp"
#include "vr_testkit.hpp"
#include "vr_thundersound.hpp"
#include "vr_weather.hpp"
#include "vr_weather_test.hpp"
#include "vr_weatherstudio.hpp"

#include <string.h>

namespace qvr::lightningtest
{
namespace
{

constexpr const char* testName = "lightning_test";
constexpr const char* testFile = "data/lightning_test.txt";
constexpr int         LONGEST  = 900;  // frames waited for anything
constexpr int         ROW      = 3000; // strikes drawn
constexpr float       KM       = 0.6f; // how far off the watched ones are: near, its thunder 1.8 s after

struct Test
{
    int            step{0}, frames{0};
    testkit::Tally tally;
    float          rain{1.f}, flashes{2.f}; // his own settings
    int            count{0}, claps{0}, voices{0};
    double         struck{0.0}, heard{0.0};
    float          most{0.f}, was{0.f};
    bool           rising{false};
    int            rises{0};
    bool           seen{false}; // looked at once, at its height
    glm::vec3      open{0.f}, dry{0.f};
};
mem::ClientScene<Test> scene{"lightning test"}; // one test at a time, of the map it is asked on
[[nodiscard]] Test&    test()
{
    return scene.get();
}

void check(const bool ok, const char* what)
{
    test().tally.check(ok, testName, what);
}

void next()
{
    ++test().step;
    test().frames = 0;
}

// A model's light with the flash on it, standing at `at`.
void lightAt(const glm::vec3& at, float light[3])
{
    entity_t e{};
    geom::store(at, e.origin);
    VR_LightningModel(&e, light);
}

// The frame data as the shaders get it; whether any of it is not 0.
struct Data
{
    float flash[3][4];
    float bolt[QVR_BOLT_SEGMENTS][4];
};
[[nodiscard]] bool told(Data& d)
{
    memset(&d, 0, sizeof(d));
    VR_LightningFrame(d.flash, d.bolt);
    bool any = false;
    for (const auto& row : d.flash)
    {
        for (const float v : row)
        {
            any = any || v != 0.f;
        }
    }
    return any;
}

[[nodiscard]] weather::Weather storm()
{
    weather::Weather w;
    w.lightning  = 1.f;
    w.flashMin   = 280.f; // (none of its own while the asked ones are watched)
    w.flashMax   = 300.f;
    w.strikeNear = 0.4f;
    w.strikeFar  = 4.f;
    w.bolts      = 0.5f;
    return w;
}

void file()
{
    using namespace weather;
    useFile(testFile);
    forget(false);
    forget(true);
    lightning::frame(lightning::time(), "none", false);
    Data d;
    check(!lightning::stormy() && !lightning::lit() && !lightning::wantsMap() && !mapWanted() && !told(d),
          "no line: no storm, no rain's map, nothing for the shaders");
    float light[3] = {0.2f, 0.3f, 0.4f};
    lightAt(glm::vec3{0.f}, light);
    check(light[0] == 0.2f && light[1] == 0.3f && light[2] == 0.4f, "no line: the models' light as it was");
    Weather w   = storm();
    w.thunder   = 1.5f;
    w.lightning = 0.75f;
    set(w);
    check(save(false), "saved");
    set(Weather{});
    reload();
    check(same(now(), w) && now().flashMin == 280.f && now().strikeFar == 4.f && now().thunder == 1.5f,
          "read again the same");
    set(storm());
}

// The most flickers begun in any second of two strikes `apart` seconds from each other.
[[nodiscard]] int mostInASecond(const lightning::Strike& a, const lightning::Strike& b, const double apart)
{
    double at[lightning::PULSES_MOST * 2];
    int    n = 0;
    for (int i = 0; i < a.pulses; ++i)
    {
        at[n++] = static_cast<double>(a.start[i]);
    }
    for (int i = 0; i < b.pulses; ++i)
    {
        at[n++] = apart + static_cast<double>(b.start[i]);
    }
    int most = 0;
    for (int i = 0; i < n; ++i)
    {
        int in = 0;
        for (int k = 0; k < n; ++k)
        {
            in += at[k] >= at[i] && at[k] < at[i] + 1.0 ? 1 : 0;
        }
        most = za::max(most, in);
    }
    return most;
}

void numbers()
{
    weather::Weather w = storm();
    w.flashMin         = 3.f;
    w.flashMax         = 20.f;
    weather::set(w);
    lightning::Strike was   = lightning::drawn(7u, 1u, 0.0);
    int               quick = 0, bolts = 0, counts[lightning::PULSES_MOST + 1]{};
    bool              times = true, kms = true, capped = true, softOne = true, lull = true, bolted = true;
    for (int i = 2; i <= ROW; ++i)
    {
        const lightning::Strike s = lightning::drawn(7u, static_cast<za::U32>(i), was.at);
        times                     = times && s.at - was.at >= 2.99 && s.at - was.at <= 20.01;
        kms                       = kms && s.km >= 0.39f && s.km <= 4.01f;
        quick                     = za::max(quick, mostInASecond(was, s, lightning::APART));
        ++counts[s.pulses];
        bolts += s.bolt ? 1 : 0;
        if (i < 300)
        {
            float before = 0.f;
            int   turns  = 0;
            bool  up     = true;
            for (int k = 0; k < 400; ++k)
            {
                const float t    = static_cast<float>(k) * 0.01f;
                const float full = lightning::shape(s, t, false), soft = lightning::shape(s, t, true);
                capped = capped && full >= 0.f && full <= 1.f && soft >= 0.f && soft <= lightning::SOFT + 1e-4f;
                lull   = lull && (t < 3.5f || full < 0.01f);
                const float end  = s.start[s.pulses - 1] + 0.23f;
                const float bolt = lightning::boltShape(s, t, false), dim = lightning::boltShape(s, t, true);
                bolted = bolted && bolt >= 0.f && bolt <= full + 1e-4f && (t < end || bolt == 0.f) && dim <= soft + 1e-4f;
                if (up != (soft >= before) && za::fabs(soft - before) > 1e-5f)
                {
                    ++turns;
                    up = soft >= before;
                }
                before = soft;
            }
            softOne = softOne && turns == 1;
        }
        was = s;
    }
    Con_Printf("lightning_test: of %d strikes %d with 2 flickers, %d with 3, %d with 4; at most %d in a second; %d bolts\n",
               ROW - 1,
               counts[2],
               counts[3],
               counts[4],
               quick,
               bolts);
    check(times && kms, "each as long after the last and as far off as asked");
    check(counts[0] + counts[1] == 0 && counts[2] > 0 && counts[3] > 0 && counts[4] > 0, "2 to 4 flickers each");
    check(quick <= 3, "never more than 3 flashes in a second, two strikes as near as may be too");
    check(capped && lull, "never over the top, and over soon");
    check(softOne, "Soft: one slow swell, no flicker");
    check(bolted, "the bolt gone 0.2 s after the last flicker, never brighter than the flash");
    check(bolts > ROW * 2 / 5 && bolts < ROW * 3 / 5, "a bolt for half of them, as asked");
    const lightning::Strike a = lightning::after(7u, 1234.5), b = lightning::after(7u, 1234.5),
                            c      = lightning::after(8u, 1234.5);
    lightning::Strike       walked = lightning::drawn(7u, 1u, 0.0);
    for (za::U32 k = 2; walked.at <= 1234.5; ++k)
    {
        walked = lightning::drawn(7u, k, walked.at);
    }
    check(a.at == b.at && a.seed == b.seed && a.at == walked.at && a.at > 1234.5,
          "one who joins late sees the same strikes");
    check(c.at != a.at, "another row, other strikes");
    bool differs = true, all = true;
    int  take = -1, seen[4]{};
    for (int i = 0; i < 400; ++i)
    {
        const int n = thundersound::nextTake(take, static_cast<float>(i * 37 % 100) * 0.01f);
        differs     = differs && n != take && n >= 0 && n < 4;
        take        = n;
        ++seen[n];
    }
    for (const int n : seen)
    {
        all = all && n > 0;
    }
    check(differs && all, "thunder: never the same take twice running, each of them heard");
    check(thundersound::kindOf(0.5f) == 0 && thundersound::kindOf(1.5f) == 1 && thundersound::kindOf(4.f) == 2,
          "thunder: near, between, far");
    weather::set(storm());
}

void stand(const glm::vec3& at)
{
    Cbuf_AddText(va("god 1;noclip 1;setpos %.1f %.1f %.1f\n",
                    static_cast<double>(at.x),
                    static_cast<double>(at.y),
                    static_cast<double>(at.z)));
}

void strike()
{
    test().count  = lightning::count();
    test().claps  = thundersound::now().claps;
    test().voices = 0;
    test().most = test().was = 0.f;
    test().rises             = 0;
    test().rising            = false;
    test().seen              = false;
    test().struck = test().heard = 0.0;
    Cbuf_AddText(va("vr_lightning_strike %.1f 90\n", static_cast<double>(KM)));
}

// Each frame after strike(): the light's most, its flickers, when the thunder came. True once the thunder is there.
[[nodiscard]] bool watched()
{
    const float now = lightning::light().y;
    test().most     = za::max(test().most, now);
    const bool up   = now > test().was + 0.004f;
    test().rises += up && !test().rising ? 1 : 0;
    test().rising = up || (test().rising && now >= test().was);
    test().was    = now;
    if (lightning::count() > test().count && test().struck == 0.0)
    {
        test().struck = lightning::last().at;
    }
    if (thundersound::now().claps > test().claps && test().heard == 0.0)
    {
        test().heard = lightning::time();
    }
    test().voices = za::max(test().voices, thundersound::now().voices);
    return test().heard > 0.0 && lightning::time() - test().struck > 3.0;
}

void finish()
{
    weatherstudio::show(false);
    weather::useFile(nullptr);
    weather::reload();
    Cvar_SetValueQuick(&vr_rain, test().rain);
    Cvar_SetValueQuick(&vr_storm_flashes, test().flashes);
    test().step = 0;
    test().tally.verdict(testName);
}

void test_f()
{
    if (lightning::time() <= 0.0)
    {
        Con_Printf("vr_lightning_test: a map of your own first\n");
        testkit::Tally t;
        t.check(false, testName, "no map");
        t.verdict(testName);
        return;
    }
    test()         = Test{};
    test().rain    = vr_rain.value;
    test().flashes = vr_storm_flashes.value;
    test().step    = 1;
    Cvar_SetValueQuick(&vr_rain, 2.f); // (Authored Only: the storm alone, no random rain; its map of the open sky is its own)
    Cvar_SetValueQuick(&vr_storm_flashes, 2.f);
}

} // namespace

void frame(const bool here)
{
    if (test().step == 0)
    {
        return;
    }
    if (!here)
    {
        check(false, "the map went");
        finish();
        return;
    }
    const int f = test().frames++;
    switch (test().step)
    {
        case 1:
            file();
            numbers();
            next();
            break;
        case 2: // (the map of the open sky made)
            if (f > 20 && rainmap::ready() && rainmap::stats().waiting == 0)
            {
                check(weathertest::openPlace(test().open), "a place in the open");
                check(weathertest::dryPlace(test().dry), "a dry room");
                check(lightning::openAt(test().open) > 0.9f, "the sky reaches the open place");
                check(lightning::openAt(test().dry) == 0.f, "... and not the room");
                stand(test().open);
                next();
            }
            break;
        case 3: // a strike in the open
            if (f == 20)
            {
                strike();
            }
            if (f > 20 && lightning::lit() && lightning::light().y > 0.3f && !test().seen)
            {
                Data d;
                check(told(d) && d.flash[0][3] == 1.f && d.flash[0][1] == lightning::light().y && d.flash[1][3] > 0.f,
                      "the shaders told of it");
                float light[3] = {0.1f, 0.1f, 0.1f}, bright[3] = {1.2f, 1.2f, 1.2f};
                lightAt(test().open, light);
                lightAt(test().open, bright);
                check(light[1] > 0.3f && light[1] <= QVR_FLASH_TOP + 1e-4f, "what you hold lit by it, under the top");
                check(bright[1] == 1.2f, "what is brighter already as it was");
                test().seen = true;
            }
            if (f > 20 && watched())
            {
                Con_Printf(
                    "lightning_test: a strike %.1f km off: light %.2f at most, %d flickers, its thunder %.2f s after; %d files, "
                    "%d voices\n",
                    static_cast<double>(KM),
                    static_cast<double>(test().most),
                    test().rises,
                    test().heard - test().struck,
                    thundersound::now().files,
                    test().voices);
                check(test().seen, "seen at its height");
                check(test().most > 0.3f && test().most <= 0.75f, "as bright as it should be");
                check(test().rises >= 1 && test().rises <= lightning::PULSES_MOST, "its flickers");
                check(za::fabs(static_cast<float>(test().heard - test().struck) - KM / lightning::SOUND_KM_S) < 0.1f,
                      "its thunder as late as it is far");
                check(thundersound::now().kind == 0, "... a near one's crack");
                check(thundersound::now().files == 0 || test().voices > 0, "... heard");
                check(!lightning::lit(), "dark again");
                stand(test().dry);
                next();
            }
            break;
        case 4: // the same in the room
            if (f == 40)
            {
                strike();
            }
            if (f > 40 && lightning::lit() && lightning::light().y > 0.3f && !test().seen)
            {
                float light[3] = {0.1f, 0.1f, 0.1f};
                lightAt(test().dry, light);
                check(light[1] == 0.1f, "under a roof what you hold stays dark");
                test().seen = true;
            }
            if (f > 40 && watched())
            {
                check(test().seen, "seen in the room's frames");
                Con_Printf("lightning_test: in the room: thunder open %.2f\n",
                           static_cast<double>(thundersound::now().open));
                check(thundersound::now().open < 0.7f, "the thunder muffled there");
                stand(test().open);
                Cvar_SetValueQuick(&vr_storm_flashes, 1.f);
                next();
            }
            break;
        case 5: // Soft
            if (f == 40)
            {
                strike();
            }
            if (f > 40 && watched())
            {
                Con_Printf("lightning_test: Soft: light %.2f at most, %d flickers\n",
                           static_cast<double>(test().most),
                           test().rises);
                check(test().most > 0.02f && test().most < 0.3f && test().rises == 1, "Soft: one dim swell");
                Cvar_SetValueQuick(&vr_storm_flashes, 0.f);
                next();
            }
            break;
        case 6: // Off
            if (f == 40)
            {
                strike();
            }
            if (f > 40)
            {
                Data d;
                test().rises += told(d) || lightning::lit() || weather::mapWanted() ? 1000 : 0;
                if (watched())
                {
                    check(test().most == 0.f && test().rises == 0,
                          "Off: no flash, nothing for the shaders, no map of the sky");
                    check(thundersound::now().claps > test().claps, "... the thunder still heard");
                    Cvar_SetValueQuick(&vr_storm_flashes, 2.f);
                    Cbuf_AddText("vr_lightning_strike;vr_lightning_strike\n");
                    test().count = lightning::count();
                    next();
                }
            }
            break;
        case 7:
            if (f == 120)
            {
                check(lightning::count() == test().count + 1, "asked twice at once: one strike");
                if (VR_IsActive())
                {
                    Con_Printf("lightning_test: the Weather Studio is for the flat screen: not tried\n");
                    finish();
                    return;
                }
                weatherstudio::show(true);
                test().count = lightning::count();
                next();
            }
            break;
        case 8: // the studio's button
        {
            bool found = false;
            if (f > 10 && weatherstudio::click("Strike Now", found))
            {
                check(found, "Strike Now in the studio");
                next();
            }
            break;
        }
        case 9:
            if (lightning::count() > test().count)
            {
                check(true, "Strike Now pressed: a strike");
                weather::forget(false);
                finish();
                return;
            }
            break;
        default:
            finish();
            return;
    }
    if (test().step != 0 && test().frames > LONGEST)
    {
        check(false, va("stuck at step %d", test().step));
        finish();
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_lightning_test", test_f);
}

} // namespace qvr::lightningtest
