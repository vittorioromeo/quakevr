// vr_particles.hpp -- Quake VR's own particles (the old engine's r_part.cpp, ported): textured,
// coloured, spinning and fading sprites for the QC's particle2 presets (QVR_PARTICLE_PRESET_*:
// bullet puffs, blood, explosions, lightning, smoke, sparks, gun smoke, teleports, pickup and
// force grab sparkles, lava spikes, liquid splashes). They also stand in for Quake's own effects (r_part.c): wall
// hits, explosions, the trails of rockets, lava balls, grenades, gibs and the scrag's, hell
// knight's and vore's projectiles (fire and smoke; glowing ribbons with sparkles in the colours of
// their lights), the tarbaby's explosion, lava splashes and teleports. The textures are
// quakevr/textures/particle_*.tga (and a generated disc and glow), premultiplied and mipmapped;
// glows are added to the scene, the rest alpha blended, in one draw through vr_gfx in the scene's
// translucent pass (VR_SceneTranslucent_Draw). With vr_soft_particles they fade out close in front of the opaque scene
// (its distances: vr_water.hpp), as do the sprites (explosions, bubbles), left to that pass by r_sprite.c.
//
// vr_particles 0 falls back to Quake's own particle effects.

#pragma once

#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>

namespace qvr
{
class SeatStep;
}

namespace qvr::particles
{

// Near the eye (vr_particle_near_cull, vr_particle_near_fade; units): a particle nearer than `cull` is not drawn, one
// nearer than `fade` fades. The CPU culls and the vertex shader fades by the same two.
struct NearLimits
{
    float cull, fade;
};
[[nodiscard]] NearLimits nearLimits();

// The flickering particles' (Particle::flicker, embers) uniform: the flicker's clock (cycles of its slowest wave at
// vr_amb_ember_flicker_rate, wrapped every 4096) and its depth (vr_amb_ember_flicker_depth; 0 when vr_amb_ember_flicker
// is off).
struct Flicker
{
    float clock, depth;
};
[[nodiscard]] Flicker flicker();

// The game code's particle2 presets (QVR_PARTICLE_PRESET_*), and the engine's own.
enum class Preset : int
{
    BulletPuff,
    Blood,
    Explosion,
    Lightning,
    Smoke,
    Sparks,
    GunSmoke,
    Teleport,
    GunPickup,
    GunForceGrab,
    LavaSpike,
    BigSmoke,
    ForceGrabTrail, // vr_fgfx.cpp: behind an object flying to the hand
    BloodTrail,     // vr_decals.cpp: behind a flying gib (`dir`: the way it goes)
    // Something hitting water, slime or lava (sent by the server's water splashes, vr_physics.cpp, and
    // QC's watersplash builtin): `org` on the surface, `dir` the way it went in, `count` how hard
    // (4 a bullet, 6-15 a hand or a thrown thing, 20-50 a body). Drops streaked along their motion
    // thrown up in a crown and a jet, fine spray, clouds of spray and mist, foam and rings lying on
    // the surface (on its waves), in the liquid's colour (lava glows and throws embers);
    // vr_water_splash scales how many (0 off), vr_water_splash_size how big, _ring_speed and
    // _ring_size the rings. Also the ripples on the liquid (water::addRipple), with or without
    // Quake VR's particles (as an explosion under a surface does).
    Splash,
    // A crate or one of its pieces breaking (QC vr_crates.qc): a cloud of wood dust drifting down and splinters thrown
    // out and falling; `dir` pushes them (the blow), `count` how much (8 a piece bursting, 30 to 50 a crate).
    WoodDust,
    // A running chainsaw's exhaust (QC vr_chainsaw.qc, lying running; vr_chainsaw.cpp in a hand): `count` faint puffs,
    // vr_chainsaw_smoke_alpha opaque, drifting out along `dir` and up.
    ChainsawSmoke,
    // A thunderbolt cell making or breaking contact as it is seated or taken out (QC vr_reload.qc): `count` small
    // blue-white sparks, bright and quick, thrown out and falling.
    ContactSparks,
    // A spent thunderbolt cell smoking (QC vr_reload.qc, vr_reload_battery_smoke_time): `count` thin grey wisps rising
    // off its top, each vr_reload_battery_smoke_alpha opaque.
    BatterySmoke,
    // AD support: Arcane Dimensions' flamethrowers (QC vr_ad_enemyguns.qc: the pyro's and the fumigator's streams, the
    // monsters' and the player's): `count` tongues of the torches' fire (CellFire) at random angles, carried along with
    // one of AD's flame sprites (`dir`: its velocity / 100); AdPoison's green. Also their muzzles' (`dir` slow).
    AdFlame,
    AdPoison,
    // AD support: a body poisoned (vr_ad_enemyguns.qc's poison): `count` puffs of green smoke over it, `dir` its half
    // size / 16 (the box they rise from).
    PoisonPuff,
    // AD support: an electric gun's muzzle and its bolt's hit (AD's plasma rifles: vr_ad_enemyguns.qc): `count`
    // blue-white sparks thrown along `dir` (a direction) and short crackling arcs.
    ElectricSparks,
    // AD support: a flamethrower's flame spent on a wall, the floor or other geometry (QC vr_ad_enemyguns.qc
    // VR_ADGun_FlameTouch; `dir` the way it flew): a scorch there every time (vr_adgun_fx_scorch, vr_decals.cpp
    // fromEffect) and `count` tongues of fire licking over it.
    AdFlameHit,
    // Fire put out by water (QC: a flamethrower's flame meeting the surface, a lava nail going in): `count` puffs of
    // white steam rising off `org`, quick and thin.
    Steam,
    // AD support: a fuel tank's burst field (QC vr_ad_enemyguns.qc VR_TankField_Look), `org` a spot on the ground in it,
    // `dir` (how far round it they spread, in 8 units; their size; their alpha: the field fading). TankFire: `count` tongues of
    // fire rising straight up off it, and embers; TankSmoke: `count` puffs of dark smoke rising off the flames' tops;
    // TankCloud: `count` big puffs of the poison cloud, a green smoke slowly billowing and churning low over the ground.
    TankFire,
    TankSmoke,
    TankCloud,
    // (walljumpdust) A wall jump's foot on the wall (the server's, walljump::serverKicked; vr_walljump.cpp's
    // dustMessage reads it before anything else): a small puff of greyish-brown dust on the wall's face at `org`,
    // drifting out along `dir` (the wall's facing). `count` packs the motes (its low 6 bits) and the kicker's entity
    // (the rest), so that a client drawing his kicking foot puts the puff at that foot's sole.
    WallDust,
    // shootlights (vr_shootlights_client.cpp): a lamp's glass hit or broken: glinting shards thrown out along `dir`
    // (the surface's facing) and falling, a quick flash of the lamp's light where it was struck.
    GlassShards
};

// Spawns a preset's particles (count scaled by vr_particle_mult); false if they are off, for the
// caller to fall back on Quake's effects.
bool spawn(const glm::vec3& org, const glm::vec3& dir, Preset preset, int count);

// Whether they are on and drawn (the VR protocol, vr_particles): false for Quake's effects.
[[nodiscard]] bool enabled();

// Once, at startup: the particles' pool reserved to its cap (32768 of 128 bytes, 4 MB), so that it never reallocates
// (and copies every live particle) in the middle of a fight.
void init();

// A map's load (VR_NewMap): the particles' atlas made (its textures read, 20-30 ms), not at the first particle.
void prepare();

// Removes them all (a new map, a disconnect).
void clear();

// The gore's drops (vr_gore.cpp): one falling straight down from `org` for `fall` seconds (Quake's
// gravity) until it reaches `floorZ`, `size` about as big as a particle's scale, in `color` (lit
// already); and `count` tiny specks thrown up off `normal` where one lands. `alpha`: times their own (the water drips',
// vr_drips.cpp: one drop of any liquid).
void bloodDrip(const glm::vec3& org, float fall, float floorZ, float size, const glm::vec3& color, float alpha = 1.f);
void bloodSpecks(const glm::vec3& org, const glm::vec3& normal, int count, const glm::vec3& color, float alpha = 1.f);
// A drop of blood flying (the blood streams' spurts and splashes, vr_bloodstream.cpp): `size` units, fading and shrinking
// over its `life` seconds as it falls, in `color` (lit already); gone below `floorZ`. From the pool (no allocation).
// `wet`: let in a liquid (the caller's one test, water::bloodInLiquid): slowed to a slowly sinking cloud, its own life.
void bloodDroplet(const glm::vec3& org,
                  const glm::vec3& vel,
                  float            size,
                  float            life,
                  const glm::vec3& color,
                  float            floorZ,
                  bool             wet = false);
// Multi-layered lingering blood mist / aerosol burst for high-impact events (explosions, close-range shotgun blasts,
// gibbing; vr_gore_mist_haze): a punchy initial red aerosol core, slow-drifting lingering haze, and suspended micro-drops.
void bloodMistBurst(const glm::vec3& org, const glm::vec3& dir, float intensity, bool radial);
// vr_water_blood_spray [distance] [count]: a hit's blood (Preset::Blood, count 30) that far ahead (64), across the
// view: under water, its slowed clouds (vr_water_blood).
void bloodSprayTest_f();

// Exact burst of additional fire particles for a flame-model source.
int largeExplosionCount(); // diagnostic: live large textured blast fireballs
// `lean`: the flame's under them (sideways units a unit up): they rise along it.
int fireSource(const glm::vec3& at, float sourceScale, const glm::vec2& lean);
// The air a fast hand moves (vr_flamewobble.cpp): the fire and smoke particles within `radius` units of `at` carried
// towards going `vel` (units/s), the nearer the more, over `dt` seconds.
void gust(const glm::vec3& at, float radius, const glm::vec3& vel, float dt);

// Fiery/smoky trail of an incandescent physical explosion chunk; size in world units, heat 0..1.
void explosionDebrisTrail(const glm::vec3& from, const glm::vec3& to, float size, float heat);

// Spent casings (vr_shells.cpp): a faint puff of smoke and a few tiny sparks where one is thrown
// out going `dir` (`smoke` how much: a hot breech smokes more), and the thin wisp one trails from
// `from` to `to` as it flies (`strength` 0..1, fading as it cools). Nothing with vr_particles 0.
void shellEject(const glm::vec3& org, const glm::vec3& dir, float smoke, int sparks);
void shellTrail(const glm::vec3& from, const glm::vec3& to, float strength);

// Gunfire (vr_gunfx.cpp): one particle of a shot's muzzle sparks (streaked, glowing), smoke (lit by the place and the
// shot's light) or glow (the flash lighting its smoke), as the caller shapes it. From the pool (no allocation), not
// scaled by vr_particle_mult (the caller's budget). False with vr_particles 0 (nothing made).
struct GunParticle
{
    enum Kind : int
    {
        Spark,
        Smoke,
        Glow,
        Dust, // Smoke with surface tint. Receives the scene lights.
        Chip  // the spark's shape, not hot, drawn as its colour (wood chips: the caller shades it by the place)
    };
    Kind      kind{Smoke};
    glm::vec3 org{0.f};
    glm::vec3 vel{0.f};
    glm::vec4 color{1.f};
    float     scale{1.f};
    float     grow{0.f};    // scale a second
    float     life{0.5f};   // seconds (it fades out over them)
    float     drag{0.f};    // the part of its speed lost a second
    float     gravity{0.f}; // times Quake's (negative: it rises)
    float     streak{0.f};  // seconds of its motion it is drawn stretched along (sparks)
    float     turb{0.f}; // carried about by a swirling flow this strongly (units a second squared: smoke's turbulence)
    float     fadeIn{0.f}; // seconds it fades in over first (0: at full from the start)
};
bool gunParticle(const GunParticle& g);

// An electric gun's muzzle (vr_gunfx.cpp): Preset::ElectricSparks's crackling arcs and `count` blue-white sparks along
// `dir`, `size` times their size (the gunfire settings' Spark Size). False if none made (`count` 0, particles off).
bool gunArcs(const glm::vec3& org, const glm::vec3& dir, int count, float size);

// A casing dropping into a liquid at `org` on its surface, going `dir` (`strength` 0..1: how fast): the splash
// preset's drops, ring and foam at a casing's size (the ripple is water::addRipple's, the caller's). Nothing with
// vr_particles 0 or vr_water_splash 0.
void shellSplash(const glm::vec3& org, const glm::vec3& dir, float strength);

// Bubbles off a swimming hand under water at `org` (flat-screen swimming's strokes, vr_flatswim.cpp), starting at
// `vel` (units a second; jittered, slowed by the water): `count` of them (times vr_particle_mult), rising. Nothing with vr_particles 0.
void swimBubbles(const glm::vec3& org, const glm::vec3& vel, float count);

// Underwater weapon bubble effects (all pop at the water surface; 0 emitted in air or with vr_particles 0):
// - muzzleBubbles: cluster bursting out of a submerged muzzle at `org` along `dir`.
// - hitscanBubbleTrail: cavitation bubble stream along any submerged portion of `from` -> `to`.
// - projectileBubbleTrail: buoyant cavitation wake along any submerged portion of `from` -> `to`.
int muzzleBubbles(const glm::vec3& org, const glm::vec3& dir, int count, float speed = 90.f, float spread = 0.45f);
int hitscanBubbleTrail(const glm::vec3& from, const glm::vec3& to, bool multiPellet = false);
int projectileBubbleTrail(const glm::vec3& from, const glm::vec3& to, float spacing, float scale, float spread);

// A lava nail's streak (vr_emissive.cpp) from `from` to `to`: a hot, short-lived glowing core and a
// few embers falling off it. Nothing with vr_particles 0.
// A running chainsaw's exhaust smoke (Preset::ChainsawSmoke): `count` puffs at `org` going out along `dir` (a unit
// vector, or zero), each vr_chainsaw_smoke_alpha opaque. Nothing with vr_particles 0.
void chainsawSmoke(const glm::vec3& org, const glm::vec3& dir, int count);
// (fluidflow) A flood pouring out of an opening or down a drop (vr_geomod_water_client.cpp flowEffects): `count`
// particles in the liquid's colour -- drops thrown out at `vel` from a spot in the opening (its middle `org`,
// `across` half its width, from zLo to zHi up) falling to `landAt`'s height, spray torn off the stream and thrown up
// where it lands, foam on the liquid it lands in (`onLiquid`, else drops off the floor); lava glows and throws
// embers. No liquid looked up for any of them (the stream's floor is landAt's height). Returns how many were made.
struct Rush
{
    glm::vec3 org{0.f}, across{0.f}, vel{0.f}, landAt{0.f};
    float     zLo = 0.f, zHi = 0.f;
    int       liquid   = 0; // CONTENTS_WATER, _SLIME or _LAVA (0: water)
    bool      onLiquid = false;
    int       count    = 0;
    double    time     = 0.0; // the client's time now (the particles' clock)
};
int rush(const Rush& r);

// A thunderbolt cell's contact sparks (Preset::ContactSparks) and a spent one's smoke (Preset::BatterySmoke): `count`
// of them at `org`. Nothing with vr_particles 0.
void contactSparks(const glm::vec3& org, int count);
void batterySmoke(const glm::vec3& org, int count);

void lavaNailTrail(const glm::vec3& from, const glm::vec3& to);

// A torch's fire (vr_walltorch.cpp): `count` puffs of dark smoke leaving its flame's top at `org`, drifting along
// `drift` (units/s) and rising, `alpha` opaque; and one burning drip falling off a torch held upside down at `org`,
// going `vel`. Nothing with vr_particles 0.
void torchSmoke(const glm::vec3& org, const glm::vec3& drift, int count, float alpha);
void torchDrip(const glm::vec3& org, const glm::vec3& vel);
// A body smouldering (vr_smoulder.cpp: struck by lightning, burning or burnt): `count` thin grey wisps off its skin at
// `org`, lifting off along `out` (the way out of the body there, a unit vector) and rising, `alpha` opaque. Nothing
// with vr_particles 0. `size` times as big (growing grass, moss and webs burning: smaller, vr_burnfx.cpp).
// `fire` (0..1): how much the fire under it lights it, whatever the place's light (a burning tree's).
void smoulderSmoke(const glm::vec3& org, const glm::vec3& out, int count, float alpha, float size = 1.f, float fire = 0.f);

// The counter glow (vr_meleehud.cpp): a golden ember leaving a held weapon's surface at `org`, going `vel`, `bright`
// 0..1 (its first alpha). Nothing with vr_particles 0.
void counterEmber(const glm::vec3& org, const glm::vec3& vel, float bright);

// Sparse embers from the posed bodies of living elites, shared across views.
void eliteMotes(const SeatStep& step);

// Incandescent blades (vr_hotblade.cpp): an ember leaving the heated part of a blade at `org`, going `vel`, in `color`
// (the glow's hue) `bright` 0..1; and one of the particles a swung blade leaves behind (`spark`: a spark, else a small
// tongue of flame) at `org`, drifting `vel`, lingering `life` seconds. Nothing with vr_particles 0.
void hotEmber(const glm::vec3& org, const glm::vec3& vel, const glm::vec3& color, float bright);
void hotTrail(const glm::vec3& org, const glm::vec3& vel, const glm::vec3& color, float bright, float life, bool spark);

// The gore's blood mist (vr_gore_mist*): the large, faint clouds every blood effect makes, at `org` drifting along
// `dir`, as for a blood effect `count` strong. Nothing with vr_particles 0 or vr_gore_mist 0.
void bloodMist(const glm::vec3& org, const glm::vec3& dir, int count);
// vr_gore_mist_test [distance]: a bleed's mist that far ahead (64), drifting right.
void mistTest_f();
// vr_particle_light_report: the last frame's lit particles (vr_particle_light), their mean light and colour, its cost.
void lightReport_f();
// vr_particle_jobs_test: the particle passes split between the game's threads give the same particles and records, bit
// for bit, as on one thread (vr_particles.cpp).
void jobsTest_f();
// vr_particle_lying_test [times]: the next view's lying particles laid on this thread alone and on the game's threads
// give the same vertices, bit for bit (waved liquids too), and each way's time (vr_particles.cpp).
void              lyingTest_f();
[[nodiscard]] int bloodTally(); // the blood particles made so far, every emitter's
void publishBloodTally(); // once a frame, before the server's: vr_blood_tally, vr_blood_tally_drawn (vr_flatblood_test's)
void bloodEmitters_f();   // vr_blood_emitters [reset]: the blood particles made by emitter (vr_particles_blood.cpp)
// vr_particle_waste_report: the shaded fragments that showed (next to) nothing since the last (vr_debug_particle_waste).
void wasteReport_f();
// vr_particle_census: the live particles by kind (their type, lying flat, on a liquid, still, lit, a bubble) and their
// last frame's CPU passes (particlecost: what grows with a gore pile).
void census_f();
// vr_water_foam_info: the shore's foam particles (vr_water_foam_particles and lava's, slime's): the world's shore
// segments, those near, the last frame's spawned, how many the rates ask to be alive (the cap: 600), the cost.
void shoreFoamInfo_f();
// Live particles (vr_memstats).
[[nodiscard]] int     liveCount();
[[nodiscard]] za::U64 digest();    // ... hashed: where they are, their motion, looks and ends (vr_debug_scene_digest)
void              truncate(int n); // the particles spawned since the pool had n taken back (splitscreen: CL_SeatFxEnd)
[[nodiscard]] int capacity();      // the pool's size (vr_limits)

} // namespace qvr::particles
