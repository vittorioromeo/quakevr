// vr_stumpjet.cpp -- see vr_stumpjet.hpp.

#include "vr_stumpjet.hpp"

#include "q_types.h"
#include "client.h"
#include "render.h"
#include "vr_bloodflow.hpp"
#include "vr_client_scene.hpp"
#include "vr_decals.hpp"
#include "vr_gore.hpp"
#include "vr_gravity.hpp"
#include "vr_lines.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_ragdoll.hpp"
#include "vr_random.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_trace_client.hpp"
#include "cvars/vr_cvars_gore.hpp"

#include <glm/geometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

namespace qvr::stumpjet
{
namespace
{

constexpr int    maxJets     = 12;
constexpr int    maxPoints   = 80;
constexpr float  emitRate    = 60.f;  // points a second
constexpr float  arcStep     = 0.1f;  // seconds between the landing's arc samples,
constexpr int    arcSteps    = 14;    // so many
constexpr double arcInterval = 0.08;  // seconds between a jet's landing traces
constexpr double wordLasts   = 0.3;   // seconds a jet pours on after its last word
constexpr float  slowSpeed   = 35.f;  // units/s it leaves the stump at between two beats,
constexpr float  beatSpeed   = 230.f; // and so much faster at a full one
constexpr float  neckWidth   = 2.8f;  // units across, at a full beat (1 unit: 3.8 cm),
constexpr float  limbWidth   = 2.f;   // and a limb's
constexpr float  leastFlow   = 0.05f; // weaker than this nothing leaves it: the beats are apart
constexpr float  longestLink = 30.f;  // units: two points farther apart are not joined
constexpr float  partSpeed   = 13.f;  // units/s its strands part at as they fly

struct Point
{
    glm::vec3 pos{0.f}, vel{0.f};
    glm::vec3 part{0.f}; // the way its strands part
    glm::vec3 land{0.f}, landN{0.f, 0.f, 1.f};
    float     age = 0.f, life = 0.f, width = 0.f, strength = 0.f;
    bool      cut   = false; // not joined to the point before it
    bool      marks = false; // marks what it lands on
};

struct Jet
{
    bool      used = false;
    int       ent = 0, bone = -1;
    double    lastWord = 0.0;
    float     target = 0.f, strength = 0.f; // as last sent, and now
    glm::vec3 at{0.f}, lastAt{0.f};
    glm::vec3 bodyVel{0.f};
    bool      hasLast = false;
    float     emitAcc = 0.f, dropAcc = 0.f, phase = 0.f;
    int       made      = 0;
    bool      restarted = true; // the next point starts a new piece
    double    nextArc   = 0.0;
    bool      lands     = false;
    float     landTime  = 1.f;
    glm::vec3 land{0.f}, landN{0.f, 0.f, 1.f};
    glm::vec3 color{0.33f, 0.015f, 0.011f};
    Point     pts[maxPoints];
    int       head = -1, count = 0;
};

struct State
{
    Jet                  jets[maxJets];
    double               lastTime = -1.0;
    za::FastNonCryptoRng rng{0x57a3bee5ull};
};
mem::ClientScene<State> scene{"stump jets"};

[[nodiscard]] bool enabled()
{
    return vr_gore_streams.value != 0.f && gore::level() > 0;
}

[[nodiscard]] bool inLiquid(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::clientContents(p));
}

// The cut's middle and the way out of it, as the body is drawn now (the server's ragdollCut 4 and 5).
[[nodiscard]] bool stump(const Jet& j, glm::vec3& at, glm::vec3& out, bool& neck)
{
    glm::quat           rot;
    glm::vec3           pos;
    float               scale = 1.f;
    const ragdoll::Rig* rig   = nullptr;
    if (!ragdoll::drawnPart(j.ent, 0, rot, pos, scale, &rig) || !rig)
    {
        return false;
    }
    const int bone = j.bone < 0 ? rig->head : j.bone;
    if (bone < 0 || bone >= rig->numBones || ragdoll::partShown(j.ent, bone))
    {
        return false;
    }
    int parent = rig->bones[bone].parent;
    while (parent >= 0 && !ragdoll::partShown(j.ent, parent))
    {
        parent = rig->bones[parent].parent;
    }
    if (parent < 0 || !ragdoll::drawnPart(j.ent, parent, rot, pos, scale))
    {
        return false;
    }
    const ragdoll::Bone& piece = rig->bones[bone];
    const glm::vec3      d     = piece.end - piece.pivot;
    at                         = rot * (piece.pivot * scale) + pos;
    out                        = rot * (glm::length(d) > 1e-3f ? glm::normalize(d) : glm::vec3{0.f, 0.f, 1.f});
    neck                       = bone == rig->head;
    return true;
}

void across(const glm::vec3& a, glm::vec3& u, glm::vec3& w)
{
    u = glm::normalize(glm::cross(a, za::fabs(a.z) < 0.9f ? glm::vec3{0.f, 0.f, 1.f} : glm::vec3{1.f, 0.f, 0.f}));
    w = glm::cross(a, u);
}

void traceArc(Jet& j, const glm::vec3& v0, float g)
{
    glm::vec3 prev = j.at;
    j.lands        = false;
    j.landTime     = arcStep * arcSteps;
    for (int i = 1; i <= arcSteps; i++)
    {
        const float     t = arcStep * static_cast<float>(i);
        const glm::vec3 p = j.at + v0 * t + glm::vec3{0.f, 0.f, -0.5f * g * t * t};
        float           f = 1.f;
        if (decals::trace(prev, p, j.land, j.landN, f))
        {
            j.lands    = true;
            j.landTime = za::max(0.02f, t - arcStep * (1.f - f));
            return;
        }
        prev = p;
    }
}

// A piece of it lands: the pool or the run it feeds, drops thrown up.
void landed(State& st, const Jet& j, const Point& p)
{
    if (inLiquid(p.land + p.landN * 2.f))
    {
        return;
    }
    if (p.marks)
    {
        const float size = za::clamp(vr_gore_size.value, 0.25f, 4.f);
        particles::bloodSpecks(p.land, p.landN, 2, j.color);
        if (bloodflow::enabled())
        {
            bloodflow::feedStream(p.land, p.landN, za::max(0.4f, 1.6f * p.strength) * size, p.vel);
        }
        decals::MarkOptions o;
        o.along    = glm::vec3{p.vel.x, p.vel.y, p.landN.z > 0.6f ? 0.f : p.vel.z};
        o.aspect   = vrand::range(st.rng, 1.2f, 2.2f);
        o.grow     = 0.15f;
        o.growFrom = 0.2f;
        o.darken   = 0.25f;
        decals::place(decals::Mark::Splatter, p.land, p.landN, (7.f + 12.f * p.strength) * size, o);
    }
    if (p.strength > 0.2f)
    {
        glm::vec3 u, w;
        across(p.landN, u, w);
        const glm::vec3 side = u * vrand::range(st.rng, -1.f, 1.f) + w * vrand::range(st.rng, -1.f, 1.f);
        particles::bloodDroplet(p.land + p.landN * 0.4f,
                                p.landN * vrand::range(st.rng, 25.f, 90.f) + side * vrand::range(st.rng, 20.f, 65.f),
                                vrand::range(st.rng, 0.18f, 0.4f),
                                vrand::range(st.rng, 0.15f, 0.4f),
                                j.color,
                                p.landN.z > 0.6f ? p.land.z - 0.3f : p.land.z - 256.f);
    }
}

void emit(State& st, Jet& j, const glm::vec3& out, bool neck, float dt, float g)
{
    auto& rng = st.rng;
    // Its way out sways a little, slowly: not a pipe's jet.
    glm::vec3 u, w;
    across(out, u, w);
    j.phase += dt;
    const glm::vec3 way = glm::normalize(
        out + u * (0.09f * za::sin(j.phase * 7.3f)) + w * (0.09f * za::sin(j.phase * 5.1f + 1.7f)));
    const glm::vec3 v0 = way * (slowSpeed + beatSpeed * j.strength) + j.bodyVel * 0.35f;
    if (j.nextArc <= 0.0)
    {
        j.nextArc = arcInterval;
        traceArc(j, v0, g);
        j.color = gore::bloodColorAt(j.at);
    }
    j.nextArc -= dt;
    if (j.strength < leastFlow || inLiquid(j.at)) // (under water the particles' clouds alone)
    {
        j.restarted = true;
        j.emitAcc   = 0.f;
        return;
    }
    j.emitAcc += dt * emitRate;
    const int n       = za::min(8, static_cast<int>(j.emitAcc));
    j.emitAcc         = za::min(j.emitAcc - static_cast<float>(n), 1.f);
    const float width = (neck ? neckWidth : limbWidth) * za::clamp(vr_gore_streams_width.value, 0.05f, 4.f) *
                        (0.22f + 0.78f * za::sqrt(j.strength));
    for (int k = 0; k < n; k++)
    {
        const float back = static_cast<float>(n - 1 - k) / static_cast<float>(n);
        j.head           = (j.head + 1) % maxPoints;
        j.count          = za::min(j.count + 1, maxPoints);
        Point& p         = j.pts[j.head];
        p                = Point{};
        p.vel = v0 + glm::vec3{vrand::range(rng, -5.f, 5.f), vrand::range(rng, -5.f, 5.f), vrand::range(rng, -5.f, 5.f)};
        p.age      = back * dt;
        p.pos      = glm::mix(j.at, j.lastAt, back) + p.vel * p.age;
        p.part     = u * vrand::range(rng, 0.6f, 1.1f) + w * vrand::range(rng, -0.4f, 0.4f);
        p.life     = j.landTime;
        p.width    = width * vrand::range(rng, 0.85f, 1.15f);
        p.strength = j.strength;
        p.cut      = j.restarted;
        if (j.lands)
        {
            p.land  = j.land;
            p.landN = j.landN;
            p.marks = j.made % 9 == 0;
        }
        else
        {
            p.strength = 0.f; // (lands on nothing)
        }
        j.made++;
        j.restarted = false;
    }
    // Drops torn off it as it leaves.
    j.dropAcc += dt * 70.f * j.strength;
    for (; j.dropAcc >= 1.f; j.dropAcc -= 1.f)
    {
        const glm::vec3 off = u * vrand::range(rng, -1.f, 1.f) + w * vrand::range(rng, -1.f, 1.f);
        particles::bloodDroplet(j.at + off * width * 0.4f,
                                v0 * vrand::range(rng, 0.6f, 1.1f) + off * vrand::range(rng, 10.f, 45.f),
                                vrand::range(rng, 0.2f, 0.45f),
                                vrand::range(rng, 0.25f, 0.6f),
                                j.color,
                                j.lands && j.landN.z > 0.6f ? j.land.z + 0.2f : j.at.z - 512.f);
    }
}

void draw(const Jet& j)
{
    const float  sheen = za::clamp(vr_gore_sheen.value, 0.f, 1.f);
    const Point* newer = nullptr;
    for (int k = 0; k < j.count; k++)
    {
        const Point& p = j.pts[(j.head - k + maxPoints) % maxPoints];
        if (p.age >= p.life)
        {
            newer = nullptr;
            continue;
        }
        const float len = newer ? glm::distance(newer->pos, p.pos) : 0.f;
        if (newer && !newer->cut && len < longestLink)
        {
            // Thinner as it is drawn out and as it falls; from its middle on, two thinner strands leave the main one.
            const float     fade = za::clamp((longestLink - len) / (0.5f * longestLink), 0.f, 1.f);
            const float     thin = za::clamp(1.15f - 0.6f * p.age, 0.45f, 1.f) * (0.4f + 0.6f * fade);
            const float     w    = p.width * thin;
            const glm::vec4 c{j.color * 0.9f, 0.96f * fade};
            lines::sceneLine(newer->pos, p.pos, w, c, c);
            const glm::vec3 a = newer->part * (newer->age * partSpeed), b = p.part * (p.age * partSpeed);
            lines::sceneLine(newer->pos + a, p.pos + b, w * 0.42f, c, c);
            lines::sceneLine(newer->pos - a * 0.7f, p.pos - b * 0.7f, w * 0.34f, c, c);
            if (sheen > 0.f)
            {
                const glm::vec3 hi = glm::min(j.color * 1.28f + glm::vec3{0.03f, 0.008f, 0.006f}, glm::vec3{0.9f});
                const glm::vec4 ch{hi, 0.28f * fade * sheen};
                lines::sceneLine(newer->pos, p.pos, w * 0.32f, ch, ch);
            }
        }
        newer = &p;
    }
}

} // namespace

void word(int ent, int bone, float strength)
{
    if (!enabled() || ent <= 0)
    {
        return;
    }
    Jet* slot = nullptr;
    for (Jet& j : scene.get().jets)
    {
        if (j.used && j.ent == ent && j.bone == bone)
        {
            slot = &j;
            break;
        }
        if (!j.used && !slot)
        {
            slot = &j;
        }
    }
    if (!slot)
    {
        return; // (its particles alone)
    }
    if (!slot->used)
    {
        *slot          = Jet{};
        slot->used     = true;
        slot->ent      = ent;
        slot->bone     = bone;
        slot->strength = strength;
    }
    slot->target   = za::clamp(strength, 0.f, 1.f);
    slot->lastWord = -1.0; // (its time: the next frame's)
}

void frame(const SeatCtx& ctx, const bool runs)
{
    QVR_PROFILE("stump jets");
    State& st = scene.get();
    if (!runs)
    {
        for (const Jet& j : st.jets)
        {
            if (j.used)
            {
                draw(j);
            }
        }
        return;
    }
    const double now = ctx.client().time;
    const float  dt  = st.lastTime < 0.0 ? 0.f : static_cast<float>(za::clamp(now - st.lastTime, 0.0, 0.1));
    st.lastTime      = now;
    if (!ctx.client().worldmodel)
    {
        return;
    }
    const float g = za::max(100.f, sv_gravity.value);
    for (Jet& j : st.jets)
    {
        if (!j.used)
        {
            continue;
        }
        if (j.lastWord < 0.0 || j.lastWord > now)
        {
            j.lastWord = now;
        }
        glm::vec3  out{0.f, 0.f, 1.f};
        bool       neck    = false;
        const bool pouring = enabled() && now - j.lastWord < wordLasts && stump(j, j.at, out, neck);
        if (pouring && dt > 0.f)
        {
            j.strength += (j.target - j.strength) * (1.f - za::exp(-dt * 30.f));
            if (j.hasLast)
            {
                glm::vec3   v = (j.at - j.lastAt) / dt;
                const float l = glm::length(v);
                v *= l > 400.f ? 400.f / l : 1.f;
                j.bodyVel += (v - j.bodyVel) * (1.f - za::exp(-dt * 8.f));
            }
            else
            {
                j.lastAt = j.at;
            }
            if (glm::distance(j.at, j.lastAt) > 24.f) // (a jump, not a motion)
            {
                j.lastAt    = j.at;
                j.restarted = true;
            }
            emit(st, j, out, neck, dt, g);
            j.lastAt  = j.at;
            j.hasLast = true;
        }
        for (int k = 0; k < j.count; k++)
        {
            Point&     p     = j.pts[(j.head - k + maxPoints) % maxPoints];
            const bool flies = p.age < p.life;
            p.age += dt;
            p.pos += p.vel * dt;
            p.vel.z -= g * dt;
            if (flies && p.age >= p.life && p.strength > 0.f)
            {
                landed(st, j, p);
            }
        }
        while (j.count > 0)
        {
            const Point& oldest = j.pts[(j.head - j.count + 1 + maxPoints) % maxPoints];
            if (oldest.age < oldest.life)
            {
                break;
            }
            j.count--;
        }
        draw(j);
        if (j.count == 0 && now - j.lastWord >= wordLasts)
        {
            j.used = false;
        }
    }
}

} // namespace qvr::stumpjet
