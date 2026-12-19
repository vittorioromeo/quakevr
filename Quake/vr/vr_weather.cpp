// vr_weather.cpp -- each map's weather: its file, what applies now (vr_weather.hpp).

#include "vr_weather.hpp"

#include "tunables/vr_tunables_rain.hpp"
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_stdinc.h"
#include "q_types.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "strl_fn.h"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/StringView.hpp"

#include "cvars/vr_cvars_misc_r.hpp"
#include "vr_api_content.h"
#include "vr_brushlight.hpp"
#include "vr_files.hpp"
#include "vr_geom.hpp"
#include "vr_glsl_wet.h"
#include "vr_profile.hpp"
#include "vr_rain.hpp"
#include "vr_rainmap.hpp"
#include "vr_rainsound.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather_test.hpp"
#include "vr_weathersound.hpp"
#include "vr_wind.hpp"
#include "vr_windsound.hpp"

#include <stdlib.h>

namespace qvr::weather
{
namespace
{

constexpr float DEGREES = 3.14159265f / 180.f;

// clang-format off
constexpr Key keyTable[] = {
    {"rain",    &Weather::rain,    0.f,  4.f},
    {"length",  &Weather::length,  0.1f, 5.f},
    {"speed",   &Weather::speed,   0.1f, 4.f},
    {"size",    &Weather::size,    0.1f, 5.f},
    {"angle",   &Weather::angle,   0.f,  45.f},
    {"winddir", &Weather::windDir, 0.f,  360.f},
    {"wind",    &Weather::wind,    -1.f, 3.f},
    {"gust",    &Weather::gust,    0.f,  1.f},
    {"splash",  &Weather::splash,  0.f,  4.f},
    {"sound",   &Weather::sound,   0.f,  3.f},
    {"drops",   &Weather::drops,   0.f,  5.f},
    {"wet",     &Weather::wet,     0.f,  1.f},
    {"puddles", &Weather::puddles, 0.f,  1.f},
    {"wetdark", &Weather::wetDark, -1.f, 0.95f},
    {"wetlights", &Weather::wetLights, -1.f, 4.f},
    {"gustmin", &Weather::gustMin, 1.f, 120.f},
    {"gustmax", &Weather::gustMax, 1.f, 120.f},
    {"gustlength", &Weather::gustLength, 2.f, 20.f},
    {"gustturn", &Weather::gustTurn, 0.f, 90.f},
    {"windsound", &Weather::windSound, 0.f, 3.f},
};
// clang-format on
constexpr int keyCount = static_cast<int>(sizeof(keyTable) / sizeof(keyTable[0]));

struct State
{
    za::Vector<Entry> entries;
    Weather           now;
    bool              has{false}, own{false};
    const char*       testFile{nullptr};
    char              pathText[MAX_OSPATH]{};
    glm::vec2         bakedSlope{0.f};
    bool              baked{false}; // the rain map made for this map at bakedSlope (or tried: no sky)
    double            slopeAt{0.0}; // realtime the slope wanted last changed
    glm::vec2         slopeWanted{0.f};
};
State state; // seat-shared: the map's weather

// The map's lights mirrored on wet ground, chosen once a frame: the moon or sun, then the strongest near the eye, with
// nothing between it and them (what one can't see, its reflection doesn't show either), each coming and going softly.
constexpr float MIRROR_REACH   = 1100.f; // units: none from further than this off the place it lies on
constexpr int   MIRROR_ASKED   = 24;     // the lamps looked for
constexpr int   MIRROR_TURNS   = 4;      // ... each lamp's in one of this many frames
constexpr float MIRROR_SECONDS = 0.35f;  // one coming or going
struct Mirrored
{
    struct Lamp
    {
        glm::vec3 at{0.f}, colour{0.f};
        float     seen{0.f};    // 0 hidden .. 1
        bool      clear{false}; // ... at the last look along its line
        int       light{-1};    // brushlight's (-1: the sun or moon, `at` the way to it)
    };
    za::Vector<Lamp> lamps;
    const qmodel_t*  world{nullptr};
    int              frame{-1}, count{0};
    glm::vec4        lights[QVR_WET_LIGHTS * 2]{};
};
Mirrored mirrored; // seat-shared: for the frame's first eye

[[nodiscard]] glm::vec2 slopeOf(const Weather& w)
{
    const float a = w.windDir * DEGREES;
    return glm::vec2{za::cos(a), za::sin(a)} * za::tan(za::clamp(w.angle, 0.f, 45.f) * DEGREES);
}

[[nodiscard]] bool isComment(const char* word)
{
    return word[0] == '#' || (word[0] == '/' && word[1] == '/');
}

void load()
{
    state.entries.clear();
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(fileName(), nullptr));
    if (!data)
    {
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        Entry        e;
        if (!words.next(e.campaign) || isComment(e.campaign.cStr()))
        {
            return;
        }
        if (!words.next(e.map))
        {
            Con_Printf("\x02%s:%d: a line is <campaign> <map or *> <key> <value> ...\n", fileName(), lineNo);
            return;
        }
        za::String key, value;
        while (words.next(key))
        {
            if (isComment(key.cStr()))
            {
                break;
            }
            if (!words.next(value))
            {
                Con_Printf("\x02%s:%d: %s: no value\n", fileName(), lineNo, key.cStr());
                break;
            }
            const Key* known = nullptr;
            for (const Key& k : keyTable)
            {
                known = !q_strcasecmp(k.name, key.cStr()) ? &k : known;
            }
            if (known)
            {
                e.weather.*(known->value) = za::clamp(static_cast<float>(atof(value.cStr())), known->lo, known->hi);
            }
            else
            {
                e.weather.other += " ";
                e.weather.other += key;
                e.weather.other += " ";
                e.weather.other += value;
            }
        }
        state.entries.pushBack(ZA_MOVE(e));
    });
    free(data);
}

[[nodiscard]] bool before(const Entry& a, const Entry& b)
{
    const int c = q_strcasecmp(a.campaign.cStr(), b.campaign.cStr());
    return c != 0 ? c < 0 : q_strcasecmp(a.map.cStr(), b.map.cStr()) < 0; // (the campaign's own, *, first)
}

[[nodiscard]] bool write()
{
    za::String out{
        "// quakevr/data/weather.txt -- each map's weather (the Weather Studio, vr_weatherstudio; Quake/vr/vr_weather.hpp;\n"
        "// docs/vr-port/MAPPING.md \"Weather\"), read at each map's load. A line:\n"
        "//   <campaign> <map or *> <key> <value> ...\n"
        "// The campaign is its game folder (id1, hipnotic, ad...; quakevr: Quake VR's own maps); * is every map of it (a\n"
        "// map's own line wins). rain 1 is a light rain, 3 a downpour; length, speed, size, splash, sound and drops (single\n"
        "// drops heard) are times the usual; angle: degrees off straight down; winddir: degrees, the way it blows to;\n"
        "// wind: the grass's wind, times the player's; gust 0 to 1: how strong its gusts are (0: none). wet and puddles,\n"
        "// 0 to 1: how wet what the rain can reach looks, rain or not (under a roof it stays dry); wetdark, 0 to 0.95: how\n"
        "// much darker it gets; wetlights, 0 to 4: how strongly lights lie on it. gustmin and gustmax: seconds between two\n"
        "// gusts; gustlength: seconds one lasts, about; gustturn: degrees it may blow off winddir; windsound: how loud the\n"
        "// wind is heard, times the usual. A key left out is as usual.\n"};
    za::insertionSort(state.entries.begin(), state.entries.end(), before);
    const Weather usual;
    char          text[48];
    for (const Entry& e : state.entries)
    {
        out += e.campaign;
        out += " ";
        out += e.map;
        for (const Key& k : keyTable)
        {
            const float v = e.weather.*(k.value);
            if (za::fabs(v - usual.*(k.value)) > 0.0005f)
            {
                q_snprintf(text, sizeof(text), " %s %.4g", k.name, static_cast<double>(v));
                out += text;
            }
        }
        out += e.weather.other;
        out += "\n";
    }
    return files::writeBytes(files::quakevrWritePath(fileName(), state.pathText, sizeof(state.pathText)),
                             out.cStr(),
                             out.size());
}

[[nodiscard]] Entry* findMutable(const char* campaignName, const char* mapName)
{
    for (Entry& e : state.entries)
    {
        if (!q_strcasecmp(e.campaign.cStr(), campaignName) && !q_strcasecmp(e.map.cStr(), mapName))
        {
            return &e;
        }
    }
    return nullptr;
}

// What the file says of this map: its own line, else its campaign's.
void apply()
{
    const Entry* own = map()[0] ? find(campaign(), map()) : nullptr;
    const Entry* e   = own ? own : map()[0] ? find(campaign(), "*") : nullptr;
    state.own        = own != nullptr;
    state.has        = e != nullptr;
    state.now        = e ? e->weather : Weather{};
}

// The rain map made when it rains and none is there (the toggle turned on, the studio's first rain), or the rain falls
// another way (once the slider rests: 0.15 s); let go when it doesn't rain.
void keepMap(const bool loading)
{
    if (!mapWanted())
    {
        if (state.baked)
        {
            rainmap::release();
            rain::release();
            state.baked = false;
        }
        return;
    }
    const glm::vec2 want = slopeOf(state.now);
    if (want != state.slopeWanted)
    {
        state.slopeWanted = want;
        state.slopeAt     = realtime;
    }
    if (!state.baked ||
        (want != state.bakedSlope && (loading || realtime - state.slopeAt > 0.15 || realtime < state.slopeAt)))
    {
        rainmap::bake(want, state.baked); // (the studio's slider: at once, or the rain would stop meanwhile)
        state.bakedSlope = want;
        state.baked      = true;
    }
}

void print()
{
    const rainmap::Stats& s = rainmap::stats();
    Con_Printf("vr_weather: %s %s: %s\n",
               campaign(),
               map()[0] ? map() : "(no map)",
               state.own   ? "its own line"
               : state.has ? "its campaign's line"
                           : "no line in the file");
    for (const Key& k : keyTable)
    {
        Con_Printf("  %-8s %.4g\n", k.name, static_cast<double>(state.now.*(k.value)));
    }
    if (rainmap::ready())
    {
        Con_Printf(
            "  rain map: %d x %d cells of %.1f units, %d rained on, %d stopped by boughs; made in %.1f ms by the job and %.1f on the main thread, its light in %.1f ms; %d cells "
            "traced again since (the worst frame %.2f ms)\n",
            s.nx,
            s.ny,
            static_cast<double>(s.cell),
            s.open,
            s.boughs,
            s.bakeMs,
            s.mainMs,
            s.lightMs,
            s.retraced,
            s.worstMs);
    }
    if (mirrored.count > 0)
    {
        Con_Printf("  mirrored on wet ground: %d of %d lights", mirrored.count, static_cast<int>(mirrored.lamps.size()));
        for (int i = 0; i < mirrored.count; ++i)
        {
            const glm::vec4 &at = mirrored.lights[i * 2], &c = mirrored.lights[i * 2 + 1];
            Con_Printf(at.w == 0.f ? "; the moon or sun (%.2f %.2f %.2f, %.2f)" : "; %.0f %.0f %.0f (%.2f)",
                       static_cast<double>(at.x),
                       static_cast<double>(at.y),
                       static_cast<double>(at.z),
                       static_cast<double>(za::max(c.r, za::max(c.g, c.b))));
        }
        Con_Printf("\n");
    }
    Con_Printf("  drawn: %d drops, %d splashes in the last view\n", rain::lastDrops(), rain::lastSplashes());
}

// vr_weather [<key> <value>]... | save [campaign] | forget [campaign] | reload
void weather_f()
{
    const char* sub = Cmd_Argc() > 1 ? Cmd_Argv(1) : "";
    const bool  all = Cmd_Argc() > 2 && !q_strcasecmp(Cmd_Argv(2), "campaign");
    if (!sub[0])
    {
        print();
        return;
    }
    if (!q_strcasecmp(sub, "reload"))
    {
        reload();
        Con_Printf("vr_weather: %d lines read from %s\n", static_cast<int>(state.entries.size()), fileName());
        return;
    }
    if (!q_strcasecmp(sub, "save") || !q_strcasecmp(sub, "forget"))
    {
        const bool ok = !q_strcasecmp(sub, "save") ? save(all) : forget(all);
        Con_Printf("vr_weather: %s %s %s\n", campaign(), all ? "*" : map(), ok ? "written" : "NOT written");
        return;
    }
    Weather w = state.now;
    for (int i = 1; i + 1 < Cmd_Argc(); i += 2)
    {
        const Key* known = nullptr;
        for (const Key& k : keyTable)
        {
            known = !q_strcasecmp(k.name, Cmd_Argv(i)) ? &k : known;
        }
        if (!known)
        {
            Con_Printf("vr_weather: \"%s\" is not a key (vr_weather alone lists them)\n", Cmd_Argv(i));
            return;
        }
        w.*(known->value) = za::clamp(static_cast<float>(atof(Cmd_Argv(i + 1))), known->lo, known->hi);
    }
    set(w);
}

} // namespace

float wetDark()
{
    return za::clamp(state.now.wetDark >= 0.f ? state.now.wetDark : vr_rain_wet_dark.value, 0.f, 0.95f);
}

float wetLights()
{
    return za::clamp(state.now.wetLights >= 0.f ? state.now.wetLights : vr_rain_wet_lights.value, 0.f, 8.f);
}

bool same(const Weather& a, const Weather& b)
{
    for (const Key& k : keyTable)
    {
        if (a.*(k.value) != b.*(k.value))
        {
            return false;
        }
    }
    return a.other == b.other;
}

const Key* keys(int& count)
{
    count = keyCount;
    return keyTable;
}

const Weather& now()
{
    return state.now;
}

void set(const Weather& w)
{
    state.now = w;
}

bool hasEntry()
{
    return state.has;
}

bool ownEntry()
{
    return state.own;
}

bool raining()
{
    return vr_rain.value != 0.f && state.now.rain > 0.f && cl.worldmodel != nullptr;
}

bool windHeard()
{
    return (state.now.wind > 0.f || state.now.gust > 0.f) && state.now.windSound > 0.f;
}

bool mapWanted()
{
    return raining() ||
           (vr_rain.value != 0.f && (state.now.wet > 0.f || state.now.puddles > 0.f) && cl.worldmodel != nullptr);
}

bool wind(glm::vec2& dir, float& strength)
{
    if (state.now.wind < 0.f)
    {
        return false;
    }
    const float a = state.now.windDir * DEGREES;
    dir           = glm::vec2{za::cos(a), za::sin(a)};
    strength      = state.now.wind;
    return true;
}

float windStrength(const float players)
{
    return state.now.wind < 0.f ? players : za::clamp(players * state.now.wind, 0.f, 4.f);
}

float windCode()
{
    return state.now.wind < 0.f ? 0.f : state.now.windDir * DEGREES + 10.f;
}

const char* campaign()
{
    const char* folder = VR_IsVrMap(cl.mapname) ? "quakevr" : VR_ActiveCampaignFolder();
    return folder && folder[0] ? folder : "id1";
}

const char* map()
{
    return cl.worldmodel ? cl.mapname : "";
}

const za::Vector<Entry>& entries()
{
    return state.entries;
}

const Entry* find(const char* campaignName, const char* mapName)
{
    return findMutable(campaignName, mapName);
}

bool save(const bool wholeCampaign)
{
    if (!map()[0])
    {
        return false;
    }
    const char* key = wholeCampaign ? "*" : map();
    Entry*      e   = findMutable(campaign(), key);
    if (!e)
    {
        Entry n;
        n.campaign = campaign();
        n.map      = key;
        state.entries.pushBack(ZA_MOVE(n));
        e = &state.entries.back();
    }
    e->weather = state.now;
    state.has  = true;
    state.own  = find(campaign(), map()) != nullptr;
    return write();
}

bool forget(const bool wholeCampaign)
{
    const char* key = wholeCampaign ? "*" : map();
    for (za::SizeT i = 0; i < state.entries.size(); ++i)
    {
        const Entry& e = state.entries[i];
        if (!q_strcasecmp(e.campaign.cStr(), campaign()) && !q_strcasecmp(e.map.cStr(), key))
        {
            state.entries.erase(state.entries.begin() + static_cast<za::PtrDiffT>(i));
            apply();
            return write();
        }
    }
    apply();
    return true;
}

void reload()
{
    load();
    apply();
}

const char* fileName()
{
    return state.testFile ? state.testFile : "data/weather.txt";
}

void useFile(const char* file)
{
    state.testFile = file;
}

void prepare()
{
    mirrored = Mirrored{};
    rainmap::release();
    state.baked = false;
    reload();
    keepMap(true);
    gusts::reset();
    weathersound::forget();
    rainsound::prepare();
    windsound::prepare();
}

void prepareLight()
{
    rainmap::lightIfMade();
}

void frame()
{
    weathertest::frame();
    if (!cl.worldmodel || cls.state != ca_connected)
    {
        return;
    }
    const glm::vec3 head = geom::vec(r_refdef.vieworg);
    gusts::frame(glm::vec2{head});
    keepMap(false);
    if (mapWanted())
    {
        rainmap::frame();
    }
    rainsound::frame();
    windsound::frame(head);
}

float wetGate()
{
#ifdef __ANDROID__
    return 0.f; // (the ES shaders have no wet look: vr_glsl_wet.h)
#else
    return mapWanted() && (state.now.wet > 0.f || state.now.puddles > 0.f) && rainmap::ready() ? 1.f : 0.f;
#endif
}

namespace
{

// A light's colour deeper in its hue: as it is, over dark stone its reflection looks washed out.
[[nodiscard]] glm::vec3 deeper(const glm::vec3& c)
{
    return c * glm::sqrt(glm::max(c, glm::vec3{0.f}));
}

void readLamps()
{
    mirrored       = Mirrored{};
    mirrored.world = cl.worldmodel;
    glm::dvec3 way{0.0}, skyColour{1.0}, colour{1.0};
    double     sky = 0.0, sun = 0.0;
    if (brushlight::sunWay(way))
    {
        brushlight::skyKeys(sky, skyColour, sun, colour);
        mirrored.lamps.pushBack(
            {glm::vec3{way}, deeper(glm::vec3{colour}) * za::min(static_cast<float>(sun) / 320.f, 1.5f), 0.f, false, -1});
    }
    for (int i = 0, n = brushlight::lightCount(); i < n; ++i)
    {
        brushlight::LightView l;
        if (brushlight::lightView(i, l) && !l.generated && !l.sky && l.value >= 100.0)
        {
            mirrored.lamps.pushBack(
                {glm::vec3{l.origin},
                 deeper(glm::vec3{l.colour}) * za::min(static_cast<float>(l.value) / 200.f, 1.5f),
                 0.f,
                 false,
                 i});
        }
    }
}

void mirrorLights()
{
    if (mirrored.world != cl.worldmodel)
    {
        readLamps();
    }
    if (mirrored.frame == host_framecount)
    {
        return;
    }
    mirrored.frame        = host_framecount;
    const glm::vec3 eye   = geom::vec(r_refdef.vieworg);
    const glm::vec3 ahead = geom::vec(vpn); // (one behind you can't lie on the ground you see)
    struct Near
    {
        float worth, front;
        int   lamp;
    };
    Near near[MIRROR_ASKED];
    int  n = 0;
    for (int i = 0; i < static_cast<int>(mirrored.lamps.size()); ++i)
    {
        Mirrored::Lamp& l    = mirrored.lamps[static_cast<za::SizeT>(i)];
        const float     away = l.light < 0 ? 0.f : glm::length(l.at - eye);
        const float front = l.light < 0 || away < 1.f ? 1.f
                                                      : glm::smoothstep(-0.35f, 0.1f, glm::dot(l.at - eye, ahead) / away);
        const float worth = l.light < 0 ? 10.f
                                        : za::max(l.colour.r, za::max(l.colour.g, l.colour.b)) *
                                              za::max(1.f - away / (MIRROR_REACH * 1.4f), 0.f) * front;
        if (worth <= 0.f)
        {
            l.seen = 0.f;
            continue;
        }
        int at = n < MIRROR_ASKED ? n++ : MIRROR_ASKED;
        for (; at > 0 && near[at - 1].worth < worth; --at)
        {
            if (at < MIRROR_ASKED)
            {
                near[at] = near[at - 1];
            }
        }
        if (at < MIRROR_ASKED)
        {
            near[at] = {worth, front, i};
        }
    }
    const float step = za::clamp(static_cast<float>(host_frametime) / MIRROR_SECONDS, 0.f, 1.f);
    mirrored.count   = 0;
    for (int k = 0; k < n; ++k)
    {
        Mirrored::Lamp&       l = mirrored.lamps[static_cast<za::SizeT>(near[k].lamp)];
        brushlight::LightView v;
        float                 lit = 1.f;
        if (l.light >= 0)
        {
            const bool there = brushlight::lightView(l.light, v) && !v.off;
            lit = there ? za::clamp(1.f - static_cast<float>(v.dim), 0.f, 4.f) *
                              static_cast<float>(d_lightstylevalue[v.style & (MAX_LIGHTSTYLES - 1)]) / 264.f
                        : 0.f;
        }
        // (a flame stands in its bowl, a lantern in its frame: the last units not asked)
        if ((host_framecount + near[k].lamp) % MIRROR_TURNS == 0)
        {
            const float length = l.light < 0 ? 1.f : glm::length(l.at - eye);
            l.clear            = l.light < 0 ? brushlight::sunSeen(glm::dvec3{eye})
                                             : worldtrace::line(eye, l.at) * length >= length - 40.f;
        }
        l.seen = za::clamp(l.seen + (l.clear ? step : -step), 0.f, 1.f);
        if (l.seen * lit * near[k].front <= 0.004f || mirrored.count >= QVR_WET_LIGHTS)
        {
            continue;
        }
        mirrored.lights[mirrored.count * 2]     = glm::vec4{l.at, l.light < 0 ? 0.f : 1.f};
        mirrored.lights[mirrored.count * 2 + 1] = glm::vec4{l.colour * (l.seen * lit * near[k].front), 0.f};
        ++mirrored.count;
    }
}

} // namespace

void bindWet()
{
    rainmap::Binding map;
    if (wetGate() == 0.f || !rainmap::bind(map))
    {
        return;
    }
    QVR_PROFILE("wet ground");
    const float way = state.now.windDir * 0.0174532925f;
    struct Block
    {
        glm::vec4 map, dims, fall, sky, look, streak;
        glm::vec4 lights[QVR_WET_LIGHTS * 2];
    };
    mirrorLights();
    const float strength = wetLights();
    Block       b{map.map,
                  glm::vec4{map.dims.x, map.dims.y, state.now.wet, state.now.puddles},
                  glm::vec4{rainmap::slope(), za::cos(way), za::sin(way)},
                  glm::vec4{rainmap::skyLight() * glm::vec3{0.85f, 0.95f, 1.1f}, 0.f},
                  glm::vec4{za::clamp(vr_rain_wet_sheen.value, 0.f, 100.f),
                            za::clamp(vr_rain_wet_lobe.value, 0.05f, 8.f),
                            strength > 0.f ? static_cast<float>(mirrored.count) : 0.f,
                            wetDark()},
                  glm::vec4{za::clamp(vr_rain_wet_streak.value, 0.02f, 2.f),
                            za::clamp(vr_rain_wet_breadth.value, 0.01f, 1.f),
                            strength,
                            MIRROR_REACH},
                  {}};
    for (int i = 0; i < mirrored.count * 2; ++i)
    {
        b.lights[i] = mirrored.lights[i];
    }
    GLuint  buf;
    GLbyte* ofs;
    GL_Upload(GL_UNIFORM_BUFFER, &b, sizeof(b), &buf, &ofs);
    GL_BindBufferRange(GL_UNIFORM_BUFFER,
                       QVR_WET_BLOCK,
                       buf,
                       reinterpret_cast<GLintptr>(ofs),
                       static_cast<GLsizeiptr>(sizeof(b)));
}

void drawTranslucent()
{
    if (raining() && rainmap::ready())
    {
        rain::draw(state.now);
    }
    else
    {
        rain::idle();
    }
}

void shutdown()
{
    rainmap::release();
    rain::release();
    state.baked = false;
}

void registerCommands()
{
    weathertest::registerCommands();
    Cmd_AddCommand("vr_weather", weather_f);
    rain::registerCommands();
    gusts::registerCommands();
}

} // namespace qvr::weather
