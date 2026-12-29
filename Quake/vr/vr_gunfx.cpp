// vr_gunfx.cpp -- see vr_gunfx.hpp.

#include "q_types.h"
#include "vr_ambient.hpp"
#include "vr_framestep.hpp"
#include "vr_seat.hpp"
#include "vr_seat_ctx.hpp"
#include "vr_gunfx.hpp"
#include "vr_gunvariants.hpp"
#include "vr_adguns.hpp"
#include "vr_body.hpp"
#include "cvars/vr_cvars_debug.hpp"
#include "cvars/vr_cvars_gunfx.hpp"
#include "cvars/vr_cvars_particle.hpp"
#include "tunables/vr_tunables_misc_g.hpp"
#include "tunables/vr_tunables_misc_n.hpp"
#include "tunables/vr_tunables_misc_h.hpp"
#include "vr_backend.hpp"
#include "q_sound.h"
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/common.hpp>
#include <glm/geometric.hpp>
#include <glm/matrix.hpp>
#include "q_limits.h"
#include "mathlib.h"
#include "protocol.h"
#include "cmd.h"
#include "console.h"
#include "render.h"
#include "client.h"
#include "gl_model.h"
#include "glquake.h"
#include "vr_view.hpp"
#include "vr_impacts.hpp"
#include "vr_muzzlewisps.hpp"
#include "vr_particles.hpp"
#include "vr_particle_events.hpp"
#include "vr_protocol.hpp"
#include "vr_hash.hpp"
#include "vr_geom.hpp"
#include "vr_profile.hpp"
#include "vr_random.hpp"
#include "vr_render.hpp"
#include "vr_testkit.hpp"
#include "vr_trace_client.hpp"
#include "vr_units.hpp"
#include "vr_weapon_ids.h"
#include "vr_weapons.hpp"
#include "vr_mpavatar.hpp"
#include "vr_entlists.hpp"

#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Math/Abs.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"
#include "Zancle/Random/FastNonCryptoRng.hpp"

#include <stdlib.h>


namespace qvr::gunfx
{
namespace
{

using weapons::Key;

// What a weapon's shots look like (the brief's table, archive/ROUND23.md "Punchier gunfire").
enum class GunfxKind : int
{
    None,
    Shotgun,      // the shotgun, the grunts' gun, AD's defender: sparks, smoke, the port's puff
    SuperShotgun, // the super shotgun, the Widowmaker: each barrel's sparks, smoke, the open breech's puff
    Revolver,     // sparks, smoke (its casings at the reload: vr_shells.cpp)
    Nail,         // the nail pistol and nailguns: few small sparks, a small quick puff, the barrel's heat
    Launcher,     // the grenade launchers, the proximity gun: a few sparks, a large cloud
    Rocket,       // the rocket launchers: a few sparks, a large cloud, the backblast
    Flare,        // sparks (redder), smoke
    Energy        // the thunderbolt, the laser cannon, the enforcers' rifle, AD's plasma guns: electric arcs, no smoke
};
constexpr const char* kindNames[] = {"none", "shotgun", "supershotgun", "revolver", "nail", "launcher", "rocket", "flare", "energy"};

struct Look
{
    int       sparks;      // a barrel's
    float     sparkSpeed;  // units a second
    float     sparkSpread; // the cone's width (sideways speed / forward)
    float     sparkSize;
    glm::vec3 sparkColour;
    int       smoke; // the muzzle's cone's puffs
    float     smokeSize;
    float     smokeSpeed;
    float     smokeLife;
    float     smokeAlpha;
    int       arcs; // ElectricSparks
    bool      port; // a shotgun's port's puff
    bool      backblast;
    float     interval; // seconds between its shots in sustained fire (its barrel's heat: a shot is that much fire)
    int       barrels;
};

constexpr Look looks[] = {
    // sparks: n speed spread size colour; smoke: n size speed life alpha; arcs port back interval barrels
    {0, 0.f, 0.f, 0.f, {0.f, 0.f, 0.f}, 0, 0.f, 0.f, 0.f, 0.f, 0, false, false, 0.f, 1},                  // None
    {10, 380.f, 0.2f, 1.9f, {1.f, 0.74f, 0.38f}, 14, 1.3f, 260.f, 0.55f, 0.55f, 0, true, false, 0.5f, 1}, // Shotgun
    {8, 380.f, 0.2f, 1.9f, {1.f, 0.74f, 0.38f}, 16, 1.5f, 280.f, 0.6f, 0.6f, 0, true, false, 0.7f, 2},  // SuperShotgun
    {8, 400.f, 0.17f, 1.8f, {1.f, 0.8f, 0.45f}, 10, 1.1f, 240.f, 0.5f, 0.5f, 0, false, false, 0.5f, 1}, // Revolver
    {4, 300.f, 0.18f, 1.5f, {1.f, 0.8f, 0.5f}, 5, 0.75f, 160.f, 0.35f, 0.4f, 0, false, false, 0.1f, 1}, // Nail
    {6, 220.f, 0.28f, 1.6f, {1.f, 0.65f, 0.3f}, 14, 2.1f, 220.f, 0.8f, 0.5f, 0, false, false, 0.6f, 1}, // Launcher
    {7, 260.f, 0.26f, 1.6f, {1.f, 0.65f, 0.3f}, 14, 2.2f, 250.f, 0.8f, 0.5f, 0, false, true, 0.8f, 1},  // Rocket
    {10, 320.f, 0.2f, 1.8f, {1.f, 0.45f, 0.25f}, 10, 1.2f, 210.f, 0.55f, 0.5f, 0, false, false, 0.5f, 1}, // Flare
    {0, 0.f, 0.f, 0.f, {0.f, 0.f, 0.f}, 0, 0.f, 0.f, 0.f, 0.f, 5, false, false, 0.1f, 1},                 // Energy
};
static_assert(za::getArraySize(looks) == za::getArraySize(kindNames));

[[nodiscard]] GunfxKind kindOf(int wid)
{
    switch (wid)
    {
        case WID_SHOTGUN:
        case WID_GRUNTGUN:
        case WID_ADDEFENDER:
            return GunfxKind::Shotgun;
        case WID_SUPER_SHOTGUN:
            return GunfxKind::SuperShotgun;
        case WID_REVOLVER:
            return GunfxKind::Revolver;
        case WID_NAILPISTOL:
        case WID_NAILGUN:
        case WID_SUPER_NAILGUN:
            return GunfxKind::Nail;
        case WID_GRENADE_LAUNCHER:
        case WID_PROXIMITY_GUN:
        case WID_ADGRENADE:
            return GunfxKind::Launcher;
        case WID_ROCKET_LAUNCHER:
        case WID_ADROCKET:
            return GunfxKind::Rocket;
        case WID_FLAREGUN:
            return GunfxKind::Flare;
        case WID_LIGHTNING:
        case WID_LASER_CANNON:
        case WID_ENFRIFLE:
        case WID_ADPLASMA:
        case WID_ADCENTURION:
            return GunfxKind::Energy;
        default:
            return GunfxKind::None; // the flamethrowers, the crossbow, melee, the grapple, the toolgun, Mjolnir
    }
}

// The two lasers and AD's enemy plasma rifles throw short streaks beyond the flash. Leave the Thunderbolt and
// its variants (including AD's player plasma gun) on arcs alone. In our own hands adGunBurst supplies the AD guns'
// hot trails, so layer fewer streaks over the Defender's and skip the launchers' sparks and the plasma guns' arcs.
[[nodiscard]] Look shotLook(GunfxKind kind, int wid, bool adBurst)
{
    Look look = looks[static_cast<int>(kind)];
    if (adBurst)
    {
        look.sparks = 0;
        look.arcs   = 0;
    }
    if (wid == WID_ADDEFENDER)
    {
        look.sparks = adBurst ? 6 : 12;
    }
    else if (wid == WID_LASER_CANNON || wid == WID_ENFRIFLE || wid == WID_ADPLASMA || wid == WID_ADCENTURION)
    {
        look.sparks      = 6;
        look.sparkSpeed  = 320.f;
        look.sparkSpread = 0.26f;
        look.sparkSize   = 1.7f;
        look.sparkColour = wid == WID_ADPLASMA || wid == WID_ADCENTURION ? adguns::fireFeel(wid - WID_ADROCKET).colour
                                                                         : glm::vec3{1.f, 0.48f, 0.18f};
    }
    return look;
}

// Our weapons' models (the name before any '#'): their ids (QC vr_weaponutil.qc VR_WEAPONS, both models of a row).
struct ModelId
{
    const char* name;
    int         wid;
};
constexpr ModelId modelIds[] = {
    {"progs/v_shot.mdl", WID_SHOTGUN},
    {"progs/v_shot2.mdl", WID_SUPER_SHOTGUN},
    {"progs/v_shot3.mdl", WID_SUPER_SHOTGUN}, // AD's Widowmaker ("progs/v_shot3.mdl#vr")
    {"progs/v_widowmaker.mdl", WID_SUPER_SHOTGUN},
    {"progs/dw_shot3.mdl", WID_SUPER_SHOTGUN},  // Dwell's Rotary Shotgun ("progs/dw_shot3.mdl#vr")
    {"progs/dw_rail.mdl", WID_LIGHTNING},       // Dwell's Crystal Lance
    {"progs/dw_lance.mdl", WID_LIGHTNING},      // the Crystal Lance as a lance (vr_dw_lance_pole)
    {"progs/dw_rotary.mdl", WID_SUPER_SHOTGUN}, // the Rotary Shotgun as a gauntlet (vr_dw_rotary_gauntlet)
    {"progs/v_nail.mdl", WID_NAILGUN},
    {"progs/v_lava.mdl", WID_NAILGUN},
    {"progs/v_nail2.mdl", WID_SUPER_NAILGUN},
    {"progs/v_lava2.mdl", WID_SUPER_NAILGUN},
    {"progs/v_rock.mdl", WID_GRENADE_LAUNCHER},
    {"progs/v_multi.mdl", WID_GRENADE_LAUNCHER},
    {"progs/v_prox.mdl", WID_PROXIMITY_GUN},
    {"progs/v_rock2.mdl", WID_ROCKET_LAUNCHER},
    {"progs/v_multi2.mdl", WID_ROCKET_LAUNCHER},
    {"progs/v_light.mdl", WID_LIGHTNING},
    {"progs/v_light_plasma.mdl", WID_LIGHTNING}, // its plasma ammo
    {"progs/v_plasma.mdl", WID_LIGHTNING},       // AD's Plasma Gun ("progs/v_plasma.mdl#vr")
    {"progs/v_laserg.mdl", WID_LASER_CANNON},
    {"progs/v_gruntgun.mdl", WID_GRUNTGUN},
    {"progs/v_enfrifle.mdl", WID_ENFRIFLE},
    {"progs/v_nailpistol.mdl", WID_NAILPISTOL},
    {"progs/v_nailpistol_lava.mdl", WID_NAILPISTOL}, // its lava nails (nplava)
    {"progs/v_flaregun.mdl", WID_FLAREGUN},
    {"progs/v_revolver.mdl", WID_REVOLVER},
};

// Each shooter's last shot (the fire rate's budget): the monsters' and the other players' (the oldest given up). Your
// hands' are in HandState.
struct Shooter
{
    int    key{-1};
    double last{-1.0};
};
constexpr int maxShooters = 16;
Shooter       shooters[maxShooters];

// Your hands: a shot due at the next frame, the barrel's heat.
struct HandState
{
    bool      due{false};
    Puffs     puffs;
    int       slot{-1};
    float     heat{0.f};       // the barrel's heat, 0 cold .. 1 full (heatShot, heatCool)
    float     peak{0.f};       // (its heat at its last shot: vr_debug_gunfx's "cold" line)
    double    lastShot{-1.0};  // cl.time of its last shot (cooling waits a shot's interval after it)
    double    lastBurst{-1.0}; // cl.time its last shot's particles were made (the fire rate's budget: rateScale)
    float     wisps{0.f};      // the wisps owed (fractions carried)
    float     vent{0.f};       // the nail pistol's vents still smoking, seconds (each shot adds)
    float     exhaust{0.f};    // a rocket launcher's exhaust still smoking, seconds
    float     ventOwed{0.f};   // (their puffs owed, fractions carried)
    double    lastFrame{-1.0};
    bool      wet{false}; // quench2: its muzzle in water or slime at its last frame (a quench once per dip: quenchAt)
    int       wid{-1};    // the gun's weapon id, its muzzle last placed (a gun leaving the hand smoking: LooseGun)
    glm::vec3 muzzle{0.f};
};

// A gun that left your hand still smoking (muzzlewisps::release): found on the prop it became (QC's thrown_weapon:
// the same weapon's model, thrown or dropped) or in a holster, the nearest to where its muzzle was, within
// kLooseSearch seconds; then followed (by entity number, or holster) while it is there.
struct LooseGun
{
    int              slot{-1}; // its weapon settings (-1: none followed)
    int              wid{-1};
    double           since{-1.0}; // cl.time it left the hand
    glm::vec3        last{0.f};   // its muzzle then, then as found last
    int              ent{0};      // the prop's client entity (0: none)
    int              holster{-1}; // ... or its holster (view::holsterGun's index)
    view::ViewEntity prop;        // (the prop as drawn: muzzleOf's)
};

// Each seat's (seat::Part::GunFx): your hands' shots due and barrels' heat, the guns you let go still smoking.
struct GunFxSeat
{
    HandState hands[2];
    LooseGun  loose[muzzlewisps::maxLoose];
};
[[nodiscard]] seat::Seat& here()
{
    return seat::current();
}
[[nodiscard]] GunFxSeat& fxOf(seat::Seat& s)
{
    return seat::part<GunFxSeat>(s, seat::Part::GunFx);
}
[[nodiscard]] GunFxSeat& fxHands()
{
    return fxOf(here());
}

// A seat's guns' effects forgotten.
void forget(seat::Seat& s)
{
    seat::resetPart<GunFxSeat>(s, seat::Part::GunFx);
    muzzlewisps::forget(s);
}

// The other players' barrels (syncfix5): heated by their shots (QVR_SVC_FIRED), cooling as yours (otherBarrelHeat). Not
// those of the players beside you in splitscreen: theirs are in their seats' HandState, whichever view asks.
struct OtherHeat
{
    int       slot{-1};
    GunfxKind kind{GunfxKind::None};
    float     heat{0.f};
    double    lastShot{-1.0};
    double    lastCool{-1.0}; // cl.time it was cooled to
    bool      wispDue{false}; // (mpsync) a shot came since othersFrame last ran: its smoke charges the wisps
};
OtherHeat otherHeats[MAX_SCOREBOARD + 1][2]; // seat-shared: other players' copies, by player (the effects: phase 7)

za::FastNonCryptoRng rng{0x9E3779B97F4A7C15ull}; // (visual only)

// A shot's muzzle sparks and frontal smoke as the player set them: Weapon Effects > Gunfire Particles' multipliers
// times the weapon's own (Weapon Offsets > Effects). All 1: as tuned.
struct Tune
{
    float sparkAmount{1.f}, sparkSize{1.f}, sparkSpeed{1.f};
    float smokeAmount{1.f}, smokeSize{1.f}, smokeSpeed{1.f}, smokeDirection{1.f}, smokeAlpha{1.f};
};

// The weapon settings' slot of weapon `wid` (a monster's gun `model`'s first; its id's own model's else), -1 if none.
[[nodiscard]] int slotOf(int wid, const qmodel_t* model)
{
    if (model)
    {
        if (const int s = weapons::slotForModel(model); s >= 0)
        {
            return s;
        }
    }
    for (const ModelId& id : modelIds)
    {
        if (id.wid != wid)
        {
            continue;
        }
        if (const int s = weapons::slotForName(id.name); s >= 0)
        {
            return s;
        }
    }
    return -1;
}

[[nodiscard]] float slotValue(int slot, Key key)
{
    return slot >= 0 ? za::max(weapons::value(slot, key), 0.f) : 1.f;
}

[[nodiscard]] Tune tuneFor(int slot)
{
    Tune t;
    t.sparkAmount    = za::clamp(vr_gunfx_spark_amount.value, 0.f, 4.f) * slotValue(slot, Key::GunfxSparks);
    t.sparkSize      = za::clamp(vr_gunfx_spark_size.value, 0.25f, 4.f) * slotValue(slot, Key::GunfxSparkSize);
    t.sparkSpeed     = za::clamp(vr_gunfx_spark_speed.value, 0.25f, 4.f);
    t.smokeAmount    = za::clamp(vr_gunfx_smoke_amount.value, 0.f, 4.f) * slotValue(slot, Key::GunfxSmoke);
    t.smokeSize      = za::clamp(vr_gunfx_smoke_size.value, 0.25f, 4.f) * slotValue(slot, Key::GunfxSmokeSize);
    t.smokeSpeed     = za::clamp(vr_gunfx_smoke_speed.value, 0.25f, 4.f);
    t.smokeDirection = za::clamp(vr_gunfx_smoke_direction.value, 0.f, 1.f);
    t.smokeAlpha     = za::clamp(vr_gunfx_smoke_alpha.value, 0.f, 3.f);
    return t;
}

// `n` times `k`, rounded (k 1: n).
[[nodiscard]] int times(int n, float k)
{
    return static_cast<int>(static_cast<float>(n) * za::max(k, 0.f) + 0.5f);
}

// When `key` (shot's shooter) last shot (cl.time; -1: not lately).
[[nodiscard]] double& lastShotOf(int key)
{
    if (key >= 0 && key < 2)
    {
        return fxHands().hands[key].lastBurst;
    }
    Shooter* s = &shooters[0];
    for (Shooter& o : shooters)
    {
        if (o.key == key)
        {
            return o.last;
        }
        if (o.last < s->last)
        {
            s = &o;
        }
    }
    *s = Shooter{key};
    return s->last;
}

// The budget of a shot by `key`: 1 at a shot every 0.3 s or slower, down to 0.35 at the super nailgun's rate and faster.
[[nodiscard]] float rateScale(int key)
{
    double&      last  = lastShotOf(key);
    const double since = last >= 0.0 ? cl.time - last : 1.0;
    last               = cl.time;
    return za::clamp(static_cast<float>(since) / 0.3f, 0.35f, 1.f);
}

[[nodiscard]] int scaled(int n, float budget)
{
    if (n <= 0 || budget <= 0.f)
    {
        return 0;
    }
    return za::max(1, static_cast<int>(static_cast<float>(n) * budget + 0.5f));
}

// A direction in a cone round `fwd` (`spread`: its sideways reach), `right` and `up` across it.
[[nodiscard]] glm::vec3 inCone(const glm::vec3& fwd, const glm::vec3& right, const glm::vec3& up, float spread)
{
    return glm::normalize(fwd + right * vrand::range(rng, -spread, spread) + up * vrand::range(rng, -spread, spread));
}

struct Counts
{
    int   sparks{0}, smoke{0}, glow{0}, arcs{0}, port{0}, back{0}, dust{0}, vent{0}, exhaust{0};
    float light{-1.f};                    // the place's light at the muzzle (placeLight), -1 if not looked up
    float sparkSize{1.f}, smokeSize{1.f}; // (the Tune's: vr_debug_gunfx prints them)
};

lightcache_t placeCache; // (placeLight's)

// The place's light at `at` (what a model there has, ambient::lightPoint: 1 at Quake's full light), once a shot: the
// smoke's grey follows it (drawn emissive, as the flash lit it: never black in the dark, never glowing in a lit room).
[[nodiscard]] float placeLight(const glm::vec3& at)
{
    if (!cl.worldmodel)
    {
        return 1.f;
    }
    return za::clamp(static_cast<float>(ambient::lightPoint(at, placeCache)) / 128.f, 0.f, 1.6f);
}

int gunfxPut(const particles::GunParticle& g)
{
    return particles::gunParticle(g) ? 1 : 0;
}

void sparksAt(const glm::vec3& at,
              const Muzzle&    m,
              const glm::vec3& right,
              const glm::vec3& up,
              const Look&      look,
              int              n,
              const Tune&      tune,
              Counts&          c)
{
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind              = particles::GunParticle::Spark;
        const glm::vec3 dir = inCone(m.fwd, right, up, look.sparkSpread);
        // (out of the flash's core already: a few units ahead, so neither the flash nor the cone's first puffs hide them)
        g.org = at + dir * vrand::range(rng, 1.5f, 4.f);
        g.vel = dir * (look.sparkSpeed * tune.sparkSpeed * vrand::range(rng, 0.5f, 1.15f)) + m.drift;
        g.color = glm::vec4{glm::mix(look.sparkColour, glm::vec3{1.f, 0.95f, 0.78f}, vrand::range(rng, 0.2f, 0.8f)), 1.f};
        g.scale   = look.sparkSize * tune.sparkSize * vrand::range(rng, 0.85f, 1.25f);
        g.life    = vrand::range(rng, 0.12f, 0.28f);
        g.drag    = 2.4f;
        g.gravity = 0.5f;
        g.streak  = 0.035f;
        c.sparks += gunfxPut(g);
    }
}

// The smoke's grey in a place lit `light` (placeLight): it is drawn emissive, so it takes the place's light here once.
// Lighter in a lit room, a dim grey (never black, never glowing) in the dark.
float smokeLight = 1.f; // (this shot's: emit() sets it)

[[nodiscard]] float smokeGrey()
{
    return vrand::range(rng, 0.9f, 1.05f) * (0.3f + 0.3f * za::min(smokeLight, 1.3f));
}

// How a cone of smoke moves: its swirl (turbulence, units a second squared; vr_gunfx_turbulence scales it), the seconds
// it fades in over (the flash's moment: it billows out of the muzzle with it, not before), how fast it rises (times
// Quake's gravity, up) and how far ahead of `at` its puffs start at the cone's tip (units).
struct ConeMotion
{
    float turb, fadeIn, rise, lead;
};
constexpr ConeMotion frontal{150.f, 0.035f, 0.008f, 4.f}; // the muzzle's: forward, expanding, swirling, barely rising
constexpr ConeMotion rising{50.f, 0.f, 0.04f, 0.f};       // a port's puff: up and away
constexpr ConeMotion blast{170.f, 0.03f, 0.012f, 3.f};    // a rocket's backblast out of its exhaust

// A cone of smoke out of `at` along `dir`: `n` puffs, `size`, `speed` (the cone's reach is about speed / 6 units: the
// drag), `life`, `alpha`, its `motion`, `colour` (grey by default), the shooter's motion in it. The puffs are spread
// along the cone: the first slow, wide and dense at the muzzle (they rise a little: the smoke left hanging there), the
// last fast, narrow and thinner at its tip; each grows as it slows and the swirl carries it about, so the cone billows
// forward, opens out turbulently and fades over its life. `direction` (vr_gunfx_smoke_direction): 1 that cone, 0 every
// way out of `at`, in between each puff's way that far from a random one towards the cone's.
void smokeCone(const glm::vec3&  at,
               const glm::vec3&  dir,
               const glm::vec3&  right,
               const glm::vec3&  up,
               const glm::vec3&  drift,
               int               n,
               float             size,
               float             speed,
               float             life,
               float             alpha,
               float             spread,
               const ConeMotion& motion,
               int&              count,
               const glm::vec3&  tint      = glm::vec3{1.f},
               float             direction = 1.f)
{
    const float turb = motion.turb * za::clamp(vr_gunfx_turbulence.value, 0.f, 3.f);
    for (int i = 0; i < n; i++)
    {
        const float            t = n > 1 ? static_cast<float>(i) / static_cast<float>(n - 1) : 0.5f; // muzzle .. tip
        particles::GunParticle g;
        g.kind      = particles::GunParticle::Smoke;
        glm::vec3 d = inCone(dir, right, up, spread * (1.3f - 0.7f * t));
        if (direction < 1.f)
        {
            const float     z = vrand::range(rng, -1.f, 1.f);
            const float     a = vrand::range(rng, 0.f, 6.2831853f);
            const float     r = za::sqrt(za::max(1.f - z * z, 0.f));
            const glm::vec3 any{r * za::cos(a), r * za::sin(a), z};
            const glm::vec3 w = glm::mix(any, d, za::max(direction, 0.f));
            d                 = glm::dot(w, w) > 1e-4f ? glm::normalize(w) : any;
        }
        g.org            = at + d * (vrand::range(rng, 0.f, 2.f) + motion.lead * t);
        g.vel            = d * (speed * (0.12f + 0.95f * t) * vrand::range(rng, 0.85f, 1.15f)) + drift * 0.8f;
        const float grey = smokeGrey();
        g.color          = glm::vec4{glm::vec3{grey, grey, grey * 0.97f} * tint,
                                     za::min(alpha * (1.f - 0.35f * t) * vrand::range(rng, 0.8f, 1.f), 1.f)};
        g.scale          = size * vrand::range(rng, 1.6f, 2.6f);
        g.grow           = size * vrand::range(rng, 35.f, 50.f) * (0.7f + 0.6f * t);
        g.life           = life * vrand::range(rng, 0.75f, 1.1f);
        g.drag           = 6.f;
        g.gravity        = -(t < 0.25f ? za::max(motion.rise, 0.04f) : motion.rise);
        g.turb           = turb * vrand::range(rng, 0.7f, 1.3f);
        g.fadeIn         = motion.fadeIn * vrand::range(rng, 0.7f, 1.3f);
        count += gunfxPut(g);
    }
}

// A drawn gun's model (its own coordinates, as anchors and Blender have them) as placed in the world now: a point is
// `o + x * px + y * py + z * pz`. False if the muzzle comes with no gun (a monster's own).
struct GunFrame
{
    glm::vec3 o, x, y, z;
};
[[nodiscard]] const qmodel_t* gunModel(const Muzzle& m)
{
    return m.view ? m.view->ent.model : m.gun ? m.gun->model : nullptr;
}
[[nodiscard]] bool gunFrame(const Muzzle& m, GunFrame& f)
{
    if (m.view)
    {
        f.o = view::modelPoint(*m.view, glm::vec3{0.f});
        f.x = view::modelPoint(*m.view, glm::vec3{1.f, 0.f, 0.f}) - f.o;
        f.y = view::modelPoint(*m.view, glm::vec3{0.f, 1.f, 0.f}) - f.o;
        f.z = view::modelPoint(*m.view, glm::vec3{0.f, 0.f, 1.f}) - f.o;
        return true;
    }
    if (!m.gun || !m.gun->model || m.gun->model->type != mod_alias)
    {
        return false;
    }
    if (const view::ViewEntity* ve = view::find(m.gun))
    {
        Muzzle v;
        v.view = ve;
        return gunFrame(v, f);
    }
    // (entityMatrix maps the model's bytes: a model point is (p - scale_origin) / scale of them)
    const aliashdr_t* hdr = static_cast<const aliashdr_t*>(Mod_Extradata(m.gun->model));
    float             a[16];
    render::entityMatrix(*m.gun, false, m.gun->scale ? m.gun->scale : ENTSCALE_DEFAULT, glm::vec3{0.f}, a);
    const glm::vec3 s = geom::vec(hdr->scale), so = geom::vec(hdr->scale_origin);
    const auto      col = [&](int k) { return glm::vec3{a[k * 4], a[k * 4 + 1], a[k * 4 + 2]}; };
    f.x                 = col(0) / s.x;
    f.y                 = col(1) / s.y;
    f.z                 = col(2) / s.z;
    f.o                 = col(3) - f.x * so.x - f.y * so.y - f.z * so.z;
    return true;
}
[[nodiscard]] glm::vec3 at(const GunFrame& f, const glm::vec3& p)
{
    return f.o + f.x * p.x + f.y * p.y + f.z * p.z;
}

// The nail pistol's side vents (Misc/quakevr/models_src/nailpistol; v_nailpistol.mdl): three slots in each side of its
// receiver, x 4.91..7.57, the side faces at y +-1.2, each slot's z below.
constexpr float ventX0 = 4.91f, ventX1 = 7.57f, ventSide = 1.2f;
constexpr float ventZ[] = {3.08f, 3.83f, 4.59f};

// Light smoke out of `n` places in the nail pistol's vents (random slots, along each): drifting out of the side and up,
// a pale grey (not dark: the heat leaving the gun), thin, swirling a little; `strength` its opacity's share.
int ventSmoke(const GunFrame& f, const glm::vec3& drift, int n, float strength)
{
    if (n <= 0 || !particles::enabled())
    {
        return 0;
    }
    const float     turb  = 40.f * za::clamp(vr_gunfx_turbulence.value, 0.f, 3.f);
    const float     light = za::min(smokeLight, 1.3f);
    const glm::vec3 outY  = glm::normalize(f.y + glm::vec3{1e-6f});
    int             made  = 0;
    for (int i = 0; i < n; i++)
    {
        const float            side = (rng.getI(0, 1) == 0) ? -1.f : 1.f;
        const float            z    = ventZ[rng.getI(0, 2)] + vrand::range(rng, -0.12f, 0.12f);
        const float            x    = vrand::range(rng, ventX0 + 0.25f, ventX1 - 0.25f);
        particles::GunParticle g;
        g.kind = particles::GunParticle::Smoke;
        g.org  = at(f, glm::vec3{x, side * (ventSide + 0.05f), z});
        g.vel  = outY * (side * vrand::range(rng, 4.f, 10.f)) + glm::vec3{0.f, 0.f, vrand::range(rng, 9.f, 16.f)} +
                 drift * 0.8f;
        const float grey = za::min(0.95f, vrand::range(rng, 0.95f, 1.05f) * (0.55f + 0.3f * light));
        g.color          = glm::vec4{grey, grey, grey * 0.98f, strength * vrand::range(rng, 0.22f, 0.32f)};
        g.scale          = vrand::range(rng, 0.45f, 0.75f);
        g.grow           = vrand::range(rng, 5.f, 9.f);
        g.life           = vrand::range(rng, 0.6f, 1.f);
        g.drag           = 2.f;
        g.gravity        = -0.05f;
        g.turb           = turb;
        g.fadeIn         = 0.06f;
        made += gunfxPut(g);
    }
    return made;
}

// A rocket launcher's exhaust (its back end, out of which the backblast goes): where and which way, in the world.
// The AD rocket launcher's from its own settings (adguns::FireFeel), ours (v_rock2.mdl) its tube's back end; else
// behind the muzzle by the gun's length.
struct ModelExhaust
{
    const char* name;
    glm::vec3   at, dir;
};
constexpr ModelExhaust exhausts[] = {
    {"progs/v_rock2.mdl", {-6.3f, -0.04f, 4.78f}, {-1.f, 0.f, 0.f}}, // (the tube's back ring, middle 4.78 high)
};
void exhaustOf(const Muzzle& m, glm::vec3& where, glm::vec3& dir, bool& onGun)
{
    const float length    = m.gunLength > 0.f ? m.gunLength : 30.f;
    where                 = m.at - m.fwd * length;
    dir                   = -m.fwd;
    onGun                 = false;
    const qmodel_t* model = gunModel(m);
    GunFrame        f{};
    if (!model || !gunFrame(m, f))
    {
        return;
    }
    glm::vec3 p, d;
    if (const int v = adguns::variantOf(model->name); v >= 0 && adguns::fireFeel(v).backBlast)
    {
        p = adguns::fireFeel(v).exhaust;
        d = adguns::fireFeel(v).exhaustDir;
    }
    else
    {
        const char*         hash = ZA_STRCHR(model->name, '#');
        const za::SizeT     len  = hash ? static_cast<za::SizeT>(hash - model->name) : ZA_STRLEN(model->name);
        const ModelExhaust* e    = nullptr;
        for (const ModelExhaust& x : exhausts)
        {
            if (ZA_STRLEN(x.name) == len && ZA_STRNCMP(x.name, model->name, len) == 0)
            {
                e = &x;
            }
        }
        if (!e)
        {
            return;
        }
        p = e->at;
        d = e->dir;
    }
    const glm::vec3 w = at(f, p + d) - at(f, p);
    if (glm::dot(w, w) < 1e-8f)
    {
        return;
    }
    where = at(f, p);
    dir   = glm::normalize(w);
    onGun = true;
}

// The exhaust smoking after the shot: `n` slow puffs out of it and rising, mid grey, swirling (your hand's each frame
// for a moment, following the gun; a monster's at the shot, fading in one after another).
int exhaustSmoke(const glm::vec3& where, const glm::vec3& dir, const glm::vec3& drift, int n, float strength, bool staggered)
{
    if (n <= 0 || !particles::enabled())
    {
        return 0;
    }
    const float turb = 70.f * za::clamp(vr_gunfx_turbulence.value, 0.f, 3.f);
    int         made = 0;
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind = particles::GunParticle::Smoke;
        g.org  = where + dir * vrand::range(rng, 0.5f, 2.f) +
                 glm::vec3{vrand::range(rng, -0.6f, 0.6f), vrand::range(rng, -0.6f, 0.6f), 0.f};
        g.vel = dir * vrand::range(rng, 10.f, 25.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 10.f, 18.f)} + drift * 0.8f;
        const float grey = smokeGrey() * 1.1f;
        g.color          = glm::vec4{grey, grey, grey * 0.97f, strength * vrand::range(rng, 0.35f, 0.45f)};
        g.scale          = vrand::range(rng, 1.f, 1.6f);
        g.grow           = vrand::range(rng, 8.f, 13.f);
        g.life           = vrand::range(rng, 0.8f, 1.2f);
        g.drag           = 2.f;
        g.gravity        = -0.06f;
        g.turb           = turb;
        g.fadeIn         = staggered ? vrand::range(rng, 0.05f, 0.5f) : 0.05f;
        made += gunfxPut(g);
    }
    return made;
}

// A rocket launcher's vents facing you (its model's own coordinates): v_rock2.mdl's two slots in the back face of its
// head (its shoulder at x 33.3, round the tube; the slots y -4.72..-3.36 and 3.36..4.55, z 6.57..7.51), facing back.
struct ModelVents
{
    const char* name;
    glm::vec3   at[2];
    glm::vec3   dir;
};
constexpr ModelVents rocketVents[] = {
    {"progs/v_rock2.mdl", {{33.2f, -4.05f, 7.05f}, {33.2f, 3.95f, 7.05f}}, {-1.f, 0.f, 0.f}},
};
[[nodiscard]] const ModelVents* ventsOf(const Muzzle& m, GunFrame& f)
{
    const qmodel_t* model = gunModel(m);
    if (!model || !gunFrame(m, f))
    {
        return nullptr;
    }
    const char*     hash = ZA_STRCHR(model->name, '#');
    const za::SizeT len  = hash ? static_cast<za::SizeT>(hash - model->name) : ZA_STRLEN(model->name);
    for (const ModelVents& v : rocketVents)
    {
        if (ZA_STRLEN(v.name) == len && ZA_STRNCMP(v.name, model->name, len) == 0)
        {
            return &v;
        }
    }
    return nullptr;
}

// Light smoke out of a rocket launcher's vents (`n` puffs, either vent): back out of them, at you, and up, curling.
int rocketVentSmoke(const GunFrame& f, const ModelVents& v, const glm::vec3& drift, int n, float strength)
{
    if (n <= 0 || !particles::enabled())
    {
        return 0;
    }
    const float     turb = 40.f * za::clamp(vr_gunfx_turbulence.value, 0.f, 3.f);
    const glm::vec3 back = glm::normalize(at(f, v.dir) - at(f, glm::vec3{0.f}) + glm::vec3{1e-6f});
    const glm::vec3 side = glm::normalize(f.y + glm::vec3{1e-6f});
    int             made = 0;
    for (int i = 0; i < n; i++)
    {
        const int              k   = rng.getI(0, 1);
        const float            out = k == 0 ? -1.f : 1.f;
        particles::GunParticle g;
        g.kind = particles::GunParticle::Smoke;
        g.org  = at(f, v.at[k] + glm::vec3{-0.1f, vrand::range(rng, -0.5f, 0.5f), vrand::range(rng, -0.3f, 0.3f)});
        g.vel  = back * vrand::range(rng, 5.f, 11.f) + side * (out * vrand::range(rng, 1.f, 4.f)) +
                 glm::vec3{0.f, 0.f, vrand::range(rng, 8.f, 14.f)} + drift * 0.8f;
        const float grey = za::min(0.9f, smokeGrey() * 1.15f);
        g.color          = glm::vec4{grey, grey, grey * 0.98f, strength * vrand::range(rng, 0.24f, 0.34f)};
        g.scale          = vrand::range(rng, 0.5f, 0.8f);
        g.grow           = vrand::range(rng, 6.f, 9.f);
        g.life           = vrand::range(rng, 0.6f, 1.f);
        g.drag           = 2.f;
        g.gravity        = -0.05f;
        g.turb           = turb;
        g.fadeIn         = 0.05f;
        made += gunfxPut(g);
    }
    return made;
}

// The flash's light in its smoke: a warm glow filling the cone's start for a moment.
void flashGlow(const Muzzle& m, const Look& look, Counts& c)
{
    particles::GunParticle g;
    g.kind  = particles::GunParticle::Glow;
    g.org   = m.at + m.fwd * (2.f * look.smokeSize);
    g.vel   = m.fwd * 30.f + m.drift;
    g.color = glm::vec4{1.f, 0.62f, 0.28f, 0.45f};
    g.scale = 6.f * look.smokeSize;
    g.grow  = 30.f * look.smokeSize;
    g.life  = 0.07f;
    g.drag  = 6.f;
    c.glow += gunfxPut(g);
}

// The backblast: a swirling cone out of the exhaust, the exhaust smoking (a monster's: here; your hand's: handFrame),
// and dust off the floor under it, if near.
void backblast(const Muzzle& m, const glm::vec3& right, const glm::vec3& up, float budget, bool own, Counts& c)
{
    glm::vec3 rear, out;
    bool      onGun = false;
    exhaustOf(m, rear, out, onGun);
    if (vr_debug_gunfx.value)
    {
        Con_Printf("gunfx exhaust at %.1f %.1f %.1f dir %.2f %.2f %.2f (%s), muzzle %.1f %.1f %.1f\n",
                   rear.x,
                   rear.y,
                   rear.z,
                   out.x,
                   out.y,
                   out.z,
                   onGun ? "the gun's" : "behind the muzzle",
                   m.at.x,
                   m.at.y,
                   m.at.z);
    }
    smokeCone(rear, out, right, up, m.drift, scaled(16, budget), 1.5f, 240.f, 0.85f, 0.6f, 0.3f, blast, c.back);
    GunFrame gf{};
    if (const ModelVents* v = ventsOf(m, gf))
    {
        c.vent += rocketVentSmoke(gf, *v, m.drift, scaled(7, budget), 1.f); // (the vents facing you; your hand's go on: afterSmoke)
    }
    if (!own)
    {
        c.exhaust += exhaustSmoke(rear, out, m.drift, scaled(6, budget), 1.f, true);
    }
    const glm::vec3 below = rear - glm::vec3{0.f, 0.f, 80.f};
    const float     f     = worldtrace::line(rear, below);
    if (f >= 1.f)
    {
        return;
    }
    const glm::vec3 floor = rear + (below - rear) * f + glm::vec3{0.f, 0.f, 2.f};
    const glm::vec3 back  = glm::normalize(glm::vec3{-m.fwd.x, -m.fwd.y, 0.f} + glm::vec3{1e-4f, 0.f, 0.f});
    const int       n     = scaled(6, budget * (1.f - f * 0.6f));
    for (int i = 0; i < n; i++)
    {
        particles::GunParticle g;
        g.kind              = particles::GunParticle::Smoke;
        const float     a   = vrand::range(rng, 0.f, 6.2831853f);
        const glm::vec3 out = glm::vec3{za::cos(a), za::sin(a), 0.f} * 0.6f + back;
        g.org               = floor + out * vrand::range(rng, 2.f, 8.f);
        g.vel               = out * vrand::range(rng, 40.f, 90.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 8.f, 20.f)};
        const float k       = vrand::range(rng, 0.3f, 0.38f);
        g.color             = glm::vec4{k, k * 0.9f, k * 0.76f, 0.26f * vrand::range(rng, 0.7f, 1.f)};
        g.scale             = vrand::range(rng, 3.f, 5.f);
        g.grow              = vrand::range(rng, 15.f, 25.f);
        g.life              = vrand::range(rng, 0.8f, 1.3f);
        g.drag              = 3.f;
        g.gravity           = -0.01f;
        c.dust += gunfxPut(g);
    }
}

[[nodiscard]] bool on(const cvar_t& v)
{
    return v.value != 0.f;
}

// The shot itself (shot() and the test): returns what it made.
void report(int wid, GunfxKind kind, int shooter, float budget, const Counts& c)
{
    if (vr_debug_gunfx.value)
    {
        Con_Printf("gunfx shot who %s %d wid %d kind %s budget %.2f sparks %d smoke %d glow %d arcs %d port %d back %d dust %d\n",
                   shooter < 2 ? "player" : "enemy",
                   shooter,
                   wid,
                   kindNames[static_cast<int>(kind)],
                   budget,
                   c.sparks,
                   c.smoke,
                   c.glow,
                   c.arcs,
                   c.port,
                   c.back,
                   c.dust);
        Con_Printf("gunfx light %.2f vent %d exhaust %d size %.2f %.2f\n",
                   c.light,
                   c.vent,
                   c.exhaust,
                   c.sparkSize,
                   c.smokeSize); // (own line: long ones wrap)
    }
}

// The nailguns fire out of one barrel at a time, as their firing frames show it (1..8: that barrel pushed forward;
// QC player_nail1/2's nails alternate the same way): each barrel's bore end as two opposite points of its front ring
// (anchors, so they follow the drawn, blended pose; their middle the bore's centre), and the barrel of each frame.
// Frame 0 (at rest, or a gun not animated: an armed grunt's) has none: the muzzle as set. Found from the models' poses
// (scratch nb_mdl4.py's way: each frame's barrel furthest forward).
struct FiringBarrels
{
    const char* name;
    const char* ring[4][2];
    int         barrelOfFrame[8]; // frames 1..8
};
constexpr FiringBarrels firingBarrels[] = {
    {"progs/v_nail.mdl",
     {{"20.2100 -1.4772 5.5708", "20.2100 -5.8467 2.1119"}, {"20.2100 6.0067 2.1119", "20.2100 1.5442 5.5708"}},
     {0, 1, 0, 1, 0, 1, 0, 1}},
    {"progs/v_nail2.mdl",
     // clang-format off
        {{"40.0791 -4.6469 -3.5170", "40.0791 -4.6469 1.6650"}, {"40.0791 2.4535 3.6241", "40.0791 -2.6182 3.6241"},
            {"40.0791 4.5418 -3.5170", "40.0791 4.5418 1.6650"}, {"40.0791 1.0215 -3.2011", "40.0791 -1.2459 -7.8143"}},
        {0, 1, 2, 3, 0, 1, 2, 3}},
    // clang-format on
};

// The barrel gun `m` fires out of on its drawn frame (firingBarrels): its bore end in `at`, its number returned; -1
// none (another gun, frame 0, no drawn gun).
int firingBarrel(const Muzzle& m, glm::vec3& at)
{
    const view::ViewEntity* ve    = m.view ? m.view : m.gun ? view::find(m.gun) : nullptr;
    const int               frame = m.nailFrame ? m.nailFrame : ve ? ve->ent.frame : 0;
    if (!ve || !ve->ent.model || ve->ent.model->type != mod_alias || frame < 1 || frame > 8)
    {
        return -1;
    }
    const char*     name = gunvariants::resolve(ve->ent.model->name); // (a lava nailgun: its nailgun's barrels)
    const char*     hash = ZA_STRCHR(name, '#');
    const za::SizeT len  = hash ? static_cast<za::SizeT>(hash - name) : ZA_STRLEN(name);
    for (const FiringBarrels& g : firingBarrels)
    {
        if (ZA_STRLEN(g.name) == len && ZA_STRNCMP(g.name, name, len) == 0)
        {
            const int b = g.barrelOfFrame[frame - 1];
            at          = 0.5f * (view::anchorPosition(*ve, g.ring[b][0], glm::vec3{0.f}) +
                                  view::anchorPosition(*ve, g.ring[b][1], glm::vec3{0.f}));
            return b;
        }
    }
    return -1;
}

// Whether the muzzle at `at` is submerged in any liquid (water, slime, lava, currents).
[[nodiscard]] bool muzzleSubmerged(const glm::vec3& at)
{
    return worldtrace::isLiquid(worldtrace::clientLiquidContents(at));
}

Counts emit(int wid, const Muzzle& gunMuzzle, int shooter, bool adBurst, bool ports, int slot)
{
    Counts c;
    // A nailgun's sparks, smoke and flash out of the barrel that fires (firingBarrels); the rest from its muzzle.
    Muzzle          m         = gunMuzzle;
    const glm::vec3 setMuzzle = m.at;
    const int       barrel    = firingBarrel(m, m.at);
    if (vr_debug_gunfx.value && barrel >= 0)
    {
        // (its side: + the gun's right as drawn, from the muzzle as set; up: + above it)
        const glm::vec3 gunRight = glm::normalize(glm::cross(m.fwd, m.up) + glm::vec3{1e-6f});
        const glm::vec3 d        = m.at - setMuzzle;
        Con_Printf("gunfx barrel who %d wid %d frame %d barrel %d side %.2f up %.2f fwd %.2f\n",
                   shooter,
                   wid,
                   m.view ? m.view->ent.frame : -1,
                   barrel,
                   glm::dot(d, gunRight),
                   glm::dot(d, m.up),
                   glm::dot(d, m.fwd));
    }
    const GunfxKind kind   = kindOf(wid);
    const Tune      tune   = tuneFor(slot >= 0 ? slot : slotOf(wid, nullptr));
    const Look      look   = shotLook(kind, wid, adBurst);
    const float     budget = rateScale(shooter) * za::clamp(vr_gunfx_intensity.value, 0.f, 3.f);
    c.sparkSize            = tune.sparkSize;
    c.smokeSize            = tune.smokeSize;
    if (kind == GunfxKind::None || budget <= 0.f || !particles::enabled())
    {
        report(wid, kind, shooter, budget, c);
        return c;
    }
    glm::vec3 right = glm::cross(m.fwd, m.up);
    if (glm::dot(right, right) < 1e-6f)
    {
        right = glm::vec3{0.f, 1.f, 0.f};
    }
    right                = glm::normalize(right);
    const glm::vec3 up   = glm::normalize(glm::cross(right, m.fwd));
    c.light              = placeLight(m.at);
    smokeLight           = c.light;
    const bool submerged = muzzleSubmerged(m.at);
    if (on(vr_gunfx_sparks))
    {
        for (int b = 0; b < look.barrels; b++)
        {
            const float side = look.barrels > 1 ? (b == 0 ? -1.4f : 1.4f) : 0.f;
            // (a few at least, however fast it fires: the super nailgun's too)
            const int n = look.sparks > 0 ? za::max(za::min(3, look.sparks), scaled(look.sparks, budget)) : 0;
            sparksAt(m.at + right * side, m, right, up, look, times(n, tune.sparkAmount), tune, c);
        }
        if (look.arcs > 0)
        {
            // (the energy guns' arcs: their sparks, the Spark Amount and Size settings and the weapon's own)
            const int n = times(scaled(look.arcs, budget), tune.sparkAmount);
            c.arcs += particles::gunArcs(m.at, m.fwd, n, tune.sparkSize) ? n : 0;
        }
    }
    if (submerged)
    {
        const int baseBubbles = (kind == GunfxKind::SuperShotgun || kind == GunfxKind::Rocket || kind == GunfxKind::Launcher)
                                    ? 12
                                : (kind == GunfxKind::Shotgun || kind == GunfxKind::Revolver || kind == GunfxKind::Flare) ? 8
                                : (kind == GunfxKind::Energy) ? 6
                                                              : 4;
        const float speed = kind == GunfxKind::Nail ? 75.f : 110.f;
        (void)particles::muzzleBubbles(m.at, m.fwd, scaled(baseBubbles, budget), speed, 0.45f);
        if (on(vr_gunfx_backblast) && look.backblast)
        {
            glm::vec3 rear, out;
            bool      onGun = false;
            exhaustOf(m, rear, out, onGun);
            if (muzzleSubmerged(rear))
            {
                (void)particles::muzzleBubbles(rear, out, scaled(10, budget), 100.f, 0.5f);
            }
        }
    }
    else
    {
        if (on(vr_gunfx_smoke) && look.smoke > 0)
        {
            smokeCone(m.at,
                      m.fwd,
                      right,
                      up,
                      m.drift,
                      times(scaled(look.smoke, budget), tune.smokeAmount),
                      look.smokeSize * tune.smokeSize,
                      look.smokeSpeed * tune.smokeSpeed,
                      look.smokeLife,
                      look.smokeAlpha * tune.smokeAlpha,
                      0.2f,
                      frontal,
                      c.smoke,
                      glm::vec3{1.f},
                      tune.smokeDirection);
            flashGlow(m, look, c);
            // The nail pistol's side vents: its heat out of them (your hand's go on a moment: handFrame).
            GunFrame f{};
            if (wid == WID_NAILPISTOL && vr_nailpistol_smoke.value > 0.f && gunFrame(m, f))
            {
                c.vent = ventSmoke(f, m.drift, scaled(6, budget * za::min(vr_nailpistol_smoke.value, 3.f)), 1.f);
            }
        }
        if (on(vr_gunfx_port) && look.port && !ports)
        {
            // A gun that throws no casings (the grunts'): its port's puff now, out of its right side behind the muzzle.
            const float length = m.gunLength > 0.f ? m.gunLength * 0.6f : 16.f;
            smokeCone(m.at - m.fwd * length + right * 1.f,
                      glm::normalize(right + up * 0.5f),
                      m.fwd,
                      up,
                      m.drift,
                      scaled(4, budget),
                      0.6f,
                      70.f,
                      0.45f,
                      0.45f,
                      0.35f,
                      rising,
                      c.port);
        }
        // (an AD rocket launcher too: its own burst has flames and sparks out of its exhaust, not this smoke)
        if (on(vr_gunfx_backblast) && look.backblast)
        {
            backblast(m, right, up, budget, shooter < 2, c);
        }
    }
    report(wid, kind, shooter, budget, c);
    return c;
}

// Barrel heat (archive/ROUND23.md, "Barrel heat settings"): 0 cold .. 1 full. A shot adds its share of Heat-Up Time's
// sustained fire (the gun's interval over it, at most kHeatShotMax: a slow gun takes a few shots), times the weapon's
// Barrel Heat (0: never); after a shot's interval and a half without one it cools linearly, full to cold over Cool-Down
// Time times the weapon's Barrel Cool-Down. Over kHeatGlowFrom it glows, over kHeatWispsFrom it smokes.
constexpr float kHeatShotMax   = 0.35f;
constexpr float kHeatGlowFrom  = 0.15f;
constexpr float kHeatWispsFrom = 0.3f;

[[nodiscard]] float heatShot(GunfxKind kind, int slot)
{
    const float interval = looks[static_cast<int>(kind)].interval;
    return za::min(interval / za::clamp(vr_gunfx_heat_time.value, 0.1f, 10.f), kHeatShotMax) *
           slotValue(slot, Key::GunfxHeat);
}

// `heat` after a frame of `dt` seconds ending `sinceShot` seconds after the gun's last shot.
[[nodiscard]] float heatCool(float heat, GunfxKind kind, int slot, float sinceShot, float dt)
{
    const float cooling = za::clamp(sinceShot - 1.5f * looks[static_cast<int>(kind)].interval, 0.f, dt);
    if (heat <= 0.f || cooling <= 0.f)
    {
        return heat;
    }
    const float time = za::clamp(vr_gunfx_cool_time.value, 0.1f, 20.f) * slotValue(slot, Key::GunfxCool);
    return time > 0.f ? za::max(0.f, heat - cooling / time) : 0.f;
}

// Another player's barrel cooled to now (syncfix5): the frames since it was last, as one (the cooling is linear).
void coolOther(OtherHeat& o)
{
    if (o.lastCool >= 0.0 && cl.time > o.lastCool && o.heat > 0.f)
    {
        o.heat = heatCool(o.heat,
                          o.kind,
                          o.slot,
                          static_cast<float>(cl.time - o.lastShot),
                          static_cast<float>(cl.time - o.lastCool));
    }
    o.lastCool = cl.time;
}

// The glow's strength at `heat` (0 none; Glow Strength at full heat).
[[nodiscard]] float heatGlow(float heat)
{
    return za::clamp(vr_gunfx_heat_glow.value, 0.f, 3.f) *
           za::clamp((heat - kHeatGlowFrom) / (1.f - kHeatGlowFrom), 0.f, 1.f);
}

// quench2 (his VR note 2026-12-04): a barrel dipped in water or slime (not lava) is quenched as a hot blade is (QC
// vr_hotblade.qc VR_HotBlade_HandTick): it cools full to cold in kQuenchSeconds, and if it was glowing (over
// kHeatGlowFrom) it hisses (vr/blade_quench.wav at vr_hotblade_sound), steams and buzzes the hand once as it goes in,
// all scaled by how hot it was; a shot with its muzzle under adds no heat. Only with Barrel Heat (vr_gunfx_heat) on.
constexpr float kQuenchSeconds = 0.25f;

// Whether the muzzle at `at` is in water or slime (a current is water; lava quenches nothing).
[[nodiscard]] bool muzzleWet(const glm::vec3& at)
{
    if (!on(vr_gunfx_heat))
    {
        return false;
    }
    const int c = worldtrace::liquidKind(worldtrace::clientLiquidContents(at));
    return c == CONTENTS_WATER || c == CONTENTS_SLIME;
}

// The quench of hand `hand`'s barrel at heat `heat` going under at `at`: its hiss, steam and buzz (the blade's: QC
// VR_HotBlade_HandTick), scaled by its glow's share; nothing for a barrel not glowing.
void quenchAt(const glm::vec3& at, int hand, int wid, float heat)
{
    if (heat <= kHeatGlowFrom)
    {
        return;
    }
    const float share = za::clamp((heat - kHeatGlowFrom) / (1.f - kHeatGlowFrom), 0.f, 1.f);
    const float scale = 0.4f + 0.6f * share;
    const float vol   = za::clamp(vr_hotblade_sound.value, 0.f, 1.f) * scale;
    if (vr_debug_gunfx.value)
    {
        Con_Printf("gunfx quench hand %d wid %d heat %.3f vol %.2f\n", hand, wid, heat, vol);
    }
    if (vol > 0.f)
    {
        if (sfx_t* sfx = S_PrecacheSound("vr/blade_quench.wav")) // (the server's precache: already loaded)
        {
            vec3_t org{at.x, at.y, at.z};
            S_StartSound(cl.viewentity, 0, sfx, org, vol, 1.f); // (any channel, ATTN_NORM)
        }
    }
    particles::spawn(at + glm::vec3{0.f, 0.f, 4.f},
                     glm::vec3{0.f, 0.f, 40.f},
                     particles::Preset::BigSmoke,
                     static_cast<int>(za::round(6.f * scale))); // steam
    particles::spawn(at + glm::vec3{0.f, 0.f, 2.f},
                     glm::vec3{0.f, 0.f, 20.f},
                     particles::Preset::Smoke,
                     static_cast<int>(za::round(4.f * scale)));
    haptics::pulse(hand, 0.25f, 0.35f * scale, 90.f);
}

// The barrel's heat (`dt` seconds since the last frame): it cools; a hot barrel smokes in thin wisps (not an energy
// gun: no smoke). Its glow is the metal's own, drawn with the gun (barrelGlow: vr_hotblade.cpp, the incandescent
// blades' glow on the barrel's part of the model, and its light).
// quench2 (his VR note 2026-12-04): a barrel in water or slime (`wet`) cools full to cold in kQuenchSeconds instead.
int heatEffects(HandState& h, const Muzzle& m, GunfxKind kind, int slot, int hand, int wid, float dt, bool wet, bool submerged)
{
    const bool wasHot = h.heat > 0.f;
    h.heat            = wet ? za::max(0.f, h.heat - dt / kQuenchSeconds)
                            : heatCool(h.heat, kind, slot, static_cast<float>(cl.time - h.lastShot), dt);
    if (wasHot && h.heat <= 0.f && vr_debug_gunfx.value)
    {
        Con_Printf("gunfx heat cold hand %d wid %d after %.3f s peak %.3f\n", hand, wid, cl.time - h.lastShot, h.peak);
    }
    if (h.heat <= 0.f || wet || submerged || !on(vr_gunfx_heat))
    {
        h.wisps = 0.f;
        return 0;
    }
    const float over = h.heat - kHeatWispsFrom;
    if (over <= 0.f || looks[static_cast<int>(kind)].smoke <= 0)
    {
        h.wisps = 0.f;
        return 0;
    }
    int made = 0;
    h.wisps += over * 36.f * dt * za::clamp(vr_gunfx_intensity.value, 0.f, 3.f);
    for (; h.wisps >= 1.f; h.wisps -= 1.f)
    {
        particles::GunParticle g;
        g.kind = particles::GunParticle::Smoke;
        g.org = m.at +
                glm::vec3{vrand::range(rng, -0.4f, 0.4f), vrand::range(rng, -0.4f, 0.4f), vrand::range(rng, 0.f, 0.6f)};
        g.vel = m.fwd * vrand::range(rng, 1.f, 3.f) + glm::vec3{0.f, 0.f, vrand::range(rng, 8.f, 14.f)};
        const float grey = vrand::range(rng, 0.42f, 0.52f);
        g.color          = glm::vec4{grey, grey, grey, 0.12f * za::min(over * 2.f + 0.4f, 1.f)};
        g.scale          = vrand::range(rng, 0.8f, 1.2f);
        g.grow           = vrand::range(rng, 4.f, 6.f);
        g.life           = vrand::range(rng, 0.9f, 1.4f);
        g.drag           = 1.5f;
        g.gravity        = -0.06f;
        made += particles::gunParticle(g) ? 1 : 0;
    }
    return made;
}

// Your gun's vents and exhaust smoking on after its shots, following it (`dt` seconds since the last frame): the nail
// pistol's vents (fading over h.vent: a quick string leaves them smoking longer), a rocket launcher's exhaust.
void afterSmoke(HandState& h, const Muzzle& m, int wid, float dt, bool submerged)
{
    h.vent    = za::max(0.f, h.vent - dt);
    h.exhaust = za::max(0.f, h.exhaust - dt);
    if (submerged || (h.vent <= 0.f && h.exhaust <= 0.f) || !on(vr_gunfx_smoke) || !particles::enabled())
    {
        h.ventOwed = 0.f;
        return;
    }
    const float intensity = za::clamp(vr_gunfx_intensity.value, 0.f, 3.f);
    if (h.vent > 0.f && wid == WID_NAILPISTOL)
    {
        h.ventOwed += 22.f * dt * za::min(h.vent * 2.f, 1.f) * intensity * za::clamp(vr_nailpistol_smoke.value, 0.f, 3.f);
        GunFrame f{};
        if (h.ventOwed >= 1.f && gunFrame(m, f))
        {
            const int n = static_cast<int>(h.ventOwed);
            h.ventOwed -= static_cast<float>(n);
            const int made = ventSmoke(f, m.drift, n, za::min(h.vent * 2.5f, 1.f));
            if (vr_debug_gunfx.value >= 2.f)
            {
                Con_Printf("gunfx after vent %d\n", made);
            }
        }
    }
    else if (h.exhaust > 0.f && on(vr_gunfx_backblast) && kindOf(wid) == GunfxKind::Rocket)
    {
        h.ventOwed += 18.f * dt * za::min(h.exhaust * 1.5f, 1.f) * intensity;
        if (h.ventOwed >= 1.f)
        {
            const int n = static_cast<int>(h.ventOwed);
            h.ventOwed -= static_cast<float>(n);
            glm::vec3 where, dir;
            bool      onGun = false;
            exhaustOf(m, where, dir, onGun);
            const int made = exhaustSmoke(where, dir, m.drift, n, za::min(h.exhaust * 1.5f, 1.f), false);
            // The vents facing you smoke on too (one puff in two, lighter).
            GunFrame          f{};
            const ModelVents* v = ventsOf(m, f);
            const int vents     = v ? rocketVentSmoke(f, *v, m.drift, (n + 1) / 2, za::min(h.exhaust * 1.2f, 0.8f)) : 0;
            if (vr_debug_gunfx.value >= 2.f)
            {
                Con_Printf("gunfx after exhaust %d vents %d at %.1f %.1f %.1f\n", made, vents, where.x, where.y, where.z);
            }
        }
    }
}

// The guns that leave smoke wisps off their barrels after firing (vr_muzzlewisps.hpp), by their weapon data
// (weapons.txt: fx_gfx_wisp_charge, fx_gfx_wisp_alpha, fx_gfx_wisp_barrels; 0 by default: none): a shot's share of full
// smoke (the shotguns' one shot fills them, a burst of the nailguns', 2 s of the thunderbolt's stream), the smoke's
// opacity at full and their barrels (the super nailgun's turn: one wisp out of their middle); an energy weapon's (the
// thunderbolt's, the enforcers' rifle's) a fainter blue-grey, the hot emitter's ozone (times its grey).
struct WispLook
{
    float     charge, alpha;
    int       barrels;
    glm::vec3 tint{1.f};
};
[[nodiscard]] WispLook wispLook(int wid, int slot)
{
    if (slot < 0)
    {
        return {0.f, 0.f, 0};
    }
    WispLook w{za::max(weapons::value(slot, Key::GunfxWispCharge), 0.f),
               za::max(weapons::value(slot, Key::GunfxWispAlpha), 0.f),
               za::clamp(static_cast<int>(weapons::value(slot, Key::GunfxWispBarrels)), 1, muzzlewisps::maxBarrels)};
    if (kindOf(wid) == GunfxKind::Energy)
    {
        w.tint = glm::vec3{0.82f, 0.9f, 1.f};
    }
    return w.charge > 0.f && w.alpha > 0.f ? w : WispLook{0.f, 0.f, 0};
}

// Where the barrels' bores end on the models with two (their own coordinates; Misc/quakevr/anchors.py's frame 0: the
// middle of each bore's front ring). Other two-barrelled guns: either side of the muzzle.
struct ModelBarrels
{
    const char* name;
    glm::vec3   at[muzzlewisps::maxBarrels];
};
constexpr ModelBarrels barrelEnds[] = {
    {"progs/v_shot2.mdl", {{28.5f, -1.53f, 6.39f}, {28.5f, 1.47f, 6.39f}}},
    {"progs/v_nail.mdl", {{20.21f, -3.67f, 3.84f}, {20.21f, 3.77f, 3.84f}}},
};

// A gun's barrels this frame (weapon `wid` of weapon settings `slot`, drawn at `m`), for their wisps.
[[nodiscard]] muzzlewisps::Gun wispGun(const Muzzle& m, int wid, int slot)
{
    const WispLook   look = wispLook(wid, slot);
    muzzlewisps::Gun g;
    g.fwd     = m.fwd;
    g.charge  = look.charge;
    g.alpha   = look.alpha * slotValue(slot, Key::GunfxWisps); // (its Weapon Offsets > Effects, Muzzle Wisp Opacity)
    g.charge  = g.alpha > 0.f ? look.charge : 0.f;             // (0: none at all)
    g.barrels = look.barrels;
    g.tint    = look.tint;
    g.at[0] = g.at[1] = m.at;
    if (look.barrels > 1)
    {
        GunFrame            f{};
        const qmodel_t*     model = gunModel(m);
        const ModelBarrels* e     = nullptr;
        if (model && gunFrame(m, f))
        {
            const char*     hash = ZA_STRCHR(model->name, '#');
            const za::SizeT len  = hash ? static_cast<za::SizeT>(hash - model->name) : ZA_STRLEN(model->name);
            for (const ModelBarrels& x : barrelEnds)
            {
                if (ZA_STRLEN(x.name) == len && ZA_STRNCMP(x.name, model->name, len) == 0)
                {
                    e = &x;
                }
            }
        }
        if (e)
        {
            // (The super shotgun broken open: its bores' ends turned down with its barrels, as drawn.)
            g.at[0] = at(f, view::ssgTurned(e->at[0], m.ssgOpen));
            g.at[1] = at(f, view::ssgTurned(e->at[1], m.ssgOpen));
        }
        else
        {
            const glm::vec3 right = glm::normalize(glm::cross(m.fwd, m.up) + glm::vec3{1e-6f});
            g.at[0]               = m.at - right * 1.4f;
            g.at[1]               = m.at + right * 1.4f;
        }
    }
    return g;
}

// Base smoke belongs to the legacy particle preset too. Keep it independent of the optional
// gun effects, but use the same moving muzzle and active barrels.
void muzzlePuffs(Puffs puffs, const Muzzle& m, int wid, int slot, int shooter)
{
    if (!puffs.count)
    {
        return;
    }
    const auto emitSmoke = [&](glm::vec3 at, int count, za::U32 seed)
    {
        if (vr_debug_impacts.value != 0.f)
        {
            Con_Printf("impfx smoke %d who %d wid %d seed %08x (%.1f %.1f %.1f)\n", count, shooter, wid, seed, at.x, at.y, at.z);
        }
        particles::burst(at, glm::vec3{0.f}, particles::Preset::GunSmoke, count, seed);
    };
    if (puffs.count == protocol::bothBarrels)
    {
        const auto barrels = wispGun(m, wid, slot);
        emitSmoke(barrels.at[0], 1, puffs.seed);
        emitSmoke(barrels.at[1], 1, hashU32(puffs.seed + 1u));
        return;
    }
    glm::vec3 at = m.at;
    if (kindOf(wid) == GunfxKind::Nail)
    {
        firingBarrel(m, at);
    }
    emitSmoke(at, puffs.count, puffs.seed);
}

// Gun `w` (drawn with weapon settings `slot`): its muzzle as drawn, the way it points and its up. False: not placed.
[[nodiscard]] bool muzzleOf(const view::ViewEntity& w, int slot, Muzzle& m)
{
    m.at = view::anchorPosition(w,
                                weapons::anchor(slot, Key::MuzzleAnchor),
                                weapons::vec(slot, Key::MuzzleOffsetX, Key::MuzzleOffsetY, Key::MuzzleOffsetZ));
    const glm::vec3 o  = view::modelPoint(w, glm::vec3{0.f});
    const glm::vec3 ax = view::modelPoint(w, glm::vec3{1.f, 0.f, 0.f}) - o;
    const glm::vec3 az = view::modelPoint(w, glm::vec3{0.f, 0.f, 1.f}) - o;
    if (glm::length(ax) < 1e-5f || glm::length(az) < 1e-5f)
    {
        return false;
    }
    m.fwd  = glm::normalize(ax);
    m.up   = glm::normalize(az);
    m.view = &w;
    return true;
}

// The super shotgun in `hand` broken open (its barrels turned down `deg` about the hinge: vr_view.cpp, flat-screen
// play's break and VR's alike): its muzzle, the way it points and its up turned with the barrels, so the smoke and the
// heat stay at their ends (his words 2026-11-11: the wisps came out "at the wrong spot").
void openBarrels(Muzzle& m, float deg, int hand)
{
    GunFrame f{};
    if (deg <= 0.f || !gunFrame(m, f))
    {
        return;
    }
    const glm::mat3 basis{f.x, f.y, f.z};
    if (za::abs(glm::determinant(basis)) < 1e-9f)
    {
        return;
    }
    const glm::mat3 inv    = glm::inverse(basis);
    const glm::vec3 closed = m.at;
    m.at                   = at(f, view::ssgTurned(inv * (m.at - f.o), deg));
    m.fwd                  = glm::normalize(basis * view::ssgTurned(inv * m.fwd, deg, false));
    m.up                   = glm::normalize(basis * view::ssgTurned(inv * m.up, deg, false));
    m.ssgOpen              = deg;
    if (vr_debug_gunfx.value >= 2) // (each frame)
    {
        // (Against the barrels' own part as drawn open: a bore's end, both ways; and how far the muzzle moved.)
        const glm::vec3 bore = barrelEnds[0].at[0];
        glm::vec3       drawn;
        const float     off = view::ssgBarrelsDrawn(hand, bore, drawn)
                                  ? glm::distance(drawn, at(f, view::ssgTurned(bore, deg)))
                                  : -1.f;
        Con_Printf("gunfx ssg open hand %d %.1f deg: muzzle moved %.2f with the barrels, a bore's end %.3f off the drawn barrels'\n",
                   hand,
                   deg,
                   glm::distance(closed, m.at),
                   off);
    }
}

constexpr double kLooseSearch = 0.5;   // seconds a loose gun is looked for
constexpr float  kLooseReach  = 160.f; // units from its muzzle's last place it may be found (a throw's first frames)

// The prop `num` drawn as weapon settings `slot`'s gun, in `out`; false if it is not.
[[nodiscard]] bool propOf(int num, int slot, view::ViewEntity& out)
{
    if (num <= 0 || num >= cl.num_entities || num == cl.viewentity)
    {
        return false;
    }
    const entity_t& e = cl_entities[num];
    if (!e.model || e.model->type != mod_alias || weapons::slotForModel(e.model) != slot)
    {
        return false;
    }
    out           = view::ViewEntity{};
    out.ent       = e;
    out.visible   = true;
    out.netEntity = num; // (its networked scale and offset: view::propGun's)
    return true;
}

[[nodiscard]] const view::ViewEntity* holsteredOf(int index, int slot)
{
    const view::ViewEntity* ve = view::holsterGun(index);
    return ve && weapons::slotForModel(ve->ent.model) == slot ? ve : nullptr;
}

// Loose gun `l` as it is now (found first if not yet), or null.
[[nodiscard]] const view::ViewEntity* findLoose(LooseGun& l)
{
    if (l.ent > 0)
    {
        return propOf(l.ent, l.slot, l.prop) ? &l.prop : nullptr;
    }
    if (l.holster >= 0)
    {
        return holsteredOf(l.holster, l.slot);
    }
    if (cl.time - l.since > kLooseSearch)
    {
        return nullptr;
    }
    float            best = kLooseReach * kLooseReach;
    view::ViewEntity ve;
    for (const int i : entlists::here(ENTLIST_MODEL))
    {
        if (!propOf(i, l.slot, ve))
        {
            continue;
        }
        const glm::vec3 o{ve.ent.origin[0], ve.ent.origin[1], ve.ent.origin[2]};
        if (const float d = glm::dot(o - l.last, o - l.last); d < best)
        {
            best   = d;
            l.ent  = i;
            l.prop = ve;
        }
    }
    for (int i = 0; i < body::HolsterCount; i++)
    {
        if (const view::ViewEntity* h = holsteredOf(i, l.slot))
        {
            const glm::vec3 o{h->ent.origin[0], h->ent.origin[1], h->ent.origin[2]};
            if (const float d = glm::dot(o - l.last, o - l.last); d < best)
            {
                best      = d;
                l.ent     = 0;
                l.holster = i;
            }
        }
    }
    if (vr_debug_gunfx.value != 0.f && (l.ent > 0 || l.holster >= 0))
    {
        Con_Printf("gunfx wisps found %s %d after %.2f s %.1f units off\n",
                   l.ent > 0 ? "prop" : "holster",
                   l.ent > 0 ? l.ent : l.holster,
                   cl.time - l.since,
                   za::sqrt(best));
    }
    return l.ent > 0 ? &l.prop : l.holster >= 0 ? holsteredOf(l.holster, l.slot) : nullptr;
}

// Once a frame: `ctx`'s player's loose guns' wisps where the guns are now.
void looseFrames(const SeatCtx& ctx)
{
    for (int i = 0; i < muzzlewisps::maxLoose; i++)
    {
        LooseGun& l = fxOf(ctx.mutableSeat()).loose[i];
        if (l.slot < 0)
        {
            continue;
        }
        if (!muzzlewisps::looseSmoking(ctx, i))
        {
            l = LooseGun{}; // (spent: what it let go fades on)
            continue;
        }
        const view::ViewEntity* ve = findLoose(l);
        Muzzle                  m;
        if (!ve || !muzzleOf(*ve, l.slot, m))
        {
            continue; // (not found yet, or not drawn now: picked up, gone; its smoke stops, what it let go fades)
        }
        l.last = m.at;
        muzzlewisps::looseFrame(ctx, i, wispGun(m, l.wid, l.slot));
        if (vr_debug_gunfx.value >= 2.f)
        {
            Con_Printf("gunfx wisps loose %d at %.1f %.1f %.1f on %.1f %.1f %.1f\n",
                       i,
                       m.at.x,
                       m.at.y,
                       m.at.z,
                       ve->ent.origin[0],
                       ve->ent.origin[1],
                       ve->ent.origin[2]); // (the muzzle, the gun's origin)
        }
    }
}

// vr_gunfx_test <wid> [count]: that weapon's shot effects `count` times (1), 48 units ahead of the view, pointing away.
void gunfxTest_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("vr_gunfx_test <weapon id> [count]: its shots' particles 48 units ahead\n");
        return;
    }
    const int wid   = atoi(Cmd_Argv(1));
    const int count = Cmd_Argc() > 2 ? za::clamp(atoi(Cmd_Argv(2)), 1, 64) : 1;
    vec3_t    f, r, u;
    AngleVectors(r_refdef.viewangles, f, r, u); // (the view drawn: the head's)
    Muzzle m;
    m.fwd = glm::vec3{f[0], f[1], f[2]};
    m.up  = glm::vec3{u[0], u[1], u[2]};
    m.at  = glm::vec3{r_refdef.vieworg[0], r_refdef.vieworg[1], r_refdef.vieworg[2]} + m.fwd * 48.f - m.up * 8.f;
    for (int i = 0; i < count; i++)
    {
        (void)emit(wid, m, 2 + 4096, false, false, -1);
    }
    Con_Printf("vr_gunfx_test: weapon %d (%s) x%d at %.1f %.1f %.1f\n",
               wid,
               kindNames[static_cast<int>(kindOf(wid))],
               count,
               m.at.x,
               m.at.y,
               m.at.z);
}

} // namespace

int firingBarrelOf(const view::ViewEntity& w, glm::vec3& at)
{
    Muzzle m;
    m.view = &w;
    return firingBarrel(m, at);
}

int weaponIdOf(const qmodel_t* model)
{
    if (!model)
    {
        return -1;
    }
    if (const int v = adguns::variantOf(model->name); v >= 0)
    {
        return v == adguns::EliminatorLegacy ? WID_ADCENTURION : WID_ADROCKET + v;
    }
    const char*     hash = ZA_STRCHR(model->name, '#');
    const za::SizeT len  = hash ? static_cast<za::SizeT>(hash - model->name) : ZA_STRLEN(model->name);
    for (const ModelId& id : modelIds)
    {
        if (ZA_STRLEN(id.name) == len && ZA_STRNCMP(id.name, model->name, len) == 0)
        {
            return id.wid;
        }
    }
    return -1;
}

void shot(int wid, const Muzzle& m, int shooter, bool adBurst, bool ports, int slot)
{
    if (!on(vr_gunfx))
    {
        return;
    }
    QVR_PROFILE("gunfx");
    (void)emit(wid, m, shooter, adBurst, ports, slot);
}

bool drawnMuzzle(const view::ViewEntity& w, int slot, Muzzle& m)
{
    return slot >= 0 && w.ent.model && muzzleOf(w, slot, m);
}

void playerFired(int hand, Puffs smoke)
{
    if (hand >= 0 && hand < 2)
    {
        HandState& h = fxHands().hands[hand];
        h.due        = true;
        h.puffs      = smoke;
    }
}

BarrelHeat otherBarrelHeat(int ent, int hand, int slot)
{
    BarrelHeat b;
    if (ent <= 0 || ent > MAX_SCOREBOARD || hand < 0 || hand >= 2 || slot < 0 || !on(vr_gunfx) || !on(vr_gunfx_heat) ||
        !on(vr_gunfx_enemies))
    {
        return b;
    }
    if (const int s = seat::seatOfPlayer(ent); s >= 0)
    {
        seat::withLocalSeat(s,
                            [&](const SeatCtx& his)
        {
            const HandState& h = fxOf(his.mutableSeat()).hands[hand];
            b.heat             = h.slot == slot ? h.heat : 0.f;
        });
    }
    else
    {
        OtherHeat& o = otherHeats[ent][hand];
        coolOther(o);
        b.heat = o.slot == slot ? o.heat : 0.f;
    }
    if (b.heat <= 0.f)
    {
        b.heat = 0.f;
        return b;
    }
    b.share = za::clamp((b.heat - kHeatGlowFrom) / (1.f - kHeatGlowFrom), 0.f, 1.f);
    b.glow  = heatGlow(b.heat);
    b.color = glm::mix(glm::vec3{0.8f, 0.12f, 0.03f}, glm::vec3{1.f, 0.42f, 0.1f}, b.share); // (as yours: barrelHeat)
    return b;
}

// drillfx: a grinding bit cools from this long after its last grind (a frame's grind keeps it from cooling meanwhile).
constexpr double kFrictionGrace = 0.1;

void frictionHeat(int hand, int slot, float add)
{
    if (hand < 0 || hand >= 2 || slot < 0 || add <= 0.f)
    {
        return;
    }
    HandState& h = fxHands().hands[hand];
    if (h.slot != slot)
    {
        return; // (handFrame has not met this weapon in the hand yet: the next frame)
    }
    h.heat     = za::min(h.heat + add, 1.f);
    h.peak     = h.heat;
    h.lastShot = cl.time + kFrictionGrace; // (cools only once it stops grinding)
}

void otherFrictionHeat(int ent, int hand, int slot, float add)
{
    if (ent <= 0 || ent > MAX_SCOREBOARD || hand < 0 || hand >= 2 || slot < 0 || add <= 0.f)
    {
        return;
    }
    OtherHeat& o = otherHeats[ent][hand];
    coolOther(o);
    if (o.slot != slot)
    {
        o      = OtherHeat{};
        o.slot = slot;
    }
    o.kind     = GunfxKind::None;
    o.heat     = za::min(o.heat + add, 1.f);
    o.lastShot = cl.time + kFrictionGrace;
    o.lastCool = cl.time;
}

BarrelHeat barrelHeat(int hand, int slot)
{
    BarrelHeat b;
    if (hand < 0 || hand >= 2 || slot < 0 || fxHands().hands[hand].slot != slot || !on(vr_gunfx) || !on(vr_gunfx_heat))
    {
        return b;
    }
    b.heat  = fxHands().hands[hand].heat;
    b.share = za::clamp((b.heat - kHeatGlowFrom) / (1.f - kHeatGlowFrom), 0.f, 1.f);
    b.glow  = heatGlow(b.heat);
    b.color = glm::mix(glm::vec3{0.8f, 0.12f, 0.03f}, glm::vec3{1.f, 0.42f, 0.1f}, b.share); // dull red to orange
    // Dwell's Crystal Lance (dwellweap): no metal barrel, its crystal head charged by the shot: a violet glow fading
    // out (its slot's Barrel Heat and Glow Length, weapons.txt slot 55).
    const qmodel_t* m = weapons::heldModel(hand);
    if (m && (ZA_STRSTR(m->name, "dw_lance") || ZA_STRSTR(m->name, "dw_rail")))
    {
        b.color = glm::mix(glm::vec3{0.55f, 0.25f, 1.f}, glm::vec3{0.85f, 0.6f, 1.f}, b.share);
    }
    return b;
}

void handFrame(const SeatCtx& ctx, int hand, const view::ViewEntity& w, int slot)
{
    GunFxSeat&  fx = fxOf(ctx.mutableSeat());
    HandState&  h  = fx.hands[hand];
    const float dt = h.lastFrame >= 0.0 ? za::clamp(static_cast<float>(cl.time - h.lastFrame), 0.f, 0.1f) : 0.f;
    h.lastFrame    = cl.time;
    if (slot != h.slot)
    {
        // The gun left the hand (thrown, dropped, holstered, another drawn) still smoking: its wisps go with it.
        if (h.slot >= 0 && h.wid >= 0)
        {
            if (const int k = muzzlewisps::release(ctx, hand); k >= 0)
            {
                LooseGun& l = fx.loose[k];
                l           = LooseGun{};
                l.slot      = h.slot;
                l.wid       = h.wid;
                l.since     = cl.time;
                l.last      = h.muzzle;
            }
        }
        h.wid     = -1;
        h.heat    = 0.f; // (another weapon, or none)
        h.wisps   = 0.f;
        h.vent    = 0.f;
        h.exhaust = 0.f;
        h.wet     = false;
        h.slot    = slot;
    }
    const bool  due   = h.due;
    const Puffs puffs = h.puffs;
    h.due             = false;
    h.puffs           = {};
    if (slot < 0 || !w.visible || !w.ent.model ||
        (!due && h.heat <= 0.f && h.vent <= 0.f && h.exhaust <= 0.f && !muzzlewisps::smoking(ctx, hand)))
    {
        return;
    }
    const int       wid  = weaponIdOf(w.ent.model);
    const GunfxKind kind = kindOf(wid);
    if (kind == GunfxKind::None)
    {
        // (drillfx: the drill's bit heats by grinding, frictionHeat, and cools from its last grind; nothing else of
        // these heats)
        h.heat = heatCool(h.heat, kind, slot, static_cast<float>(cl.time - h.lastShot), dt);
        if (due)
        {
            shot(wid, Muzzle{}, hand, false, true); // (nothing made: vr_debug_gunfx says so)
        }
        return;
    }
    Muzzle m;
    if (!muzzleOf(w, slot, m))
    {
        return;
    }
    m.drift     = glm::vec3{cl.velocity[0], cl.velocity[1], cl.velocity[2]};
    m.gunLength = 1.1f * units::metresToUnits();
    if (wid == WID_SUPER_SHOTGUN)
    {
        openBarrels(m, view::ssgOpenAngle(hand), hand);
    }
    m.nailFrame = puffs.nailFrame;
    muzzlePuffs(puffs, m, wid, slot, hand);
    h.wid    = wid;
    h.muzzle = m.at;
    // quench2: the muzzle going under quenches a glowing barrel once (its heat then falls to cold: heatEffects).
    const bool wet       = muzzleWet(m.at);
    const bool submerged = muzzleSubmerged(m.at);
    if (vr_debug_gunfx.value >= 2.f)
    {
        Con_Printf("gunfx muzzle hand %d wid %d at %.0f %.0f %.0f wet %d\n", hand, wid, m.at.x, m.at.y, m.at.z, wet);
    }
    if (wet && !h.wet && on(vr_gunfx))
    {
        quenchAt(m.at, hand, wid, h.heat);
    }
    h.wet = wet;
    if (due && on(vr_gunfx))
    {
        // Our AD gun's own burst (vr_weaponfx.cpp adGunBurst) also makes hot trails at the muzzle.
        const int  variant = adguns::variantOf(w.ent.model->name);
        const bool adBurst = variant >= 0 && adguns::fireFeel(variant).burst != adguns::FireFeel::None;
        // The shotgun, the super shotgun and the Widowmaker throw their casings out of their ports (vr_shells.cpp).
        const bool ports = wid == WID_SHOTGUN || wid == WID_SUPER_SHOTGUN;
        shot(wid, m, hand, adBurst, ports, slot);
        if (!wet) // (quench2: a shot under water heats nothing)
        {
            h.heat = za::min(h.heat + heatShot(kind, slot), 1.f);
        }
        h.peak     = h.heat;
        h.lastShot = cl.time;
        if (vr_debug_gunfx.value)
        {
            Con_Printf("gunfx heat hand %d wid %d heat %.3f glow %.3f\n", hand, wid, h.heat, heatGlow(h.heat));
        }
        if (wid == WID_NAILPISTOL)
        {
            h.vent = za::min(h.vent + 0.45f, 1.5f); // (a string of shots: its vents smoke on longer)
        }
        if (kind == GunfxKind::Rocket)
        {
            h.exhaust = 0.9f;
        }
    }
    if (on(vr_gunfx))
    {
        const muzzlewisps::Gun gun = wispGun(m, wid, slot);
        (void)heatEffects(h, m, kind, slot, hand, wid, dt, wet, submerged);
        afterSmoke(h, m, wid, dt, submerged);
        muzzlewisps::handFrame(ctx, hand, gun, due);
    }
}

namespace
{
// mpsync (his item 4): the other players' guns' wisps, once a frame: each gun that fired lately (otherHeats: his shots,
// QVR_SVC_FIRED) where his copy draws it now, its smoke charged by his shots as yours by yours. (A player beside you in
// splitscreen has his own guns' wisps, in every view.)
void othersFrame()
{
    if (!on(vr_gunfx_enemies))
    {
        return;
    }
    for (int ent = 1; ent <= MAX_SCOREBOARD; ent++)
    {
        for (int hand = 0; hand < 2; hand++)
        {
            OtherHeat& o = otherHeats[ent][hand];
            if (o.slot < 0 || (!o.wispDue && !muzzlewisps::otherSmoking(ent, hand)) || seat::seatOfPlayer(ent) >= 0)
            {
                continue;
            }
            const view::ViewEntity* w = mpavatar::drawnWeapon(ent, hand);
            Muzzle                  m;
            if (!w || !w->visible || !w->ent.model || weapons::slotForModel(w->ent.model) != o.slot ||
                !muzzleOf(*w, o.slot, m))
            {
                continue; // (not drawn now: what it let go fades on)
            }
            muzzlewisps::otherFrame(ent, hand, wispGun(m, weaponIdOf(w->ent.model), o.slot), o.wispDue);
            o.wispDue = false;
        }
    }
}
} // namespace

void looseFrame(const SeatCtx& ctx, const WorldStep* world)
{
    if (!on(vr_gunfx))
    {
        return;
    }
    looseFrames(ctx);
    if (world)
    {
        othersFrame();
    }
}

void enemyFired(int ent, const qmodel_t* model, int wid, const Muzzle& m)
{
    if (!on(vr_gunfx_enemies))
    {
        return;
    }
    const int id = model ? weaponIdOf(model) : wid;
    shot(id, m, 2 + ent, false, false, slotOf(id, model));
}

void otherFired(int ent, const view::ViewEntity& w, int slot, int hand, bool repeat, Puffs smoke)
{
    if ((!on(vr_gunfx_enemies) && !smoke.count) || !w.visible || !w.ent.model)
    {
        return;
    }
    if (seat::seatOfPlayer(ent) >= 0)
    {
        return; // (splitscreen: his own seat makes them at his own gun, for every view: handFrame)
    }
    const int wid = weaponIdOf(w.ent.model);
    Muzzle    m;
    if (kindOf(wid) == GunfxKind::None || !muzzleOf(w, slot, m))
    {
        return;
    }
    m.nailFrame = smoke.nailFrame;
    if (!repeat)
    {
        muzzlePuffs(smoke, m, wid, slot, 2 + ent);
    }
    if (!on(vr_gunfx_enemies))
    {
        return;
    }
    if (ent > 0 && ent <= MAX_SCOREBOARD && hand >= 0 && hand < 2)
    {
        OtherHeat& o = otherHeats[ent][hand];
        coolOther(o);
        // (splitscreen: another seat's client may have read this very shot, now)
        const bool fed = repeat && o.lastShot == o.lastCool;
        if (o.slot != slot)
        {
            o      = OtherHeat{};
            o.slot = slot;
        }
        o.kind = kindOf(wid);
        if (!fed && !muzzleWet(m.at)) // (quench2: as yours, a shot under water heats nothing)
        {
            o.heat = za::min(o.heat + heatShot(o.kind, slot), 1.f);
        }
        o.lastShot = o.lastCool = cl.time;
        o.wispDue               = true; // (mpsync: his wisps, othersFrame)
    }
    m.gunLength      = 1.1f * units::metresToUnits();
    const bool ports = wid == WID_SHOTGUN || wid == WID_SUPER_SHOTGUN; // (their casings' own puffs: vr_shells.cpp)
    shot(wid, m, 2 + ent, false, ports, slot);
}

void portSmoke(const glm::vec3& at, const glm::vec3& dir, bool hot)
{
    if (!on(vr_gunfx) || !on(vr_gunfx_port) || !particles::enabled() || muzzleSubmerged(at))
    {
        return;
    }
    const float budget = za::clamp(vr_gunfx_intensity.value, 0.f, 3.f) * (hot ? 1.6f : 1.f);
    glm::vec3   right  = glm::cross(dir, glm::vec3{0.f, 0.f, 1.f});
    right              = glm::dot(right, right) < 1e-6f ? glm::vec3{0.f, 1.f, 0.f} : glm::normalize(right);
    const glm::vec3 up = glm::normalize(glm::cross(right, dir));
    int             n  = 0;
    smokeLight         = placeLight(at);
    smokeCone(at, dir, right, up, glm::vec3{0.f}, scaled(5, budget), 0.6f, 70.f, 0.45f, 0.45f, 0.35f, rising, n);
    if (vr_debug_gunfx.value)
    {
        Con_Printf("gunfx port at %.1f %.1f %.1f smoke %d%s\n", at.x, at.y, at.z, n, hot ? " (hot)" : "");
    }
}

void boltSmoke(float& amount, float& size)
{
    const Tune t = tuneFor(slotOf(WID_LIGHTNING, nullptr));
    amount       = t.smokeAmount;
    size         = t.smokeSize;
}

float shellTrail()
{
    return on(vr_gunfx) ? za::max(vr_gunfx_shell_trail.value, 0.f) : 1.f;
}


// Reset just the signing-on view. The shared effect pools survive a pad joining.
static mem::Reset gunfxViewReset{"gunfx view",
                                 mem::ResetEvent::ClientState,
                                 mem::ResetPhase::State,
                                 [](const SeatCtx& ctx) { forget(ctx.mutableSeat()); }}; // seat-shared: registration

void clear()
{
    for (Shooter& s : shooters)
    {
        s = Shooter{};
    }
    for (int i = 0; i < seat::maxSeats; i++) // (every seat's: split19)
    {
        forget(seat::at(i));
    }
    for (auto& player : otherHeats)
    {
        for (OtherHeat& o : player)
        {
            o = OtherHeat{};
        }
    }
    impacts::clear();
    muzzlewisps::clear();
}

// vr_watergunfx_check <dry_x> <dry_y> <dry_z> <wet_x> <wet_y> <wet_z>: deterministic check of underwater weapon
// smoke suppression and bubble trail emission.
void watergunfxCheck_f()
{
    constexpr const char* kName = "vr_watergunfx_check";
    if (!cl.worldmodel || Cmd_Argc() < 7)
    {
        Con_Printf("%s: usage: %s <dry_x> <dry_y> <dry_z> <wet_x> <wet_y> <wet_z>\n", kName, kName);
        testkit::verdict(kName, 0, 1);
        return;
    }
    const glm::vec3 dryPos{static_cast<float>(atof(Cmd_Argv(1))),
                           static_cast<float>(atof(Cmd_Argv(2))),
                           static_cast<float>(atof(Cmd_Argv(3)))};
    const glm::vec3 wetPos{static_cast<float>(atof(Cmd_Argv(4))),
                           static_cast<float>(atof(Cmd_Argv(5))),
                           static_cast<float>(atof(Cmd_Argv(6)))};
    testkit::Tally  tally;
    tally.check(!muzzleSubmerged(dryPos), kName, "dry probe is in air");
    tally.check(muzzleSubmerged(wetPos), kName, "wet probe is in liquid");

    int dryWisps = 0, wetWisps = 0;
    muzzlewisps::probeUnderwater(dryPos, wetPos, dryWisps, wetWisps);
    tally.check(dryWisps > 0, kName, "overheated muzzle wisps emit in air");
    tally.check(wetWisps == 0, kName, "overheated muzzle wisps emit 0 underwater");

    HandState dryState, wetState;
    dryState.heat = wetState.heat = 0.9f;
    dryState.lastShot = wetState.lastShot = cl.time;
    Muzzle dryM, wetM;
    dryM.at        = dryPos;
    wetM.at        = wetPos;
    const int dryH = heatEffects(dryState, dryM, GunfxKind::Shotgun, -1, 0, WID_SHOTGUN, 0.1f, false, false);
    const int wetH = heatEffects(wetState, wetM, GunfxKind::Shotgun, -1, 0, WID_SHOTGUN, 0.1f, true, true);
    tally.check(dryH > 0, kName, "overheated barrel heat smoke emits in air");
    tally.check(wetH == 0, kName, "overheated barrel heat smoke emits 0 underwater");

    const Counts wetShot = emit(WID_SHOTGUN, wetM, 2 + 4097, false, false, -1);
    tally.check(wetShot.smoke == 0, kName, "submerged weapon shot emits 0 dry muzzle smoke");

    const int dryMuzBub = particles::muzzleBubbles(dryPos, glm::vec3{1.f, 0.f, 0.f}, 8);
    const int wetMuzBub = particles::muzzleBubbles(wetPos, glm::vec3{1.f, 0.f, 0.f}, 8);
    tally.check(dryMuzBub == 0, kName, "muzzle bubbles emit 0 in air");
    tally.check(wetMuzBub > 0, kName, "muzzle bubbles emit >0 underwater");

    const int dryHit = particles::hitscanBubbleTrail(dryPos, dryPos + glm::vec3{96.f, 0.f, 0.f}, false);
    const int wetHit = particles::hitscanBubbleTrail(wetPos, wetPos + glm::vec3{96.f, 0.f, 0.f}, false);
    const int wetPll = particles::hitscanBubbleTrail(wetPos, wetPos + glm::vec3{256.f, 0.f, 0.f}, true);
    tally.check(dryHit == 0, kName, "air hitscan shot emits 0 underwater bubbles");
    tally.check(wetHit > 0, kName, "underwater hitscan shot emits bubbles");
    tally.check(wetPll > 0 && wetPll <= 14, kName, "underwater multi-pellet bubble count is bounded");

    const int dryProj = particles::projectileBubbleTrail(dryPos, dryPos + glm::vec3{48.f, 0.f, 0.f}, 3.f, 0.8f, 1.5f);
    const int wetProj = particles::projectileBubbleTrail(wetPos, wetPos + glm::vec3{48.f, 0.f, 0.f}, 3.f, 0.8f, 1.5f);
    tally.check(dryProj == 0, kName, "air projectile trail emits 0 underwater bubbles");
    tally.check(wetProj > 0, kName, "underwater projectile trail emits bubbles");

    // One particle a call, vr_particle_mult at 1 and at 0.6 (the Standalone presets'): every call, 60% of them
    const float mult    = vr_particle_mult.value;
    const auto  singles = [&](float at)
    {
        Cvar_SetValueQuick(&vr_particle_mult, at);
        int n = 0;
        for (int i = 0; i < 400; i++)
        {
            n += particles::muzzleBubbles(wetPos, glm::vec3{1.f, 0.f, 0.f}, 1);
        }
        return n;
    };
    const int whole = singles(1.f), part = singles(0.6f);
    Cvar_SetValueQuick(&vr_particle_mult, mult);
    Con_Printf("%s: 400 single particles: %d at multiplier 1, %d at 0.6\n", kName, whole, part);
    tally.check(whole == 400, kName, "single particles all made at multiplier 1");
    tally.check(part > 190 && part < 290, kName, "single particles made by chance at multiplier 0.6");

    Con_Printf("%s: wisps dry=%d wet=%d | heatSmoke dry=%d wet=%d | wetShotSmoke=%d | muzzleBub dry=%d wet=%d | hitBub dry=%d wet=%d pellet=%d | projBub dry=%d wet=%d\n",
               kName,
               dryWisps,
               wetWisps,
               dryH,
               wetH,
               wetShot.smoke,
               dryMuzBub,
               wetMuzBub,
               dryHit,
               wetHit,
               wetPll,
               dryProj,
               wetProj);
    tally.verdict(kName);
}

void registerCommands()
{
    Cmd_AddCommand("vr_gunfx_test", gunfxTest_f);
    Cmd_AddCommand("vr_watergunfx_check", watergunfxCheck_f);
    impacts::registerCommands();
}

} // namespace qvr::gunfx
