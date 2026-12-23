// vr_weather.hpp -- a map's weather (rain; his request 2026-12-19): how much it rains, how the rain falls, the wind and
// how loud it is heard, kept by hand for each map or campaign in quakevr/data/weather.txt and read at every map load.
//
// - The file: a line an entry, `<campaign> <map> <key> <value> ...`: the campaign's game folder (id1, hipnotic, ad...;
//   "quakevr" for Quake VR's own maps: vrstart), the map's name or * for the whole campaign (a map's own line wins).
//   MAPPING.md "Weather" lists the keys. A key this version doesn't know is kept as it is when the file is written.
// - now(): this map's weather, live: the Weather Studio (vr_weatherstudio) changes it as a slider moves; only Save
//   writes the file. Without an entry: no rain, and the wind is everyone's own (Grass Wind) as before.
// - The storm (`lightning`...): vr_lightning.cpp, vr_thundersound.cpp.
// - The rain: vr_rain.cpp (drops and splashes), vr_rainmap.cpp (where it falls: shelter), vr_rainsound.cpp.
// - Options > Display and Graphics > Weather Effects (vr_rain; his request 2026-12-21): 1 Authored + Random (a map's
//   own weather, else a random one), 2 Authored Only, 3 Always Random (the file ignored), 0 Off: no rain, wet look or
//   storm, seen or heard, and nothing kept for them (a map's own wind still blows, as Rain off had it).
// - The random weather: a kind drawn from quakevr/data/weather_random.txt (clear, damp, windy, drizzle, rain, storm,
//   downpour, each with its chance and ranges) by the map's name and the server's seed (vr_weather_seed: the map's
//   content seed, vr_srvrandom.hpp, the crates' and barrels': a server rule, so every player of a game draws the same).
//   In a test session (vr_backend mock) without a map seed, Authored + Random draws none.
// - Cosmetic, drawn by each client: only the seed is the server's.
#pragma once

#include <glm/vec2.hpp>

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/String/String.hpp"

namespace qvr
{
class SeatStep;
class WorldStep;
} // namespace qvr

namespace qvr::weather
{

struct Weather
{
    float rain{0.f};     // how much: 0 none, 1 a light rain, 3 a downpour
    float length{1.f};   // a drop's streak, times
    float speed{1.f};    // how fast it falls, times
    float size{1.f};     // a drop's width, times
    float angle{0.f};    // degrees off straight down, the way the wind blows
    float windDir{35.f}; // degrees: the way the wind blows to (0 +X, 90 +Y); 35: as the grass always swayed
    float wind{-1.f};  // the grass's, moss's and dust's wind, times the player's Grass Wind (below 0: not set, as ever)
    float gust{0.f};   // 0..1: how strong its gusts of wind are (vr_wind.hpp; 0: none)
    float splash{1.f}; // splashes and rings, times
    float sound{1.f};  // how loud, times
    float wet{0.f};    // 0..1: how wet what rain can reach looks (rain or not: a night after it); vr_glsl_wet.h
    float puddles{0.f};    // 0..1: how much water stands in the low parts of it
    float wetDark{-1.f};   // 0..0.95: how much darker stone and wood get wet (below 0: not set, vr_rain_wet_dark)
    float wetLights{-1.f}; // how strongly lights lie on wet ground, times (below 0: not set, vr_rain_wet_lights)
    float drops{1.f};      // how often single drops are heard, times (0 never)
    float gustMin{6.f};    // seconds from one gust's end to the next: at least,
    float gustMax{16.f};   // ... at most
    float gustLength{5.f}; // seconds: a gust's length, about
    float gustTurn{25.f};  // degrees: how far off winddir a gust may blow, either way
    float windSound{1.f};  // how loud the wind is heard, times (a map with a wind of its own or gusts)
    float lightning{0.f};  // 0..1: how strong its storm's flashes are (vr_lightning.hpp; 0: no storm)
    float flashMin{14.f};  // seconds from one strike to the next: at least,
    float flashMax{45.f};  // ... at most
    float strikeNear{1.f}; // km: how near it strikes at the nearest,
    float strikeFar{5.f};  // ... and how far off at the farthest
    float bolts{0.5f};     // 0..1: how many of them show a bolt
    float thunder{1.f};    // how loud its thunder is, times (0: silent)
    za::String other;      // keys this version doesn't know, as written (" snow 1")
};

[[nodiscard]] bool same(const Weather& a, const Weather& b);

struct Entry
{
    za::String campaign, map; // map "*": the whole campaign
    Weather    weather;
};

// The keys, in the file's order, with the range each is kept in.
struct Key
{
    const char* name;
    float Weather::* value;
    float            lo, hi;
};
[[nodiscard]] const Key* keys(int& count);

// This map's weather now (no entry, or no map: none of it).
[[nodiscard]] const Weather& now();
void                         set(const Weather& w); // live, not written
// Whether a line of the file applies to this map, and whether that is the map's own.
[[nodiscard]] bool hasEntry();
[[nodiscard]] bool ownEntry();
// Whether now() is a random pick (Weather Effects), its kind's name ("" when not) and the seed it was drawn with.
[[nodiscard]] bool        randomNow();
[[nodiscard]] const char* randomName();
[[nodiscard]] za::U32     randomSeed();
// The random weather of `map` for `seed` into `out` -> its kind's name (nullptr: no kinds, `out` the usual).
const char* pick(za::U32 seed, const char* map, Weather& out);
// Whether it rains here: the toggle on, a map with rain.
[[nodiscard]] bool raining();
// Whether the wind is heard here: a map with a wind of its own or gusts (the rain's toggle is nothing to it).
[[nodiscard]] bool windHeard();
// Whether the rain map is wanted: rain, or a wet look (the toggle on), or lightning to tell what it reaches.
[[nodiscard]] bool mapWanted();

// The wet look's darkness and reflections here: the map's, else everyone's (the tunables).
[[nodiscard]] float wetDark();
[[nodiscard]] float wetLights();

// The wind the map sets: false when it sets none. `dir` a unit vector, `strength` times the player's own.
[[nodiscard]] bool wind(glm::vec2& dir, float& strength);
// ... for the grass's and the moss's shaders: the player's strength with the map's; its way in radians + 10 (0: theirs).
[[nodiscard]] float windStrength(float players);
[[nodiscard]] float windCode();

[[nodiscard]] const char*              campaign(); // this map's, as the file names it
[[nodiscard]] const char*              map();
[[nodiscard]] const za::Vector<Entry>& entries();
[[nodiscard]] const Entry*             find(const char* campaign, const char* map);
// Written: this map's line, or the campaign's (`wholeCampaign`); false: the file could not be written.
bool save(bool wholeCampaign);
// This map's line (or the campaign's) taken out, and what is left applied.
bool                      forget(bool wholeCampaign);
void                      reload(); // the file read again, this map's weather from it
[[nodiscard]] const char* fileName();
void                      useFile(const char* file); // a test's own file (null: the shipped one)

// The map's load (VR_NewMap's prewarm): the file, the rain map begun; after the light grid, its light.
void prepare();
void prepareLight();
// Once a host frame: the rain map's changes.
void frame(const WorldStep& step);
// ... and its sounds, once the screen is drawn (VR_WeatherSounds). They read and set the sound channels, so the sound
// mix on the pool must be done first: asked in frame(), while the screen is made, the main thread waited for that mix,
// just posted (S_MixKick), at every look: 2.2 ms a frame in ad_tears on a Quest 3 (fightsync, 2026-12-23).
void soundFrame();
void frame(const SeatStep& own); // each player's: the roof over them
// Each view, before its world is drawn: the wet look's numbers bound (uniform block 6, the rain map's unit); the gate
// the shader reads (the frame data's ambient light's w): 0 without it.
[[nodiscard]] float wetGate();
void                bindWet();
// The translucent pass, each view.
void drawTranslucent();
void shutdown();
void registerCommands();

} // namespace qvr::weather
