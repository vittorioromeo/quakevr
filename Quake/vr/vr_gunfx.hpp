// vr_gunfx.hpp -- gunfire particles (docs/vr-port/archive/ROUND23.md, "Punchier gunfire"): per shot, by the weapon's id
// (vr_weapon_ids.h), one path for your guns, the armed grunts' held weapons and the grunts' and enforcers' own guns:
// - a cone of sparks out of the muzzle (each barrel of the super shotgun's; few for the launchers, small for the
//   nailguns; lasers and AD enemy plasma rifles add streaks to their electric effects);
// - a fast-dissipating cone of smoke out of the muzzle, bigger than the QC's gun smoke puff, drifting with the shooter,
//   the flash's warm glow in it for a moment (the smoke drawn emissive grey: lit by the flash); never the energy guns';
// - a smaller quick puff out of a shotgun's ejection port: as each casing leaves it (vr_shells.cpp: the shotgun's pump,
//   the super shotgun's open breech, the Widowmaker's slot), at the shot for the guns that throw none (the grunts');
//   it fades in with the flash, billows forward and swirls (a turbulent flow: particles::GunParticle::turb);
// - the nail pistol's side vents: light smoke out of exactly its six slots, out and up, as heat leaving it;
// - the rocket launchers' backblast: a swirling cone out of the exhaust (the model's back end), the exhaust smoking a
//   moment after, light smoke out of the vents facing you (v_rock2.mdl's head), and dust off the floor under it; AD's
//   rocket soldier's tube too (QC ad_army_fire_rocket: weaponfired QVR_FIRED_ROCKET);
// - barrel heat: sustained fire (every gun; Heat-Up Time, Cool-Down Time, Heat Glow Strength, each weapon's Barrel Heat
//   and Barrel Cool-Down) leaves the barrel's metal glowing red-hot towards the muzzle (barrelGlow: vr_hotblade.cpp
//   draws it, with its light) and smoking in thin wisps until it cools;
// - your guns' barrels trailing thin smoke wisps for a few seconds after you stop firing (vr_muzzlewisps.hpp);
// - every spent casing's smoke trail stronger (vr_gunfx_shell_trail, vr_shells.cpp).
// Per-shot budgets shrink at high fire rates (each shooter's time since its last shot); nothing allocated (the
// particles' pool). Settings: Weapons > Weapon Effects > Gunfire Particles (vr_gunfx_*). Tests: vr_debug_gunfx 1 prints
// each shot's particles ("gunfx shot ..."); Misc/quakevr/gunfx_test.py fires every weapon class (yours and the armed
// grunts') and checks them against the table; vr_gunfx_test <wid> [count] fires that weapon's effects ahead of you.
// Not affected: the flamethrowers, the crossbow, melee, the grapple, the toolgun, Mjolnir, the monsters' own attacks.

#pragma once

#include <glm/vec3.hpp>
#include "q_defs.h"
#include "render.h"
#include "gl_model.h"
#include "vr_view.hpp"
#include "Zancle/Base/IntTypes.hpp"

struct qmodel_s;

namespace qvr
{
class SeatCtx;
class WorldStep;
} // namespace qvr

namespace qvr::gunfx
{

// A gun's muzzle as drawn: where, the way it points and its up (unit vectors), the shooter's motion (units a second)
// and the gun's length (units; 0 unknown).
struct Muzzle
{
    glm::vec3 at{0.f};
    glm::vec3 fwd{1.f, 0.f, 0.f};
    glm::vec3 up{0.f, 0.f, 1.f};
    glm::vec3 drift{0.f};
    float     gunLength{0.f};
    int       nailFrame{}; // an event can precede the firing pose in the next snapshot
    float ssgOpen{0.f}; // the super shotgun broken open: degrees its barrels are turned down (`at`, `fwd`, `up` with them)
    // The gun as drawn, for points of its model (the nail pistol's vents, a rocket launcher's exhaust): your hand's
    // view entity, else an armed grunt's held weapon's entity; neither for a monster's own gun.
    const view::ViewEntity* view{nullptr};
    const entity_t*         gun{nullptr};
};

// The weapon id a gun model is drawn with (our weapons' models by name, an AD gun variant's), else -1.
[[nodiscard]] int weaponIdOf(const qmodel_t* model);
// Gun `w` (drawn with weapon settings `slot`): its muzzle as drawn, the way it points and its up (the shots' particles'
// own: vr_lancecharge.cpp's crystal tip). False: not placed.
[[nodiscard]] bool drawnMuzzle(const view::ViewEntity& w, int slot, Muzzle& m);

// A shot by weapon `wid` out of `m`. `shooter`: 0, 1 your hands, else the monster's entity (its fire rate's key).
// `adBurst`: our AD gun also gets its own muzzle burst (vr_weaponfx.cpp adGunBurst, see shotLook). `ports`: the
// gun throws casings out of its port itself (vr_shells.cpp: its port's puff then), else a shotgun's puff now. `slot`:
// the weapon settings' slot whose Gunfire multipliers apply (Weapon Offsets > Effects; -1: the weapon id's, if any).
void shot(int wid, const Muzzle& m, int shooter, bool adBurst, bool ports, int slot = -1);

// The barrel drawn weapon `w` fires out of on its drawn frame (the nailguns: their firing frames 1..8): its number, its
// bore end in `at`; -1 none (another gun, at rest on frame 0). The sparks' and the programmatic muzzle flash's place.
int firingBarrelOf(const view::ViewEntity& w, glm::vec3& at);

// The old GunSmoke preset, now part of the shot. Use the same stream for the owner's and
// observers' bursts even when the gun is not drawn until the following snapshot.
struct Puffs
{
    int     count{0};
    int     nailFrame{0};
    za::U32 seed{0};
};

// Your hand `hand` fired (vr_weaponfx.cpp): its particles at its drawn muzzle at the next handFrame.
void playerFired(int hand, Puffs smoke);
// Once a frame, each of `ctx`'s player's hands' drawn weapon `w` (vr_weaponfx.cpp frame; `slot` its weapon settings, -1
// none): its shot due, its barrel's heat.
void handFrame(const SeatCtx& ctx, int hand, const view::ViewEntity& w, int slot);
// Your hand `hand`'s barrel's heat if it holds weapon settings `slot` (else all 0): drawn on the gun's barrel by
// vr_hotblade.cpp (the incandescent blades' glow on the model's own surface, and their light).
struct BarrelHeat
{
    float     heat{0.f};  // 0 cold .. 1 full
    float     share{0.f}; // of the glow's range: 0 at heat 0.15 (none below) .. 1 full
    float     glow{0.f};  // its glow's strength: share x Heat Glow Strength
    glm::vec3 color{0.f}; // a dull red deepening to orange as it heats
};
[[nodiscard]] BarrelHeat barrelHeat(int hand, int slot);
// drillfx: heat `add` (0..1 of full) put into your hand `hand`'s bit by grinding (vr_drillfx.cpp), its weapon settings
// `slot`; it cools from then as a barrel after its last shot. Another player's drill's bit the same (otherBarrelHeat).
void frictionHeat(int hand, int slot, float add);
void otherFrictionHeat(int ent, int hand, int slot, float add);
// Once a frame after both hands' handFrame: the guns that left a hand still smoking (thrown, dropped, holstered), their
// wisps following them on the prop or in the holster (vr_muzzlewisps.hpp release); with the world's step, the wisps off
// the other players' guns.
void looseFrame(const SeatCtx& ctx, const WorldStep* world);

// A monster's gun fired, its muzzle `m` (vr_weaponfx.cpp: a grunt's, an enforcer's, an armed grunt's held weapon of
// model `model`, null for a monster's own gun of weapon `wid`).
void enemyFired(int ent, const qmodel_t* model, int wid, const Muzzle& m);
// Another player's shot (syncfix2): its sparks and smoke at his copy's weapon `w` (of slot `slot`), as a monster's
// (vr_gunfx_enemies), from its drawn muzzle as yours; his barrel in `hand` heats as yours would (syncfix5:
// otherBarrelHeat). Nothing for a player beside you in splitscreen: his own seat makes them (handFrame).
void otherFired(int ent, const view::ViewEntity& w, int slot, int hand, bool repeat, Puffs smoke);
// (syncfix5) Player `ent`'s barrel in `hand` if it holds weapon settings `slot` (else all 0): heated by his shots as
// they come (QVR_SVC_FIRED), cooling as yours; lit and glowing on his copy's gun by vr_hotblade.cpp as yours are.
[[nodiscard]] BarrelHeat otherBarrelHeat(int ent, int hand, int slot);

// A casing thrown out of a shotgun's port at `at` going `dir` (vr_shells.cpp): the port's quick puff (`hot`: a flick
// reload's, more).
void portSmoke(const glm::vec3& at, const glm::vec3& dir, bool hot);
// The thunderbolt's smoke multipliers: Smoke Amount and Size (Weapons > Weapon Effects > Gunfire Particles) times its
// slot's (Weapon Offsets > Effects). Its ozone haze where the beam plays reads them (vr_impacts.cpp).
void boltSmoke(float& amount, float& size);
// The casings' smoke trails' strength, times (vr_gunfx_shell_trail).
[[nodiscard]] float shellTrail();

// Everything forgotten (a new map, a disconnect).
void clear();

// vr_gunfx_test.
void registerCommands();

} // namespace qvr::gunfx
