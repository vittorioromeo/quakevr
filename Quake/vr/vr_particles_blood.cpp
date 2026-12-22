// vr_particles_blood.cpp -- part of vr_particles.cpp (see vr_particles.hpp, vr_particles_internal.hpp): the blood,
// smoke, steam and spark emitters, the gore's drips, specks and droplets, and the chainsaw, contact, battery and torch
// smoke.

#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "cmd.h"
#include "console.h"
#include "client.h"
#include "glquake.h"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Sin.hpp"
#include "vr_clientstamp.hpp"
#include "vr_particles.hpp"
#include "vr_random.hpp"
#include "vr_trace_client.hpp"
#include "vr_water.hpp"
#include "vr_particles_internal.hpp"
#include "cvars/vr_cvars_gore.hpp"
#include "cvars/vr_cvars_blood.hpp"
#include "tunables/vr_tunables_gore.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_n.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "tunables/vr_tunables_chainsaw.hpp"
#include "tunables/vr_tunables_reload.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"

namespace qvr::particles
{
using namespace detail;


namespace detail
{

// vr_blood_tally / vr_blood_tally_drawn (diagnostics; vr_flatblood_test): the blood particles an emitter made (those
// past `before` in the pool), and those made where the view draws them: ahead of the eye past the near plane
// (vr_nearclip), not inside the near cull (vr_particle_near_cull).
// vr_blood_emitters (pcopt E): the blood particles each emitter made since its reset, and of those the ones made within
// 48 units of the eye (where vr_blood_near's cap matters).
constexpr const char* bloodFromNames[] = {"hit blood", "hit blood trail", "gib trail", "mist", "drip", "specks", "droplet"};
static_assert(sizeof(bloodFromNames) / sizeof(bloodFromNames[0]) == static_cast<int>(BloodFrom::Count));
struct BloodEmitterTally
{
    int made[static_cast<int>(BloodFrom::Count)]{};
    int near[static_cast<int>(BloodFrom::Count)]{};
    // Every emitter's since the start (vr_blood_emitters reset leaves them): bloodTally, publishBloodTally.
    int allMade{0};
    int allDrawn{0};
};
static BloodEmitterTally bloodEmitters;

void tallyBlood(za::SizeT before, BloodFrom from)
{
    if (pool.size() <= before)
    {
        return;
    }
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 fwd{f[0], f[1], f[2]};
    const float     cull      = nearLimits().cull;
    const float     nearPlane = za::max(vr_nearclip.value, 0.f);
    int             drawn     = 0;
    int             near      = 0;
    for (za::SizeT i = before; i < pool.size(); i++)
    {
        const glm::vec3 d = pool[i].org - eye;
        drawn += glm::dot(d, fwd) > nearPlane && glm::length(d) >= cull ? 1 : 0;
        near += glm::length(d) < 48.f ? 1 : 0;
    }
    bloodEmitters.made[static_cast<int>(from)] += static_cast<int>(pool.size() - before);
    bloodEmitters.near[static_cast<int>(from)] += near;
    bloodEmitters.allMade += static_cast<int>(pool.size() - before);
    bloodEmitters.allDrawn += drawn;
}

float nearBloodKeep(const glm::vec3& org)
{
    const float nearDist = vr_blood_near.value;
    if (nearDist <= 0.f)
    {
        return 1.f;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const float     t = za::min(glm::length(org - eye) / nearDist, 1.f);
    return za::clamp(vr_blood_near_mult.value, 0.f, 1.f) * (1.f - t) + t;
}

bool nearBloodMade(const glm::vec3& org)
{
    const float keep = nearBloodKeep(org);
    return keep >= 1.f || vrand::range(rng, 0.f, 1.f) < keep;
}

// Tallies what the emitter it is made in makes (tallyBlood), as it returns.
struct BloodTally
{
    za::SizeT before = pool.size();
    BloodFrom from;
    explicit BloodTally(BloodFrom f) : from{f}
    {
    }
    BloodTally(const BloodTally&)            = delete;
    BloodTally& operator=(const BloodTally&) = delete;
    ~BloodTally()
    {
        tallyBlood(before, from);
    }
};

// Blood let in a liquid (water::bloodInLiquid, vr_water_blood: one point test a burst, not a particle): its spray
// slowed to a stop in a few tenths of a second, sinking slowly, growing bigger and fainter and lasting a few seconds:
// a slowly blooming cloud. (Blood crossing a surface on its way, a ragdoll half in: not yet; BACKLOG.md.)
void soak(Particle& p, float lifeMult)
{
    const float life = vrand::range(rng, 2.f, 4.f) * lifeMult;
    p.type           = Custom;
    p.vel *= 0.25f;
    p.drag = 5.f;
    p.acc  = gravity(0.03f); // (5 units a second down, its push spent)
    p.die  = cl.time + life;
    p.color.a *= 0.7f;
    p.fade = -p.color.a / life;
    p.scale *= 1.6f;
    p.grow   = p.scale * 2.f / life; // (three times as big as it fades)
    p.spin   = vrand::range(rng, -0.3f, 0.3f);
    p.streak = 0.f;
    p.plink  = false;
}

// Blood Speed and Blood Size (vr_blood_speed, vr_blood_size) on a drop just set up.
void tuneBlood(Particle& p)
{
    const float size = za::clamp(vr_blood_size.value, 0.1f, 4.f);
    p.vel *= za::clamp(vr_blood_speed.value, 0.f, 4.f);
    p.scale *= size;
    p.grow *= size;
}

// Whether one of the drops made singly (the streams', the gore's) is, by vr_blood_amount.
[[nodiscard]] bool bloodAmountMade()
{
    return vr_blood_amount.value >= 1.f || vrand::range(rng, 0.f, 1.f) < vr_blood_amount.value;
}

// `count` its drops, `mistCount` how big a hit it is for its mist (vr_blood_amount is not the mist's).
void blood(const glm::vec3& org, const glm::vec3& dir, int count, int mistCount)
{
    const BloodTally tally{BloodFrom::Hit}; // (vr_blood_tally)
    const bool       wet = water::bloodInLiquid(org);
    mist(org, dir, mistCount, wet);
    const float     dLen  = glm::length(dir);
    const glm::vec3 dWay  = dLen > 1e-3f ? dir / dLen : glm::vec3{0.f, 0.f, 0.4f};
    const float     shade = shadeAt(org);
    // 1. Directional organic blood spurt clusters (velocity-stretched, rotating, oxblood-crimson).
    make(count * 1.6f,
         [&](Particle& p, int)
    {
        p.cell           = CellBlood;
        const float tone = vrand::range(rng, 0.72f, 1.05f) * shade;
        const float life = vrand::range(rng, 0.35f, 0.75f);
        p.color          = glm::vec4{glm::min(glm::vec3{0.225f, 0.008f, 0.006f} * tone, glm::vec3{1.f}),
                                     vrand::range(rng, 0.84f, 0.96f)};
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 1.0f, 2.2f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = vrand::range(rng, 0.5f, 1.4f);
        p.drag           = 1.1f;
        p.streak         = 0.014f;
        p.spin           = vrand::range(rng, -5.f, 5.f);
        p.angle          = rndAngle();
        p.acc            = gravity(0.55f);
        p.org            = org + inBox(2.f);
        p.vel            = dWay * vrand::range(rng, 45.f, 135.f) + onSphere() * vrand::range(rng, 18.f, 68.f) +
                           glm::vec3{0.f, 0.f, vrand::range(rng, 8.f, 45.f)};
        tuneBlood(p);
        if (wet)
        {
            soak(p);
        }
    });
    // 2. Fast, velocity-stretched arterial droplets arcing out from the wound.
    make(count * (wet ? 5.f : 18.f),
         [&](Particle& p, int)
    {
        p.cell           = CellDrop;
        const float tone = vrand::range(rng, 0.80f, 1.15f) * shade;
        const float life = vrand::range(rng, 0.25f, 0.65f);
        p.color          = glm::vec4{glm::min(glm::vec3{0.270f, 0.010f, 0.007f} * tone, glm::vec3{1.f}),
                                     vrand::range(rng, 0.86f, 0.98f)};
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.16f, 0.34f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = -0.15f * p.scale / life;
        p.drag           = 0.7f;
        p.streak         = 0.018f;
        p.acc            = gravity(0.85f);
        p.org            = org + inBox(1.8f);
        p.vel            = dWay * vrand::range(rng, 60.f, 175.f) + onSphere() * vrand::range(rng, 22.f, 82.f) +
                           glm::vec3{0.f, 0.f, vrand::range(rng, 15.f, 65.f)};
        tuneBlood(p);
        if (wet)
        {
            soak(p, 0.6f);
            p.scale *= 3.f;
            p.grow *= 3.f;
        }
    });
    make(1,
         [&](Particle& p, int)
    {
        p.cell = CellBloodMist;
        setColor(p, 225, 38);
        p.die   = cl.time + 2.0;
        p.scale = vrand::range(rng, 1.1f, 2.4f) * 15.f * mistScale(mistCount);
        p.acc   = gravity(-0.03f);
        p.type  = TxSmoke;
        p.org   = org + glm::vec3{vrand::range(rng, -8, 8), vrand::range(rng, -8, 8), vrand::range(rng, -8, 8)};
        p.vel   = glm::vec3{-4.f};
        if (wet)
        {
            soak(p, 1.5f);
            p.color.a = 0.25f; // (its cloud: fainter than the drops' would make it)
            p.fade    = -p.color.a / static_cast<float>(p.die - cl.time);
        }
    });
}

// Behind a flying gib, a few steps apart: an organic blood splash and velocity-stretched drops falling from it.
void bloodTrail(const glm::vec3& org, const glm::vec3& dir, int count, BloodFrom from)
{
    const BloodTally tally{from};                       // (vr_blood_tally)
    const bool       wet   = water::bloodInLiquid(org); // (a gib sinking: a trail of little clouds, hanging)
    const float      shade = shadeAt(org);
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell           = CellBlood;
        const float tone = vrand::range(rng, 0.72f, 1.0f) * shade;
        const float life = vrand::range(rng, 0.35f, 0.65f);
        p.color          = glm::vec4{glm::min(glm::vec3{0.225f, 0.007f, 0.006f} * tone, glm::vec3{1.f}),
                                     vrand::range(rng, 0.74f, 0.92f)};
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.9f, 1.6f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.drag           = 1.2f;
        p.streak         = 0.012f;
        p.spin           = vrand::range(rng, -4.f, 4.f);
        p.angle          = rndAngle();
        p.acc            = gravity(0.35f);
        p.org            = org + inBox(1.5f);
        p.vel            = dir * vrand::range(rng, 0.f, 18.f) + inBox(6.f);
        tuneBlood(p);
        if (wet)
        {
            soak(p);
        }
    });
    if (wet)
    {
        return; // (no falling drops)
    }
    make(count * 2.f,
         [&](Particle& p, int)
    {
        p.cell           = CellDrop;
        const float tone = vrand::range(rng, 0.8f, 1.1f) * shade;
        const float life = vrand::range(rng, 0.4f, 0.85f);
        p.color          = glm::vec4{glm::min(glm::vec3{0.270f, 0.010f, 0.007f} * tone, glm::vec3{1.f}),
                                     vrand::range(rng, 0.82f, 0.96f)};
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.2f, 0.38f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.drag           = 0.5f;
        p.streak         = 0.016f;
        p.acc            = gravity(0.85f);
        p.org            = org + inBox(3.f);
        p.vel = dir * vrand::range(rng, 0.f, 30.f) +
                glm::vec3{vrand::range(rng, -12.f, 12.f), vrand::range(rng, -12.f, 12.f), vrand::range(rng, -6.f, 16.f)};
        tuneBlood(p);
    });
}

void lightning(const glm::vec3& org, int count)
{
    make(count,
         [&](Particle& p, int)
    {
        p.cell = CellLightning;
        setColor(p, 254, vrand::range(rng, 180, 220));
        p.die   = cl.time + 1.2 * rndi(0, 3);
        p.scale = vrand::range(rng, 0.35f, 0.6f) * 6.2f;
        p.type  = Lightning;
        p.org   = org + glm::vec3{vrand::range(rng, -3, 3), vrand::range(rng, -3, 3), vrand::range(rng, -3, 3)};
        p.vel   = {vrand::range(rng, -185, 185), vrand::range(rng, -185, 185), vrand::range(rng, -185, 185)};
    });
}

void smoke(const glm::vec3& org, int count, bool big)
{
    make(count,
         [&](Particle& p, int)
    {
        p.cell = CellSmoke;
        setColor(p, rndi(0, 8), big ? 255 : 125);
        p.die            = cl.time + 2.5 * rndi(0, 5);
        p.scale          = big ? vrand::range(rng, 1.2f, 1.7f) * 2.8f : vrand::range(rng, 1.2f, 1.5f) * 0.8f;
        p.type           = big ? TxBigSmoke : TxSmoke;
        p.acc            = gravity(-0.09f);
        const int spread = big ? 5 : 4;
        p.org            = org + glm::vec3{rndi(-spread, spread), rndi(-spread, spread), rndi(-spread, spread)};
        p.vel            = {vrand::range(rng, -24, 24), vrand::range(rng, -24, 24), vrand::range(rng, -24, 24)};
    });
}

// Fire put out by water (Preset::Steam): thin white puffs rising quickly off the surface and gone in a second or so.
void steam(const glm::vec3& org, int count)
{
    make(count,
         [&](Particle& p, int)
    {
        p.cell = CellSmoke;
        setColor(p, rndi(11, 15), vrand::range(rng, 70, 110));
        p.die   = cl.time + vrand::range(rng, 0.7f, 1.3f);
        p.scale = vrand::range(rng, 0.9f, 1.4f) * 0.9f;
        p.type  = TxSmoke;
        p.acc   = gravity(-0.3f);
        p.org   = org + glm::vec3{vrand::range(rng, -3, 3), vrand::range(rng, -3, 3), vrand::range(rng, 0, 2)};
        p.vel   = {vrand::range(rng, -14, 14), vrand::range(rng, -14, 14), vrand::range(rng, 20, 45)};
    });
}

// Sparks thrown up and falling (sparks, teleport): colours [lo, hi), scale factor, life.
void sparks(const glm::vec3& org, int count, int lo, int hi, float scale, double life)
{
    make(count,
         [&](Particle& p, int)
    {
        p.cell = CellSpark;
        setColor(p, rndi(lo, hi), 255);
        p.die      = cl.time + (life > 0.0 ? life : 2.0 * rndi(0, 5));
        p.scale    = vrand::range(rng, 1.55f, 2.87f) * scale;
        p.type     = Rock;
        p.spinBack = rndi(0, 2);
        p.acc      = gravity(1.f);
        p.org      = org + glm::vec3{rndi(-4, 4), rndi(-4, 4), rndi(-4, 4)};
        p.vel      = {vrand::range(rng, -48, 48), vrand::range(rng, -48, 48), vrand::range(rng, 60, 360)};
    });
}

void gunSmoke(const glm::vec3& org, int count)
{
    if (worldtrace::isLiquid(worldtrace::clientLiquidContents(org)))
    {
        return;
    }
    make(count,
         [&](Particle& p, int)
    {
        p.cell  = CellGunSmoke;
        p.angle = vrand::range(rng, -10.f, 10.f) * 0.0174533f + 1.5707963f;
        setColor(p, rndi(10, 16), vrand::range(rng, 85, 125));
        p.die   = cl.time + 3.5;
        p.scale = vrand::range(rng, 0.9f, 1.5f) * 0.1f;
        p.type  = GunSmoke;
        p.acc   = gravity(-0.09f);
        p.org   = org + glm::vec3{0.f, 0.f, 3.f};
        p.vel   = {vrand::range(rng, -3, 3), vrand::range(rng, -3, 3), vrand::range(rng, -3, 3)};
    });
}

// Rising, fading sparkles (pickups, force grab, lava spikes).
void sparkles(const glm::vec3& org,
              int              count,
              int              lo,
              int              hi,
              float            alphaLo,
              float            alphaHi,
              double           life,
              float            scale,
              float            grav,
              float            spread,
              float            speed,
              float            upLo,
              float            upHi)
{
    make(count,
         [&](Particle& p, int)
    {
        p.cell = CellSpark;
        setColor(p, rndi(lo, hi), vrand::range(rng, alphaLo, alphaHi));
        p.die   = cl.time + life;
        p.scale = vrand::range(rng, 1.55f, 2.87f) * scale;
        p.type  = GunPickup;
        p.acc   = gravity(grav);
        p.org   = org + glm::vec3{vrand::range(rng, -spread, spread),
                                  vrand::range(rng, -spread, spread),
                                  vrand::range(rng, -spread, spread)};
        p.vel   = {vrand::range(rng, -speed, speed),
                   vrand::range(rng, -speed, speed),
                   upHi > upLo ? vrand::range(rng, upLo, upHi) : vrand::range(rng, -speed, speed)};
    });
}
} // namespace detail

int bloodTally()
{
    return detail::bloodEmitters.allMade;
}

void publishBloodTally()
{
    const auto set = [](cvar_t& var, const int now)
    {
        if (var.value != static_cast<float>(now))
        {
            Cvar_SetValueQuick(&var, static_cast<float>(now));
        }
    };
    set(vr_blood_tally, detail::bloodEmitters.allMade);
    set(vr_blood_tally_drawn, detail::bloodEmitters.allDrawn);
}

// vr_blood_emitters [reset]: each emitter's blood particles since the last reset (Debug > Profiling; pcopt E).
void bloodEmitters_f()
{
    auto& t = detail::bloodEmitters;
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "reset"))
    {
        const int made = t.allMade, drawn = t.allDrawn;
        t          = detail::BloodEmitterTally{};
        t.allMade  = made;
        t.allDrawn = drawn;
        Con_Printf("blood emitters reset\n");
        return;
    }
    int all     = 0;
    int allNear = 0;
    for (int i = 0; i < static_cast<int>(detail::BloodFrom::Count); i++)
    {
        Con_Printf("blood emitter %-16s made %7d, within 48 units %6d\n", detail::bloodFromNames[i], t.made[i], t.near[i]);
        all += t.made[i];
        allNear += t.near[i];
    }
    Con_Printf("blood emitters: made %d, within 48 units %d (vr_blood_near %g, vr_blood_near_mult %g)\n",
               all,
               allNear,
               vr_blood_near.value,
               vr_blood_near_mult.value);
}

void bloodMist(const glm::vec3& org, const glm::vec3& dir, int count)
{
    const BloodTally tally{BloodFrom::Mist};               // (vr_blood_tally)
    if (const float keep = nearBloodKeep(org); keep < 1.f) // (close up: vr_blood_near)
    {
        count = static_cast<int>(static_cast<float>(count) * keep + 0.5f);
    }
    if (enabled() && count > 0)
    {
        lastMistTime = -1.0; // (asked for: never merged with the last)
        mist(org, dir, count);
    }
}

namespace
{
glm::vec4   lastBurstOrg{0.f}; // the last burst's place, its size (w) and its time (bloodMistBurst)
ClientStamp lastBurstTime;
} // namespace

void bloodMistBurst(const glm::vec3& org, const glm::vec3& dir, float intensity, bool radial)
{
    const BloodTally tally{BloodFrom::Mist};
    const float      haze = za::clamp(vr_gore_mist_haze.value, 0.f, 2.f);
    if (!enabled() || haze <= 0.f || vr_gore_mist.value <= 0.f || intensity <= 0.05f)
    {
        return;
    }
    // One blow's bursts in one place are one cloud (a body gibbed by a blast sends the blast's and the gib's): big
    // faint quads, each of them laid over the others for seconds.
    // (A small gib's little puff never stands for the big one after it.)
    const float scale = za::clamp(intensity, 0.35f, 2.2f);
    if (lastBurstTime.within(0.08) && glm::distance(org, glm::vec3{lastBurstOrg}) < 40.f && scale < lastBurstOrg.w * 1.5f)
    {
        return;
    }
    lastBurstTime.mark();
    lastBurstOrg   = glm::vec4{org, scale};
    const bool wet = water::bloodInLiquid(org);
    // A small gib's, a brain chunk's or a stump's (scale under 0.7) is as much smaller, and sooner gone; a blast's and
    // a gibbing's bigger and longer (vr_gore_mist_blast_size, vr_gore_mist_blast_life).
    const bool      small = scale < 0.7f;
    const float     puff  = small ? scale : za::sqrt(scale);
    const bool      blast = radial && !small;
    const float     size = za::max(0.2f, vr_gore_mist_size.value) * za::clamp(vr_gore_mist_haze_size.value, 0.2f, 4.f) *
                           (blast ? za::clamp(vr_gore_mist_blast_size.value, 0.2f, 4.f) : 1.f);
    const float     spreading = size * (small ? scale : 1.f);
    const float     lifeMult  = za::clamp(vr_gore_mist_haze_life.value, 0.1f, 4.f) *
                                (blast   ? za::clamp(vr_gore_mist_blast_life.value, 0.2f, 4.f)
                                 : small ? 0.6f
                                         : 1.f);
    const float     dropsMult = za::clamp(vr_gore_mist_haze_drops.value, 0.f, 4.f);
    const float     dark      = za::clamp(vr_gore_mist_dark.value, 0.f, 1.f);
    const float     shade     = shadeAt(org);
    const glm::vec3 coreC     = glm::vec3{0.255f, 0.011f, 0.008f} * (1.f - 0.65f * dark) * shade;
    const glm::vec3 hazeC     = glm::vec3{0.210f, 0.009f, 0.006f} * (1.f - 0.70f * dark) * shade;
    const float     len       = glm::length(dir);
    const glm::vec3 way       = len > 1e-3f ? dir / len : glm::vec3{0.f, 0.f, 1.f};

    // Layer 1: Punchy initial aerosol core that bursts outward then brakes hard in mid-air.
    const float coreCount = (radial ? 6.f : 4.f) * scale * za::min(haze, 1.5f);
    make(coreCount,
         [&](Particle& p, int)
    {
        p.cell            = CellBloodMist;
        const float alpha = za::clamp(0.22f * haze * vrand::range(rng, 0.75f, 1.15f), 0.f, 0.55f);
        p.color           = glm::vec4{coreC, alpha};
        p.type            = Custom;
        const float life  = vrand::range(rng, 2.2f, 3.6f) * lifeMult * (wet ? 1.6f : 1.f);
        p.fade            = -alpha / life;
        p.die             = cl.time + life;
        p.scale           = vrand::range(rng, 16.f, 28.f) * size * puff;
        p.grow            = vrand::range(rng, 18.f, 32.f) * spreading;
        p.drag            = wet ? 3.5f : 2.3f;
        p.spin            = vrand::range(rng, -0.55f, 0.55f);
        p.acc             = glm::vec3{0.f, 0.f, -5.f * p.drag};
        p.org             = org + inBox(6.f * scale);
        const glm::vec3 v = radial ? onSphere() * vrand::range(rng, 28.f, 76.f)
                                   : (way * vrand::range(rng, 40.f, 95.f) + onSphere() * vrand::range(rng, 18.f, 45.f));
        p.vel             = v * (wet ? 0.3f : 1.f);
    });

    // Layer 2: Wide lingering red blood haze that hangs and settles slowly (tunable via vr_gore_mist_haze).
    const float hazeCount = (radial ? 7.f : 5.f) * scale * za::min(haze, 1.5f);
    make(hazeCount,
         [&](Particle& p, int)
    {
        p.cell            = CellBloodMist;
        const float alpha = za::clamp(0.15f * haze * vrand::range(rng, 0.7f, 1.1f), 0.f, 0.42f);
        p.color           = glm::vec4{hazeC, alpha};
        p.type            = Custom;
        const float life  = vrand::range(rng, 3.8f, 5.8f) * lifeMult * (wet ? 1.5f : 1.f);
        p.fade            = -alpha / life;
        p.die             = cl.time + life;
        p.scale           = vrand::range(rng, 28.f, 46.f) * size * puff;
        p.grow            = vrand::range(rng, 14.f, 24.f) * spreading;
        p.drag            = wet ? 3.f : 1.5f;
        p.spin            = vrand::range(rng, -0.3f, 0.3f);
        p.acc             = glm::vec3{0.f, 0.f, -3.f * p.drag};
        p.org             = org + inBox(12.f * scale);
        const glm::vec3 v = radial ? onSphere() * vrand::range(rng, 14.f, 42.f)
                                   : (way * vrand::range(rng, 22.f, 54.f) + onSphere() * vrand::range(rng, 10.f, 28.f));
        p.vel             = v * (wet ? 0.3f : 1.f);
    });

    // Layer 3: Fine suspended micro-aerosol droplets catching the light inside the mist.
    if (!wet && dropsMult > 0.f)
    {
        const float dropCount = (radial ? 14.f : 10.f) * scale * dropsMult;
        make(dropCount,
             [&](Particle& p, int)
        {
            p.cell           = CellCircle;
            p.color          = glm::vec4{coreC * 1.15f, vrand::range(rng, 0.65f, 0.9f)};
            p.type           = Custom;
            const float life = vrand::range(rng, 0.7f, 1.6f);
            p.fade           = -p.color.a / life;
            p.die            = cl.time + life;
            p.scale          = vrand::range(rng, 0.14f, 0.28f);
            p.grow           = -0.05f;
            p.drag           = 2.6f;
            p.streak         = 0.008f;
            p.acc            = gravity(0.28f);
            p.org            = org + inBox(8.f * scale);
            p.vel = radial ? onSphere() * vrand::range(rng, 45.f, 145.f)
                           : (way * vrand::range(rng, 65.f, 165.f) + onSphere() * vrand::range(rng, 25.f, 70.f));
        });
    }
}

void bloodDrip(const glm::vec3& org, float fall, float floorZ, float size, const glm::vec3& color, float alpha)
{
    const BloodTally tally{BloodFrom::Drip}; // (vr_blood_tally)
    if (!vr_particles.value || !ensureAtlas() || !nearBloodMade(org))
    {
        return;
    }
    // The drop, and two fainter behind it: a short streak as it falls (they fall together).
    for (int i = 0; i < 3 && pool.size() < maxParticles; i++)
    {
        Particle p;
        p.cell  = CellCircle;
        p.color = glm::vec4{color, (i == 0 ? 0.95f : 0.55f - 0.2f * i) * alpha};
        p.scale = size * (1.f - 0.2f * i);
        p.type  = Static;
        p.acc   = gravity(1.f);
        p.org   = org + glm::vec3{0.f, 0.f, size * 1.6f * i};
        p.die   = cl.time + fall + 0.05;
        p.floor = floorZ + 0.3f;
        pool.pushBack(p);
    }
}

void bloodSpecks(const glm::vec3& org, const glm::vec3& normal, int count, const glm::vec3& color, float alpha)
{
    const BloodTally tally{BloodFrom::Specks}; // (vr_blood_tally)
    if (!vr_particles.value || !bloodAmountMade() || !ensureAtlas() || !nearBloodMade(org))
    {
        return;
    }
    for (int i = 0; i < count && pool.size() < maxParticles; i++)
    {
        Particle p;
        p.cell        = CellCircle;
        p.color       = glm::vec4{color, 0.85f * alpha};
        p.scale       = vrand::range(rng, 0.12f, 0.22f);
        p.type        = Static;
        p.acc         = gravity(1.f);
        p.org         = org + normal * 0.3f;
        const float a = rndAngle();
        p.vel         = glm::vec3{za::cos(a), za::sin(a), 0.f} * vrand::range(rng, 15.f, 35.f) +
                        normal * vrand::range(rng, 25.f, 50.f);
        p.die         = cl.time + vrand::range(rng, 0.15f, 0.3f);
        p.floor       = org.z - 0.5f;
        tuneBlood(p);
        pool.pushBack(p);
    }
}

void bloodDroplet(const glm::vec3& org, const glm::vec3& vel, float size, float life, const glm::vec3& color, float floorZ, bool wet)
{
    const BloodTally tally{BloodFrom::Droplet}; // (vr_blood_tally)
    if (!vr_particles.value || pool.size() >= maxParticles || !bloodAmountMade() || !ensureAtlas() || !nearBloodMade(org))
    {
        return;
    }
    Particle p;
    p.cell     = CellCircle;
    p.color    = glm::vec4{color, 0.9f};
    p.scale    = size;
    p.type     = Custom;
    p.fade     = -0.9f / za::max(life, 0.02f); // (gone as it dies)
    p.grow     = -0.4f * size / za::max(life, 0.02f);
    p.drag     = 0.6f;
    p.streak   = 0.012f;             // (drawn out a little along its flight)
    p.lighting = Lighting::Emissive; // (its colour lit already: the stream's, which it leaves)
    p.acc      = gravity(1.f);
    p.org      = org;
    p.vel      = vel;
    p.die      = cl.time + life;
    p.floor    = floorZ;
    tuneBlood(p);
    if (wet)
    {
        soak(p);
        p.floor = -1e9f;
    }
    pool.pushBack(p);
}

void chainsawSmoke(const glm::vec3& org, const glm::vec3& dir, int count)
{
    const float alpha = za::clamp(vr_chainsaw_smoke_alpha.value, 0.f, 1.f);
    if (!vr_particles.value || alpha <= 0.f || count <= 0 || !ensureAtlas())
    {
        return;
    }
    // A two-stroke's thin blue-grey wisp: small as it leaves, spreading, slowing and rising as it fades.
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell           = CellSmoke;
        const float g    = vrand::range(rng, 0.5f, 0.6f);
        p.color          = glm::vec4{g * 0.94f, g * 0.97f, g, alpha * vrand::range(rng, 0.75f, 1.15f)};
        const float life = vrand::range(rng, 1.6f, 2.4f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.3f, 0.45f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = vrand::range(rng, 1.2f, 2.f);
        p.drag           = 2.f;
        p.spin           = vrand::range(rng, -0.8f, 0.8f);
        p.acc            = gravity(-0.035f);
        p.org            = org + inBox(0.3f);
        p.vel            = dir * vrand::range(rng, 6.f, 12.f) + inBox(2.5f);
    });
}

void contactSparks(const glm::vec3& org, int count)
{
    if (!vr_particles.value || count <= 0 || !ensureAtlas())
    {
        return;
    }
    // An electric arc's spatter: tiny blue-white points, glowing, streaked by their speed, gone in a fraction of a second.
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell           = CellSpark;
        const float w    = vrand::range(rng, 0.8f, 1.f);
        p.color          = glm::vec4{w * vrand::range(rng, 0.7f, 0.9f), w * vrand::range(rng, 0.85f, 1.f), w, 1.f};
        const float life = vrand::range(rng, 0.12f, 0.4f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.2f, 0.4f);
        p.type           = Custom;
        p.fade           = -1.f / life;
        p.grow           = -0.3f;
        p.drag           = 1.5f;
        p.additive       = true;
        p.streak         = 0.025f;
        p.acc            = gravity(0.6f);
        p.org            = org + inBox(0.3f);
        p.vel = glm::vec3{vrand::range(rng, -70.f, 70.f), vrand::range(rng, -70.f, 70.f), vrand::range(rng, -20.f, 100.f)};
    });
}

void batterySmoke(const glm::vec3& org, int count)
{
    const float alpha = za::clamp(vr_reload_battery_smoke_alpha.value, 0.f, 1.f);
    if (!vr_particles.value || alpha <= 0.f || count <= 0 || !ensureAtlas())
    {
        return;
    }
    // Burnt insulation's thin acrid wisp: small as it leaves the contact, spreading and rising as it fades.
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell           = CellSmoke;
        const float g    = vrand::range(rng, 0.3f, 0.42f);
        p.color          = glm::vec4{g, g * 0.98f, g * 0.94f, alpha * vrand::range(rng, 0.7f, 1.1f)};
        const float life = vrand::range(rng, 1.4f, 2.2f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.2f, 0.35f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = vrand::range(rng, 1.f, 1.7f);
        p.drag           = 2.f;
        p.spin           = vrand::range(rng, -0.8f, 0.8f);
        p.acc            = gravity(-0.04f);
        p.org            = org + inBox(0.25f);
        p.vel            = inBox(1.5f) + glm::vec3{0.f, 0.f, vrand::range(rng, 4.f, 9.f)};
    });
}

void torchSmoke(const glm::vec3& org, const glm::vec3& drift, int count, float alpha)
{
    alpha = za::clamp(alpha, 0.f, 1.f);
    if (!vr_particles.value || alpha <= 0.f || count <= 0 || !ensureAtlas())
    {
        return;
    }
    // Pitch-black wisps off the flame's tips: small and dense as they leave, spreading, slowing and thinning as they rise.
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell           = CellSmoke;
        const float g    = vrand::range(rng, 0.16f, 0.26f);
        p.color          = glm::vec4{g * 1.05f, g, g * 0.95f, alpha * vrand::range(rng, 0.7f, 1.2f)};
        const float life = vrand::range(rng, 2.4f, 3.6f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 1.6f, 2.6f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = vrand::range(rng, 4.f, 6.5f);
        p.drag           = 1.4f;
        p.spin           = vrand::range(rng, -0.7f, 0.7f);
        p.acc            = gravity(-0.012f) + inBox(3.f);
        p.org            = org + inBox(1.2f);
        p.vel            = drift + glm::vec3{0.f, 0.f, vrand::range(rng, 10.f, 18.f)} + inBox(2.5f);
    });
}

void smoulderSmoke(const glm::vec3& org, const glm::vec3& out, int count, float alpha, float size, const float fire)
{
    alpha = za::clamp(alpha, 0.f, 1.f);
    if (!vr_particles.value || alpha <= 0.f || count <= 0 || !ensureAtlas())
    {
        return;
    }
    // Thin grey wisps off charred skin: small as they leave it, lifting off and rising, spreading and thinning (lighter
    // and fainter than a torch's pitch smoke).
    make(static_cast<float>(count),
         [&](Particle& p, int)
    {
        p.cell        = CellSmoke;
        const float g = vrand::range(rng, 0.48f, 0.62f);
        p.color       = glm::vec4{g * 1.03f, g, g * 0.96f, alpha * vrand::range(rng, 0.6f, 1.1f)};
        if (fire > 0.f)
        {
            p.lighting = Lighting::Emissive;
            p.color    = glm::vec4{glm::vec3{g} * glm::vec3{0.5f, 0.3f, 0.2f} * fire, p.color.a};
        }
        const float life = vrand::range(rng, 1.6f, 2.6f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 1.2f, 2.f) * size;
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = vrand::range(rng, 3.f, 4.5f) * size;
        p.drag           = 1.2f;
        p.spin           = vrand::range(rng, -0.6f, 0.6f);
        p.acc            = gravity(-0.01f) + inBox(2.5f);
        p.org            = org + out * 1.5f + inBox(0.6f);
        p.vel = out * vrand::range(rng, 2.f, 5.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 7.f, 13.f)} + inBox(2.f);
    });
}

void swimBubbles(const glm::vec3& org, const glm::vec3& vel, float count)
{
    if (!vr_particles.value || count <= 0.f || !ensureAtlas())
    {
        return;
    }
    // Air shaken off a stroking hand: small clear balls, thrown along with the hand, slowed by the water and rising,
    // wobbling, gone in a second or so.
    make(count,
         [&](Particle& p, int)
    {
        // (Added to the scene, as their glints are: lit as the water is, alpha blended, they were lost in its murk.)
        p.cell           = CellDrop;
        p.additive       = true;
        p.color          = glm::vec4{0.55f, 0.62f, 0.68f, vrand::range(rng, 0.5f, 0.8f)};
        const float life = vrand::range(rng, 0.7f, 1.4f);
        p.die            = cl.time + life;
        p.scale          = vrand::range(rng, 0.3f, 0.6f);
        p.type           = Custom;
        p.fade           = -p.color.a / life;
        p.grow           = 0.05f;
        p.drag           = 1.f;
        p.acc            = gravity(-0.06f) + inBox(6.f);
        p.org            = org + inBox(1.5f);
        p.vel = vel * vrand::range(rng, 0.85f, 1.05f) + inBox(4.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 3.f, 8.f)};
        p.waterOnly = true;
    });
}

void torchDrip(const glm::vec3& org, const glm::vec3& vel)
{
    if (!enabled())
    {
        return;
    }
    // Burning pitch: a hot drop falling off the head, dimming as it falls.
    make(1.f,
         [&](Particle& p, int)
    {
        p.cell     = CellSpark;
        p.additive = true;
        p.color    = glm::vec4{1.f, vrand::range(rng, 0.42f, 0.62f), vrand::range(rng, 0.1f, 0.2f), 1.f};
        p.die      = cl.time + vrand::range(rng, 0.6f, 1.1f);
        p.scale    = vrand::range(rng, 0.2f, 0.32f);
        p.type     = Custom;
        p.fade     = -0.9f;
        p.grow     = -0.12f;
        p.drag     = 0.3f;
        p.spin     = vrand::range(rng, -6.f, 6.f);
        p.acc      = gravity(1.f);
        p.org      = org + inBox(0.6f);
        p.vel      = vel + inBox(4.f);
    });
}
} // namespace qvr::particles
