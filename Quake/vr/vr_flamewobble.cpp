// vr_flamewobble.cpp -- see vr_flamewobble.hpp.

#include "vr_clientstamp.hpp"
#include "vr_seat_dispatch.hpp"
#include "vr_geomod.hpp"
#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "common.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "host.h"
#include "vr_modelmetadata.hpp"
#include "vr_flamewobble.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_w.hpp"
#include "vr_framestep.hpp"
#include "vr_geom.hpp"
#include "vr_hands.hpp"
#include "vr_held.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_weather.hpp"
#include "vr_wind.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/UIntPtrT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"


namespace qvr::flamewobble
{
namespace
{

constexpr float omega     = 8.8f;  // the spring's own frequency, radians a second (1.4 Hz)
constexpr float damping   = 0.45f; // its damping ratio: a little overshoot back (a fifth), settled in about a second
constexpr float push      = 16.f;  // a push's acceleration (lean a second squared) a m/s of excess speed, at the flame
constexpr float mostLean  = 0.8f;  // the most a flame leans (sideways units a unit up: 39 degrees)
constexpr float reachBase = 5.f;   // units: a hand pushes a flame within this of its axis, and
constexpr float reachPerHeight = 0.25f; // this share of its height more
constexpr float farthest = 64.f; // units: a flame model's origin farther than this from every fast hand is not looked at
constexpr float stillLean  = 1e-3f; // a spring this still is dropped
constexpr float stillRate  = 1e-2f;
constexpr float gustReach  = 14.f;        // units round a fast hand the fire and smoke particles are carried along
constexpr float gustShare  = 0.5f;        // at this share of the hand's speed
constexpr float jumpSpeed  = 15.f;        // m/s: faster is a jump (a teleport, tracking lost and found): no push
constexpr float subStep    = 1.f / 120.f; // seconds: the springs' longest step
constexpr float handSmooth = 0.03f; // seconds: the hands' speeds smoothed over about this (a frame's jitter is no push)
constexpr float windMost   = 0.65f; // the most the wind leans a flame (33 degrees)
constexpr float lookAgain  = 12.f;  // units a flame is carried before the sky over it is looked at again,
constexpr float lookPause  = 0.1f;  // ... and the seconds between two looks
constexpr int   looksFrame = 8;     // flames looked at a frame
constexpr za::UIntPtrT sourceBit = za::UIntPtrT{1} << (sizeof(za::UIntPtrT) * 8 - 1); // sources' keys (not pointers)

struct Wobble
{
    glm::vec2   lean{0.f}, rate{0.f};
    glm::vec2   force{0.f};      // this frame's push
    int         pushedFrame{-1}; // host_framecount it was last pushed in
    ClientStamp pushedTime;      // cl.time ...
    float       peak{0.f};       // the most it leant since vr_flame_wobble_info
};

struct Source
{
    za::UIntPtrT key;
    glm::vec3    foot;
    float        height;
    Carrier      carrier;
};

// The sky over a flame, on a map with a wind.
struct Shelter
{
    unsigned  carve = 0;
    glm::vec3 at{0.f}; // its middle now
    glm::vec3 lookedAt{0.f};
    double    time{-1.0}; // cl.time it was looked at (-1: not yet)
    float     sky{0.f};   // then: 0 a roof .. 1 the open
    float     open{0.f};  // eased
    int       frame{-1};  // host_framecount it was last there
};

struct FlamewobbleSprings
{
    ankerl::unordered_dense::map<za::UIntPtrT, Wobble>  wobbles;
    ankerl::unordered_dense::map<za::UIntPtrT, Shelter> shelters;
    za::Vector<Source> sources;     // the flames drawn by their own code, registered since the last frame()
    za::Vector<Source> lastSources; // ... the last frame's (vr_flame_wobble_info)
    auto               members()
    {
        return mem::list(wobbles, shelters, sources, lastSources);
    }
};
mem::Cache<FlamewobbleSprings> springs{"flame wobble", mem::MapChange | mem::GameDirChange | mem::ModelReload};

struct Hand
{
    glm::vec3 pos{0.f};    // world
    glm::vec3 room{0.f};   // in the play space (its own motion left out)
    glm::vec3 vel{0.f};    // m/s, world axes, the play space's motion left out
    float     speed{0.f};  // m/s, horizontal
    bool      fast{false}; // past vr_flame_wobble_speed: it pushes
    int       holds{0};    // the entity in it
};
struct SeatHands
{
    Hand hand[2];
    bool roomKnown{false};
    bool fresh{false}; // read since the last frame(): a player gone or dead stirs nothing
};
seat::PerSeat<SeatHands, seat::Lifetime::Managed, seat::Replication::Local> seatHands;

// The hands that push this frame, every local player's.
struct Pushing
{
    const Hand* hand[2 * seat::maxSeats];
    int         id[2 * seat::maxSeats]; // handOf
    int         count{0};
};
double lastTime = -1.0;
int    pushes = 0, looked = 0; // since vr_flame_wobble_info

[[nodiscard]] float strength()
{
    return za::clamp(vr_flame_wobble_strength.value, 0.f, 4.f);
}

// A map flame model which is nothing but fire (progs/flame2.mdl, AD's pyre): its frame's foot and top along its own z
// (model units).
[[nodiscard]] bool flameModel(const entity_t& e, float& base, float& top)
{
    if (!e.model || e.model->type != mod_alias || e.alpha == ENTALPHA_ZERO ||
        (!modelmeta::is(e.model, modelmeta::Id::Flame2) && !modelmeta::is(e.model, modelmeta::Id::AdFlameBig)))
    {
        return false;
    }
    const auto* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(e.model));
    if (!hdr || hdr->poseverttype != aliashdr_t::PV_QUAKE1 || hdr->numframes <= 0)
    {
        return false;
    }
    const auto& frame = hdr->frames[za::clamp(int(e.frame), 0, hdr->numframes - 1)];
    base              = hdr->scale_origin[2] + hdr->scale[2] * frame.bboxmin.v[2];
    top               = hdr->scale_origin[2] + hdr->scale[2] * frame.bboxmax.v[2];
    return top > base;
}

// `fn` for the map's statics, then for its live entities.
template <typename F>
void forEachEntity(F&& fn)
{
    for (int i = 0; i < cl.num_statics; i++)
    {
        fn(cl_static_entities[i], "static flame", i);
    }
    for (const int i : entlists::here(ENTLIST_FIRE))
    {
        if (const entity_t& e = cl_entities[i]; e.msgtime == cl.mtime[0])
        {
            fn(e, "flame entity", i);
        }
    }
}

[[nodiscard]] float distanceToSegment(const glm::vec3& p, const glm::vec3& a, const glm::vec3& b)
{
    const glm::vec3 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    const float     t    = len2 > 1e-6f ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.f;
    return glm::distance(p, a + ab * t);
}

void describe(za::UIntPtrT key, char* out, int size)
{
    const auto* e = reinterpret_cast<const entity_t*>(key);
    if (key & sourceBit)
    {
        const unsigned k = static_cast<unsigned>(key & 0xffffffffu);
        q_snprintf(out,
                   size,
                   k >= 0x30000u   ? "pilot light %u"
                   : k >= 0x20000u ? "wall torch %u"
                                   : "source %u",
                   k & 0xffffu);
    }
    else if (e >= cl_static_entities && e < cl_static_entities + MAX_STATIC_ENTITIES)
    {
        q_snprintf(out, size, "static flame %d", static_cast<int>(e - cl_static_entities));
    }
    else if (cl_entities && e >= cl_entities && e < cl_entities + cl.num_entities)
    {
        q_snprintf(out, size, "flame entity %d", static_cast<int>(e - cl_entities));
    }
    else
    {
        q_snprintf(out, size, "flame %p", static_cast<const void*>(e));
    }
}

// The fast hands near a flame from `foot` to `tip`: their push on its spring this frame.
void pushFlame(const Pushing& from, za::UIntPtrT key, const glm::vec3& foot, const glm::vec3& tip, float height, const Carrier& carrier)
{
    looked++;
    const float threshold = za::max(0.f, vr_flame_wobble_speed.value);
    const float reach     = reachBase + reachPerHeight * za::max(0.f, height);
    glm::vec2   force{0.f};
    int         by      = -1;
    float       nearest = 0.f;
    for (int h = 0; h < from.count; h++)
    {
        const Hand& hd = *from.hand[h];
        if (from.id[h] == carrier.hand || (carrier.entity > 0 && hd.holds == carrier.entity))
        {
            continue;
        }
        const float d = distanceToSegment(hd.pos, foot, tip);
        if (d >= reach)
        {
            continue;
        }
        const float     w   = 1.f - d / reach;
        const glm::vec2 dir = glm::vec2{hd.vel.x, hd.vel.y} / hd.speed;
        force += dir * (push * strength() * w * (hd.speed - threshold));
        by      = h;
        nearest = d;
    }
    if (by < 0)
    {
        return;
    }
    Wobble& wb = springs.wobbles[key];
    if (vr_debug_flame_wobble.value >= 1.f && !wb.pushedTime.within(0.1))
    {
        char what[48];
        describe(key, what, sizeof(what));
        Con_Printf("flame wobble: %s pushed by the %s hand, %.1f units off its axis (reach %.1f), %.2f m/s\n",
                   what,
                   from.id[by] % 2 == HAND_MAIN ? "main" : "off",
                   nearest,
                   reach,
                   from.hand[by]->speed);
    }
    wb.force += force;
    wb.pushedFrame = host_framecount;
    wb.pushedTime.mark();
    pushes++;
}

void readHands(SeatHands& now, const hands::State& s, float dt)
{
    const float threshold = za::max(0.f, vr_flame_wobble_speed.value);
    const float perMetre  = units::metresToUnits();
    for (int h = 0; h < 2; h++)
    {
        Hand&           hd   = now.hand[h];
        const glm::vec3 room = hands::rotateYaw(s.pos[h] - s.spaceOrigin, -s.turnYaw);
        if (!s.valid || !now.roomKnown)
        {
            hd.vel = glm::vec3{0.f};
        }
        else if (dt > 0.f)
        {
            const glm::vec3 raw = hands::rotateYaw((room - hd.room) / (dt * perMetre), s.turnYaw);
            hd.vel = glm::length(raw) > jumpSpeed ? glm::vec3{0.f} : glm::mix(hd.vel, raw, 1.f - za::exp(-dt / handSmooth));
        }
        hd.pos   = s.pos[h];
        hd.room  = room;
        hd.speed = glm::length(glm::vec2{hd.vel.x, hd.vel.y});
        hd.fast  = hd.speed > threshold && hd.speed > 1e-3f;
        hd.holds = held::heldEntity(h);
    }
    now.roomKnown = s.valid;
    now.fresh     = true;
}

// The map's flame models near a fast hand (the statics and the live entities).
void pushModels(const Pushing& by)
{
    const auto look = [&by](const entity_t& e, const char*, int)
    {
        const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
        const float     scale  = ENTSCALE_DECODE(e.scale);
        const float     within = farthest * za::max(1.f, scale);
        bool            near   = false;
        for (int h = 0; h < by.count; h++)
        {
            near = near || glm::distance(origin, by.hand[h]->pos) <= within;
        }
        if (!near)
        {
            return;
        }
        float base = 0.f, top = 0.f;
        if (!flameModel(e, base, top) || !modelmeta::is(e.model, modelmeta::Id::Flame2)) // (AD's pyre: too big for a hand)
        {
            return;
        }
        const glm::vec3 up = held::axesFromAngles(e.angles, false)[2];
        pushFlame(by,
                  reinterpret_cast<za::UIntPtrT>(&e),
                  origin + up * (base * scale),
                  origin + up * (top * scale),
                  (top - base) * scale,
                  {});
    };
    forEachEntity(look);
}

// ---- The wind ------------------------------------------------------------------------------------------------------

// The map's fires with a stick or a bowl in their model: it stands, their tongues of fire bend. Their fire's foot and
// top (model units).
struct Standing
{
    modelmeta::Id model;
    float         base, top;
};
constexpr Standing standing[] = {
    {modelmeta::Id::Flame, 1.28f, 30.8f},
    {modelmeta::Id::AdBrazierShort, 0.f, 33.f},
    {modelmeta::Id::AdBrazierTall, 0.f, 30.f},
    {modelmeta::Id::AdLongTorch, 12.f, 25.f},
};

[[nodiscard]] bool windBends(const entity_t& e, float& base, float& top)
{
    if (!e.model || e.model->type != mod_alias)
    {
        return false;
    }
    const auto& info = modelmeta::get(e.model);
    for (const Standing& s : standing)
    {
        if (info.is(s.model))
        {
            base = s.base;
            top  = s.top;
            return e.alpha != ENTALPHA_ZERO;
        }
    }
    return flameModel(e, base, top);
}

// How open the sky is over `p`: straight up and 35 degrees aslant four ways, three of the five the open (a torch on an
// outer wall, in its corner).
[[nodiscard]] float openSky(const glm::vec3& p)
{
    constexpr float     s = 0.57f, c = 0.82f;
    constexpr glm::vec3 ways[5] = {{0.f, 0.f, 1.f}, {s, 0.f, c}, {-s, 0.f, c}, {0.f, s, c}, {0.f, -s, c}};
    int                 open    = 0;
    for (const glm::vec3& way : ways)
    {
        open += open < 3 && worldtrace::seesSky(p, way) ? 1 : 0;
    }
    return static_cast<float>(open) / 3.f;
}

// How far the wind leans a flame in the open at `p` now: the gust there, over the steady wind's slow waver.
[[nodiscard]] glm::vec2 windLean(const glm::vec3& p, double now)
{
    const float players = za::clamp(vr_grass_wind.value, 0.f, 2.5f);
    glm::vec2   lean    = gusts::at(glm::vec2{p}) * (za::clamp(vr_wind_flames.value, 0.f, 4.f) * za::min(players, 1.f));
    glm::vec2   dir{0.f};
    float       strength = 0.f;
    if (weather::wind(dir, strength))
    {
        const float t     = static_cast<float>(now);
        const float phase = p.x * 0.013f + p.y * 0.017f;
        const float waver = 0.6f + 0.25f * za::sin(t * 1.3f + phase) + 0.15f * za::sin(t * 3.1f + phase * 2.3f);
        lean += dir * (za::clamp(vr_wind_flames_calm.value, 0.f, 1.f) * za::min(players * strength, 4.f) * waver);
    }
    const float l = glm::length(lean);
    return l > windMost ? lean * (windMost / l) : lean;
}

// The wind on a flame whose middle is at `at`, on its spring; `looks`: how many more flames may look for the sky this frame.
void blow(za::UIntPtrT key, const glm::vec3& at, double now, float dt, int& looks)
{
    Shelter& s       = springs.shelters[key];
    s.at             = at;
    s.frame          = host_framecount;
    const bool first = s.time < 0.0;
    if (looks > 0 &&
        (first || s.carve != geomod::version() ||
         (glm::distance(at, s.lookedAt) > lookAgain && (now < s.time || now - s.time >= static_cast<double>(lookPause)))))
    {
        --looks;
        s.carve    = geomod::version();
        s.lookedAt = at;
        s.time     = za::max(now, 0.0);
        s.sky      = openSky(at);
        s.open     = first ? s.sky : s.open;
    }
    s.open += za::clamp(s.sky - s.open, -dt / DOOR_TIME, dt / DOOR_TIME);
    if (s.open <= 0.f)
    {
        return;
    }
    Wobble& wb = springs.wobbles[key];
    wb.force += windLean(at, now) * (s.open * omega * omega); // (the spring at rest there: leant that far)
    wb.pushedFrame = host_framecount;
}

void blowAll(double now, float dt)
{
    int        looks = looksFrame;
    const auto model = [&](const entity_t& e, const char*, int)
    {
        float base = 0.f, top = 0.f;
        if (windBends(e, base, top))
        {
            const glm::vec3 up = held::axesFromAngles(e.angles, false)[2];
            blow(reinterpret_cast<za::UIntPtrT>(&e),
                 geom::vec(e.origin) + up * ((base + top) * 0.5f * ENTSCALE_DECODE(e.scale)),
                 now,
                 dt,
                 looks);
        }
    };
    forEachEntity(model);
    for (const Source& src : springs.sources)
    {
        blow(src.key, src.foot + glm::vec3{0.f, 0.f, src.height * 0.5f}, now, dt, looks);
    }
    erase_if(springs.shelters, [](const auto& pair) { return pair.second.frame != host_framecount; });
}

[[nodiscard]] Blown blownOf(za::UIntPtrT key, const Shelter& s)
{
    Blown      b;
    const auto it = springs.wobbles.find(key);
    b.at          = s.at;
    b.lean        = it != springs.wobbles.end() ? it->second.lean : glm::vec2{0.f};
    b.sky         = s.sky;
    b.open        = s.open;
    b.looked      = s.time >= 0.0;
    b.stays       = !(key & sourceBit) && reinterpret_cast<const entity_t*>(key) >= cl_static_entities &&
                    reinterpret_cast<const entity_t*>(key) < cl_static_entities + MAX_STATIC_ENTITIES;
    return b;
}

void step(float dt)
{
    const int   n = dt > 0.f ? za::clamp(static_cast<int>(za::ceil(dt / subStep)), 1, 16) : 0;
    const float h = n > 0 ? dt / static_cast<float>(n) : 0.f;
    for (auto& [key, wb] : springs.wobbles)
    {
        for (int i = 0; i < n; i++)
        {
            const glm::vec2 acc = wb.force - (omega * omega) * wb.lean - (2.f * damping * omega) * wb.rate;
            wb.rate += acc * h;
            wb.lean += wb.rate * h;
            if (const float l = glm::length(wb.lean); l > mostLean)
            {
                const glm::vec2 out = wb.lean / l;
                wb.lean             = out * mostLean;
                wb.rate -= out * za::max(0.f, glm::dot(wb.rate, out)); // (no further out)
            }
        }
        wb.force = glm::vec2{0.f};
        wb.peak  = za::max(wb.peak, glm::length(wb.lean));
        if (vr_debug_flame_wobble.value >= 2.f)
        {
            char what[48];
            describe(key, what, sizeof(what));
            Con_Printf("flame wobble: t %.3f %s lean %.3f %.3f (%.3f)\n",
                       cl.time,
                       what,
                       wb.lean.x,
                       wb.lean.y,
                       glm::length(wb.lean));
        }
    }
    erase_if(springs.wobbles,
             [](const auto& pair)
    {
        const Wobble& wb = pair.second;
        return wb.pushedFrame != host_framecount && glm::length(wb.lean) < stillLean && glm::length(wb.rate) < stillRate;
    });
}

void info_f()
{
    Con_Printf("flame wobble: %s, strength %.2f, from %.2f m/s; %d swinging, %d pushes over %d flames looked at since the last\n",
               vr_flame_wobble.value ? "on" : "off",
               strength(),
               vr_flame_wobble_speed.value,
               static_cast<int>(springs.wobbles.size()),
               pushes,
               looked);
    pushes = looked = 0;
    int   open = 0, partly = 0;
    float most = 0.f;
    for (const auto& [key, s] : springs.shelters)
    {
        open += s.sky >= 1.f ? 1 : 0;
        partly += s.sky > 0.f && s.sky < 1.f ? 1 : 0;
        most = za::max(most, glm::length(blownOf(key, s).lean));
    }
    Con_Printf("flame wind: %s; %d flames, %d in the open, %d partly, %d under a roof; the most lean now %.2f\n",
               windy() ? "blowing" : "none here",
               static_cast<int>(springs.shelters.size()),
               open,
               partly,
               static_cast<int>(springs.shelters.size()) - open - partly,
               static_cast<double>(most));
    seat::forEachLocalSeat([](const SeatCtx& ctx)
    {
        for (int h = 0; h < 2; h++)
        {
            const Hand& hd = seatHands.get(ctx).hand[h];
            Con_Printf("  player %d's %s hand at %.1f %.1f %.1f, %.2f m/s%s\n",
                       ctx.index() + 1,
                       h == HAND_MAIN ? "main" : "off",
                       hd.pos.x,
                       hd.pos.y,
                       hd.pos.z,
                       hd.speed,
                       hd.fast ? " (pushing)" : "");
        }
    });
    for (auto& [key, wb] : springs.wobbles)
    {
        char what[48];
        describe(key, what, sizeof(what));
        Con_Printf("  %s: lean %.3f %.3f, the most %.3f\n", what, wb.lean.x, wb.lean.y, wb.peak);
        wb.peak = 0.f;
    }
    // The nearest flame model and wall torch to you (for tests: where to sweep a hand).
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    float           best = 1e9f;
    glm::vec3       foot{0.f}, tip{0.f};
    const char*     kind     = nullptr;
    int             index    = -1;
    const auto      consider = [&](const entity_t& e, const char* k, int i)
    {
        float           base = 0.f, top = 0.f;
        const glm::vec3 origin{e.origin[0], e.origin[1], e.origin[2]};
        if (flameModel(e, base, top) && glm::distance(origin, eye) < best)
        {
            const float     scale = ENTSCALE_DECODE(e.scale);
            const glm::vec3 up    = held::axesFromAngles(e.angles, false)[2];
            best                  = glm::distance(origin, eye);
            foot                  = origin + up * (base * scale);
            tip                   = origin + up * (top * scale);
            kind                  = k;
            index                 = i;
        }
    };
    forEachEntity(consider);
    if (kind)
    {
        Con_Printf("  nearest flame model: %s %d, %.0f units off, foot %.1f %.1f %.1f, top %.1f %.1f %.1f\n",
                   kind,
                   index,
                   best,
                   foot.x,
                   foot.y,
                   foot.z,
                   tip.x,
                   tip.y,
                   tip.z);
    }
    best                  = 1e9f;
    const Source* closest = nullptr;
    for (const Source& src : springs.lastSources)
    {
        if (glm::distance(src.foot, eye) < best)
        {
            best    = glm::distance(src.foot, eye);
            closest = &src;
        }
    }
    if (closest)
    {
        char what[48];
        describe(closest->key, what, sizeof(what));
        Con_Printf("  nearest of %d drawn flames: %s, %.0f units off, foot %.1f %.1f %.1f, height %.1f\n",
                   static_cast<int>(springs.lastSources.size()),
                   what,
                   best,
                   closest->foot.x,
                   closest->foot.y,
                   closest->foot.z,
                   closest->height);
    }
}

} // namespace

void hands(const SeatStep& own, const hands::State& s)
{
    readHands(seatHands.get(own.ctx()), s, own.seconds(0.1));
}

void frame(const WorldStep&)
{
    const bool playing = cl.worldmodel && cls.state == ca_connected;
    const bool wind    = playing && windy();
    if (!wind)
    {
        springs.shelters.clear();
    }
    if (!playing || (!vr_flame_wobble.value && !wind))
    {
        springs.wobbles.clear();
        springs.lastSources.clear();
        springs.sources.clear();
        lastTime = -1.0;
        return;
    }
    const double now = cl.time;
    const float  dt  = lastTime >= 0.0 ? static_cast<float>(za::clamp(now - lastTime, 0.0, 0.1)) : 0.f;
    lastTime         = now;
    Pushing by;
    seat::forEachLocalSeat([&by](const SeatCtx& ctx)
    {
        SeatHands& now = seatHands.get(ctx);
        for (int h = 0; h < 2 && now.fresh; h++)
        {
            if (now.hand[h].fast)
            {
                by.hand[by.count] = &now.hand[h];
                by.id[by.count++] = handOf(ctx.index(), h);
            }
        }
        now.fresh = false;
    });
    if (vr_flame_wobble.value && by.count > 0 && strength() > 0.f && dt > 0.f)
    {
        pushModels(by);
        for (const Source& src : springs.sources)
        {
            pushFlame(by, src.key, src.foot, src.foot + glm::vec3{0.f, 0.f, src.height}, src.height, src.carrier);
        }
        // The air the hand moves carries the fire's and the smoke's particles near it.
        for (int h = 0; h < by.count; h++)
        {
            particles::gust(by.hand[h]->pos, gustReach, by.hand[h]->vel * (units::metresToUnits() * gustShare * strength()), dt);
        }
    }
    if (wind)
    {
        blowAll(now, dt);
    }
    step(dt);
    springs.lastSources.swap(springs.sources); // vr_flame_wobble_info reads the completed frame.
    springs.sources.clear();
}

glm::vec2 source(za::U32 key, const glm::vec3& foot, float height, const Carrier& carrier)
{
    if (!vr_flame_wobble.value && !windy())
    {
        return glm::vec2{0.f};
    }
    const za::UIntPtrT k = sourceBit | key;
    if (springs.sources.size() < 512)
    {
        springs.sources.pushBack(Source{k, foot, height, carrier});
    }
    const auto it = springs.wobbles.find(k);
    return it != springs.wobbles.end() ? it->second.lean : glm::vec2{0.f};
}

bool wobbling(const entity_t* e)
{
    return e && !springs.wobbles.empty() &&
           springs.wobbles.find(reinterpret_cast<za::UIntPtrT>(e)) != springs.wobbles.end();
}

bool windy()
{
    glm::vec2 dir;
    float     strength = 0.f;
    return vr_grass_wind.value > 0.f && (gusts::gusty() || (weather::wind(dir, strength) && strength > 0.f));
}

glm::vec2 blown(const entity_t* e)
{
    if (springs.shelters.empty())
    {
        return glm::vec2{0.f};
    }
    const auto it = springs.wobbles.find(reinterpret_cast<za::UIntPtrT>(e));
    return it != springs.wobbles.end() ? it->second.lean : glm::vec2{0.f};
}

int blownCount()
{
    return static_cast<int>(springs.shelters.size());
}

Blown blownAt(int i)
{
    const auto it = springs.shelters.begin() + i;
    return blownOf(it->first, it->second);
}

Blown blownSource(za::U32 key)
{
    const auto it = springs.shelters.find(sourceBit | key);
    return it != springs.shelters.end() ? blownOf(it->first, it->second) : Blown{};
}

void leanModel(const entity_t* e, float matrix[16])
{
    if (springs.wobbles.empty() || !e)
    {
        return;
    }
    const auto it   = springs.wobbles.find(reinterpret_cast<za::UIntPtrT>(e));
    float      base = 0.f, top = 0.f;
    if (it == springs.wobbles.end() || !flameModel(*e, base, top))
    {
        return;
    }
    // Sheared over its foot in the world: each point moved sideways by the lean times its height over the foot (an
    // upside-down flame's the other way, so that it still leans the way the air went).
    const float     scale = ENTSCALE_DECODE(e->scale);
    const glm::vec3 up    = held::axesFromAngles(e->angles, false)[2];
    const glm::vec3 foot  = geom::vec(e->origin) + up * (base * scale);
    const glm::vec2 lean  = it->second.lean * (up.z < 0.f ? -1.f : 1.f);
    glm::mat4       shear{1.f};
    shear[2][0]       = lean.x;
    shear[2][1]       = lean.y;
    const glm::mat4 m = glm::translate(glm::mat4{1.f}, foot) * shear * glm::translate(glm::mat4{1.f}, -foot) *
                        glm::make_mat4(matrix);
    ZA_MEMCPY(matrix, glm::value_ptr(m), sizeof(float) * 16);
}

void clear()
{
    springs.wobbles.clear();
    springs.lastSources.clear();
    springs.shelters.clear();
    springs.sources.clear();
    lastTime = -1.0;
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the flames' springs.
mem::Reset flamewobbleClientStateReset{"flamewobble", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
} // namespace

void registerCommands()
{
    Cmd_AddCommand("vr_flame_wobble_info", info_f);
}

} // namespace qvr::flamewobble
