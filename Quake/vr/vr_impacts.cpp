// vr_impacts.cpp -- see vr_impacts.hpp.

#include "vr_clientstamp.hpp"
#include "vr_impact_table.hpp"
#include "q_types.h"
#include "cvar_type.h"
#include "vr_ambient.hpp"
#include "vr_impacts.hpp"
#include "vr_impact_shared.h"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_gunfx.hpp"
#include "cvars/vr_cvars_misc_g.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "vr_debris.hpp"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/geometric.hpp>
#include "common.h"
#include "mathlib.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "q_sound.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "vr_gunfx.hpp"
#include "vr_particles.hpp"
#include "vr_physsound.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"
#include "vr_sndlayer.hpp"
#include "vr_trace_client.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Container/Array.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"
#include "vr_api_proto.h"

#include <stdlib.h>


namespace qvr::impacts
{

using namespace catalog;
namespace
{
using sndlayer::LayeredSound;
using sndlayer::SoundFx;
using sndlayer::SoundLayer;

constexpr const char* softH[takes] = {"vr/phys/soft_h1.wav", "vr/phys/soft_h2.wav", "vr/phys/soft_h3.wav"};
constexpr const char* softM[takes + 1] = {"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"};
constexpr const char* woodH[takes]  = {"vr/phys/wood_h1.wav", "vr/phys/wood_h2.wav", "vr/phys/wood_h3.wav"};
constexpr const char* woodM[takes]  = {"vr/phys/wood_m1.wav", "vr/phys/wood_m2.wav", "vr/phys/wood_m3.wav"};
constexpr const char* metalL[takes] = {"vr/phys/metal_l1.wav", "vr/phys/metal_l2.wav", "vr/phys/metal_l3.wav"};
constexpr const char* rics[takes]   = {"weapons/ric1.wav", "weapons/ric2.wav", "weapons/ric3.wav"};

constexpr za::Array<LayeredSound, surfaceSets * takes> makeSurfaceSounds()
{
    za::Array<LayeredSound, surfaceSets * takes> out{};
    for (int i = 0; i < takes; i++)
    {
        const float f = static_cast<float>(i);
        // (source, rate, gain, delay, length, fade)
        out[0 * takes + i] = {surfaceNames[0][i],
                              {{softH[i], 1.3f + 0.06f * f, 0.9f, 0.f, 0.16f, 0.08f},
                               {"weapons/tink1.wav", 0.5f + 0.06f * f, 0.28f, 0.f, 0.06f, 0.04f},
                               {"weapons/bounce.wav", 1.6f, 0.3f, 0.f, 0.09f, 0.05f},
                               {softM[i + 1], 2.2f, 0.25f, 0.03f, 0.08f, 0.05f}},
                              0.8f,
                              SoundFx{0.f, 0.f, 0.f, 0.f, 0.9f}};
        out[1 * takes + i] = {surfaceNames[1][i],
                              {{softM[i], 0.9f + 0.05f * f, 1.f, 0.f, 0.2f, 0.12f},
                               {"weapons/bounce.wav", 1.05f, 0.45f, 0.f, 0.12f, 0.08f}},
                              0.6f,
                              SoundFx{1300.f, 0.f, 0.f, 0.f, 0.85f}};
        out[2 * takes + i] = {surfaceNames[2][i],
                              {{rics[i], 1.06f, 0.8f, 0.f, 0.f, 0.f}, {metalL[i], 1.7f, 0.35f, 0.f, 0.2f, 0.12f}},
                              0.5f,
                              SoundFx{0.f, 0.f, 0.f, 0.f, 0.9f}};
        out[3 * takes + i] = {surfaceNames[3][i],
                              {{woodH[i], 1.4f + 0.06f * f, 0.95f, 0.f, 0.14f, 0.08f},
                               {"weapons/tink1.wav", 0.68f, 0.25f, 0.f, 0.05f, 0.03f}},
                              0.6f,
                              SoundFx{0.f, 0.f, 0.f, 0.f, 0.9f}};
        out[4 * takes + i] = {surfaceNames[4][i],
                              {{softM[i], 1.7f + 0.08f * f, 0.85f, 0.f, 0.09f, 0.05f},
                               {"weapons/tink1.wav", 0.6f, 0.18f, 0.f, 0.04f, 0.03f}},
                              0.6f,
                              SoundFx{0.f, 0.f, 0.f, 0.f, 0.85f}};
        out[5 * takes + i] = {surfaceNames[5][i],
                              {{softM[i], 1.2f + 0.06f * f, 0.9f, 0.f, 0.11f, 0.07f}},
                              0.5f,
                              SoundFx{1800.f, 0.f, 0.f, 0.f, 0.8f}};
        out[6 * takes + i] = {surfaceNames[6][i],
                              {{woodM[i], 1.75f + 0.08f * f, 0.9f, 0.f, 0.09f, 0.05f}},
                              0.5f,
                              SoundFx{0.f, 0.f, 0.f, 0.f, 0.85f}};
    }
    return out;
}

constexpr za::Array<LayeredSound, surfaceSets * takes> surfaceSounds = makeSurfaceSounds();

constexpr glm::vec3 dustColours[materials] =
    {{0.f, 0.f, 0.f},
     {0.66f, 0.62f, 0.55f},
     {0.55f, 0.46f, 0.35f},
     {0.5f, 0.5f, 0.5f},
     {0.7f, 0.6f, 0.45f},
     {0.f, 0.f, 0.f},
     {0.f, 0.f, 0.f},
     {0.f, 0.f, 0.f},
     {0.f, 0.f, 0.f}};
constexpr const char* materialNames[] = {"none", "stone", "dirt", "metal", "wood", "flesh", "armour", "torch", "grenade"};
static_assert(za::getArraySize(materialNames) == materials);
constexpr const char* kindNames[] = {"bullet", "nail", "supernail", "bolt", "pellet", "blow", "blade", "splash", "saw", "bash"};
static_assert(za::getArraySize(kindNames) == kinds);

constexpr int   maxLookups    = 16;    // surface lookups a frame at most (a shotgun's pellets: 6 to 14)
constexpr float boltHazeEvery = 0.06f; // seconds between a beam's haze puffs

za::FastNonCryptoRng rng{0xC2B2AE3D27D4EB4Full}; // (visual only)
lightcache_t         lightCache;                 // (the hit's place's light)

struct Frame
{
    double time{-1.0};
    int    lookups{0};
};
Frame frame;

struct BeamHaze
{
    int         ent{-1};
    ClientStamp last;
};
BeamHaze beams[8];

// The surfaces' sounds' cap: at most maxSoundsPerFrame a frame (a shotgun's pellets: one or two, not a dozen), and none
// within spotRadius of one played less than spotGap ago (a nailgun's stream on one wall: a sound per nail at most
// every spotGap, every other nail of a super nailgun; Quake's own tink still plays with each nail).
constexpr int    maxSoundsPerFrame = 2;
constexpr float  spotRadius        = 64.f;
constexpr double spotGap           = 0.12;

struct SoundSpot
{
    glm::vec3 at{0.f};
    double    time{-1e9};
};

struct SoundCap
{
    double    frameTime{-1.0};
    int       played{0};
    SoundSpot spots[8]{};
    int       next{0};
};
SoundCap soundCap;

[[nodiscard]] Material ofTexture(const char* name)
{
    switch (debris::materialOf(name))
    {
        case debris::Material::None:
            return Material::None;
        case debris::Material::Natural:
            return Material::Dirt;
        case debris::Material::Metal:
            return Material::Metal;
        case debris::Material::Wood:
            return Material::Wood;
        default:
            return Material::Stone; // fieldstone, masonry, brick, the rest
    }
}

struct Surface
{
    glm::vec3   at{0.f};
    glm::vec3   normal{0.f, 0.f, 1.f};
    Material    material{Material::None};
    const char* texture{""};
};

// The world's surface nearest `org` within `reach` (along `prefer` first, then down, then round), its material.
[[nodiscard]] bool surfaceNear(const glm::vec3& org, float reach, const glm::vec3& prefer, Surface& out)
{
    if (!cl.worldmodel)
    {
        return false;
    }
    const glm::vec3 dirs[] = {prefer, {0, 0, -1}, {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}};
    float           best   = 2.f;
    for (const glm::vec3& d : dirs)
    {
        if (glm::dot(d, d) < 0.5f)
        {
            continue;
        }
        const trace_t tr = worldtrace::world(org, org + glm::normalize(d) * reach, false);
        if (tr.fraction < best && tr.fraction < 1.f && !tr.startsolid && !tr.allsolid)
        {
            best       = tr.fraction;
            out.at     = worldtrace::endPos(tr);
            out.normal = worldtrace::normal(tr);
        }
    }
    if (best > 1.f)
    {
        return false;
    }
    const msurface_t* s = physsound::surfaceOnSegment(cl.worldmodel, out.at + out.normal * 2.f, out.at - out.normal * 6.f);
    if (!s || !s->texinfo || s->texinfo->texnum < 0 || s->texinfo->texnum >= cl.worldmodel->numtextures ||
        !cl.worldmodel->textures[s->texinfo->texnum])
    {
        return false;
    }
    out.texture  = cl.worldmodel->textures[s->texinfo->texnum]->name;
    out.material = (s->flags & (SURF_DRAWSKY | SURF_DRAWTURB)) ? Material::None : ofTexture(out.texture);
    return true;
}

// A direction off a surface of normal `n`: mostly out, `spread` sideways.
[[nodiscard]] glm::vec3 outOf(const glm::vec3& n, float spread)
{
    const glm::vec3 r{vrand::range(rng, -1.f, 1.f), vrand::range(rng, -1.f, 1.f), vrand::range(rng, -1.f, 1.f)};
    return glm::normalize(n + (r - n * glm::dot(r, n)) * spread + glm::vec3{0.f, 0.f, 1e-4f});
}

[[nodiscard]] int scaled(int n, float k)
{
    return n <= 0 || k <= 0.f ? 0 : za::max(1, static_cast<int>(static_cast<float>(n) * k + 0.5f));
}

struct Made
{
    int   dust{0}, sparks{0}, chips{0}, haze{0};
    float hazeSize{1.f}; // (the thunderbolt's Smoke Size: gunfx::boltSmoke)
};

int impactsPut(const particles::GunParticle& g)
{
    return particles::gunParticle(g) ? 1 : 0;
}

Made emit(const Row& row, Material mat, const Surface& s, float k, float shade)
{
    Made            m;
    const glm::vec3 dust = dustColours[static_cast<int>(mat)];
    for (int i = 0, n = scaled(row.dust, k); i < n; i++)
    {
        particles::GunParticle g;
        g.kind            = particles::GunParticle::Smoke;
        const glm::vec3 d = outOf(s.normal, 0.8f);
        g.org             = s.at + s.normal * 1.5f + d * vrand::range(rng, 0.f, 2.f);
        g.vel             = d * vrand::range(rng, 30.f, 90.f);
        const float v     = vrand::range(rng, 0.9f, 1.1f);
        g.color           = glm::vec4{dust * (v * shade), vrand::range(rng, 0.55f, 0.75f)};
        g.scale           = vrand::range(rng, 3.f, 5.f);
        g.grow            = vrand::range(rng, 18.f, 28.f);
        g.life            = vrand::range(rng, 0.6f, 1.f);
        g.drag            = 4.f;
        g.gravity         = 0.04f;
        m.dust += impactsPut(g);
    }
    for (int i = 0, n = scaled(row.sparks, k); i < n; i++)
    {
        particles::GunParticle g;
        g.kind            = particles::GunParticle::Spark;
        const glm::vec3 d = outOf(s.normal, 1.4f);
        g.org             = s.at + s.normal * 0.5f;
        g.vel             = d * vrand::range(rng, 180.f, 420.f);
        g.color           = glm::vec4{1.f, vrand::range(rng, 0.7f, 0.9f), vrand::range(rng, 0.35f, 0.6f), 1.f};
        g.scale           = vrand::range(rng, 0.7f, 1.1f);
        g.life            = vrand::range(rng, 0.08f, 0.22f);
        g.drag            = 2.f;
        g.gravity         = 1.f;
        g.streak          = 0.03f;
        m.sparks += impactsPut(g);
    }
    for (int i = 0, n = scaled(row.chips, k); i < n; i++)
    {
        particles::GunParticle g;
        g.kind            = particles::GunParticle::Chip;
        const glm::vec3 d = outOf(s.normal, 1.f);
        g.org             = s.at + s.normal * 1.f;
        g.vel             = d * vrand::range(rng, 80.f, 170.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 20.f, 60.f)};
        const float v     = vrand::range(rng, 0.8f, 1.1f);
        g.color           = glm::vec4{glm::vec3{0.78f, 0.58f, 0.34f} * (v * shade), 1.f};
        g.scale           = vrand::range(rng, 1.6f, 2.6f);
        g.life            = vrand::range(rng, 0.5f, 0.8f);
        g.drag            = 1.f;
        g.gravity         = 1.f;
        m.chips += impactsPut(g);
    }
    // (the thunderbolt's haze: its Smoke Amount and Size, global and per weapon, as its muzzle's smoke would)
    float hazeAmount = 1.f, hazeSize = 1.f;
    if (row.haze > 0)
    {
        gunfx::boltSmoke(hazeAmount, hazeSize);
        m.hazeSize = hazeSize;
    }
    for (int i = 0, n = scaled(row.haze, k * hazeAmount); i < n; i++)
    {
        // Ozone: a faint bluish haze, faintly luminous (the arc's light in it), lingering and rising slowly.
        particles::GunParticle g;
        g.kind        = particles::GunParticle::Smoke;
        g.org         = s.at + s.normal * vrand::range(rng, 2.f, 6.f) +
                        glm::vec3{vrand::range(rng, -3.f, 3.f), vrand::range(rng, -3.f, 3.f), 0.f};
        g.vel         = s.normal * vrand::range(rng, 6.f, 14.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 4.f, 9.f)};
        const float v = vrand::range(rng, 0.9f, 1.1f);
        g.color       = glm::vec4{0.5f * v, 0.58f * v, 0.82f * v, vrand::range(rng, 0.12f, 0.2f)};
        g.scale       = vrand::range(rng, 3.f, 5.f) * hazeSize;
        g.grow        = vrand::range(rng, 12.f, 20.f) * hazeSize;
        g.life        = vrand::range(rng, 1.f, 1.6f);
        g.drag        = 2.f;
        g.gravity     = -0.03f;
        m.haze += impactsPut(g);
    }
    return m;
}

[[nodiscard]] bool on(const cvar_t& v)
{
    return v.value != 0.f;
}

[[nodiscard]] bool lookupAllowed()
{
    if (frame.time != cl.time)
    {
        frame.time    = cl.time;
        frame.lookups = 0;
    }
    return frame.lookups++ < maxLookups;
}

// (vr_impact_test's material, -1: the surface's own)
int forcedMaterial = -1;

[[nodiscard]] bool soundsOn()
{
    return on(vr_gunsfx) && vr_gunsfx_impacts.value > 0.f;
}

void remember(SoundCap& c, const glm::vec3& at)
{
    c.spots[c.next] = SoundSpot{at, cl.time};
    c.next          = (c.next + 1) % static_cast<int>(za::getArraySize(c.spots));
}

// Whether a sound at `at` keeps under the cap (and if so, counted).
[[nodiscard]] bool soundAllowed(const glm::vec3& at)
{
    SoundCap& c = soundCap;
    if (c.frameTime != cl.time)
    {
        c.frameTime = cl.time;
        c.played    = 0;
    }
    if (c.played >= maxSoundsPerFrame)
    {
        return false;
    }
    for (const SoundSpot& s : c.spots)
    {
        if (cl.time >= s.time && cl.time - s.time < spotGap && glm::length(at - s.at) < spotRadius)
        {
            return false;
        }
    }
    c.played++;
    remember(c, at);
    return true;
}

// The row's surface sound at the surface hit: one of its takes, a little higher or lower, louder or quieter.
void sound(HitKind kind, const Row& row, const Surface& s)
{
    const char* kindName = kindNames[static_cast<int>(kind)];
    const char* matName  = materialNames[static_cast<int>(s.material)];
    if (row.surface == Sound::None)
    {
        if (vr_debug_gunsfx.value)
        {
            Con_Printf("impsnd %s on %s none\n", kindName, matName);
        }
        return;
    }
    const glm::vec3 org = s.at + s.normal * 1.f;
    if (!soundAllowed(org))
    {
        if (vr_debug_gunsfx.value)
        {
            Con_Printf("impsnd %s on %s capped t %.3f\n", kindName, matName, cl.time);
        }
        return;
    }
    const SoundSet& set = soundSets[static_cast<int>(row.surface)];
    int             n   = 0;
    while (n < 4 && set.samples[n])
    {
        n++;
    }
    const char* sample = set.samples[za::min(n - 1, static_cast<int>(vrand::range(rng, 0.f, static_cast<float>(n))))];
    const float vol = za::min(row.surfaceGain * za::clamp(vr_gunsfx_impacts.value, 0.f, 2.f) * vrand::range(rng, 0.82f, 1.f),
                              2.f);
    const float pitch = vrand::range(rng, 0.93f, 1.07f);
    sfx_t*      sfx   = S_PrecacheSound(sample); // (null without sound: -nosound)
    if (sfx)
    {
        vec3_t o{org.x, org.y, org.z};
        S_StartSoundPitch(-1, 0, sfx, o, vol, 1.f, pitch); // (spatialised, ATTN_NORM: as Quake's tink)
    }
    if (vr_debug_gunsfx.value)
    {
        const sfxcache_t* sc = sfx ? S_LoadSound(sfx) : nullptr; // (its samples: made from the game's)
        Con_Printf("impsnd %s on %s %s vol %.2f pitch %.2f at %.1f %.1f %.1f t %.3f len %d\n",
                   kindName,
                   matName,
                   sample,
                   vol,
                   pitch,
                   org.x,
                   org.y,
                   org.z,
                   cl.time,
                   sc ? sc->length : -1);
    }
}

void at(HitKind kind, const glm::vec3& org, const glm::vec3& prefer, float reach, bool fx, bool snd)
{
    fx  = fx && on(vr_gunfx) && particles::enabled();
    snd = snd && soundsOn();
    if ((!fx && !snd) || !lookupAllowed())
    {
        return;
    }
    QVR_PROFILE("impacts");
    Surface s;
    if (!surfaceNear(org, reach, prefer, s))
    {
        return;
    }
    if (forcedMaterial >= 0)
    {
        s.material = static_cast<Material>(forcedMaterial);
    }
    const Row& row = table[static_cast<int>(s.material)][static_cast<int>(kind)];
    if (snd)
    {
        sound(kind, row, s);
    }
    if (!fx)
    {
        return;
    }
    const float k = za::clamp(vr_gunfx_intensity.value, 0.f, 3.f);
    const float light = za::clamp(static_cast<float>(ambient::lightPoint(s.at + s.normal * 2.f, lightCache)) / 128.f, 0.f, 1.6f);
    // (dust and chips drawn as their colour, shaded once by the place's light: dim in the dark, never black)
    const Made m = emit(row, s.material, s, k, 0.35f + 0.5f * za::min(light, 1.3f));
    if (vr_debug_gunfx.value)
    {
        Con_Printf("gunfx impact %s on %s (%s) dust %d sparks %d chips %d haze %d size %.2f\n",
                   kindNames[static_cast<int>(kind)],
                   materialNames[static_cast<int>(s.material)],
                   s.texture,
                   m.dust,
                   m.sparks,
                   m.chips,
                   m.haze,
                   m.hazeSize);
    }
}

// vr_impact_test <kind 0..3: the world's hits> [count] [material] [spread]: a hit of that kind on what you look at
// (within 1024 units), as if made of `material` (a name of materialNames) if given, `count` of them in this frame
// `spread` units apart sideways (the sounds' cap: vr_debug_gunsfx 1 prints "impsnd ...").
void impactsTest_f()
{
    const int kind  = Cmd_Argc() > 1 ? za::clamp(atoi(Cmd_Argv(1)), 0, clientKinds - 1) : 0;
    const int count = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), 1, 16) : 1;
    forcedMaterial  = -1;
    for (int i = 0; i < materials && Cmd_Argc() > 3; i++)
    {
        if (!q_strcasecmp(Cmd_Argv(3), materialNames[i]))
        {
            forcedMaterial = i;
        }
    }
    vec3_t f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u);
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 fwd{f[0], f[1], f[2]};
    const trace_t   tr = worldtrace::world(eye, eye + fwd * 1024.f, false);
    if (tr.fraction >= 1.f)
    {
        Con_Printf("vr_impact_test: nothing within 1024 units\n");
        return;
    }
    const glm::vec3 hitAt  = worldtrace::endPos(tr) - fwd * 4.f; // (Quake's puff point: 4 units back off the wall)
    const float     spread = Cmd_Argc() > 4 ? za::clamp(static_cast<float>(atof(Cmd_Argv(4))), 0.f, 256.f) : 0.f;
    const glm::vec3 side{r[0], r[1], r[2]};
    soundCap = SoundCap{}; // (each test's hits on their own: the cap within its `count`, one frame's)
    for (int i = 0; i < count; i++)
    {
        frame.lookups = 0;
        at(static_cast<HitKind>(kind), hitAt + side * (spread * static_cast<float>(i)), fwd, 8.f, true, true);
    }
    forcedMaterial = -1;
    Con_Printf("vr_impact_test: %s x%d at %.1f %.1f %.1f\n", kindNames[kind], count, hitAt.x, hitAt.y, hitAt.z);
}

} // namespace

void soundedAt(const glm::vec3& at)
{
    remember(soundCap, at);
}

void hit(HitKind kind, const glm::vec3& org)
{
    at(kind, org, glm::vec3{0.f}, 8.f, on(vr_gunfx_impacts), true);
}

void beam(const qmodel_s* model, int ent, const glm::vec3& start, const glm::vec3& end)
{
    if (!model || !on(vr_gunfx_ozone) || ZA_STRCMP(model->name, "progs/bolt2.mdl") != 0) // (the thunderbolt's beam)
    {
        return;
    }
    BeamHaze* b = &beams[0];
    for (BeamHaze& o : beams)
    {
        if (o.ent == ent)
        {
            b = &o;
            break;
        }
        if (o.last.age() > b->last.age())
        {
            b = &o;
        }
    }
    if (b->ent == ent && b->last.within(boltHazeEvery))
    {
        return;
    }
    b->ent = ent;
    b->last.mark();
    const glm::vec3 d   = end - start;
    const float     len = glm::length(d);
    at(HitKind::Bolt, end, len > 1e-3f ? d / len : glm::vec3{0.f}, 10.f, true, false); // (the beam's hum: no hit sound)
}

void clear()
{
    frame    = Frame{};
    soundCap = SoundCap{};
    for (BeamHaze& b : beams)
    {
        b = BeamHaze{};
    }
}

const sndlayer::LayeredSound* layered(const char* name)
{
    for (const LayeredSound& s : surfaceSounds)
    {
        if (!ZA_STRCMP(s.name, name))
        {
            return &s;
        }
    }
    return nullptr;
}

void prepare()
{
    for (const LayeredSound& s : surfaceSounds)
    {
        (void)S_PrecacheSound(s.name);
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_impact_test", impactsTest_f);
}

} // namespace qvr::impacts

// cl_tent.c: Quake's wall hits (vr_api.h's QVR_DECAL_TE_*: a bullet, a nail, a super nail).
extern "C" void VR_ImpactTempEntity(int what, const float* pos)
{
    using namespace qvr::impacts;
    const glm::vec3 p{pos[0], pos[1], pos[2]};
    switch (what)
    {
        case QVR_DECAL_TE_GUNSHOT:
            hit(HitKind::Bullet, p);
            break;
        case QVR_DECAL_TE_SPIKE:
            hit(HitKind::Nail, p);
            break;
        case QVR_DECAL_TE_SUPERSPIKE:
            hit(HitKind::SuperNail, p);
            break;
        default:
            break;
    }
}

// cl_tent.c CL_ParseBeam: a beam's ends.
extern "C" void VR_ImpactBeam(const qmodel_s* model, int ent, const float* start, const float* end)
{
    qvr::impacts::beam(model, ent, {start[0], start[1], start[2]}, {end[0], end[1], end[2]});
}
