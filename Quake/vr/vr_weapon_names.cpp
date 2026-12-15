#include "vr_weapon_names.hpp"
#include "vr_weapon_ids.h"
#include "common.h"
#include "Zancle/Base/GetArraySize.hpp"

namespace qvr::notectx
{
// The QC's weapon ids (QC vr_defs.qc WID_*), named.
constexpr const char* weaponNames[] =
    {"fists",
     "grapple",
     "axe",
     "Mjolnir",
     "shotgun",
     "super shotgun",
     "nailgun",
     "super nailgun",
     "grenade launcher",
     "proximity gun",
     "rocket launcher",
     "lightning gun",
     "laser cannon",
     "sword",
     "chainsaw",
     "Burst Rifle",
     "enforcer's rifle",
     "crowbar",
     "super axe",
     "toolgun",
     "AD rocket launcher",
     "AD grenade launcher",
     "AD plasma rifle",
     "AD defender's shotgun",
     "AD eliminator",
     "AD centurion's plasma gun",
     "AD flamethrower",
     "AD fumigator",
     "AD crossbow",
     "nail pistol",
     "flare gun",
     "revolver"};
static_assert(za::getArraySize(weaponNames) == WID_LAST + 1, "a name for each weapon id (vr_weapon_ids.h)");

[[nodiscard]] const char* weaponName(int wid)
{
    return wid >= 0 && wid < static_cast<int>(za::getArraySize(weaponNames)) ? weaponNames[wid] : "?";
}

// A WID_SWORD's kind (flags bits 8-11, QC QVR_WPNFLAG_SWORD_KIND / VR_ADMELEE_*; 0 the sword, 12 the dagger, 13 the
// spear), named as QC VR_ADMelee_Name does (the sword the plain one's: "sword").
constexpr const char* swordKindNames[] =
    {"sword",
     "Death Fury's sword",
     "Death Knight's sword",
     "Zombie Knight's sword",
     "Death Guard's sword",
     "Hunter Ogre's hammer",
     "Hunter Ogre's mace",
     "Phantom sword",
     "Dark Prince's sword",
     "Justice Knight's sword",
     "Judicator's sword",
     "Death Sergeant's flail",
     "dagger",
     "spear"};

[[nodiscard]] const char* weaponName(int wid, int flags)
{
    if (wid == WID_SWORD)
    {
        const int kind = (flags & 3840) / 256;
        if (kind > 0 && kind < static_cast<int>(za::getArraySize(swordKindNames)))
        {
            return swordKindNames[kind];
        }
    }
    if (wid == WID_CHAINSAW && (flags & 1))
    {
        return "drill"; // (drillgun: the chainsaw's id with QVR_WPNFLAG_USE_SECONDARY_AMMO, vr_drill.hpp)
    }
    return weaponName(wid);
}

// The variants drawn with their own VR models (vr_adweapons.cpp recipes), named by them.
struct ModelName
{
    const char* model;
    const char* name;
};
constexpr ModelName variantNames[] =
    {{"progs/v_shadaxe3.mdl#vr", "Shadow Axe"},
     {"progs/v_shot3.mdl#vr", "Widowmaker"},
     // clang-format off
    {"progs/v_plasma.mdl#vr", "Plasma Gun"}, {"progs/dw_shot3.mdl#vr", "Rotary Shotgun"},
    {"progs/dw_rotary.mdl#vr", "Rotary Shotgun"},
    {"progs/dw_rail.mdl#vr", "Crystal Lance"}, {"progs/dw_lance.mdl#vr", "Crystal Lance"}};
// clang-format on

[[nodiscard]] const char* weaponName(int wid, int flags, const char* model)
{
    if (model && model[0])
    {
        for (const ModelName& v : variantNames)
        {
            if (!q_strcasecmp(model, v.model))
            {
                return v.name;
            }
        }
    }
    return weaponName(wid, flags);
}

} // namespace qvr::notectx
