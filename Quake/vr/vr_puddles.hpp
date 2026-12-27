// vr_puddles.hpp -- how high the water stands on each ground texture (a map's `puddles`; vr_weather.hpp, WetPool in shaders/world/world.frag).
//
// A texel is wet by how far it lies under the water's level (wetness(), the shader's own sum). What level looks best is
// each texture's own: high tiles need much, a low rock little. It looks best where wet and dry are mixed most within one
// repeat: where the wetness of its texels is spread widest (its standard deviation). So as a normal map is uploaded the
// level of the widest spread is found from its heights, with the one at which it is just dry and the one at which it is
// nearly all under, and the slider runs through the three: dry at 0, best at BEST, flooded at 1, for every texture.
//
// Measured against his four (2026-12-20, the levels he liked): qvr_hubstone2 0.60 to 0.70, the rule 0.67; woodflr1_2
// 0.40 to 0.45, 0.42; wswamp2_1 0.26 to 0.38, 0.38; rock3_2 0.28 to 0.34, 0.255 (a little drier than he liked).
// A texture it gets wrong is set by hand: `puddles` in texture_tweaks.txt (vr_texstudio), times the slider, 1 automatic.
#pragma once

namespace qvr::puddles
{

constexpr float BEST = 0.61f; // the slider's value at which every texture is at its best level

struct Levels
{
    float dry{0.f}, best{0.f}, full{0.f}; // the water's levels; best 0: no heights
    float lie{0.f}; // how much the ground's own lie (the place noise) shifts it: less for a shallow relief
};

// A texel's wetness, 0 to 1: its height `h`, the water's `level`, the ground's `low` there (0 high .. 1 low).
[[nodiscard]] float wetness(float h, float level, float low);
// The level for a slider's value.
[[nodiscard]] float levelAt(const Levels& l, float slider);

} // namespace qvr::puddles
