// vr_blastkinds.cpp -- the explosions' kinds and the walls' materials (geomodkinds); see vr_blastkinds.hpp.

#include "q_types.h"
#include "common.h"
#include "progs.h"
#include "server.h"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/String/StringView.hpp"
#include "cvars/vr_cvars_misc_b.hpp"
#include "vr_files.hpp"
#include "vr_blastkinds.hpp"
#include "vr_geomodtex.hpp"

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

// The walls' materials by their textures' names (globs, any case; the first match wins, so the more particular first).
// id1's names and the common ones of custom maps' sets; extend freely.
struct MaterialPattern
{
    const char* glob;
    Material    m;
};
constexpr MaterialPattern materialPatterns[] = {
    {"*wood*", Material::Wood},   {"*crate*", Material::Wood},   {"*plank*", Material::Wood},  {"*bark*", Material::Wood},
    {"*dirt*", Material::Dirt},   {"*ground*", Material::Dirt},  {"*grass*", Material::Dirt},  {"*mud*", Material::Dirt},
    {"*sand*", Material::Dirt},   {"*swamp*", Material::Dirt},   {"*earth*", Material::Dirt},  {"*soil*", Material::Dirt},
    {"*gravel*", Material::Dirt},
    {"*rock*", Material::Rock},   {"*cliff*", Material::Rock},   {"*cave*", Material::Rock},
    {"*brick*", Material::Brick}, {"city*", Material::Brick},
    {"*stone*", Material::Stone}, {"*marb*", Material::Stone},   {"church*", Material::Stone}, {"altar*", Material::Stone},
    {"*tile*", Material::Stone},  {"grave*", Material::Stone},   {"*cobble*", Material::Stone},{"*concrete*", Material::Stone},
    {"*cement*", Material::Stone},{"*block*", Material::Stone},  {"wizwall*", Material::Stone},
    {"*metal*", Material::Metal}, {"met*", Material::Metal},     {"wizmet*", Material::Metal}, {"tech*", Material::Metal},
    {"comp*", Material::Metal},   {"plat*", Material::Metal},    {"*rivet*", Material::Metal}, {"*steel*", Material::Metal},
    {"*iron*", Material::Metal},  {"*grate*", Material::Metal},  {"door*", Material::Metal},   {"dr0*", Material::Metal},
    {"slip*", Material::Metal},   {"*pipe*", Material::Metal},   {"twall*", Material::Metal},  // (id1's tech walls)
};
// clang-format on

constexpr const char* materialNames[] = {"unknown", "metal", "stone", "brick", "rock", "wood", "dirt"};
static_assert(sizeof(materialNames) / sizeof(materialNames[0]) == static_cast<int>(Material::Count));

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

const char* materialName(Material m)
{
    const int i = static_cast<int>(m);
    return i >= 0 && i < static_cast<int>(Material::Count) ? materialNames[i] : "?";
}

Material materialOf(const char* texture)
{
    return materialOf(texture, geomodtex::marksOf(texture));
}

Material materialOf(const char* texture, const geomodtex::Marks& marks)
{
    const int marked = marks.material;
    return marked >= 0 && marked < static_cast<int>(Material::Count) ? static_cast<Material>(marked) : namedMaterial(texture);
}

Material namedMaterial(const char* texture)
{
    if (!texture || !*texture)
    {
        return Material::Unknown;
    }
    // An animation's frames ("+0slip", "+atech") and the alternate set ("-0..."): the name after the prefix.
    if ((texture[0] == '+' || texture[0] == '-') && texture[1])
    {
        texture += 2;
    }
    const za::StringView name{texture};
    for (const MaterialPattern& p : materialPatterns)
    {
        if (files::globMatch(za::StringView{p.glob}, name))
        {
            return p.m;
        }
    }
    return Material::Unknown;
}

float materialScale(Material m)
{
    if (vr_blastmat.value == 0.f)
    {
        return 1.f;
    }
    switch (m)
    {
        case Material::Metal:
            return nonNegative(vr_blastmat_metal);
        case Material::Stone:
            return nonNegative(vr_blastmat_stone);
        case Material::Brick:
            return nonNegative(vr_blastmat_brick);
        case Material::Rock:
            return nonNegative(vr_blastmat_rock);
        case Material::Wood:
            return nonNegative(vr_blastmat_wood);
        case Material::Dirt:
            return nonNegative(vr_blastmat_dirt);
        case Material::Unknown:
        case Material::Count:
            break;
    }
    return 1.f;
}

} // namespace qvr::blastcarve
