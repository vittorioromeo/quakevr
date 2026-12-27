// vr_gore.cpp -- see vr_gore.hpp.

#include "q_types.h"
#include <stdlib.h>
#include "vr_ambient.hpp"
#include "vr_random.hpp"
#include "vr_geom.hpp"
#include "vr_gore.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_trace_client.hpp"
#include "vr_bloodflow.hpp"
#include "vr_bloodstream.hpp"
#include "vr_stumpjet.hpp"
#include "vr_ragdoll.hpp"
#include "vr_goresound.hpp"
#include "cvars/vr_cvars_body.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "tunables/vr_tunables_gore.hpp"
#include "cvars/vr_cvars_knockdown.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "vr_decals.hpp"
#include "vr_drips.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_items.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "host.h"
#include "vr_gravity.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_ring.hpp"
#include "vr_water.hpp"
#include "vr_wounds.hpp"

#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"


namespace qvr::gore
{
namespace
{

using decals::Mark;
using decals::MarkOptions;

za::FastNonCryptoRng rng{vrand::runSeed()}; // a new sequence every run

[[nodiscard]] glm::vec3 onSphere()
{
    const float z = vrand::range(rng, -1.f, 1.f);
    const float a = vrand::range(rng, 0.f, 6.2831853f);
    const float r = za::sqrt(za::max(0.f, 1.f - z * z));
    return {r * za::cos(a), r * za::sin(a), z};
}

// A count from a rate: rounded at random, so fractions still come out right on average.
[[nodiscard]] int stochastic(float n)
{
    return static_cast<int>(za::floor(n + vrand::range(rng, 0.f, 1.f)));
}

[[nodiscard]] float sizeMult()
{
    return za::clamp(vr_gore_size.value, 0.25f, 4.f);
}

[[nodiscard]] float dripMult()
{
    return za::clamp(vr_gore_drips.value, 0.f, 4.f);
}

[[nodiscard]] float gravity()
{
    return za::max(100.f, sv_gravity.value);
}

// The colour of a drop falling through `p`: blood, as lit as the place is (a particle takes no light
// of its own; what a model there has).
lightcache_t dropLight{}; // dropColor's light lookup (the client's frame)

[[nodiscard]] glm::vec3 dropColor(const glm::vec3& p)
{
    lightcache_t& cache = dropLight;
    const float   light = cl.worldmodel ? static_cast<float>(ambient::lightPoint(p, cache)) : 110.f; // 128: full light
    const float   k     = za::clamp(za::max(light, 40.f) / 100.f, 0.4f, 1.4f);
    return glm::min(glm::vec3{0.33f, 0.015f, 0.011f} * k, glm::vec3{1.f});
}

[[nodiscard]] bool inLiquid(const glm::vec3& p)
{
    return worldtrace::isLiquid(worldtrace::clientContents(p)); // water, slime, lava, currents (not the sky)
}

// ---- Lines of blood flung out by a hit or a burst, traced a few a frame --------------------------

struct Ray
{
    glm::vec3 from{}, dir{};
    float     reach{}, size{};
    float     dripChance{};   // a mark on the ceiling drips
    float     streakChance{}; // a mark on a wall runs down it
    bool      big{};          // a burst's (splotches head on)
    float     aspect = 1.f;   // > 1: a back-splatter's thin streak (its length over its width), flying fast
    glm::vec3 axis{0.f};      // (a back-splatter's) the shot's line
    bool      wet  = false;   // let under water (vr_water_blood): slowed, short, its mark smaller and late
    float     fall = 1e9f;    // meeting nothing, it falls to the floor only if it went no further than this to the side
};

constexpr za::SizeT maxRays      = 320;
constexpr int       raysPerFrame = 24;
Ring<Ray>           rays{maxRays}; // the oldest traced first; while it is full, new ones are left out

void queue(const Ray& r)
{
    if (!rays.full())
    {
        rays.pushBack() = r;
    }
}

// ---- Dripping: drops falling from a source (a splat on the ceiling, a hanging gib) --------------

struct Source
{
    int       ent = 0; // a hanging gib's (kept alive while it hangs), 0 a splat's
    glm::vec3 pos{0.f};
    double    until = 0.0, next = 0.0;
    float     interval  = 0.5f;  // seconds between drops, about
    float     spread    = 1.f;   // drops fall from within this far of `pos`
    int       dropsLeft = 0;     // it bleeds dry
    int       marks     = 0;     // drops that marked the floor (the first few do)
    bool      puddle    = false; // the first drop's landing starts a puddle
    glm::vec3 color{0.4f, 0.02f, 0.015f};
};

za::Vector<Source>  sources;
constexpr za::SizeT maxSources = 48;

struct Landing
{
    double    time;
    glm::vec3 where, normal, color;
    float     size;       // its mark's (0: none)
    float     puddleGrow; // > 0: a puddle spreading over this long, not a drop's mark
    int       liquid = 0; // drips::Liquid: 0 blood (the gore's own), 1 water, 2 slime (drips::landed: no decal)
    float     alpha  = 1.f;
};

za::Vector<Landing> landings;
constexpr za::SizeT maxLandings = 192;

// The drops' marks, at most so many a second (a steady drip would fill the decal budget).
double markSecond      = -1.0;
int    marksThisSecond = 0;

[[nodiscard]] bool markBudget()
{
    if (cl.time < markSecond || cl.time - markSecond >= 1.0)
    {
        markSecond      = cl.time;
        marksThisSecond = 0;
    }
    return ++marksThisSecond <= 20;
}

// A drip from `pos` for `seconds` (starting after `delay`), a drop every `interval` or so.
void addSource(int ent, const glm::vec3& pos, float seconds, float spread, float interval, int drops, float delay = 0.f)
{
    if (seconds <= 0.f || drops <= 0 || sources.size() >= maxSources)
    {
        return;
    }
    Source s;
    s.ent       = ent;
    s.pos       = pos;
    s.until     = cl.time + delay + seconds;
    s.interval  = interval;
    s.next      = cl.time + delay + vrand::range(rng, 0.1f, 0.6f) * interval;
    s.spread    = spread;
    s.dropsLeft = drops;
    s.color     = dropColor(pos);
    sources.pushBack(s);
}

// A drop falls from `p`: one trace down for where it lands and when (it falls straight: real
// enough for blood from a ceiling), the falling drop a particle, its landing later.
// (`liquid`, `alpha`: a drop of water or slime from something wet, vr_drips.cpp: no cloud, no mark; 0 the gore's blood.)
bool fall(const glm::vec3& p, float dropSize, const glm::vec3& color, float markSize, float puddleGrow, int liquid = 0, float alpha = 1.f)
{
    glm::vec3 where, normal;
    float     f;
    if (inLiquid(p))
    {
        // Let in the liquid (you wading, bleeding): a cloud on its surface (vr_water_blood), no drop.
        if (liquid == 0)
        {
            (void)water::addBlood(p, 0.12f * dropSize, 0.f);
        }
        return false;
    }
    if (landings.size() >= maxLandings || !decals::trace(p, p - glm::vec3{0.f, 0.f, 768.f}, where, normal, f))
    {
        return false;
    }
    if (inLiquid(where + normal * 2.f))
    {
        // Into a liquid on its way down: gone at its surface, a cloud there (no mark under it); water: a ripple.
        float surface = where.z;
        if (liquid != 0)
        {
            float hi = p.z; // (the surface between the floor under it and `p`, to a unit: a ripple's place)
            for (int i = 0; i < 10 && hi - surface > 1.f; i++)
            {
                const float mid                            = 0.5f * (surface + hi);
                (inLiquid({p.x, p.y, mid}) ? surface : hi) = mid;
            }
            if (surface < p.z)
            {
                particles::bloodDrip(p, za::sqrt(2.f * (p.z - surface) / gravity()), surface, dropSize, color, alpha);
                water::addRipple({p.x, p.y, surface}, 0.4f);
            }
            return true;
        }
        if (water::addBlood(where + normal * 2.f, 0.15f * dropSize, 0.f, &surface) && surface > where.z && surface < p.z)
        {
            particles::bloodDrip(p, za::sqrt(2.f * (p.z - surface) / gravity()), surface, dropSize, color);
        }
        return true;
    }
    const float h = za::max(0.f, p.z - where.z);
    const float t = za::sqrt(2.f * h / gravity());
    particles::bloodDrip(p, t, where.z, dropSize, color, alpha);
    landings.pushBack({cl.time + t, where, normal, color, markSize, puddleGrow, liquid, alpha});
    return true;
}

void drip(Source& s)
{
    const float     a = vrand::range(rng, 0.f, 6.2831853f);
    const float     r = s.spread * za::sqrt(vrand::range(rng, 0.f, 1.f));
    const glm::vec3 p = s.pos + glm::vec3{za::cos(a) * r, za::sin(a) * r, 0.f};
    // The first few mark the floor (the first starts a puddle spreading while it drips), the
    // others splash on them.
    const float puddle = !s.puddle ? za::clamp(static_cast<float>(s.until - cl.time), 4.f, 12.f) : 0.f;
    const float mark   = s.puddle && s.marks < 5 && vrand::range(rng, 0.f, 1.f) < 0.7f
                             ? vrand::range(rng, 2.5f, 4.5f) * sizeMult()
                             : 0.f;
    if (fall(p, vrand::range(rng, 0.6f, 0.85f), s.color, mark, puddle))
    {
        s.puddle = true;
        s.marks += mark > 0.f ? 1 : 0;
    }
    s.dropsLeft--;
}

// A run of blood down the wall from `where` (normal `n`), `width` across, as far as the wall
// goes (to the floor), showing after `delay`, running down over a few seconds.
void streak(const glm::vec3& where, const glm::vec3& n, float width, float delay)
{
    if (bloodflow::enabled())
    {
        bloodflow::spawnWallRun(where, n, width, 1.f, delay);
        return;
    }
    glm::vec3 down = glm::vec3{0.f, 0.f, -1.f} + n * n.z; // straight down projected into the wall's plane
    if (glm::length(down) < 0.5f || width < 2.f)
    {
        return;
    }
    down                   = glm::normalize(down);
    float           length = width * vrand::range(rng, 2.f, 3.8f);
    glm::vec3       w, hn;
    float           f;
    const glm::vec3 start = where + n * 1.f;
    if (decals::trace(start, start + down * length, w, hn, f))
    {
        length *= f; // down to the floor (or a ledge)
    }
    if (length < width * 1.2f)
    {
        return;
    }
    MarkOptions o;
    o.along     = down;
    o.aspect    = length / width;
    o.delay     = delay + vrand::range(rng, 0.1f, 0.4f);
    o.grow      = vrand::range(rng, 2.f, 5.f);
    o.growFrom  = 0.15f;
    o.fromStart = true;
    o.darken    = 0.25f;
    decals::place(Mark::Streak, where - down * (width * 0.15f), n, width, o);
}

void cast(const Ray& r)
{
    glm::vec3       where, n;
    float           f;
    const glm::vec3 end    = r.from + r.dir * r.reach;
    float           flight = r.reach;
    if (decals::trace(r.from, end, where, n, f))
    {
        flight *= f;
    }
    else if (glm::length(glm::vec2{end.x - r.from.x, end.y - r.from.y}) <= r.fall &&
             decals::trace(end, end - glm::vec3{0.f, 0.f, 256.f}, where, n, f) && n.z > 0.6f)
    {
        // Nothing near that way: it falls to the floor at the end of its flight (a spray landing
        // with its momentum: drawn out along it).
        flight += f * 256.f;
        f = 0.5f; // (spread less: its flight was mostly up or its momentum spent)
    }
    else
    {
        return;
    }
    // It shows as the blood would arrive; wider the further it flew. (Under water: drifting there, slowly, less of it.)
    const float delay = r.wet ? 1.f + flight / 40.f : flight / (r.aspect > 1.f ? 1400.f : 450.f);
    const float size  = r.size * (0.8f + 0.4f * f) * (r.wet ? 0.6f : 1.f);
    // Head on, a splat all round; glancing, a spray along the way it went. A back-splatter's streak: a long thin spray
    // along its line, longer the more glancing (head on, a short one).
    const float cosine = za::fabs(glm::dot(r.dir, n));
    const bool  headOn = cosine > 0.85f;
    MarkOptions o;
    const float growBase = za::clamp(vr_gore_splat_grow.value, 0.f, 1.5f);
    o.along              = r.dir;
    o.delay              = delay;
    o.grow               = growBase > 0.f ? growBase * vrand::range(rng, 0.8f, 1.2f) : 0.f;
    o.growFrom           = growBase > 0.f ? 0.10f : 1.f;
    o.darken             = 0.2f;
    if (r.aspect > 1.f)
    {
        // Drawn out along its way on the surface, and away from the shot's own line (head on: streaks radiating from
        // where the line meets the wall, as real back-spatter; glancing: long along the way it flew).
        o.along  = r.dir + (r.dir - r.axis) * 8.f;
        o.aspect = r.aspect * za::clamp(1.3f - 0.5f * cosine, 0.8f, 1.3f);
    }
    const bool placed = decals::place(r.aspect > 1.f    ? Mark::Splatter
                                      : headOn || r.big ? Mark::Splotch
                                                        : Mark::Splatter,
                                      where,
                                      n,
                                      size,
                                      o);
    // Connect the hit origin to the landing splat with a ballistic trail of smaller droplets/streaks along the floor.
    const int maxTrailDots = za::clamp(static_cast<int>(vr_gore_splat_trail_dots.value + 0.5f), 0, 8);
    if (placed && maxTrailDots > 0 && !r.wet && !r.big && flight > 22.f && flight < 180.f)
    {
        const glm::vec3 span = where - r.from;
        const int       dots = flight > 75.f ? maxTrailDots : za::min(maxTrailDots, 2);
        for (int k = 1; k <= dots; k++)
        {
            const float t = (static_cast<float>(k) / static_cast<float>(dots + 1)) * vrand::range(rng, 0.85f, 1.15f);
            const glm::vec3 p = r.from + span * za::clamp(t, 0.12f, 0.88f);
            glm::vec3       dw, dn;
            float           df;
            if (decals::trace(p + glm::vec3{0.f, 0.f, 6.f}, p - glm::vec3{0.f, 0.f, 96.f}, dw, dn, df) && dn.z > 0.6f)
            {
                MarkOptions dOpt;
                dOpt.along        = glm::vec3{span.x, span.y, 0.f};
                dOpt.aspect       = vrand::range(rng, 1.4f, 2.8f);
                dOpt.delay        = delay * t;
                dOpt.grow         = growBase > 0.f ? growBase * vrand::range(rng, 0.65f, 1.0f) : 0.f;
                dOpt.growFrom     = growBase > 0.f ? 0.10f : 1.f;
                dOpt.darken       = 0.2f;
                const float dSize = za::clamp(size * vrand::range(rng, 0.14f, 0.26f), 2.5f, 8.5f);
                decals::place(k == dots ? Mark::Splatter : Mark::Drop, dw, dn, dSize, dOpt);
            }
        }
    }
    if (developer.value >= 2)
    {
        Con_Printf("gore: blood %.0f units %s, a %.0f-unit mark on (%.1f %.1f %.1f)%s\n",
                   flight,
                   f < 1.f ? "on" : "then down",
                   size,
                   n.x,
                   n.y,
                   n.z,
                   placed ? "" : ": none fits");
    }
    if (!placed || r.wet)
    {
        return;
    }
    if (n.z < -0.6f && vrand::range(rng, 0.f, 1.f) < r.dripChance && dripMult() > 0.f)
    {
        // On the ceiling: it drips a while.
        const float seconds = vrand::range(rng, 2.5f, 6.f) * dripMult();
        addSource(0, where + n * 1.5f, seconds, size * 0.2f, vrand::range(rng, 0.25f, 0.5f), static_cast<int>(seconds * 4.f), delay);
    }
    else if (za::fabs(n.z) < 0.35f && vrand::range(rng, 0.f, 1.f) < r.streakChance)
    {
        streak(where, n, size * vrand::range(rng, 0.3f, 0.5f), delay);
    }
}

// ---- Pools under corpses ------------------------------------------------------------------------

struct PendingPool
{
    glm::vec3       org;
    glm::vec3       lastPos;
    double          start;
    double          deadline;
    double          stillSince;
    double          lastCheck;
    float           size;
    int             ent;
    const qmodel_t* model;
    bool            hasPos = false;
};

za::Vector<PendingPool> pending;
constexpr za::SizeT     maxPending = 32;

// Track the ragdoll's actual torso/pelvis world position (falling back to entity origin if not ragdolled).
[[nodiscard]] bool corpsePositionNow(const PendingPool& p, glm::vec3& out)
{
    if (p.ent <= 0 || p.ent >= cl.num_entities)
    {
        return false;
    }
    glm::quat rot;
    glm::vec3 pos;
    float     scale = 1.f;
    if (ragdoll::drawnPart(p.ent, 0, rot, pos, scale))
    {
        out = pos;
        return true;
    }
    const entity_t& e = cl_entities[p.ent];
    if (e.model && (!p.model || e.model == p.model) && glm::distance(geom::vec(e.origin), p.org) < 384.f)
    {
        out = {e.origin[0], e.origin[1], e.origin[2]};
        return true;
    }
    return false;
}

void pool(const PendingPool& p)
{
    glm::vec3 org = p.hasPos ? p.lastPos : p.org;
    glm::vec3 cur;
    if (corpsePositionNow(p, cur))
    {
        org = cur;
    }
    glm::vec3 where, n;
    float     f;
    if (!decals::trace(org + glm::vec3{0.f, 0.f, 12.f}, org - glm::vec3{0.f, 0.f, 96.f}, where, n, f) || n.z < 0.55f ||
        inLiquid(where + n * 2.f))
    {
        return;
    }
    if (bloodflow::enabled())
    {
        bloodflow::spawnCorpsePool(where, n, p.size);
        return;
    }
    // Spreading slowly, darkening as it thickens; a second, off to one side, a little later.
    MarkOptions o;
    o.grow     = vrand::range(rng, 12.f, 18.f);
    o.growFrom = 0.12f;
    o.darken   = 0.35f;
    decals::place(Mark::Pool, where, n, p.size, o);
    const float     a    = vrand::range(rng, 0.f, 6.2831853f);
    const glm::vec3 side = glm::vec3{za::cos(a), za::sin(a), 0.f} * (p.size * 0.25f);
    o.delay              = vrand::range(rng, 1.f, 2.5f);
    o.grow               = vrand::range(rng, 14.f, 20.f);
    o.growFrom           = 0.1f;
    o.darken             = 0.4f;
    if (decals::trace(where + side + n * 4.f, where + side - n * 8.f, where, n, f) && n.z > 0.7f)
    {
        decals::place(Mark::Pool, where, n, p.size * vrand::range(rng, 0.55f, 0.75f), o);
    }
}

// ---- The events ---------------------------------------------------------------------------------

enum HitKind
{
    HitShot,
    HitPellets,
    HitRadial,
    HitMelee
};

void hit(const glm::vec3& org, const glm::vec3& dir, int damage, int kind, int lvl)
{
    const float mult = za::clamp(vr_gore_spray.value, 0.f, 4.f);
    if (damage <= 0)
    {
        return;
    }
    const glm::vec3 d = glm::length(dir) > 0.1f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
    float           n = lvl >= 2 ? za::min(10.f, 3.f + damage / 8.f) : za::min(3.f, 1.f + damage / 25.f);
    if (kind == HitRadial)
    {
        n *= 1.5f;
    }
    const int count = stochastic(n * mult);
    if (developer.value >= 2)
    {
        Con_Printf("gore: hit for %d (kind %d): %d lines of blood\n", damage, kind, count);
    }
    // A stump's pulse (QC VR_Decap_FountainThink: a blade's hit of 6, every 0.3 s) or a scratch: its blood is the
    // stream seen; only what is right by it is marked, not the floor all round for as long as it pumps.
    const bool  slight = kind == HitMelee && damage <= 6;
    const float spread = kind == HitPellets ? 0.45f : kind == HitRadial ? 1.1f : kind == HitMelee ? 0.5f : 0.3f;
    // Under water (vr_water_blood; one test a hit): the blood stops short, its marks smaller and late (Ray::wet).
    // Keep gunfire splatters closer to the struck enemy so they feel connected to the hit rather than flying across rooms.
    const bool  wet   = water::bloodInLiquid(org);
    const float reach = (slight ? 40.f : za::min(68.f + damage * 1.05f, 132.f)) * (lvl >= 2 ? 1.f : 0.8f) *
                        (wet ? 0.35f : 1.f);
    const float size  = za::clamp(24.f + damage * 1.05f, 24.f, 80.f) * sizeMult() * (lvl >= 2 ? 1.f : 0.7f);
    for (int i = 0; i < count; i++)
    {
        // Behind the hit, spreading, arcing downward onto nearby floor/walls.
        const glm::vec3 r = d + onSphere() * (spread * vrand::range(rng, 0.3f, 1.f)) + glm::vec3{0.f, 0.f, -0.35f};
        Ray             ray{org,
                            glm::normalize(r),
                            reach * vrand::range(rng, 0.45f, 1.f),
                            size * vrand::range(rng, 0.65f, 1.2f),
                            lvl >= 2 ? 0.35f : 0.1f,
                            lvl >= 2 ? 0.5f : 0.15f,
                            false};
        ray.wet  = wet;
        ray.fall = slight ? 0.f : 64.f; // (a splat far out on the floor, nothing seen flying there: out of nowhere)
        queue(ray);
    }

    // Back-splatter: thin long streaks thrown on along the shot's line onto what is behind, reaching as far and as many
    // as the hit is hard (kept tight and grounded near the struck target). (None under water.)
    const float back = za::clamp(vr_gore_backsplatter.value, 0.f, 4.f);
    if (back > 0.f && kind != HitRadial && kind != HitMelee && !wet)
    {
        const int   streaks  = za::min(14, stochastic(back * za::min(10.f, 2.f + damage / 7.f)));
        const float distance = za::clamp(vr_gore_backsplatter_reach.value, 0.f, 4.f) *
                               (kind == HitPellets ? za::clamp(48.f + damage * 1.1f, 48.f, 120.f)
                                                   : za::clamp(64.f + damage * 2.2f, 64.f, 240.f));
        const float cone     = kind == HitPellets ? 0.2f : 0.12f;
        for (int i = 0; i < streaks; i++)
        {
            const glm::vec3 r = d + onSphere() * (cone * vrand::range(rng, 0.2f, 1.f)) + glm::vec3{0.f, 0.f, -0.04f};
            const float     width = vrand::range(rng, 3.5f, 7.f) * sizeMult() * (lvl >= 2 ? 1.f : 0.75f) *
                                    za::clamp(0.8f + damage / 80.f, 0.8f, 1.5f);
            Ray             ray{org + d * 4.f,
                                glm::normalize(r),
                                distance * vrand::range(rng, 0.6f, 1.f),
                                width,
                                0.f,
                                lvl >= 2 ? 0.25f : 0.f,
                                false};
            ray.aspect = vrand::range(rng, 4.f, 8.f);
            ray.axis   = d;
            queue(ray);
        }
        if (developer.value >= 2)
        {
            Con_Printf("gore: back-splatter %d streaks, reach %.0f\n", streaks, distance);
        }
    }

    // Fine ballistic droplet spray from wounds/impacts: visible flying droplets + micro-stains on nearby surfaces.
    if (!wet && lvl >= 2)
    {
        const glm::vec3 col      = dropColor(org);
        const int       visDrops = za::min(10, stochastic((kind == HitPellets ? 6.f : 3.f) * mult));
        for (int i = 0; i < visDrops; i++)
        {
            const glm::vec3 dv = glm::normalize(d + onSphere() * 0.65f) * vrand::range(rng, 70.f, 210.f) +
                                 glm::vec3{0.f, 0.f, vrand::range(rng, 10.f, 55.f)};
            particles::bloodDroplet(org + onSphere() * 1.5f,
                                    dv,
                                    vrand::range(rng, 0.16f, 0.34f),
                                    vrand::range(rng, 0.25f, 0.55f),
                                    col,
                                    org.z - 256.f,
                                    false);
        }
        const int stainDrops = slight ? 0 : za::min(5, stochastic(2.5f * mult));
        for (int i = 0; i < stainDrops; i++)
        {
            const glm::vec3 r = glm::normalize(d + onSphere() * 0.85f + glm::vec3{0.f, 0.f, -0.3f});
            Ray ray{org, r, vrand::range(rng, 48.f, 128.f), vrand::range(rng, 3.5f, 8.5f) * sizeMult(), 0.f, 0.f, false};
            ray.aspect = vrand::range(rng, 1.5f, 3.2f);
            ray.axis   = d;
            ray.fall   = 64.f;
            queue(ray);
        }
    }

    // Lingering blood mist haze on explosions and impactful/close-range shotgun blasts!
    if (kind == HitRadial)
    {
        particles::bloodMistBurst(org, d, za::clamp(damage / 45.f, 0.75f, 1.8f), true);
    }
    else if (kind == HitPellets)
    {
        float dist = 1e9f; // to the nearest player here
        seat::forEachLocalSeat([&](const SeatCtx& view) { dist = za::min(dist, glm::distance(org, view.eye())); });
        if (dist < 220.f || damage >= 24)
        {
            const float closeBoost = dist < 120.f ? 1.3f : 1.f;
            particles::bloodMistBurst(org, d, za::clamp(damage / 38.f, 0.65f, 1.4f) * closeBoost, false);
        }
    }
}

// EventSmash (QC VR_RagSmash): a ragdoll's part smashed into the level at `org` (a few units out of the surface, `dir`
// into it): a splotch of blood `size` units across on the surface there (a wall's run down it at gore 2, a hard one),
// and the gore's wet slap, `strength` 0..1. vr_knockdown_debug prints it.
void smash(const glm::vec3& org, const glm::vec3& dir, float size, float strength, int lvl)
{
    const glm::vec3 d = glm::length(dir) > 0.1f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, -1.f};
    glm::vec3       where;
    glm::vec3       n;
    float           f      = 1.f;
    const bool      found  = decals::trace(org, org + d * 16.f, where, n, f);
    bool            placed = false;
    const float     s      = za::clamp(size, 1.f, 128.f) * sizeMult() * (lvl >= 2 ? 1.f : 0.7f);
    if (found)
    {
        goresound::play(goresound::Kind::Slap, 0, where, 0.3f + 0.7f * za::clamp(strength, 0.f, 1.f));
        MarkOptions o;
        o.grow     = 0.16f;
        o.growFrom = 0.10f;
        o.darken   = 0.2f;
        placed     = decals::place(Mark::Splotch, where, n, s, o);
        if (placed && lvl >= 2 && strength >= 0.5f && za::fabs(n.z) < 0.35f)
        {
            streak(where, n, s * vrand::range(rng, 0.3f, 0.45f), 0.f);
        }
    }
    if (vr_knockdown_debug.value >= 1.f)
    {
        Con_Printf("ragsmash: blood %.0f units at %.0f %.0f %.0f (strength %.1f): %s\n",
                   s,
                   found ? where.x : org.x,
                   found ? where.y : org.y,
                   found ? where.z : org.z,
                   strength,
                   placed ? "placed" : (found ? "none fits" : "no surface"));
    }
}

void burst(const glm::vec3& org, const glm::vec3& dir, float size, int lvl)
{
    const float scale = za::clamp(size, 0.3f, 2.f); // (a small gib's 0.35: its mist as small)
    const float mult  = za::clamp(vr_gore_spray.value, 0.f, 4.f);
    // Its lines of blood are not seen flying: they mark only what is close round it, at once, as many and as far as it
    // is big (a stump's 0.4, a popped limb's 1, a gibbing's 2). Further off, the gibs and the chunks it throws leave
    // their own splats where they land (VR_GibTrail). (Until 2026-12-21 170 units, 320 up, then down to the floor:
    // splats out of nowhere, a second late.)
    const float     own   = za::clamp(size, 0.3f, 2.f);
    const int       count = stochastic((lvl >= 2 ? 14.f : 5.f) * own * mult);
    const glm::vec3 d     = glm::length(dir) > 0.1f ? glm::normalize(dir) : glm::vec3{0.f};
    const bool      wet   = water::bloodInLiquid(org); // (under water: short, smaller and late; Ray::wet)
    const float     reach = (40.f + 28.f * own) * (lvl >= 2 ? 1.f : 0.8f) * (wet ? 0.3f : 1.f);
    // Impactful lingering blood mist cloud on gibbing / gib bursts.
    particles::bloodMistBurst(org, d, scale * 1.15f, true);
    // Where the blow drives it (a gib thrown at a wall: that wall), a big splat first, dripping
    // from a ceiling.
    if (glm::dot(d, d) > 0.f && mult > 0.f)
    {
        Ray ray{org,
                d,
                wet ? 32.f : 64.f,
                vrand::range(rng, 56.f, 80.f) * za::sqrt(own) * sizeMult() * (lvl >= 2 ? 1.f : 0.7f),
                1.f,
                lvl >= 2 ? 1.f : 0.3f,
                true};
        ray.wet  = wet;
        ray.fall = 0.f;
        queue(ray);
    }
    for (int i = 0; i < count; i++)
    {
        glm::vec3 r;
        if (lvl >= 2 && i < count / 4 && !wet)
        {
            r = glm::vec3{0.f, 0.f, 1.f} + onSphere() * 0.5f; // up, onto a low ceiling
        }
        else if (glm::dot(d, d) > 0.f && (i & 1))
        {
            r = d + onSphere() * 0.7f; // along the blow
        }
        else
        {
            r = onSphere();
            r.z *= 0.8f;
        }
        const float s = vrand::range(rng, 32.f, 56.f) * za::sqrt(own) * sizeMult() * (lvl >= 2 ? 1.f : 0.7f);
        Ray         ray{org,
                        glm::normalize(r),
                        reach * vrand::range(rng, 0.6f, 1.f),
                        s,
                        lvl >= 2 ? 1.f : 0.4f,
                        lvl >= 2 ? 0.6f : 0.2f,
                        (i % 3) == 0};
        ray.wet  = wet;
        ray.fall = 0.f;
        queue(ray);
    }

    // A pool under it, spreading.
    const float pools = za::clamp(vr_gore_pools.value, 0.f, 3.f);
    glm::vec3   where, n;
    float       f;
    if (pools > 0.f && decals::trace(org, org - glm::vec3{0.f, 0.f, 160.f}, where, n, f) && n.z > 0.7f &&
        !inLiquid(where + n * 2.f))
    {
        const float poolSize = vrand::range(rng, 48.f, 72.f) * scale * sizeMult() * pools * (lvl >= 2 ? 1.f : 0.7f);
        if (bloodflow::enabled())
        {
            bloodflow::spawnCorpsePool(where, n, poolSize);
        }
        else
        {
            MarkOptions o;
            o.delay    = 0.2f + f * 0.3f;
            o.grow     = vrand::range(rng, 4.f, 7.f);
            o.growFrom = 0.3f;
            o.darken   = 0.3f;
            decals::place(Mark::Pool, where, n, poolSize, o);
        }
    }
}

void corpse(const glm::vec3& org, float radius, int lvl)
{
    const float mult = za::clamp(vr_gore_pools.value, 0.f, 3.f);
    if (mult <= 0.f || pending.size() >= maxPending)
    {
        return;
    }
    // The corpse: the entity where the monster died.
    int ent = 0;
    for (int i = 1; i < cl.num_entities; i++)
    {
        const entity_t& e = cl_entities[i];
        if (e.model && za::fabs(e.origin[0] - org.x) < 1.f && za::fabs(e.origin[1] - org.y) < 1.f &&
            za::fabs(e.origin[2] - org.z) < 1.f)
        {
            ent = i;
            break;
        }
    }
    const float size = za::clamp(radius * 4.5f, 56.f, 160.f) * mult * sizeMult() * (lvl >= 2 ? 1.f : 0.6f);
    // Wait for the ragdoll/corpse to settle at its final resting place (at least 0.6s, up to 4.5s).
    pending.pushBack(
        {org, org, cl.time + 0.6, cl.time + 4.5, -1.0, cl.time, size, ent, ent ? cl_entities[ent].model : nullptr, false});
}

// ---- The player's wounds: drops round the feet ---------------------------------------------------

struct Bleeding
{
    double playerTime   = -1.0;
    int    playerHealth = 0;
    float  playerBurst  = 0.f; // a recent hit: more, fading
    float  playerOwed   = 0.f; // drops owed
};
seat::PerSeat<Bleeding, seat::Lifetime::Client, seat::Replication::Local> bleeding{"bleeding onto floor"};
void                                                                      playerBleed(const SeatCtx& view)
{
    auto&        blood  = bleeding.get(view);
    const auto&  player = view.client();
    const double dtd    = blood.playerTime < 0.0 ? 0.0 : player.time - blood.playerTime;
    blood.playerTime    = player.time;
    const int   health  = player.stats[STAT_HEALTH];
    const float mult    = za::clamp(vr_body_blood_floor.value, 0.f, 4.f);
    if (dtd <= 0.0 || dtd > 0.25 || health <= 0 || player.intermission || mult <= 0.f || player.viewentity <= 0 ||
        player.viewentity >= player.num_entities)
    {
        blood.playerHealth = health;
        blood.playerOwed   = 0.f;
        return;
    }
    const float dt = static_cast<float>(dtd);
    if (blood.playerHealth > 0 && health < blood.playerHealth)
    {
        blood.playerBurst = za::min(3.f, blood.playerBurst + static_cast<float>(blood.playerHealth - health) / 12.f);
    }
    blood.playerHealth = health;
    blood.playerBurst *= za::exp(-dt / 1.5f);

    // Match the body blood effects (damageLevel): from 75 health down.
    constexpr float rates[4] = {0.f, 0.5f, 1.1f, 2.2f};
    const int       wounds   = health > 75 ? 0 : health > 50 ? 1 : health > 25 ? 2 : 3;
    blood.playerOwed += (rates[wounds] + blood.playerBurst * 1.5f) * mult * dt;
    const float amount     = za::clamp(vr_body_blood_amount.value, 0.25f, 4.f);
    const float markChance = za::clamp(vr_body_blood_marks.value, 0.f, 1.f);
    const float markSize   = za::clamp(vr_body_blood_mark_size.value, 0.25f, 4.f);
    int         n          = 0;
    while (blood.playerOwed >= 1.f && n++ < 4)
    {
        blood.playerOwed -= 1.f;
        // From the body (about the waist), round it: in view looking down, never before the eyes.
        const entity_t& pl = view.entities()[view.viewEntity()];
        const float     a  = vrand::range(rng, 0.f, 6.2831853f);
        const float     r  = vrand::range(rng, 4.f, 11.f);
        const glm::vec3 p{pl.origin[0] + za::cos(a) * r,
                          pl.origin[1] + za::sin(a) * r,
                          pl.origin[2] + vrand::range(rng, -6.f, 6.f)};
        const bool      mark = vrand::range(rng, 0.f, 1.f) < markChance;
        fall(p,
             vrand::range(rng, 0.5f, 0.7f) * amount,
             dropColor(p),
             mark ? vrand::range(rng, 3.5f, 6.5f) * markSize * za::sqrt(amount) : 0.f,
             0.f);
    }
    blood.playerOwed = za::min(blood.playerOwed, 2.f);
}

} // namespace

int level()
{
    return za::clamp(static_cast<int>(vr_gore.value), 0, 2);
}

bool event(const glm::vec3& org, const glm::vec3& dir, int preset, int count)
{
    if (preset == EventStump)
    {
        stumpjet::word(count, static_cast<int>(za::floor(dir.y * 16.f + 0.5f)), dir.x / 7.f);
        return true;
    }
    if (preset == EventLimbEnd)
    {
        stumpjet::limbWord(count, org, dir.x / 7.f);
        return true;
    }
    if ((preset < EventHit || preset > EventCorpse) && preset != EventSmash)
    {
        return false;
    }
    if (preset == EventBurst) // its blood onto the weapons and props lying near (vr_wounds.cpp), marks or none
    {
        const float at[3]{org.x, org.y, org.z};
        wounds::burst(at, static_cast<float>(count) / 10.f);
    }
    // A gibbing or a corpse in a liquid, or just over one: a cloud on it (vr_water_blood; the hits' come with their
    // blood particles, vr_particles.cpp).
    if (preset == EventBurst)
    {
        (void)water::addBlood(org, za::clamp(static_cast<float>(count) / 10.f, 0.7f, 2.f) * 0.7f, 32.f);
    }
    else if (preset == EventCorpse)
    {
        (void)water::addBlood(org, 0.8f, 40.f);
    }
    const int lvl = level();
    if (lvl <= 0 || !vr_decals.value || !cl.worldmodel)
    {
        return true;
    }
    switch (preset)
    {
        case EventHit:
            hit(org, dir, count % 1000, count / 1000, lvl);
            break;
        case EventBurst:
            burst(org, dir, static_cast<float>(count) / 10.f, lvl);
            break;
        case EventCorpse:
            corpse(org, dir.x * 8.f, lvl);
            break;
        case EventSmash:
            smash(org, dir, static_cast<float>(count % 1000), static_cast<float>(count / 1000) / 10.f, lvl);
            break;
        default:
            break;
    }
    return true;
}

void wallRun(const glm::vec3& where, const glm::vec3& normal, float width)
{
    streak(where, normal, width, 0.f);
}

bool gibImpact(const glm::vec3& where, const glm::vec3& normal, float strength, const glm::vec3& velocity, float scale)
{
    const int lvl = level();
    if (lvl <= 0)
    {
        return false;
    }
    goresound::gibHit(where, normal, strength); // (a wall's or a ceiling's wet slap)
    const float size = za::clamp(24.f + strength * 0.05f, 24.f, 64.f) * scale * sizeMult() * (lvl >= 2 ? 1.f : 0.7f);
    MarkOptions o;
    o.along    = velocity;
    o.grow     = 0.16f;
    o.growFrom = 0.10f;
    o.darken   = 0.2f;
    if (!decals::place(Mark::Splotch, where, normal, size, o))
    {
        return true;
    }
    if (normal.z < -0.6f && (lvl >= 2 || vrand::range(rng, 0.f, 1.f) < 0.5f) && dripMult() > 0.f)
    {
        const float seconds = vrand::range(rng, 3.f, 6.f) * dripMult();
        addSource(0, where + normal * 1.5f, seconds, size * 0.2f, vrand::range(rng, 0.25f, 0.45f), static_cast<int>(seconds * 4.f));
    }
    else if (za::fabs(normal.z) < 0.35f && lvl >= 2)
    {
        streak(where, normal, size * vrand::range(rng, 0.35f, 0.5f), 0.f);
    }
    return true;
}

void gibRest(const glm::vec3& where, const glm::vec3& normal)
{
    const int   lvl   = level();
    const float pools = za::clamp(vr_gore_pools.value, 0.f, 3.f);
    if (lvl <= 0 || pools <= 0.f || inLiquid(where + normal * 2.f))
    {
        return;
    }
    const float poolSize = vrand::range(rng, 16.f, 26.f) * sizeMult() * pools * (lvl >= 2 ? 1.f : 0.7f);
    if (bloodflow::enabled())
    {
        bloodflow::spawnGibPool(where, normal, poolSize);
        return;
    }
    MarkOptions o;
    o.grow     = vrand::range(rng, 5.f, 8.f);
    o.growFrom = 0.2f;
    o.darken   = 0.3f;
    decals::place(Mark::Pool, where, normal, poolSize, o);
}

void gibHanging(int ent, const glm::vec3& org)
{
    if (dripMult() <= 0.f)
    {
        return;
    }
    for (Source& s : sources)
    {
        if (s.ent == ent)
        {
            s.pos   = org - glm::vec3{0.f, 0.f, 3.f};
            s.until = za::max(s.until, cl.time + 0.25);
            return;
        }
    }
    // It bleeds a while (dry after so many drops; hanging again later, it bleeds again).
    addSource(ent,
              org - glm::vec3{0.f, 0.f, 3.f},
              0.25f,
              2.f,
              vrand::range(rng, 0.25f, 0.45f) / za::max(0.25f, dripMult()),
              static_cast<int>(24.f * dripMult()));
}

bool dropFrom(int liquid, const glm::vec3& p, float size, const glm::vec4& color, float markChance)
{
    const bool mark = liquid == 0 && markChance > 0.f && vrand::range(rng, 0.f, 1.f) < markChance && markBudget();
    return fall(p, size, glm::vec3{color}, mark ? vrand::range(rng, 2.f, 3.5f) * sizeMult() : 0.f, 0.f, liquid, color.a);
}

glm::vec3 bloodColorAt(const glm::vec3& p)
{
    return dropColor(p);
}

void frame()
{
    QVR_PROFILE("gore");
    if (!cl.worldmodel || level() <= 0)
    {
        if (!rays.empty() || !sources.empty() || !pending.empty())
        {
            rays.clear();
            sources.clear();
            pending.clear();
        }
        // Landings already on their way still land (their drops are falling).
    }

    // Pools whose corpse/ragdoll has come to rest at its final location.
    for (za::SizeT i = 0; i < pending.size();)
    {
        PendingPool& p = pending[i];
        glm::vec3    cur;
        if (corpsePositionNow(p, cur))
        {
            const float dt = static_cast<float>(cl.time - p.lastCheck);
            // (Its speed over a twentieth of a second at least: a frame's own is too short at 100 frames a second and more.)
            const bool measured = p.hasPos && dt >= 0.05f;
            if (measured)
            {
                const float speed = glm::distance(cur, p.lastPos) / dt;
                if (speed < 16.f)
                {
                    if (p.stillSince < 0.0)
                    {
                        p.stillSince = cl.time;
                    }
                }
                else
                {
                    p.stillSince = -1.0; // still tumbling/sliding
                }
            }
            if (!p.hasPos || measured || dt < 0.f)
            {
                p.lastPos   = cur;
                p.hasPos    = true;
                p.lastCheck = cl.time;
            }
        }
        const bool settled  = cl.time >= p.start && p.stillSince >= 0.0 && (cl.time - p.stillSince) >= 0.35;
        const bool timedOut = cl.time >= p.deadline || cl.time < p.start - 5.0 || (p.ent == 0 && cl.time >= p.start);
        if (settled || timedOut)
        {
            pool(p);
            pending[i] = pending.back();
            pending.popBack();
        }
        else
        {
            i++;
        }
    }

    // The lines of blood, a few a frame.
    for (int i = 0; i < raysPerFrame && !rays.empty(); i++)
    {
        const Ray r = rays.front();
        rays.popFront();
        cast(r);
    }

    // Drips.
    for (Source& s : sources)
    {
        for (int n = 0; n < 3 && cl.time >= s.next && cl.time < s.until && s.dropsLeft > 0; n++)
        {
            drip(s);
            s.next += s.interval * vrand::range(rng, 0.6f, 1.4f);
        }
        if (s.next < cl.time - 1.0)
        {
            s.next = cl.time; // a long frame (a load): not a burst of drops after it
        }
    }
    za::vectorEraseIf(sources, [](const Source& s) {
        return cl.time >= s.until || s.dropsLeft <= 0 || cl.time < s.until - 60.0;
    });

    if (cl.worldmodel && level() > 0)
    {
        seat::forEachLocalSeat([](const SeatCtx& view) { playerBleed(view); });
        bloodflow::frame();
    }

    // Drops landing: a splash, a mark or a puddle.
    for (za::SizeT i = 0; i < landings.size();)
    {
        const Landing& l = landings[i];
        if (cl.time < l.time && cl.time > l.time - 10.0)
        {
            i++;
            continue;
        }
        if (l.liquid != 0)
        {
            if (cl.time - l.time < 0.5) // (not one long overdue: a time jump)
            {
                drips::landed(l.liquid, l.where, l.normal, glm::vec4{l.color, l.alpha});
            }
        }
        else if (l.normal.z > 0.6f && cl.worldmodel)
        {
            drips::noteBloodLanding(); // (the drips' test: blood still lands as blood)
            if (l.puddleGrow > 0.f)
            {
                MarkOptions o;
                o.grow     = l.puddleGrow;
                o.growFrom = 0.2f;
                o.darken   = 0.3f;
                decals::place(Mark::Pool, l.where, l.normal, vrand::range(rng, 9.f, 15.f) * sizeMult(), o);
            }
            else if (l.size > 0.f && markBudget())
            {
                decals::place(Mark::Drop, l.where, l.normal, l.size);
            }
            particles::bloodSpecks(l.where, l.normal, 3, l.color);
            if (cl.time - l.time < 0.5)
            {
                goresound::drip(l.where, 1.f); // (not one long overdue: a time jump)
            }
        }
        landings[i] = landings.back();
        landings.popBack();
    }
}

void test_f()
{
    if (!cl.worldmodel || cl.viewentity <= 0 || cl.viewentity >= cl.num_entities)
    {
        return;
    }
    // As if a monster 64 units ahead were hit by a shot of vr_gore_test's damage (default 40) from
    // here, or gibbed ("burst").
    vec3_t fwd, right, up;
    AngleVectors(cl.viewangles, fwd, right, up);
    const glm::vec3 f{fwd[0], fwd[1], 0.f};
    const glm::vec3 dir = glm::length(f) > 0.01f ? glm::normalize(f) : glm::vec3{1.f, 0.f, 0.f};
    const entity_t& pl  = cl_entities[cl.viewentity];
    const glm::vec3 org = geom::vec(pl.origin) + dir * 64.f + glm::vec3{0.f, 0.f, 8.f};
    const int       lvl = za::max(1, level());
    if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "burst"))
    {
        burst(org, dir, 2.f, lvl);
    }
    else if (Cmd_Argc() > 1 && !ZA_STRCMP(Cmd_Argv(1), "corpse"))
    {
        pending.pushBack(
            {org, org, cl.time, cl.time + 0.1, cl.time - 1.0, cl.time, za::clamp(16.f * 4.5f, 56.f, 160.f) * sizeMult(), 0, nullptr, true});
    }
    else
    {
        // (vr_gore_test <damage> pellets: as a shotgun blast's; its back-splatter close.)
        const bool pellets = Cmd_Argc() > 2 && !ZA_STRCMP(Cmd_Argv(2), "pellets");
        hit(org, dir, Cmd_Argc() > 1 ? za::max(1, atoi(Cmd_Argv(1))) : 40, pellets ? HitPellets : HitShot, lvl);
    }
}

void clear()
{
    rays.clear();
    sources.clear();
    landings.clear();
    pending.clear();
    seat::forEachLocalSeat([](const SeatCtx& view) { bleeding.get(view) = {}; });
    bloodstream::clear();
    bloodflow::clear();
}

void count()
{
    Con_Printf("gore (vr_gore %d): %d lines of blood queued, %d dripping, %d drops falling, %d pools to come\n",
               level(),
               static_cast<int>(rays.size()),
               static_cast<int>(sources.size()),
               static_cast<int>(landings.size()),
               static_cast<int>(pending.size()));
    bloodstream::count();
    bloodflow::count();
}

} // namespace qvr::gore
