// vr_wetlights.cpp -- the lights mirrored on wet ground (vr_wetlights.hpp).

#include "vr_wetlights.hpp"
#include "tunables/vr_tunables_rain.hpp"
#include <glm/common.hpp>
#include <glm/exponential.hpp>
#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include "q_stdinc.h"
#include "q_types.h"
#include "client.h"
#include "console.h"
#include "glquake.h"
#include "host.h"
#include "render.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "vr_api_content.h"
#include "vr_brushlight.hpp"
#include "vr_carvesupport.hpp"
#include "vr_geom.hpp"
#include "vr_glsl_wet.h"
#include "vr_main.hpp"
#include "vr_trace_client.hpp"
#include "vr_walltorch.hpp"
#include "vr_entlists.hpp"

namespace qvr::wetlights
{
namespace
{

constexpr int   LINES      = 5;     // to a light: from the eye and from a step to each side of it
constexpr float STEP       = 28.f;  // units
constexpr int   LINES_DONE = 12;    // a frame, over all the lights in reach
constexpr float SECONDS    = 0.35f; // one coming or going
constexpr float HOLD       = 1.3f;  // one that is shown gives way only to one this much stronger
constexpr float FLAME      = 40.f; // units: a flame stands in its bowl, a lantern in its frame: the last ones not asked

struct Lamp
{
    glm::vec3 at{0.f}, colour{0.f};
    int       light{-1};    // brushlight's (-1: the sun's or a torch's that came with no light of the map)
    int       entity{-1};   // the torch it follows
    bool      sun{false};   // `at` the way to it
    bool      torch{false}; // a wall torch's light: nothing without its torch
    bool      taken{false};
    unsigned  clear{0}; // the lines with nothing in the way, a bit each
    int       line{0};  // the next one asked
    float     there{0.f}, seen{0.f}, slot{0.f};
    float     level{1.f}; // a taken torch's fire
    float     lit{0.f}, front{0.f}, worth{0.f};
    bool      holds{false}, wanted{false};
};
struct State
{
    za::Vector<Lamp> lamps;
    const qmodel_t*  world{nullptr};
    int              generation{-1}, frame{-1}, count{0};
    za::SizeT        turn{0};
    glm::vec3        starts[LINES]{}; // off the eye
    int              start{1};
    glm::vec4        lights[QVR_WET_LIGHTS * 2]{};
};
State state[MAX_SPLITSEATS]; // by seat (CL_SeatIndex), for the frame's first eye of it

[[nodiscard]] State& mine()
{
    return state[CL_SeatIndex()];
}

// A light's colour deeper in its hue: as it is, over dark stone its reflection looks washed out.
[[nodiscard]] glm::vec3 deeper(const glm::vec3& c)
{
    return c * glm::sqrt(glm::max(c, glm::vec3{0.f}));
}

[[nodiscard]] float strongest(const glm::vec3& c)
{
    return za::max(c.r, za::max(c.g, c.b));
}

// A wall torch that stays on its wall (vr_walltorch 0: a static entity): its light as any other's.
[[nodiscard]] bool isStatic(const glm::vec3& at)
{
    for (int i = 0; i < cl.num_statics; ++i)
    {
        const entity_t& e = cl_static_entities[i];
        if (e.model && glm::distance(geom::vec(e.origin), at) < 24.f)
        {
            return true;
        }
    }
    return false;
}

void read()
{
    mine()            = State{};
    mine().world      = cl.worldmodel;
    mine().generation = worldGeneration();
    glm::dvec3 way{0.0}, skyColour{1.0}, colour{1.0};
    double     sky = 0.0, sun = 0.0;
    if (brushlight::sunWay(way))
    {
        brushlight::skyKeys(sky, skyColour, sun, colour);
        Lamp l;
        l.at     = glm::vec3{way};
        l.colour = deeper(glm::vec3{colour}) * za::min(static_cast<float>(sun) / 320.f, 1.5f);
        l.sun    = true;
        mine().lamps.pushBack(l);
    }
    for (int i = 0, n = brushlight::lightCount(); i < n; ++i)
    {
        brushlight::LightView v;
        if (!brushlight::lightView(i, v) || v.generated || v.sky || v.value < 100.0)
        {
            continue;
        }
        Lamp l;
        l.at     = glm::vec3{v.origin};
        l.colour = deeper(glm::vec3{v.colour}) * za::min(static_cast<float>(v.value) / 200.f, 1.5f);
        l.light  = i;
        l.torch  = carvesupport::itemAt(v.origin) >= 0 && !isStatic(l.at); // (a standing flame is static too)
        mine().lamps.pushBack(l);
    }
}

// The lamp of torch `entity`, now at `at`: its own, else its wall's light's, else a new one.
[[nodiscard]] Lamp& lampOf(const int entity, const glm::vec3& at, const bool onWall)
{
    Lamp *wall = nullptr, *unused = nullptr;
    float nearest = 24.f;
    for (Lamp& l : mine().lamps)
    {
        if (l.entity == entity)
        {
            return l;
        }
        if (onWall && l.torch && l.entity < 0 && glm::distance(l.at, at) < nearest)
        {
            nearest = glm::distance(l.at, at);
            wall    = &l;
        }
        if (l.light < 0 && !l.sun && l.there <= 0.f && !l.holds)
        {
            unused = &l;
        }
    }
    if (wall)
    {
        wall->entity = entity;
        return *wall;
    }
    Lamp fresh;
    fresh.entity = entity;
    fresh.colour = deeper(glm::vec3{1.f, 0.62f, 0.3f}); // (one that came from another map: no light of this one's)
    for (const Lamp& l : mine().lamps)
    {
        if (l.torch)
        {
            fresh.colour = l.colour;
            break;
        }
    }
    if (unused)
    {
        *unused = fresh;
        return *unused;
    }
    mine().lamps.pushBack(fresh);
    return mine().lamps.back();
}

// Where the torches are now, and which burn.
void followTorches(const float step)
{
    for (Lamp& l : mine().lamps)
    {
        l.wanted = !l.torch && l.entity < 0; // (here: whether there is a light at all)
    }
    for (const int i : entlists::here(ENTLIST_FIRE))
    {
        const entity_t& e = cl_entities[i];
        if (!walltorch::isStick(e) || e.msgtime != cl.mtime[0])
        {
            continue;
        }
        const bool wall  = walltorch::onWall(e);
        glm::vec3  at    = geom::vec(e.origin);
        float      level = 1.f;
        if (!wall && !walltorch::fire(i, at, level))
        {
            continue;
        }
        Lamp& l  = lampOf(i, at, wall);
        l.wanted = true;
        l.taken  = !wall;
        l.level  = level;
        if (!wall)
        {
            l.at = at;
        }
    }
    for (Lamp& l : mine().lamps)
    {
        l.there = za::clamp(l.there + (l.wanted ? step : -step), 0.f, 1.f);
    }
}

// How bright it is now: its style's flicker, dimmed or out (shot, carved), a taken torch's fire.
[[nodiscard]] float brightness(const Lamp& l)
{
    brushlight::LightView v;
    if (l.light < 0 || !brushlight::lightView(l.light, v))
    {
        return l.sun ? 1.f : l.level;
    }
    const float style = static_cast<float>(d_lightstylevalue[v.style & (MAX_LIGHTSTYLES - 1)]) / 264.f;
    return l.taken ? l.level * style : (v.off ? 0.f : za::clamp(1.f - static_cast<float>(v.dim), 0.f, 4.f) * style);
}

// The next few lines asked, each light in reach in its turn.
void look(const glm::vec3& eye)
{
    mine().start = mine().start % (LINES - 1) + 1; // (1 to 4; 0 is the eye itself)
    const int k  = mine().start;
    const glm::vec3 side = k < 3 ? glm::vec3{k == 1 ? STEP : -STEP, 0.f, 0.f} : glm::vec3{0.f, k == 3 ? STEP : -STEP, 0.f};
    mine().starts[k]      = side * za::max(worldtrace::line(eye, eye + side) - 0.1f, 0.f);
    const za::SizeT total = mine().lamps.size();
    int             left  = LINES_DONE;
    for (za::SizeT i = 0; i < total && left > 0; ++i)
    {
        mine().turn = (mine().turn + 1) % total;
        Lamp& l     = mine().lamps[mine().turn];
        if (l.sun)
        {
            l.clear = brushlight::sunSeen(glm::dvec3{eye}) ? (1u << LINES) - 1u : 0u;
            --left;
            continue;
        }
        if (l.worth <= 0.f)
        {
            continue;
        }
        const glm::vec3 from   = eye + mine().starts[l.line];
        const float     length = glm::length(l.at - from);
        const bool      clear  = length <= FLAME || worldtrace::line(from, l.at) * length >= length - FLAME;
        l.clear                = (l.clear & ~(1u << l.line)) | (clear ? 1u << l.line : 0u);
        l.line                 = (l.line + 1) % LINES;
        --left;
    }
}

void choose()
{
    const glm::vec3 eye   = geom::vec(r_refdef.vieworg);
    const glm::vec3 ahead = geom::vec(vpn); // (one behind you can't lie on the ground you see)
    const float     step  = za::clamp(static_cast<float>(host_frametime) / SECONDS, 0.f, 1.f);
    const int       most  = za::clamp(static_cast<int>(vr_rain_wet_count.value), 0, QVR_WET_LIGHTS);
    followTorches(step);
    for (Lamp& l : mine().lamps)
    {
        const float away = l.sun ? 0.f : glm::length(l.at - eye);
        l.front = l.sun || away < 1.f ? 1.f : glm::smoothstep(-0.35f, 0.1f, glm::dot(l.at - eye, ahead) / away);
        l.lit   = brightness(l) * l.there;
        // (for the lines: whatever is in reach, seen or not)
        l.worth = l.sun ? 10.f : strongest(l.colour) * za::max(1.f - away / (reach * 1.4f), 0.f) * za::min(l.lit, 1.f);
    }
    look(eye);
    int held = 0;
    for (Lamp& l : mine().lamps)
    {
        int lines = 0;
        for (int k = 0; k < LINES; ++k)
        {
            lines += l.clear >> k & 1u;
        }
        // (in sight from three of the five: all of it)
        const float want = l.worth > 0.f ? za::min(static_cast<float>(lines) / 3.f, 1.f) : 0.f;
        l.seen           = want > l.seen ? za::min(l.seen + step, want) : za::max(l.seen - step, want);
        l.worth *= l.seen * (0.2f + 0.8f * l.front);
        l.wanted = false;
        held += l.holds ? 1 : 0;
    }
    // The strongest, one after another: a place for each that has none, once there is one free.
    for (int k = 0; k < most; ++k)
    {
        Lamp* best = nullptr;
        for (Lamp& l : mine().lamps)
        {
            if (!l.wanted && l.worth > 0.f &&
                (!best || l.worth * (l.holds ? HOLD : 1.f) > best->worth * (best->holds ? HOLD : 1.f)))
            {
                best = &l;
            }
        }
        if (!best)
        {
            break;
        }
        best->wanted = true;
    }
    for (Lamp& l : mine().lamps)
    {
        if (l.holds)
        {
            const bool hidden = l.front * l.seen * l.lit <= 0.004f; // (nothing of it shown: no fade needed)
            l.slot = hidden ? (l.wanted ? 1.f : 0.f) : za::clamp(l.slot + (l.wanted ? step : -step), 0.f, 1.f);
            if (!l.wanted && l.slot <= 0.f)
            {
                l.holds = false;
                --held;
            }
        }
    }
    mine().count = 0;
    for (Lamp& l : mine().lamps)
    {
        if (l.wanted && !l.holds && held < most)
        {
            l.holds = true;
            l.slot  = 0.f;
            ++held;
        }
        const float strength = l.holds ? l.front * l.seen * l.lit * l.slot : 0.f;
        if (strength > 0.004f && mine().count < QVR_WET_LIGHTS)
        {
            mine().lights[mine().count * 2]     = glm::vec4{l.at, l.sun ? 0.f : 1.f};
            mine().lights[mine().count * 2 + 1] = glm::vec4{l.colour * strength, 0.f};
            ++mine().count;
        }
    }
}

} // namespace

void prepare()
{
    if (mine().world != cl.worldmodel || mine().generation != worldGeneration())
    {
        read();
    }
}

Lights frame()
{
    prepare();
    if (mine().frame != host_framecount)
    {
        mine().frame = host_framecount;
        choose();
    }
    return {mine().count, mine().lights};
}

int count()
{
    return static_cast<int>(mine().lamps.size());
}

View view(const int i)
{
    const Lamp& l = mine().lamps[static_cast<za::SizeT>(i)];
    return {l.at, l.entity, l.taken, l.seen, l.holds ? l.front * l.seen * l.lit * l.slot : 0.f, (l.clear & 1u) != 0u, l.worth};
}

void forget()
{
    for (State& s : state)
    {
        s = State{};
    }
}

void print(const bool all)
{
    Con_Printf("  mirrored on wet ground: %d of %d lights (at most %d)\n", mine().count, count(), QVR_WET_LIGHTS);
    if (!all)
    {
        return;
    }
    const glm::vec3 eye = geom::vec(r_refdef.vieworg);
    for (int i = 0; i < count(); ++i)
    {
        const View  v    = view(i);
        const Lamp& l    = mine().lamps[static_cast<za::SizeT>(i)];
        const float away = l.sun ? 0.f : glm::distance(v.at, eye);
        if (away < reach * 1.4f)
        {
            Con_Printf(
                "  %3d: %s %.0f %.0f %.0f, %.0f away, worth %.3f, seen %.2f (eye's line %s), front %.2f, lit %.2f, "
                "shown %.2f\n",
                i,
                l.sun ? "sun" : (v.taken ? "taken torch" : (l.torch ? "wall torch" : "light")),
                static_cast<double>(v.at.x),
                static_cast<double>(v.at.y),
                static_cast<double>(v.at.z),
                static_cast<double>(away),
                static_cast<double>(v.worth),
                static_cast<double>(v.seen),
                v.straight ? "clear" : "blocked",
                static_cast<double>(l.front),
                static_cast<double>(l.lit),
                static_cast<double>(v.shown));
        }
    }
}

} // namespace qvr::wetlights
