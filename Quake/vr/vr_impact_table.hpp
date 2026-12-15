// Material and hit definitions used by both world effects and QC.
#pragma once
#include "vr_impacts.hpp"
#include "vr_impact_shared.h"
#include "vr_particles.hpp"
#include "Zancle/Base/GetArraySize.hpp"
#include "Zancle/Container/Array.hpp"
namespace qvr::impacts::catalog
{
static_assert(static_cast<int>(Material::Count) == VR_MAT_COUNT && static_cast<int>(Material::Armour) == VR_MAT_ARMOUR &&
              static_cast<int>(Material::Grenade) == VR_MAT_GRENADE && static_cast<int>(Material::Wood) == VR_MAT_WOOD);
static_assert(static_cast<int>(HitKind::Count) == VR_HIT_COUNT && static_cast<int>(HitKind::Bolt) == VR_HIT_BOLT &&
              static_cast<int>(HitKind::Pellet) == VR_HIT_PELLET && static_cast<int>(HitKind::Bash) == VR_HIT_BASH);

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
inline constexpr int         takes                            = 3;
inline constexpr int         surfaceSets                      = 7; // (Sound::StoneShot .. WoodNail)
inline constexpr const char* surfaceNames[surfaceSets][takes] = {
    {"vr/derived/impact_stone_bullet1.wav", "vr/derived/impact_stone_bullet2.wav", "vr/derived/impact_stone_bullet3.wav"},
    {"vr/derived/impact_dirt_bullet1.wav", "vr/derived/impact_dirt_bullet2.wav", "vr/derived/impact_dirt_bullet3.wav"},
    {"vr/derived/impact_metal_bullet1.wav", "vr/derived/impact_metal_bullet2.wav", "vr/derived/impact_metal_bullet3.wav"},
    {"vr/derived/impact_wood_bullet1.wav", "vr/derived/impact_wood_bullet2.wav", "vr/derived/impact_wood_bullet3.wav"},
    {"vr/derived/impact_stone_nail1.wav", "vr/derived/impact_stone_nail2.wav", "vr/derived/impact_stone_nail3.wav"},
    {"vr/derived/impact_dirt_nail1.wav", "vr/derived/impact_dirt_nail2.wav", "vr/derived/impact_dirt_nail3.wav"},
    {"vr/derived/impact_wood_nail1.wav", "vr/derived/impact_wood_nail2.wav", "vr/derived/impact_wood_nail3.wav"},
};

inline constexpr SoundSet surfaceSet(int set)
{
    return {{surfaceNames[set][0], surfaceNames[set][1], surfaceNames[set][2], nullptr}, {0.34f, 0.67f, 2.f, 0.f}};
}

inline constexpr SoundSet soundSets[] = {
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

inline constexpr int presetBlood    = static_cast<int>(particles::Preset::Blood);
inline constexpr int presetSparks   = static_cast<int>(particles::Preset::Sparks);
inline constexpr int presetWoodDust = static_cast<int>(particles::Preset::WoodDust);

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

inline constexpr int materials = static_cast<int>(Material::Count);
inline constexpr int kinds     = static_cast<int>(HitKind::Count);
inline constexpr int clientKinds = static_cast<int>(HitKind::Bolt) + 1; // (the world's hits: bullet, nail, super nail, bolt)

using Table = za::Array<za::Array<Row, kinds>, materials>;

// The things' effects, as the five QC ladders sent them (TraceAttack, spawn_touchblood, VR_HitBlood, VR_HitNonFlesh,
// VR_HitBloodSplash; and the chainsaw's, a thrown thing's). Where they disagreed, each ladder's own row keeps its
// output (archive/ROUND23.md, "One impact-effect table": the disagreement list), except where he unified them ("Impact
// disagreements unified": shots' blood, a grenade's sparks, the torch's and grenade's blunt layer).
inline constexpr Fx sparks(float dirScale)
{
    return {presetSparks, 0.5f, 3.f, 10.f, dirScale};
}
inline constexpr Fx splinters(float dirScale)
{
    return {presetWoodDust, 0.5f, 2.f, 8.f, dirScale};
}
inline constexpr Fx blood(float dirScale)
{
    return {presetBlood, 1.f, -1e9f, 1e9f, dirScale, 0.2f}; // (SpawnBlood's own 0.2 last)
}
inline constexpr Fx sprayed(Fx f, glm::vec3 spray, float lift)
{
    f.dirScale = 0.f;
    f.spray    = spray;
    f.lift     = lift;
    return f;
}
inline constexpr Fx along(Fx f, float orgAlong)
{
    f.orgAlong = orgAlong;
    return f;
}

inline constexpr Table makeTable()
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
    constexpr M fleshyMaterials[]{M::Flesh, M::Armour};
    for (const M fleshy : fleshyMaterials)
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
    constexpr K shotKinds[]{K::Bullet, K::Nail, K::SuperNail, K::Pellet};
    for (const K shot : shotKinds)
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

inline constexpr Table table = makeTable();

} // namespace qvr::impacts::catalog
