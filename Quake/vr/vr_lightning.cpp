// vr_lightning.cpp -- the map's storm: its strikes, their flash, their bolts (vr_lightning.hpp).

#include "vr_lightning.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "glquake.h"
#include "host.h"
#include "render.h"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>
#include <glm/vec2.hpp>
#include <glm/vec4.hpp>

#include "cvars/vr_cvars_misc_r.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "tunables/vr_tunables_misc_s.hpp"
#include "vr_api_render.h"
#include "vr_client_scene.hpp"
#include "vr_geom.hpp"
#include "vr_glsl_flash.h"
#include "vr_rainmap.hpp"
#include "vr_thundersound.hpp"
#include "vr_trace_client.hpp"
#include "vr_weather.hpp"

#include <stdlib.h>

namespace qvr::lightning
{
namespace
{

constexpr float DEGREES   = 3.14159265f / 180.f;
constexpr float RISE      = 0.02f;  // seconds: a flicker's way up
constexpr float SOFT_RISE = 0.4f;   // ... the one swell's of Soft,
constexpr float SOFT_FALL = 1.6f;   // ... and down
constexpr float BOLT_FALL = 0.045f; // ... a bolt's fading after each flicker, (the last one's slower),
constexpr float BOLT_DARK = 0.06f;  // ... and where it is gone
constexpr float FOURTH    = 1.08f;  // seconds: a fourth flicker at the earliest (three at most in any second)
constexpr float DARK      = 0.004f; // under this it is over
constexpr float CLOUD_KM  = 1.3f;   // how high a bolt starts

// What the next strike was drawn by: another number (the studio's slider) draws it again.
struct Asked
{
    float least{0.f}, most{0.f}, nearKm{0.f}, farKm{0.f}, bolts{0.f};
    bool  operator==(const Asked&) const = default;
};

struct State
{
    Strike    now, next; // the one at work or the last; the next of the row
    Strike    asked;     // Strike Now's, waiting
    bool      hasAsked{false};
    Asked     by;
    za::U32   seed{1}, k{0};
    double    time{0.0};
    int       begun{0};
    bool      on{false};
    float     held{-1.f}; // vr_lightning_hold: the strike kept at this second of it (below 0: it runs)
    float     level{0.f}; // this frame's flash, 0..1, as the player has it
    float     shown{0.f}; // ... and its bolt
    glm::vec3 light{0.f};
    glm::vec4 bolt[QVR_BOLT_SEGMENTS]; // the last strike's, on the plane a unit in front of you its way: from, to
};
mem::ClientScene<State> scene{"lightning"}; // the map's storm, one for every seat
[[nodiscard]] State&    state()
{
    return scene.get();
}

// A row of numbers of a strike's own.
struct Dice
{
    za::U32             turn;
    [[nodiscard]] float chance()
    {
        turn            = turn * 747796405u + 2891336453u;
        const za::U32 w = ((turn >> ((turn >> 28u) + 4u)) ^ turn) * 277803737u;
        return static_cast<float>(((w >> 22u) ^ w) >> 8u) * (1.f / 16777216.f);
    }
    [[nodiscard]] float between(const float a, const float b)
    {
        return a + (b - a) * chance();
    }
};

[[nodiscard]] za::U32 mixed(za::U32 a, const za::U32 b)
{
    a ^= b + 0x9e3779b9u + (a << 6u) + (a >> 2u);
    a = (a ^ (a >> 16u)) * 0x45d9f3bu;
    return a ^ (a >> 16u);
}

[[nodiscard]] za::U32 mapSeed(const char* map)
{
    za::U32 h = 2166136261u;
    for (const char* c = map; *c; ++c)
    {
        h = (h ^ static_cast<za::U8>(*c)) * 16777619u;
    }
    return h;
}

[[nodiscard]] float smooth(const float x)
{
    const float c = za::clamp(x, 0.f, 1.f);
    return c * c * (3.f - 2.f * c);
}

// How bright a strike so far off is.
[[nodiscard]] float nearness(const float km)
{
    return 1.f / (1.f + km * 0.3f);
}

[[nodiscard]] Asked askedNow()
{
    const weather::Weather& w = weather::now();
    return Asked{w.flashMin, w.flashMax, w.strikeNear, w.strikeFar, w.bolts};
}

// The bolt: a crooked way down from the cloud, halved and pushed aside again and again, and three branches off it.
void makeBolt(const Strike& s)
{
    Dice          d{mixed(s.seed, 77u)};
    const float   height = za::clamp(CLOUD_KM / za::max(s.km, 0.1f), 0.24f, 0.9f);
    constexpr int MAIN   = QVR_BOLT_MAIN;
    glm::vec2     p[MAIN + 1];
    glm::vec4*    out = state().bolt;
    p[0]              = glm::vec2{d.between(-0.08f, 0.08f), height};
    p[MAIN]           = glm::vec2{d.between(-0.28f, 0.28f) * height, -0.04f};
    static_assert((MAIN & (MAIN - 1)) == 0);
    for (int step = MAIN; step > 1; step /= 2)
    {
        for (int i = step / 2; i < MAIN; i += step)
        {
            const glm::vec2 a = p[i - step / 2], b = p[i + step / 2];
            const glm::vec2 along = b - a;
            p[i]                  = (a + b) * 0.5f + glm::vec2{-along.y, along.x} * d.between(-0.19f, 0.19f) +
                                    along * d.between(-0.1f, 0.1f);
        }
    }
    int n = 0;
    for (int i = 0; i < MAIN; ++i)
    {
        out[n++] = glm::vec4{p[i], p[i + 1]};
    }
    float side = d.chance() < 0.5f ? -1.f : 1.f;
    for (int b = 0; b < QVR_BOLT_BRANCHES; ++b)
    {
        glm::vec2   at   = p[2 + b * 4 + static_cast<int>(d.chance() * 3.f)];
        float       lean = side * d.between(0.5f, 1.1f);
        const float each = height * d.between(0.035f, 0.075f);
        for (int i = 0; i < QVR_BOLT_BRANCH; ++i)
        {
            const float     a  = lean + d.between(-0.6f, 0.6f);
            const glm::vec2 to = at + glm::vec2{za::sin(a), -za::cos(a)} * each;
            out[n++]           = glm::vec4{at, to};
            at                 = to;
        }
        side = -side;
    }
}

void begin(const Strike& s)
{
    state().now = s;
    ++state().begun;
    makeBolt(s);
    thundersound::after(s);
}

// Whether a strike may start now: the last one's flickers are over for a second.
[[nodiscard]] bool rested(const double at)
{
    return state().now.pulses == 0 || at - state().now.at >= APART || at < state().now.at;
}

// vr_lightning_strike [km] [degrees] [seed]
void strike_f()
{
    if (!stormy())
    {
        Con_Printf("vr_lightning_strike: no storm here (a map's weather: `lightning`)\n");
        return;
    }
    strikeNow();
    Strike& s = state().asked;
    s.km      = Cmd_Argc() > 1 ? za::clamp(static_cast<float>(atof(Cmd_Argv(1))), 0.1f, 20.f) : s.km;
    s.way     = Cmd_Argc() > 2 ? static_cast<float>(atof(Cmd_Argv(2))) * DEGREES : s.way;
    if (Cmd_Argc() > 3)
    {
        const double at = s.at;
        const float  km = s.km, way = s.way;
        s      = drawn(static_cast<za::U32>(atoi(Cmd_Argv(3))), 1u, 0.0);
        s.at   = at;
        s.km   = km;
        s.way  = way;
        s.bolt = true;
    }
}

// vr_lightning_hold <seconds>: the last strike kept at that second of it, to look at (nothing: let go)
void hold_f()
{
    state().held = Cmd_Argc() > 1 ? za::max(0.f, static_cast<float>(atof(Cmd_Argv(1)))) : -1.f;
}

void info_f()
{
    if (!stormy())
    {
        Con_Printf("vr_lightning_info: no storm here (a map's weather: `lightning`)\n");
        return;
    }
    const Strike& s = state().now;
    Con_Printf(
        "vr_lightning_info: %d strikes so far, the next in %.1f s, %.1f km off; the last %.1f s ago, %.1f km off, %d flickers%s; "
        "the flash now %.2f\n",
        state().begun,
        nextIn(),
        static_cast<double>(state().next.km),
        s.pulses ? state().time - s.at : 0.0,
        static_cast<double>(s.km),
        s.pulses,
        s.bolt ? ", a bolt" : "",
        static_cast<double>(state().level));
}

} // namespace

Strike drawn(const za::U32 seed, const za::U32 k, const double from)
{
    const Asked a = askedNow();
    Strike      s;
    s.seed = mixed(seed, k);
    Dice        d{s.seed};
    const float least = za::max(a.least, static_cast<float>(APART));
    s.at              = from + static_cast<double>(d.between(least, za::max(least, a.most)));
    const float share = d.chance();
    s.km              = za::max(0.1f, a.nearKm + (za::max(a.nearKm, a.farKm) - a.nearKm) * share);
    s.way             = d.between(0.f, 360.f) * DEGREES;
    s.bolt            = d.chance() < a.bolts;
    const float many  = d.chance();
    s.pulses          = many < 0.3f ? 2 : many < 0.75f ? 3 : 4;
    const int best    = d.chance() < 0.6f ? 0 : 1;
    float     t       = 0.f;
    for (int i = 0; i < s.pulses; ++i)
    {
        s.start[i] = i == 3 ? za::max(t, FOURTH) : t;
        s.top[i]   = i == best ? 1.f : d.between(0.35f, 0.8f);
        s.fall[i]  = i == s.pulses - 1 ? d.between(0.16f, 0.26f) : d.between(0.05f, 0.1f);
        t          = s.start[i] + d.between(0.11f, 0.4f);
    }
    return s;
}

Strike after(const za::U32 seed, const double time, za::U32* const number)
{
    za::U32 k = 1;
    Strike  s = drawn(seed, k, 0.0);
    while (s.at <= time)
    {
        s = drawn(seed, ++k, s.at);
    }
    if (number)
    {
        *number = k;
    }
    return s;
}

float shape(const Strike& s, const float t, const bool soft)
{
    if (t < 0.f || s.pulses == 0)
    {
        return 0.f;
    }
    if (soft)
    {
        return SOFT * smooth(t / SOFT_RISE) * (1.f - smooth((t - SOFT_RISE) / SOFT_FALL));
    }
    float most = 0.f;
    for (int i = 0; i < s.pulses; ++i)
    {
        const float u = t - s.start[i];
        if (u > 0.f)
        {
            most = za::max(most, s.top[i] * za::min(1.f, u / RISE) * za::exp(-za::max(0.f, u - RISE) / s.fall[i]));
        }
    }
    return most;
}

float boltShape(const Strike& s, const float t, const bool soft)
{
    if (t < 0.f || s.pulses == 0)
    {
        return 0.f;
    }
    if (soft)
    {
        return SOFT * smooth(t / SOFT_RISE) * (1.f - smooth((t - SOFT_RISE) / SOFT_RISE));
    }
    float most = 0.f;
    for (int i = 0; i < s.pulses; ++i)
    {
        const float u    = t - s.start[i];
        const float fall = i == s.pulses - 1 ? BOLT_FALL * 1.4f : BOLT_FALL;
        if (u > 0.f)
        {
            const float left = za::exp(-za::max(0.f, u - RISE) / fall);
            most = za::max(most, s.top[i] * za::min(1.f, u / RISE) * za::max(0.f, left - BOLT_DARK) / (1.f - BOLT_DARK));
        }
    }
    return most;
}

bool stormy()
{
    return weather::now().lightning > 0.f && vr_rain.value != 0.f; // (Weather Effects Off: no storm, seen or heard)
}

bool wantsMap()
{
#ifdef __ANDROID__
    return false; // (the Quest world shader omits QVR_WET in shaders/world/world.frag)
#else
    return stormy() && vr_storm_flashes.value != 0.f;
#endif
}

bool lit()
{
    return state().level > 0.f;
}

const glm::vec3& light()
{
    return state().light;
}

float openAt(const glm::vec3& p)
{
    if (!rainmap::ready())
    {
        return worldtrace::seesSky(p, glm::vec3{0.f, 0.f, 1.f}) ? 1.f : 0.f;
    }
    constexpr glm::vec2 round[]{{0.f, 0.f}, {14.f, 0.f}, {-14.f, 0.f}, {0.f, 14.f}, {0.f, -14.f}};
    if (!rainmap::rainsAt(p) && !rainmap::underBoughs(p))
    {
        return 0.f; // (beside a wall: nothing from its other side)
    }
    float open = 0.f;
    for (const glm::vec2& r : round)
    {
        open += rainmap::rainsAt(p + glm::vec3{r, 0.f}) ? 0.2f : 0.f;
    }
    return open;
}

const Strike& last()
{
    return state().now;
}

int count()
{
    return state().begun;
}

double nextIn()
{
    return state().on ? state().next.at - state().time : 0.0;
}

void strikeNow()
{
    state().asked    = drawn(mixed(state().seed, 0x5eedu), static_cast<za::U32>(state().begun) + 1u, 0.0);
    state().asked.at = za::max(state().time, state().now.pulses ? state().now.at + APART : 0.0);
    state().hasAsked = true;
}

void reset()
{
    state() = State{};
}

double time()
{
    return state().time;
}

void frame(const double time, const char* const map, const bool others)
{
    const double was = state().time;
    state().time     = time;
    state().level    = 0.f;
    state().shown    = 0.f;
    state().light    = glm::vec3{0.f};
    if (!stormy())
    {
        state().on = false;
        return;
    }
    const bool jumped = state().time < was - 0.5 || state().time > was + 60.0; // (another game's clock: a load, a demo)
    const Asked by    = askedNow();
    if (!state().on || jumped || !(by == state().by))
    {
        if (!state().on || jumped)
        {
            state().seed = others ? mapSeed(map)
                                  : mixed(mapSeed(map), static_cast<za::U32>(static_cast<za::I64>(realtime * 1000.0)));
            state().now  = Strike{};
            state().on   = true;
        }
        state().by   = by;
        state().next = after(state().seed, state().time, &state().k);
    }
    if (state().hasAsked && state().time >= state().asked.at && rested(state().time))
    {
        state().hasAsked = false;
        state().asked.at = state().time;
        begin(state().asked);
    }
    while (state().time >= state().next.at)
    {
        // The recording course cues each strike from a panel, leaving quiet takes uninterrupted.
        if (rested(state().next.at) && state().time - state().next.at < 1.0 && (!map || q_strcasecmp(map, "vrspillway")))
        {
            begin(state().next);
        }
        ++state().k;
        state().next = drawn(state().seed, state().k, state().next.at);
    }
    const int players = static_cast<int>(za::clamp(vr_storm_flashes.value, 0.f, 2.f));
    if (players == 0 || state().now.pulses == 0)
    {
        return;
    }
    const float age   = state().held >= 0.f ? state().held : static_cast<float>(state().time - state().now.at);
    const float shone = age < 10.f ? shape(state().now, age, players == 1) : 0.f;
    if (shone > DARK)
    {
        state().level = shone;
        state().shown = boltShape(state().now, age, players == 1);
        state().light = glm::vec3{0.84f, 0.9f, 1.f} *
                        (shone * za::min(QVR_FLASH_TOP,
                                         za::clamp(weather::now().lightning, 0.f, 1.f) * nearness(state().now.km) *
                                             za::clamp(vr_storm_light.value, 0.f, 4.f)));
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_lightning_strike", strike_f);
    Cmd_AddCommand("vr_lightning_hold", hold_f);
    Cmd_AddCommand("vr_lightning_info", info_f);
}

} // namespace qvr::lightning

// The frame data's Flash and Bolt (shaders/common/framedata.glsl): 0 rgb the light on what lies open, w 1 where the
// rain's map can tell what does; 1 xyz the way to the strike, w how much the sky lights up; 2 xy its way along the
// ground, z the bolt's strength.
extern "C" void VR_LightningFrame(float flash[3][4], float bolt[QVR_BOLT_SEGMENTS][4])
{
    using namespace qvr;
    for (int i = 0; i < 3; ++i)
    {
        for (int k = 0; k < 4; ++k)
        {
            flash[i][k] = 0.f;
        }
    }
    if (!lightning::lit())
    {
        return; // (nothing reads the bolt then)
    }
    const lightning::State& s = lightning::state();
    geom::store(s.light, flash[0]);
    flash[0][3]      = lightning::wantsMap() && rainmap::ready() ? 1.f : 0.f;
    const float cosW = za::cos(s.now.way), sinW = za::sin(s.now.way);
    geom::store(glm::normalize(glm::vec3{cosW, sinW, 0.6f}), flash[1]);
    const float strength = s.level * za::clamp(weather::now().lightning, 0.f, 1.f);
    flash[1][3]          = strength * lightning::nearness(s.now.km) * za::clamp(vr_storm_sky.value, 0.f, 4.f);
    flash[2][0]          = cosW;
    flash[2][1]          = sinW;
    flash[2][2] = s.now.bolt ? za::min(1.f, s.shown * 1.6f * za::clamp(weather::now().lightning, 0.f, 1.f)) : 0.f;
    for (int i = 0; i < QVR_BOLT_SEGMENTS; ++i)
    {
        for (int k = 0; k < 4; ++k)
        {
            bolt[i][k] = s.bolt[i][k];
        }
    }
}

// A model's light (r_alias.c R_AliasLightFinish: 0.5 is Quake's full light), with the flash where it stands.
extern "C" void VR_LightningModel(const entity_t* e, float lightcolor[3])
{
    using namespace qvr;
    if (!lightning::lit())
    {
        return;
    }
    const glm::vec3 at   = geom::vec(e->origin) + glm::vec3{0.f, 0.f, 12.f};
    const float     open = lightning::openAt(at) * 0.8f;
    for (int k = 0; k < 3; ++k)
    {
        const float lit = lightcolor[k] + lightning::light()[k] * open;
        lightcolor[k]   = za::max(lightcolor[k], za::min(lit, QVR_FLASH_TOP));
    }
}
