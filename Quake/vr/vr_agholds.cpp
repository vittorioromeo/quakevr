// Authoritative hold choices and pose classes shared with the settings menu.
#include "vr_agholds.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "vr_agpose.hpp"
#include "q_defs.h"
#include "common.h"
#include "cvar.h"
#include "console.h"
#include "cmd.h"
#include "cvars/vr_cvars_agrunt.hpp"
using namespace qvr;

// Armed humanoids' weapon holds (vr_agholds.inc).

namespace
{
struct HoldRow
{
    const char* key;
    int         code;
    const char* label;
    int         autoHands[agholds::numKinds];
    cvar_t*     setting[agholds::numKinds];
    int         autoClass;                   // a gun's pose category's Auto (agpose::Class; -1 a melee weapon)
    const char* poseLabel;                   // ... its Pose Category row's label
    cvar_t*     category[agholds::numKinds]; // ... each kind's setting (nullptr a melee weapon)
};

#define QVR_AGHOLD(key, code, label, grunt, enforcer)               \
    {#key,                                                          \
     code,                                                          \
     label,                                                         \
     {grunt, enforcer},                                             \
     {&vr_agrunt_hold_grunt_##key, &vr_agrunt_hold_enforcer_##key}, \
     -1,                                                            \
     "",                                                            \
     {nullptr, nullptr}},
#define QVR_AGGUN(key, code, label, grunt, enforcer, cat)           \
    {#key,                                                          \
     code,                                                          \
     label,                                                         \
     {grunt, enforcer},                                             \
     {&vr_agrunt_hold_grunt_##key, &vr_agrunt_hold_enforcer_##key}, \
     agpose::cat,                                                   \
     label ": Poses",                                               \
     {&vr_agrunt_posecat_grunt_##key, &vr_agrunt_posecat_enforcer_##key}},
constexpr HoldRow holdRows[] = {
#include "vr_agholds.inc"
};
#undef QVR_AGGUN
#undef QVR_AGHOLD
// (the knight, the pose keys' kind 2, has no Weapon Holds of its own: its one-handed sword holds as the grunt's)
static_assert(agholds::numKinds <= agpose::numKinds, "the Weapon Holds' kinds are the pose keys' first");

// Category setting `s` (0 Auto, 1.. agpose::gunCategories) as a class; Auto: `autoClass`.
[[nodiscard]] int categoryClass(int s, int autoClass)
{
    return s >= 1 && s <= agpose::numGunCategories ? agpose::gunCategories[s - 1] : autoClass;
}
constexpr int numHoldRows = static_cast<int>(sizeof(holdRows) / sizeof(holdRows[0]));

[[nodiscard]] const char* handsName(int h)
{
    return h == 1 ? "one-handed" : h == 2 ? "two-handed" : "auto";
}

void holdsInfo_f()
{
    for (int r = 0; r < numHoldRows; r++)
    {
        const HoldRow& w = holdRows[r];
        Con_Printf("aghold %-14s code %3d", w.key, w.code);
        for (int k = 0; k < agholds::numKinds; k++)
        {
            int       set = 0;
            const int h   = agholds::hands(k, w.code, &set);
            Con_Printf("  %s %s (%s)", agpose::kindName(k), handsName(h), set ? "set" : "auto");
            if (w.autoClass >= 0)
            {
                const int klass = agholds::poseClass(k, w.code, &set);
                Con_Printf(" poses %s (%s)", agpose::classTitle(klass), set ? "set" : "auto");
            }
        }
        Con_Printf("\n");
    }
    Con_Printf("agholds: %d weapons, %d kinds\n", numHoldRows, agholds::numKinds);
}
} // namespace

namespace qvr::agholds
{

int count()
{
    return numHoldRows;
}

const char* label(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].label : "";
}

const char* key(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].key : "";
}

int code(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].code : -1;
}

cvar_t& setting(int kind, int row)
{
    return *holdRows[za::clamp(row, 0, numHoldRows - 1)].setting[za::clamp(kind, 0, numKinds - 1)];
}

int autoHands(int kind, int row)
{
    return holdRows[za::clamp(row, 0, numHoldRows - 1)].autoHands[za::clamp(kind, 0, numKinds - 1)];
}

int hands(int kind, int code, int* settingOut)
{
    if (settingOut)
    {
        *settingOut = 0;
    }
    if (kind < 0 || kind >= agpose::numKinds)
    {
        return 0;
    }
    kind = kind < numKinds ? kind : 0; // (a kind with no holds of its own, the knight, the death knight: the grunt's)
    for (const HoldRow& w : holdRows)
    {
        if (w.code == code)
        {
            const int s = static_cast<int>(w.setting[kind]->value);
            if (settingOut)
            {
                *settingOut = s == 1 || s == 2 ? s : 0;
            }
            return s == 1 || s == 2 ? s : w.autoHands[kind];
        }
    }
    return 0;
}

bool isGun(int row)
{
    return row >= 0 && row < numHoldRows && holdRows[row].autoClass >= 0;
}

const char* poseLabel(int row)
{
    return row >= 0 && row < numHoldRows ? holdRows[row].poseLabel : "";
}

cvar_t& categorySetting(int kind, int row)
{
    const HoldRow& w = holdRows[za::clamp(row, 0, numHoldRows - 1)];
    cvar_t*        c = w.category[za::clamp(kind, 0, numKinds - 1)];
    return c ? *c : *w.setting[za::clamp(kind, 0, numKinds - 1)]; // (a melee row has none: never asked)
}

int autoClass(int row)
{
    return row >= 0 && row < numHoldRows && holdRows[row].autoClass >= 0 ? holdRows[row].autoClass : agpose::Gun;
}

int poseClass(int kind, int code, int* settingOut)
{
    if (settingOut)
    {
        *settingOut = 0;
    }
    kind = kind >= numKinds && kind < agpose::numKinds ? 0 : kind; // (the knights: the grunt's, as hands())
    for (const HoldRow& w : holdRows)
    {
        if (w.code == code && w.autoClass >= 0 && kind >= 0 && kind < numKinds)
        {
            const int s     = static_cast<int>(w.category[kind]->value);
            const int klass = categoryClass(s, w.autoClass);
            if (settingOut)
            {
                *settingOut = s >= 1 && s <= agpose::numGunCategories ? s : 0;
            }
            return klass;
        }
    }
    return agpose::Gun;
}

void reset()
{
    for (const HoldRow& w : holdRows)
    {
        for (cvar_t* c : w.setting)
        {
            Cvar_SetQuick(c, "0");
        }
        for (cvar_t* c : w.category)
        {
            if (c)
            {
                Cvar_SetQuick(c, "0");
            }
        }
    }
}

void registerCommands()
{
    Cmd_AddCommand("vr_agholds_info", holdsInfo_f);
    Cmd_AddCommand("vr_agholds_reset", reset);
}

} // namespace qvr::agholds
