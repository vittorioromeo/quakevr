// Shared catalogue queries never enter the VM or issue a network request.
#include "vr_toolgun_roster.hpp"
#include "vr_toolgun_local.hpp"
#include "vr_replicated_map.hpp"
#include "vr_agpose_shared.h"
#include "vr_agonesaw.hpp"
#include "cvars/vr_cvars_toolgun.hpp"
#include "common.h"
#include "console.h"
#include "cvar.h"
#include "strl_fn.h"
#include "Zancle/Math/Clamp.hpp"
namespace qvr::toolgun::local
{
namespace
{
void                                         clearRoster();
mem::ReplicatedMap<ArmedRoster, clearRoster> published{"toolgun.hostRoster", "toolgun.remoteRoster"};
void                                         clearRoster()
{
    published.valid     = false;
    published.kindCount = published.infectCount = 0;
    published.weapons.clear();
}
void copyText(char* dst, za::SizeT size, const char* src)
{
    q_strlcpy(dst, src, size);
}

[[nodiscard]] const ArmedWeapon* armedWeaponOf(int code)
{
    for (const ArmedWeapon& w : roster().weapons)
    {
        if (w.code == code)
        {
            return &w;
        }
    }
    return nullptr;
}

[[nodiscard]] int armedFits(int kind, int code)
{
    const ArmedWeapon* w = armedWeaponOf(code);
    return w && kind >= 0 && kind < roster().kindCount ? w->fits[kind] : 0;
}

// It may go in a pair (QC VR_AG_Pairable: a one-handed melee weapon, or a gun not too big to dual wield).
[[nodiscard]] bool armedOneHanded(int kind, int code)
{
    return (armedFits(kind, code) & 2) != 0;
}

// The two held one in each hand (QC VR_AM_UiPairs, VR_AG_PairsFor): both pair, and both melee, both guns, or a gun in
// the right hand and a one-handed blade in the left (a gun and an axe: QC vr_ag_gunaxe, as the replacements' own).
// The ogre: its saw or drill in the right, any other weapon it can hold in the left.
[[nodiscard]] bool armedPairs(int kind, int code, int code2)
{
    const int  f1 = armedFits(kind, code), f2 = armedFits(kind, code2);
    const bool m1 = (f1 >> 2) == VR_AG_CLASS_MELEE, m2 = (f2 >> 2) == VR_AG_CLASS_MELEE;
    if (onesaw::oneHanded(kind) && onesaw::sawCode(code))
    {
        return f1 != 0 && f2 != 0 && code2 > 0 && !onesaw::sawCode(code2);
    }
    return code > 0 && code2 > 0 && (f1 & 2) && (f2 & 2) && (m1 == m2 || (!m1 && m2));
}

[[nodiscard]] bool armedListed(int kind)
{
    for (const ArmedWeapon& w : roster().weapons)
    {
        if (kind >= 0 && kind < roster().kindCount && w.fits[kind])
        {
            return true;
        }
    }
    return false;
}

// (the ogre has no pool: with none picked it has its own two, monster_vr_ogre)
[[nodiscard]] const char* armedCodeName(int code, int kind)
{
    if (code == 0)
    {
        return onesaw::oneHanded(kind) ? "Chainsaw and Launcher" : "Random from Pool";
    }
    if (code < 0)
    {
        return "Unarmed";
    }
    const ArmedWeapon* w = armedWeaponOf(code);
    return w ? w->name : "?";
}

} // namespace

const ArmedRoster& roster()
{
    return published;
}
void publishRoster(const ArmedRoster& src)
{
    static_cast<ArmedRoster&>(published) = src;
}

// The choice made of the cvars (each made one the kind can have first: a weapon it can't hold random, a left hand's
// weapon without a one-handed pair none).
bool armedChoose(Selection& sel)
{
    const ArmedRoster& c = roster();
    if (!c.valid || c.kindCount <= 0)
    {
        Con_Printf("toolgun: no armed monsters here (no game running)\n");
        return false;
    }
    const int asked = za::clamp(static_cast<int>(vr_toolgun_armed_kind.value), 0, c.kindCount - 1);
    const int kind  = armedListed(asked) ? asked : 0;
    int       code  = static_cast<int>(vr_toolgun_armed_weapon.value);
    int       code2 = static_cast<int>(vr_toolgun_armed_weapon2.value);
    code            = code < 0 ? -1 : (code > 0 && !armedFits(kind, code) ? 0 : code);
    code2           = armedPairs(kind, code, code2) ? code2 : 0;
    const auto keep = [](cvar_t& cv, float v)
    {
        if (cv.value != v)
        {
            Cvar_SetValueQuick(&cv, v);
        }
    };
    keep(vr_toolgun_armed_kind, static_cast<float>(kind));
    keep(vr_toolgun_armed_weapon, static_cast<float>(code));
    keep(vr_toolgun_armed_weapon2, static_cast<float>(code2));
    // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): kind < kindCount <= the catalogue's size
    const ArmedKind& r = c.kinds[kind];
    sel                = {};
    sel.valid          = true;
    sel.entry          = -1;
    sel.armed          = true;
    sel.kind           = kind;
    if (code2 > 0)
    {
        q_snprintf(sel.label, sizeof(sel.label), "Armed %s: %s + %s", r.name, armedCodeName(code, kind), armedCodeName(code2, kind));
    }
    else
    {
        q_snprintf(sel.label, sizeof(sel.label), "Armed %s: %s", r.name, armedCodeName(code, kind));
    }
    copyText(sel.classname, sizeof(sel.classname), r.spawn);
    copyText(sel.model, sizeof(sel.model), r.model);
    copyText(sel.key, sizeof(sel.key), "weapon");
    sel.value = static_cast<float>(code);
    copyText(sel.key2, sizeof(sel.key2), "weapon2");
    sel.value2 = static_cast<float>(code2);
    sel.lift   = armedLift;
    sel.frame  = r.frame;
    return true;
}

// The Armed Humanoid page's own choices (kind, right hand, left hand) back to their defaults (the grunt, a random
// weapon from the pool, none in the left hand). Its Reset and Clear only reset the spawn's offsets or cleared the
// selection, the page's lists keeping what they showed (his note vrragtriggers_2026-10-27_02-03-33: "the reset and
// clear buttons in the armed humanoid toolgun UI don't seem to work properly").
void armedDefaults()
{
    for (cvar_t* cv :
         {&vr_toolgun_armed_kind,
          &vr_toolgun_armed_weapon,
          &vr_toolgun_armed_weapon2,
          &vr_toolgun_armed_armor,
          &vr_toolgun_armed_pieces,
          &vr_toolgun_armed_infected,
          &vr_toolgun_armed_elite,
          &vr_toolgun_armed_altammo})
    {
        Cvar_SetQuick(cv, cv->default_string ? cv->default_string : "0");
    }
}


bool resetArmedChoice(Selection& sel)
{
    armedDefaults();
    return roster().valid && roster().kindCount > 0 && armedChoose(sel);
}
void clearArmedChoice(Selection& sel)
{
    armedDefaults();
    sel = {};
}

} // namespace qvr::toolgun::local
namespace qvr::toolgun::armed
{
using namespace local;
int generation()
{
    return roster().valid ? roster().generation : 0;
}
int kindCount()
{
    return roster().valid ? roster().kindCount : 0;
}
bool listed(int k)
{
    return roster().valid && armedListed(k);
}
const char* kindName(int k)
{
    return k >= 0 && k < kindCount() ? roster().kinds[k].name : "";
}
const char* kindModel(int k)
{
    return k >= 0 && k < kindCount() ? roster().kinds[k].model : "";
}
const char* kindSpawn(int k)
{
    return k >= 0 && k < kindCount() ? roster().kinds[k].spawn : "";
}
int weaponCount()
{
    return roster().valid ? static_cast<int>(roster().weapons.size()) : 0;
}
int weaponCode(int i)
{
    return i >= 0 && i < weaponCount() ? roster().weapons[i].code : 0;
}
const char* codeName(int code, int kind)
{
    return armedCodeName(code, kind);
}
int fits(int kind, int code)
{
    return armedFits(kind, code);
}
bool oneHanded(int kind, int code)
{
    return armedOneHanded(kind, code);
}
bool pairs(int kind, int code, int code2)
{
    return armedPairs(kind, code, code2);
}
int infectCount()
{
    return roster().valid ? roster().infectCount : 0;
}
const char* infectName(int row)
{
    return row >= 0 && row < infectCount() ? roster().infect[row] : "";
}
} // namespace qvr::toolgun::armed
