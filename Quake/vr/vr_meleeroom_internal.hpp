#pragma once
#include "vr_agpose_shared.h"
#include "vr_toolgun_armed.hpp"
namespace qvr::meleeroom
{
struct Report
{
    int monsters;
    int enemy;
};
Report roomReport();
void   registerServerCommands();
namespace armed = toolgun::armed;

inline constexpr int      unarmed   = -1;  // (the armed monsters' "weapon" code for bare fists)
inline constexpr int      randomAny = -2;  // (vr_melee_do spawn's kind or weapon: the server draws one)
inline constexpr int      mostCodes = 128; // (the weapon codes asked: 1..127, as the toolgun's catalogue)
[[nodiscard]] inline bool meleeWeapon(int kind, int code)
{
    const int f = armed::fits(kind, code);
    return f != 0 && (f >> 2) == VR_AG_CLASS_MELEE;
}

// The kinds that fight hand to hand (every armed humanoid may: its fists; listed as the toolgun lists them).
[[nodiscard]] inline int kindCount()
{
    armed::refresh();
    return armed::kindCount();
}

// The kind after `k` that is offered (wrapping; its own when it is the only one). Never none: the grunt always is.
[[nodiscard]] inline int nextKind(int k)
{
    const int n = kindCount();
    for (int i = 1; i <= n; i++)
    {
        if (armed::listed((k + i) % n))
        {
            return (k + i) % n;
        }
    }
    return 0;
}

// `code` made one `kind` may hold in the room (else its fists).
[[nodiscard]] inline int validWeapon(int kind, int code)
{
    return code > 0 && meleeWeapon(kind, code) ? code : unarmed;
}

[[nodiscard]] inline const char* weaponName(int code)
{
    return code == unarmed ? "Fists" : armed::codeName(code);
}

} // namespace qvr::meleeroom
