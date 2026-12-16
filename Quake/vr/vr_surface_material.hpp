#pragma once
#include "Zancle/Base/IntTypes.hpp"
namespace qvr::debris
{
// What a texture is made of, by its name.
enum class Material : int
{
    None,       // not a surface (sky, liquids, trigger, clip)
    Natural,    // ground, grass, dirt, mud, sand, gravel, moss, rock (rock1_2, rock4_1): rocks lie on it and by it
    Fieldstone, // walls of rough stones, cobbles (wall14_*, church1_2, city6_7): rocks at their foot
    Masonry,    // dressed stone blocks (wiz1_*, stone*, wswamp2_*, city4_*): a few rocks at their foot
    Brick,      // brick walls (*brick*, city2_*, city1_4): bricks at their foot
    Metal,      // metal, tech bases, computers, doors, lights: nothing
    Wood,       // wood: nothing
    Other,      // the rest: nothing
};

[[nodiscard]] Material materialOf(const char* texture);

[[nodiscard]] const char* materialName(Material m);

[[nodiscard]] za::U64 hashString(const char* s, za::U64 h = 1469598103934665603ull);

} // namespace qvr::debris
