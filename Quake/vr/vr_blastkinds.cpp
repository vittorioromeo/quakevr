// vr_blastkinds.cpp -- the explosions' kinds and the walls' materials (geomodkinds); see vr_blastkinds.hpp.

#include "q_types.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "Zancle/Math/MinMax.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_blastkinds.hpp"

namespace qvr::blastcarve
{
namespace
{

// The inflictors' classnames: the kind when a player owns it, and when anything else does (a monster, the world).
struct KindByClass
{
    const char* classname;
    Kind        player, other;
};
// clang-format off
constexpr KindByClass kindsByClass[] = {
    {"missile",           Kind::Rocket,      Kind::EnemyRocket}, // (W_FireRocket; hipnotic's, the armagon's, the gremlins')
    {"multirocket",       Kind::Rocket,      Kind::EnemyRocket}, // (rogue's multi-rockets)
    {"dw_missile",        Kind::Rocket,      Kind::EnemyRocket}, // (Dwell's)
    {"grenade",           Kind::Grenade,     Kind::OgreGrenade}, // (W_FireGrenade; MG3's demon dogs' too)
    {"multigrenade",      Kind::Grenade,     Kind::OgreGrenade},
    {"minigrenade",       Kind::Grenade,     Kind::OgreGrenade},
    {"proximity_grenade", Kind::Grenade,     Kind::OgreGrenade},
    {"ogre_grenade",      Kind::OgreGrenade, Kind::OgreGrenade},
    {"ogre_missile",      Kind::OgreGrenade, Kind::OgreGrenade}, // (MG3's ogres)
    {"shal_missile",      Kind::VoreBall,    Kind::VoreBall},
    {"plasma",            Kind::Plasma,      Kind::Plasma},      // (rogue's plasma gun)
    {"explo_box",         Kind::Barrel,      Kind::Barrel},
    {"vr_fueltank",       Kind::Barrel,      Kind::Barrel},
    {"proj_rocket",       Kind::AdRocket,    Kind::AdRocket},    // AD support (ad_Launch_Missile, ad_Launch_HomingMissile)
    {"proj_grenade",      Kind::AdGrenade,   Kind::AdGrenade},   // AD support (ad_Launch_Grenade)
    {"proj_plasma",       Kind::AdPlasma,    Kind::AdPlasma},    // AD support
};

constexpr const char* kindNames[] = {"rocket", "grenade", "plasma", "enemy rocket", "ogre grenade", "vore ball", "barrel",
                                     "ad rocket", "ad grenade", "ad plasma", "ad other", "other"};
static_assert(sizeof(kindNames) / sizeof(kindNames[0]) == static_cast<int>(Kind::Count));

// clang-format on
[[nodiscard]] float nonNegative(const cvar_t& c)
{
    return za::max(0.f, c.value);
}

} // namespace

const char* kindName(Kind k)
{
    const int i = static_cast<int>(k);
    return i >= 0 && i < static_cast<int>(Kind::Count) ? kindNames[i] : "?";
}

Kind kindOf(const edict_t* inflictor, bool ad)
{
    const Kind unknown = ad ? Kind::AdOther : Kind::Other;
    if (!inflictor || inflictor->free)
    {
        return unknown;
    }
    const char* name = PR_GetString(inflictor->v.classname);
    for (const KindByClass& k : kindsByClass)
    {
        if (!q_strcasecmp(name, k.classname))
        {
            const edict_t* owner  = inflictor->v.owner ? PROG_TO_EDICT(inflictor->v.owner) : nullptr;
            const bool     player = owner && (static_cast<int>(owner->v.flags) & FL_CLIENT);
            return player ? k.player : k.other;
        }
    }
    return unknown;
}

float kindStrength(Kind k)
{
    switch (k)
    {
        case Kind::Rocket:
            return nonNegative(vr_blastkind_rocket);
        case Kind::Grenade:
            return nonNegative(vr_blastkind_grenade);
        case Kind::Plasma:
            return nonNegative(vr_blastkind_plasma);
        case Kind::EnemyRocket:
            return nonNegative(vr_blastkind_enemy_rocket);
        case Kind::OgreGrenade:
            return nonNegative(vr_blastkind_ogre_grenade);
        case Kind::VoreBall:
            return nonNegative(vr_blastkind_vore);
        case Kind::Barrel:
            return nonNegative(vr_blastkind_barrel);
        case Kind::AdRocket:
            return nonNegative(vr_blastkind_ad_rocket); // AD support
        case Kind::AdGrenade:
            return nonNegative(vr_blastkind_ad_grenade); // AD support
        case Kind::AdPlasma:
            return nonNegative(vr_blastkind_ad_plasma); // AD support
        case Kind::AdOther:
            return nonNegative(vr_blastkind_ad_other); // AD support
        case Kind::Other:
        case Kind::Count:
            break;
    }
    return nonNegative(vr_blastkind_other);
}

} // namespace qvr::blastcarve
