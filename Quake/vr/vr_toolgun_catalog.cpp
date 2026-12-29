// Static item and tool metadata is identical on each peer. Availability,
// QC lookups and spawning remain with the host.
#include "vr_toolgun_entries.hpp"
#include "vr_weapon_ids.h"
#include "vr_toolgun.hpp"
#include "vr_toolact.hpp"
#include "vr_box3d.hpp"

namespace qvr::toolgun::local
{
constexpr Spawnable spawnables[] = {
#define QVR_AD_SPAWN(section, label, classname, model, lift, rulesOnly, choice) \
    {section, label, classname, model, lift, nullptr, 0.f, 0, false, true, rulesOnly, choice}, // AD support
#define QVR_AD_SPAWN_MAP(section, label, classname, model, lift, choice, key, value, skin) \
    {section,                                                                              \
     label,                                                                                \
     classname,                                                                            \
     model,                                                                                \
     lift,                                                                                 \
     key,                                                                                  \
     value,                                                                                \
     skin,                                                                                 \
     false,                                                                                \
     true,                                                                                 \
     false,                                                                                \
     choice}, // AD: a map's own only in AD's maps; the toolgun's anywhere (vr_ad.cpp VR_AD_ToolgunSpawnsOutside)
// (an AD melee weapon's kind is its weapon flags: without them it is Quake VR's plain knight's sword)
#define QVR_AD_GUN(label, model, wid, choice, flags) \
    {"Weapons",                                      \
     label,                                          \
     "func_weapon_grabbable",                        \
     model,                                          \
     8.f,                                            \
     "weapon",                                       \
     wid,                                            \
     0,                                              \
     false,                                          \
     !QVR_STANDALONE_AD_GUN(wid),                    \
     false,                                          \
     choice,                                         \
     false,                                          \
     0,                                              \
     nullptr,                                        \
     "AD",                                           \
     0,                                              \
     flags}, // AD support

    {"Monsters", "Grunt", "monster_army", "progs/soldier.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Enforcer", "monster_enforcer", "progs/enforcer.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Rottweiler", "monster_dog", "progs/dog.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Zombie", "monster_zombie", "progs/zombie.mdl", 24.f, nullptr, 0.f, 0, false},
    // (nailed to the wall aimed at, as id's crucified ones: shoot it or throw something at it and it comes off, vr_crucified.cpp)
    {"Monsters",
     "Crucified Zombie",
     "monster_zombie",
     "progs/zombie.mdl",
     24.f,
     "spawnflags",
     1.f,
     0,
     false,
     false,
     false,
     -1,
     true,
     0,
     nullptr,
     nullptr,
     192,
     0.f,
     crucifiedWallOff},
    {"Monsters", "Knight", "monster_knight", "progs/knight.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Death Knight", "monster_hell_knight", "progs/hknight.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Ogre", "monster_ogre", "progs/ogre.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Scrag", "monster_wizard", "progs/wizard.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Fiend", "monster_demon1", "progs/demon.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Spawn", "monster_tarbaby", "progs/tarbaby.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Vore", "monster_shalrath", "progs/shalrath.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Monsters", "Shambler", "monster_shambler", "progs/shambler.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Props", "Wooden Crate", "vr_crate", "progs/vr_crate1.mdl", 0.f, nullptr, 0.f, 0, false},
    {"Props", "Large Crate", "vr_crate", "progs/vr_crate2.mdl", 0.f, "spawnflags", 1.f, 0, false},
    {"Props", "Barrel", "vr_barrel", "progs/vr_barrel.mdl", 16.f, nullptr, 0.f, 0, false},
    {"Props", "Explosive Box", "misc_explobox", "maps/b_explob.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Props", "Small Explosive Box", "misc_explobox2", "maps/b_exbox2.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Props", "Rock", "vr_debris_piece", "progs/vr_rock1.mdl", 0.f, nullptr, 0.f, 0, true},
    {"Props", "Brick", "vr_debris_piece", "progs/vr_brick1.mdl", 0.f, nullptr, 0.f, 0, true},
    // (func_weapon_grabbable, not weapon_axe: in AD's maps weapon_axe is AD's own pickup, which a hand can't take -
    // vr_ad.cpp adOwnedClashes; the scenes' give "Axe" and the toolgun want Quake VR's holdable axe in every map)
    {"Weapons", "Axe", "func_weapon_grabbable", "progs/v_axe.mdl", 8.f, "weapon", 2.f, 0, false},
    {"Weapons", "Crowbar", "func_weapon_grabbable", "progs/v_crowbar.mdl", 8.f, "weapon", 17.f, 0, false},
    {"Weapons", "Knight's Sword", "weapon_knight_sword", "progs/v_ksword.mdl", 8.f, nullptr, 0.f, 0, false},
    {"Weapons",
     "Death Knight's Sword",
     "weapon_hknight_sword",
     "progs/v_hksword.mdl",
     8.f,
     nullptr,
     0.f,
     0,
     false,
     false,
     false,
     -1,
     false,
     0,
     nullptr,
     nullptr,
     0,
     1.f}, // (QC QVR_WPNFLAG_USE_SECONDARY_AMMO: the hell knight's sword)
    {"Weapons", "Shotgun", "func_weapon_grabbable", "progs/v_shot.mdl", 8.f, "weapon", 4.f, 0, false},
    {"Weapons", "Super Shotgun", "func_weapon_grabbable", "progs/v_shot2.mdl", 8.f, "weapon", 5.f, 0, false},
    {"Weapons", "Nailgun", "func_weapon_grabbable", "progs/v_nail.mdl", 8.f, "weapon", 6.f, 0, false},
    {"Weapons", "Nail Pistol", "func_weapon_grabbable", "progs/v_nailpistol.mdl", 8.f, "weapon", 29.f, 0, false},
    {"Weapons", "Flare Gun", "func_weapon_grabbable", "progs/v_flaregun.mdl", 8.f, "weapon", 30.f, 0, false},
    {"Weapons", "Heavy Revolver", "func_weapon_grabbable", "progs/v_revolver.mdl", 8.f, "weapon", 31.f, 0, false},
    {"Weapons", "Super Nailgun", "func_weapon_grabbable", "progs/v_nail2.mdl", 8.f, "weapon", 7.f, 0, false},
    {"Weapons", "Grenade Launcher", "func_weapon_grabbable", "progs/v_rock.mdl", 8.f, "weapon", 8.f, 0, false},
    {"Weapons", "Rocket Launcher", "func_weapon_grabbable", "progs/v_rock2.mdl", 8.f, "weapon", 10.f, 0, false},
    {"Weapons", "Thunderbolt", "func_weapon_grabbable", "progs/v_light.mdl", 8.f, "weapon", 11.f, 0, false},
    {"Weapons", "Burst Rifle", "weapon_gruntgun", "progs/v_gruntgun.mdl", 8.f, nullptr, 0.f, 0, false},
    {"Weapons", "Enforcer's Rifle", "weapon_enfrifle", "progs/v_enfrifle.mdl", 8.f, nullptr, 0.f, 0, false},
    {"Weapons", "Chainsaw", "weapon_chainsaw", "progs/v_chainsaw.mdl", 8.f, nullptr, 0.f, 0, false},
    {"Weapons", "Drill", "weapon_drill", "progs/v_drill.mdl", 8.f, nullptr, 0.f, 0, false}, // (drillgun: vr_drill.cpp)
    {"Weapons", "Toolgun", "func_weapon_grabbable", "progs/v_toolgun.mdl", 8.f, "weapon", 19.f, 0, false},
    {"Items", "Health", "item_health", "maps/b_bh25.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Megahealth", "item_health", "maps/b_bh100.bsp", 0.f, "spawnflags", 2.f, 0, false},
    {"Items", "Green Armour", "item_armor1", "progs/armor.mdl", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Yellow Armour", "item_armor2", "progs/armor.mdl", 0.f, nullptr, 0.f, 1, false},
    {"Items", "Red Armour", "item_armorInv", "progs/armor.mdl", 0.f, nullptr, 0.f, 2, false},
    {"Items", "Shells", "item_shells", "maps/b_shell0.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Nails", "item_spikes", "maps/b_nail0.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Rockets", "item_rockets", "maps/b_rock0.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Cells", "item_cells", "maps/b_batt0.bsp", 0.f, nullptr, 0.f, 0, false},
    {"Items", "Quad Damage", "item_artifact_super_damage", "progs/quaddama.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Items", "Pentagram", "item_artifact_invulnerability", "progs/invulner.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Items", "Ring of Shadows", "item_artifact_invisibility", "progs/invisibl.mdl", 24.f, nullptr, 0.f, 0, false},
    {"Items", "Biosuit", "item_artifact_envirosuit", "progs/suit.mdl", 24.f, nullptr, 0.f, 0, false},
// The Fire tab (archive/ROUND22.md, "Torches and fires from the toolgun"): the map's lights with a flame, made live as entities
// (QC vr_spawn_live): a wall torch hung on the wall aimed at, the free-standing flames props that hang where placed until
// taken (QC VR_FlameProp_Setup); each with its light (vr_emissive.cpp's torch lights) and its crackle as on a map.
#define QVR_FIRE(label, classname, model, lift, wall, needs) \
    {"Fire", label, classname, model, lift, nullptr, 0.f, 0, false, false, false, -1, wall, needs},
    // clang-format off
    QVR_FIRE("Wall Torch", "light_torch_small_walltorch", "progs/flame.mdl", 14.f, true, 0)
    QVR_FIRE("Large Flame", "light_flame_large_yellow", "progs/flame2.mdl", 8.f, false, 0)
    QVR_FIRE("Small Flame", "light_flame_small_yellow", "progs/flame2.mdl", 8.f, false, 0)
    QVR_FIRE("White Flame", "light_flame_small_white", "progs/flame2.mdl", 8.f, false, 0)
    QVR_FIRE("Candle", "light_candle", "progs/candle.mdl", 10.f, false, 1)
    QVR_FIRE("Lantern", "light_lantern", "progs/lantern.mdl", 20.f, false, 1)
    QVR_FIRE("AD Short Brazier", "ad_light_flame_brazier_short", "progs/misc_brazshrt.mdl", 16.f, false, 2)
    QVR_FIRE("AD Tall Brazier", "ad_light_flame_brazier_tall", "progs/misc_braztall.mdl", 64.f, false, 2)
    QVR_FIRE("AD Flame Pyre", "ad_light_flame_pyre", "progs/misc_flame_big.mdl", 8.f, false, 2)
    QVR_FIRE("AD Long Wall Torch", "ad_light_torch_long_walltorch", "progs/misc_longtrch.mdl", 48.f, true, 2)
// clang-format on
#undef QVR_FIRE
#include "vr_ad_spawns.inc"     // AD support
#include "vr_ad_spawnitems.inc" // AD support
#include "vr_ad_spawnguns.inc"  // AD support: AD's soldiers' guns, after its upgrades (the Weapons tab's AD group)
#undef QVR_AD_SPAWN             // AD support
#undef QVR_AD_SPAWN_MAP         // AD support
#undef QVR_AD_GUN               // AD support
#include "vr_toolgun_packs.inc" // the expansions' entries and id's others (after these: the entries' numbers stay)

    // Keep new props after the packs to preserve existing toolgun indices.
    {"Explosives", "Dynamite Stick", "vr_debris_piece", "progs/vr_dynamite.mdl", 4.5f, nullptr, 0.f, 0, true},
    {"Explosives", "Dynamite Bundle", "vr_debris_piece", "progs/vr_dynbundle.mdl", 4.5f, nullptr, 0.f, 0, true},
};
constexpr int spawnableTotal = static_cast<int>(sizeof(spawnables) / sizeof(spawnables[0]));

bool isTwoPoint(int i)
{
    return i >= 0 && i < spawnableTotal && spawnables[i].twoPoint;
}
} // namespace qvr::toolgun::local
namespace qvr::toolgun
{
using namespace local;
constexpr const char* toolNames[]  = {"Spawn", "Remove", "Physgun", "Scale", "Joint", "Brush", "Liquid"};
constexpr const char* jointNames[] = {"Weld", "Ball", "Hinge", "Slider", "Rope", "Spring", "Unjoin"};
constexpr int unjoin = static_cast<int>(box3d::ToolJoint::Count); // vr_toolgun_joint's last: removes a prop's joints

// (toolsync) The tool actions each tool submits (vr_toolact.hpp: its one sync path). A new tool adds its row (counted
// below) and its actions' serve functions; vr_toolact_check checks each is served.
struct ToolOps
{
    Tool        tool;
    toolact::Op ops[4];
};
constexpr toolact::Op noOp = toolact::Op::Count;
// clang-format off
constexpr ToolOps toolOpsTable[] = {
    {Tool::Spawn,   {toolact::Op::Spawn, toolact::Op::Pick, toolact::Op::Armed, noOp}},
    {Tool::Remove,  {toolact::Op::Remove, noOp, noOp, noOp}},
    {Tool::Physgun, {toolact::Op::DragStart, toolact::Op::DragMove, toolact::Op::DragEnd, toolact::Op::UnfreezeAll}},
    {Tool::Scale,   {toolact::Op::Scale, noOp, noOp, noOp}},
    {Tool::Joint,   {toolact::Op::Joint, toolact::Op::Unjoin, noOp, noOp}},
    {Tool::Brush,   {toolact::Op::BrushCreate, toolact::Op::BrushChange, toolact::Op::BrushRemove, noOp}},
    {Tool::Liquid,  {toolact::Op::LiquidPour, noOp, noOp, noOp}},
};
// clang-format on
static_assert(sizeof(toolOpsTable) / sizeof(toolOpsTable[0]) == static_cast<int>(Tool::Count),
              "every tool lists the actions it submits (vr_toolact.hpp)");


int spawnableCount()
{
    return spawnableTotal;
}

const char* spawnableName(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].label : "";
}

const char* spawnableSection(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].section : "";
}

const char* spawnableModel(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].model : "";
}

int spawnableSkin(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].skin : 0;
}

bool spawnableAD(int i)
{
    return i >= 0 && i < spawnableTotal && spawnables[i].adOnly;
}
const char* spawnablePack(int i)
{
    if (i < 0 || i >= spawnableTotal)
    {
        return "";
    }
    return spawnables[i].adOnly ? "AD" : spawnables[i].pack ? spawnables[i].pack : "";
}
int spawnableDebugChoice(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].debugChoice : -1;
}
const char* spawnableClass(int i)
{
    return i >= 0 && i < spawnableTotal ? spawnables[i].classname : "";
}

const char* toolName(int tool)
{
    return tool >= 0 && tool < static_cast<int>(Tool::Count) ? toolNames[tool] : "";
}

int jointCount()
{
    return unjoin + 1;
}

const char* jointName(int joint)
{
    return joint >= 0 && joint <= unjoin ? jointNames[joint] : "";
}

int toolCount()
{
    return static_cast<int>(Tool::Count);
}

int toolOps(int tool, toolact::Op* out, int max)
{
    int n = 0;
    for (const ToolOps& row : toolOpsTable)
    {
        if (static_cast<int>(row.tool) != tool)
        {
            continue;
        }
        for (const toolact::Op op : row.ops)
        {
            if (op != toolact::Op::Count && n < max)
            {
                out[n++] = op;
            }
        }
    }
    return n;
}


} // namespace qvr::toolgun
