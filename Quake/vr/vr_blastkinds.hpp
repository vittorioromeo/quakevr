// vr_blastkinds.hpp -- how hard each explosion carves (geomodkinds; vr_blastcarve.hpp, DEFORMATION.md "Path 3 stage
// C"): every blast is of a kind (a rocket of the player's, a grenade, a plasma ball, an enemy's rocket, an ogre's
// grenade, a vore's ball, an exploding barrel, Arcane Dimensions' own, ...) with a strength each (vr_blastkind_<kind>,
// the World > Destructible World > Explosion Strength page), and the wall it goes off by is of a material read off its
// texture's name (materialPatterns in vr_geomod_materials.cpp: metal, stone, brick, rock, wood, dirt, glass and unknown 1x) with a
// multiplier each (vr_blastmat_<material>, the Materials page; vr_blastmat 0: every wall 1x). The crater's radius: the
// blast's damage times both (vr_blastcarve.cpp radiusFor). Bedrock and the sky stay uncarvable whatever the numbers.
#pragma once

struct edict_s;

namespace qvr::geomodtex
{
struct Marks;
}
namespace qvr::blastcarve
{

// An explosion's kind (the order of the menu's rows and of kindName's).
enum class Kind : int
{
    Rocket,      // the player's rockets (and the mission packs' multi-rockets)
    Grenade,     // the player's grenades (and multi-, mini- and proximity grenades)
    Plasma,      // the plasma gun's balls (Dissolution of Eternity)
    EnemyRocket, // a monster's rocket (the mission packs' and mods' rocket-firing enemies)
    OgreGrenade, // a monster's grenade (ogres, MG3's)
    VoreBall,    // a vore's (shalrath's) homing ball
    Barrel,      // an exploding box or fuel tank
    AdRocket,    // Arcane Dimensions: rockets (the player's and the monsters')
    AdGrenade,   // Arcane Dimensions: grenades
    AdPlasma,    // Arcane Dimensions: plasma
    AdOther,     // Arcane Dimensions: every other blast (its breakables, hazards, monsters' own)
    Other,       // every other blast (a discharge in water, a tarbaby's, a scripted explosion)
    Count
};
[[nodiscard]] const char* kindName(Kind k);

// The kind of a blast whose inflictor is `inflictor` (its classname, its owner a player or not); `ad`: the blast came
// through Arcane Dimensions' own radius damage (its unknown ones are AdOther).
[[nodiscard]] Kind kindOf(const edict_s* inflictor, bool ad);

// The kind's strength (its cvar, never below 0).
[[nodiscard]] float kindStrength(Kind k);

// A wall's material, from its texture's name.
enum class Material : int
{
    Unknown, // no pattern matched: 1x
    Metal,
    Stone,
    Brick,
    Rock,
    Wood,
    Dirt,
    Glass,
    Count
};
[[nodiscard]] const char* materialName(Material m);

// The material a texture is: its destruction mark's (texmarksmat, vr_geomodtex.hpp: the Texture Tweaks window) if
// it has one, else namedMaterial's.
[[nodiscard]] Material materialOf(const char* texture);
[[nodiscard]] Material materialOf(const char* texture, const geomodtex::Marks& marks);
// ... its name matched against the patterns (an animation's "+0" or "-0" prefix skipped).
[[nodiscard]] Material namedMaterial(const char* texture);

// The material's multiplier (its cvar, never below 0; Unknown, or vr_blastmat 0: 1).
[[nodiscard]] float materialScale(Material m);

} // namespace qvr::blastcarve
