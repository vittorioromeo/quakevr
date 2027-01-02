#pragma once
#include <glm/vec3.hpp>
namespace qvr::drill
{
constexpr int widChainsaw = 14;    // QC WID_CHAINSAW: the drill is it with ...
constexpr int flagDrill   = 1;     // ... QVR_WPNFLAG_USE_SECONDARY_AMMO
constexpr int flagEngine  = 4;     // QVR_WPNFLAG_SAW_RUNNING: its engine runs (it has fuel)
constexpr int flagChain   = 8;     // QVR_WPNFLAG_SAW_CHAIN: the trigger runs the bit
constexpr int flagBore    = 16384; // QVR_WPNFLAG_DRILL_BORE: the bit grinds a wall (Quake/game/vr_chainsaw.cpp)
constexpr int flagMetal   = 32768; // QVR_WPNFLAG_DRILL_METAL: ... a metal one
constexpr int maxPlayers  = 64;    // the bores kept (players past it grind, never bore)

constexpr float sawBladeShare = 0.45f; // blade starts 55% of the way from grip to tip (VR_BLADE_FROM_SAW)

float bitLength(float handToTip);
void  observeCarve(int seat, const glm::vec3& centre);
} // namespace qvr::drill
