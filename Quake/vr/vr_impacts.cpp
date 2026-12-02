// vr_impacts.cpp -- see vr_impacts.hpp.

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
#include "pr_comp.h"
#include "progs.h"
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
#include "vr_progs.hpp"
#include "vr_random.hpp"
#include "vr_sndlayer.hpp"
#include "vr_trace.hpp"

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

static_assert(static_cast<int>(Material::Count) == VR_MAT_COUNT && static_cast<int>(Material::Armour) == VR_MAT_ARMOUR &&
              static_cast<int>(Material::Grenade) == VR_MAT_GRENADE && static_cast<int>(Material::Wood) == VR_MAT_WOOD);
static_assert(static_cast<int>(HitKind::Count) == VR_HIT_COUNT && static_cast<int>(HitKind::Bolt) == VR_HIT_BOLT &&
              static_cast<int>(HitKind::Pellet) == VR_HIT_PELLET && static_cast<int>(HitKind::Bash) == VR_HIT_BASH);

namespace
{

// A hit's decal: a wall hit's own mark (cl_tent.c VR_DecalTempEntity, carved as the bullet or nail made it), or none
// (a thing hit: its wound is the QC's, vr_wounds.qc).
enum class Decal : int
{
    None,
    TempEntity
};

// A hit's sound sets (impactsound): one sample picked with one of QC's random() numbers (as the QC's own picks did:
// VR_Metal_Sound, VR_Pick4). The physics sounds' sets are vr/phys/<material>_<weight>1..4.
enum class Sound : int
{
    None,
    MetalShot,  // a shot's tink, now and then a ricochet
    MetalBlade, // a blade's clang
    MetalBlunt, // a blunt blow's or a thrown thing's heavy metal knock (a 40 kg box's)
    SoftLayer,  // a blunt blow's second layer on a wall or the floor: the hand's own knock
    WoodLayer,  // on wood
    FleshLayer, // on a body
    MetalLight, // armour's light metal knock over the flesh
    // The world's surfaces hit (the client's, `surface`: made as they load, surfaceSounds):
    StoneShot,     // a bullet on stone: a dull thud, a stony crack, a little grit after
    DirtShot,      // on dirt: a duller, softer thud
    MetalRicochet, // on metal: Quake's ricochets over a light metal ring
    WoodShot,      // on wood: a hollow knock, a splinter's crack
    StoneNail,     // a nail's: shorter, higher, lighter (Quake's own tink plays over it, cl_tent.c)
    DirtNail,
    WoodNail,
    Count
};

struct SoundSet
{
    const char* samples[4];
    float       below[4]; // sample i when the number is below below[i] (the last: any)
};

// The surfaces' sounds, made from the game's own as they load (vr_sndlayer.cpp VR_SndLayered: nothing shipped, his
// rule), three takes of each.
constexpr int         takes                            = 3;
constexpr int         surfaceSets                      = 7; // (Sound::StoneShot .. WoodNail)
constexpr const char* surfaceNames[surfaceSets][takes] = {
    {"vr/derived/impact_stone_bullet1.wav", "vr/derived/impact_stone_bullet2.wav", "vr/derived/impact_stone_bullet3.wav"},
    {"vr/derived/impact_dirt_bullet1.wav", "vr/derived/impact_dirt_bullet2.wav", "vr/derived/impact_dirt_bullet3.wav"},
    {"vr/derived/impact_metal_bullet1.wav", "vr/derived/impact_metal_bullet2.wav", "vr/derived/impact_metal_bullet3.wav"},
    {"vr/derived/impact_wood_bullet1.wav", "vr/derived/impact_wood_bullet2.wav", "vr/derived/impact_wood_bullet3.wav"},
    {"vr/derived/impact_stone_nail1.wav", "vr/derived/impact_stone_nail2.wav", "vr/derived/impact_stone_nail3.wav"},
    {"vr/derived/impact_dirt_nail1.wav", "vr/derived/impact_dirt_nail2.wav", "vr/derived/impact_dirt_nail3.wav"},
    {"vr/derived/impact_wood_nail1.wav", "vr/derived/impact_wood_nail2.wav", "vr/derived/impact_wood_nail3.wav"},
};

constexpr SoundSet surfaceSet(int set)
{
    return {{surfaceNames[set][0], surfaceNames[set][1], surfaceNames[set][2], nullptr}, {0.34f, 0.67f, 2.f, 0.f}};
}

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

constexpr SoundSet soundSets[] = {
    // clang-format off
    {{nullptr, nullptr, nullptr, nullptr}, {0.f, 0.f, 0.f, 0.f}},
    {{"weapons/tink1.wav", "weapons/ric1.wav", "weapons/ric2.wav", "weapons/ric3.wav"}, {0.7f, 0.8f, 0.9f, 2.f}},
    {{"player/axhit2.wav", nullptr, nullptr, nullptr}, {2.f, 0.f, 0.f, 0.f}},
    {{"vr/phys/metal_h1.wav", "vr/phys/metal_h2.wav", "vr/phys/metal_h3.wav", "vr/phys/metal_h4.wav"}, {0.25f, 0.5f, 0.75f, 2.f}},
    {{"vr/phys/soft_m1.wav", "vr/phys/soft_m2.wav", "vr/phys/soft_m3.wav", "vr/phys/soft_m4.wav"}, {0.25f, 0.5f, 0.75f, 2.f}},
    {{"vr/phys/wood_m1.wav", "vr/phys/wood_m2.wav", "vr/phys/wood_m3.wav", "vr/phys/wood_m4.wav"}, {0.25f, 0.5f, 0.75f, 2.f}},
    {{"vr/phys/flesh_m1.wav", "vr/phys/flesh_m2.wav", "vr/phys/flesh_m3.wav", "vr/phys/flesh_m4.wav"}, {0.25f, 0.5f, 0.75f, 2.f}},
    {{"vr/phys/metal_l1.wav", "vr/phys/metal_l2.wav", "vr/phys/metal_l3.wav", "vr/phys/metal_l4.wav"}, {0.25f, 0.5f, 0.75f, 2.f}},
    // clang-format on
    surfaceSet(0),
    surfaceSet(1),
    surfaceSet(2),
    surfaceSet(3),
    surfaceSet(4),
    surfaceSet(5),
    surfaceSet(6),
};
static_assert(za::getArraySize(soundSets) == static_cast<int>(Sound::Count));

constexpr int presetBlood    = static_cast<int>(particles::Preset::Blood);
constexpr int presetSparks   = static_cast<int>(particles::Preset::Sparks);
constexpr int presetWoodDust = static_cast<int>(particles::Preset::WoodDust);

// What the server sends for a hit on a thing (QC's impact(): one particle2 message). Its direction:
// (dir x dirScale + dirAdd + spray) x leafScale, the spray [crandom() x, crandom() y, random() z + lift] drawn from
// QC's random() (in that order) when it has one; its origin: org + dir x orgAlong; its count: amount x countScale,
// clamped to countMin..countMax (as the QC's max(min, min(max, damage x 0.5)) did).
struct Fx
{
    int       preset{0}; // a particle2 preset (QC QVR_PARTICLE_PRESET_*: particles::Preset), 0: nothing sent
    float     countScale{1.f};
    float     countMin{-1e9f};
    float     countMax{1e9f};
    float     dirScale{1.f};
    float     leafScale{1.f};
    glm::vec3 dirAdd{0.f};
    glm::vec3 spray{0.f};
    float     lift{0.f};
    float     orgAlong{0.f};
};

// One material hit one way. A world surface's hit (the client's, cl_tent.c) adds dust, sparks, chips or haze (counts
// at vr_gunfx_intensity 1) to Quake's own puff; a thing's (the QC's) sends `thing`; the sounds are impactsound's.
struct Row
{
    int   dust{0};   // puffs of dust, lit by the place (dustColours)
    int   sparks{0}; // hot sparks glancing off
    int   chips{0};  // chips of wood, lit by the place
    int   haze{0};   // puffs of the thunderbolt's ozone haze
    Decal decal{Decal::None};
    Fx    thing;
    Sound sound{Sound::None}; // the hit's own (VR_IMPACT_SOUND)
    Sound layer{Sound::None}; // a blunt blow's second layer (VR_IMPACT_LAYER)
    Sound over{Sound::None};  // over the layer (VR_IMPACT_OVER)
    // A world surface's hit (the client's, at the surface: vr_gunsfx_impacts), how loud. Not where Quake's own sound
    // already says it: a nail's tink or ricochet on metal (cl_tent.c), the bolt's beam (its own hum).
    Sound surface{Sound::None};
    float surfaceGain{0.f};
};

constexpr int materials   = static_cast<int>(Material::Count);
constexpr int kinds       = static_cast<int>(HitKind::Count);
constexpr int clientKinds = static_cast<int>(HitKind::Bolt) + 1; // (the world's hits: bullet, nail, super nail, bolt)

using Table = za::Array<za::Array<Row, kinds>, materials>;

// The things' effects, as the five QC ladders sent them (TraceAttack, spawn_touchblood, VR_HitBlood, VR_HitNonFlesh,
// VR_HitBloodSplash; and the chainsaw's, a thrown thing's). Where they disagreed, each ladder's own row keeps its
// output (archive/ROUND23.md, "One impact-effect table": the disagreement list), except where he unified them ("Impact
// disagreements unified": shots' blood, a grenade's sparks, the torch's and grenade's blunt layer).
constexpr Fx sparks(float dirScale)
{
    return {presetSparks, 0.5f, 3.f, 10.f, dirScale};
}
constexpr Fx splinters(float dirScale)
{
    return {presetWoodDust, 0.5f, 2.f, 8.f, dirScale};
}
constexpr Fx blood(float dirScale)
{
    return {presetBlood, 1.f, -1e9f, 1e9f, dirScale, 0.2f}; // (SpawnBlood's own 0.2 last)
}
constexpr Fx sprayed(Fx f, glm::vec3 spray, float lift)
{
    f.dirScale = 0.f;
    f.spray    = spray;
    f.lift     = lift;
    return f;
}
constexpr Fx along(Fx f, float orgAlong)
{
    f.orgAlong = orgAlong;
    return f;
}

constexpr Table makeTable()
{
    Table t{};
    auto  row = [&t](Material m, HitKind k) -> Row& { return t[static_cast<int>(m)][static_cast<int>(k)]; };
    using M   = Material;
    using K   = HitKind;
    // The world's surfaces (the client's wall hits): dust, sparks, chips, haze; the hit's own decal.
    const int world[5][4][4] = {
        {{0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}, {0, 0, 0, 0}}, // None: nothing (sky, liquids, nothing near)
        {{4, 0, 0, 0}, {2, 0, 0, 0}, {4, 0, 0, 0}, {0, 0, 0, 1}}, // Stone
        {{6, 0, 0, 0}, {4, 0, 0, 0}, {5, 0, 0, 0}, {0, 0, 0, 1}}, // Dirt
        {{1, 7, 0, 0}, {0, 5, 0, 0}, {1, 8, 0, 0}, {0, 0, 0, 1}}, // Metal
        {{2, 0, 8, 0}, {1, 0, 4, 0}, {2, 0, 7, 0}, {0, 0, 0, 1}}, // Wood
    };
    for (int m = 0; m < 5; m++)
    {
        for (int k = 0; k < clientKinds; k++)
        {
            Row& r   = t[m][k];
            r.dust   = world[m][k][0];
            r.sparks = world[m][k][1];
            r.chips  = world[m][k][2];
            r.haze   = world[m][k][3];
            r.decal  = k == static_cast<int>(K::Bolt) ? Decal::None : Decal::TempEntity;
        }
    }
    // Their sounds: a bullet's thud, ricochet or knock; a nail's lighter one under Quake's tink (none of ours on metal:
    // the tink or ricochet Quake plays with every nail is metal's own); a super nail's louder.
    const Sound bulletSounds[5] = {Sound::None, Sound::StoneShot, Sound::DirtShot, Sound::MetalRicochet, Sound::WoodShot};
    const Sound nailSounds[5] = {Sound::None, Sound::StoneNail, Sound::DirtNail, Sound::None, Sound::WoodNail};
    for (int m = 1; m < 5; m++)
    {
        t[m][static_cast<int>(K::Bullet)].surface        = bulletSounds[m];
        t[m][static_cast<int>(K::Bullet)].surfaceGain    = m == static_cast<int>(M::Metal) ? 0.55f : 0.6f;
        t[m][static_cast<int>(K::Nail)].surface          = nailSounds[m];
        t[m][static_cast<int>(K::Nail)].surfaceGain      = 0.42f;
        t[m][static_cast<int>(K::SuperNail)].surface     = nailSounds[m];
        t[m][static_cast<int>(K::SuperNail)].surfaceGain = 0.55f;
    }
    // (Flesh's wall hits: nothing new, the gore's mist comes with the blood: particles.cpp mist, vr_gore_mist.)
    // A shot's `dir`: its bounce off the thing (TraceAttack's, spawn_touchblood's wall_velocity: 200 x (way + 2 x
    // normal)). Hitscan and nails bleed alike (his call, 2026-10-30): the bullet's row, 0.04 x the bounce, count the
    // damage (the nail's row had the same once its caller's 0.2 was counted, and its blood 1.2 units out along it).
    for (const M fleshy : {M::Flesh, M::Armour})
    {
        row(fleshy, K::Bullet).thing    = blood(0.2f);                  // TraceAttack: SpawnBlood(org, vel x 0.2)
        row(fleshy, K::Nail).thing      = row(fleshy, K::Bullet).thing; // spawn_touchblood
        row(fleshy, K::SuperNail).thing = row(fleshy, K::Bullet).thing;
        row(fleshy, K::Blow).thing      = blood(1.f);                                        // VR_HitBlood, SpawnBlood
        row(fleshy, K::Splash).thing    = sprayed(blood(1.f), {240.f, 240.f, 120.f}, 100.f); // SpawnBloodSplash
        row(fleshy, K::Saw).thing       = blood(60.f); // the chainsaw: its (crandom right + up) x 60
        // (Pellet: nothing, VR_HitNonFlesh leaves flesh's blood to its caller.)
        row(fleshy, K::Blow).layer = Sound::FleshLayer;
    }
    row(M::Armour, K::Blow).over      = Sound::MetalLight;
    row(M::Metal, K::Bullet).thing    = sparks(0.3f);
    row(M::Metal, K::Nail).thing      = along(sparks(0.2f), 0.002f); // (at origin + bounce x 0.002)
    row(M::Metal, K::SuperNail).thing = row(M::Metal, K::Nail).thing;
    row(M::Metal, K::Pellet).thing    = sparks(1.f);
    row(M::Metal, K::Blow).thing      = sparks(0.2f);
    row(M::Metal, K::Splash).thing    = sprayed(sparks(1.f), {60.f, 60.f, 40.f}, 30.f);
    row(M::Metal, K::Saw).thing       = {presetSparks, 0.f, 4.f, 4.f, 0.f, 1.f, {0.f, 0.f, 40.f}};
    for (const K shot : {K::Bullet, K::Nail, K::SuperNail, K::Pellet})
    {
        row(M::Metal, shot).sound = Sound::MetalShot;
    }
    // (A shot's sound plays with its hit, VR_ImpactFx, once a frame; a blow's are the melee's: VR_Melee_HitSoundOn.)
    row(M::Metal, K::Bash).sound     = Sound::MetalBlunt;
    row(M::Metal, K::Blade).sound    = Sound::MetalBlade;
    row(M::Wood, K::Bullet).thing    = splinters(0.2f);
    row(M::Wood, K::Nail).thing      = along(splinters(0.2f), 0.002f);
    row(M::Wood, K::SuperNail).thing = row(M::Wood, K::Nail).thing;
    row(M::Wood, K::Pellet).thing    = splinters(0.7f);
    row(M::Wood, K::Blow).thing      = splinters(0.2f);
    row(M::Wood, K::Splash).thing    = sprayed(splinters(1.f), {48.f, 48.f, 24.f}, 20.f);
    row(M::Wood, K::Saw).thing       = splinters(12.f);
    row(M::Wood, K::Bash).thing      = splinters(1.f);
    row(M::Wood, K::Blow).layer      = Sound::WoodLayer;
    row(M::Stone, K::Blow).layer     = Sound::SoftLayer;
    // A grenade shots set off sparks as metal does, spread along the hit and as many as its damage (his call,
    // 2026-10-30; it was a fixed 8 straight up). No ring: its sound is its blast's. (Torch: nothing; its hit is
    // VR_WallTorch_KnockOff's embers.)
    for (int k = 0; k < kinds; k++)
    {
        t[static_cast<int>(M::Grenade)][k].thing = t[static_cast<int>(M::Metal)][k].thing;
    }
    // A blunt blow's layer on a torch: a wooden knock (its handle); on a grenade: the light metal knock (his call: no
    // longer a body's slap).
    row(M::Torch, K::Blow).layer   = Sound::WoodLayer;
    row(M::Grenade, K::Blow).layer = Sound::MetalLight;
    return t;
}

constexpr Table table = makeTable();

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
    int    ent{-1};
    double last{-1.0};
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
    c.spots[c.next] = SoundSpot{at, cl.time};
    c.next          = (c.next + 1) % static_cast<int>(za::getArraySize(c.spots));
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

// The row of a material and a kind the QC asked for (out of range: the empty row).
[[nodiscard]] const Row& rowOf(float material, float kind)
{
    const int m = static_cast<int>(material);
    const int k = static_cast<int>(kind);
    return m >= 0 && m < materials && k >= 0 && k < kinds ? table[m][k] : table[0][static_cast<int>(HitKind::Bolt)];
}

// QC's crandom(): 2 x (random() - 0.5).
[[nodiscard]] float crandom()
{
    return 2.f * (PR_RandomNumber() - 0.5f);
}

} // namespace

void PF_impact()
{
    const Fx& f         = rowOf(G_FLOAT(OFS_PARM0), G_FLOAT(OFS_PARM1)).thing;
    G_FLOAT(OFS_RETURN) = 0.f;
    if (f.preset == 0)
    {
        return;
    }
    const float*    o      = G_VECTOR(OFS_PARM2);
    const float*    d      = G_VECTOR(OFS_PARM3);
    const float     amount = G_FLOAT(OFS_PARM4);
    const glm::vec3 dir{d[0], d[1], d[2]};
    glm::vec3       v = dir * f.dirScale + f.dirAdd;
    if (f.spray != glm::vec3{0.f})
    {
        // (as QC's [crandom() * x, crandom() * y, random() * z + lift]: x drawn first)
        const float x = crandom() * f.spray.x;
        const float y = crandom() * f.spray.y;
        const float z = PR_RandomNumber() * f.spray.z + f.lift;
        v += glm::vec3{x, y, z};
    }
    v                       = v * f.leafScale;
    const glm::vec3 org     = glm::vec3{o[0], o[1], o[2]} + dir * f.orgAlong;
    const float     count   = za::max(f.countMin, za::min(f.countMax, amount * f.countScale));
    const float     orgF[3] = {org.x, org.y, org.z};
    const float     dirF[3] = {v.x, v.y, v.z};
    progs::sendParticle2(orgF, dirF, f.preset, static_cast<int>(count));
    G_FLOAT(OFS_RETURN) = static_cast<float>(f.preset);
}

void PF_impactsound()
{
    const Row&      r     = rowOf(G_FLOAT(OFS_PARM0), G_FLOAT(OFS_PARM1));
    const int       slot  = static_cast<int>(G_FLOAT(OFS_PARM2));
    const Sound     which = slot == VR_IMPACT_LAYER ? r.layer : (slot == VR_IMPACT_OVER ? r.over : r.sound);
    const SoundSet& set   = soundSets[static_cast<int>(which)];
    const char*     pick  = "";
    if (which != Sound::None)
    {
        const float n = PR_RandomNumber();
        for (int i = 0; i < 4 && set.samples[i]; i++)
        {
            pick = set.samples[i];
            if (n < set.below[i])
            {
                break;
            }
        }
    }
    G_INT(OFS_RETURN) = PR_SetEngineString(pick);
}

const char* materialName(Material m)
{
    return materialNames[za::clamp(static_cast<int>(m), 0, materials - 1)];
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
        if (o.last < b->last)
        {
            b = &o;
        }
    }
    if (b->ent == ent && cl.time - b->last < boltHazeEvery && cl.time >= b->last)
    {
        return;
    }
    b->ent              = ent;
    b->last             = cl.time;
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

// PF_sound: a QC sound, printed under vr_debug_impacts ("impfx snd <ent> <channel> <sample> <volume 0-255> <attn>").
extern "C" void VR_DebugImpactSound(int ent, int channel, const char* sample, int volume, float attenuation)
{
    if (qvr::vr_debug_impacts.value)
    {
        Con_Printf("impfx snd %d %d %s %d %.2f\n", ent, channel, sample, volume, attenuation);
    }
}

// cl_tent.c CL_ParseBeam: a beam's ends.
extern "C" void VR_ImpactBeam(const qmodel_s* model, int ent, const float* start, const float* end)
{
    qvr::impacts::beam(model, ent, {start[0], start[1], start[2]}, {end[0], end[1], end[2]});
}
