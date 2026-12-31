// vr_particles.cpp -- see vr_particles.hpp. The presets and the per-type behaviours are the old
// engine's (r_part.cpp: R_RunParticle2Effect and friends, CL_RunParticles), with the same
// numbers; the drawing is camera-facing quads of 1.5 x scale units, turned by their angle about
// the view direction, as the old geometry shader built them.

#include "q_types.h"
#include "vr_ambient.hpp"
#include "vr_random.hpp"
#include "vr_geom.hpp"
#include "vr_hash.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_particles.hpp"
#include "vr_particle_events.hpp"
#include "vr_protocol.hpp"
#include "vr_amb_webs.hpp"
#include "vr_tracy.h"
#include "vr_units.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat4x4.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include "q_limits.h"
#include "sys.h"
#include "common.h"
#include "bspfile.h"
#include "zone.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "gl_texmgr.h"
#include "glquake.h"
#include "host.h"
#include "r_passes.h"
#include "Zancle/Concurrency/Atomic.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/Fmod.hpp"
#include "image.h"
#include "vr_engine_render.hpp"
#include "cvars/vr_cvars_adgun.hpp"
#include "cvars/vr_cvars_blood.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_e.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "cvars/vr_cvars_retrolight.hpp"
#include "cvars/vr_cvars_water.hpp"
#include "vr_gfx.hpp"
#include "vr_hue.hpp"
#include "vr_jobs.hpp"
#include "vr_lighting.hpp"
#include "vr_lines.hpp"
#include "vr_mem.hpp"
#include "vr_text3d.hpp"
#include "vr_amb_shafts.hpp"
#include "vr_flashlight.hpp"
#include "vr_weaponfx.hpp"
#include "vr_lootbeams.hpp"
#include "vr_hubmark.hpp"
#include "vr_muzzlewisps.hpp"
#include "vr_portals.hpp"
#include "vr_profile.hpp"
#include "vr_profile_systems.hpp"
#include "vr_retro.hpp"
#include "vr_stereo.hpp"
#include "vr_trace_client.hpp"
#include "vr_water.hpp"
#include "vr_weather.hpp"

#include "Zancle/Base/IntTypes.hpp"
#include "Zancle/Base/Limits.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Chrono/Clock.hpp"
#include "Zancle/Container/Bitset.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "tunables/vr_tunables_amb.hpp"
#include "Zancle/Math/Log.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "vr_particles_internal.hpp"
#include "vr_dynamite_fx.hpp"
#include "Zancle/Algorithm/Erase.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "vr_testkit.hpp"
#include "vr_client_metrics.hpp"
#include "vr_api_core.h"
#include "vr_api_proto.h"
#include "vr_api_client.h"
#include "vr_api_render.h"


namespace qvr::retrolight
{
[[nodiscard]] bool on(); // retro lighting (vr_retrolight.cpp)
} // namespace qvr::retrolight

namespace qvr::particles
{
using namespace detail;


NearLimits nearLimits()
{
    const float cm   = units::metresToUnits() * 0.01f;
    const float cull = za::max(0.f, vr_particle_near_cull.value) * cm;
    return {cull, za::max(cull, za::max(0.f, vr_particle_near_fade.value) * cm)};
}

Flicker flicker()
{
    if (vr_amb_ember_flicker.value == 0.f)
    {
        return {0.f, 0.f};
    }
    // The game's clock (cl.time: still while paused, the same in every view); wrapped where every wave turns whole.
    const double cycles = cl.time * za::max(0.0, static_cast<double>(vr_amb_ember_flicker_rate.value));
    return {static_cast<float>(cycles - 4096.0 * za::floor(cycles / 4096.0)),
            za::clamp(vr_amb_ember_flicker_depth.value, 0.f, 1.f)};
}

namespace detail
{

za::Vector<Particle> pool; // reserved to maxParticles at startup (init): it never reallocates in play
double               lastRun = -1.0;

za::FastNonCryptoRng rng{vrand::runSeed()}; // a new sequence every run (vr_particle_seed: a fixed one)

namespace
{

// A swirling flow at `o` (each axis between -1 and 1), changing over time (`phase`: a particle's own offset in it):
// each component a wave across the other two axes, so the flow neither gathers nor spreads (no divergence) but curls,
// about 55 units from one swirl to the next. Gunfire smoke (GunParticle::turb) rides it: turbulent, not random jitter.
[[nodiscard]] glm::vec3 swirl(const glm::vec3& o, float phase)
{
    const float     t = static_cast<float>(ZA_MATH_FMOD(cl.time, 2000.0)) * 4.f + phase;
    const glm::vec3 q = o * 0.115f;
    return {za::sin(q.y * 1.3f + q.z + t),
            za::sin(q.z * 1.1f + q.x * 0.9f + t * 1.17f),
            za::sin(q.x * 1.2f + q.y * 0.8f + t * 0.83f)};
}

} // namespace


// ---- Presets --------------------------------------------------------------------------------

// At most one short, faceted core per event. Bounded even during a chain reaction.
struct Core
{
    glm::vec3 at{};
    double    born{};
    float     scale{};
};
struct BlastCores
{
    za::Vector<Core> live;
    auto             members()
    {
        return mem::list(live);
    }
};
mem::Scratch<BlastCores> cores{"particle cores"};

void drawCores()
{
    if (cores.live.empty() || !vr_explosion_particles.value)
        return;
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    gfx::Vertex verts[16 * 10 * 9];
    za::SizeT   count = 0;
    for (const Core& c : cores.live)
    {
        const float t = static_cast<float>(lastRun - c.born) / .24f;
        if (!c.scale || t < 0.f || t >= 1.f)
            continue;
        const float r     = c.scale * (8.f + 27.f * t * (2.f - t));
        const float alpha = .52f * (1.f - t) * za::clamp((glm::distance(eye, c.at) - r) / 36.f, 0.f, 1.f);
        if (alpha <= 0.f)
            continue;
        // Break up the silhouette with staggered tongues. Keep the brightest part behind the sparks.
        const auto        centre = c.at + glm::vec3{0, 0, r * t * .4f};
        const gfx::Vertex hot{centre, {}, {1.f, .7f, .16f, alpha}};
        const gfx::Vertex base{centre - glm::vec3{0, 0, r * .66f}, {}, {1.f, .25f, .03f, 0.f}};
        glm::vec3         rim[10];
        for (int i = 0; i < 10; ++i)
        {
            const float a = i * .62831853f + t * .5f;
            rim[i]        = {za::cos(a), za::sin(a), i % 2 ? .13f : -.19f};
        }
        for (int i = 0; i < 10; ++i)
        {
            const auto&       d = rim[i];
            const auto&       e = rim[(i + 1) % 10];
            const glm::vec4   ember{1.f, i % 2 ? .29f : .13f, .02f, alpha * .29f};
            const gfx::Vertex a{centre + d * r * (i % 2 ? .65f : 1.f), {}, ember};
            const gfx::Vertex b{centre + e * r * (i % 2 ? 1.f : .65f), {}, ember};
            const float       h = .46f + .22f * ((i * 3) % 5) + t * .5f;
            const gfx::Vertex tip{centre + r * ((d + e) * (.18f + .13f * t) + glm::vec3{0, 0, h}), {}, {1.f, .18f, .02f, 0.f}};
            for (const auto& v : {base, b, a, hot, a, tip, hot, tip, b})
                verts[count++] = v;
        }
    }
    if (count)
        gfx::draw({verts, count}, gfx::sceneViewProjection(), {.blend = gfx::Blend::Additive});
}

void explosion(const glm::vec3& org)
{
    const double now   = cl.time;
    const float  power = dynamite::blastScale(org);
    glm::vec3    surface{};
    const bool   dry = underwaterExplosion(org, surface) <= 0;
    if (dry && vr_explosion_particles.value > 0.f)
    {
        if (cores.live.size() == 16)
            cores.live.erase(cores.live.begin());
        cores.live.pushBack(Core{org, now, power});
    }
    make(240,
         [&](Particle& p, int i)
    {
        p.cell = CellCircle;
        setColor(p, ramp1[0], 255);
        p.die   = now + 1.5;
        p.ramp  = static_cast<float>(rndi(0, 4));
        p.scale = vrand::range(rng, 0.6f, 1.2f);
        p.acc   = gravity(0.5f);
        p.type  = i & 1 ? Explode : Explode2;
        p.org   = org + glm::vec3{vrand::range(rng, -16, 16), vrand::range(rng, -16, 16), vrand::range(rng, -16, 16)};
        p.vel   = {vrand::range(rng, -256, 256), vrand::range(rng, -256, 256), vrand::range(rng, -256, 256)};
    });
    make(48,
         [&](Particle& p, int)
    {
        p.cell = CellSpark;
        setColor(p, ramp1[0], 255);
        p.die      = now + 1.5;
        p.scale    = vrand::range(rng, 1.9f, 2.9f) * 0.55f;
        p.acc      = gravity(0.5f);
        p.type     = Rock;
        p.spinBack = rndi(0, 2);
        p.org = org + glm::vec3{vrand::range(rng, -16, 16), vrand::range(rng, -16, 16), vrand::range(rng, -16, 16)};
        p.vel = {vrand::range(rng, -256, 256), vrand::range(rng, -256, 256), vrand::range(rng, -256, 256)};
    });
    // Spend some of the original sparks on short incandescent streaks, then a soft rolling rim.
    // The smoke stays low and spreads away from the sight line while the hot core fades.
    make(24,
         [&](Particle& p, int)
    {
        const auto dir   = glm::normalize(inBox(1.f) + glm::vec3{0.f, 0.f, 0.0001f});
        p.type           = Custom;
        p.cell           = CellSpark;
        p.org            = org + dir * 6.f;
        p.vel            = dir * vrand::range(rng, 185.f, 330.f);
        p.acc            = gravity(0.35f);
        p.drag           = 3.6f;
        p.streak         = 0.024f;
        p.scale          = vrand::range(rng, 0.45f, 0.95f);
        p.additive       = true;
        p.color          = {1.f, vrand::range(rng, 0.36f, 0.8f), 0.14f, 1.f};
        const float life = vrand::range(rng, 0.16f, 0.38f);
        p.fade           = -1.f / life;
        p.die            = now + life;
    });
    make(8,
         [&](Particle& p, int i)
    {
        const float     angle = i * 2.399963f + vrand::range(rng, -0.22f, 0.22f);
        const glm::vec3 dir{za::cos(angle), za::sin(angle), vrand::range(rng, -0.08f, 0.32f)};
        p.type           = Custom;
        p.cell           = CellSmoke;
        const float size = dry ? power : 1.f;
        p.org            = org + dir * (9.f * size);
        p.vel            = dir * vrand::range(rng, 95.f, 155.f) * size;
        p.drag           = 2.9f;
        p.scale          = 6.f;
        p.grow           = vrand::range(rng, 14.f, 22.f) * size;
        p.spin           = vrand::range(rng, -0.8f, 0.8f);
        p.color          = {0.59f, 0.51f, 0.43f, 0.f};
        p.ramp           = 0.13f;
        p.fade           = 1.15f;
        p.die            = now + vrand::range(rng, 1.3f, 2.1f);
        // Reuse alternate spokes for the slow settling cloud, keeping the sprite budget fixed.
        if (dry && (i & 1))
        {
            p.vel *= .52f;
            p.vel.z += 12.f;
            p.scale = 18.f * size;
            p.color = {.85f, .77f, .66f, .025f};
            p.fade  = 1.45f;
            p.ramp  = .24f;
            p.die += 1.8f * size;
        }
    });
    make(48,
         [&](Particle& p, int)
    {
        p.cell = CellRock;
        setColor(p, 167 + rndi(0, 8), 255);
        p.die      = now + 1.5;
        p.scale    = vrand::range(rng, 0.9f, 1.9f);
        p.acc      = gravity(0.5f);
        p.type     = Rock;
        p.spinBack = rndi(0, 2);
        p.org = org + glm::vec3{vrand::range(rng, -16, 16), vrand::range(rng, -16, 16), vrand::range(rng, -16, 16)};
        p.vel = {vrand::range(rng, -256, 256), vrand::range(rng, -256, 256), vrand::range(rng, -256, 256)};
    });
    make(za::clamp(vr_explosion_particles.value, 0.f, 16.f),
         [&](Particle& p, int)
    {
        p.cell = CellExplosion;
        // The fire texture is neutral: tint it as flame, rather than the sparks' sulphur-yellow palette entry.
        p.color    = glm::vec4{1.f, 0.48f, 0.12f, 1.f};
        p.die      = now + 1.5;
        p.scale    = vrand::range(rng, 0.5f, 2.1f) * 2.f;
        p.acc      = gravity(0.05f);
        p.type     = TxExplode;
        p.spinBack = rndi(0, 2);
        p.org = org + glm::vec3{vrand::range(rng, -11, 11), vrand::range(rng, -11, 11), vrand::range(rng, -11, 11)};
        p.vel = {vrand::range(rng, -8, 8), vrand::range(rng, -8, 8), vrand::range(rng, -8, 8)};
    },
         false); // Exact large-fireball count; the general particle multiplier controls the other particles.
    make(3,
         [&](Particle& p, int)
    {
        p.cell = CellSmoke;
        setColor(p, rndi(0, 8), 225);
        p.die   = cl.time + 3.5;
        p.scale = vrand::range(rng, 1.2f, 1.5f);
        p.type  = TxSmoke;
        p.acc   = gravity(-0.09f);
        p.org   = org + glm::vec3{rndi(-4, 4), rndi(-4, 4), rndi(-4, 4)};
        p.vel   = {vrand::range(rng, -24, 24), vrand::range(rng, -24, 24), vrand::range(rng, -24, 24)};
    });
}

void bulletPuff(const glm::vec3& org, const glm::vec3& dir, int color, int count)
{
    // Quake's black (a bullet, a nail): grey chips of the wall, not black ones.
    const auto debris = [color]() { return color < 8 ? rndi(6, 13) : (color & ~7) + rndi(0, 8); };
    make(count * 0.7f,
         [&](Particle& p, int)
    {
        p.cell = CellRock;
        setColor(p, debris(), 255);
        p.die      = cl.time + 0.7 * rndi(0, 5);
        p.scale    = vrand::range(rng, 0.5f, 0.9f);
        p.type     = Rock;
        p.spinBack = rndi(0, 2);
        p.acc      = gravity(0.26f);
        p.org      = org + glm::vec3{rndi(-4, 4), rndi(-4, 4), rndi(-4, 4)};
        p.vel      = (dir + 0.3f) *
                     glm::vec3{vrand::range(rng, -75, 75), vrand::range(rng, -75, 75), vrand::range(rng, -75, 75)};
    });
    make(1,
         [&](Particle& p, int)
    {
        p.cell = CellSmoke;
        setColor(p, rndi(0, 8), 45);
        p.die   = cl.time + 1.25 * rndi(0, 5);
        p.scale = vrand::range(rng, 0.3f, 0.5f);
        p.type  = TxSmoke;
        p.acc   = gravity(-0.09f);
        p.org   = org + glm::vec3{rndi(-2, 2), rndi(-2, 2), rndi(-2, 2)};
        p.vel   = {vrand::range(rng, -12, 12), vrand::range(rng, -12, 12), vrand::range(rng, -12, 12)};
    });
    make(count * 0.7f,
         [&](Particle& p, int)
    {
        p.cell = CellCircle;
        setColor(p, debris(), 255);
        p.die   = cl.time + 0.75 * rndi(0, 5);
        p.scale = vrand::range(rng, 0.05f, 0.3f);
        p.type  = Static;
        p.acc   = gravity(0.08f);
        p.org   = org + glm::vec3{rndi(-4, 4), rndi(-4, 4), rndi(-4, 4)};
        p.vel   = {vrand::range(rng, -24, 24),
                   vrand::range(rng, -24, 24),
                   vrand::range(rng, -24, 24) + vrand::range(rng, 10, 40)};
    });
    make(count * 0.4f,
         [&](Particle& p, int)
    {
        p.cell = CellSpark;
        setColor(p, 109 + rndi(0, 8), 255);
        p.die      = cl.time + 1.25 * rndi(0, 5);
        p.scale    = vrand::range(rng, 1.95f, 2.87f) * 0.35f;
        p.type     = Rock;
        p.spinBack = rndi(0, 2);
        p.acc      = gravity(1.f);
        p.org      = org + glm::vec3{rndi(-4, 4), rndi(-4, 4), rndi(-4, 4)};
        p.vel      = {vrand::range(rng, -48, 48), vrand::range(rng, -48, 48), vrand::range(rng, 60, 360)};
    });
}


// The particles made since `first` in the force grab's hue (vr_forcegrab_hue; by default the
// player's, vr_hue.hpp) and saturation (vr_forcegrab_saturation), each as bright as its palette
// colour was.
void inForceGrabHue(za::SizeT first)
{
    const glm::vec3 c = hue::color(vr_forcegrab_hue, vr_forcegrab_saturation, 0.75f, 1.f);
    for (za::SizeT i = first; i < pool.size(); i++)
    {
        Particle& p = pool[i];
        p.color     = glm::vec4{c * za::max(p.color.r, p.color.g, p.color.b), p.color.a};
    }
}

// ---- Simulation -----------------------------------------------------------------------------

// Where plinking drops went back into their liquid this run (their rings, made after it).
struct Plink
{
    float     x, y, surface, scale;
    glm::vec4 color;
    int       liquid;
};
za::Vector<Plink> plinks;

// The drops' rises (run, this thread): water::surfaceRise's cache of the liquid grid's crossings, this view's.
struct DropScratch
{
    water::RiseCache rises;
    auto             members()
    {
        return qvr::mem::list(rises);
    }
};
mem::Scratch<DropScratch> dropScratch{"particles"};

// The particles on the game's threads (simulate, fillInstances): each chunk writes only its own particles and instance
// records (fixed slots), anything shared (the liquids' rise cache, the rings, the compaction, the bounds) after it on this
// thread in the pool's order: the same results bit for bit whatever the threads (vr_particle_jobs_test). Split from
// splitParticles particles on (below it a split costs more than it saves: archive/ROUND24.md, "Particles on the thread pool").
jobs::Site          simSite{"particle sim"};
jobs::Site          instanceSite{"particle verts"};
constexpr za::SizeT particleChunk  = 2048;
constexpr za::SizeT splitParticles = 12288;
// The particle passes' split: as above, or (vr_particle_jobs_test) never, always in the usual chunks, or always in
// small ones (so that a few particles split too).
enum class Split
{
    Auto,
    Never,
    Always,
    AlwaysSmall
};
Split splitMode = Split::Auto;

[[nodiscard]] bool splitNow(za::SizeT count)
{
    return splitMode == Split::Always || splitMode == Split::AlwaysSmall ||
           (splitMode == Split::Auto && count >= splitParticles && vr_particle_threads.value != 0.f);
}
[[nodiscard]] za::SizeT chunkNow()
{
    return splitMode == Split::AlwaysSmall ? 64 : particleChunk;
}

void simulate(float dt)
{
    const float time2 = dt * 10.f;
    const float time3 = dt * 15.f;
    const float dvel  = 4.f * dt;
    const auto  fade  = [dt](Particle& p, float perSecond255) { p.color.a += perSecond255 / 255.f * dt; };
    const auto  spin  = [dt](Particle& p, float rate) { p.angle += rate * dt * (p.spinBack ? -1.f : 1.f); };

    jobs::parallelFor(simSite,
                      pool.size(),
                      chunkNow(),
                      [&](za::SizeT begin, za::SizeT end)
    {
        for (za::SizeT i = begin; i < end; i++)
        {
            Particle& p = pool[i];
            p.vel += p.acc * dt;
            p.org += p.vel * dt;

            switch (p.type)
            {
                case Explode:
                    p.ramp += time2;
                    if (p.ramp >= 8.f)
                    {
                        p.die = -1.0;
                    }
                    else
                    {
                        p.color = glm::vec4{paletteColor(ramp1[static_cast<int>(p.ramp)]), p.color.a};
                    }
                    p.vel += p.vel * dvel;
                    break;
                case Explode2:
                    p.ramp += time3;
                    if (p.ramp >= 8.f)
                    {
                        p.die = -1.0;
                    }
                    else
                    {
                        p.color = glm::vec4{paletteColor(ramp2[static_cast<int>(p.ramp)]), p.color.a};
                    }
                    p.vel -= p.vel * dt;
                    break;
                case Blob:
                    p.vel += p.vel * dvel;
                    break;
                case TxExplode:
                    fade(p, -345.f);
                    p.scale += 135.f * dt;
                    spin(p, 0.75f);
                    break;
                case TxSmoke:
                    fade(p, -70.f);
                    p.scale += 47.f * dt;
                    break;
                case TxBigSmoke:
                    fade(p, -35.f);
                    p.scale += 37.f * dt;
                    break;
                case Lightning:
                    fade(p, -84.f);
                    p.scale -= 32.f * dt;
                    break;
                case Rock:
                    spin(p, 25.f);
                    break;
                case GunSmoke:
                    fade(p, -110.f);
                    p.scale += 69.f * dt;
                    p.org.z += 18.f * dt;
                    break;
                case GunPickup:
                    fade(p, -80.f);
                    p.scale -= 0.1f * dt;
                    break;
                case Drip:
                    fade(p, -170.f);
                    break;
                case Custom:
                    // Fading in first (`ramp` seconds of it left: the shore's spray, as `fade` rises to its peak), then
                    // out to nothing by its end.
                    if (p.ramp > 0.f)
                    {
                        p.ramp -= dt;
                        if (p.ramp <= 0.f)
                        {
                            p.color.a += p.fade * (dt + p.ramp);
                            p.fade = -p.color.a / za::max(static_cast<float>(p.die - cl.time), 0.05f);
                            p.ramp = 0.f;
                        }
                    }
                    p.color.a += p.fade * dt;
                    p.scale += p.grow * dt;
                    if (p.turb > 0)
                    {
                        const float phase = static_cast<float>(ZA_MATH_FMOD(p.die * 7.31, 6.2831853));
                        p.vel += swirl(p.org, phase) * (2.f * static_cast<float>(p.turb) * dt);
                    }
                    p.vel *= za::max(0.f, 1.f - p.drag * dt);
                    p.angle += p.spin * dt;
                    break;
                default:
                    break;
            }
        }
    },
                      splitNow(pool.size()));

    // In the pool's order on this thread: the liquids' rise (water::surfaceRise fills a cache as it goes), the rings,
    // and the dead ones taken out.
    const glm::vec3 eye  = portals::cameraOrigin(); // (a gate's view is drawn first: its camera's)
    za::SizeT       kept = 0;
    for (za::SizeT i = 0; i < pool.size(); i++)
    {
        Particle& p = pool[i];
        if (p.liquid || p.plink)
        {
            // A drop falling to its liquid: the surface where it is, raised or sunk by the waves and ripples (close to it).
            if (p.liquid && !p.flat && p.vel.z < 0.f && p.org.z < p.floor + 48.f)
            {
                p.rise = water::surfaceRise({p.org.x, p.org.y, p.floor + 0.5f}, p.liquid, eye, dropScratch.rises);
            }
            // A drop going back into its liquid: a little ring where it went in (added after the loop).
            if (p.plink && p.org.z < p.floor + p.rise && p.vel.z < 0.f && p.die >= cl.time && plinks.size() < 48)
            {
                plinks.pushBack({p.org.x, p.org.y, p.floor + 0.5f, p.scale, p.color, p.liquid});
            }
        }
        if (p.waterOnly && !worldtrace::isLiquid(worldtrace::clientLiquidContents(p.org)))
        {
            continue;
        }
        if (p.die < cl.time || p.color.a <= 0.f || p.scale <= 0.f || (p.org.z < p.floor + p.rise && p.vel.z < 0.f))
        {
            continue;
        }
        if (kept != i)
        {
            pool[kept] = p;
        }
        kept++;
    }
    pool.resize(kept);

    for (const Plink& k : plinks)
    {
        if (pool.size() >= maxParticles)
        {
            break;
        }
        Particle p;
        p.cell   = CellRing;
        p.flat   = true;
        p.angle  = rndAngle();
        p.color  = glm::vec4{glm::vec3{k.color}, 0.2f};
        p.die    = cl.time + 0.5;
        p.scale  = 0.5f + 0.6f * k.scale;
        p.type   = Custom;
        p.fade   = -0.2f / 0.5f;
        p.grow   = 14.f / 0.525f; // its crest (at 0.525 of the scale) spreading at 14 units/s
        p.org    = {k.x, k.y, k.surface + 0.35f};
        p.floor  = k.surface;
        p.liquid = k.liquid;
        pool.pushBack(p);
    }
    plinks.clear();
}

void run()
{
    if (cl.time == lastRun)
    {
        return;
    }
    const float dt = lastRun < 0.0 ? 0.f : static_cast<float>(CLAMP(0.0, cl.time - lastRun, 0.1));
    lastRun        = cl.time;
    za::vectorEraseIf(cores.live, [](const Core& c) { return lastRun < c.born || lastRun >= c.born + .24; });
    if (dt > 0.f)
    {
        simulate(dt);
    }
}

// ---- Drawing --------------------------------------------------------------------------------

gfx::Texture       atlas       = 0;
bool               atlasFailed = false;
gfx::ParticleCells cellUv{};
bool               cellTrim[CellCount]{};

static_assert(CellCount <= 16); // ParticleCells and the low four bits of ParticleInstance::flags
void setCellSoftness();

constexpr int cellSize     = 132; // 128 plus a border
constexpr int atlasColumns = 4;
constexpr int atlasRows    = 4;
static_assert(CellCount <= atlasColumns * atlasRows, "the atlas has no room for another cell: add a row");

// A soft disc as the old engine's generated circle (sharpness 8): a quarter of the quad across,
// which is how big the old off-centre disc was.
[[nodiscard]] za::Vector<za::U8> buildDisc(int size)
{
    constexpr float    sharpness = 8.f;
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 255);
    const float        c = (size - 1) * 0.5f;
    const float        k = 16.f / (size * 0.25f); // the old 16-texel radius, over a quarter of the size
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx                                      = (x - c) * k;
            const float dy                                      = (y - c) * k;
            const float r                                       = za::min(255.f, dx * dx + dy * dy);
            dst[static_cast<za::SizeT>((y * size + x) * 4 + 3)] = static_cast<za::U8>(
                za::min(255.f, sharpness * (255.f - r)));
        }
    }
    return dst;
}

// A soft glow: white, its alpha falling off as a Gaussian to nothing at the edge.
[[nodiscard]] za::Vector<za::U8> buildGlow(int size)
{
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 255);
    const float        c = (size - 1) * 0.5f;
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx = (x - c) / c, dy = (y - c) / c;
            const float r2 = dx * dx + dy * dy;
            const float a  = za::max(0.f, za::exp(-r2 * 4.5f) - za::exp(-4.5f)) / (1.f - za::exp(-4.5f));
            dst[static_cast<za::SizeT>((y * size + x) * 4 + 3)] = static_cast<za::U8>(a * 255.f + 0.5f);
        }
    }
    return dst;
}

// A ripple: a soft white ring (a Gaussian band at 70% of the radius), fainter inside than out, as
// a wave's front is the steep side; broken a little along its length (foam on the crest), and a faint second crest
// inside it.
[[nodiscard]] za::Vector<za::U8> buildRing(int size)
{
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 255);
    const float        c = (size - 1) * 0.5f;
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx = (x - c) / c, dy = (y - c) / c;
            const float r      = za::sqrt(dx * dx + dy * dy);
            const float t      = za::atan2(dy, dx);
            const float band   = (r - 0.7f) / (r < 0.7f ? 0.1f : 0.05f);
            const float inner  = (r - 0.5f) / 0.05f;
            const float broken = 0.72f + 0.16f * za::sin(7.f * t + 1.3f) + 0.12f * za::sin(17.f * t + 0.4f);
            const float a = r >= 0.98f ? 0.f
                                       : za::min(1.f, za::exp(-band * band) * broken + 0.18f * za::exp(-inner * inner));
            dst[static_cast<za::SizeT>((y * size + x) * 4 + 3)] = static_cast<za::U8>(a * 255.f + 0.5f);
        }
    }
    return dst;
}

// A drop of liquid, filling the cell (it is drawn stretched along its motion: a streak): see-through in the middle,
// its rim brighter and more opaque (the light bent round its edge), a glint up on one side, a faint halo round it.
[[nodiscard]] za::Vector<za::U8> buildDrop(int size)
{
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 0);
    const float        c = (size - 1) * 0.5f;
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx = (x - c) / c, dy = (y - c) / c;
            const float rn   = za::sqrt(dx * dx + dy * dy) / 0.78f; // 1: the drop's edge
            const float body = za::clamp((1.f - rn) / 0.2f, 0.f, 1.f);
            const float gx = dx + 0.3f, gy = dy + 0.3f;
            const float glint = za::exp(-(gx * gx + gy * gy) / (0.2f * 0.2f));
            const float halo  = rn > 1.f ? 0.22f * za::exp(-((rn - 1.f) / 0.12f) * ((rn - 1.f) / 0.12f)) : 0.f;
            const float a     = za::min(1.f, za::max(body * (0.72f + 0.28f * rn * rn * rn), glint) + halo);
            const float v     = za::min(1.f, 0.7f + 0.25f * rn * rn + 0.6f * glint);
            za::U8*     px    = &dst[static_cast<za::SizeT>((y * size + x) * 4)];
            px[0] = px[1] = px[2] = static_cast<za::U8>(v * 255.f + 0.5f);
            px[3]                 = static_cast<za::U8>(a * 255.f + 0.5f);
        }
    }
    return dst;
}

// A fixed pseudo-random sequence for the generated cells (the same atlas every run).
struct CellRandom
{
    za::U32 state;
    float   next()
    {
        return vrand::lcg01(state);
    }
};

// Spray: a cloud of fine droplets, thicker in the middle, in a faint haze.
[[nodiscard]] za::Vector<za::U8> buildSpray(int size)
{
    za::Vector<float> alpha(static_cast<za::SizeT>(size * size), 0.f);
    const float       c = (size - 1) * 0.5f;
    CellRandom        rand{0x5eed1u};
    for (int i = 0; i < 220; i++)
    {
        // Gaussian (Box-Muller), kept inside the cell.
        const float u = za::max(rand.next(), 1e-4f), t = rand.next() * 6.2831853f;
        const float r  = za::min(za::sqrt(-2.f * za::log(u)) * 0.33f, 0.88f);
        const float px = c + za::cos(t) * r * c, py = c + za::sin(t) * r * c;
        const float radius   = (0.7f + 1.6f * rand.next() * rand.next()) * size / 128.f;
        const float strength = 0.55f + 0.45f * rand.next();
        for (int y = za::max(0, static_cast<int>(py - radius - 2.f));
             y <= za::min(size - 1, static_cast<int>(py + radius + 2.f));
             y++)
        {
            for (int x = za::max(0, static_cast<int>(px - radius - 2.f));
                 x <= za::min(size - 1, static_cast<int>(px + radius + 2.f));
                 x++)
            {
                const float d    = za::sqrt((x - px) * (x - px) + (y - py) * (y - py));
                const float a    = strength * za::clamp(radius + 0.7f - d, 0.f, 1.f);
                float&      dstA = alpha[static_cast<za::SizeT>(y * size + x)];
                dstA             = za::max(dstA, a);
            }
        }
    }
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 255);
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx = (x - c) / c, dy = (y - c) / c;
            const float r2   = dx * dx + dy * dy;
            const float haze = 0.3f * za::max(0.f, za::exp(-r2 * 3.5f) - za::exp(-3.5f));
            const float a = za::min(1.f, alpha[static_cast<za::SizeT>(y * size + x)] + haze) * (r2 >= 1.f ? 0.f : 1.f);
            dst[static_cast<za::SizeT>((y * size + x) * 4 + 3)] = static_cast<za::U8>(a * 255.f + 0.5f);
        }
    }
    return dst;
}

// Foam: a patch of bubbles (their rims bright, a thin film between them), its edge ragged and soft.
[[nodiscard]] za::Vector<za::U8> buildFoam(int size)
{
    struct Bubble
    {
        float x, y, r;
    };
    za::Vector<Bubble> bubbles;
    const float        c = (size - 1) * 0.5f;
    CellRandom         rand{0xf0a3u};
    for (int i = 0; i < 90; i++)
    {
        const float r = za::sqrt(rand.next()) * 0.85f, t = rand.next() * 6.2831853f;
        bubbles.pushBack(
            {c + za::cos(t) * r * c, c + za::sin(t) * r * c, (2.f + 6.f * rand.next() * rand.next()) * size / 128.f});
    }
    za::Vector<za::U8> dst(static_cast<za::SizeT>(size * size * 4), 255);
    for (int y = 0; y < size; y++)
    {
        for (int x = 0; x < size; x++)
        {
            const float dx = (x - c) / c, dy = (y - c) / c;
            const float r     = za::sqrt(dx * dx + dy * dy);
            const float t     = za::atan2(dy, dx);
            const float edge  = r + 0.05f * za::sin(3.f * t + 0.7f) + 0.04f * za::sin(7.f * t + 2.1f) +
                                0.03f * za::sin(13.f * t + 4.f);
            const float patch = za::clamp((0.92f - edge) / 0.45f, 0.f, 1.f);
            float       b     = 0.14f; // the film
            for (const Bubble& bu : bubbles)
            {
                const float d   = za::sqrt((x - bu.x) * (x - bu.x) + (y - bu.y) * (y - bu.y));
                const float rim = (d - bu.r) / (0.9f * size / 128.f);
                b               = za::max(b, d < bu.r ? 0.12f + 0.7f * za::exp(-rim * rim) : za::exp(-rim * rim));
            }
            dst[static_cast<za::SizeT>((y * size + x) * 4 + 3)] = static_cast<za::U8>(za::min(1.f, b * patch) * 255.f + 0.5f);
        }
    }
    return dst;
}

bool ensureAtlas()
{
    if (atlas || atlasFailed)
    {
        return atlas != 0;
    }

    const int          width  = cellSize * atlasColumns;
    const int          height = cellSize * atlasRows;
    za::Vector<za::U8> pixels(static_cast<za::SizeT>(width * height * 4), 0);

    const auto put = [&](Cell cell, const za::U8* rgba, int w, int h)
    {
        const int cx = (cell % atlasColumns) * cellSize + 2;
        const int cy = (cell / atlasColumns) * cellSize + 2;
        for (int y = 0; y < h; y++)
        {
            ZA_MEMCPY(&pixels[static_cast<za::SizeT>(((cy + y) * width + cx) * 4)],
                      rgba + static_cast<za::SizeT>(y * w * 4),
                      static_cast<za::SizeT>(w * 4));
        }
        // Half a texel in, so that filtering stays inside the image.
        cellUv.entries[cell].uv = {(cx + 0.5f) / width, (cy + 0.5f) / height, (cx + w - 0.5f) / width, (cy + h - 0.5f) / height};
    };

    put(CellCircle, buildDisc(64).data(), 64, 64);
    put(CellGlow, buildGlow(64).data(), 64, 64);
    put(CellRing, buildRing(96).data(), 96, 96);
    put(CellDrop, buildDrop(48).data(), 48, 48);
    put(CellSpray, buildSpray(128).data(), 128, 128);
    put(CellFoam, buildFoam(128).data(), 128, 128);
    // Procedural organic blood spurt cluster (replaces the old circular dark-center/light-edge particle_blood.tga):
    // crisp irregular liquid droplets & splash tendrils with clean white/glossy luminance so vertex blood colors tint cleanly.
    {
        constexpr int      n = 128;
        za::Vector<za::U8> dst(static_cast<za::SizeT>(n * n * 4), 0);
        struct DropBlob
        {
            float cx, cy, rx, ry, rot;
        };
        constexpr DropBlob blobs[] = {
            {0.02f, 0.00f, 0.24f, 0.16f, 0.25f},
            {-0.26f, 0.12f, 0.16f, 0.10f, -0.45f},
            {0.28f, -0.10f, 0.17f, 0.09f, 0.65f},
            {-0.14f, -0.26f, 0.14f, 0.08f, 1.15f},
            {0.16f, 0.26f, 0.13f, 0.07f, -0.85f},
            {0.46f, 0.08f, 0.10f, 0.045f, 0.20f},
            {-0.48f, -0.06f, 0.11f, 0.05f, -0.2f},
            {0.06f, -0.48f, 0.08f, 0.045f, 1.45f},
            {-0.30f, 0.40f, 0.07f, 0.045f, -0.6f},
            {0.38f, 0.34f, 0.06f, 0.04f, 0.7f},
            {-0.56f, 0.24f, 0.055f, 0.035f, -0.3f},
            {0.54f, -0.30f, 0.055f, 0.035f, 0.5f},
            {-0.18f, 0.54f, 0.05f, 0.035f, 0.9f},
            {0.26f, -0.52f, 0.05f, 0.035f, -1.1f},
        };
        for (int y = 0; y < n; y++)
        {
            for (int x = 0; x < n; x++)
            {
                const float px = (static_cast<float>(x) + 0.5f) / static_cast<float>(n) * 2.f - 1.f;
                const float py = (static_cast<float>(y) + 0.5f) / static_cast<float>(n) * 2.f - 1.f;
                float       d  = 10.f;
                for (const DropBlob& b : blobs)
                {
                    const float c  = za::cos(b.rot);
                    const float s  = za::sin(b.rot);
                    const float dx = px - b.cx;
                    const float dy = py - b.cy;
                    const float lx = (dx * c + dy * s) / b.rx;
                    const float ly = (-dx * s + dy * c) / b.ry;
                    const float bd = (za::sqrt(lx * lx + ly * ly) - 1.f) * za::min(b.rx, b.ry);
                    d              = za::min(d, bd);
                }
                // Crisp liquid alpha with subtle internal highlight (no dark center / bright halo!).
                const float a = za::clamp((0.015f - d) / 0.032f, 0.f, 1.f);
                if (a > 0.f)
                {
                    const float thick = za::clamp(-d / 0.14f, 0.f, 1.f);
                    const float lum   = 0.82f + 0.18f * thick;
                    const auto  v     = static_cast<za::U8>(za::clamp(lum * 255.f, 0.f, 255.f));
                    const auto  i     = static_cast<za::SizeT>((y * n + x) * 4);
                    dst[i + 0]        = v;
                    dst[i + 1]        = v;
                    dst[i + 2]        = v;
                    dst[i + 3]        = static_cast<za::U8>(za::clamp(a * 255.f, 0.f, 255.f));
                }
            }
        }
        put(CellBlood, dst.data(), n, n);
    }

    struct File
    {
        Cell        cell;
        const char* name;
    };
    constexpr File files[] = {{CellExplosion, "textures/particle_explosion"},
                              {CellSmoke, "textures/particle_smoke"},
                              // clang-format off
        {CellBloodMist, "textures/particle_blood_mist"},
        {CellLightning, "textures/particle_lightning"}, {CellSpark, "textures/particle_spark"},
        {CellRock, "textures/particle_rock"}, {CellGunSmoke, "textures/particle_gun_smoke"},
        {CellFire, "textures/particle_fire"}};
    // clang-format on
    for (const File& f : files)
    {
        const int      mark = Hunk_LowMark();
        int            w = 0, h = 0;
        enum srcformat fmt;
        const byte*    data = Image_LoadImage(f.name, &w, &h, &fmt);
        if (!data || w > cellSize - 4 || h > cellSize - 4)
        {
            Hunk_FreeToLowMark(mark);
            Con_Warning("VR: particle texture %s missing or too big; using Quake's particles\n", f.name);
            atlasFailed = true;
            return false;
        }
        put(f.cell, data, w, h);
        Hunk_FreeToLowMark(mark);
    }

    // Premultiplied (drawn with the premultiplied blend: glows, alpha 0, add) and mipmapped.
    for (za::SizeT i = 0; i < pixels.size(); i += 4)
    {
        for (za::SizeT c = 0; c < 3; c++)
        {
            pixels[i + c] = static_cast<za::U8>((pixels[i + c] * pixels[i + 3] + 127) / 255);
        }
    }
    // Include nearby cells: retro sampling can reach outside this image. No alpha threshold:
    // even the faintest authored wisp contributes to the bounds. The shader only trims
    // level 0..2 reads whose entire sampling footprint stays within this guard.
    glm::vec4 support[CellCount];
    for (int cell = 0; cell < CellCount; cell++)
    {
        const glm::vec4 uv = cellUv.entries[cell].uv;
        glm::vec2       lo{1.f}, hi{0.f};
        const int       x0 = za::max(0, static_cast<int>(uv.x * width - 16.f));
        const int       y0 = za::max(0, static_cast<int>(uv.y * height - 16.f));
        const int       x1 = za::min(width - 1, static_cast<int>(uv.z * width + 16.f));
        const int       y1 = za::min(height - 1, static_cast<int>(uv.w * height + 16.f));
        for (int y = y0; y <= y1; y++)
        {
            for (int x = x0; x <= x1; x++)
            {
                const auto i = static_cast<za::SizeT>((y * width + x) * 4);
                if (pixels[i] || pixels[i + 1] || pixels[i + 2] || pixels[i + 3])
                {
                    const glm::vec2 center{(x + 0.5f) / width, (y + 0.5f) / height};
                    lo = glm::min(lo, center);
                    hi = glm::max(hi, center);
                }
            }
        }
        support[cell] = glm::vec4{lo, hi};
        // Reject marginal savings before selecting a larger shader. Even with the
        // maximum accepted footprint, a candidate must remove at least 10% of area.
        const glm::vec2 margin{15.f / width, 15.f / height};
        const glm::vec2 size = glm::max(glm::vec2{0.f},
                                        glm::min(glm::vec2{uv.z, uv.w}, hi + margin) -
                                            glm::max(glm::vec2{uv.x, uv.y}, lo - margin));
        cellTrim[cell]       = size.x * size.y < 0.9f * (uv.z - uv.x) * (uv.w - uv.y);
    }
    setCellSoftness();
    gfx::particleSupportBounds({support, CellCount}, width, height);
    atlas       = gfx::createTexture(width, height, pixels.data(), true, "particle atlas");
    atlasFailed = atlas == 0;
    return atlas != 0;
}


} // namespace detail

bool spawn(const glm::vec3& org, const glm::vec3& dir, Preset preset, int count)
{
    QVR_PROFILE("particle spawn");
    // The splash's ripples on the liquid (vr_water_ripples, vr_water.cpp), with Quake VR's particles or without.
    glm::vec3 surface{0.f};
    int       under = 0;
    if (preset == Preset::Splash)
    {
        if (VR_NoLiquidEffects(cl.worldmodel, &org.x))
        {
            return true;
        }
        water::addRipple(org, static_cast<float>(count));
    }
    else if (preset == Preset::Explosion && (under = underwaterExplosion(org, surface)) > 0)
    {
        water::addRipple(surface, static_cast<float>(under));
    }
    else if (preset == Preset::Blood || preset == Preset::BloodTrail)
    {
        // Blood in a liquid, or falling onto one: a cloud on its surface (vr_water_blood), with the particles or without.
        (void)water::addBlood(org,
                              preset == Preset::Blood ? za::clamp(static_cast<float>(count) / 20.f, 0.15f, 1.f)
                                                      : za::min(0.1f * static_cast<float>(count), 0.3f));
    }

    int mistCount = count; // the hit's own size, for its clouds of mist (vr_blood_amount is its drops')
    if (preset == Preset::Blood || preset == Preset::BloodTrail)
    {
        // Hit Blood (vr_blood_amount): fewer drops, or none (the gore preset Off): Quake's dots too.
        const float mult = za::max(0.f, vr_blood_amount.value);
        if (mult <= 0.f)
        {
            return true;
        }
        count = za::max(1, static_cast<int>(static_cast<float>(count) * mult + 0.5f));
        // Close up (vr_blood_near, the Standalone preset's gore cap): fewer, down to vr_blood_near_mult at the eye,
        // where each drop and cloud covers much of the view (the GPU's fill); a share of one made by chance, so a gib's
        // trail of single drops thins out too. (The streams' droplets, drips and specks: nearBloodMade, each.)
        if (const float keep = nearBloodKeep(org); keep < 1.f)
        {
            const float want  = static_cast<float>(count) * keep;
            const int   whole = static_cast<int>(want);
            mistCount         = za::max(1, static_cast<int>(static_cast<float>(mistCount) * keep + 0.5f));
            count             = whole + (vrand::range(rng, 0.f, 1.f) < want - static_cast<float>(whole) ? 1 : 0);
            if (count <= 0)
            {
                return true;
            }
        }
    }

    if (!vr_particles.value || !ensureAtlas())
    {
        return false;
    }

    switch (preset)
    {
        case Preset::BulletPuff:
            bulletPuff(org, dir, 0, count);
            break;
        case Preset::Blood:
            blood(org, dir, count, mistCount);
            break;
        case Preset::Explosion:
            explosion(org);
            if (under > 0)
            {
                splash(surface, glm::vec3{0.f, 0.f, -1.f}, under);
            }
            break;
        case Preset::Lightning:
            lightning(org, count);
            break;
        case Preset::Smoke:
            smoke(org, count, false);
            break;
        case Preset::Sparks:
            sparks(org, count, 102, 112, 0.45f, 0.0);
            break;
        case Preset::GunSmoke:
            gunSmoke(org, count);
            break;
        case Preset::Teleport:
            sparks(org, count, 208, 220, 0.65f, 0.6);
            break;
        // Subtle and slow: faint, small, drifting up.
        case Preset::GunPickup:
            sparkles(org, count, 12, 16, 70, 120, 1.6, 0.22f, -0.03f, 6.f, 2.f, 1.f, 6.f);
            break;
        case Preset::GunForceGrab: // QVR r18: in the player's hue
        {
            const za::SizeT first = pool.size();
            sparkles(org, count, 106, 111, 90, 140, 1.2, 0.25f, -0.04f, 5.f, 3.f, 1.f, 8.f);
            inForceGrabHue(first);
            break;
        }
        case Preset::LavaSpike:
            sparkles(org, count, 247, 254, 180, 225, 0.5, 0.17f, 0.17f, 0.3f, 2.f, 0.f, 0.f);
            break;
        case Preset::BigSmoke:
            smoke(org, count, true);
            break;
        case Preset::ForceGrabTrail: // QVR r18: in the player's hue
        {
            const za::SizeT first = pool.size();
            sparkles(org, count, 208, 214, 170, 230, 0.4, 0.28f, 0.f, 1.5f, 4.f, -2.f, 2.f);
            inForceGrabHue(first);
            break;
        }
        case Preset::BloodTrail:
            bloodTrail(org, dir, count);
            break;
        case Preset::Splash:
            splash(org, dir, count);
            break;
        case Preset::WoodDust:
            woodDust(org, dir, count);
            break;
        case Preset::GlassShards:
            glassShards(org, dir, count);
            break;
        case Preset::ChainsawSmoke:
            chainsawSmoke(org, glm::length(dir) > 0.01f ? glm::normalize(dir) : dir, count);
            break;
        case Preset::ContactSparks:
            contactSparks(org, count);
            break;
        case Preset::BatterySmoke:
            batterySmoke(org, count);
            break;
        case Preset::AdFlame:
            adStreamFire(org, dir, count, false);
            break;
        case Preset::AdPoison:
            adStreamFire(org, dir, count, true);
            break;
        case Preset::PoisonPuff:
            poisonPuff(org, dir, count);
            break;
        case Preset::ElectricSparks:
            electricSparks(org, dir, count);
            break;
        case Preset::AdFlameHit: // a flame spent on a wall: a tongue or two licking up off it (its scorch: vr_decals.cpp)
        {
            const glm::vec3 back = glm::dot(dir, dir) > 1e-4f ? -glm::normalize(dir) : glm::vec3{0.f, 0.f, 1.f};
            adStreamFire(org + back * 3.f, back * 0.15f + glm::vec3{0.f, 0.f, 0.35f}, count, false);
            break;
        }
        case Preset::Steam:
            steam(org, count);
            break;
        case Preset::TankFire:
            tankFire(org, dir, count);
            break;
        case Preset::TankSmoke:
            tankSmoke(org, dir, count);
            break;
        case Preset::TankCloud:
            tankCloud(org, dir, count);
            break;
        case Preset::WallDust: // (walljumpdust; `count` the motes: walljump::dustMessage unpacks the message's)
            wallDust(org, glm::length(dir) > 0.01f ? glm::normalize(dir) : glm::vec3{0.f, 0.f, 1.f}, count);
            break;
        default:
            blood(org, dir, count, count);
            break;
    }
    return true;
}

namespace
{
void legacyBurst(vec3_t org, vec3_t dir, Preset preset, int count, za::U32 seed)
{
    // Without Quake VR's particles (vr_particles 0): the old engine's particle presets,
    // approximated with Quake's own effects and palette colours.
    const auto puff = [&](int color, int n) { R_RunParticleEffect(org, dir, color, za::min(n, 255)); };
    switch (preset)
    {
        case Preset::BulletPuff:
            puff(0, count);
            break;
        case Preset::Blood:
            puff(73, count);
            break;
        case Preset::Lightning:
            puff(225, count);
            break;
        case Preset::Smoke:
            puff(6, count);
            break;
        case Preset::Sparks:
            puff(111, count);
            break;
        case Preset::GunSmoke:
            puff(4, za::max(count / 2, 1));
            break;
        case Preset::Teleport:
            R_TeleportSplash(org);
            break;
        case Preset::GunPickup:
            puff(254, count);
            break;
        case Preset::GunForceGrab:
            puff(208, count);
            break;
        case Preset::LavaSpike:
            puff(235, count);
            break;
        case Preset::BigSmoke:
            puff(6, count * 2);
            break;
        case Preset::Splash:
            break; // Quake had none (vr_particles.cpp)
        case Preset::WoodDust:
            puff(22, count * 2);
            break; // (the browns)
        case Preset::ChainsawSmoke:
            break; // (too faint for Quake's dots)
        case Preset::ContactSparks:
            puff(111, count);
            break;
        case Preset::BatterySmoke:
            break; // (too faint for Quake's dots)
        case Preset::AdFlame:
            break; // (AD's own flame sprites stand alone)
        case Preset::AdPoison:
            break;
        case Preset::PoisonPuff:
            puff(56 + static_cast<int>(vrand::xorshift32(seed) & 7u), count * 2);
            break; // (the greens)
        case Preset::ElectricSparks:
            puff(244, count);
            break;
        case Preset::AdFlameHit:
            break; // (its scorch alone)
        case Preset::Steam:
            puff(12, count * 2);
            break;
        case Preset::TankFire:
            puff(232 + static_cast<int>(vrand::xorshift32(seed) & 3u), count * 2);
            break; // (the fire's yellows and oranges)
        case Preset::TankSmoke:
            break; // (too faint for Quake's dots)
        case Preset::TankCloud:
            puff(56 + static_cast<int>(vrand::xorshift32(seed) & 7u), count * 3);
            break; // (the greens)
        case Preset::WallDust:
            break; // (walljump::dustMessage's, above: its own fallback)
        case Preset::GlassShards:
            puff(15, count);
            break; // (the whites)
        default:
            puff(73, count);
            break;
    }
}
} // namespace

void burst(const glm::vec3& origin, const glm::vec3& direction, Preset preset, int count, za::U32 seed)
{
    const auto saved = rng;
    rng              = za::FastNonCryptoRng{seed};
    // Explosions also make physical debris. Route them through their single entry point even
    // with Quake VR particles off, so the fallback never starts a second batch.
    if (preset == Preset::Explosion || !spawn(origin, direction, preset, count))
    {
        vec3_t org{origin.x, origin.y, origin.z};
        vec3_t dir{direction.x, direction.y, direction.z};
        if (preset == Preset::Explosion)
            R_ParticleExplosion(org);
        else
            legacyBurst(org, dir, preset, count, seed);
    }
    rng = saved;
}

bool enabled()
{
    return (cl.protocolflags & PRFL_QUAKEVR) && vr_particles.value && ensureAtlas();
}


void init()
{
    static_assert(sizeof(Particle) <= 152, "the pool's reservation (4.75 MB) grows with it");
    pool.reserve(maxParticles);
}

void prepare()
{
    cores.live.reserve(16);
    if (vr_particles.value)
    {
        (void)ensureAtlas();
    }
}

void clear()
{
    cores.live.clear();
    pool.clear();
    lastRun = -1.0;
    // Tests: the same particles every run (vr_particle_seed; 0: random).
    if (vr_particle_seed.value != 0.f)
    {
        rng = za::FastNonCryptoRng{static_cast<za::U32>(vr_particle_seed.value)};
    }
}

namespace
{
// Forgotten when the client's state is cleared (vr_mem.hpp's resets): the particles.
mem::Reset particlesClientStateReset{"particles", mem::ResetEvent::ClientWorld, mem::ResetPhase::State, &clear};
} // namespace


// ---- Shoreline foam particles (vr_water_foam_particles, vr_lava_foam_*, vr_slime_foam_*) ---------------------------
// Small puffs of foam (CellFoam, facing the view) along the shore, where the shader's foam band (LiquidFoam) meets the
// rock: they straddle the line where the liquid's plane cuts the wall, so it is not one straight edge. Each grows a
// little, drifts along the shore and out into the liquid, and fades out over its life. From the world's shore
// (water::shoreSegments: the liquid tops' rims, found once as the map's liquid mesh is made), only the segments within
// kShoreReach of the eye (shoreNear: listed again when the eye has moved kShoreRelist units) whose faces were in a
// view's PVS lately; fewer further off, none past kShoreReach. At most about kShoreMaxLive of them alive (the rate
// scaled down past it). Each liquid's rate, life, opacity, size and colour its own (water::foamLook).
ShoreNear shoreNear;

[[nodiscard]] float pointSegmentDistance(const glm::vec2& p, const glm::vec2& a, const glm::vec2& b)
{
    const glm::vec2 ab   = b - a;
    const float     len2 = glm::dot(ab, ab);
    const float     t    = len2 > 0.f ? za::clamp(glm::dot(p - a, ab) / len2, 0.f, 1.f) : 0.f;
    return glm::length(p - (a + ab * t));
}

void shoreFoam()
{
    if (vr_water_foam.value <= 0.f || !vr_particles.value || !cl.worldmodel || cl.time == shoreNear.last)
    {
        return;
    }
    const float dt         = shoreNear.last < 0.0 ? 0.f : static_cast<float>(CLAMP(0.0, cl.time - shoreNear.last, 0.1));
    shoreNear.last         = cl.time;
    shoreNear.spawned      = 0;
    shoreNear.expectedLive = 0.f;
    unsigned                               generation = 0;
    const za::Vector<water::ShoreSegment>& shore      = water::shoreSegments(generation);
    if (dt <= 0.f || shore.empty())
    {
        return;
    }
    const double    start = Sys_DoubleTime();
    water::FoamLook looks[3];
    float           rate[3];
    bool            any  = false;
    const float     mult = za::max(0.f, vr_particle_mult.value);
    for (int i = 0; i < 3; i++)
    {
        looks[i] = water::foamLook(i);
        rate[i]  = looks[i].on && looks[i].particleOpacity > 0.f ? looks[i].particles * kShoreRate * mult : 0.f;
        any |= rate[i] > 0.f;
    }
    if (!any || !ensureAtlas())
    {
        return;
    }
    const glm::vec3 eye = portals::cameraOrigin(); // (a gate's view is drawn first: its camera's)
    if (generation != shoreNear.generation || glm::length(eye - shoreNear.at) > kShoreRelist)
    {
        shoreNear.generation = generation;
        shoreNear.at         = eye;
        shoreNear.list.clear();
        const float reach = kShoreReach + kShoreRelist;
        for (za::SizeT i = 0; i < shore.size(); i++)
        {
            const water::ShoreSegment& s = shore[i];
            if (za::fabs(s.z - eye.z) < reach && pointSegmentDistance(glm::vec2(eye), s.a, s.b) < reach)
            {
                shoreNear.list.pushBack(static_cast<za::U32>(i));
            }
        }
    }
    // how many would be alive at the rates asked (the segments seen lately, as if all near): the cap's scale
    float live = 0.f;
    for (const za::U32 i : shoreNear.list)
    {
        const water::ShoreSegment& s = shore[i];
        if (rate[s.liquid] > 0.f && water::shoreSeen(s))
        {
            live += glm::length(s.b - s.a) * rate[s.liquid] * looks[s.liquid].particleLife;
        }
    }
    shoreNear.expectedLive = live;
    const float scale      = live > kShoreMaxLive ? kShoreMaxLive / live : 1.f;
    for (const za::U32 i : shoreNear.list)
    {
        const water::ShoreSegment& s = shore[i];
        if (rate[s.liquid] <= 0.f || !water::shoreSeen(s))
        {
            continue;
        }
        const glm::vec2 d   = s.b - s.a;
        const float     len = glm::length(d);
        const int       n   = static_cast<int>(len * rate[s.liquid] * scale * dt + vrand::range(rng, 0.f, 1.f));
        for (int k = 0; k < n && pool.size() < maxParticles; k++)
        {
            const glm::vec2 at   = s.a + d * vrand::range(rng, 0.f, 1.f);
            const float     away = glm::length(glm::vec3{at.x, at.y, s.z} - eye);
            if (away > kShoreReach || (away > kShoreNear && vrand::range(rng, kShoreNear, kShoreReach) < away))
            {
                continue;
            }
            const water::FoamLook& l     = looks[s.liquid];
            const bool             lava  = s.liquid == 1;
            const float            size  = l.particleSize;
            const float            life  = l.particleLife * vrand::range(rng, 0.7f, 1.3f);
            const glm::vec2        along = d / len;
            // on the shore's line (the particle shore setting out from it), a little either side: over the hard edge
            const glm::vec3 org{at + s.in * (l.particleShore + vrand::range(rng, -0.5f, 1.5f) * size), s.z};
            Particle        p;
            p.angle  = rndAngle();
            p.type   = Custom;
            p.liquid = water::foamContents(s.liquid); // (its light: lava's glows)
            p.die    = cl.time + life;
            // Rising puffs of bubbly foam (the shore spray, vr_water_foam_particle_spray 1, retired in round 23).
            const float alpha = l.particleOpacity * vrand::range(rng, 0.7f, 1.f);
            p.cell            = CellFoam;
            p.color           = glm::vec4{l.color * (lava ? 1.f : shadeAt(org)) * vrand::range(rng, 0.9f, 1.1f), alpha};
            const float big   = vrand::range(rng, 3.f, 5.f) * size; // 3 to 4.5 units across, growing to 7 to 11
            p.scale           = 0.6f * big;
            p.grow            = 0.9f * big / life;
            p.fade            = -alpha / life;
            p.spin            = vrand::range(rng, -0.6f, 0.6f);
            p.drag            = 0.8f;
            // a little above the surface (the bottom in the liquid), drifting along the shore and out
            p.org             = org + glm::vec3{0.f, 0.f, vrand::range(rng, 0.1f, 0.5f) * 0.75f * p.scale};
            const float drift = vrand::range(rng, -4.f, 4.f);
            p.vel = glm::vec3{along * drift + s.in * vrand::range(rng, 0.5f, 2.5f), vrand::range(rng, 0.f, 1.5f)};
            pool.pushBack(p);
            shoreNear.spawned++;
        }
    }
    shoreNear.costMs = (Sys_DoubleTime() - start) * 1000.0;
}


// Live large blast fireballs only (the diagnostics exclude the small trail/emitter flames).
int largeExplosionCount()
{
    int n = 0;
    for (const Particle& p : pool)
    {
        n += p.cell == CellExplosion && p.type == TxExplode ? 1 : 0;
    }
    return n;
}

// Live particles (vr_memstats).
int liveCount()
{
    return static_cast<int>(pool.size());
}

za::U64 digest()
{
    za::U64 h = hashBytesSeed;
    for (const Particle& p : pool)
    {
        const float f[] = {p.org.x,
                           p.org.y,
                           p.org.z,
                           p.vel.x,
                           p.vel.y,
                           p.vel.z,
                           p.color.x,
                           p.color.y,
                           p.color.z,
                           p.color.w,
                           p.angle,
                           p.scale,
                           static_cast<float>(p.die),
                           static_cast<float>(p.cell)};
        h               = hashBytes(h, f, sizeof(f));
    }
    return h;
}

// The particles spawned since the pool had n taken back (splitscreen: a later seat's same event, CL_SeatFxEnd).
void truncate(const int n)
{
    if (n >= 0 && static_cast<za::SizeT>(n) < pool.size())
    {
        pool.resize(static_cast<za::SizeT>(n));
    }
}

int capacity()
{
    return static_cast<int>(maxParticles);
}

// ---- Soft particles (vr_soft_particles) -----------------------------------------------------
// Where a particle meets a wall or a floor it fades out over the last `fade` units in front of the opaque scene (the
// scene's distances, vr_water.hpp), instead of cutting a hard line through it. Small ones (drops, sparks, chips) over a
// unit or two; puffs of smoke, fire, blood and glows over a third of their radius (at most 16 units), their quad moved
// towards the eye by as much (`pull`, along the eye's rays: the same on screen, in both eyes; at most 12 units and
// their radius): one born against a wall stays whole in its middle, one behind a wall does not show through it.
// Ripples lying on a liquid stay hard (on an opaque liquid they would fade away). Times vr_soft_particles_scale.
[[nodiscard]] bool softOn()
{
    return vr_soft_particles.value != 0.f && vr_soft_particles_scale.value > 0.f;
}

[[nodiscard]] float softScale()
{
    return za::min(vr_soft_particles_scale.value, 4.f);
}

[[nodiscard]] glm::vec3 puffCurve()
{
    return {0.35f, 1.5f, 16.f};
}

// Once per atlas. The vertex shader clamps radius * x to [y, z] before applying this frame's scale.
// The tests can supply their own texture coordinates, constant fade and fixed pull without an atlas.
void detail::setCellSoftness()
{
    cellUv.trimMask = cellUv.puffMask = 0;
    for (int i = 0; i < CellCount; ++i)
    {
        gfx::ParticleCell& cell = cellUv.entries[i];
        cell.kind               = static_cast<za::U32>(i);
        if (cellTrim[i])
        {
            cellUv.trimMask |= 1u << i;
        }
        switch (static_cast<Cell>(i))
        {
            case CellRing:
                cell.fade = {0.f, 0.f, 0.f};
                break;
            case CellFoam:
                cell.fade = {0.5f, 1.f, 4.f}; // standing on the shore (lying: drawn separately)
                break;
            case CellCircle:
            case CellDrop:
            case CellSpark:
                cell.fade = {0.f, 1.5f, 1.5f};
                break;
            case CellRock:
                cell.fade = {0.f, 1.f, 1.f};
                break;
            default:
                cell.fade = puffCurve();
                cellUv.puffMask |= 1u << i;
                break;
        }
    }
}

// ---- Lying on a liquid (a splash's rings and foam) ---------------------------------------------
// On the surface as it is drawn, raised and sunk by the geometric waves and the ripples (water::surfaceRise): a grid
// of pieces up to 10 units across (at most 12 a side), each corner at the surface's height there, `p.org.z - p.floor`
// above it. Else a flat quad would sink into the crests (hidden by an opaque liquid) and float over the troughs.
za::Vector<gfx::Vertex> lyingVertices;
za::SizeT lyingCount = 0; // this view's (lyingVertices only grows: no vertex constructed again for each view)

namespace
{

// What one thread at a time lays with (buildLying: the main thread alone, or one lane of its parallelFor): a particle's
// grid over the liquid, and the rises at the liquid grid's crossings this view (water::surfaceRise's cache: kept for
// the lane's next chunks, and the view's other eye starts afresh).
struct LyingLane
{
    za::Vector<gfx::Vertex> grid;
    water::RiseCache        rises;
};
[[nodiscard]] za::SizeT heldBytes(const LyingLane& l) // (vr_mem.hpp)
{
    return mem::heldBytes(l.grid) + heldBytes(l.rises);
}

struct LyingScratch
{
    za::Vector<LyingLane>               lanes; // [0] the main thread's when alone
    za::Vector<za::Vector<gfx::Vertex>> chunks;
    za::Vector<za::SizeT>               counts; // each chunk's vertices
    auto                                members()
    {
        return qvr::mem::list(lanes, chunks, counts);
    }
};
mem::Scratch<LyingScratch> lyingScratch{"particles"};

} // namespace

void lieOnLiquid(const Particle&          p,
                 const glm::vec3&         r,
                 const glm::vec3&         u,
                 const glm::vec4&         uv,
                 const glm::vec4&         color,
                 const glm::vec3&         eye,
                 bool                     flat,
                 float                    waveCell,
                 float                    eyeDistance,
                 za::Vector<gfx::Vertex>& outVerts,
                 za::SizeT&               outCount,
                 LyingLane&               lane)
{
    // (at least a unit: the grid's triangles are a little off the bilinear surface worked out here)
    const float lift = za::max(p.org.z - p.floor, 1.f);
    // Flat liquids (or past gridRise's 1024-unit fade distance): a single quad without per-vertex wave lookups.
    if (flat || eyeDistance > 1024.f)
    {
        const za::SizeT end = outCount + 6;
        if (outVerts.size() < end)
        {
            outVerts.resize(end);
        }
        const float z = p.floor + lift;
        auto        v = [&](float su, float sr, float tu, float tv) -> gfx::Vertex
        {
            glm::vec3 pos = p.org + u * su + r * sr;
            pos.z         = z;
            return {pos, {tu, tv}, color, 0.f};
        };
        const gfx::Vertex a   = v(-1.f, -1.f, uv.x, uv.y);
        const gfx::Vertex b   = v(1.f, -1.f, uv.z, uv.y);
        const gfx::Vertex c   = v(-1.f, 1.f, uv.x, uv.w);
        const gfx::Vertex d   = v(1.f, 1.f, uv.z, uv.w);
        gfx::Vertex*      out = outVerts.data() + outCount;
        out[0]                = a;
        out[1]                = b;
        out[2]                = d;
        out[3]                = a;
        out[4]                = d;
        out[5]                = c;
        outCount              = end;
        return;
    }
    const float              step = za::max(10.f, waveCell * 0.75f);
    const int                cap  = eyeDistance > 512.f ? 4 : 8;
    const int                n    = za::clamp(static_cast<int>(za::ceil(1.5f * p.scale / step)), 1, cap);
    za::Vector<gfx::Vertex>& grid = lane.grid;
    grid.resize(static_cast<za::SizeT>((n + 1) * (n + 1)));
    for (int j = 0; j <= n; j++)
    {
        for (int i = 0; i <= n; i++)
        {
            const float fu = static_cast<float>(i) / n, fr = static_cast<float>(j) / n;
            glm::vec3   pos = p.org + u * (2.f * fu - 1.f) + r * (2.f * fr - 1.f);
            pos.z           = p.floor + lift + water::surfaceRise({pos.x, pos.y, p.floor}, p.liquid, eye, lane.rises);
            grid[static_cast<za::SizeT>(j * (n + 1) + i)] =
                {pos, {uv.x + (uv.z - uv.x) * fu, uv.y + (uv.w - uv.y) * fr}, color, 0.f};
        }
    }
    const za::SizeT end = outCount + static_cast<za::SizeT>(n * n * 6);
    if (outVerts.size() < end)
    {
        outVerts.resize(end);
    }
    gfx::Vertex* out = outVerts.data() + outCount;
    for (int j = 0; j < n; j++)
    {
        for (int i = 0; i < n; i++)
        {
            const gfx::Vertex& a = grid[static_cast<za::SizeT>(j * (n + 1) + i)];
            const gfx::Vertex& b = grid[static_cast<za::SizeT>(j * (n + 1) + i + 1)];
            const gfx::Vertex& c = grid[static_cast<za::SizeT>((j + 1) * (n + 1) + i)];
            const gfx::Vertex& d = grid[static_cast<za::SizeT>((j + 1) * (n + 1) + i + 1)];
            out[0]               = a;
            out[1]               = b;
            out[2]               = d;
            out[3]               = a;
            out[4]               = d;
            out[5]               = c;
            out += 6;
        }
    }
    outCount = end;
}

// ---- Lit particles (vr_particle_light) -------------------------------------------------------
// Those that are not light themselves (Lighting::Lit) take the place's light, as the alias models do
// (R_SetupAliasLighting): the lightmap under them (R_LightPoint) through its contrast (lighting::lightCurve), then, as
// the world adds them, the dynamic lights round them (this frame's: muzzle flashes, explosions, the flashlight's cone,
// torches), times their colour: 1 at Quake's full light, up to 2 (overbright, as the world). Not the dynamic lights'
// shadows. Worked out once a frame on the CPU, for every view (both eyes, the spectator, half
// resolution alike), with retro lighting's levels (the models') when it is on.
//
// The cost is bounded: a particle looks the lightmap up again only when it has moved 8 units across (16 up or down)
// since, and then from its cell's kept trace (lightTraces: a burst's particles and a trail's share them); a cell not
// traced yet is, at most traceBudget a frame (the others keep their last light a frame longer). On a surface lit by a
// changing light style, a quarter of them each frame read their lightmap texels again for the flicker (a cached
// R_LightPoint: no trace). About 25 to 40 ns a lit particle a frame (vr_particle_light_report: 0.15 to 0.25 ms with 5000
// to 6500 of them in particles_dense).
//
// With the model light grid (vr_model_light_grid) they read its probes, what a model beside them has, in the same way:
// one read a cell (gridLights), shared, at most gridReadBudget a frame; again when a cell's light moves with a light style
// (once a frame), or at gridLightFrames for the tunables to reach it (and vr_model_light_grid 0: the above, whole).

// What a particle is, for its light (Lighting::Auto): the explicit list of what is light itself. Glows added to the
// scene are; so are the explosions' and the tarbaby's colour ramps and lightning, and everything in or of lava (its
// steam aside).
[[nodiscard]] Lighting classify(const Particle& p)
{
    if (p.additive)
    {
        return Lighting::Emissive;
    }
    switch (p.type)
    {
        case Explode:
        case Explode2:
        case Blob:
        case Lightning:
            return Lighting::Emissive; // (fire's colour ramps, electricity)
        case Static:
        case TxExplode:
        case TxSmoke:
        case TxBigSmoke:
        case Rock:
        case GunSmoke:
        case GunPickup:
        case Drip:
        case Custom:
            break; // (by its look)
    }
    if (p.liquid == CONTENTS_LAVA && p.cell != CellSmoke)
    {
        return Lighting::Emissive; // a lava splash's drops, rings and foam
    }
    switch (p.cell)
    {
        case CellExplosion: // fireballs (alpha blended in explosion(): still fire)
        case CellLightning:
        case CellSpark: // hot sparks and embers, glints (wood chips are set Lit: woodDust)
        case CellGlow:
        case CellFire:
            return Lighting::Emissive;
        case CellCircle: // blood, dust, chips, drips (the fire ramps are Explode and Blob above)
        case CellSmoke:  // smoke, dust, steam
        case CellBlood:
        case CellBloodMist:
        case CellRock:
        case CellGunSmoke:
        case CellRing: // water: ripples, drops, spray, foam
        case CellDrop:
        case CellSpray:
        case CellFoam:
            return Lighting::Lit;
        case CellCount:
            break;
    }
    return Lighting::Lit;
}

// One lightmap trace for each cell (16 units: a luxel), kept and shared by every particle that comes into it
// (a burst's hundreds, a trail's); the light styles' flicker read again from its surface where it changes.
struct LightTrace
{
    const qmodel_t* world{nullptr}; // (the map's: none from another)
    int             key[3]{};
    lightcache_t    cache{};
    za::U8          rgb[3]{};
};
constexpr za::SizeT lightTraceSlots = 4096; // (a power of two)
constexpr int       traceBudget     = 512;  // traces a frame at most
constexpr float     retraceDistance = 8.f;  // units moved across since its last trace (the luxels are 16)
constexpr float     retraceRise     = 16.f; // units up or down (the trace finds the floor under it: the same light)
constexpr float     lightCellSize   = 16.f; // a kept trace's cell, across and up (a luxel)
LightTrace          lightTraces[lightTraceSlots];

// The grid's light of a cell, as a kept trace.
struct GridLight
{
    const qmodel_t* world{nullptr};
    int             key[3]{};
    int             frame{0}; // when it was read
    bool            styled{false};
    za::U8          rgb[3]{};
};
constexpr int gridReadBudget  = 128; // reads a frame at most (a read costs some 40 times a kept trace's copy)
constexpr int gridLightFrames = 36;  // a cell read again after this long: half a second for a moved slider to show
GridLight     gridLights[lightTraceSlots];
za::U8 gridLastRead[3]{128, 128, 128}; // the latest read: what a new particle takes over the budget (it's near: a burst's)

// This frame's dynamic lights that may reach particles (indices into r_lightbuffer.lights), and each particle's light
// (by pool index; 1 for emissive ones).
struct FrameLight
{
    glm::vec3 pos;
    float     radius;
    float     radius2;
    float     invRadius;
    glm::vec3 color;
    glm::vec4 spot; // gpulight_t's (VR_SpotCone; w 0: a point light)
};
FrameLight            frameLights[MAX_DLIGHTS];
int                   frameLightCount = 0;
za::Vector<glm::vec3> lightOf;
za::SizeT             lightCount = 0; // the particles lightOf is for (the pool may have grown since)

LightStats lightStats;
jobs::Site lightSite{"particle light"}; // (its parallelFor: vr_jobs_sites)
// The dynamic lights' work (the last frame's lit particles times this frame's lights, and 4 for each light that
// reached one) from which lightParticles splits it between threads: combined (6800 lit, 21 lights, 91000 reaches)
// splits, 0.3 ms off the main thread; explosions_storm (1400 lit, 13 lights, 800 reaches), particles_dense (5700,
// 5, 100) and combat_48 (2400, 6, 200) stay on the caller (a split's start costs more than it saves there).
constexpr za::SizeT splitLightWork = 16384;
double              lightMsSum     = 0.0; // lightParticles' time over the frames since the last report
int                 lightFrames    = 0;
long long           lightTraceSum  = 0; // ... and the traces it made
long long           lightLitSum    = 0; // ... and the particles it lit

[[nodiscard]] za::U8 lightByte(float v)
{
    return static_cast<za::U8>(za::clamp(v, 0.f, 255.f) + 0.5f);
}

// Whether a surface's light changes (a light style other than 0, Quake's steady one; 255 ends the list).
[[nodiscard]] bool flickers(const msurface_t& surf)
{
    for (int k = 0; k < MAXLIGHTMAPS && surf.styles[k] != 255; k++)
    {
        if (surf.styles[k] != 0)
        {
            return true;
        }
    }
    return false;
}

// lightmapOf with the grid on (the block comment above).
void gridLightOf(Particle& p, za::SizeT index, LightStats& st)
{
    const glm::vec3 d    = glm::abs(p.org - geom::vec(p.lightCache.pos));
    const bool      kept = p.lightKnown && za::max(d.x, za::max(d.y, d.z)) < retraceDistance;
    if (kept && !(p.lightStyled && ((index + static_cast<za::SizeT>(host_framecount)) & 3) == 0))
    {
        return;
    }
    const int     key[3] = {static_cast<int>(za::floor(p.org.x / lightCellSize)),
                            static_cast<int>(za::floor(p.org.y / lightCellSize)),
                            static_cast<int>(za::floor(p.org.z / lightCellSize))};
    const za::U32 hash   = (static_cast<za::U32>(key[0]) * 73856093u) ^ (static_cast<za::U32>(key[1]) * 19349663u) ^
                           (static_cast<za::U32>(key[2]) * 83492791u);
    GridLight&    t      = gridLights[hash & (lightTraceSlots - 1)];
    const bool    same   = t.world == cl.worldmodel && t.key[0] == key[0] && t.key[1] == key[1] && t.key[2] == key[2];
    if (same && !(t.styled && t.frame != host_framecount) && host_framecount - t.frame < gridLightFrames)
    {
        st.shared++;
    }
    else if (st.traces >= gridReadBudget)
    {
        st.stale++; // its last light a frame longer
        if (!p.lightKnown)
        {
            ZA_MEMCPY(p.lightmap, gridLastRead, sizeof(p.lightmap));
        }
        return;
    }
    else
    {
        glm::vec3 level{0.f};
        bool      styled = false;
        if (!ambient::gridLightAt(p.org, level, &styled))
        {
            vec3_t       at{p.org.x, p.org.y, p.org.z}; // (no probe in sight: the floor's, as a model's)
            lightcache_t cache{};
            (void)R_LightPoint(at, 2.f, &cache);
            level = glm::vec3{lightcolor[0], lightcolor[1], lightcolor[2]};
        }
        st.traces++;
        t.world = cl.worldmodel;
        ZA_MEMCPY(t.key, key, sizeof(t.key));
        t.frame  = host_framecount;
        t.styled = styled;
        for (int c = 0; c < 3; c++)
        {
            t.rgb[c]        = lightByte(level[c]);
            gridLastRead[c] = t.rgb[c];
        }
    }
    ZA_MEMCPY(p.lightmap, t.rgb, sizeof(p.lightmap));
    p.lightStyled       = t.styled;
    p.lightCache.pos[0] = p.org.x;
    p.lightCache.pos[1] = p.org.y;
    p.lightCache.pos[2] = p.org.z;
    p.lightKnown        = true;
}

// The lightmap's light at the particle (p.lightmap: 0..255, 128 Quake's full).
void lightmapOf(Particle& p, za::SizeT index, LightStats& st)
{
    if (!cl.worldmodel->lightdata)
    {
        p.lightmap[0] = p.lightmap[1] = p.lightmap[2] = 128; // a map with no light: drawn fullbright
        p.lightKnown                                  = true;
        return;
    }
    const glm::vec3 d = glm::abs(p.org - geom::vec(p.lightCache.pos));
    if (p.lightKnown && za::max(d.x, d.y) < retraceDistance && d.z < retraceRise)
    {
        // The light styles' flicker: the cached place's texels read again (no trace), a quarter of them each frame,
        // on a surface lit by a style that changes (not 0, Quake's steady light).
        if (p.lightCache.surfidx > 0 && ((index + static_cast<za::SizeT>(host_framecount)) & 3) == 0 &&
            flickers(cl.worldmodel->surfaces[p.lightCache.surfidx - 1]))
        {
            vec3_t at{p.lightCache.pos[0], p.lightCache.pos[1], p.lightCache.pos[2]};
            (void)R_LightPoint(at, 2.f, &p.lightCache);
            for (int c = 0; c < 3; c++)
            {
                p.lightmap[c] = lightByte(lightcolor[c]);
            }
            st.refreshed++;
        }
        return;
    }
    const int     key[3] = {static_cast<int>(za::floor(p.org.x / lightCellSize)),
                            static_cast<int>(za::floor(p.org.y / lightCellSize)),
                            static_cast<int>(za::floor(p.org.z / lightCellSize))};
    const za::U32 hash   = (static_cast<za::U32>(key[0]) * 73856093u) ^ (static_cast<za::U32>(key[1]) * 19349663u) ^
                           (static_cast<za::U32>(key[2]) * 83492791u);
    LightTrace&   t      = lightTraces[hash & (lightTraceSlots - 1)];
    if (t.world == cl.worldmodel && t.key[0] == key[0] && t.key[1] == key[1] && t.key[2] == key[2])
    {
        p.lightCache = t.cache;
        if (p.lightCache.surfidx > 0 && flickers(cl.worldmodel->surfaces[p.lightCache.surfidx - 1]))
        {
            vec3_t at{p.lightCache.pos[0], p.lightCache.pos[1], p.lightCache.pos[2]};
            (void)R_LightPoint(at, 2.f, &p.lightCache); // (its texels now: no trace)
            for (int c = 0; c < 3; c++)
            {
                p.lightmap[c] = lightByte(lightcolor[c]);
            }
        }
        else
        {
            ZA_MEMCPY(p.lightmap, t.rgb, sizeof(p.lightmap));
        }
        p.lightKnown = true;
        st.shared++;
        return;
    }
    if (st.traces >= traceBudget)
    {
        st.stale++; // its last light a frame longer (a new one where no cell was traced: Quake's full light until then)
        return;
    }
    vec3_t at{p.org.x, p.org.y, p.org.z};
    p.lightCache.surfidx = 0;                   // (a trace from here, whatever was cached)
    (void)R_LightPoint(at, 2.f, &p.lightCache); // (from 2 units up: one lying on the floor finds the floor)
    for (int c = 0; c < 3; c++)
    {
        p.lightmap[c] = lightByte(lightcolor[c]);
    }
    p.lightKnown = true;
    st.traces++;
    t.world = cl.worldmodel;
    ZA_MEMCPY(t.key, key, sizeof(t.key));
    t.cache = p.lightCache;
    ZA_MEMCPY(t.rgb, p.lightmap, sizeof(t.rgb));
}

// DarkPlaces' falloff (vr_dlight_falloff; DarkPlacesAtten, shaders/lighting/shadows.glsl).
[[nodiscard]] float darkplacesAtten(float dist, float invRadius)
{
    const float d = dist * invRadius;
    return za::clamp((1.f - d) * 2.f / (1.f + d * d), 0.f, 1.f);
}

// Retro lighting's levels (the models' own light's: vr_retrolight_model_steps a unit, a unit the lightmap's whole
// range, twice Quake's full light) on a light `l` (1: Quake's full), the hue kept. No dither (one light a quad).
[[nodiscard]] glm::vec3 retroLevels(const glm::vec3& l, float steps, float invSteps, bool sqrtSpacing)
{
    const float m = za::max(l.x, l.y, l.z) * 0.5f;
    if (steps <= 0.f || m <= 1e-5f)
    {
        return l;
    }
    // Even in brightness: the levels in the square root of the light (m^0.5, then back by squaring); else in the light
    // itself. (A square root and a product: two powf calls a particle were a quarter millisecond a frame in a fight.)
    if (sqrtSpacing)
    {
        const float q = za::max(za::floor(za::sqrt(m) * steps + 0.5f), 0.f) * invSteps;
        return l * (q * q / m);
    }
    const float q = za::floor(m * steps + 0.5f);
    return l * (za::max(q, 0.f) * invSteps / m);
}

// What litLight needs of the frame.
struct LitFrame
{
    float             curve[256]; // owned until the instance jobs join
    const FrameLight* lights;
    int               lightCount;
    bool              darkplaces, retro, retroSqrt;
    float             retroSteps, invRetroSteps;
};

// A lit particle's light: its lightmap's (after the contrast, as the world's) and the dynamic lights added after it.
[[nodiscard]] glm::vec3 litLight(const Particle& p, const LitFrame& lf, za::SizeT& reached)
{
    glm::vec3 c{lf.curve[p.lightmap[0]], lf.curve[p.lightmap[1]], lf.curve[p.lightmap[2]]};
    for (int k = 0; k < lf.lightCount; k++)
    {
        const FrameLight& l  = lf.lights[k];
        const glm::vec3   to = p.org - l.pos;
        const float       d2 = glm::dot(to, to);
        if (d2 >= l.radius2)
        {
            continue;
        }
        reached++;
        const float dist = za::sqrt(d2);
        float add = lf.darkplaces ? darkplacesAtten(dist, l.invRadius) * 128.f : l.radius - dist; // (128: Quake's full)
        if (l.spot.w != 0.f && dist > 1e-3f)                                                      // VR_SpotCone's
        {
            const float t = za::clamp(l.spot.w - glm::dot(glm::vec3{l.spot}, to) / dist, 0.f, 1.f);
            add *= 1.f - t * t * (3.f - 2.f * t);
        }
        if (add > 0.f)
        {
            c += add * l.color;
        }
    }
    const glm::vec3 f = glm::clamp(c * (1.f / 128.f), glm::vec3{0.f}, glm::vec3{2.f});
    return lf.retro ? retroLevels(f, lf.retroSteps, lf.invRetroSteps, lf.retroSqrt) : f;
}

// Every particle's light this frame (lightOf), and the dynamic lights that reach any.
// Return true when fillInstances will finish lighting from this frame's samples.
[[nodiscard]] bool lightParticles(LitFrame& lf)
{
    const za::I64 start = za::Clock::nowNanoseconds();
    LightStats    st;
    if (lightOf.size() < pool.size())
    {
        lightOf.resize(pool.size());
    }
    const bool on   = lightOn() && cl.worldmodel;
    frameLightCount = 0;
    if (on)
    {
        for (int i = 0; i < r_framedata.numlights && i < MAX_DLIGHTS; i++)
        {
            const gpulight_t& l = r_lightbuffer.lights[i];
            if (l.shadow[3] != 0.f || l.gatelo[3] != 0.f || l.radius <= 0.f)
            {
                continue; // a map light's shadow entry, a light through a portal, none
            }
            const glm::vec3 axis{l.spot[0], l.spot[1], l.spot[2]};
            frameLights[frameLightCount++] = {{l.pos[0], l.pos[1], l.pos[2]},
                                              l.radius,
                                              l.radius * l.radius,
                                              1.f / za::max(l.radius, 1.f),
                                              {l.color[0], l.color[1], l.color[2]},
                                              glm::dot(axis, axis) > 0.f ? glm::vec4{axis, l.spot[3]} : glm::vec4{0.f}};
        }
    }
    st.lights     = frameLightCount;
    lf.lights     = frameLights;
    lf.lightCount = frameLightCount;
    lf.darkplaces = vr_dlight_falloff.value != 0.f;
    // lighting::lightCurve on every lightmap value once (a power each: not three for every particle).
    for (int v = 0; v < 256; v++)
    {
        float k[3] = {static_cast<float>(v), 0.f, 0.f};
        lighting::lightCurve(k);
        lf.curve[v] = k[0];
    }
    lf.retro         = retrolight::on() && vr_retrolight_models.value != 0.f;
    lf.retroSqrt     = vr_retrolight_spacing.value != 0.f;
    lf.retroSteps    = lf.retro ? za::clamp(vr_retrolight_model_steps.value, 0.f, 256.f) : 0.f;
    lf.invRetroSteps = lf.retroSteps > 0.f ? 1.f / lf.retroSteps : 0.f;
    // The lightmap's light in order on this thread: the traces share a budget and a cache, and R_LightPoint its globals
    // (and the model's data: never read on the pool's threads). With many particles and lights, the dynamic lights
    // after it on the game's threads (each writing only its own lightOf: the same results however it is split);
    // else in the same pass (splitLightWork).
    const za::SizeT work    = static_cast<za::SizeT>(lightStats.lit) * static_cast<za::SizeT>(frameLightCount) +
                              4 * lightStats.reached;
    const bool      split   = on && jobs::workers() > 0 && work >= splitLightWork;
    const bool      gridLit = ambient::gridOn();
    {
        // (profiling builds: on this thread, every particle's lightmap light; the dynamic lights too unless split)
        QVR_TRACY_SCOPE(zoneLightmap, "particle light: lightmap pass");
        for (za::SizeT i = 0; i < pool.size(); i++)
        {
            Particle& p = pool[i];
            if (p.lighting == Lighting::Auto)
            {
                p.lighting = classify(p);
            }
            if (!on || p.lighting == Lighting::Emissive)
            {
                st.emissive += p.lighting == Lighting::Emissive ? 1 : 0;
                lightOf[i] = glm::vec3{1.f};
                continue;
            }
            if (gridLit)
            {
                gridLightOf(p, i, st);
            }
            else
            {
                lightmapOf(p, i, st);
            }
            if (!split)
            {
                lightOf[i] = litLight(p, lf, st.reached);
            }
            st.lit++;
        }
    }
    // Share the instance dispatch only when both passes would already split. Otherwise keep the
    // separate 512-particle lighting chunks (or the inline work above).
    const bool fuse = split && splitNow(pool.size()) && jobs::parallel();
    if (split && !fuse)
    {
        za::Atomic<za::SizeT> reached{0};
        jobs::parallelFor(lightSite,
                          pool.size(),
                          512,
                          [&](za::SizeT begin, za::SizeT end)
        {
            za::SizeT n = 0;
            for (za::SizeT i = begin; i < end; i++)
            {
                const Particle& p = pool[i];
                if (p.lighting != Lighting::Emissive)
                {
                    lightOf[i] = litLight(p, lf, n);
                }
            }
            reached.fetchAddRelaxed(n);
        });
        st.reached = reached.loadRelaxed(); // (after the call: every chunk ran)
    }
    lightCount = pool.size();
    st.ms      = static_cast<double>(za::Clock::nowNanoseconds() - start) * 1e-6;
    lightMsSum += st.ms;
    lightFrames++;
    lightTraceSum += st.traces;
    lightLitSum += st.lit;
    lightStats = st;
    return fuse; // Fused work is timed under "particle verts" and its reaches are added after the join.
}


// vr_debug_particle_waste's counts since the last report, drained from the GPU's 32-bit counters once a frame (a near
// burst at 2784 pixels an eye overflows them in a few frames).
za::U64 wasteTotals[gfx::particleWasteSlots * 3]{};
bool    wasteCounted = false;

void drainWaste()
{
    za::U32 counts[gfx::particleWasteSlots * 3]{};
    if (gfx::readParticleWaste({counts, gfx::particleWasteSlots * 3}))
    {
        for (int i = 0; i < gfx::particleWasteSlots * 3; i++)
            wasteTotals[i] += counts[i];
        wasteCounted = true;
    }
}


// The frame's particles for the GPU (gfx::ParticleInstance, one record each, made and uploaded once a frame and drawn
// in both eyes: the quads are made in the vertex shader from each eye's camera), and a splash's rings and foam lying on
// the waves (lyingVertices, made on the CPU for each view: only those in its frustum, R_CullBox on a box round each,
// 64 units more than its quad). Each eye skips the draw (and the scene's distances) when the box round all of them is
// out of its view.
za::Vector<gfx::ParticleInstance> instances;
za::SizeT           instanceCount = 0; // this frame's (instances only grows: no record constructed again each frame)
za::Vector<za::U32> lying;             // this frame's lying ones (indices into the pool)
gfx::ParticleBatch  batch;             // this frame's upload
glm::vec3           boundsMin{0.f}, boundsMax{0.f}; // round all of this frame's quads (as far as each can reach)
int                 builtFrame = -1;                // host_framecount of the last build

// A chunk's share of fillInstances (its own slot): its bounds, its lying ones, and whether any is trimmed.
struct InstanceChunk
{
    glm::vec3 lo, hi;
    za::SizeT lying, reached;
    bool      trim;
};
za::Vector<InstanceChunk> instanceChunks;        // (only grows)
bool                      instancesTrim = false; // this frame's: a trimmed cell among them

// The frame's instance records (instances, instanceCount, lying, the bounds), each particle's in its own slot (its
// index in the pool) on the game's threads; then, if a splash's lying ones are among them, closed up in order on this
// thread. Returns the number of dynamic light reaches computed here (zero for pre-lit particles).
za::SizeT fillInstances(const LitFrame* fused = nullptr, gfx::ParticleInstance* upload = nullptr)
{
    lying.clear();
    if (instances.size() < pool.size())
    {
        instances.resize(pool.size());
    }
    const za::SizeT chunk  = chunkNow();
    const za::SizeT chunks = (pool.size() + chunk - 1) / chunk;
    const bool      split  = splitNow(pool.size());
    const za::SizeT step   = split ? chunk : za::max(pool.size(), za::SizeT{1}); // (one chunk on this thread: one slot)
    if (instanceChunks.size() < chunks + 1)
    {
        instanceChunks.resize(chunks + 1);
    }
    jobs::parallelFor(instanceSite,
                      pool.size(),
                      step,
                      [&](za::SizeT begin, za::SizeT end)
    {
        glm::vec3 lo{ZA_FLOAT_MAX}, hi{-ZA_FLOAT_MAX};
        za::SizeT lyingHere = 0, reached = 0;
        bool      trim = false;
        for (za::SizeT i = begin; i < end; i++)
        {
            Particle& p = pool[i];
            // buildLying and the light report use the original pool index, even after compaction.
            if (fused && p.lighting != Lighting::Emissive)
            {
                lightOf[i] = litLight(p, *fused, reached);
            }
            if (p.flat && p.liquid)
            {
                lyingHere++; // a splash's rings and foam (per view: buildLying)
                continue;
            }
            const float reach = 1.5f * p.scale + (p.streak > 0.f ? 8.f : 0.f);
            lo                = glm::min(lo, p.org - reach);
            hi                = glm::max(hi, p.org + reach);
            // The quad's right and up, turned by the particle's angle about the view direction.
            if (p.angle != p.csAngle)
            {
                p.cs      = {za::cos(p.angle), za::sin(p.angle)};
                p.csAngle = p.angle;
            }
            // Premultiplied: a glow's alpha 0 adds it.
            const float            a = za::min(p.color.a, 1.f);
            gfx::ParticleInstance& q = instances[i];
            q.org                    = p.org;
            q.half                   = 0.75f * p.scale;
            q.color  = {glm::vec3{p.color} * lightOf[i] * a, p.additive ? 0.f : a}; // (lit: lightParticles)
            q.vel    = p.vel;
            q.streak = p.streak;
            q.cos    = p.cs.x;
            q.sin    = p.cs.y;
            q.flags  = static_cast<za::U32>(p.cell) | (p.flat ? gfx::ParticleInstance::flat : 0u);
            // pad: > 0.5 the shader skips retro textures (none does since the shore's spray, round 23); < 0 it
            // flickers (Particle::flicker): -(its depth in 255ths + a phase 0..1 from its death time).
            if (p.flicker)
            {
                const double ph = p.die * 0.618034;
                q.pad = -(static_cast<float>(p.flicker) + za::min(static_cast<float>(ph - za::floor(ph)), 0.998f));
            }
            else
            {
                q.pad = 0.f;
            }
            trim |= cellTrim[p.cell];
        }
        // The frame's mapped upload is write-only. Each worker fills its disjoint range while its source
        // is hot. Keep the CPU records for the view's size decisions, stream changes and the jobs test.
        if (upload && !lyingHere)
        {
            ZA_MEMCPY(upload + begin, instances.data() + begin, (end - begin) * sizeof(*upload));
        }
        instanceChunks[begin / step] = {lo, hi, lyingHere, reached, trim};
    },
                      split);

    glm::vec3 lo{ZA_FLOAT_MAX}, hi{-ZA_FLOAT_MAX};
    za::SizeT lyingAll = 0, reachedAll = 0;
    instancesTrim        = false;
    const za::SizeT used = (pool.size() + step - 1) / step;
    for (za::SizeT c = 0; c < used; c++)
    {
        const InstanceChunk& k = instanceChunks[c];
        lo                     = glm::min(lo, k.lo);
        hi                     = glm::max(hi, k.hi);
        lyingAll += k.lying;
        reachedAll += k.reached;
        instancesTrim |= k.trim;
    }
    boundsMin     = lo;
    boundsMax     = hi;
    instanceCount = pool.size();
    if (lyingAll)
    {
        // Closed up past the lying ones (in order), which go to their own list.
        za::SizeT out = 0;
        for (za::SizeT i = 0; i < pool.size(); i++)
        {
            const Particle& p = pool[i];
            if (p.flat && p.liquid)
            {
                lying.pushBack(static_cast<za::U32>(i));
                continue;
            }
            if (out != i)
            {
                instances[out] = instances[i];
            }
            out++;
        }
        instanceCount = out;
    }
    if (upload && !lying.empty())
    {
        // The first lying particle and all those after it moved or were omitted. Earlier chunks are complete
        // except the chunk containing that particle, skipped when it saw its first gap.
        const za::SizeT first = (lying[0] / chunkNow()) * chunkNow();
        if (instanceCount > first)
        {
            ZA_MEMCPY(upload + first, instances.data() + first, (instanceCount - first) * sizeof(*upload));
        }
    }
    return reachedAll;
}

void buildInstances(const LitFrame* fused)
{
    // Snapshot once for all views, including a modal frame's re-upload of the same records.
    cellUv.scale = softScale();
    if (!splitNow(pool.size()) || pool.empty())
    {
        fillInstances();
        batch = gfx::uploadParticles({instances.data(), instanceCount}, instancesTrim, cellUv);
        return;
    }

    // One allocation on the recording thread. The jobs write to it, then join before any draw can read it.
    qvk_range   range;
    auto* const upload = gfx::beginParticles(range, cellUv, pool.size());
    lightStats.reached += fillInstances(fused, upload);
    range.size = gfx::particleBytes(instanceCount);
    batch      = {range, instanceCount, instancesTrim, static_cast<unsigned>(qvk_frame_number())};
}

// This view's lying ones (lieOnLiquid), those in its frustum.
void buildLying()
{
    lyingCount = 0;
    if (lying.empty())
    {
        return;
    }
    glm::vec3 eye, right, up;
    gfx::sceneCamera(eye, right, up);
    // Near the eye as the others (the particle vertex shader): faded from vr_particle_near_fade to _near_cull, none nearer.
    const auto [cull, fadeFrom] = nearLimits();
    const bool  flat            = water::surfaceFlat();
    const float waveCell        = water::surfaceCell();
    const auto  buildRange =
        [&](za::SizeT begin, za::SizeT end, za::Vector<gfx::Vertex>& outVerts, za::SizeT& outCount, LyingLane& lane)
    {
        for (za::SizeT li = begin; li < end; ++li)
        {
            const za::U32 i           = lying[li];
            Particle&     p           = pool[i];
            const float   eyeDistance = glm::distance(p.org, eye);
            if (eyeDistance < cull)
            {
                continue;
            }
            float nearFade = 1.f;
            if (eyeDistance < fadeFrom)
            {
                const float f = za::clamp((eyeDistance - cull) / za::max(fadeFrom - cull, 1e-3f), 0.f, 1.f);
                nearFade      = f * f * (3.f - 2.f * f);
            }
            const float reach = 1.5f * p.scale + 64.f;
            vec3_t      mins  = {p.org.x - reach, p.org.y - reach, p.org.z - reach};
            vec3_t      maxs  = {p.org.x + reach, p.org.y + reach, p.org.z + reach};
            if (R_CullBox(mins, maxs))
            {
                continue;
            }
            if (p.angle != p.csAngle)
            {
                p.cs      = {za::cos(p.angle), za::sin(p.angle)};
                p.csAngle = p.angle;
            }
            const float c = p.cs.x;
            const float s = p.cs.y;
            // Lying on the horizontal plane.
            const glm::vec3 pr{1.f, 0.f, 0.f};
            const glm::vec3 pu{0.f, 1.f, 0.f};
            glm::vec3       r = (pr * c + pu * s) * (0.75f * p.scale);
            glm::vec3       u = (pu * c - pr * s) * (0.75f * p.scale);
            if (p.streak > 0.f)
            {
                const glm::vec3 ray    = glm::normalize(p.org - eye);
                const glm::vec3 across = p.vel - ray * glm::dot(p.vel, ray);
                const float     speed  = glm::length(across);
                if (speed > 1.f)
                {
                    const glm::vec3 along = across / speed;
                    r                     = glm::cross(along, ray) * (0.75f * p.scale);
                    u                     = along * (0.75f * p.scale + za::min(p.streak * speed, 8.f));
                }
            }
            const float     a     = za::min(p.color.a, 1.f);
            const glm::vec4 color = glm::vec4{glm::vec3{p.color} * lightOf[i] * a, p.additive ? 0.f : a} * nearFade;
            lieOnLiquid(p, r, u, cellUv.entries[p.cell].uv, color, eye, flat, waveCell, eyeDistance, outVerts, outCount, lane);
        }
    };
    constexpr za::SizeT chunkStep = 16;
    const bool          split     = splitMode == Split::Always || splitMode == Split::AlwaysSmall ||
                                    (splitMode == Split::Auto && lying.size() >= chunkStep * 2);
    if (!split || jobs::workers() <= 0)
    {
        if (lyingScratch.lanes.empty())
        {
            lyingScratch.lanes.resize(1);
        }
        buildRange(0, lying.size(), lyingVertices, lyingCount, lyingScratch.lanes[0]);
        return;
    }
    // On the threads, waves or not: a lane a thread at a time, each with its own grid and cache of the liquid's rises
    // (LyingLane; before wavecache one table for all, filled and grown as asked from every thread: its first 16 KB
    // freed twice or left full, a probe never ending: box3dpre2). Each lane takes the next chunk of 16 until none is
    // left (the ones that start late find them gone), its cache kept for its next chunks (neighbours in the pool share
    // crossings). A rise kept is what working it out again gives (its exact lookup: RiseCache), so the vertices are the
    // same bit for bit whichever lane laid a chunk, and the same as this thread alone (vr_particle_lying_test).
    const za::SizeT numChunks = (lying.size() + chunkStep - 1) / chunkStep;
    if (lyingScratch.chunks.size() < numChunks)
    {
        lyingScratch.chunks.resize(numChunks);
    }
    // A lane for every 4 chunks at most: a lane's cache starts cold, so many of few chunks would work out the shared
    // crossings again in each (the blast reproduction: 2-3 times this thread's alone with a lane a chunk).
    constexpr za::SizeT chunksPerLane = 4;
    const za::SizeT     numLanes      = za::clamp((numChunks + chunksPerLane - 1) / chunksPerLane,
                                                  za::SizeT{1},
                                                  static_cast<za::SizeT>(jobs::workers()) + 1);
    if (lyingScratch.lanes.size() < numLanes)
    {
        lyingScratch.lanes.resize(numLanes);
    }
    za::Vector<za::SizeT>& counts = lyingScratch.counts;
    counts.assign(numChunks, 0);
    za::Atomic<za::SizeT> nextChunk{0};
    jobs::parallelFor(instanceSite,
                      numLanes,
                      1,
                      [&](za::SizeT l0, za::SizeT l1)
    {
        for (za::SizeT l = l0; l < l1; ++l)
        {
            for (za::SizeT c = nextChunk.fetchAddRelaxed(1); c < numChunks; c = nextChunk.fetchAddRelaxed(1))
            {
                const za::SizeT b = c * chunkStep;
                const za::SizeT e = za::min(b + chunkStep, lying.size());
                za::SizeT       n = 0;
                buildRange(b, e, lyingScratch.chunks[c], n, lyingScratch.lanes[l]);
                counts[c] = n;
            }
        }
    });
    za::SizeT total = 0;
    for (za::SizeT c = 0; c < numChunks; ++c)
    {
        total += counts[c];
    }
    if (lyingVertices.size() < total)
    {
        lyingVertices.resize(total);
    }
    za::SizeT dst = 0;
    for (za::SizeT c = 0; c < numChunks; ++c)
    {
        if (counts[c] > 0)
        {
            ZA_MEMCPY(lyingVertices.data() + dst, lyingScratch.chunks[c].data(), counts[c] * sizeof(gfx::Vertex));
            dst += counts[c];
        }
    }
    lyingCount = total;
}

// vr_particle_lying_test [times]: the next view's lying particles (buildLying, in that view: its camera, frustum and
// waves) laid `times` times on this thread alone and on the game's threads (8; always split, however few), the two ways
// interleaved (ABBA), each from cold caches of the liquid's rises (as a view starts): their vertices' hash must be the
// same each way and every time. Prints each way's median time, the lying particles, the vertices and whether the
// liquids are waved in that view, then `vr_particle_lying_test: 1 passed, 0 failed` (or `0 passed, 1 failed`).
struct LyingTestAsk
{
    int times{0}; // asked of the next view with particles (the main thread)
};
mem::ClientMetrics<LyingTestAsk> lyingTestAsk;

void lyingTest()
{
    const int times         = lyingTestAsk.times;
    lyingTestAsk.times      = 0;
    const auto hashVertices = []
    {
        za::U64                    h = 1469598103934665603ull;
        const unsigned char* const b = reinterpret_cast<const unsigned char*>(lyingVertices.data());
        for (za::SizeT k = 0; k < lyingCount * sizeof(gfx::Vertex); k++)
        {
            h = (h ^ b[k]) * 1099511628211ull;
        }
        return h;
    };
    za::Vector<double> ms[2];
    za::U64            first = 0;
    bool               same  = true;
    za::SizeT          verts = 0;
    za::SizeT worked[2]      = {0, 0}; // the crossings' rises worked out (the caches' entries), the last time each way
    // Lookups of a crossing kept for another height or liquid within its half unit (this thread alone, every time): 0
    // means the vertices are those of the cache before wavecache too (it gave the first one's rise for its key).
    za::SizeT others = 0;
    for (int t = 0; t < times * 2; t++)
    {
        const int way = (t & 1) ^ ((t >> 1) & 1); // 0 1 1 0 0 1 1 0 ...
        splitMode     = way == 0 ? Split::Never : Split::Always;
        for (LyingLane& l : lyingScratch.lanes)
        {
            l.rises.frame = -1; // (cold: as a view starts)
        }
        const za::I64 t0 = za::Clock::nowNanoseconds();
        buildLying();
        ms[way].pushBack(static_cast<double>(za::Clock::nowNanoseconds() - t0) * 1e-6);
        const za::U64 h = hashVertices();
        first           = t == 0 ? h : first;
        same            = same && h == first;
        verts           = lyingCount;
        worked[way]     = 0;
        for (const LyingLane& l : lyingScratch.lanes)
        {
            worked[way] += l.rises.frame == r_framecount ? l.rises.count : 0;
            others += way == 0 && l.rises.frame == r_framecount ? l.rises.others : 0;
        }
    }
    splitMode = Split::Auto;
    buildLying(); // (this view's, as usual)
    za::quickSort(ms[0].begin(), ms[0].end());
    za::quickSort(ms[1].begin(), ms[1].end());
    Con_Printf(
        "vr_particle_lying_test: %d lying, %d vertices, liquids %s, %d workers; this thread %.3f ms, threads %.3f "
        "ms (medians of %d); rises worked out %d, %d; other heights %d; hash %016llx %s\n",
        static_cast<int>(lying.size()),
        static_cast<int>(verts),
        water::surfaceFlat() ? "flat" : "waved",
        jobs::workers(),
        ms[0].empty() ? 0.0 : ms[0][ms[0].size() / 2],
        ms[1].empty() ? 0.0 : ms[1][ms[1].size() / 2],
        times,
        static_cast<int>(worked[0]),
        static_cast<int>(worked[1]),
        static_cast<int>(others),
        static_cast<unsigned long long>(first),
        same ? "the same every time" : "DIFFERS");
    testkit::Tally tally;
    tally.check(!lying.empty(), "vr_particle_lying_test", "no lying particles in this view");
    tally.check(same, "vr_particle_lying_test", "the vertices differ between the ways or the times");
    tally.verdict("vr_particle_lying_test");
}

void lyingTest_f()
{
    lyingTestAsk.times = Cmd_Argc() > 1 ? za::clamp(Q_atoi(Cmd_Argv(1)), 1, 500) : 8;
    Con_Printf("vr_particle_lying_test: %d times each way in the next view with particles\n", lyingTestAsk.times);
}

// Outside the timed runs. A lying particle ends the first chunk and the last record moves into
// its slot. Check the original light indices and the compacted colours against serial lighting.
[[nodiscard]] bool fusedLightTest()
{
    const FrameLight light{glm::vec3{0.f}, 64.f, 4096.f, 1.f / 64.f, {1.f, 0.5f, 0.25f}, glm::vec4{0.f}};
    LitFrame         lf{};
    lf.lights     = &light;
    lf.lightCount = 1;
    for (int v = 0; v < 256; v++)
    {
        lf.curve[v] = static_cast<float>(v);
    }
    Particle seed{};
    seed.org         = glm::vec3{0.f};
    seed.lighting    = Lighting::Lit;
    seed.lightmap[0] = 32;
    seed.lightmap[1] = 64;
    seed.color       = {0.5f, 1.f, 0.25f, 0.5f};
    pool.assign(particleChunk + 1, seed);
    pool[0].lighting               = Lighting::Emissive;
    pool[1].org.x                  = light.radius; // outside
    pool[particleChunk - 1].flat   = true;
    pool[particleChunk - 1].liquid = CONTENTS_WATER;
    pool[particleChunk].org.x      = 32.f;
    lightOf.assign(pool.size(), glm::vec3{1.f});
    splitMode = Split::Always;
    za::Vector<gfx::ParticleInstance> upload;
    upload.resize(pool.size());
    const za::SizeT reached = fillInstances(&lf, upload.data());
    if (lying.size() != 1 || lying[0] != particleChunk - 1 || instanceCount != particleChunk)
    {
        return false;
    }
    za::SizeT expected = 0, out = 0;
    for (za::SizeT i = 0; i < pool.size(); i++)
    {
        const Particle& p = pool[i];
        const glm::vec3 l = p.lighting == Lighting::Lit ? litLight(p, lf, expected) : glm::vec3{1.f};
        const glm::vec4 color{glm::vec3{p.color} * l * p.color.a, p.color.a};
        if (lightOf[i] != l || (!p.flat && (instances[out].color != color || upload[out].color != color)))
        {
            return false;
        }
        out += p.flat ? 0 : 1;
    }
    return reached == expected && expected == particleChunk - 1;
}

// vr_particle_jobs_test: the particle passes on the game's threads against this thread alone (archive/ROUND24.md, "Particles on
// the thread pool"). The particles as they are, and a burst of every preset before the view, stepped 240 times at 1/72 s
// (simulate, then fillInstances) from the same start (the particles, the random sequence, the time) on this thread
// alone, then split between the threads in the usual chunks and in small ones: a hash of every particle and instance
// record after each step must be the same each way. Everything is put back as it was. Prints `vr_particle_jobs_test:
// PASS` or `FAIL`. `vr_particle_jobs_test <count>`: a steady pool of that many (the bench: each way's time a step).
void jobsTest_f()
{
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        Con_Printf("vr_particle_jobs_test: FAIL (not in a map)\n");
        return;
    }
    const za::Vector<glm::vec3> savedLight = lightOf;
    const za::Vector<Particle>  saved      = pool;
    const za::FastNonCryptoRng  savedRng   = rng;
    const double                savedTime  = cl.time;
    vec3_t                      fwd, right, up;
    AngleVectors(r_refdef.viewangles, fwd, right, up);
    const glm::vec3 eye = geom::vec(r_refdef.vieworg), f{fwd[0], fwd[1], fwd[2]}, r{right[0], right[1], right[2]};
    // A lost or duplicated event must not perturb the next one or the local effect stream.
    const auto sample = [&](za::U32 seed)
    {
        pool.clear();
        burst(eye, glm::vec3{0.f}, Preset::GunPickup, 16, seed);
        return digest();
    };
    const auto first       = sample(31);
    const auto other       = sample(17);
    const bool independent = first != other && first == sample(31);
    auto       expected    = savedRng;
    const bool seeded      = independent && rng.getI(0, 1000000000) == expected.getI(0, 1000000000);
    Con_Printf("vr_particle_jobs_test: independent creation events %s\n", seeded ? "PASS" : "FAIL");
    pool = saved;
    rng  = za::FastNonCryptoRng{za::U32{0x5eedu}};
    for (int k = 0; k <= static_cast<int>(Preset::BloodTrail); k++)
    {
        const glm::vec3 at = eye + f * 160.f + r * (static_cast<float>(k) - 6.5f) * 24.f;
        (void)spawn(at, glm::normalize(f + glm::vec3{0.f, 0.f, 0.5f}), static_cast<Preset>(k), 400);
    }
    explosion(eye + f * 220.f);
    // `count`: a steady pool of that many instead (the burst's particles copied over and over, lasting, none falling
    // into a liquid): the passes' time at that size on one thread and split (the time is the bench's; the hash the
    // test's).
    const int steady = Cmd_Argc() > 1 ? CLAMP(0, Q_atoi(Cmd_Argv(1)), static_cast<int>(maxParticles) - 64) : 0;
    if (steady > 0 && !pool.empty())
    {
        const za::Vector<Particle> burst = pool;
        pool.clear();
        for (int i = 0; i < steady; i++)
        {
            Particle p = burst[static_cast<za::SizeT>(i) % burst.size()];
            p.org += glm::vec3{0.f, 0.f, static_cast<float>(i / static_cast<int>(burst.size()))};
            p.die    = savedTime + 1000.0;
            p.floor  = -1e9f;
            p.liquid = 0;
            p.plink  = false;
            p.flat   = false;
            if (p.type != Custom && p.type != Static && p.type != Blob && p.type != Rock && p.type != TxSmoke &&
                p.type != TxBigSmoke && p.type != Drip)
            {
                p.type = Custom;
                p.fade = 0.f;
                p.grow = 0.f;
                p.ramp = 0.f;
            }
            p.color.a = 1.f;
            pool.pushBack(p);
        }
    }
    const za::Vector<Particle> start    = pool;
    const za::FastNonCryptoRng startRng = rng;
    constexpr Split            modes[]  = {Split::Never, Split::Always, Split::AlwaysSmall};
    constexpr const char*      names[]  = {"this thread alone", "split, chunks of 2048", "split, chunks of 64"};
    za::U64                    hashes[3]{};
    za::SizeT                  most = 0, last = 0, lyingSeen = 0;
    double                     ms[3]{};
    for (int m = 0; m < 3; m++)
    {
        pool           = start;
        rng            = startRng;
        cl.time        = savedTime;
        splitMode      = modes[m];
        za::U64    h   = 1469598103934665603ull;
        const auto mix = [&h](const void* p, za::SizeT n)
        {
            for (za::SizeT k = 0; k < n; k++)
            {
                h = (h ^ static_cast<const unsigned char*>(p)[k]) * 1099511628211ull;
            }
        };
        za::I64 nanoseconds = 0; // (the passes alone: not the hashing)
        for (int s = 0; s < 240; s++)
        {
            cl.time = savedTime + (s + 1) / 72.0;
            if (lightOf.size() < pool.size() + 64)
            {
                lightOf.resize(pool.size() + 64); // (the rings simulate adds)
            }
            for (glm::vec3& l : lightOf)
            {
                l = glm::vec3{1.f};
            }
            const za::I64 t0 = za::Clock::nowNanoseconds();
            simulate(1.f / 72.f);
            fillInstances();
            nanoseconds += za::Clock::nowNanoseconds() - t0;
            for (const Particle& p : pool)
            {
                const float v[] =
                    {p.org.x,
                     p.org.y,
                     p.org.z,
                     p.vel.x,
                     p.vel.y,
                     p.vel.z,
                     p.color.r,
                     p.color.g,
                     p.color.b,
                     p.color.a,
                     p.angle,
                     p.scale,
                     p.ramp,
                     p.rise,
                     p.cs.x,
                     p.cs.y};
                mix(v, sizeof(v));
                mix(&p.die, sizeof(p.die));
            }
            mix(instances.data(), instanceCount * sizeof(gfx::ParticleInstance));
            mix(&boundsMin, sizeof(boundsMin));
            mix(&boundsMax, sizeof(boundsMax));
            mix(lying.data(), lying.size() * sizeof(za::U32));
            most = za::max(most, pool.size());
            lyingSeen += lying.size();
        }
        ms[m]     = static_cast<double>(nanoseconds) * 1e-6 / 240.0;
        last      = pool.size();
        hashes[m] = h;
    }
    const bool litSame = fusedLightTest();
    if (!litSame)
    {
        Con_Printf("vr_particle_jobs_test: fused particle lighting differs\n");
    }
    lightOf   = savedLight;
    splitMode = Split::Auto;
    pool      = saved;
    rng       = savedRng;
    cl.time   = savedTime;
    lying.clear();
    instanceCount = 0;
    for (int m = 0; m < 3; m++)
    {
        Con_Printf("vr_particle_jobs_test: %-22s hash %016llx (%.3f ms a step)\n",
                   names[m],
                   static_cast<unsigned long long>(hashes[m]),
                   ms[m]);
    }
    const bool same = seeded && litSame && hashes[0] == hashes[1] && hashes[0] == hashes[2];
    Con_Printf("vr_particle_jobs_test: 240 steps, up to %d particles (%d at the end, %d lying seen), %d workers%s: %s\n",
               static_cast<int>(most),
               static_cast<int>(last),
               static_cast<int>(lyingSeen),
               jobs::workers(),
               jobs::parallel() ? "" : " (vr_jobs_parallel 0: nothing split)",
               same ? "PASS" : "FAIL");
}

} // namespace qvr::particles

// Whether sprites (explosions, bubbles) are left for VR_SceneEffects_Draw, soft (not in a direct view: it has no
// distances to fade by).
extern "C" int VR_SoftSprites(void)
{
    return qvr::particles::softOn();
}

// R_DrawSpriteModelsSoft: a sprite's fade distance (as a puff of that radius). Not moved towards the eye: it writes
// depth, as in the opaque pass, and would hide the particles in front of where it is (the explosion's smoke); an
// explosion is set 8 units out from what the rocket hit.
extern "C" float VR_SoftSpriteFade(float radius)
{
    const glm::vec3 curve = qvr::particles::puffCurve();
    return za::clamp(radius * curve.x, curve.y, curve.z) * qvr::particles::softScale();
}

namespace qvr::particles
{

// The near fade's and the size cap's limits as the particle vertex shader applies them (vr_gfx_gl.cpp): none within
// `cull2` (squared) of the eye, none more than `capHalf` pixels from middle to edge (0: no cap).
struct DrawnLimits
{
    float cull2, capHalf;
};
[[nodiscard]] DrawnLimits drawnLimits(float viewHeight)
{
    const float cull = nearLimits().cull;
    return {cull * cull, za::clamp(vr_particle_max_screen.value, 0.f, 4.f) * 0.5f * viewHeight};
}
// A particle's half size on the screen as drawn, `w` from the eye along the view.
[[nodiscard]] float drawnHalf(const gfx::ParticleInstance& q, const glm::vec3& eye, float w, float pixelScale, const DrawnLimits& lim)
{
    const glm::vec3 d = q.org - eye;
    if (glm::dot(d, d) < lim.cull2)
    {
        return 0.f;
    }
    const float half = q.half * pixelScale / w;
    return lim.capHalf > 0.f ? za::min(half, lim.capHalf) : half;
}

// The eye that a frame's choices are made by: of two in one view the first, as with an eye a pass, where the first one
// drawn chooses for both.
struct FirstEye
{
    glm::mat4 viewProjection;
    glm::vec3 at, forward;
    int       seat;
};
[[nodiscard]] FirstEye firstEye(const r_view_t& v)
{
    FirstEye e{{}, geom::vec(v.origin[0]), geom::vec(v.axes[0]), v.seat};
    static_assert(sizeof(e.viewProjection) == sizeof(v.viewproj[0]));
    ZA_MEMCPY(&e.viewProjection[0][0], v.viewproj[0], sizeof(v.viewproj[0]));
    return e;
}

// How much of the view this frame's large particles cover (split: which are large), in views: roughly, by each one's
// middle (not its streak), each at most the whole view.
[[nodiscard]] float largeCover(const gfx::ParticleSplit& split, const FirstEye& eye, float enough = 0.f)
{
    const float screen = split.viewWidth * split.viewHeight;
    if (screen <= 0.f)
    {
        return 0.f;
    }
    // The decision needs only the threshold. Only the frame log wants the total.
    const float       stop = enough > 0.f ? enough * screen : ZA_FLOAT_MAX;
    float             area = 0.f;
    const DrawnLimits lim  = drawnLimits(split.viewHeight);
    for (za::SizeT i = 0; i < instanceCount; i++)
    {
        const gfx::ParticleInstance& q = instances[i];
        const float                  w = glm::dot(q.org - eye.at, eye.forward);
        if (w <= 1.f)
        {
            continue;
        }
        const float half = drawnHalf(q, eye.at, w, split.pixelScale, lim);
        if (half > 0.f && half >= split.largePixels)
        {
            area += za::min(4.f * half * half, screen);
            if (area >= stop && area / screen >= enough)
            {
                break;
            }
        }
    }
    return area / screen;
}

// A choice made once a frame for all of a seat's own views, in the first of them (gather: a view through a gate, drawn
// before them, and a still take no part). The last frame's stays for the next one's threshold.
struct FrameChoice
{
    bool on{false};
    int  frame{-1};
};
FrameChoice halfRes[MAX_SPLITSEATS], reverseOrder[MAX_SPLITSEATS]; // seat-shared: one a seat, by the view's

// Whether this frame's particles are drawn at half size (vr_particle_halfres): for every view (the eyes alike), when
// they would cover enough of the first one to pay for blending them in (and clearing their target): from a view and a
// half of them, until under one.
[[nodiscard]] bool halfResThisFrame(const gfx::ParticleSplit& split, const FirstEye& eye)
{
    FrameChoice& c = halfRes[eye.seat];
    if (c.frame != host_framecount)
    {
        c.frame               = host_framecount;
        const float threshold = c.on ? 1.f : 1.5f;
        c.on = vr_particle_halfres_force.value != 0.f || largeCover(split, eye, threshold) >= threshold;
    }
    return c.on;
}

// How many times over this frame's particles cover the view: each one's square (its middle's, not its streak) where
// it is on the screen, in views (not what the scene hides of them).
[[nodiscard]] float screenCover(const gfx::ParticleSplit& split, const FirstEye& eye, float enough = 0.f)
{
    const float width = split.viewWidth, height = split.viewHeight;
    if (width <= 0.f || height <= 0.f)
    {
        return 0.f;
    }
    const float       stop = enough > 0.f ? enough * (width * height) : ZA_FLOAT_MAX;
    const DrawnLimits lim  = drawnLimits(height);
    float             area = 0.f;
    for (za::SizeT i = 0; i < instanceCount; i++)
    {
        const gfx::ParticleInstance& q    = instances[i];
        const glm::vec4              clip = eye.viewProjection * glm::vec4{q.org, 1.f};
        if (clip.w <= 1.f)
        {
            continue;
        }
        const float half = drawnHalf(q, eye.at, clip.w, split.pixelScale, lim);
        const float x = (clip.x / clip.w * 0.5f + 0.5f) * width, y = (clip.y / clip.w * 0.5f + 0.5f) * height;
        const float across = za::min(x + half, width) - za::max(x - half, 0.f);
        const float down   = za::min(y + half, height) - za::max(y - half, 0.f);
        if (across > 0.f && down > 0.f)
        {
            area += across * down;
            if (area >= stop && area / (width * height) >= enough)
            {
                break;
            }
        }
    }
    return area / (width * height);
}

// Whether this frame's particles are composited in reverse order, skipping what is hidden (vr_particle_saturate): for
// every view, when all of them would cover enough of the first one to pay for the target's clear, the opaque marks and
// the blend into the scene: from vr_particle_saturate_cover views of them, until under two thirds of that (0: always).
[[nodiscard]] bool reverseOrderThisFrame(const gfx::ParticleSplit& split, const FirstEye& eye)
{
    if (vr_particle_saturate.value == 0.f)
    {
        return false;
    }
    FrameChoice& c = reverseOrder[eye.seat];
    if (c.frame != host_framecount)
    {
        c.frame               = host_framecount;
        const float from      = za::max(0.f, vr_particle_saturate_cover.value);
        const float threshold = c.on ? from * (2.f / 3.f) : from;
        c.on                  = threshold <= 0.f || screenCover(split, eye, threshold) >= threshold;
    }
    return c.on;
}

// vr_frame_log: this frame's particles in its first own view (`framelog:` lines): live, drawn, how many within half a
// metre of the eye, how many times over they cover the view (and the large ones), and how they are drawn.
int loggedFrame = -1;

void logFrame(const gfx::ParticleSplit& split, const FirstEye& eye, bool half)
{
    const float nearUnits = units::metresToUnits() * 0.5f;
    int         nearCount = 0;
    for (za::SizeT i = 0; i < instanceCount; i++)
    {
        const glm::vec3 d = instances[i].org - eye.at;
        nearCount += glm::dot(d, d) < nearUnits * nearUnits ? 1 : 0;
    }
    profile::systems::frameLogLine(
        va("framelog: %d particles %d live, %d drawn, %d within 0.5 m, cover %.2f views (large %.2f), half %d, "
           "reverse %d, view %dx%d, half targets made %d\n",
           host_framecount,
           liveCount(),
           static_cast<int>(instanceCount),
           nearCount,
           screenCover(split, eye),
           largeCover(split, eye),
           half ? 1 : 0,
           reverseOrderThisFrame(split, eye) ? 1 : 0,
           static_cast<int>(split.viewWidth),
           static_cast<int>(split.viewHeight),
           gfx::halfTargetsMade()));
}

// What a view draws of the particles, from its gather to its last draw (r_passes.c draws a view whole before the next
// one gathers).
struct SceneDraw
{
    bool               drawn{false};  // particles in view or lying on the waves
    bool               inView{false}; // the particles' bounds in the view
    bool               soft{false};   // fading by the scene's distances
    bool               half{false};
    bool               under{false}; // in reverse order
    int                retroSet{0};
    gfx::ParticleSplit split{};
};
SceneDraw scene; // seat-shared: made anew by every view's gather

// The frame's particles, once: simulated, lit, their records made and uploaded.
void buildFrame()
{
    builtFrame = host_framecount;
    if (vr_debug_particle_waste.value != 0.f)
    {
        drainWaste(); // the last frame's (vr_particle_waste_report)
    }
    {
        QVR_PROFILE("particle sim");
        run();
    }
    LitFrame lf;
    bool     fuse;
    {
        QVR_PROFILE("particle light");
        fuse = lightParticles(lf); // after the first view's R_PushDlights
    }
    QVR_PROFILE("particle verts");
    buildInstances(fuse ? &lf : nullptr);
}

// The particles' CPU work (once a frame), this view's lying ones, and which passes the view needs for them.
void gather(r_view_t& v)
{
    // The simulation and the records for the GPU once a frame, then this view's pieces lying on the waves (those in its
    // frustum). The shore's foam first (once a frame: its own clock).
    if ((cl.protocolflags & PRFL_QUAKEVR) && builtFrame != host_framecount)
    {
        QVR_PROFILE("particle shore foam");
        shoreFoam();
    }
    SceneDraw& d = scene;
    d            = {};
    lyingCount   = 0;
    if ((cl.protocolflags & PRFL_QUAKEVR) && !pool.empty() && atlas)
    {
        if (builtFrame != host_framecount)
        {
            buildFrame();
        }
        else if (batch.count > 0 && batch.serial != static_cast<unsigned>(qvk_frame_number()))
        {
            batch = gfx::uploadParticles({instances.data(), instanceCount}, instancesTrim, cellUv); // (a modal message's frames)
        }
        {
            QVR_PROFILE("particle lying");
            buildLying();
        }
        if (lyingTestAsk.times > 0)
        {
            lyingTest(); // (vr_particle_lying_test)
        }
        if (instanceCount > 0)
        {
            vec3_t mins = {boundsMin.x, boundsMin.y, boundsMin.z};
            vec3_t maxs = {boundsMax.x, boundsMax.y, boundsMax.z};
            d.inView    = !R_CullBox(mins, maxs);
        }
    }
    d.drawn    = d.inView || lyingCount > 0;
    d.retroSet = retro::categorySet(retro::Category::Particles);

    // A direct view has no passes beside the scene's, and through a teleporter no distances are to be had (its depth is
    // oblique): hard ones at full size.
    const bool distances = !v.direct && v.kind != R_VIEW_PORTAL;
    d.soft               = distances && softOn();

    // Retro particles have a half-size setting of their own, on by default like the others': it keeps the world grid and
    // the palette but trades some edge detail for lower overdraw.
    // (Quake's projection: its rows swapped about, as R_DrawParticles reads it: 1 / tan(fov y / 2) at [2][1].)
    d.split              = gfx::ParticleSplit{za::abs(r_matproj[2 * 4 + 1]) * 0.5f * static_cast<float>(v.area.h),
                                              d.retroSet > 0 ? za::max(0.f, vr_particle_retro_halfres_pixels.value)
                                                             : za::max(0.f, vr_particle_halfres_pixels.value),
                                              static_cast<float>(v.area.w),
                                              static_cast<float>(v.area.h)};
    const bool allowHalf = d.retroSet > 0 ? vr_particle_retro_halfres.value != 0.f : vr_particle_halfres.value != 0.f;
    // A view through a gate and a still have a camera and a size of their own, not the eyes': they neither make nor
    // take the frame's choices, and draw their particles at full size, each blended in turn.
    if (d.inView && v.kind != R_VIEW_PORTAL && v.kind != R_VIEW_STILL)
    {
        const FirstEye eye = firstEye(v);
        // (Also in the frames composited in reverse order, the densest: at 2784 an eye 1.4 against 5.0 ms at full size,
        // archive/ROUND22.md "Half resolution in the densest frames".)
        d.half = distances && allowHalf && halfResThisFrame(d.split, eye);
        // The large ones at half size, the small ones (if there is such a thing) in reverse order over them.
        d.under = !v.direct && v.samples <= 1 && (!d.half || d.split.largePixels > 0.f) &&
                  reverseOrderThisFrame(d.split, eye);
        if (loggedFrame != host_framecount && profile::systems::frameLogOn())
        {
            loggedFrame = host_framecount;
            logFrame(d.split, eye, d.half);
        }
    }

    // The opaque scene's distances, for the soft ones: only when a soft sprite or particle is drawn, or particles at half
    // size (hidden behind them). The particles fade against the soft sprites too, which write depth: made again after them.
    const bool sprites = R_SoftSpritesPending();
    if ((d.drawn || sprites) && (d.soft || d.half))
    {
        v.wants_distances = true;
        v.wants_late_distances |= sprites && d.drawn;
    }
    v.wants_halfparticles = d.half;
    v.wants_under         = d.under;
}

// How the view's particles are drawn over its scene: hard while its distances are none.
[[nodiscard]] gfx::State stateIn(const r_view_t& v)
{
    return {.shade          = gfx::Shade::Texture,
            .blend          = gfx::Blend::Premultiplied,
            .depthTest      = true,
            .depthWrite     = false,
            .sceneDistances = scene.soft ? v.set.image[QVK_VI_DISTANCES] : 0,
            .retro          = scene.retroSet}; // retro textures (vr_retro.hpp)
}

// The view's particles: the lying ones, then the rest (at half size, or full).
void drawScene(const r_view_t& v)
{
    const SceneDraw& d = scene;
    drawCores();
    QVR_PROFILE("particle upload"); // (the draw calls; the records were uploaded once this frame)
    const gfx::State state = stateIn(v);
    if (lyingCount > 0)
    {
        gfx::draw({lyingVertices.data(), lyingCount}, gfx::sceneViewProjection(), state, atlas); // first: under the rest
        lyingCount = 0;
    }
    if (d.inView)
    {
        // Moved towards the eye only when the scene's distances are read (else not soft at all). At half size: all of
        // them (vr_particle_halfres_pixels 0), or the large ones, blended in under the small ones.
        // (With particles at half size and one sample r_passes.c gives a pass that leaves the depth alone: DepthRead.)
        const bool halfDrawn = d.half && gfx::drawParticlesHalf(v.samples <= 1);
        if (!halfDrawn || d.split.largePixels > 0.f)
        {
            gfx::drawParticles(batch,
                               state.sceneDistances != 0,
                               state,
                               atlas,
                               halfDrawn ? gfx::ParticlePass::Small : gfx::ParticlePass::All,
                               d.split,
                               d.under);
        }
    }
}

} // namespace qvr::particles

extern "C" bool VR_Particles_Gather(r_view_t* v)
{
    using namespace qvr;
    QVR_PROFILE("vr particles");
    particles::gather(*v);
    return particles::scene.drawn;
}

// The large particles at half size, in a pass of their own before the scene's that shows them.
extern "C" void VR_ParticlesHalf_Between(r_view_t* v)
{
    using namespace qvr;
    using namespace qvr::particles;
    QVR_GPU_PROFILE("half size");
    const gfx::Texture distances = stateIn(*v).sceneDistances;
    if (scene.half)
    {
        (void)gfx::prepareParticlesHalf(*v, batch, distances != 0, atlas, scene.split, distances != 0, scene.retroSet);
    }
}

// The rest in reverse order (vr_particle_saturate), in passes of their own too.
extern "C" void VR_ParticlesUnder_Between(r_view_t* v)
{
    using namespace qvr;
    using namespace qvr::particles;
    QVR_GPU_PROFILE("reverse order");
    if (scene.under)
    {
        const gfx::State state = stateIn(*v);
        (void)gfx::prepareParticlesUnder(*v,
                                         batch,
                                         state.sceneDistances != 0,
                                         state,
                                         atlas,
                                         v->halfparticles.id ? gfx::ParticlePass::Small : gfx::ParticlePass::All,
                                         scene.split);
    }
}

// The effects over the translucent liquids and models, those that the sun's light is laid over: the webs, the sprites
// that the opaque pass left (soft), the texts, the flashlight's beam, the rain.
extern "C" void VR_SceneEffects_Draw(qvk_cmd* c, const r_view_t* v)
{
    using namespace qvr;
    QVR_GPU_PROFILE("vr scene effects");
    {
        QVR_PROFILE("cobwebs frame"); // (burncost: the profile's "cobwebs" row: the webs' vertices made, their draw)
        ambwebs::drawTranslucent();   // the cobwebs and the flies (vr_amb_webs.cpp, vr_amb_flies.cpp)
    }
    if (R_SoftSpritesPending())
    {
        QVR_GPU_PROFILE("sprites");
        // Hard sprites only need entity alpha. No depth texture is available in these views.
        R_DrawSpriteModelsSoft(v->direct || v->kind == R_VIEW_PORTAL ? 0 : particles::stateIn(*v).sceneDistances);
    }
    text3d::drawTranslucent(); // the floating texts, the wrist log (vr_text3d.cpp)
    if (!stereo::isStill())
    {
        flashlight::drawTranslucent(); // the flashlight's visible beam (vr_flashlight.cpp)
    }
    weather::drawTranslucent(c); // the rain's drops and splashes (vr_rain.cpp)
}

// Then, over the sun's light: the rest of the translucent effects, the particles last, depth-tested against the scene.
// Nothing here may write depth: with particles at half size the pass can't. particlegpu: the effects in their own
// scope, "vr scene effects", not in "vr particles".
extern "C" void VR_SceneTranslucent_Draw(qvk_cmd* /*c*/, const r_view_t* v)
{
    using namespace qvr;
    {
        QVR_GPU_PROFILE("vr scene effects");
        ambshafts::drawTranslucent();   // light shafts, glows and dust motes (vr_amb_shafts.cpp)
        weaponfx::drawTranslucent();    // the bullet tracers (vr_weaponfx.cpp)
        lootbeams::drawTranslucent();   // the pillars of light over loot lying about (vr_lootbeams.cpp)
        hubmark::drawTranslucent();     // the ray of light on the hub's chosen pillar (vr_hubmark.cpp)
        muzzlewisps::drawTranslucent(); // the smoke wisps off your guns' barrels after firing (vr_muzzlewisps.cpp)
        lines::drawInScene();           // the lightning's arcs (vr_shock.cpp), depth-tested
    }
    if (particles::scene.drawn)
    {
        QVR_GPU_PROFILE("vr particles");
        particles::drawScene(*v);
    }
}

// R_TrimTargets, once a frame: the particles' targets that no view used for `idle` frames go.
extern "C" void VR_TrimParticleTargets(unsigned idle)
{
    qvr::gfx::trimSceneTargets(idle);
}

namespace
{

// The grenades' trails as last logged (VR_GrenadeTrail, developer 1: a line as one starts or stops), by entity.
struct GrenadeTrailLog
{
    za::Bitset<MAX_EDICTS> seen, smoking;
};
GrenadeTrailLog grenadeTrails;

} // namespace

// A grenade's smoke trail: not a hand grenade with its pin in (vr_grenade.qc: skin 1 of progs/grenade.mdl, of the
// multi-grenade's progs/mervup.mdl or of the proximity grenade's progs/proxbomb.mdl, muted by make_grenade_skins.py
// until it is armed).
extern "C" int VR_GrenadeTrail(int ent)
{
    if (ent <= 0 || ent >= cl.num_entities)
    {
        return 1;
    }
    const entity_t& e           = cl_entities[ent];
    constexpr int   unarmedSkin = 1;
    const bool      smokes      = !(e.model && e.skinnum == unarmedSkin && qvr::modelmeta::isQuakeGrenade(e.model));
    // developer 1: each grenade's trail as it starts or stops.
    const auto n = static_cast<za::SizeT>(ent);
    if (developer.value && (!grenadeTrails.seen[n] || grenadeTrails.smoking[n] != smokes))
    {
        grenadeTrails.seen.set(static_cast<za::SizeT>(n));
        grenadeTrails.smoking.setBit(static_cast<za::SizeT>(n), smokes);
        Con_DPrintf("grenade %d (%s, skin %d): smoke trail %s\n",
                    ent,
                    e.model ? e.model->name : "?",
                    e.skinnum,
                    smokes ? "on" : "off");
    }
    return smokes;
}

// Quake's own effects, when Quake VR's particles are on (as the old engine drew them).
extern "C" int VR_RunParticleEffect(const float* org, const float* dir, int color, int count)
{
    QVR_PROFILE("particle spawn");
    using namespace qvr;
    using namespace qvr::particles;
    if (!(cl.protocolflags & PRFL_QUAKEVR))
    {
        return 0;
    }
    const glm::vec3 o{org[0], org[1], org[2]};
    const glm::vec3 d{dir[0], dir[1], dir[2]};
    if (count == 1024)
    {
        return spawn(o, d, Preset::Explosion, 1); // Quake's "explosion" count
    }
    if (color >= 64 && color < 80)
    {
        return spawn(o, d, Preset::Blood, za::max(1, count / 8));
    }
    if (!vr_particles.value || !ensureAtlas())
    {
        return 0;
    }
    // A scrag's spit and a hell knight's spike on a wall (TE_WIZSPIKE, TE_KNIGHTSPIKE).
    if ((color == 20 && count == 30) || (color == 226 && count == 20))
    {
        magicImpact(o, color == 20 ? scragGreen : knightOrange, count);
        return 1;
    }
    // Impacts: the bullet puff in the effect's colour.
    bulletPuff(o, d, color, count);
    return 1;
}

extern "C" int VR_ParticleExplosion(const float* org)
{
    QVR_PROFILE("particle spawn");
    using namespace qvr;
    using namespace qvr::particles;
    return (cl.protocolflags & PRFL_QUAKEVR) && spawn({org[0], org[1], org[2]}, glm::vec3{0.f}, Preset::Explosion, 1);
}

extern "C" int VR_ParticleExplosion2(const float* org, int colorStart, int colorLength)
{
    using namespace qvr;
    using namespace qvr::particles;
    if (!(cl.protocolflags & PRFL_QUAKEVR) || !vr_particles.value || !ensureAtlas())
    {
        return 0;
    }
    explosion2({org[0], org[1], org[2]}, colorStart, colorLength);
    return 1;
}

// Quake's trails (CL_RocketTrail, R_RocketTrail's types) and splashes (r_part.c), when Quake VR's
// particles are on. A trail is as big as the model leaving it (a lava ball's bigger than a rocket's).
extern "C" int VR_EntityTrail(int ent, int type)
{
    QVR_PROFILE("particle spawn");
    using namespace qvr::particles;
    if (!enabled() || ent <= 0 || ent >= cl.num_entities)
    {
        return 0;
    }
    const entity_t& e    = cl_entities[ent];
    float           size = 1.f;
    if (e.model)
    {
        const glm::vec3 extent{e.model->maxs[0] - e.model->mins[0],
                               e.model->maxs[1] - e.model->mins[1],
                               e.model->maxs[2] - e.model->mins[2]};
        size = za::clamp(glm::length(extent) * 0.5f / 9.f, 0.7f, 2.5f);
    }
    if ((type & 127) == 1 && qvr::vr_adgun_bolt_fx.value &&
        adElectricBolt(e.model)) // AD support: its plasma rifles' bolt: electric, not grenade smoke
    {
        const glm::vec3 from{e.trailorg[0], e.trailorg[1], e.trailorg[2]};
        const glm::vec3 to{e.origin[0], e.origin[1], e.origin[2]};
        electricTrail(from, to);
        if (qvr::worldtrace::isLiquid(qvr::worldtrace::clientLiquidContents(from)) ||
            qvr::worldtrace::isLiquid(qvr::worldtrace::clientLiquidContents(to)))
        {
            (void)projectileBubbleTrail(from, to, 5.f, 0.56f, 1.2f);
        }
        return 1;
    }
    rocketTrail({e.trailorg[0], e.trailorg[1], e.trailorg[2]}, {e.origin[0], e.origin[1], e.origin[2]}, type, size);
    return 1;
}

namespace
{
// Sample the distance the bolt actually travelled, at Quake's 72 Hz. Its last network position and
// fixed launch speed put each sample on the same clock through interpolation or missed snapshots.
// CL_ResetTrail clears the segment after a teleport or a new entity. The pre-launch bolt hardly moves.
void plasmaTrail(int number, const entity_t& e)
{
    using namespace qvr;
    const auto  from = geom::vec(e.trailorg);
    const auto  to   = geom::vec(e.origin);
    const float len  = glm::distance(from, to);
    if (len < 0.01f || len > 256.f)
    {
        return;
    }
    constexpr double ticksPerUnit = 72.0 / protocol::plasmaSpeed;
    const double     end          = 72.0 * e.msgtime - glm::distance(geom::vec(e.msg_origins[0]), to) * ticksPerUnit;
    const double     span         = len * ticksPerUnit;
    const double     begin        = end - span;
    // Midpoints keep rounding of network coordinates away from tick boundaries.
    const auto first = static_cast<za::I64>(za::floor(begin + 0.5));
    const auto last  = static_cast<za::I64>(za::floor(end + 0.5));
    for (auto tick = first; tick < last; ++tick)
    {
        const float fraction = static_cast<float>((static_cast<double>(tick) + 0.5 - begin) / span);
        const auto  seed     = hashU32(static_cast<za::U32>(number)) ^ static_cast<za::U32>(tick);
        particles::boltBurst(from + fraction * (to - from), particles::Bolt::Plasma, seed);
    }
}
} // namespace

extern "C" void VR_ProjectileTrail(int number, const entity_t* projectile, int protocolflags)
{
    using namespace qvr;
    using namespace qvr::particles;
    const entity_t& e = *projectile;
    if (!e.model)
    {
        return;
    }
    const modelmeta::ModelMetadata& meta = modelmeta::get(e.model);
    if (meta.is(modelmeta::Id::RoguePlasma))
    {
        if (protocolflags & PRFL_QUAKEVR_CLIENT_FX)
        {
            plasmaTrail(number, e);
        }
        return;
    }
    if (!enabled())
    {
        return;
    }
    float spacing = 0.f;
    float scale   = 0.f;
    float spread  = 0.f;
    if (meta.is(modelmeta::Id::Spike) || meta.is(modelmeta::Id::AdProjNg) || meta.is(modelmeta::Id::AdProjNgRed) ||
        meta.is(modelmeta::Id::DwHellBullet))
    {
        spacing = 6.5f;
        scale   = 0.48f;
        spread  = 1.0f;
    }
    else if (meta.is(modelmeta::Id::SSpike) || meta.is(modelmeta::Id::Lspike) || meta.is(modelmeta::Id::Lasrspik) ||
             meta.is(modelmeta::Id::Laser) || meta.is(modelmeta::Id::AdProjSng) || meta.is(modelmeta::Id::AdProjPlasma) ||
             meta.is(modelmeta::Id::AdProjPgPlasma) || meta.is(modelmeta::Id::VrFlare))
    {
        spacing = 5.0f;
        scale   = 0.56f;
        spread  = 1.2f;
    }
    else
    {
        return;
    }
    const glm::vec3 from{e.trailorg[0], e.trailorg[1], e.trailorg[2]};
    const glm::vec3 to{e.origin[0], e.origin[1], e.origin[2]};
    const float     len = glm::length(to - from);
    if (len < 0.5f || len > 256.f)
    {
        return;
    }
    if (worldtrace::isLiquid(worldtrace::clientLiquidContents(from)) ||
        worldtrace::isLiquid(worldtrace::clientLiquidContents(to)))
    {
        (void)projectileBubbleTrail(from, to, spacing, scale, spread);
    }
}

extern "C" int VR_BlobExplosion(const float* org)
{
    using namespace qvr::particles;
    if (!enabled())
    {
        return 0;
    }
    blobExplosion({org[0], org[1], org[2]});
    return 1;
}

extern "C" int VR_LavaSplash(const float* org)
{
    using namespace qvr::particles;
    if (!enabled())
    {
        return 0;
    }
    lavaSplash({org[0], org[1], org[2]});
    return 1;
}

extern "C" int VR_TeleportSplash(const float* org)
{
    using namespace qvr::particles;
    if (!enabled())
    {
        return 0;
    }
    teleportSplash({org[0], org[1], org[2]});
    return 1;
}
