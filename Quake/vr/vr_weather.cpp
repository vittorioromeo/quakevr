// vr_weather.cpp -- each map's weather: its file, what applies now (vr_weather.hpp).

#include "vr_weather.hpp"
#include "vr_framestep.hpp"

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
#include "q_sound.h"
#include "strl_fn.h"
#include "view.h"

#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/Macros.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "Zancle/Math/Tan.hpp"
#include "Zancle/String/StringView.hpp"

#include "cvars/vr_cvars_misc_r.hpp"
#include "vr_cvars.hpp" // (vr_backend, vr_weather_seed)
#include "vr_api_content.h"
#include "vr_surface_material.hpp"
#include "vr_brushlight.hpp"
#include "vr_files.hpp"
#include "vr_decals.hpp"
#include "vr_geom.hpp"
#include "vr_detail.hpp"
#include "qvk_programs.h"
#include "r_passes.h"
#include "vr_lightning.hpp"
#include "vr_lightning_test.hpp"
#include "vr_profile.hpp"
#include "vr_rain.hpp"
#include "vr_rainmap.hpp"
#include "vr_seat.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_rainsound.hpp"
#include "vr_thundersound.hpp"
#include "vr_trace_client.hpp"
#include "vr_flame_wind_test.hpp"
#include "vr_weather_test.hpp"
#include "vr_weathersound.hpp"
#include "vr_wetlights.hpp"
#include "vr_wind.hpp"
#include "vr_windsound.hpp"

#include <stdlib.h>

namespace qvr::weather
{
namespace
{

constexpr float       DEGREES        = 3.14159265f / 180.f;
constexpr const char* randomFileName = "data/weather_random.txt";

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
    {"lightning", &Weather::lightning, 0.f, 1.f},
    {"flashmin", &Weather::flashMin, 3.f, 300.f},
    {"flashmax", &Weather::flashMax, 3.f, 300.f},
    {"strikenear", &Weather::strikeNear, 0.2f, 15.f},
    {"strikefar", &Weather::strikeFar, 0.2f, 15.f},
    {"bolts", &Weather::bolts, 0.f, 1.f},
    {"thunder", &Weather::thunder, 0.f, 2.f},
};
// clang-format on
constexpr int keyCount = static_cast<int>(sizeof(keyTable) / sizeof(keyTable[0]));

// A kind of random weather (data/weather_random.txt): its chance, and each key's range.
struct Range
{
    const Key* key;
    float      lo, hi;
};
struct Preset
{
    za::String        name;
    int               chance{0};
    za::Vector<Range> ranges;
};

struct State
{
    za::Vector<Entry>  entries;
    za::Vector<Preset> presets; // (read once: the shipped file)
    bool               presetsRead{false};
    Weather            now;
    bool               has{false}, own{false};
    bool               random{false}; // now: a random pick (pickSeed, picked), not the file's
    za::U32            pickSeed{0};
    za::String         picked;
    const char*        testFile{nullptr};
    char               pathText[MAX_OSPATH]{};
    glm::vec2          bakedSlope{0.f};
    bool               baked{false}; // the rain map made for this map at bakedSlope (or tried: no sky)
    double             slopeAt{0.0}; // realtime the slope wanted last changed
    glm::vec2          slopeWanted{0.f};
    bool               soundSignedOn{};
    glm::vec3          soundHead{0.f};  // the head of the world's last step (frame), for its sounds
    bool               soundDue{false}; // ... still to make (soundFrame)
};
State state; // seat-shared: the map's weather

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
        "// wind is heard, times the usual. lightning, 0 to 1: how strong a storm's flashes are (0: no storm); flashmin and\n"
        "// flashmax: seconds between two strikes; strikenear and strikefar: how many km off they are; bolts, 0 to 1: how many\n"
        "// show a bolt; thunder: how loud it is, times the usual. A key left out is as usual.\n"};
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

// "lo..hi" or one number -> the range (lo == hi), kept in the key's.
[[nodiscard]] Range rangeOf(const Key& k, const char* text)
{
    const char* dots = strstr(text, "..");
    float       lo   = static_cast<float>(atof(text));
    float       hi   = dots ? static_cast<float>(atof(dots + 2)) : lo;
    lo               = za::clamp(lo, k.lo, k.hi);
    hi               = za::clamp(hi, k.lo, k.hi);
    return Range{&k, za::min(lo, hi), za::max(lo, hi)};
}

void loadPresets()
{
    state.presetsRead = true;
    state.presets.clear();
    char* data = reinterpret_cast<char*>(COM_LoadMallocFile(randomFileName, nullptr));
    if (!data)
    {
        Con_Printf("\x02%s: not found: no random weather\n", randomFileName);
        return;
    }
    int lineNo = 0;
    files::forLines(za::StringView{data},
                    [&](const za::StringView line)
    {
        ++lineNo;
        files::Words words{line};
        Preset       p;
        za::String   chance, key, value;
        if (!words.next(p.name) || isComment(p.name.cStr()))
        {
            return;
        }
        if (!words.next(chance) || atoi(chance.cStr()) <= 0)
        {
            Con_Printf("\x02%s:%d: a line is <name> <chance> <key> <value or lo..hi> ...\n", randomFileName, lineNo);
            return;
        }
        p.chance = atoi(chance.cStr());
        while (words.next(key) && !isComment(key.cStr()))
        {
            const Key* known = nullptr;
            for (const Key& k : keyTable)
            {
                known = !q_strcasecmp(k.name, key.cStr()) ? &k : known;
            }
            if (!words.next(value) || !known)
            {
                Con_Printf("\x02%s:%d: %s: %s\n", randomFileName, lineNo, key.cStr(), known ? "no value" : "not a key");
                break;
            }
            p.ranges.pushBack(rangeOf(*known, value.cStr()));
        }
        state.presets.pushBack(ZA_MOVE(p));
    });
    free(data);
}

[[nodiscard]] int mode()
{
    return za::clamp(static_cast<int>(vr_rain.value), 0, 3);
}

[[nodiscard]] za::U32 seedHere()
{
    return static_cast<za::U32>(za::max(vr_weather_seed.value, 0.f));
}

// Whether this map's weather is a random pick: Always Random, or Authored + Random where the file has none (in a test
// session without a map seed, none: its pictures and timings stay as they were).
[[nodiscard]] bool wantsRandom(const bool authored)
{
    const int m = mode();
    return m == 3 || (m == 1 && !authored && !(seedHere() == 0u && !q_strcasecmp(vr_backend.string, "mock")));
}

// The weather the file says of this map (its own line, else its campaign's), or the random pick the mode asks for.
void apply()
{
    const Entry* own = map()[0] ? find(campaign(), map()) : nullptr;
    const Entry* e   = own ? own : map()[0] ? find(campaign(), "*") : nullptr;
    state.own        = own != nullptr;
    state.has        = e != nullptr;
    state.random     = map()[0] && wantsRandom(state.has);
    state.pickSeed   = seedHere();
    state.picked.clear();
    state.now = e && !state.random ? e->weather : Weather{};
    if (state.random)
    {
        const char* name = pick(state.pickSeed, map(), state.now);
        state.picked     = name ? name : "";
    }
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
               state.random ? va("random: \"%s\" (seed %u)", state.picked.cStr(), static_cast<unsigned>(state.pickSeed))
               : state.own  ? "its own line"
               : state.has  ? "its campaign's line"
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
    wetlights::print(false);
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
    if (!q_strcasecmp(sub, "lights"))
    {
        wetlights::print(true);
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

bool randomNow()
{
    return state.random;
}

const char* randomName()
{
    return state.random ? state.picked.cStr() : "";
}

za::U32 randomSeed()
{
    return state.pickSeed;
}

const char* pick(const za::U32 seed, const char* mapName, Weather& out)
{
    if (!state.presetsRead)
    {
        loadPresets();
    }
    int total = 0;
    for (const Preset& p : state.presets)
    {
        total += p.chance;
    }
    out = Weather{};
    if (total <= 0)
    {
        return nullptr;
    }
    // The map content seed's mix (vr_srvrandom.cpp, the crates'): the map's name, the seed, a salt of the weather's own.
    za::U64 z = debris::hashString(mapName) ^ (static_cast<za::U64>(seed) * 0x9E3779B97F4A7C15ull) ^ 0x7765617468657221ull;
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    za::FastNonCryptoRng rng{z ^ (z >> 31)};
    int                  roll = rng.getI(0, total - 1);
    for (const Preset& p : state.presets)
    {
        if ((roll -= p.chance) >= 0)
        {
            continue;
        }
        for (const Range& r : p.ranges)
        {
            // (to a hundredth: the same on every machine's float, and as the Studio writes it)
            const float v       = r.lo + rng.getF(0.f, 1.f) * (r.hi - r.lo);
            out.*(r.key->value) = za::clamp(za::round(v * 100.f) / 100.f, r.lo, r.hi);
        }
        return p.name.cStr();
    }
    return nullptr;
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
    return raining() || lightning::wantsMap() ||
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
    // The Spillway keeps the active campaign for its weapon selection, but has one authored rain profile.
    const bool  own    = VR_IsVrMap(cl.mapname) || !q_strcasecmp(cl.mapname, "vrspillway");
    const char* folder = own ? "quakevr" : VR_ActiveCampaignFolder();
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
    loadPresets();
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
    wetlights::forget();
    rainmap::release();
    state.baked = false;
    reload();
    keepMap(true);
    gusts::reset();
    lightning::reset();
    weathersound::forget();
    rainsound::prepare();
    windsound::prepare();
    thundersound::prepare();
}

void prepareLight()
{
    rainmap::lightIfMade();
}

void frame(const WorldStep&)
{
    const auto& ctx    = seat::currentCtx();
    const auto& client = ctx.client();
    const bool  here   = ctx.hasWorld();
    weathertest::frame();
    lightningtest::frame(here);
    if (!here)
    {
        return;
    }
    // The Weather Effects choice changed, or the server's seed came (a guest gets it with the spawn state, after the
    // map's load): the pick again. (Off and Authored Only keep what is here: the toggles of before never re-read it.)
    if (wantsRandom(state.has) != state.random || (state.random && seedHere() != state.pickSeed))
    {
        apply();
    }
    const glm::vec3 head = geom::vec(r_refdef.vieworg);
    gusts::frame(glm::vec2{head});
    lightning::frame(client.time, client.mapname, client.maxclients > 1);
    flamewindtest::frame();
    keepMap(false);
    if (mapWanted())
    {
        rainmap::frame();
        if (raining() && rainmap::ready())
        {
            rain::ripples(state.now);
        }
    }
    state.soundSignedOn = ctx.signedOn();
    state.soundHead     = head;
    state.soundDue      = true;
}

void soundFrame()
{
    if (!state.soundDue)
    {
        return; // (no world's step this frame)
    }
    state.soundDue = false;
    glm::vec3 head = state.soundHead;
    // Splitscreen: if seat 0 is sheltered indoors, let an outdoors seat drive rain/wind/thunder ambience.
    if (S_SeatListeners() > 1 && rainmap::ready() && !rainmap::rainsAt(head))
    {
        for (int s = 1; s < seat::maxSeats; ++s)
        {
            if (!seat::plays(s))
            {
                continue;
            }
            const seatview_t* view = V_SeatViewOf(s);
            if (view && view->drawnframes > 0)
            {
                const glm::vec3 candidate = geom::vec(view->drawnorg);
                if (rainmap::rainsAt(candidate))
                {
                    head = candidate;
                    break;
                }
            }
        }
    }
    rainsound::frame(head);
    windsound::frame(head);
    thundersound::frame(head, state.soundSignedOn);
}

float wetGate()
{
    // The Quest shader excludes the wet-ground reflection loop. Match it
    // when recording mobile frames on the PC for replay on the headset.
    if (qvk_device()->tiler)
        return 0.f;
    return mapWanted() && (state.now.wet > 0.f || state.now.puddles > 0.f) && rainmap::ready() ? 1.f : 0.f;
}

extern "C" bool VR_Weather_Gather(r_view_t* v)
{
    v->set.image[QVK_VI_DETAIL] = detail::texture();
    const bool rain             = raining() && rainmap::ready();
    const bool wet              = wetGate() != 0.f;
    const bool bloodSheen       = decals::sheenShown();
    const bool hasMap           = (wet || (lightning::lit() && lightning::wantsMap())) && rainmap::ready();
    if (hasMap || rain)
    {
        rainmap::upload();
        v->set.image[QVK_VI_RAIN_MAP] = rainmap::textures().cells;
    }
    if (!hasMap && !bloodSheen)
    {
        if (vr_gore_sheen.value > 0.f)
        {
            wetlights::prepare(); // (the map's lights read as it starts, not at the first drop of blood)
        }
        return rain;
    }
    QVR_PROFILE("wet ground");
    const rainmap::Binding map = hasMap ? rainmap::textures() : rainmap::Binding{};
    const float            way = state.now.windDir * 0.0174532925f;
    const auto             set = [](float (&dst)[4], const glm::vec4& value) { ZA_MEMCPY(dst, &value.x, sizeof(dst)); };
    qvk_data_WetBlock      b{};
    const wetlights::Lights mirrored = (wet || bloodSheen) ? wetlights::frame() : wetlights::Lights{};
    const float             strength = wet ? wetLights() : (bloodSheen ? 1.f : 0.f);
    set(b.WetMap, map.map);
    set(b.WetDims, {map.dims.x, map.dims.y, state.now.wet, state.now.puddles});
    set(b.WetFall, {hasMap ? rainmap::slope() : glm::vec2{0.f}, za::cos(way), za::sin(way)});
    set(b.WetSky,
        {(hasMap ? rainmap::skyLight() : glm::vec3{0.22f, 0.25f, 0.30f}) * glm::vec3{0.85f, 0.95f, 1.1f} +
             lightning::light() * 1.6f,
         0.f});
    set(b.WetLook,
        {za::clamp(vr_rain_wet_sheen.value, 0.f, 100.f),
         za::clamp(vr_rain_wet_lobe.value, 0.05f, 8.f),
         strength > 0.f ? static_cast<float>(mirrored.count) : 0.f,
         wetDark()});
    set(b.WetStreak,
        {za::clamp(vr_rain_wet_streak.value, 0.02f, 2.f),
         za::clamp(vr_rain_wet_breadth.value, 0.01f, 1.f),
         strength,
         wetlights::reach});
    for (int i = 0; i < mirrored.count * 2; ++i)
    {
        set(b.WetLights[i], mirrored.at[i]);
    }
    v->set.block[QVK_VB_WET] = qvk_upload(&b, sizeof(b));
    return rain;
}

void frame(const SeatStep& own)
{
    if (raining() && rainmap::ready())
    {
        rain::roof(own);
    }
}

void drawTranslucent(qvk_cmd* cmd)
{
    if (raining() && rainmap::ready())
    {
        rain::draw(cmd, state.now);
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
    lightningtest::registerCommands();
    flamewindtest::registerCommands();
    Cmd_AddCommand("vr_weather", weather_f);
    Cmd_AddCommand("vr_weather_grounds", TexMgr_PuddleLevels_f);
    rain::registerCommands();
    gusts::registerCommands();
    lightning::registerCommands();
}

} // namespace qvr::weather

extern "C" void VR_WeatherSounds(void)
{
    qvr::weather::soundFrame();
}
