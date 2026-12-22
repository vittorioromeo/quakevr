// vr_emissive.cpp -- see vr_emissive.hpp.

#include "q_entity_effects.h"
#include "q_types.h"
#include <glm/vec3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/ext/scalar_constants.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "world.h"
#include "glquake.h"
#include "host.h"
#include "vr_clientstamp.hpp"
#include "vr_modelmetadata.hpp"
#include "vr_emissive.hpp"
#include "vr_gearlights.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_treeboughs.hpp"
#include "vr_geom.hpp"
#include "vr_main.hpp"
#include "cvars/vr_cvars_gadget.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_misc_d.hpp"
#include "cvars/vr_cvars_misc_f.hpp"
#include "cvars/vr_cvars_misc_l.hpp"
#include "cvars/vr_cvars_misc_p.hpp"
#include "cvars/vr_cvars_misc_s.hpp"
#include "cvars/vr_cvars_misc_t.hpp"
#include "cvars/vr_cvars_misc_w.hpp"
#include "cvars/vr_cvars_weapon.hpp"
#include "tunables/vr_tunables_misc_f.hpp"
#include "tunables/vr_tunables_misc_t.hpp"
#include "vr_hue.hpp"
#include "vr_lighting.hpp"
#include "vr_mem.hpp"
#include "vr_particles.hpp"
#include "vr_profile.hpp"
#include "vr_trace_client.hpp"
#include "vr_view.hpp"
#include "vr_walltorch.hpp"
#include "vr_portals.hpp"
#include "vr_shock.hpp"
#include "vr_weapons.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Algorithm/MaxElement.hpp"
#include "Zancle/Algorithm/Sort.hpp"
#include "Zancle/Base/PtrDiffT.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Container/AnkerlUnorderedDense.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Ceil.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Exp.hpp"
#include "Zancle/Math/Floor.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "vr_api_proto.h"
#include "vr_api_render.h"


extern "C" int* cl_efrags; // gl_refrag.c: each static entity's leaves (a count, then the leaves)

using namespace qvr;

namespace
{

// A glow's colour at DarkPlaces' brightness (1.5 an EF_DIMLIGHT's, 3 a rocket's) and its radius.
struct Glow
{
    glm::vec3 color;
    float     radius;
};

// The rocket's (3, 1.5, 0.5) and the vore ball's (1.2, 0.5, 1) are DarkPlaces' own trail lights;
// DarkPlaces gives the others none (the lasers a white EF_DIMLIGHT): these match their trails.
constexpr Glow scragSpit{{0.8f, 1.8f, 0.3f}, 150.f};     // green, as its spit
constexpr Glow knightFlame{{1.6f, 0.8f, 0.25f}, 150.f};  // orange fire (six at a time)
constexpr Glow voreBall{{1.2f, 0.5f, 1.f}, 200.f};       // purple
constexpr Glow enforcerLaser{{1.8f, 1.2f, 0.4f}, 200.f}; // yellow-orange, as its bolt
constexpr Glow cannonLaser{{1.8f, 0.45f, 0.3f}, 200.f};  // the laser cannon's red
constexpr Glow lavaNail{{1.9f, 0.62f, 0.16f}, 110.f};    // molten orange-red (many at a time: small)
constexpr Glow beamBolt{{0.85f, 1.1f, 2.1f}, 170.f};     // the lightning's blue-white, along the beam
constexpr Glow beamEnd{{1.1f, 1.35f, 2.3f}, 230.f};      // and where it strikes
constexpr Glow plasmaBolt{{0.7f, 1.f, 2.2f}, 160.f}; // AD support: a plasma bolt's, the lightning's blue, flickering


// The lava nails' lights: only the nearest vr_lavanail_lights, each frame (the super nailgun has a
// dozen in the air, two guns twice as many). By seat (CL_SeatIndex), as every choice below: each seat's own dynamic
// lights, the nearest to its own eye.
constexpr int maxNailLights = 16;
struct NailLight
{
    int   ent;
    float dist2;
};
NailLight nailLights[MAX_SPLITSEATS][maxNailLights];
int       nailLightCount[MAX_SPLITSEATS]{};
int       nailLightFrame[MAX_SPLITSEATS]{-1, -1, -1, -1};

// Where each lava nail was last frame, for its streak.
struct NailTrail
{
    int       ent   = 0;
    int       frame = -100;
    glm::vec3 pos{0.f};
};
NailTrail nailTrails[32];

// The lightning's lights: keys (below the ammo screens' and the gadget's) and spacing.
constexpr int   beamLightKey     = -0x5D00; // - beam index * 16 - light
constexpr int   maxBeamLights    = 12;
constexpr float beamLightSpacing = 80.f;

// A random number in 0..1 from a few integers (the beams' flicker: steady within a frame).
[[nodiscard]] float hash01(unsigned a, unsigned b, unsigned c)
{
    unsigned h = a * 0x9E3779B1u ^ (b + 0x7F4A7C15u) * 0x85EBCA77u ^ (c + 0x165667B1u) * 0xC2B2AE3Du;
    h ^= h >> 15;
    h *= 0x2C1B3C6Du;
    h ^= h >> 12;
    h *= 0x297A2D39u;
    h ^= h >> 15;
    return static_cast<float>(h & 0xFFFFFFu) / static_cast<float>(0xFFFFFF);
}

void killDlight(int key)
{
    for (dlight_t& dl : cl_dlights)
    {
        if (dl.key == key && dl.die >= cl.time)
        {
            dl.die = static_cast<float>(cl.time) - 1.f;
        }
    }
}

// The light of an entity's projectile, or null if it has none (following CL_RelinkEntities'
// choice of trail: a model with a gib or rocket trail is not one of these).
[[nodiscard]] const Glow* projectileGlow(const entity_t& e)
{
    const int flags = e.model->flags;
    if (flags & (EF_GIB | EF_ZOMGIB))
    {
        return nullptr;
    }
    if (flags & EF_TRACER)
    {
        return &scragSpit;
    }
    if (flags & EF_TRACER2)
    {
        return &knightFlame;
    }
    if (flags & (EF_ROCKET | EF_GRENADE))
    {
        return nullptr;
    }
    if (flags & EF_TRACER3)
    {
        return &voreBall;
    }
    if (e.effects & EF_DIMLIGHT)
    {
        if (modelmeta::is(e.model, modelmeta::Id::Laser))
        {
            return &enforcerLaser;
        }
        if (modelmeta::is(e.model, modelmeta::Id::Lasrspik))
        {
            return &cannonLaser;
        }
    }
    return nullptr;
}

// Sets a glow's colour and size for the falloff in use, unshadowed; after its death time. With
// DarkPlaces' falloff the colour is DarkPlaces' (white as bright without vr_colored_lights); with
// Quake's, the colour at most 1 (white without). `fade`: seconds its colour fades out over before
// it dies (0 none). `shadow`: it may take one of vr_shadow_dlights' shadows (the nearest torches).
void setGlow(dlight_t* dl, glm::vec3 color, float radius, float fade, bool shadow = false)
{
    const bool colored = vr_colored_lights.value != 0.f;
    dl->radius         = radius;
    if (vr_dlight_falloff.value != 0.f)
    {
        if (!colored)
        {
            color = glm::vec3{(color.r + color.g + color.b) / 3.f};
        }
        lighting::dlightLook(dl, 0.f, fade);
    }
    else
    {
        color     = colored ? color / za::max(color.r, color.g, color.b, 1e-3f) : glm::vec3{1.f};
        dl->decay = fade > 0.f ? radius / fade : 0.f;
    }
    dl->color[0] = color.r;
    dl->color[1] = color.g;
    dl->color[2] = color.b;
    if (!shadow)
    {
        lighting::dlightNoShadow(dl);
    }
}

// The ammo screens' lights: their keys (no entity's: entities' are positive), how far in front of
// the screen they are, how far they reach, and their cone's inner and outer half angles.
constexpr int   screenLightKey    = -0x5C00;
constexpr float screenLightOut    = 1.f;
constexpr float screenLightRadius = 28.f;
constexpr float screenLightInner  = 45.f;
constexpr float screenLightOuter  = 85.f;

// A lava nail's streak of embers, from where it was last frame (vr_particles).
void lavaNailTrail(int ent, const entity_t& e)
{
    const glm::vec3 pos{e.origin[0], e.origin[1], e.origin[2]};
    NailTrail*      slot   = nullptr;
    NailTrail*      oldest = &nailTrails[0];
    for (NailTrail& t : nailTrails)
    {
        if (t.ent == ent)
        {
            slot = &t;
            break;
        }
        if (t.frame < oldest->frame)
        {
            oldest = &t;
        }
    }
    if (slot && host_framecount - slot->frame <= 3 && glm::distance(slot->pos, pos) < 160.f)
    {
        particles::lavaNailTrail(slot->pos, pos);
    }
    if (!slot)
    {
        slot = oldest;
    }
    *slot = NailTrail{ent, host_framecount, pos};
}

// A lava nail's light, if it is among the nearest vr_lavanail_lights this frame: a farther one lit
// earlier in the frame gives up its light.
void lavaNailLight(int ent, const entity_t& e, float scale)
{
    const int        cap    = za::clamp(static_cast<int>(vr_lavanail_lights.value), 0, maxNailLights);
    const int        seat   = CL_SeatIndex();
    NailLight* const lights = nailLights[seat];
    int&             count  = nailLightCount[seat];
    if (nailLightFrame[seat] != host_framecount)
    {
        nailLightFrame[seat] = host_framecount;
        count                = 0;
    }
    const float dx = e.origin[0] - r_refdef.vieworg[0];
    const float dy = e.origin[1] - r_refdef.vieworg[1];
    const float dz = e.origin[2] - r_refdef.vieworg[2];
    const float d2 = dx * dx + dy * dy + dz * dz;

    NailLight* slot = nullptr;
    if (count < cap)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): count is 0..cap
        slot = &lights[count++];
    }
    else if (cap > 0)
    {
        NailLight* farthest = za::maxElement(lights, lights + cap, [](const NailLight& a, const NailLight& b) {
            return a.dist2 < b.dist2;
        });
        if (d2 < farthest->dist2)
        {
            killDlight(farthest->ent);
            slot = farthest;
        }
    }
    if (!slot)
    {
        killDlight(ent); // lit last frame, farther now
        return;
    }
    *slot = NailLight{ent, d2};

    dlight_t* dl = CL_AllocDlight(ent);
    VectorCopy(e.origin, dl->origin);
    dl->die             = static_cast<float>(cl.time + 0.01);
    const float flicker = 0.9f + 0.1f * za::sin(static_cast<float>(cl.time) * 31.f + static_cast<float>(ent) * 2.3f);
    setGlow(dl, lavaNail.color, lavaNail.radius * scale * flicker, 0.f);
}

// ---- The flare gun's flares (QC vr_flaregun.qc) ------------------------------------------------
//
// A flare's skin is its state (QC VR_FLARE_*): 0 in flight, 1 stuck in a wall or lying, 2 drifting down from the top of
// its climb; its alpha fades as it burns out. Only the nearest vr_flare_lights are lit each frame (an air flare counts
// as a tenth of its distance: the wide light first); a farther one lit earlier in the frame gives up its light. Every
// flare near enough throws its sparks and smoke (vr_flare_sparks), lit or not.

constexpr int maxFlareLights = 16;
struct FlareLight
{
    int   ent;
    float score;
};
FlareLight flareLights[MAX_SPLITSEATS][maxFlareLights];
int        flareLightCount[MAX_SPLITSEATS]{};
int        flareLightFrame[MAX_SPLITSEATS]{-1, -1, -1, -1};

// Each flare's sparks and smoke owed since its last frame (a few at a time, whatever the frame rate).
struct FlareFx
{
    int         ent = 0;
    ClientStamp last;
    float       sparks = 0.f, smoke = 0.f;
};
FlareFx flareFx[32];

constexpr glm::vec3 flareRed{2.2f, 0.36f, 0.16f};            // its light (DarkPlaces' brightness): a signal flare's red
constexpr glm::vec3 flareSpark{1.f, 0.42f, 0.2f};            // its sparks' colour
constexpr float     flareRadius[3]  = {170.f, 300.f, 640.f}; // in flight, stuck, drifting (vr_flare_light 1)
constexpr float     flareFxDistance = 1800.f;                // no sparks farther

void flareFxFrame(int ent, int kind, float alpha, const glm::vec3& cap, const glm::vec3& out)
{
    if (!qvr::seat::sharedFxFirst(qvr::seat::SharedFx::TorchSparks,
                                  ent)) // (splitscreen: each drawn seat lights it; one feeds it)
    {
        return;
    }
    const float     k = vr_flare_sparks.value * alpha;
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    if (k <= 0.f || glm::distance(cap, eye) > flareFxDistance)
    {
        return;
    }
    FlareFx* slot   = nullptr;
    FlareFx* oldest = &flareFx[0];
    for (FlareFx& f : flareFx)
    {
        if (f.ent == ent)
        {
            slot = &f;
            break;
        }
        if (f.last.age() > oldest->last.age())
        {
            oldest = &f;
        }
    }
    if (!slot || slot->last.age() > 0.25)
    {
        if (!slot)
        {
            slot = oldest;
        }
        *slot = FlareFx{ent, ClientStamp::now(), 0.f, 0.f};
        return;
    }
    const float dt = static_cast<float>(slot->last.age());
    slot->last.mark();
    // Sparks and smoke a second: a burning flare spits, one in flight trails smoke.
    const float sparkRate = kind == 0 ? 30.f : 22.f;
    const float smokeRate = kind == 0 ? 40.f : kind == 2 ? 8.f : 6.f;
    slot->sparks += dt * sparkRate * k;
    slot->smoke += dt * smokeRate * k;
    unsigned n = 0;
    while (slot->sparks >= 1.f && n < 8)
    {
        slot->sparks -= 1.f;
        const unsigned  seed = static_cast<unsigned>(cl.time * 1000.0) + n * 7u;
        const glm::vec3 rnd{hash01(seed, static_cast<unsigned>(ent), 1u) - 0.5f,
                            hash01(seed, static_cast<unsigned>(ent), 2u) - 0.5f,
                            hash01(seed, static_cast<unsigned>(ent), 3u) - 0.5f};
        // Out of its cap (a drifting one's fall down under it), scattering, falling.
        const glm::vec3 vel = out * (kind == 2 ? 20.f : 55.f) + rnd * 90.f + glm::vec3{0.f, 0.f, kind == 2 ? -30.f : 25.f};
        particles::hotTrail(cap, vel, flareSpark, 0.9f * alpha, 0.35f + 0.3f * hash01(seed, static_cast<unsigned>(ent), 4u), true);
        n++;
    }
    n = 0;
    while (slot->smoke >= 1.f && n < 4)
    {
        slot->smoke -= 1.f;
        particles::torchSmoke(cap, kind == 0 ? glm::vec3{0.f} : out * 6.f, 1, 0.3f * alpha);
        n++;
    }
}

void flareLight(int ent, const entity_t& e)
{
    const int   kind  = za::clamp(e.skinnum, 0, 2);
    const float alpha = ENTALPHA_DECODE(e.alpha);
    // Its cap (the burning end, the model's +x: 1.25 out) and the way out of it.
    vec3_t ang{-e.angles[0], e.angles[1], e.angles[2]}, f, r, u;
    AngleVectors(ang, f, r, u);
    const glm::vec3 fwd{f[0], f[1], f[2]};
    const glm::vec3 org{e.origin[0], e.origin[1], e.origin[2]};
    const glm::vec3 cap = org + fwd * 1.25f;
    const glm::vec3 out = kind == 2 ? glm::vec3{0.f, 0.f, -1.f} : fwd;
    flareFxFrame(ent, kind, alpha, cap, out);

    const float scale = vr_flare_light.value;
    const int   cap_  = za::clamp(static_cast<int>(vr_flare_lights.value), 0, maxFlareLights);
    if (scale <= 0.f || cap_ <= 0)
    {
        killDlight(ent);
        return;
    }
    const int         seat   = CL_SeatIndex();
    FlareLight* const lights = flareLights[seat];
    int&              count  = flareLightCount[seat];
    if (flareLightFrame[seat] != host_framecount)
    {
        flareLightFrame[seat] = host_framecount;
        count                 = 0;
    }
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    const glm::vec3 d     = cap - eye;
    const float     score = glm::dot(d, d) * (kind == 2 ? 0.01f : 1.f);
    FlareLight*     slot  = nullptr;
    if (count < cap_)
    {
        slot = &lights[count++];
    }
    else
    {
        FlareLight* worst = za::maxElement(lights, lights + cap_, [](const FlareLight& a, const FlareLight& b) {
            return a.score < b.score;
        });
        if (score < worst->score)
        {
            killDlight(worst->ent);
            slot = worst;
        }
    }
    if (!slot)
    {
        killDlight(ent); // (lit last frame, farther now)
        return;
    }
    *slot = FlareLight{ent, score};

    // A flare's flicker: a quick unsteady sputter over a slower waver.
    const float t       = static_cast<float>(cl.time);
    const float sputter = hash01(static_cast<unsigned>(cl.time * 24.0), static_cast<unsigned>(ent), 9u);
    const float flicker = 0.78f + 0.12f * za::sin(t * 7.3f + static_cast<float>(ent) * 1.9f) + 0.18f * sputter;
    dlight_t*   dl      = CL_AllocDlight(ent);
    const glm::vec3 at = cap + out * (kind == 2 ? -6.f : 4.f); // (off the wall it is stuck in; a drifting one's under it)
    geom::store(at, dl->origin);
    dl->die = static_cast<float>(cl.time + 0.01);
    setGlow(dl,
            flareRed * (flicker * alpha),
            flareRadius[kind] * scale * (0.92f + 0.08f * flicker) * (0.4f + 0.6f * alpha),
            0.f,
            kind == 2);
}

// ---- Torches and flames (round 17) ----------------------------------------------------------

// A flame model: where its fire is (model units, before its yaw and scale), how far its light
// reaches and its colour (DarkPlaces' brightness: a tenth of a muzzle flash's white 4 in the same
// radius: the baked light already lights the room, this only moves it a little).
struct TorchKind
{
    modelmeta::Id model;
    int           frame; // -1: any
    glm::vec3     fire;
    float         radius;
    glm::vec3     color;
    bool adOutside{false}; // AD's: lit only outside AD's rules (in AD's maps their baked light is theirs; elsewhere the
                           // toolgun made them, tgspawn: no baked light of their own)
};

constexpr TorchKind torchKinds[] = {
    {modelmeta::Id::Flame, -1, {0.f, 0.f, 20.f}, 150.f, {0.45f, 0.28f, 0.135f}},  // light_torch_small_walltorch
    {modelmeta::Id::Flame2, 1, {0.f, 0.f, 14.f}, 170.f, {0.5f, 0.31f, 0.15f}},    // light_flame_large_yellow
    {modelmeta::Id::Flame2, -1, {0.f, 0.f, 3.f}, 130.f, {0.42f, 0.26f, 0.125f}},  // light_flame_small_*
    {modelmeta::Id::Candle, -1, {0.f, 0.f, 10.f}, 80.f, {0.3f, 0.19f, 0.09f}},    // Rogue's light_candle
    {modelmeta::Id::Lantern, -1, {5.f, 0.f, 4.f}, 120.f, {0.38f, 0.24f, 0.115f}}, // Rogue's light_lantern
    // AD's (the fire above the bowl or the torch's head; the models' boxes: misc_brazshrt z -16..33, misc_braztall
    // -64..30, misc_flame_big -4..177, misc_longtrch -48..25 leaning out +x)
    {modelmeta::Id::AdBrazierShort, -1, {0.f, 0.f, 14.f}, 170.f, {0.5f, 0.31f, 0.15f}, true}, // light_flame_brazier_short
    {modelmeta::Id::AdBrazierTall, -1, {0.f, 0.f, 12.f}, 170.f, {0.5f, 0.31f, 0.15f}, true}, // light_flame_brazier_tall
    {modelmeta::Id::AdFlameBig, -1, {0.f, 0.f, 48.f}, 220.f, {0.5f, 0.31f, 0.15f}, true},    // light_flame_pyre
    {modelmeta::Id::AdLongTorch, -1, {5.f, 0.f, 16.f}, 150.f, {0.45f, 0.28f, 0.135f}, true}, // light_torch_long_walltorch
};

[[nodiscard]] const TorchKind* torchKind(const entity_t& e)
{
    // (not drawn at all: no light either -- a map flame a carve put out, vr_carvesupport.cpp)
    if (!e.model || e.model->type != mod_alias || e.alpha == ENTALPHA_ZERO)
    {
        return nullptr;
    }
    const auto& info = modelmeta::get(e.model);
    for (const TorchKind& k : torchKinds)
    {
        if ((k.frame < 0 || k.frame == e.frame) && info.is(k.model) && !(k.adOutside && vr_ad_rules.value != 0.f))
        {
            return &k;
        }
    }
    return nullptr;
}

// Keys: -0x6000 - a static entity's index (up to 4095), -0x7000 - an entity's number.
constexpr int   torchLightKey      = -0x6000;
constexpr int   torchDynamicId     = 0x1000;
constexpr int   maxTorchLights     = 16;
constexpr float torchLightDistance = 1200.f; // none farther (fading out over the last quarter)
constexpr float torchFadeTime      = 0.3f;   // seconds a torch's light fades in or out over
// vr_torch_light_shadows: the lit torches whose light looks the largest (its reach over its distance), the ones
// shadowed kept at least torchShadowHold seconds and until another is torchShadowHysteresis times as large (their
// shadows fade in and out: vr_lighting.cpp's selectDlights).
constexpr float torchShadowHold       = 1.f;
constexpr float torchShadowHysteresis = 1.3f;
constexpr float torchShadowHoldBonus  = 2.f;  // (on top, within torchShadowHold)
constexpr float torchStandoff         = 18.f; // the light kept this far off walls near the flame

// A torch seen: its light's place (off the wall behind it), how lit it is (fading), its seed.
struct TorchState
{
    glm::vec3        pos{0.f};
    glm::vec3        org{0.f}; // the entity's origin when its light was placed (a moving flame's is placed again)
    const TorchKind* kind       = nullptr;
    float            scale      = 1.f;
    float            weight     = 0.f;
    int              rank       = -1;    // among the chosen this frame, nearest first
    float            level      = 1.f;   // a taken torch's fire left (vr_walltorch.cpp): its light dims with it
    float            distance   = 0.f;   // distance in the view which selected it, including a portal view
    bool             taken      = false; // a taken wall torch: its light follows its flame
    bool             chosen     = false;
    bool             shadowed   = false; // one of the vr_torch_light_shadows casting shadows
    float            shadowHeld = 0.f;   // seconds since it was (torchShadowHold)
    bool             lit        = false;
    unsigned         seed       = 0;
};
ankerl::unordered_dense::map<int, TorchState> torches[MAX_SPLITSEATS]; // by seat: chosen by its eye, faded by its clock
const qmodel_t*                               torchWorld[MAX_SPLITSEATS]{};
int                                           torchGeneration[MAX_SPLITSEATS]{-1, -1, -1, -1};
double                                        torchLastTime[MAX_SPLITSEATS]{};
bool torchListRegistered = false; // vr_torch_lights_list (registered on the first VR_TorchLights: no init hook here)

// vr_torch_lights_list: the torch lights lit now (Debug > Reports > Torch Lights; tests).
void torchLightsList_f()
{
    const auto& mine = torches[CL_SeatIndex()];
    int         lit  = 0;
    for (const auto& [id, st] : mine)
    {
        if (st.weight <= 0.f || !st.kind)
        {
            continue;
        }
        lit++;
        const bool live = id >= torchDynamicId;
        Con_Printf("torch light: %s %d at %.0f %.0f %.0f, reach %.0f, weight %.2f%s\n",
                   live ? "entity" : "static",
                   live ? id - torchDynamicId : id,
                   st.pos.x,
                   st.pos.y,
                   st.pos.z,
                   st.kind->radius * st.scale,
                   st.weight,
                   st.taken ? ", taken" : "");
    }
    Con_Printf("torch lights: %d lit of %d seen\n", lit, static_cast<int>(mine.size()));
}

// Smooth value noise in -1..1 (a random value at each whole x, eased between).
[[nodiscard]] float valueNoise(double x, unsigned seed)
{
    const double f = za::floor(x);
    const auto   i = static_cast<unsigned>(static_cast<long long>(f));
    const float  t = static_cast<float>(x - f);
    const float  s = t * t * (3.f - 2.f * t);
    const float  a = hash01(i, seed, 17u);
    const float  b = hash01(i + 1u, seed, 17u);
    return (a + (b - a) * s) * 2.f - 1.f;
}

// A flame's flicker, -1..1 about 0: two noises at about 5-9 and 9-14 Hz and a slower sway, the
// same whatever the frame rate (from the client's time).
[[nodiscard]] float torchFlicker(double t, unsigned seed)
{
    return 0.5f * valueNoise(t * 9.0, seed) + 0.3f * valueNoise(t * 14.0 + 31.7, seed ^ 0x55u) +
           0.2f * valueNoise(t * 2.3 + 7.1, seed ^ 0xAAu);
}

// Where a torch's light goes: at its fire, moved out to torchStandoff from walls close by (a wall
// torch's light otherwise sits a few units from the wall and shines through it into the next
// room). Eight short traces, once per torch.
[[nodiscard]] glm::vec3 placeTorchLight(const glm::vec3& fire)
{
    glm::vec3 push{0.f};
    for (int k = 0; k < 8; k++)
    {
        const float     a = static_cast<float>(k) * (glm::pi<float>() / 4.f);
        const glm::vec3 dir{za::cos(a), za::sin(a), 0.f};
        const trace_t   tr = worldtrace::world(fire, fire + dir * torchStandoff, false);
        if (tr.startsolid || tr.allsolid)
        {
            return fire;
        }
        if (tr.fraction < 1.f)
        {
            push += worldtrace::normal(tr) * (torchStandoff * (1.f - tr.fraction));
        }
    }
    push.z          = 0.f;
    const float len = glm::length(push);
    if (len < 0.5f)
    {
        return fire;
    }
    push *= za::min(len, torchStandoff) / len;
    const trace_t tr = worldtrace::world(fire, fire + push, false);
    return glm::mix(fire, fire + push, za::max(0.f, tr.fraction - 0.05f));
}


void killTorchLight(int id, TorchState& st)
{
    if (st.lit)
    {
        killDlight(torchLightKey - id);
        st.lit = false;
    }
}

// A torch that could light the room this frame: its id, and its score (the lower the likelier).
struct TorchCandidate
{
    int   id;
    float score;
};

// The torch lights' choice, each frame (the main thread).
struct EmissiveScratch
{
    za::Vector<TorchCandidate> candidates; // torches in the PVS, near enough
    struct Fading
    {
        float weight;
        int   id;
    };
    za::Vector<Fading>         fading;           // those going out
    za::Vector<TorchCandidate> shadowCandidates; // the chosen, by importance (vr_torch_light_shadows)
    auto                       members()
    {
        return qvr::mem::list(candidates, fading, shadowCandidates);
    }
};
mem::Scratch<EmissiveScratch> emissiveScratch{"emissive"};

// ---- Flamethrowers' streams (vr_flame_lights) ------------------------------------------------
// A stream is a dozen or more of AD's flame sprites (progs/s_burst_flame.spr: the player's pyro gun, the pyro
// monsters') in the air at once. Not a light each: each frame the flames drawn are gathered into clusters (near ones
// together, a young flame weighing more than an old one), at most vr_flame_lights of them, each a light at its flames'
// centre, as bright as it has flames and as wide as they are spread. The lights are smoothed from frame to frame (each
// follows its cluster, swells in fast and dies down slower when the stream stops) and flicker.

constexpr Glow  streamFlame{{1.7f, 0.85f, 0.3f}, 160.f}; // AD's flame sprite's orange; the reach of a cluster's light
constexpr int   maxFlamePuffs    = 128;                  // the flames gathered a frame (more: the rest not counted)
constexpr int   maxFlameClusters = 24;                   // before they are merged down to vr_flame_lights
constexpr int   maxFlameLights   = 8;
constexpr int   flameLightKey    = -0x5900; // - the light's slot
constexpr float flameJoin        = 72.f;    // a flame joins a cluster whose centre is this near
constexpr float flameMerge = 288.f; // clusters this near are merged when there are too many (farther: the least kept out)
constexpr float flameFollow = 160.f; // a light follows a cluster this near it (farther: another light)

struct FlamePuff
{
    glm::vec3 pos;
    float     weight;
};
FlamePuff flamePuffs[maxFlamePuffs]; // this frame's, from VR_ProjectileLight (VR_FlameLights uses them up)
int       flamePuffCount = 0;

struct FlameCluster
{
    glm::vec3               sum{0.f};     // the flames' weighted positions
    glm::vec3               seed{0.f};    // its first flame (in the open: the light is not put past a wall from it)
    float                   sum2   = 0.f; // their weighted squared lengths (the spread)
    float                   weight = 0.f;
    float                   score  = 0.f; // weight over distance from the eye (the ones kept)
    [[nodiscard]] glm::vec3 centre() const
    {
        return sum / weight;
    }
};

struct FlameLight
{
    bool      live = false;
    glm::vec3 pos{0.f};
    float     level        = 0.f; // 0..1, smoothed
    float     radius       = 0.f; // smoothed
    float     target       = 0.f; // this frame's level to go to
    float     targetRadius = 0.f;
};
FlameLight flameLights[MAX_SPLITSEATS][maxFlameLights]; // by seat
double     flameLastTime[MAX_SPLITSEATS]{};
bool       flameInfoRegistered = false; // vr_flame_lights_info (registered on the first VR_FlameLights)
int        flameInfoPuffs      = 0;     // last frame's flames and clusters (vr_flame_lights_info)
int        flameInfoClusters   = 0;

void flameLightsInfo_f()
{
    const auto& lights = flameLights[CL_SeatIndex()];
    int         live   = 0;
    for (const FlameLight& l : lights)
    {
        live += l.live ? 1 : 0;
    }
    Con_Printf("flame lights: %d flames, %d clusters, %d lights live (vr_flame_lights %g)\n",
               flameInfoPuffs,
               flameInfoClusters,
               live,
               static_cast<double>(vr_flame_lights.value));
    for (int k = 0; k < maxFlameLights; k++)
    {
        const FlameLight& l = lights[k];
        if (l.live)
        {
            Con_Printf("  %d: at %.0f %.0f %.0f level %.2f radius %.0f\n",
                       k,
                       static_cast<double>(l.pos.x),
                       static_cast<double>(l.pos.y),
                       static_cast<double>(l.pos.z),
                       static_cast<double>(l.level),
                       static_cast<double>(l.radius));
        }
    }
}

void killFlameLight(int k)
{
    FlameLight& l = flameLights[CL_SeatIndex()][k];
    if (l.live)
    {
        killDlight(flameLightKey - k);
    }
    l = FlameLight{};
}

} // namespace

// Each client frame, after the entities: the flamethrowers' streams' lights (see above), from the flames
// VR_ProjectileLight gathered.
extern "C" void VR_FlameLights(void)
{
    QVR_PROFILE("flame lights");
    if (!flameInfoRegistered)
    {
        flameInfoRegistered = true;
        Cmd_AddCommand("vr_flame_lights_info", flameLightsInfo_f);
    }
    const int count  = flamePuffCount;
    flamePuffCount   = 0;
    const int cap    = za::clamp(static_cast<int>(vr_flame_lights.value), 0, maxFlameLights);
    auto&     lights = flameLights[CL_SeatIndex()];
    double&   last   = flameLastTime[CL_SeatIndex()];
    if (cls.state != ca_connected || cap == 0 || cl.time < last)
    {
        for (int k = 0; k < maxFlameLights; k++)
        {
            killFlameLight(k);
        }
        last           = cl.time;
        flameInfoPuffs = flameInfoClusters = 0;
        return;
    }
    const float dt = static_cast<float>(za::clamp(cl.time - last, 0.0, 0.1));
    last           = cl.time;

    // The clusters: each flame joins the nearest within flameJoin (none: a cluster of its own, or the nearest when full).
    FlameCluster clusters[maxFlameClusters];
    int          n = 0;
    for (int i = 0; i < count; i++)
    {
        const FlamePuff& p      = flamePuffs[i];
        int              best   = -1;
        float            bestD2 = 0.f;
        for (int c = 0; c < n; c++)
        {
            const glm::vec3 d  = clusters[c].centre() - p.pos;
            const float     d2 = glm::dot(d, d);
            if (best < 0 || d2 < bestD2)
            {
                best   = c;
                bestD2 = d2;
            }
        }
        if (best < 0 || (bestD2 > flameJoin * flameJoin && n < maxFlameClusters))
        {
            best                = n++;
            clusters[best].seed = p.pos;
        }
        FlameCluster& c = clusters[best];
        c.sum += p.pos * p.weight;
        c.sum2 += glm::dot(p.pos, p.pos) * p.weight;
        c.weight += p.weight;
    }
    // Merged, the nearest two at a time, down to the cap (not across a room: two pyros apart keep their own).
    while (n > cap)
    {
        int   a      = -1;
        int   b      = -1;
        float bestD2 = flameMerge * flameMerge;
        for (int i = 0; i < n; i++)
        {
            for (int j = i + 1; j < n; j++)
            {
                const glm::vec3 d  = clusters[i].centre() - clusters[j].centre();
                const float     d2 = glm::dot(d, d);
                if (d2 < bestD2)
                {
                    a      = i;
                    b      = j;
                    bestD2 = d2;
                }
            }
        }
        if (a < 0)
        {
            break;
        }
        FlameCluster&       ca = clusters[a];
        const FlameCluster& cb = clusters[b];
        if (cb.weight > ca.weight)
        {
            ca.seed = cb.seed;
        }
        ca.sum += cb.sum;
        ca.sum2 += cb.sum2;
        ca.weight += cb.weight;
        clusters[b] = clusters[--n];
    }
    // Still too many: the heaviest and nearest kept.
    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    for (int c = 0; c < n; c++)
    {
        clusters[c].score = clusters[c].weight / (1.f + glm::distance(clusters[c].centre(), eye) / 512.f);
    }
    za::insertionSort(clusters, clusters + n, [](const FlameCluster& x, const FlameCluster& y) {
        return x.score > y.score;
    });
    n                 = za::min(n, cap);
    flameInfoPuffs    = count;
    flameInfoClusters = n;

    // Each cluster to the light nearest it (within flameFollow), or a light out now; the lights left die down.
    for (FlameLight& l : lights)
    {
        l.target = 0.f;
    }
    bool taken[maxFlameLights] = {};
    for (int c = 0; c < n; c++)
    {
        const FlameCluster& cu     = clusters[c];
        glm::vec3           at     = cu.centre();
        const float         spread = za::sqrt(za::max(0.f, cu.sum2 / cu.weight - glm::dot(at, at)));
        // (From its first flame: a stream bending round a corner keeps its light in the open.)
        const trace_t tr = worldtrace::world(cu.seed, at, false);
        if (tr.fraction < 1.f && !tr.startsolid)
        {
            at = glm::mix(cu.seed, at, za::max(0.f, tr.fraction - 0.1f));
        }
        int   best   = -1;
        float bestD2 = flameFollow * flameFollow;
        for (int k = 0; k < cap; k++)
        {
            const FlameLight& l = lights[k];
            const glm::vec3   d = l.pos - at;
            if (l.live && !taken[k] && glm::dot(d, d) < bestD2)
            {
                best   = k;
                bestD2 = glm::dot(d, d);
            }
        }
        if (best < 0)
        {
            for (int k = 0; k < cap && best < 0; k++)
            {
                if (!lights[k].live)
                {
                    best = k;
                }
            }
        }
        if (best < 0)
        {
            continue;
        }
        taken[best]   = true;
        FlameLight& l = lights[best];
        // Four fresh flames make a full light; a few old ones a dim one.
        l.target       = za::clamp(za::sqrt(cu.weight / 4.f), 0.f, 1.25f);
        l.targetRadius = za::min(streamFlame.radius + spread * 1.2f, 2.f * streamFlame.radius);
        if (!l.live)
        {
            l.live   = true;
            l.pos    = at;
            l.level  = 0.f;
            l.radius = l.targetRadius;
        }
        else
        {
            l.pos = glm::mix(l.pos, at, 1.f - za::exp(-dt * 14.f));
        }
    }

    const float scale = za::max(0.f, vr_flame_light_scale.value);
    for (int k = 0; k < maxFlameLights; k++)
    {
        FlameLight& l = lights[k];
        if (!l.live)
        {
            continue;
        }
        const float rate = l.target > l.level ? 16.f : 6.f; // (in within a tenth of a second, out in about a third)
        l.level += (l.target - l.level) * (1.f - za::exp(-dt * rate));
        if (l.target > 0.f)
        {
            l.radius += (l.targetRadius - l.radius) * (1.f - za::exp(-dt * 10.f));
        }
        if (k >= cap || (l.target <= 0.f && l.level < 0.03f) || scale <= 0.f)
        {
            killFlameLight(k);
            continue;
        }
        // A roaring jet's flicker: faster than a torch's.
        const float flicker = torchFlicker(cl.time * 1.6, 0xF1A3u + static_cast<unsigned>(k) * 7u);
        dlight_t*   dl      = CL_AllocDlight(flameLightKey - k);
        geom::store(l.pos, dl->origin);
        dl->die           = static_cast<float>(cl.time + 0.1);
        const float level = za::clamp(l.level * (1.f + 0.2f * flicker), 0.f, 1.5f);
        setGlow(dl,
                streamFlame.color * level,
                l.radius * scale * (0.55f + 0.45f * za::min(level, 1.f)) * (1.f + 0.05f * flicker),
                0.f);
    }
}

// Each frame a glowing projectile is relinked: its light where it is drawn, lasting until the next
// frame's (a hell knight's flame flickers a little).
extern "C" void VR_ProjectileLight(int ent)
{
    const float     scale = vr_projectile_lights.value;
    const entity_t& e     = cl_entities[ent];
    if (ent == cl.viewentity || !e.model)
    {
        return;
    }
    if (modelmeta::is(e.model, modelmeta::Id::Lspike))
    {
        lavaNailTrail(ent, e);
        if (scale > 0.f)
        {
            lavaNailLight(ent, e, scale);
        }
        return;
    }
    if (modelmeta::is(e.model, modelmeta::Id::VrFlare))
    {
        flareLight(ent, e); // the flare gun's flares (vr_flare_lights, vr_flare_light; not vr_projectile_lights)
        return;
    }
    if (modelmeta::is(e.model, modelmeta::Id::BurstFlame))
    {
        // A flamethrower's flame: gathered for its stream's lights (VR_FlameLights), a young one weighing more.
        if (flamePuffCount < maxFlamePuffs && vr_flame_lights.value > 0.f)
        {
            flamePuffs[flamePuffCount++] = FlamePuff{geom::vec(e.origin),
                                                     za::clamp(1.f - static_cast<float>(e.frame) * 0.12f, 0.25f, 1.f)};
        }
        return;
    }
    if (modelmeta::is(e.model, modelmeta::Id::AdProjPlasma) || modelmeta::is(e.model, modelmeta::Id::AdProjPgPlasma))
    {
        // AD support: a plasma bolt (the soldiers', eliminators' and centurions' and their guns', proj_plasma; the
        // player's Plasma Gun's, proj_pgplasma): small arcs crackling round it (vr_adgun_plasma_fx) and a flickering
        // blue light (author's notes vrtesthall_2026-10-23_01-41-51, vrfiringrange_2026-10-23_17-49-22).
        const glm::vec3 at{e.origin[0], e.origin[1], e.origin[2]};
        glm::vec3       along{e.msg_origins[0][0] - e.msg_origins[1][0],
                              e.msg_origins[0][1] - e.msg_origins[1][1],
                              e.msg_origins[0][2] - e.msg_origins[1][2]};
        along = glm::dot(along, along) > 1e-4f ? glm::normalize(along) : glm::vec3{0.f};
        shock::projectileArcs(ent, at, along);
        if (scale > 0.f)
        {
            dlight_t* dl = CL_AllocDlight(ent);
            VectorCopy(e.origin, dl->origin);
            dl->die             = static_cast<float>(cl.time + 0.01);
            const float flicker = 0.75f +
                                  0.35f * hash01(static_cast<unsigned>(cl.time * 30.0), static_cast<unsigned>(ent), 5u);
            setGlow(dl, plasmaBolt.color * flicker, plasmaBolt.radius * scale * (0.9f + 0.1f * flicker), 0.f);
        }
        return;
    }
    if (scale <= 0.f)
    {
        return;
    }
    const Glow* glow = projectileGlow(e);
    if (!glow)
    {
        return;
    }

    dlight_t* dl = CL_AllocDlight(ent);
    VectorCopy(e.origin, dl->origin);
    dl->die      = static_cast<float>(cl.time + 0.01);
    float radius = glow->radius * scale;
    if (glow == &knightFlame)
    {
        radius *= 0.92f + 0.08f * za::sin(static_cast<float>(cl.time) * 23.f + static_cast<float>(ent) * 1.7f);
    }
    setGlow(dl, glow->color, radius, 0.f);
}

// A scrag's or a hell knight's spike hitting a wall: a flash of its colour, fading out in a quarter
// of a second.
extern "C" void VR_ProjectileImpactLight(int kind, const float* pos)
{
    const float scale = vr_projectile_lights.value;
    if (scale <= 0.f)
    {
        return;
    }
    const Glow& glow = kind == 0 ? scragSpit : knightFlame;
    dlight_t*   dl   = CL_AllocDlight(0);
    VectorCopy(pos, dl->origin);
    dl->die = static_cast<float>(cl.time + 0.25);
    setGlow(dl, glow.color, 120.f * scale, 0.25f);
}

// Each frame a lightning beam is drawn: a stream of lights along it, one every beamLightSpacing
// units up to vr_beam_lights of them, the last where it strikes (bigger). They flicker and shift a
// little along the beam each frame, as its bolt segments do, and cast no shadows. The shambler's
// and Chthon's lightning too; not the grappling hook's rope.
extern "C" void VR_BeamLights(int index, qmodel_t* model, const float* start, const float* end)
{
    const int cap = za::clamp(static_cast<int>(vr_beam_lights.value), 0, maxBeamLights);
    if (cap <= 0 || !model || !modelmeta::has(model, modelmeta::Trait::Bolt))
    {
        return;
    }
    const glm::vec3 a{start[0], start[1], start[2]};
    const glm::vec3 b{end[0], end[1], end[2]};
    const float     len = glm::distance(a, b);
    if (len < 1.f)
    {
        return;
    }
    const int      n     = za::clamp(static_cast<int>(za::ceil(len / beamLightSpacing)), 1, cap);
    const float    step  = len / static_cast<float>(n);
    const unsigned frame = static_cast<unsigned>(cl.time * 30.0); // the flicker's rate: 30 a second
    for (int k = 0; k < n; k++)
    {
        const bool last = k == n - 1;
        const float jitter = last ? 0.f
                                  : (hash01(frame, static_cast<unsigned>(index), static_cast<unsigned>(k) * 2u) - 0.5f) * 0.5f;
        const float     t = (static_cast<float>(k + 1) + jitter) / static_cast<float>(n);
        const glm::vec3 p = glm::mix(a, b, t);
        const float flicker = 0.7f + 0.4f * hash01(frame, static_cast<unsigned>(index), static_cast<unsigned>(k) * 2u + 1u);
        const Glow& glow = last ? beamEnd : beamBolt;
        // Near lights fill the gaps between them; a short beam's few lights are no bigger.
        const float radius = last ? glow.radius : za::clamp(step * 2.f, 110.f, glow.radius);

        dlight_t* dl = CL_AllocDlight(beamLightKey - index * 16 - k);
        geom::store(p, dl->origin);
        dl->die = static_cast<float>(cl.time + 0.05);
        setGlow(dl, glow.color * flicker, radius * (0.9f + 0.1f * flicker), 0.f);
    }
    // Fewer lights than last frame (a shorter beam): the rest go out.
    for (int k = n; k < maxBeamLights; k++)
    {
        killDlight(beamLightKey - index * 16 - k);
    }
}

// Each client frame, after the entities: torches and flames (Quake's wall torches and flame balls,
// Rogue's candles and lanterns; static entities, or entities with those models) flicker a small
// warm light onto the room. The nearest vr_torch_lights in the source/destination PVS within
// torchLightDistance, each fading in and out as it is chosen or dropped (vr_torch_light_shadows of
// them cast shadows: the most important, held a while); brightness vr_torch_light_scale.
int qvr::emissive::torchLightsLit(const glm::vec3& eye, float& farthest)
{
    int n    = 0;
    farthest = 0.f;
    for (int i = 0; i < MAX_DLIGHTS; i++)
    {
        const dlight_t& dl = cl_dlights[i];
        if (dl.key <= torchLightKey && dl.key > torchLightKey - maxTorchLights && dl.die >= cl.time && dl.radius > 0.f)
        {
            n++;
            farthest = za::max(farthest, glm::distance(eye, glm::vec3{dl.origin[0], dl.origin[1], dl.origin[2]}));
        }
    }
    return n;
}

extern "C" void VR_TorchLights(void)
{
    QVR_PROFILE("torch lights");
    if (!torchListRegistered)
    {
        torchListRegistered = true;
        Cmd_AddCommand("vr_torch_lights_list", torchLightsList_f);
    }
    const int cap = za::clamp(static_cast<int>(vr_torch_lights.value), 0, maxTorchLights);
    if (cls.state != ca_connected || !cl.worldmodel)
    {
        return;
    }
    const int seat = CL_SeatIndex();
    auto&     mine = torches[seat];
    if (cl.worldmodel != torchWorld[seat] || worldGeneration() != torchGeneration[seat] || cl.time < torchLastTime[seat])
    {
        mine.clear(); // a new map (its lights were cleared with the client's state)
        torchWorld[seat]      = cl.worldmodel;
        torchGeneration[seat] = worldGeneration();
        torchLastTime[seat]   = cl.time;
    }
    const float dt      = static_cast<float>(za::clamp(cl.time - torchLastTime[seat], 0.0, 0.1));
    torchLastTime[seat] = cl.time;
    if (cap == 0 && mine.empty())
    {
        return;
    }

    const glm::vec3 eye{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]};
    // The candidates: torches in the PVS, near enough.
    za::Vector<TorchCandidate>& candidates = emissiveScratch.candidates;
    candidates.clear();
    portals::prepareLightViews(eye);
    const auto consider =
        [&](int id, const entity_t& e, const TorchKind* kind, const glm::vec3* takenFire = nullptr, float takenLevel = 1.f)
    {
        const glm::vec3 org{e.origin[0], e.origin[1], e.origin[2]};
        vec3_t          o{org.x, org.y, org.z};
        const int       leaf     = static_cast<int>(Mod_PointInLeaf(o, cl.worldmodel) - cl.worldmodel->leafs) - 1;
        const float     distance = portals::lightDistance(org, leaf);
        if (distance > torchLightDistance)
        {
            return;
        }
        TorchState& st = mine[id];
        st.distance    = distance;
        // A flame that moves (a burning monster's, QC vr_burning.qc): its light goes with it.
        const bool moved = id >= torchDynamicId && !takenFire && st.kind == kind && glm::distance(org, st.org) > 0.5f;
        if (st.kind != kind || moved)
        {
            // First seen (or another flame): place its light, seed its flicker by where it is.
            const float     s   = VR_EntityScale(&e);
            const float     yaw = glm::radians(e.angles[1]);
            const glm::vec3 off{kind->fire.x * za::cos(yaw) - kind->fire.y * za::sin(yaw),
                                kind->fire.x * za::sin(yaw) + kind->fire.y * za::cos(yaw),
                                kind->fire.z};
            st.kind  = kind;
            st.scale = s;
            st.org   = org;
            st.pos   = placeTorchLight(org + off * s);
            if (!moved)
            {
                // (In unsigned arithmetic: it wraps, where signed overflow is undefined.)
                st.seed = static_cast<unsigned>(static_cast<int>(org.x)) * 73856093u ^
                          static_cast<unsigned>(static_cast<int>(org.y)) * 19349663u ^
                          static_cast<unsigned>(static_cast<int>(org.z)) * 83492791u;
            }
        }
        // A taken wall torch (the wall torch's kind: its colour and brightness): at its flame wherever it is, placed
        // off the walls every frame as the wall torch's is once; as bright as its fire (its flicker's seed kept from
        // its wall).
        st.taken = takenFire != nullptr;
        st.level = takenFire ? takenLevel : 1.f;
        if (takenFire)
        {
            st.scale = 1.f;
            st.pos   = placeTorchLight(*takenFire);
        }
        candidates.pushBack({id, distance * (st.chosen ? 0.8f : 1.f)}); // hysteresis
    };
    if (cap > 0)
    {
        const int* efrags = cl_efrags;
        for (int i = 0; i < cl.num_statics && efrags; i++)
        {
            const entity_t& e = cl_static_entities[i];
            if (!e.model)
            {
                continue;
            }
            const int        count = *efrags++;
            const TorchKind* kind  = torchKind(e);
            if (kind)
            {
                bool seen = false;
                for (int j = 0; j < count && !seen; j++)
                {
                    seen = portals::lightDistance(geom::vec(e.origin), efrags[j]) < torchLightDistance;
                }
                if (seen)
                {
                    consider(i, e, kind);
                }
            }
            efrags += count;
        }
        // (Seats 2-4 look at every one with a model: walltorch::fire answers for the first seat's torches too.)
        for (const int i : entlists::here(seat == 0 ? ENTLIST_FIRE : ENTLIST_MODEL))
        {
            const entity_t&  e    = cl_entities[i];
            const TorchKind* kind = e.model && i != cl.viewentity ? torchKind(e) : nullptr;
            if (kind && e.alpha == ENTALPHA_ONE)
            {
                kind = nullptr; // drawn opaque on purpose: a flame with no light of its own (a fire's spread flames, QC vr_burning.qc)
            }
            if (!kind && walltorch::onWall(e))
            {
                kind = &torchKinds[0]; // a wall torch on its wall drawn as our stick (vr_walltorch.cpp): id's torch's light
            }
            glm::vec3  takenFire{0.f};
            float      takenLevel = 0.f;
            const bool taken      = !kind && e.model && walltorch::fire(i, takenFire, takenLevel);
            if (taken)
            {
                kind = &torchKinds[0]; // a wall torch taken off its wall, lit (vr_walltorch.cpp)
            }
            if (kind && e.msgtime == cl.mtime[0])
            {
                vec3_t             o{e.origin[0], e.origin[1], e.origin[2]};
                const za::PtrDiffT leaf = Mod_PointInLeaf(o, cl.worldmodel) - cl.worldmodel->leafs - 1;
                if (leaf < 0 || portals::lightDistance(geom::vec(o), static_cast<int>(leaf)) < torchLightDistance)
                {
                    consider(torchDynamicId + i, e, kind, taken ? &takenFire : nullptr, takenLevel);
                }
            }
        }
    }
    const za::SizeT chosenCount = za::min(candidates.size(), static_cast<za::SizeT>(cap));
    // (All sorted: the first chosenCount are std::partial_sort's, but for the order of equal scores.)
    za::quickSort(candidates.begin(), candidates.end(), [](const TorchCandidate& a, const TorchCandidate& b) {
        return a.score < b.score;
    });

    for (auto& [id, st] : mine)
    {
        st.chosen = false;
        st.rank   = -1;
    }
    for (za::SizeT c = 0; c < chosenCount; c++)
    {
        TorchState& st = mine[candidates[c].id];
        st.chosen      = true;
        st.rank        = static_cast<int>(c);
    }

    // The shadowed ones among those chosen: by importance, not by distance alone (a step closer to one torch or
    // back from another must not swap their shadows), held a while once chosen.
    const int                   shadowed         = za::clamp(static_cast<int>(vr_torch_light_shadows.value), 0, cap);
    za::Vector<TorchCandidate>& shadowCandidates = emissiveScratch.shadowCandidates;
    shadowCandidates.clear();
    for (za::SizeT c = 0; c < chosenCount; c++)
    {
        const TorchState& st     = mine[candidates[c].id];
        const float       radius = st.kind ? st.kind->radius * st.scale : 1.f;
        float             score  = radius / za::max(st.distance, 0.5f * radius);
        if (st.shadowed)
        {
            score *= torchShadowHysteresis;
            if (st.shadowHeld < torchShadowHold)
            {
                score *= torchShadowHoldBonus; // (unless far outdone)
            }
        }
        shadowCandidates.pushBack({candidates[c].id, score});
    }
    za::quickSort(shadowCandidates.begin(), shadowCandidates.end(), [](const TorchCandidate& a, const TorchCandidate& b) {
        return a.score > b.score;
    });
    for (auto& [id, st] : mine)
    {
        const bool was = st.shadowed;
        st.shadowed    = false;
        for (za::SizeT c = 0; c < shadowCandidates.size() && static_cast<int>(c) < shadowed; c++)
        {
            st.shadowed = st.shadowed || shadowCandidates[c].id == id;
        }
        st.shadowHeld = st.shadowed && was ? st.shadowHeld + dt : 0.f;
    }

    // Each fades towards its target: lit if chosen (less towards torchLightDistance), out if not.
    // Of those fading out, the brightest few keep their light until they are out, the rest go out
    // now.
    const float                          step   = dt / torchFadeTime;
    za::Vector<EmissiveScratch::Fading>& fading = emissiveScratch.fading;
    fading.clear();
    for (auto& [id, st] : mine)
    {
        const float d = st.distance;
        const float target = st.chosen ? za::clamp((torchLightDistance - d) / (0.25f * torchLightDistance), 0.f, 1.f) : 0.f;
        st.weight = st.weight < target ? za::min(target, st.weight + step) : za::max(target, st.weight - step);
        if (!st.chosen && st.weight > 0.f)
        {
            fading.pushBack({st.weight, id});
        }
    }
    if (fading.size() > 4)
    {
        za::quickSort(fading.begin(), fading.end(), [](const auto& a, const auto& b) { return a.weight > b.weight; });
        for (za::SizeT f = 4; f < fading.size(); f++)
        {
            mine[fading[f].id].weight = 0.f;
        }
    }

    // Light them.
    const float scale      = za::max(0.f, vr_torch_light_scale.value);
    const bool  darkplaces = vr_dlight_falloff.value != 0.f;
    // (questdefaults) The flicker's clock in steps of 1/vr_torch_flicker_rate s: the lights held between, so the
    // Quest's dynamic lightmap is not built again on those frames (vr_dlightmap.cpp: unchanged lights, no build).
    const double rate = static_cast<double>(vr_torch_flicker_rate.value);
    const double t    = rate > 0.0 ? za::floor(cl.time * rate + 1e-6) / rate : cl.time;
    for (auto& [id, st] : mine)
    {
        if (st.weight <= 0.f || scale <= 0.f || !st.kind)
        {
            killTorchLight(id, st);
            continue;
        }
        const float     n = torchFlicker(t, st.seed);
        const float     k = 1.f + 0.3f * n; // +-30% brightness (at most; mostly less)
        const glm::vec3 jitter{0.8f * valueNoise(t * 6.0 + 3.3, st.seed ^ 0x1234u),
                               0.8f * valueNoise(t * 6.0 + 9.1, st.seed ^ 0x4321u),
                               1.2f * valueNoise(t * 7.0 + 5.7, st.seed ^ 0x2468u)};
        const glm::vec3 p = st.pos + jitter * st.scale;

        dlight_t* dl = CL_AllocDlight(torchLightKey - id);
        geom::store(p, dl->origin);
        dl->die = static_cast<float>(cl.time + 0.1);
        // A taken torch's dying fire: dimmer and a little shorter.
        float     radius = st.kind->radius * st.scale * (1.f + 0.05f * n) * (0.75f + 0.25f * st.weight) *
                           (0.6f + 0.4f * st.level);
        glm::vec3 color  = st.kind->color * (scale * k * st.weight * st.level);
        if (!darkplaces)
        {
            // Quake's falloff: the colour is at most 1 (setGlow), so the flicker and the scale
            // change the reach.
            radius *= za::sqrt(za::clamp(scale * k * st.weight * st.level, 0.f, 2.f));
        }
        const bool takenShadow = st.taken && vr_walltorch_shadows.value != 0.f; // (vr_walltorch_shadows: whatever its rank)
        setGlow(dl, color, radius, 0.f, st.shadowed || takenShadow);
        st.lit = true;
    }
}

namespace
{
// ---- Burning trees -----------------------------------------------------------------------------
// A tree on fire (vr_treeboughs.cpp) lights the ground, the trunks and the things round it: two lights,
// where the fire is on each side of its trunk, as strong as it burns there. The nearest vr_tree_burn_lights trees;
// another tree's lights fade in as one's fade out. They flicker as a torch does, but slower and less (a big fire; light
// over so much of the view must not pulse), the two sides each in its own time.

constexpr Glow  treeFire{{1.9f, 0.95f, 0.32f}, 1.f}; // (its reach: vr_tree_burn_light_reach)
constexpr float treeLightDistance = 2200.f;          // none farther (fading out over the last quarter)
constexpr float treeFadeTime      = 0.8f;
// Of its reach, where it casts no shadow (all but the nearest tree's; the Quest's): it shines through walls.
constexpr float treeUnshadowedReach = 0.6f;
constexpr float treeJustLit = 0.25f; // s: a fire this new has its light at once (a loaded game's; one just lit is dim)
constexpr float treeFlicker = 0.12f; // brightness, at most to each side (mostly less)
constexpr float treeFlickerSpeed = 0.5f; // of a torch's

struct TreeLight
{
    int       tree{-1};
    float     weight{0.f}; // fading in and out, 0..1
    bool      chosen{false};
    bool      casts{false}; // shadows: the nearest vr_tree_burn_light_shadows trees'
    float     wide{0.f};    // ... its whole reach with them, easing over: 0..1
    glm::vec3 pos[2]{};
    float     level[2]{}; // as cast: held between the flicker's steps (vr_torch_flicker_rate)
};
struct TreeLights
{
    TreeLight lights[emissive::treeLightSlots];
    double    last{-1.0}; // the client's time then
    double    step{-1.0};
};
seat::PerSeat<TreeLights, seat::Lifetime::Client, seat::Replication::Local> treeLights{"burning trees' lights"};

void killTreeLight(TreeLight& l, const int slot)
{
    killDlight(emissive::treeLightKey - slot * 2);
    killDlight(emissive::treeLightKey - slot * 2 - 1);
    l = TreeLight{};
}

// How far a blaze is from what is seen (through a portal too): the nearer half's.
[[nodiscard]] float blazeDistance(const treeboughs::Blaze& z, const glm::vec3& eye, qmodel_t* world)
{
    float best = 1e9f;
    for (int k = 0; k < 2; ++k)
    {
        if (z.heat[k] <= 0.f)
        {
            continue;
        }
        vec3_t    o{z.at[k].x, z.at[k].y, z.at[k].z};
        const int leaf = static_cast<int>(Mod_PointInLeaf(o, world) - world->leafs) - 1;
        best           = za::min(best, leaf < 0 ? glm::distance(z.at[k], eye) : portals::lightDistance(z.at[k], leaf));
    }
    return best;
}

} // namespace

void emissive::treeFireLights(const SeatCtx& ctx)
{
    const client_state_t&                   client = ctx.client();
    TreeLights&                             st     = treeLights.get(ctx);
    const za::Span<const treeboughs::Blaze> blazes = treeboughs::blazes();
    bool                                    any    = !blazes.empty();
    for (const TreeLight& l : st.lights)
    {
        any = any || l.tree >= 0;
    }
    if (!any || !ctx.connected() || !ctx.hasWorld())
    {
        return;
    }
    const bool  first   = st.last < 0.0 || client.time < st.last;
    const float dt      = first ? 0.f : static_cast<float>(za::clamp(client.time - st.last, 0.0, 0.1));
    st.last             = client.time;
    const glm::vec3 eye = ctx.eye();
    portals::prepareLightViews(eye);

    // The nearest burning trees, one lit already kept until another is clearly nearer.
    const int cap   = za::clamp(static_cast<int>(vr_tree_burn_lights.value), 0, emissive::treeLightSlots / 2);
    int       taken = 0;
    for (TreeLight& l : st.lights)
    {
        l.chosen = false;
    }
    const int shadowed = vr_shadow_dlights.value > 0.f
                             ? static_cast<int>(za::clamp(vr_tree_burn_light_shadows.value, 0.f, 4.f))
                             : 0;
    float     target[emissive::treeLightSlots]{};
    while (taken < cap)
    {
        const treeboughs::Blaze* nearest = nullptr;
        int                      slot    = -1;
        float                    best = treeLightDistance, away = 0.f;
        for (const treeboughs::Blaze& z : blazes)
        {
            int mine = -1;
            for (int i = 0; i < emissive::treeLightSlots; ++i)
            {
                mine = st.lights[i].tree == z.tree ? i : mine;
            }
            if (mine >= 0 && st.lights[mine].chosen)
            {
                continue;
            }
            const float d     = blazeDistance(z, eye, client.worldmodel),
                        score = d * (mine < 0                ? 1.f
                                     : st.lights[mine].casts ? 0.65f
                                                             : 0.8f);
            if (d < treeLightDistance && score < best)
            {
                best    = score;
                away    = d;
                nearest = &z;
                slot    = mine;
            }
        }
        if (!nearest)
        {
            break;
        }
        for (int i = 0; i < emissive::treeLightSlots && slot < 0; ++i)
        {
            slot = st.lights[i].tree < 0 ? i : slot;
        }
        if (slot < 0)
        {
            break; // (the others are all still fading out: next frame)
        }
        TreeLight& l = st.lights[slot];
        target[slot] = za::clamp((treeLightDistance - away) / (0.25f * treeLightDistance), 0.f, 1.f);
        l.weight     = l.tree < 0 && nearest->age < treeJustLit ? target[slot] : l.weight;
        l.casts      = taken < shadowed;
        l.wide       = l.tree < 0 ? (l.casts ? 1.f : 0.f) : l.wide;
        l.tree       = nearest->tree;
        l.chosen     = true;
        ++taken;
    }

    // (as the torches': held between the steps of the flicker's clock, so that the Quest's lightmap rests)
    const double rate = static_cast<double>(vr_torch_flicker_rate.value);
    const double t    = rate > 0.0 ? za::floor(client.time * rate + 1e-6) / rate : client.time;
    const bool   anew = first || t != st.step;
    st.step           = t;
    const float scale = za::clamp(vr_tree_burn_light.value, 0.f, 8.f);
    const float whole = za::clamp(vr_tree_burn_light_reach.value, 32.f, 2000.f);
    for (int i = 0; i < emissive::treeLightSlots; ++i)
    {
        TreeLight& l = st.lights[i];
        if (l.tree < 0)
        {
            continue;
        }
        const float step = dt / treeFadeTime;
        l.weight = l.weight < target[i] ? za::min(target[i], l.weight + step) : za::max(target[i], l.weight - step);
        l.casts  = l.casts && l.chosen;
        l.wide   = l.casts ? za::min(1.f, l.wide + step) : za::max(0.f, l.wide - step);
        const float              reach = whole * (treeUnshadowedReach + (1.f - treeUnshadowedReach) * l.wide);
        const treeboughs::Blaze* z     = nullptr;
        for (const treeboughs::Blaze& b : blazes)
        {
            z = b.tree == l.tree ? &b : z;
        }
        if (!z || scale <= 0.f || (!l.chosen && l.weight <= 0.f))
        {
            killTreeLight(l, i);
            continue;
        }
        for (int k = 0; k < 2; ++k)
        {
            if (anew || l.level[k] <= 0.f)
            {
                const float n = torchFlicker(t * static_cast<double>(treeFlickerSpeed),
                                             0x7EE5u + static_cast<unsigned>(l.tree * 2 + k) * 13u);
                l.pos[k]      = z->at[k];
                l.level[k]    = z->heat[k] * l.weight * (1.f + treeFlicker * n);
            }
            if (l.level[k] <= 0.001f)
            {
                killDlight(emissive::treeLightKey - i * 2 - k);
                continue;
            }
            dlight_t* dl = CL_AllocDlight(emissive::treeLightKey - i * 2 - k);
            geom::store(l.pos[k], dl->origin);
            dl->die = static_cast<float>(client.time + 0.1);
            // (Quake's falloff: the colour at most 1, the level in the reach, as the torches')
            const float quakes = vr_dlight_falloff.value != 0.f ? 1.f : za::sqrt(za::clamp(scale * l.level[k], 0.f, 2.f));
            setGlow(dl,
                    treeFire.color * (scale * l.level[k]),
                    reach * (0.7f + 0.3f * za::min(l.level[k], 1.f)) * quakes,
                    0.f,
                    l.casts);
            if (l.casts)
            {
                lighting::dlightPastCutouts(dl);
            }
        }
    }
}

namespace
{
void screenLight(int key, const glm::vec3& pos, const glm::vec3& angles);
void hotLight(int key, const glm::vec3& pos, const glm::vec3& color, float strength, float radius);
} // namespace

void emissive::weaponScreenLight(int hand, const glm::vec3& pos, const glm::vec3& angles)
{
    screenLight(screenLightKey - hand, pos, angles);
}

void emissive::otherWeaponScreenLight(int player, int hand, const glm::vec3& pos, const glm::vec3& angles)
{
    constexpr int otherScreenLightKey = -0x5C60; // - (player - 1) * 2 - hand (syncfix5): to -0x5C7F
    if (player >= 1 && player <= MAX_SCOREBOARD && hand >= 0 && hand <= 1)
    {
        screenLight(otherScreenLightKey - (player - 1) * 2 - hand, pos, angles);
    }
}

void emissive::otherHotBarrelLight(int player, int hand, const glm::vec3& pos, const glm::vec3& color, float strength, float radius)
{
    constexpr int otherHotLightKey = -0x5A20; // - (player - 1) * 2 - hand (syncfix5): to -0x5A3F
    if (player >= 1 && player <= MAX_SCOREBOARD && hand >= 0 && hand <= 1 && strength > 0.f && radius > 0.f)
    {
        hotLight(otherHotLightKey - (player - 1) * 2 - hand, pos, color, strength, radius);
    }
}

void emissive::lanceChargeLight(int player, int hand, const glm::vec3& pos, const glm::vec3& color, float strength, float radius)
{
    constexpr int lanceLightKey = -0x5A40; // - (player - 1) * 2 - hand (lancecharge): to -0x5A5F
    if (player >= 1 && player <= MAX_SCOREBOARD && hand >= 0 && hand <= 1 && strength > 0.f && radius > 0.f)
    {
        hotLight(lanceLightKey - (player - 1) * 2 - hand, pos, color, strength, radius);
    }
}

void emissive::lancePropLight(int index, const glm::vec3& pos, const glm::vec3& color, float strength, float radius)
{
    if (index >= 0 && index < 16 && strength > 0.f && radius > 0.f)
    {
        hotLight(-0x5A60 - index, pos, color, strength, radius);
    }
}

namespace
{
void screenLight(int key, const glm::vec3& pos, const glm::vec3& angles)
{
    const float k      = vr_weapon_screen_light.value * gearlights::light(); // (dimmed: the gear lights)
    const float bright = za::clamp(vr_gadget_screen_brightness.value, 0.f, 2.f);
    if (k <= 0.f || bright <= 0.f)
    {
        return;
    }

    vec3_t a{angles.x, angles.y, angles.z}, f, r, u;
    AngleVectors(a, f, r, u);
    const glm::vec3 n = glm::normalize(glm::cross(geom::vec(r), geom::vec(u)));

    // A small, bright spot light on the screen, the way it faces: what is in front of the screen
    // (the hand holding the gun, the arm, a wall close by) is lit in its text's colour, and
    // nothing beside or behind it (the gun's sides and back, outside its cone), nor the room (out of
    // its reach). DarkPlaces' falloff is full to about 40% of the radius.
    dlight_t*       dl = CL_AllocDlight(key);
    const glm::vec3 p  = pos + n * screenLightOut;
    geom::store(p, dl->origin);
    dl->die                    = static_cast<float>(cl.time + 0.05);
    dl->radius                 = screenLightRadius;
    const bool      darkplaces = vr_dlight_falloff.value != 0.f;
    const glm::vec3 c = hue::color(vr_gadget_screen_hue, 0.55f, 1.f) * (bright * k * (darkplaces ? 1.5f : 2.5f));
    dl->color[0]      = c.r;
    dl->color[1]      = c.g;
    dl->color[2]      = c.b;
    if (darkplaces)
    {
        lighting::dlightLook(dl, 0.f, 0.f);
    }
    lighting::dlightSpot(dl, n, screenLightInner, screenLightOuter);
    lighting::dlightNoShadow(dl);
    lighting::dlightRig(dl);
}
} // namespace

void emissive::hotBladeLight(int index, const glm::vec3& pos, const glm::vec3& color, float strength, float radius)
{
    constexpr int hotBladeLightKey = -0x5A00; // - the blade's index
    if (index < 0 || index >= hotBladeLights)
    {
        return;
    }
    if (strength <= 0.f || radius <= 0.f)
    {
        killDlight(hotBladeLightKey - index);
        return;
    }
    hotLight(hotBladeLightKey - index, pos, color, strength, radius);
}

namespace
{
void hotLight(int key, const glm::vec3& pos, const glm::vec3& color, float strength, float radius)
{
    dlight_t* dl = CL_AllocDlight(key);
    geom::store(pos, dl->origin);
    dl->die           = static_cast<float>(cl.time + 0.05);
    const float k     = za::clamp(strength, 0.f, 2.f);
    const float reach = za::clamp(radius, 8.f, 400.f);
    if (vr_dlight_falloff.value != 0.f)
    {
        setGlow(dl, color * (0.8f * k), reach, 0.f);
    }
    else
    {
        setGlow(dl, color, reach * za::sqrt(za::clamp(0.8f * k, 0.f, 2.f)), 0.f); // (Quake's falloff: the reach dims it)
    }
}
} // namespace

void emissive::powerupLight(int index, const glm::vec3& pos, float strength, float radius, const glm::vec3& color)
{
    if (index >= 0 && index < powerupLights)
    {
        powerupGlowLight(powerupLightKey - index, pos, strength, radius, color);
    }
}

// A power-up light (yours, another player's copy's) under dlight `key`; strength 0: out.
void emissive::powerupGlowLight(int key, const glm::vec3& pos, float strength, float radius, const glm::vec3& color)
{
    if (strength <= 0.f || radius <= 0.f)
    {
        killDlight(key);
        return;
    }
    dlight_t* dl = CL_AllocDlight(key);
    geom::store(pos, dl->origin);
    dl->die           = static_cast<float>(cl.time + 0.05);
    const float k     = za::clamp(strength, 0.f, 2.f);
    const float reach = za::clamp(radius, 8.f, 400.f);
    if (vr_dlight_falloff.value != 0.f)
    {
        setGlow(dl, color * k, reach, 0.f);
    }
    else
    {
        setGlow(dl, color, reach * za::sqrt(k), 0.f); // (Quake's falloff: the reach dims it)
    }
}

void emissive::otherPowerupLight(int player, int hand, const glm::vec3& pos, float strength, float radius, const glm::vec3& color)
{
    if (player >= 1 && player <= MAX_SCOREBOARD && hand >= 0 && hand <= 1)
    {
        powerupGlowLight(powerupLightKey - powerupLights - (player - 1) * 2 - hand, pos, strength, radius, color); // (-0x5982 .. -0x59A1)
    }
}

bool emissive::isLavaGun(const qmodel_t* model)
{
    return model && (modelmeta::is(model, modelmeta::Id::VLava) || modelmeta::is(model, modelmeta::Id::VLava2) ||
                     modelmeta::is(model, modelmeta::Id::VNailPistolLava)); // (and the nail pistol's, nplava)
}

// Round 20: the lava nailguns' barrels show lava through their windows; loaded with lava nails the gun glows: a
// small lava-coloured light at the barrels (vr_lavagun_light, reach vr_lavagun_light_radius), unshadowed, slowly
// flickering as molten rock would (vr_lavagun_light_flicker). Keys below the ammo screens'.
void emissive::lavaGunLight(int index, const glm::vec3& pos, float strength)
{
    constexpr int lavaGunLightKey = -0x5B00;
    const float   k               = za::max(0.f, vr_lavagun_light.value) * za::clamp(strength, 0.f, 1.f);
    if (index < 0 || index >= lavaGunLights)
    {
        return;
    }
    if (k <= 0.f)
    {
        killDlight(lavaGunLightKey - index);
        return;
    }

    // A slow swell (about 1-3 Hz: lava, not a torch's flame) and a quicker shimmer on top.
    const unsigned seed = 0x1A7Au + static_cast<unsigned>(index) * 7919u;
    const float    n = 0.7f * valueNoise(cl.time * 1.7, seed) + 0.3f * valueNoise(cl.time * 6.5 + 13.1, seed ^ 0x77u);
    const float    flicker = 1.f + za::clamp(vr_lavagun_light_flicker.value, 0.f, 1.f) * 0.6f * n;

    dlight_t* dl = CL_AllocDlight(lavaGunLightKey - index);
    geom::store(pos, dl->origin);
    dl->die            = static_cast<float>(cl.time + 0.05);
    const float radius = za::clamp(vr_lavagun_light_radius.value, 8.f, 400.f) * (0.92f + 0.08f * flicker);
    // The lava nails' molten orange, a little deeper; dimmer than a nail's (it is under the hand, always on).
    const glm::vec3 color = glm::vec3{1.9f, 0.55f, 0.12f} * (0.55f * k * flicker);
    if (vr_dlight_falloff.value != 0.f)
    {
        setGlow(dl, color, radius, 0.f);
    }
    else
    {
        // Quake's falloff: the colour is at most 1, the brightness and the flicker change the reach.
        setGlow(dl, color, radius * za::sqrt(za::clamp(0.55f * k * flicker, 0.f, 2.f)), 0.f);
    }
}

// The held weapons' dim fullbright texels (the shotgun's sights) shine brighter: the alias shader
// adds the fullbright colour (the fullbright texture's, or for Ironwail's ALPHABRIGHT skins the
// unlit share of the skin, alpha 0) times 1 + boost * (1 - its brightness), so that dim red sights
// (palette 226-228) reach full red and the bloom (vr_bloom_color) makes them glow, while bright ones
// (muzzle flashes) hardly change.
extern "C" float VR_EntityFullbrightBoost(const entity_t* e)
{
    if (e->model && modelmeta::is(e->model, modelmeta::Id::VrExplosionDebris))
    {
        return 2.f;
    }
    // A lava nail's molten skin (fullbright 229-236, dim oranges) burns bright orange, for the
    // bloom, with the projectiles' lights.
    if (e->model && vr_projectile_lights.value > 0.f && modelmeta::is(e->model, modelmeta::Id::Lspike))
    {
        return 2.5f;
    }
    const float k = vr_weapon_glow.value;
    if (k <= 0.f || !e->model || e->model->type != mod_alias || !view::find(e))
    {
        return 0.f;
    }
    if (modelmeta::has(e->model, modelmeta::Trait::Hand) || weapons::slotForPart(e->model) < 0)
    {
        return 0.f;
    }
    return 3.f * k;
}

void emissive::onGameDirChanged()
{
    for (int s = 0; s < MAX_SPLITSEATS; s++)
    {
        torches[s].clear();
        torchWorld[s]      = nullptr;
        torchGeneration[s] = -1;
    }
}
