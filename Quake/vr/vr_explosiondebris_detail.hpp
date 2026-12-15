#pragma once
#include "cvars/vr_cvars_misc_e.hpp"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::explosiondebris
{
inline constexpr int         capacity  = 256;
inline constexpr const char* modelName = "progs/vr_explosion_debris.mdl";
inline constexpr float       fadeMost  = 0.5f; // s: the fade, at most (a third of a short life)

inline float lifeMin()
{
    return za::clamp(vr_explosion_debris_life_min.value, 0.1f, 30.f);
}
inline float lifeMax()
{
    return za::clamp(vr_explosion_debris_life_max.value, 0.1f, 30.f);
}


void registerServerCommands();
void printStats(int drawn, int samples, int lights, int health, int fireballs);
} // namespace qvr::explosiondebris
