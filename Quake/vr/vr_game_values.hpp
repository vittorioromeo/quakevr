#pragma once

// Values crossing the game VM boundary. Preserve the existing float slots,
// weapon masks and byte impulses independently of unrelated VM globals.
namespace qvr
{
enum class AmmoId : int
{
    cells        = 4,
    multiRockets = 6
};

constexpr float ammoValue(AmmoId id)
{
    return static_cast<float>(id);
}

namespace weaponflags
{
inline constexpr int ssgOpen = 1 << 5;
}

enum class StrikeImpulse : int
{
    kick  = 19,
    sweep = 113,
    stomp = 114
};

constexpr bool isStrikeImpulse(int impulse)
{
    switch (static_cast<StrikeImpulse>(impulse))
    {
        case StrikeImpulse::kick:
        case StrikeImpulse::sweep:
        case StrikeImpulse::stomp:
            return true;
        default:
            return false;
    }
}
} // namespace qvr
