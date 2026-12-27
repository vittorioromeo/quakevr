// vr_wind.cpp -- the map's gusts of wind (vr_wind.hpp).

#include "vr_wind.hpp"

#include "q_stdinc.h"
#include "q_types.h"
#include "q_defs.h"
#include "client.h"
#include "cmd.h"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "host.h"


#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"

#include <glm/geometric.hpp>

#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_api_render.h"
#include "vr_client_scene.hpp"
#include "vr_weather.hpp"

namespace qvr::gusts
{
namespace
{

constexpr float DEGREES = 3.14159265f / 180.f;
constexpr float RISE    = 0.35f; // the curve: up over this share of the length,
constexpr float FALL    = 0.45f; // ... down from this one on
constexpr float HUSH    = 1.5f;  // seconds at the least before a map's first gust

// What the next gust was drawn by: another number (the studio's slider) draws it again.
struct Asked
{
    float least{0.f}, most{0.f}, length{0.f}, turn{0.f};
};

struct State
{
    Gust       gusts[2];
    glm::dvec2 carried{0.0}; // by the gusts gone by
    Air        air;
    glm::vec2  middle{0.f}; // the map's
    double     time{0.0};
    float      step{0.f}; // the last frame's
    Asked      asked;
    za::U32    turn{1}; // a hash's counter
    int        begun{0};
    bool       on{false};
};
mem::ClientScene<State> scene{"wind"}; // the map's gusts, one wind for every seat
[[nodiscard]] State&    state()
{
    return scene.get();
}

[[nodiscard]] float chance()
{
    state().turn    = state().turn * 747796405u + 2891336453u;
    const za::U32 w = ((state().turn >> ((state().turn >> 28u) + 4u)) ^ state().turn) * 277803737u;
    return static_cast<float>(((w >> 22u) ^ w) >> 8u) * (1.f / 16777216.f);
}

[[nodiscard]] float between(const float a, const float b)
{
    return a + (b - a) * chance();
}

// A gust some time after `from`.
[[nodiscard]] Gust drawn(const double from, const weather::Weather& w)
{
    const float least = w.gustMin, most = za::max(w.gustMin, w.gustMax);
    Gust        g;
    g.start  = from + static_cast<double>(between(least, most));
    g.length = w.gustLength * between(LENGTH_LEAST, LENGTH_MOST);
    g.share  = between(SHARE_LEAST, 1.f);
    g.turn   = w.gustTurn * between(-1.f, 1.f);
    return g;
}

[[nodiscard]] double endOf(const Gust& g)
{
    return g.start + static_cast<double>(g.length);
}

[[nodiscard]] glm::vec2 wayOf(const Gust& g)
{
    const float a = (weather::now().windDir + g.turn) * DEGREES;
    return glm::vec2{za::cos(a), za::sin(a)};
}

[[nodiscard]] float strengthOf(const Gust& g)
{
    return g.share * weather::now().gust;
}

[[nodiscard]] float frontSpeed()
{
    return za::clamp(vr_wind_front.value, 50.f, 100000.f);
}

// Seconds since `g` began at `p` (below 0: not yet).
[[nodiscard]] double ageAt(const Gust& g, const glm::vec2& p)
{
    const float late = za::clamp(glm::dot(p - state().middle, wayOf(g)) / frontSpeed(), -LATE_MOST, LATE_MOST);
    return state().time - g.start - static_cast<double>(late);
}

void begin(const weather::Weather& w)
{
    state().gusts[0]       = Gust{}; // (share 0: none yet)
    state().gusts[0].start = state().time - 1000.0;
    state().gusts[1]       = drawn(state().time + static_cast<double>(HUSH) - static_cast<double>(w.gustMin), w);
    state().begun          = 0;
}

// vr_wind: the gusts now; vr_wind gust: the next one at once
void wind_f()
{
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "gust"))
    {
        blowNow();
        return;
    }
    if (!gusty())
    {
        Con_Printf("vr_wind: no gusts here (a map's weather: `gust`)\n");
        return;
    }
    for (int i = 0; i < 2; ++i)
    {
        const Gust& g = state().gusts[i];
        Con_Printf("vr_wind: the %s: %.1f s %s, %.1f s long, strength %.2f, %.0f degrees off\n",
                   i == 0 ? "last" : "next",
                   za::fabs(state().time - g.start),
                   state().time >= g.start ? "ago" : "from now",
                   static_cast<double>(g.length),
                   static_cast<double>(strengthOf(g)),
                   static_cast<double>(g.turn));
    }
    Con_Printf("vr_wind: %d so far; now %.2f at the map's middle\n", state().begun, static_cast<double>(strongNow()));
}

} // namespace

float shape(const float u)
{
    const auto smooth = [](const float x)
    {
        const float c = za::clamp(x, 0.f, 1.f);
        return c * c * (3.f - 2.f * c);
    };
    return smooth(u / RISE) * (1.f - smooth((u - FALL) / (1.f - FALL)));
}

float strongNow()
{
    return glm::length(at(state().middle));
}

double nextIn()
{
    return state().on ? state().gusts[1].start - state().time : 0.0;
}

double shapeSum(const double u)
{
    // (a smooth step's sum from 0 to x: x^3 - x^4 / 2)
    const auto sum = [](const double x)
    {
        const double c = za::clamp(x, 0.0, 1.0);
        return c * c * c * (1.0 - 0.5 * c);
    };
    const double rise = static_cast<double>(RISE), fall = static_cast<double>(FALL);
    const double top  = za::clamp(u, rise, fall) - rise;
    const double down = za::clamp((u - fall) / (1.0 - fall), 0.0, 1.0);
    return rise * sum(u / rise) + top + (1.0 - fall) * (down - sum(down));
}

bool gusty()
{
    return state().on;
}

void reset()
{
    const za::U32 turn = state().turn + static_cast<za::U32>(static_cast<za::I64>(realtime * 1000.0));
    state()            = State{};
    state().turn       = turn; // (other gusts at each load)
}

const Air& air()
{
    return state().air;
}

void frame(const glm::vec2& head)
{
    const weather::Weather& w    = weather::now();
    const bool              want = w.gust > 0.f;
    const double            was  = state().time;
    state().time                 = cl.time;
    if (!want)
    {
        state().on       = false;
        state().step     = 0.f;
        state().air.gust = glm::vec2{0.f};
        return;
    }
    const bool jumped = state().time < was - 0.5 || state().time > was + 60.0; // (another game's clock: a load, a demo)
    state().step      = jumped ? 0.f : za::clamp(static_cast<float>(state().time - was), 0.f, 0.25f);
    const Asked asked{w.gustMin, w.gustMax, w.gustLength, w.gustTurn};
    if (!state().on || jumped)
    {
        const qmodel_t& m = *cl.worldmodel;
        state().middle    = glm::vec2{m.mins[0] + m.maxs[0], m.mins[1] + m.maxs[1]} * 0.5f;
        state().on        = true;
        begin(w);
    }
    else if ((asked.least != state().asked.least || asked.most != state().asked.most ||
              asked.length != state().asked.length || asked.turn != state().asked.turn) &&
             state().time < state().gusts[1].start - static_cast<double>(LATE_MOST))
    {
        state().gusts[1] = drawn(za::max(state().time, endOf(state().gusts[0])), w);
    }
    state().asked = asked;
    if (was < state().gusts[1].start && state().time >= state().gusts[1].start)
    {
        ++state().begun;
    }
    // The last one gone by everywhere and the next begun: that one is the last now. (The next one's earliest place is
    // always later than this: the least pause and the least length together are longer than the front's own delay.)
    if (state().time >= state().gusts[1].start && state().time > endOf(state().gusts[0]) + static_cast<double>(LATE_MOST))
    {
        const Gust& g = state().gusts[0];
        state().carried += glm::dvec2{wayOf(g) * strengthOf(g)} * (static_cast<double>(g.length) * shapeSum(1.0));
        state().gusts[0] = state().gusts[1];
        state().gusts[1] = drawn(endOf(state().gusts[0]), w);
    }
    const glm::vec2 now = at(head);
    state().air.carried += glm::dvec2{(state().air.gust + now) * 0.5f} * static_cast<double>(state().step);
    state().air.gust = now;
}

glm::vec2 at(const glm::vec2& p)
{
    glm::vec2 sum{0.f};
    if (!state().on)
    {
        return sum;
    }
    for (const Gust& g : state().gusts)
    {
        const float u = static_cast<float>(ageAt(g, p) / static_cast<double>(g.length));
        if (u > 0.f && u < 1.f)
        {
            sum += wayOf(g) * (strengthOf(g) * shape(u));
        }
    }
    return sum;
}

glm::dvec2 carried(const glm::vec2& p)
{
    glm::dvec2 sum = state().carried;
    if (!state().on)
    {
        return glm::dvec2{0.0};
    }
    for (const Gust& g : state().gusts)
    {
        const double length = static_cast<double>(g.length);
        sum += glm::dvec2{wayOf(g) * strengthOf(g)} * (length * shapeSum(za::clamp(ageAt(g, p) / length, 0.0, 1.0)));
    }
    return sum;
}

double clock()
{
    return state().time;
}

const Gust& gust(const int i)
{
    return state().gusts[za::clamp(i, 0, 1)];
}

int count()
{
    return state().begun;
}

void blowNow()
{
    Gust& g = state().gusts[1];
    if (state().on && state().time < g.start)
    {
        // (as soon as the last one is out of the way; its front reaches the near edge first)
        g.start = za::max(state().time + static_cast<double>(LATE_MOST) * 0.5, endOf(state().gusts[0]) + 0.1);
    }
}

Gust sample()
{
    return drawn(0.0, weather::now());
}

void registerCommands()
{
    Cmd_AddCommand("vr_wind", wind_f);
}

} // namespace qvr::gusts

// The frame data's Wind (shaders/common/framedata.glsl): 0 xy the map's middle, z the most a place is late (0: no
// gusts), w the last frame's seconds; each gust two: xy its way times its strength, z seconds since it began at the
// middle, w one over its length; xy its front's seconds late a unit along; then what the readers do with it: 2.zw the
// grass's bend (radians) and the moss's, 4.zw the boughs' swing in a calm and in a gust; 5 xy the dust carried along
// (units), z the boughs' clock.
extern "C" void VR_WindFrame(float out[6][4])
{
    using namespace qvr;
    for (int i = 0; i < 6; ++i)
    {
        for (int k = 0; k < 4; ++k)
        {
            out[i][k] = 0.f;
        }
    }
    const float players = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    glm::vec2   dir;
    float       strength = 0.f;
    if (weather::wind(dir, strength)) // (a map without a wind of its own: its boughs hang still, as ever)
    {
        out[4][2] = za::clamp(vr_wind_trees_calm.value, 0.f, 1.f) * za::min(players * strength, 4.f);
    }
    out[5][2] = static_cast<float>(gusts::state().time);
    if (!gusts::state().on)
    {
        return;
    }
    out[0][0] = gusts::state().middle.x;
    out[0][1] = gusts::state().middle.y;
    out[0][2] = gusts::LATE_MOST;
    out[0][3] = gusts::state().step;
    for (int i = 0; i < 2; ++i)
    {
        const gusts::Gust& g   = gusts::state().gusts[i];
        const glm::vec2    way = gusts::wayOf(g);
        float* const       a   = out[1 + i * 2];
        a[0]                   = way.x * gusts::strengthOf(g);
        a[1]                   = way.y * gusts::strengthOf(g);
        a[2]                   = static_cast<float>(za::clamp(gusts::state().time - g.start, -1000.0, 1000.0));
        a[3]                   = 1.f / g.length;
        out[2 + i * 2][0]      = way.x / gusts::frontSpeed();
        out[2 + i * 2][1]      = way.y / gusts::frontSpeed();
    }
    const float own       = za::min(players, 1.f); // (Grass Wind at 0: nothing on the ground moves)
    out[2][2]             = za::clamp(vr_wind_grass.value, 0.f, 4.f) * own;
    out[2][3]             = za::clamp(vr_wind_moss.value, 0.f, 4.f) * own;
    out[4][3]             = za::clamp(vr_wind_trees.value, 0.f, 4.f) * own;
    const glm::dvec2 dust = gusts::carried(gusts::state().middle) *
                            static_cast<double>(za::clamp(vr_wind_dust.value, 0.f, 500.f) * own);
    out[5][0]             = static_cast<float>(dust.x);
    out[5][1]             = static_cast<float>(dust.y);
}
