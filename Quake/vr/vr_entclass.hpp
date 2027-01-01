// Self-validating O(1) classname classification cached on edict_t.
// Avoids repeated PR_GetString + strcmp/strncmp on hot server/physics paths while staying 100%
// immune to stale state: any change to e->v.classname or server world reload recomputes automatically.
// Server main thread only.
#pragma once

#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "progs.h"
#include "vr_mem_reset.hpp"

namespace qvr::entclass
{

enum class Kind : unsigned char
{
    Other = 0,
    Player,
    ThrownWeapon,
    AgWeapon,
    ProjBullet,
    VrCrate,
    VrPole,
    VrPoleSolid,
    VrFueltank,
    VrFueltankWorn,
    VrFlailhead,
    VrLadder,
    VrChain,
    FuncButton,
    Door,
    Plat,
    TriggerTeleport,
    TriggerChangelevel,
    MiscCorpse,
    Spike,
    Missile,
    Hook,
    MonsterArmy,
    MonsterZombie,
};

enum Flag : unsigned char
{
    kFlagNone       = 0,
    kFlagMonster    = 1u << 0, // classname starts with "monster_"
    kFlagOgre       = 1u << 1, // ... with "monster_ogre" or "monster_hogre" (AD's)
    kFlagGun        = 1u << 2, // "thrown_weapon", or starts with "weapon_"
    kFlagWeaponLike = 1u << 3, // those, and what starts with "item_key"
};

inline void refresh(const edict_t* e)
{
    const unsigned gen = static_cast<unsigned>(mem::serverWorldGeneration()) + 1u;
    if (e->vr_cls_gen == gen && e->vr_cls_str == e->v.classname)
    {
        return;
    }
    const char*   s     = e->v.classname ? PR_GetString(e->v.classname) : "";
    Kind          k     = Kind::Other;
    unsigned char flags = kFlagNone;
    switch (s[0])
    {
        case 'd':
            if (!ZA_STRCMP(s, "door"))
                k = Kind::Door;
            break;
        case 'f':
            if (!ZA_STRCMP(s, "func_button"))
                k = Kind::FuncButton;
            break;
        case 'h':
            if (!ZA_STRCMP(s, "hook"))
                k = Kind::Hook;
            break;
        case 'i':
            if (!ZA_STRNCMP(s, "item_key", 8))
                flags |= kFlagWeaponLike;
            break;
        case 'm':
            if (!ZA_STRNCMP(s, "monster_", 8))
            {
                flags |= kFlagMonster;
                if (!ZA_STRNCMP(s + 8, "ogre", 4) || !ZA_STRNCMP(s + 8, "hogre", 5))
                    flags |= kFlagOgre;
                if (!ZA_STRCMP(s + 8, "army"))
                    k = Kind::MonsterArmy;
                else if (!ZA_STRCMP(s + 8, "zombie"))
                    k = Kind::MonsterZombie;
            }
            else if (!ZA_STRCMP(s, "misc_corpse"))
                k = Kind::MiscCorpse;
            else if (!ZA_STRCMP(s, "missile"))
                k = Kind::Missile;
            break;
        case 'p':
            if (!ZA_STRCMP(s, "player"))
                k = Kind::Player;
            else if (!ZA_STRCMP(s, "proj_bullet"))
                k = Kind::ProjBullet;
            else if (!ZA_STRCMP(s, "plat"))
                k = Kind::Plat;
            break;
        case 's':
            if (!ZA_STRCMP(s, "spike"))
                k = Kind::Spike;
            break;
        case 't':
            if (!ZA_STRCMP(s, "thrown_weapon"))
            {
                k = Kind::ThrownWeapon;
                flags |= kFlagGun | kFlagWeaponLike;
            }
            else if (!ZA_STRCMP(s, "trigger_teleport"))
                k = Kind::TriggerTeleport;
            else if (!ZA_STRCMP(s, "trigger_changelevel"))
                k = Kind::TriggerChangelevel;
            break;
        case 'v':
            if (!ZA_STRCMP(s, "vr_ag_weapon"))
                k = Kind::AgWeapon;
            else if (!ZA_STRCMP(s, "vr_crate"))
                k = Kind::VrCrate;
            else if (!ZA_STRCMP(s, "vr_pole"))
                k = Kind::VrPole;
            else if (!ZA_STRCMP(s, "vr_pole_solid"))
                k = Kind::VrPoleSolid;
            else if (!ZA_STRCMP(s, "vr_fueltank"))
                k = Kind::VrFueltank;
            else if (!ZA_STRCMP(s, "vr_fueltank_worn"))
                k = Kind::VrFueltankWorn;
            else if (!ZA_STRCMP(s, "vr_flailhead"))
                k = Kind::VrFlailhead;
            else if (!ZA_STRCMP(s, "vr_ladder"))
                k = Kind::VrLadder;
            else if (!ZA_STRCMP(s, "vr_chain"))
                k = Kind::VrChain;
            break;
        case 'w':
            if (!ZA_STRNCMP(s, "weapon_", 7))
                flags |= kFlagGun | kFlagWeaponLike;
            break;
        default:
            break;
    }
    auto* mut         = const_cast<edict_t*>(e);
    mut->vr_cls_str   = e->v.classname;
    mut->vr_cls_gen   = gen;
    mut->vr_cls_kind  = static_cast<unsigned char>(k);
    mut->vr_cls_flags = flags;
}

[[nodiscard]] inline Kind kind(const edict_t* e)
{
    if (!e)
    {
        return Kind::Other;
    }
    refresh(e);
    return static_cast<Kind>(e->vr_cls_kind);
}

[[nodiscard]] inline bool is(const edict_t* e, Kind k)
{
    return kind(e) == k;
}

[[nodiscard]] inline bool isMonster(const edict_t* e)
{
    if (!e)
    {
        return false;
    }
    refresh(e);
    return (e->vr_cls_flags & kFlagMonster) != 0;
}

[[nodiscard]] inline bool isOgre(const edict_t* e)
{
    if (!e)
    {
        return false;
    }
    refresh(e);
    return (e->vr_cls_flags & kFlagOgre) != 0;
}

// A weapon lying about, thrown, or a map's weapon pickup.
[[nodiscard]] inline bool isGun(const edict_t* e)
{
    if (!e)
    {
        return false;
    }
    refresh(e);
    return (e->vr_cls_flags & kFlagGun) != 0;
}

// Those and the keys.
[[nodiscard]] inline bool isWeaponLike(const edict_t* e)
{
    if (!e)
    {
        return false;
    }
    refresh(e);
    return (e->vr_cls_flags & kFlagWeaponLike) != 0;
}

} // namespace qvr::entclass
