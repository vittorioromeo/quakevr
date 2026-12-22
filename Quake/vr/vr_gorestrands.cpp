// vr_gorestrands.cpp -- see vr_gorestrands.hpp.

#include "vr_gorestrands.hpp"

#include "q_types.h"
#include "client.h"
#include "gl_model.h"
#include "mathlib.h"
#include "render.h"
#include "vr_client_scene.hpp"
#include "vr_decals.hpp"
#include "vr_gore.hpp"
#include "vr_goresound.hpp"
#include "vr_gravity.hpp"
#include "vr_lines.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_protocol.hpp"
#include "vr_random.hpp"
#include "vr_render.hpp"
#include "vr_framestep.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_gore.hpp"

#include <glm/geometric.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

namespace qvr::gorestrands
{
namespace
{

constexpr int   maxStrands  = 40;
constexpr int   maxRests    = 96; // gibs at rest remembered (the oldest forgotten)
constexpr int   nodes       = 8;
constexpr float pullOff     = 1.5f;  // units off a wall or a ceiling it is pulled away,
constexpr float liftOff     = 2.f;   // and up from the floor
constexpr float slidOff     = 10.f;  // units along the floor: smeared off it, no strands
constexpr float tooFar      = 64.f;  // units in one step: gone, not pulled
constexpr float fadeTime    = 0.7f;  // seconds its ends take to spring back and go
constexpr float gravityPart = 0.35f; // they are sticky: they sag slowly

struct Rest
{
    int             ent   = 0; // 0: free
    const qmodel_t* model = nullptr;
    glm::vec3       at{0.f};                      // where it lay,
    glm::vec3       touch{0.f}, n{0.f, 0.f, 1.f}; // and what it touched
};

struct Strand
{
    bool            used  = false;
    int             ent   = 0;
    const qmodel_t* model = nullptr;
    glm::vec3       anchor{0.f};
    glm::vec3       side{0.f}; // its end's place across the gib
    float           radius = 4.f;
    glm::vec3       node[nodes]{}, prev[nodes]{};
    float           width = 0.5f, rest0 = 1.f, rest = 1.f; // (its slack length as it started and now)
    float           breakAt = 16.f, life = 3.f, age = 0.f;
    int             cut     = -1; // snapped after this node (-1: whole)
    float           cutAge  = 0.f;
    bool            gibGone = false;
    glm::vec3       color{0.33f, 0.015f, 0.011f};
};

struct State
{
    Rest                 rests[maxRests];
    int                  nextRest = 0;
    Strand               strands[maxStrands];
    int                  carried[2 * seat::maxSeats]{}; // what every local player's hands hold (as of the last frame)
    za::FastNonCryptoRng rng{0x9173a11dull};
};
mem::ClientScene<State> scene{"gore strands"};

[[nodiscard]] float amount()
{
    return gore::level() > 0 ? za::clamp(vr_gore_strands.value, 0.f, 3.f) : 0.f;
}

[[nodiscard]] float radiusOf(const qmodel_t& m)
{
    const float x = m.maxs[0] - m.mins[0], y = m.maxs[1] - m.mins[1], z = m.maxs[2] - m.mins[2];
    return za::clamp(0.5f * za::min(x, za::min(y, z)), 1.2f, 7.f);
}

// The gib's middle as it is drawn (in a hand, on its way).
[[nodiscard]] glm::vec3 middle(const entity_t& e)
{
    glm::vec3 at, angles;
    render::drawnPlace(e, at, angles);
    const qmodel_t& m = *e.model;
    vec3_t          turn{-angles.x, angles.y, angles.z}, f, r, u; // (a model's pitch is the other way)
    AngleVectors(turn, f, r, u);
    const glm::vec3 mid{0.5f * (m.mins[0] + m.maxs[0]), 0.5f * (m.mins[1] + m.maxs[1]), 0.5f * (m.mins[2] + m.maxs[2])};
    return at + glm::vec3{f[0], f[1], f[2]} * mid.x - glm::vec3{r[0], r[1], r[2]} * mid.y +
           glm::vec3{u[0], u[1], u[2]} * mid.z;
}

[[nodiscard]] Rest* restOf(int ent)
{
    for (Rest& r : scene.get().rests)
    {
        if (r.ent == ent)
        {
            return &r;
        }
    }
    return nullptr;
}

[[nodiscard]] glm::vec3 gibEnd(const Strand& s, const glm::vec3& mid)
{
    const glm::vec3 d = s.anchor - mid;
    const float     l = glm::length(d);
    return mid + s.side + (l > 0.01f ? d * (za::min(l, s.radius * 0.6f) / l) : glm::vec3{0.f});
}

void start(State& st, int ent, const entity_t& e, const Rest& r, float much)
{
    auto&           rng    = st.rng;
    const float     radius = radiusOf(*e.model);
    const bool      small  = radius < 2.5f;
    const glm::vec3 mid    = middle(e);
    glm::vec3       u      = glm::normalize(
        glm::cross(r.n, za::fabs(r.n.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    const glm::vec3 w     = glm::cross(r.n, u);
    int             left  = static_cast<int>((small ? 2.f : 4.f) * much + vrand::range(rng, 0.f, 1.5f));
    const glm::vec3 color = gore::bloodColorAt(r.touch + r.n * 2.f);
    for (Strand& s : st.strands)
    {
        if (left <= 0)
        {
            break;
        }
        if (s.used)
        {
            continue;
        }
        left--;
        const glm::vec3 side = (u * vrand::range(rng, -1.f, 1.f) + w * vrand::range(rng, -1.f, 1.f)) * (radius * 0.6f);
        glm::vec3       at, n;
        float           f;
        if (!decals::trace(r.touch + side + r.n * 2.f, r.touch + side - r.n * 2.f, at, n, f))
        {
            continue; // (past the surface's edge)
        }
        s                   = Strand{};
        s.used              = true;
        s.ent               = ent;
        s.model             = e.model;
        s.anchor            = at;
        s.side              = side * 0.7f;
        s.radius            = radius;
        s.color             = color;
        s.width             = vrand::range(rng, 0.35f, 0.95f) * (small ? 0.5f : 1.f);
        s.breakAt           = vrand::range(rng, 9.f, 26.f) * (small ? 0.55f : 1.f);
        s.life              = vrand::range(rng, 1.5f, 4.5f);
        const glm::vec3 end = gibEnd(s, mid);
        s.rest0 = s.rest = za::max(1.f, glm::distance(at, end));
        for (int k = 0; k < nodes; k++)
        {
            s.node[k] = s.prev[k] = glm::mix(at, end, static_cast<float>(k) / (nodes - 1));
        }
    }
    goresound::play(goresound::Kind::Squelch, ent, r.touch, 0.4f);
}

void snap(State& st, Strand& s)
{
    auto& rng          = st.rng;
    s.cut              = 2 + za::min(3, static_cast<int>(vrand::range(rng, 0.f, 4.f))); // (somewhere about its middle)
    const glm::vec3 at = 0.5f * (s.node[s.cut] + s.node[s.cut + 1]);
    for (int i = 0; i < 2; i++)
    {
        particles::bloodDroplet(at,
                                glm::vec3{vrand::range(rng, -30.f, 30.f),
                                          vrand::range(rng, -30.f, 30.f),
                                          vrand::range(rng, -10.f, 35.f)},
                                vrand::range(rng, 0.15f, 0.35f),
                                vrand::range(rng, 0.25f, 0.5f),
                                s.color,
                                at.z - 256.f);
    }
    (void)gore::dropFrom(0, at, vrand::range(rng, 0.4f, 0.7f), glm::vec4{s.color, 1.f}, 0.7f);
}

// Gib `ent` as any of the local players sees it now (one may be in another room; nullptr: gone).
[[nodiscard]] const entity_t* gibSeen(const int ent, const qmodel_t* model)
{
    const entity_t* seen = nullptr;
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        const client_state_t& c = ctx.client();
        const entity_t*       e = !seen && ent < c.num_entities ? &ctx.entities()[ent] : nullptr;
        if (e && e->model == model && e->msgtime >= c.mtime[1] - 0.3)
        {
            seen = e;
        }
    });
    return seen;
}

void update(State& st, Strand& s, float dt)
{
    s.age += dt;
    glm::vec3 end = s.node[nodes - 1];
    if (!s.gibGone)
    {
        if (const entity_t* e = gibSeen(s.ent, s.model))
        {
            end = gibEnd(s, middle(*e));
        }
        else
        {
            s.gibGone = true;
        }
    }
    const float length = glm::distance(s.anchor, end);
    if (s.cut < 0 && (s.gibGone || length > s.breakAt || s.age > s.life))
    {
        snap(st, s);
    }
    if (s.cut >= 0)
    {
        s.cutAge += dt;
        s.rest *= za::exp(-dt * 5.f); // (its halves spring back)
        if (s.cutAge >= fadeTime)
        {
            s.used = false;
            return;
        }
    }
    else
    {
        // It draws in slowly, and is drawn out as the gib goes: slack when that comes back.
        s.rest = za::max(s.rest * za::exp(-dt * 1.2f), length * 1.03f);
    }
    const glm::vec3 fall{0.f, 0.f, -za::max(100.f, sv_gravity.value) * gravityPart * dt * dt};
    const float     keep = za::exp(-dt * 5.f);
    for (int k = 0; k < nodes; k++)
    {
        const glm::vec3 was = s.node[k];
        s.node[k] += (was - s.prev[k]) * keep + fall;
        s.prev[k] = was;
    }
    const float link = s.rest / (nodes - 1);
    for (int pass = 0; pass < 6; pass++)
    {
        s.node[0] = s.anchor;
        if (!s.gibGone)
        {
            s.node[nodes - 1] = end;
        }
        for (int k = 0; k + 1 < nodes; k++)
        {
            if (k == s.cut)
            {
                continue;
            }
            const glm::vec3 d = s.node[k + 1] - s.node[k];
            const float     l = glm::length(d);
            if (l <= link || l < 1e-4f)
            {
                continue; // (a string: it only pulls)
            }
            const glm::vec3 fix = d * ((l - link) / l);
            const float     a   = k == 0 ? 0.f : k + 1 == nodes - 1 && !s.gibGone ? 1.f : 0.5f;
            s.node[k] += fix * a;
            s.node[k + 1] -= fix * (1.f - a);
        }
    }
    s.node[0] = s.anchor;
}

void draw(const Strand& s)
{
    const float fade  = s.cut < 0 ? 1.f : za::clamp(1.f - s.cutAge / fadeTime, 0.f, 1.f);
    const float thin  = za::clamp(za::sqrt(s.rest0 / za::max(s.rest, 0.1f)), 0.3f, 1.f);
    const float sheen = za::clamp(vr_gore_sheen.value, 0.f, 1.f);
    for (int k = 0; k + 1 < nodes; k++)
    {
        if (k == s.cut)
        {
            continue;
        }
        const float     t = (static_cast<float>(k) + 0.5f) / (nodes - 1) * 2.f - 1.f;
        const float     w = s.width * thin * (0.35f + 0.65f * t * t) * (0.4f + 0.6f * fade); // (thick at its ends)
        const glm::vec4 c{s.color * 0.9f, 0.95f * fade};
        lines::sceneLine(s.node[k], s.node[k + 1], w, c, c);
        if (sheen > 0.f)
        {
            const glm::vec3 hi = glm::min(s.color * 1.5f + glm::vec3{0.05f, 0.015f, 0.012f}, glm::vec3{0.9f});
            const glm::vec4 ch{hi, 0.4f * fade * sheen};
            lines::sceneLine(s.node[k], s.node[k + 1], w * 0.35f, ch, ch);
        }
    }
}

} // namespace

void rested(int ent, const entity_t& e, const glm::vec3& at)
{
    if (amount() <= 0.f || !e.model || worldtrace::isLiquid(worldtrace::clientContents(at)))
    {
        return;
    }
    const State& known = scene.get();
    for (const int held : known.carried)
    {
        if (held == ent)
        {
            return; // (still in a hand)
        }
    }
    // The nearest surface it can be on: the floor, else a ceiling or a wall.
    const float     reach = radiusOf(*e.model) + 7.f;
    const glm::vec3 mid   = middle(e);
    const glm::vec3 ways[6] =
        {{0.f, 0.f, -1.f}, {0.f, 0.f, 1.f}, {1.f, 0.f, 0.f}, {-1.f, 0.f, 0.f}, {0.f, 1.f, 0.f}, {0.f, -1.f, 0.f}};
    Rest  r;
    float best = 2.f;
    for (const glm::vec3& way : ways)
    {
        glm::vec3 where, n;
        float     f = 1.f;
        if (decals::trace(mid, mid + way * reach, where, n, f) && f < best)
        {
            best    = f;
            r.touch = where;
            r.n     = n;
        }
    }
    if (best > 1.f)
    {
        return;
    }
    r.ent       = ent;
    r.model     = e.model;
    r.at        = at;
    State& st   = scene.get();
    Rest*  slot = restOf(ent);
    if (!slot)
    {
        slot        = &st.rests[st.nextRest];
        st.nextRest = (st.nextRest + 1) % maxRests;
    }
    *slot = r;
}

void moved(int ent, const entity_t& e, const glm::vec3& at)
{
    Rest* r = restOf(ent);
    if (!r)
    {
        return;
    }
    const glm::vec3 d     = at - r->at;
    const float     far   = glm::length(d);
    const bool      floor = r->n.z > 0.7f;
    const float     up    = glm::dot(d, r->n);
    if (e.model != r->model || far > tooFar || (floor && up <= liftOff && far > slidOff))
    {
        r->ent = 0;
        return;
    }
    if (floor ? up <= liftOff : far <= pullOff)
    {
        return;
    }
    const float much = amount();
    // (Off the floor only out of blood still wet: a dry one lets go.)
    if (much > 0.f && e.model && (!floor || goresound::poolUnder(r->touch, 3.f)))
    {
        start(scene.get(), ent, e, *r, much);
    }
    r->ent = 0;
}

void step(const WorldStep& now)
{
    QVR_PROFILE("gore strands");
    State& st = scene.get();
    for (int& held : st.carried)
    {
        held = 0;
    }
    seat::forEachLocalSeat([&](const SeatCtx& ctx)
    {
        st.carried[2 * ctx.index()]     = ctx.client().stats[protocol::STAT_QVR_CARRYMAIN];
        st.carried[2 * ctx.index() + 1] = ctx.client().stats[protocol::STAT_QVR_CARRYOFF];
    });
    const float dt = now.seconds(0.05);
    if (dt <= 0.f)
    {
        return;
    }
    for (Strand& s : st.strands)
    {
        if (s.used)
        {
            update(st, s, dt);
        }
    }
}

void draw()
{
    for (const Strand& s : scene.get().strands)
    {
        if (s.used)
        {
            draw(s);
        }
    }
}

} // namespace qvr::gorestrands
