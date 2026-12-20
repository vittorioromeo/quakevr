// vr_flame_wind_test.cpp -- see vr_flame_wind_test.hpp.

#include "vr_flame_wind_test.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

#include "vr_client_scene.hpp"
#include "vr_flamewobble.hpp"
#include "vr_rainmap.hpp"
#include "vr_testkit.hpp"
#include "vr_weather.hpp"
#include "vr_weather_test.hpp"
#include "vr_wind.hpp"

namespace qvr::flamewindtest
{
namespace
{

constexpr const char* testName = "flame_wind_test";
constexpr za::U32     carried  = 0x2fffeu; // the carried flame's key: a torch's, of no entity
constexpr za::U32     indoor   = 0x2fffdu; // ... and of one that stands under a roof
constexpr float       walk     = 3.f;      // seconds it is carried for
constexpr int         longest  = 3000;     // frames waited for anything

// A flame that stays, watched through the gust.
struct Watched
{
    glm::vec3 at{0.f};
    float     sky{0.f};
    float     lean{0.f}, gust{0.f};         // the most of each
    double    leanTime{0.0}, gustTime{0.0}; // ... and when
    float     along{1.f};                   // the lean's way on the gust's, at its most
};

struct Test
{
    bool                asked{false};
    int                 step{0}, frames{0};
    testkit::Tally      tally;
    weather::Weather    before;
    za::Vector<Watched> flames;
    glm::vec3           from{0.f}, to{0.f};                // the carried one's way: from the open to under a roof
    bool                roofed{false};                     // such a place found
    double              now{0.0}, started{0.0}, last{0.0}; // the game's clock this frame, as it set out, the last frame
    float               openWas{0.f}, openFirst{0.f}, drop{0.f}, jump{0.f};
    glm::vec2           leanWas{0.f};
    int                 gusts{0};
};
mem::ClientScene<Test> scene{"flame wind test"}; // one at a time, gone with its map
[[nodiscard]] Test&    test()
{
    return scene.get();
}

void next()
{
    ++test().step;
    test().frames = 0;
}

void check(const bool ok, const char* what)
{
    test().tally.check(ok, testName, what);
}

void finish()
{
    weather::set(test().before);
    test().tally.verdict(testName);
    test().step = 0;
}

// Every flame that stays, once the sky over all of them is known.
[[nodiscard]] bool found()
{
    const int n = flamewobble::blownCount();
    test().flames.clear();
    for (int i = 0; i < n; ++i)
    {
        const flamewobble::Blown b = flamewobble::blownAt(i);
        if (!b.looked)
        {
            return false;
        }
        Watched w;
        w.at  = b.at;
        w.sky = b.sky;
        test().flames.pushBack(w);
    }
    return n > (test().roofed ? 1 : 0);
}

void watch()
{
    for (int i = 0; i < flamewobble::blownCount(); ++i)
    {
        const flamewobble::Blown b = flamewobble::blownAt(i);
        for (Watched& w : test().flames)
        {
            if (glm::distance(w.at, b.at) > 1.f)
            {
                continue;
            }
            const glm::vec2 gust = gusts::at(glm::vec2{w.at});
            const float     lean = glm::length(b.lean);
            if (glm::length(gust) > w.gust)
            {
                w.gust     = glm::length(gust);
                w.gustTime = test().now;
            }
            if (lean > w.lean)
            {
                w.lean     = lean;
                w.leanTime = test().now;
                w.along    = glm::length(gust) > 0.05f ? glm::dot(b.lean, gust) / (lean * glm::length(gust)) : 1.f;
            }
            break;
        }
    }
}

void watched()
{
    int    open = 0, closed = 0;
    float  least = 1e9f, most = 0.f, indoors = 0.f, along = 1.f;
    double late = 0.0;
    for (const Watched& w : test().flames)
    {
        if (w.sky <= 0.f)
        {
            ++closed;
            indoors = za::max(indoors, w.lean);
        }
        else if (w.sky >= 1.f)
        {
            ++open;
            least = za::min(least, w.lean);
            most  = za::max(most, w.lean);
            along = za::min(along, w.along);
            late  = za::max(late, w.leanTime > w.gustTime ? w.leanTime - w.gustTime : w.gustTime - w.leanTime);
        }
    }
    Con_Printf(
        "flame_wind_test: %d flames: %d in the open leant %.2f to %.2f in the gust (its way %.2f, %.2f s off its "
        "top), %d under a roof %.3f at the most\n",
        static_cast<int>(test().flames.size()),
        open,
        static_cast<double>(open > 0 ? least : 0.f),
        static_cast<double>(most),
        static_cast<double>(along),
        late,
        closed,
        static_cast<double>(indoors));
    check(open > 0 && closed > 0, "flames in the open and under a roof");
    check(open > 0 && least > 0.15f, "outdoors: bent by the gust");
    check(most < 0.67f, "... never flat on its side");
    check(along > 0.9f, "... the way the gust blows");
    check(late < 1.5, "... while it blows"); // (its top is flat for a tenth of its length)
    check(indoors < 0.005f, "under a roof: upright");
}

void test_f()
{
    test().asked = true; // (from the next frame on a map)
}

void start()
{
    test()        = Test{};
    test().before = weather::now();
    test().roofed = weathertest::dryPlace(test().to); // (by the rain's map: before this weather, which has none)
    weather::Weather w;
    w.wind = 2.f;
    w.gust = 0.6f;
    weather::set(w);
    next();
}

} // namespace

void frame()
{
    if (test().asked && (!weather::mapWanted() || rainmap::ready() || ++test().frames > longest))
    {
        start(); // (the rain's map is made by a job: the place under a roof is read from it)
    }
    if (test().step == 0)
    {
        return;
    }
    if (test().roofed && test().step < 3)
    {
        static_cast<void>(flamewobble::source(indoor, test().to - glm::vec3{0.f, 0.f, 10.f}, 20.f, -1));
    }
    const int f = test().frames++;
    test().now  = gusts::clock();
    switch (test().step)
    {
        case 1:
            if (f > 60 && found())
            {
                test().gusts = gusts::count();
                gusts::blowNow();
                next();
            }
            break;
        case 2:
            watch();
            if (gusts::count() > test().gusts &&
                test().now > gusts::gust(0).start + static_cast<double>(gusts::gust(0).length) + 1.5)
            {
                watched();
                for (const Watched& w : test().flames)
                {
                    test().from = w.sky >= 1.f ? w.at : test().from;
                }
                if (test().tally.failed > 0)
                {
                    finish();
                    return;
                }
                gusts::blowNow();
                next();
            }
            break;
        case 3: // a flame carried from the open to under the roof, as a held torch is
        {
            if (f == 0)
            {
                test().started = test().now + 1.0;
            }
            const float t = za::clamp(static_cast<float>(test().now - test().started) / walk, 0.f, 1.f);
            static_cast<void>(
                flamewobble::source(carried, glm::mix(test().from, test().to, t) - glm::vec3{0.f, 0.f, 10.f}, 20.f, -1));
            const flamewobble::Blown b  = flamewobble::blownSource(carried);
            const float              dt = static_cast<float>(test().now - test().last);
            if (b.looked && test().openFirst == 0.f)
            {
                test().openFirst = b.open;
            }
            else if (b.looked && dt > 0.f)
            {
                test().drop = za::max(test().drop, za::max(b.open - test().openWas, test().openWas - b.open) / dt);
                test().jump = za::max(test().jump, glm::distance(b.lean, test().leanWas));
            }
            test().openWas = b.open;
            test().leanWas = b.lean;
            test().last    = test().now;
            if (test().now > test().started + static_cast<double>(walk) + 2.5)
            {
                Con_Printf(
                    "flame_wind_test: carried under a roof: the wind on it %.2f to %.2f, at most %.2f of it a second, "
                    "its lean %.3f a frame at the most, %.3f at the end\n",
                    static_cast<double>(test().openFirst),
                    static_cast<double>(b.open),
                    static_cast<double>(test().drop),
                    static_cast<double>(test().jump),
                    static_cast<double>(glm::length(b.lean)));
                check(test().openFirst > 0.99f && b.open == 0.f, "carried in: the wind on it all, then none");
                check(test().drop > 0.f && test().drop < 1.1f / flamewobble::DOOR_TIME, "... eased");
                check(test().jump < 0.08f, "... no jump");
                check(glm::length(b.lean) < 0.01f, "... upright in there");
                weather::set(weather::Weather{});
                next();
            }
            break;
        }
        case 4:
            if (f == 5)
            {
                check(!flamewobble::windy() && flamewobble::blownCount() == 0, "no wind: no flame asked for it");
                finish();
            }
            break;
        default:
            finish();
            break;
    }
    if (test().step != 0 && test().frames > longest)
    {
        check(false, "stuck");
        finish();
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_flame_wind_test", test_f);
}

} // namespace qvr::flamewindtest
