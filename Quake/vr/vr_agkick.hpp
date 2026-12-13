// Drawn kick of an armed humanoid's held weapon, shared by the engine pose and the game fallback.
#pragma once

#include "vr_weapon_ids.h"

namespace qvr::agpose
{
// k falls from 1 to 0 over the pose's 0.2 s. Match the player's stronger kick at the start, then
// fade the extra motion out in 80 ms so even rapid fire has the old pose by the next shot.
// The separate one-handed aim penalty (agKickLeft) stays the same.
[[nodiscard]] constexpr float shotKick(int wid, float k)
{
    const float base = k * k;
    if (k <= 0.6f)
    {
        return base;
    }

    const float pulse = (k - 0.6f) * 2.5f;
    switch (wid)
    {
        case WID_SHOTGUN:
        case WID_ADROCKET:
        case WID_ADDEFENDER:
            return base * (1.f + 0.1f * pulse);
        case WID_ENFRIFLE:
        case WID_LASER_CANNON:
            return base * (1.f + 0.2f * pulse);
        case WID_ADCROSSBOW:
            return base * (1.f + 0.25f * pulse);
        default:
            return base;
    }
}
} // namespace qvr::agpose
