// vr_rainsound.cpp -- the rain heard (vr_rainsound.hpp).

#include "vr_rainsound.hpp"

#include "q_types.h"
#include "q_limits.h"
#include "bspfile.h"
#include "client.h"
#include "common.h"
#include "host.h"
#include "q_sound.h"
#include "glquake.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>

#include "tunables/vr_tunables_rain.hpp"
#include "vr_engine_render.hpp"
#include "vr_geom.hpp"
#include "vr_rainmap.hpp"
#include "vr_surface_material.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather.hpp"
#include "vr_weathersound.hpp"

namespace qvr::rainsound
{
using namespace weathersound; // (the voices, the look round)
namespace
{

enum Sound : int
{
    Bed,
    RoofWood,
    RoofStone,
    OnWater,
    OnFoliage,
    OnStone,
    Drop1,
    Drop2,
    Drop3,
    Drop4,
    SoundCount,
};
constexpr const char* soundFiles[SoundCount] = {
    "rain_light_bed",
    "rain_roof_wood",
    "rain_roof_stone",
    "rain_on_water",
    "rain_on_foliage",
    "rain_on_stone",
    "drop1",
    "drop2",
    "drop3",
    "drop4",
};

constexpr int   NEARBY            = 3; // the places round you
constexpr int   VOICES            = SIDES + 1 + NEARBY;
constexpr int   ROOF              = SIDES; // its voice
constexpr int   ENTITY            = -4000; // the voices' own entity numbers, downwards (no entity's)
constexpr float NEAR_MOST         = 300.f; // units: a place farther than this is given up
constexpr float ROOF_REACH        = 600.f; // units: no roof higher than this is heard
constexpr float SIDE_PITCH[SIDES] = {0.93f, 1.02f, 0.975f, 1.07f}; // (one recording four times over: never in step)

struct State
{
    sfx_t*  sfx[SoundCount]{};
    Voice   voices[VOICES]{};
    double  lastLook{-1.0};
    double  nextDrop{0.0};
    za::U32 turn{1}; // a hash's counter: where to look next
    bool    playing{false};
    Now     now;
};
State state; // seat-shared: the listener's rain

[[nodiscard]] float chance()
{
    state.turn      = state.turn * 747796405u + 2891336453u;
    const za::U32 w = ((state.turn >> ((state.turn >> 28u) + 4u)) ^ state.turn) * 277803737u;
    return static_cast<float>(((w >> 22u) ^ w) >> 8u) * (1.f / 16777216.f);
}

void stopAll()
{
    if (!state.playing)
    {
        return;
    }
    S_MixJoin();
    for (int i = 0; i < VOICES; ++i)
    {
        stop(state.voices[i], ENTITY - i);
    }
    state.playing = false;
}

// What the rain falls on at `p` (a little over it): the surface's name.
[[nodiscard]] debris::Material materialUnder(const glm::vec3& p)
{
    vec3_t at;
    geom::store(p + glm::vec3{0.f, 0.f, 4.f}, at);
    lightcache_t cache{};
    (void)R_LightPoint(at, 0.f, &cache);
    const qmodel_t* const world = cl.worldmodel;
    if (!world || cache.surfidx <= 0 || cache.surfidx > world->numsurfaces)
    {
        return debris::Material::Other;
    }
    const msurface_t& f = world->surfaces[cache.surfidx - 1];
    if (!f.texinfo || f.texinfo->texnum < 0 || f.texinfo->texnum >= world->numtextures)
    {
        return debris::Material::Other;
    }
    const texture_t* tx = world->textures[f.texinfo->texnum];
    return tx ? debris::materialOf(tx->name) : debris::Material::Other;
}

// The four sides: how open each is, and where from.
void lookBed(const glm::vec3& head)
{
    const Open& round = look(head);
    for (int s = 0; s < SIDES; ++s)
    {
        const Side& side = round.sides[s];
        Voice&      v    = state.voices[s];
        v.sfx            = v.sfx ? v.sfx : state.sfx[Bed];
        v.pitch          = SIDE_PITCH[s];
        // (in the rain yourself: it is all round you whatever the walls)
        v.want = 0.5f * (round.under ? za::max(side.share, 0.55f) : side.share);
        if (side.share > 0.f)
        {
            v.at = v.level > EAR_LEVEL ? v.at + (side.from - v.at) * 0.35f : side.from;
        }
        else if (round.under)
        {
            const float a = static_cast<float>(s) * 1.5707963f;
            v.at          = head + glm::vec3{za::cos(a), za::sin(a), 0.3f} * 64.f;
        }
    }
    state.now.open = round.all;
    state.now.bed  = round.all;
}

void lookRoof(const glm::vec3& head)
{
    Voice&    v = state.voices[ROOF];
    glm::vec3 roof;
    v.want = 0.f;
    if (!rainmap::roofAbove(head, ROOF_REACH, roof))
    {
        return;
    }
    // The ceiling over you: the sound comes from its underside, as thin as what is between it and the rain.
    const float     up      = (roof.z + 1.f) - head.z;
    const float     share   = worldtrace::line(head, head + glm::vec3{0.f, 0.f, up});
    const float     ceiling = head.z + up * share;
    const float     thick   = roof.z - ceiling;
    const float     high    = ceiling - head.z;
    const bool      wood    = materialUnder(roof) == debris::Material::Wood;
    sfx_t* const    sfx     = wood ? state.sfx[RoofWood] : state.sfx[RoofStone];
    const glm::vec3 at{head.x, head.y, ceiling - 6.f};
    v.want = za::clamp(1.f - (thick - 16.f) / 160.f, 0.f, 1.f) * za::clamp(1.2f - high / ROOF_REACH, 0.f, 1.f) *
             (wood ? 0.9f : 0.55f);
    state.now.woodRoof = wood;
    if (v.sfx && v.sfx != sfx && v.level > EAR_LEVEL)
    {
        v.nextSfx = sfx;
        v.nextAt  = at;
        return;
    }
    v.sfx = sfx;
    v.at  = v.level > EAR_LEVEL ? v.at + (at - v.at) * 0.35f : at;
}

// One place round you a look: a voice without one, or whose place is left behind, gets it.
void lookNear(const glm::vec3& head)
{
    const float     a = chance() * 6.2831853f, r = 40.f + 200.f * chance();
    const glm::vec3 p = head + glm::vec3{za::cos(a) * r, za::sin(a) * r, 0.f};
    rainmap::Fall   f;
    const bool      rained = rainmap::fallAt(p, f) && p.z >= f.bottom - 8.f && p.z - f.bottom < 200.f;
    const glm::vec3 at     = glm::vec3{glm::vec2{p} + rainmap::slope() * (p.z - f.bottom), f.bottom + 4.f};
    for (int k = 0; k < NEARBY; ++k)
    {
        Voice&      v    = state.voices[ROOF + 1 + k];
        const float dist = glm::length(v.at - head);
        const bool  old  = v.sfx && dist > NEAR_MOST;
        v.want           = v.sfx && !old ? za::clamp(1.1f - dist / NEAR_MOST, 0.f, 0.7f) : 0.f;
        if ((v.sfx && !old) || !rained || v.nextSfx)
        {
            continue;
        }
        bool close = false;
        for (int o = 0; o < NEARBY; ++o)
        {
            const Voice& w = state.voices[ROOF + 1 + o];
            close          = close || (o != k && w.sfx && glm::length(w.at - at) < 96.f);
        }
        if (close)
        {
            return;
        }
        sfx_t* sfx = state.sfx[OnWater];
        if (!f.liquid)
        {
            const debris::Material m = materialUnder(at);
            sfx                      = m == debris::Material::Natural ? state.sfx[OnFoliage]
                                       : m == debris::Material::Wood  ? state.sfx[RoofWood]
                                                                      : state.sfx[OnStone];
        }
        if (sfx)
        {
            v.nextSfx = sfx;
            v.nextAt  = at;
            v.pitch   = 0.94f + 0.12f * chance();
        }
        return;
    }
}

void singleDrop(const glm::vec3& head, const float often, const float volume)
{
    if (often <= 0.f || cl.time < state.nextDrop)
    {
        if (state.nextDrop > cl.time + 60.0)
        {
            state.nextDrop = 0.0; // (another map's clock)
        }
        return;
    }
    state.nextDrop      = cl.time + static_cast<double>((0.15f + 1.1f * chance()) / often);
    sfx_t*          sfx = state.sfx[Drop1 + static_cast<int>(chance() * 3.999f)];
    const float     a = chance() * 6.2831853f, r = 30.f + 130.f * chance();
    const glm::vec3 p = head + glm::vec3{za::cos(a) * r, za::sin(a) * r, 0.f};
    rainmap::Fall   f;
    if (!sfx || !rainmap::fallAt(p, f) || p.z < f.bottom - 60.f || p.z - f.bottom > 160.f)
    {
        return;
    }
    vec3_t org;
    geom::store(glm::vec3{glm::vec2{p} + rainmap::slope() * (p.z - f.bottom), f.bottom + 2.f}, org);
    S_StartSoundPitch(0, 0, sfx, org, za::min(1.f, volume * (0.35f + 0.5f * chance())), 1.8f, 0.85f + 0.35f * chance());
}

} // namespace

const Now& now()
{
    return state.now;
}

void prepare()
{
    // (the load stopped every sound: nothing of ours plays)
    for (Voice& v : state.voices)
    {
        v = Voice{};
    }
    state.playing  = false;
    state.lastLook = -1.0;
    state.nextDrop = 0.0;
    state.now      = Now{};
    for (int i = 0; i < SoundCount; ++i)
    {
        state.sfx[i] = nullptr;
        if (weather::raining())
        {
            state.sfx[i] = load(soundFiles[i]);
            state.now.files += state.sfx[i] ? 1 : 0;
        }
    }
}

void frame()
{
    if (!weather::raining() || !rainmap::ready() || cls.signon != SIGNONS || weather::now().sound <= 0.f)
    {
        stopAll();
        state.now.open = state.now.bed = state.now.roof = state.now.nearby = 0.f;
        state.now.voices                                                   = 0;
        return;
    }
    if (state.now.files == 0 && state.lastLook < 0.0)
    {
        prepare(); // (the rain came on after the load: the toggle, the studio)
    }
    if (realtime >= state.lastLook && realtime - state.lastLook < STEP)
    {
        return;
    }
    const float dt = state.lastLook < 0.0 ? 0.f : za::clamp(static_cast<float>(realtime - state.lastLook), 0.f, 0.25f);
    state.lastLook = realtime;
    if (state.now.files == 0)
    {
        return;
    }
    const glm::vec3         head = geom::vec(r_refdef.vieworg);
    const weather::Weather& w    = weather::now();
    // (a light rain, 1, at the tuned volume; louder slowly with more)
    const float volume = za::clamp(vr_rain_volume.value * w.sound * za::clamp(0.35f + 0.65f * w.rain, 0.f, 2.f), 0.f, 1.f);
    lookBed(head);
    lookRoof(head);
    lookNear(head);
    S_MixJoin(); // (the channels read on the main thread: the pool's mix done first)
    state.now.voices = 0;
    state.now.roof   = state.voices[ROOF].want;
    state.now.nearby = 0.f;
    for (int i = 0; i < VOICES; ++i)
    {
        state.now.voices += drive(state.voices[i], ENTITY - i, volume, dt) ? 1 : 0;
        state.now.nearby += i > ROOF ? state.voices[i].level : 0.f;
    }
    state.playing = state.playing || state.now.voices > 0;
    singleDrop(head, w.drops * za::clamp(w.rain, 0.f, 3.f), volume);
}

} // namespace qvr::rainsound
