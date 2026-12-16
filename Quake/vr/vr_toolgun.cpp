// vr_toolgun.cpp -- the toolgun (vr_toolgun.hpp; docs/vr-port/TOOLGUN.md; QC vr_toolgun.qc): a debug and sandbox tool
// held as a pistol, as Garry's Mod's. Its hand's trigger uses the tool chosen on its panel (vr_toolgun_tool) on what it
// points at:
//   Spawn    a ghost of the thing chosen (the panel's grid, or what the picker shot) where the gun points; the trigger
//            makes it there (its spawn function, as a map would: box3d::spawnClass);
//   Remove   what it points at glows red; the trigger removes it (QC VR_Toolgun_Remove: as the scene's cleanup does);
//   Physgun  the trigger held drags what it points at at its distance (a prop pinned: a kinematic body following the
//            beam, pushing the others; a monster or a pickup moved), let go it falls (thrown by the beam's swing); the
//            other hand's trigger meanwhile freezes it there (pinned until the physgun takes it again);
//   Scale    a prop's box drawn with handles on its faces and corners: aim at one, hold the trigger and pull or push it
//            (proportionally, or along that face's axis with Proportional off);
//   Joint    two props shot one after the other are joined (box3d::addToolJoint: a weld, a ball, a hinge, a slider, a
//            rope, a spring); Unjoin removes a prop's joints.
// While the physgun holds something both sticks are its, no button needed (the gun's stick: forward and back, and turns
// it about vr_toolgun_turn_axis; the other: up, down and sideways); no walking or turning meanwhile (vr_input.cpp), and
// neither stick's press does anything. It also turns with the gun's hand (vr_toolgun_physgun_wrist); X/A held snaps its
// angles to vr_toolgun_snap (kept when let go). X/A held on the toolgun's hand also scales the aimed prop (the gun's
// stick, up and down). The spawn tool takes no stick at all: you walk with one and turn with the other as ever. With
// its ghost showing, A/X held in the other hand moves it (its offsets, 1:1 with that hand's translation along the
// gun's level way; its place at the press is kept and only the hand's movement from then on counts, its rotation does
// nothing), and A/X held in the gun's hand turns it (its yaw, from that hand's way, not its pitch or twist); while a
// ghost is held that hand's jump and the hook's unreel are quiet. The gun's stick press switches to the next tool
// (X/A held: the one before). B/Y opens and closes its panel over the gun (vr_toolgun_panel.cpp). Single player: the
// listen server's edicts, changed between its frames (as a console command does).

#include "Zancle/Vocabulary/Optional.hpp"
#include "vr_toolgun_local.hpp"
#include "q_types.h"

#include "vr_hand.hpp"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>
#include <glm/vec4.hpp>
#include <glm/mat3x3.hpp>
#include <glm/geometric.hpp>
#include <glm/trigonometric.hpp>
#include <glm/gtc/quaternion.hpp>
#include "q_stdinc.h" /* (the C library its included pieces call) */
#include "q_limits.h"
#include "q_items.h"
#include "strl_fn.h"
#include "common.h"
#include "mathlib.h"
#include "cvar.h"
#include "protocol.h"
#include "cmd.h"
#include "pr_comp.h"
#include "progs.h"
#include "server.h"
#include "console.h"
#include "render.h"
#include "gl_model.h"
#include "world.h"

#include "host.h"
#include "vr_hands.hpp"
#include "vr_posing.hpp"
#include "vr_agaltammo.hpp"
#include "vr_agpose_shared.h"
#include "vr_mem.hpp"
#include "vr_testkit.hpp"
#include "vr_toolgun.hpp"
#include "vr_toolgun_icons.hpp"
#include "vr_climbrope.hpp"
#include "vr_permanent.hpp"
#include "vr_ladders.hpp"
#include "vr_toolgun_brush.hpp"

#include "vr_ad.hpp" // AD support
#include "vr_backend.hpp"
#include "vr_agarmor.hpp"
#include "vr_beastarmour.hpp"
#include "vr_box3d.hpp"
#include "vr_brushes.hpp"
#include "vr_bullettime.hpp"
#include "cvars/vr_cvars_agarmor.hpp"
#include "cvars/vr_cvars_misc_a.hpp"
#include "cvars/vr_cvars_misc_c.hpp"
#include "cvars/vr_cvars_toolgun.hpp"
#include "cvars/vr_cvars_rope.hpp"

#include "vr_held.hpp"
#include "vr_lines.hpp"
#include "vr_main.hpp"
#include "vr_progs.hpp"
#include "vr_protocol.hpp"
#include "vr_text3d.hpp"
#include "vr_toolact.hpp"
#include "vr_throw.hpp"
#include "vr_units.hpp"

#include "Zancle/Base/Exchange.hpp"
#include "Zancle/Base/Memcpy.hpp"
#include "Zancle/Base/Memset.hpp"
#include "Zancle/Base/SizeT.hpp"
#include "Zancle/Base/Strchr.hpp"
#include "Zancle/Base/Strcmp.hpp"
#include "Zancle/Base/Strlen.hpp"
#include "Zancle/Base/Strncmp.hpp"
#include "Zancle/Base/Strstr.hpp"
#include "Zancle/Container/InPlaceVector.hpp"
#include "Zancle/Container/Vector.hpp"
#include "Zancle/Math/Atan2.hpp"
#include "Zancle/Math/Clamp.hpp"
#include "Zancle/Math/Cos.hpp"
#include "Zancle/Math/Fabs.hpp"
#include "Zancle/Math/MinMax.hpp"
#include "Zancle/Math/Remainder.hpp"
#include "Zancle/Math/Round.hpp"
#include "Zancle/Math/Sin.hpp"
#include "Zancle/Math/Sqrt.hpp"


#include <stdio.h>
#include "vr_geom.hpp"
#include "vr_toolgun_geometry.hpp"
#include "vr_trace_server.hpp"
#include "vr_api_progs.h"
#include "vr_api_phys.h"   // (VR_GeomodClipEntity)
#include "vr_api_render.h" // (VR_IsRuntimeBrushModel)

using namespace qvr;
using namespace qvr::progs;
using namespace qvr::toolgun::local;
using qvr::toolgun::Tool;

namespace qvr::toolgun::local
{

// A wall torch's origin (its cup) off its wall: id's maps hang theirs 6-12 units off it (e1m2's), most about 10.

// A crucified zombie's origin: on its wall's face (id's QUAKED note: its box 12 units back into the wall).
constexpr float crucifiedWallOff = 0.f;

// ---------------------------------------------------------------------------------------------------------------------
// The spawn list (the panel's Spawn grid): what is made, how it looks as a ghost, how high above the floor
// its origin stands (the box's bottom below it), and a float field set before its spawn function.

struct Spawnable
{
    const char* section{};
    const char* label{};
    const char* classname{};
    const char* model{};
    float       lift{};
    const char* key{};
    float       value{};
    int         skin{};
    bool        setModel{};       // the model is given to its spawn function (a rock's, a brick's)
    bool        adOnly{false};    // AD support
    bool        rulesOnly{false}; // AD support
    int         debugChoice{-1};  // AD support
    bool        wall{false};      // hung on the wall it is aimed at, facing out of it (a wall torch: ghostPoint)
    int needs{0}; // 1: made only while its model is there (an expansion's); 2: AD's (its lights): while AD's data is
                  // mounted, in any game;
                  // 3: only in Dawn of the Machine's campaign (its upgrades: vr_toolgun_packs.inc)
    const char* probe{nullptr};   // the file `needs` 1 looks for (nullptr: the model)
    const char* pack{nullptr};    // the pack's group on the panel, from a fresh page (nullptr: id's and Quake VR's own)
    int         frame{0};         // the ghost's frame (a placed corpse's)
    float       weaponFlags{0.f}; // func_weapon_grabbable's "weaponflags" (AD support: an AD melee weapon's kind)
    float       wallOff{wallStandoff}; // `wall`: its origin this far out from the wall (a crucified zombie's on it: 0)
    bool twoPoint{false}; // (tworope) a rope or a pole strung between two points shot in turn (vr_toolgun_tworope.inc)
};

// AD's backpacks: the toolgun makes them in any map (his decision; vr_ad.cpp VR_AD_ToolgunSpawnsOutside), a map's own
// only in AD's maps.
[[nodiscard]] constexpr bool adBackpack(const char* classname)
{
    const char* const prefix = "ad_item_backpack";
    for (int i = 0; prefix[i]; i++)
    {
        if (classname[i] != prefix[i])
        {
            return false;
        }
    }
    return true;
}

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
     true,                                           \
     false,                                          \
     choice,                                         \
     false,                                          \
     0,                                              \
     nullptr,                                        \
     nullptr,                                        \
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

// Whether a model's file is on the search path: a variant's name ("<file>#melee", "#gun<n>", "#vr", "#rag": made by
// the engine from the file when loaded, not a file of its own) looks for its file (the DoE Phantom Sword's
// "progs/sword.mdl#melee" was greyed with Rogue's data mounted).
[[nodiscard]] bool modelFileExists(const char* model)
{
    const char* tag = ZA_STRCHR(model, '#');
    if (!tag)
    {
        return COM_FileExists(model, nullptr);
    }
    char            file[MAX_QPATH];
    const za::SizeT n = static_cast<za::SizeT>(tag - model);
    if (n >= sizeof(file))
    {
        return false;
    }
    ZA_MEMCPY(file, model, n);
    file[n] = '\0';
    return COM_FileExists(file, nullptr);
}

// Whether an entry can be made now: AD's while AD's data is in play (ad::spawnAvailable), an expansion's while its
// model is there, AD's lights in any game while AD's data is mounted (vr_ad.cpp toolgunAnywhereClasses: its model and
// crackle read from AD's folder). Each is made by the spawn tool where it says yes: vr_toolgun_spawn_test every.
[[nodiscard]] bool entryAvailable(const Spawnable& s)
{
    if ((s.adOnly && adBackpack(s.classname)) || s.needs == 2) // (any map, AD's data permitting)
    {
        return (VR_AD_RulesOn() || vr_ad_mounted.value != 0.f) && modelFileExists(s.model);
    }
    if (s.adOnly && !ad::spawnAvailable(s.model, s.rulesOnly))
    {
        return false;
    } // AD support
    if (s.needs == 3)
    {
        return vr_campaign.value == 5.f;
    } // (QC MG3_Campaign)
    return s.needs == 0 || (modelFileExists(s.model) && (!s.probe || modelFileExists(s.probe)));
}

// Why entryAvailable says no (for the console: vr_toolgun_spawnlist, a selection refused), "" when it is available.
[[nodiscard]] const char* unavailableWhy(const Spawnable& s)
{
    if (entryAvailable(s))
    {
        return "";
    }
    if (s.adOnly)
    {
        return "Arcane Dimensions' data not in play here (vr_ad_mounted, its rules, Additional Content)";
    }
    if (s.needs == 2)
    {
        return "Arcane Dimensions not installed (its data not mounted: vr_ad_mounted)";
    }
    if (s.needs == 3)
    {
        return "only in Dawn of the Machine's campaign";
    }
    const char* missing = !modelFileExists(s.model) ? s.model : s.probe ? s.probe : s.model;
    return va("%s is not on the search path (its pack's data missing or not mounted: vr_pack_status)", missing);
}

constexpr const char* toolNames[]  = {"Spawn", "Remove", "Physgun", "Scale", "Joint", "Brush"};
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
    {Tool::Spawn,   {toolact::Op::Spawn, toolact::Op::Pick, noOp, noOp}},
    {Tool::Remove,  {toolact::Op::Remove, noOp, noOp, noOp}},
    {Tool::Physgun, {toolact::Op::DragStart, toolact::Op::DragMove, toolact::Op::DragEnd, toolact::Op::UnfreezeAll}},
    {Tool::Scale,   {toolact::Op::Scale, noOp, noOp, noOp}},
    {Tool::Joint,   {toolact::Op::Joint, toolact::Op::Unjoin, noOp, noOp}},
    {Tool::Brush,   {toolact::Op::BrushCreate, toolact::Op::BrushChange, toolact::Op::BrushRemove, noOp}},
};
// clang-format on
static_assert(sizeof(toolOpsTable) / sizeof(toolOpsTable[0]) == static_cast<int>(Tool::Count),
              "every tool lists the actions it submits (vr_toolact.hpp)");


// The Armed Humanoid page's armour, infection and elite, and the Monsters page's armour on a beast: the seat's choice,
// carried in its Spawn action (toolsync: the server reads none of the seat's settings).
struct ArmourChoice
{
    float armour{0.f}, pieces{0.f}, infected{0.f}, elite{0.f};
    float beastArmour{5.f}, beastPieces{0.f};
    bool  altAmmo{false}; // (altammo) its weapons loaded with their alternative ammo: the Spawn action's spawnAltAmmo
};

[[nodiscard]] ArmourChoice armourNow()
{
    ArmourChoice ac;
    ac.armour      = vr_toolgun_armed_armor.value;
    ac.pieces      = vr_toolgun_armed_pieces.value;
    ac.infected    = vr_toolgun_armed_infected.value;
    ac.elite       = vr_toolgun_armed_elite.value;
    ac.beastArmour = vr_toolgun_beast_armor.value;
    ac.beastPieces = vr_toolgun_beast_pieces.value;
    ac.altAmmo     = vr_toolgun_armed_altammo.value != 0.f;
    return ac;
}

// vr_toolgun_spawn_trace [entry] [frames]: an entry (the panel's choice) made ahead of the player, its state printed
// the frame it is made and the next frames (the server's model, scale, box, origin, offset; the client's model and
// scale), then removed.
struct SpawnTrace
{
    int seat{};
    int entry{-1};
    int num{0};
    int frame{0};
    int frames{0};
};
// seat-shared: a debug readout (one at a time)
SpawnTrace spawnTrace;

// Texts handed out by pointer (stateLine, the gun's screen): valid until the same function's next call.
struct Readouts
{
    char state[192];
    char screen[96];
    char label[64];
};
// seat-shared: a debug readout (one at a time)
Readouts readouts;


[[nodiscard]] int jointKind()
{
    const int own = firstSeat() || tg().joint < 0 ? static_cast<int>(vr_toolgun_joint.value) : tg().joint;
    return za::clamp(own, 0, unjoin);
}

void copyText(char* dst, za::SizeT size, const char* src)
{
    q_strlcpy(dst, src ? src : "", size);
}

void select(int i)
{
    if (i < 0 || i >= spawnableTotal)
    {
        tg().sel = {};
        return;
    }
    const Spawnable& s = spawnables[i];
    if (!entryAvailable(s))
    {
        Con_Printf("toolgun: %s unavailable: %s\n", s.label, unavailableWhy(s));
        tg().sel = {};
        return;
    }
    Selection& sel = tg().sel;
    sel            = {};
    sel.valid      = true;
    sel.entry      = i;
    copyText(sel.label, sizeof(sel.label), s.label);
    copyText(sel.classname, sizeof(sel.classname), s.classname);
    copyText(sel.model, sizeof(sel.model), s.model);
    copyText(sel.key, sizeof(sel.key), s.key);
    sel.value       = s.value;
    sel.lift        = s.lift;
    sel.skin        = s.skin;
    sel.frame       = s.frame;
    sel.setModel    = s.setModel;
    sel.wall        = s.wall;
    sel.wallOff     = s.wallOff;
    sel.weaponFlags = s.weaponFlags;
    sel.twoPoint    = s.twoPoint;
    tg().picking    = false;
    tg().twoSet     = false; // (tworope: another tile cancels a first point)
}

// ---------------------------------------------------------------------------------------------------------------------
// Armed humanoids (the panel's Armed Humanoid page; QC vr_armedmon_ui.qc; docs/vr-port/ARMED_MONSTERS.md): the armed
// monsters' table's rows (the kinds) and the weapons each may hold, asked of QC once a map (and again when AD's data
// comes or goes); the choice made of vr_toolgun_armed_kind, _weapon and _weapon2; its ghost's held weapons (QC
// VR_AM_UiGhost: the layer's own pose of them on the body standing).

constexpr int   armedMaxKinds   = 8;
constexpr int   armedMaxWeapons = 96;
constexpr int   armedMaxInfect  = 16;
constexpr int   armedCodeTop    = 128;  // the "weapon" keys asked: 1..127 (QC VR_AG_Decode's codes; 120 the last now)
constexpr float armedLift       = 24.f; // (the armed entries' lift: a monster's)

struct ArmedKind
{
    char name[32]{};
    char spawn[48]{}; // its spawn function (monster_vr_grunt)
    char model[64]{}; // its gunless model
    int  frame{0};    // its stand frame (the ghost's)
};

struct ArmedWeapon
{
    int  code{0};
    int  fits[armedMaxKinds]{}; // QC VR_AM_UiWeapon's for each kind: 0 not; 1 + 2 one-handed + 4 * its class
    char name[40]{};
    char model[64]{}; // the model it is drawn with in a hand (armedWeaponModel: found when first asked)
    bool modelAsked{false};
};

struct ArmedCatalogue
{
    bool        valid{false};
    int         generation{0}; // counts the rebuilds (the panel's lists follow)
    char        map[64]{};     // made for this map, these progs, AD's data in or out
    const void* progs{nullptr};
    float       ad{-1.f};
    float       knight{-1.f};  // (vr_agknight as listed: the knight's kind listed only with it on)
    float       dknight{-1.f}; // (vr_agdknight as listed: the death knight's likewise)
    int         kindCount{0};
    ArmedKind   kinds[armedMaxKinds];
    za::InPlaceVector<ArmedWeapon, armedMaxWeapons> weapons; // by class (melee first), then code
    int                                             infectCount{0};
    char                                            infect[armedMaxInfect][24]{}; // QC's VR_INFECT_ROWS' names
};


ArmedCatalogue armedCat; // seat-shared: QC's catalogue of armed monsters (the progs' data)

// The catalogue made again when the map, the progs or AD's data changed (the host frame, a game running).
void armedRefresh()
{
    ArmedCatalogue& c = armedCat;
    if (!sv.active)
    {
        c.valid = false;
        return;
    }
    const float ad = vr_ad_mounted.value;
    if (c.valid && c.progs == sv.qcvm.progs && c.ad == ad && c.knight == vr_agknight.value &&
        c.dknight == vr_agdknight.value && !ZA_STRCMP(c.map, sv.name))
    {
        return;
    }
    const progs::ServerVm vm;
    const func_t          count      = findFunction("VR_AM_UiCount");
    const func_t          kindName   = findFunction("VR_AM_UiKindName");
    const func_t          kindSpawn  = findFunction("VR_AM_UiKindSpawn");
    const func_t          kindModel  = findFunction("VR_AM_UiKindModel");
    const func_t          kindFrame  = findFunction("VR_AM_UiKindFrame");
    const func_t          weapon     = findFunction("VR_AM_UiWeapon");
    const func_t          weaponName = findFunction("VR_AM_UiWeaponName");
    c.valid                          = true;
    c.generation++;
    c.progs   = sv.qcvm.progs;
    c.ad      = ad;
    c.knight  = vr_agknight.value;
    c.dknight = vr_agdknight.value;
    copyText(c.map, sizeof(c.map), sv.name);
    c.kindCount = za::clamp(static_cast<int>(progs::qcFloat(count)), 0, armedMaxKinds);
    for (int k = 0; k < c.kindCount; k++)
    {
        ArmedKind& r = c.kinds[k];
        progs::qcText(r.name, sizeof(r.name), kindName, static_cast<float>(k));
        progs::qcText(r.spawn, sizeof(r.spawn), kindSpawn, static_cast<float>(k));
        progs::qcText(r.model, sizeof(r.model), kindModel, static_cast<float>(k));
        r.frame = static_cast<int>(progs::qcFloat(kindFrame, static_cast<float>(k)));
    }
    const func_t infectCount = findFunction("VR_Infect_UiCount");
    const func_t infectName  = findFunction("VR_Infect_UiName");
    c.infectCount            = za::clamp(static_cast<int>(progs::qcFloat(infectCount)), 0, armedMaxInfect);
    for (int i = 0; i < c.infectCount; i++)
    {
        progs::qcText(c.infect[i], sizeof(c.infect[i]), infectName, static_cast<float>(i));
    }
    c.weapons.clear();
    for (int code = 1; code < armedCodeTop && c.weapons.size() < c.weapons.capacity(); code++)
    {
        ArmedWeapon w;
        w.code   = code;
        bool any = false;
        for (int k = 0; k < c.kindCount; k++)
        {
            w.fits[k] = static_cast<int>(progs::qcFloat(weapon, static_cast<float>(k), static_cast<float>(code)));
            any       = any || w.fits[k] != 0;
        }
        if (!any)
        {
            continue;
        }
        progs::qcText(w.name, sizeof(w.name), weaponName, static_cast<float>(code));
        // Its place: after the weapons of a lower class (VR_AG_CLASS_*: melee, guns, launchers, streams, bursts).
        const auto classOf = [&](const ArmedWeapon& x)
        {
            int f = 0;
            for (int k = 0; k < c.kindCount && !f; k++)
            {
                f = x.fits[k];
            }
            return f / 4;
        };
        c.weapons.pushBack(w);
        for (int i = static_cast<int>(c.weapons.size()) - 1; i > 0 && classOf(c.weapons[i - 1]) > classOf(c.weapons[i]); i--)
        {
            const ArmedWeapon t = c.weapons[i - 1];
            c.weapons[i - 1]    = c.weapons[i];
            c.weapons[i]        = t;
        }
    }
}

[[nodiscard]] const ArmedWeapon* armedWeaponOf(int code)
{
    for (const ArmedWeapon& w : armedCat.weapons)
    {
        if (w.code == code)
        {
            return &w;
        }
    }
    return nullptr;
}

// The model weapon `code` is drawn with in a hand (QC VR_AM_UiGhost's prop, made on the first kind that holds it and
// removed): asked of QC once per catalogue ("": no such weapon, or no game running). The Rig Studio's class of a weapon
// (a pole weapon is one by its model's slot, as QC's VR_AGK_Class finds it; rigspear).
[[nodiscard]] const char* armedWeaponModel(int code)
{
    ArmedWeapon* w = nullptr;
    for (ArmedWeapon& x : armedCat.weapons)
    {
        w = x.code == code ? &x : w;
    }
    if (!w || !sv.active)
    {
        return "";
    }
    if (!w->modelAsked)
    {
        w->modelAsked = true;
        int kind      = 0;
        while (kind < armedCat.kindCount && !w->fits[kind])
        {
            kind++;
        }
        if (kind < armedCat.kindCount)
        {
            const progs::ServerVm vm;
            const func_t          ghost = findFunction("VR_AM_UiGhost");
            const func_t          model = findFunction("VR_AM_UiGhostModel");
            if (ghost && model && progs::qcFloat(ghost, static_cast<float>(kind), static_cast<float>(code), 0.f) >= 1.f)
            {
                progs::qcText(w->model, sizeof(w->model), model, 0.f);
            }
        }
    }
    return w->model;
}

[[nodiscard]] int armedFits(int kind, int code)
{
    const ArmedWeapon* w = armedWeaponOf(code);
    return w && kind >= 0 && kind < armedMaxKinds ? w->fits[kind] : 0;
}

// It may go in a pair (QC VR_AG_Pairable: a one-handed melee weapon, or a gun not too big to dual wield).
[[nodiscard]] bool armedOneHanded(int kind, int code)
{
    return (armedFits(kind, code) & 2) != 0;
}

// The two held one in each hand (QC VR_AM_UiPairs, VR_AG_PairsFor): both pair, and both melee, both guns, or a gun in
// the right hand and a one-handed blade in the left (a gun and an axe: QC vr_ag_gunaxe, as the replacements' own).
[[nodiscard]] bool armedPairs(int kind, int code, int code2)
{
    const int  f1 = armedFits(kind, code), f2 = armedFits(kind, code2);
    const bool m1 = (f1 >> 2) == VR_AG_CLASS_MELEE, m2 = (f2 >> 2) == VR_AG_CLASS_MELEE;
    return code > 0 && code2 > 0 && (f1 & 2) && (f2 & 2) && (m1 == m2 || (!m1 && m2));
}

[[nodiscard]] const char* armedCodeName(int code)
{
    if (code == 0)
    {
        return "Random from Pool";
    }
    if (code < 0)
    {
        return "Unarmed";
    }
    const ArmedWeapon* w = armedWeaponOf(code);
    return w ? w->name : "?";
}

// The ghost's held weapons made again for the choice (the host frame).
void armedGhostRefresh()
{
    const Selection& sel = tg().sel;
    ArmedGhost&      g   = gh().armed;
    if (!sel.armed || !armedCat.valid || !sv.active)
    {
        return;
    }
    if (g.generation == armedCat.generation && g.kind == sel.kind && g.code == sel.value && g.code2 == sel.value2)
    {
        return;
    }
    g            = {};
    g.generation = armedCat.generation;
    g.kind       = sel.kind;
    g.code       = sel.value;
    g.code2      = sel.value2;
    const progs::ServerVm vm;
    const func_t          ghost  = findFunction("VR_AM_UiGhost");
    const func_t          model  = findFunction("VR_AM_UiGhostModel");
    const func_t          origin = findFunction("VR_AM_UiGhostOrigin");
    const func_t          angles = findFunction("VR_AM_UiGhostAngles");
    g.count = za::clamp(static_cast<int>(progs::qcFloat(ghost, static_cast<float>(sel.kind), sel.value, sel.value2)), 0, 2);
    for (int h = 0; h < g.count; h++)
    {
        progs::qcText(g.model[h], sizeof(g.model[h]), model, static_cast<float>(h));
        g.origin[h] = progs::qcVec(origin, static_cast<float>(h));
        g.angles[h] = progs::qcVec(angles, static_cast<float>(h));
    }
}

// The choice made of the cvars (each made one the kind can have first: a weapon it can't hold random, a left hand's
// weapon without a one-handed pair none).
void armedChoose()
{
    armedRefresh();
    const ArmedCatalogue& c = armedCat;
    if (!c.valid || c.kindCount <= 0)
    {
        Con_Printf("toolgun: no armed monsters here (no game running)\n");
        return;
    }
    const int kind  = za::clamp(static_cast<int>(vr_toolgun_armed_kind.value), 0, c.kindCount - 1);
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
    const ArmedKind& r   = c.kinds[kind];
    Selection&       sel = tg().sel;
    sel                  = {};
    sel.valid            = true;
    sel.entry            = -1;
    sel.armed            = true;
    sel.kind             = kind;
    if (code2 > 0)
    {
        q_snprintf(sel.label, sizeof(sel.label), "Armed %s: %s + %s", r.name, armedCodeName(code), armedCodeName(code2));
    }
    else
    {
        q_snprintf(sel.label, sizeof(sel.label), "Armed %s: %s", r.name, armedCodeName(code));
    }
    copyText(sel.classname, sizeof(sel.classname), r.spawn);
    copyText(sel.model, sizeof(sel.model), r.model);
    copyText(sel.key, sizeof(sel.key), "weapon");
    sel.value = static_cast<float>(code);
    copyText(sel.key2, sizeof(sel.key2), "weapon2");
    sel.value2   = static_cast<float>(code2);
    sel.lift     = armedLift;
    sel.frame    = r.frame;
    tg().picking = false;
}

// The edicts a player's hands hold (carried props: not targets): the toolgun's seat's player's.
[[nodiscard]] bool heldByPlayer(edict_t* player, int num)
{
    if (!player)
    {
        return false;
    }
    for (const int ofs : {fields().mainhand_held, fields().offhand_held})
    {
        const int held = ofs >= 0 ? fieldInt(player, ofs) : 0;
        if (held > 0 && NUM_FOR_EDICT(PROG_TO_EDICT(held)) == num)
        {
            return true;
        }
    }
    return false;
}

[[nodiscard]] bool isRigidProp(edict_t* e)
{
    return fieldFloatOr(e, fields().vr_rigid, 0.f) != 0.f && e->v.modelindex != 0.f;
}

// (geomodtraces) Where the aim meets entity `e` (from, dir, range as runtimeShapeHit's): a brush entity the carved
// world cut (a func_wall: its brushes less the boxes) or a game-made brush model by its shape, else its box (a little
// grown: thin things). False: it misses.
[[nodiscard]] bool entityHit(edict_t* e, const glm::vec3& from, const glm::vec3& dir, float range, float& t)
{
    if (static_cast<int>(e->v.solid) == SOLID_BSP)
    {
        const glm::vec3 end = from + dir * range;
        const float     zero[3]{0.f, 0.f, 0.f}, s[3]{from.x, from.y, from.z}, en[3]{end.x, end.y, end.z};
        trace_t         ct;
        ZA_MEMSET(&ct, 0, sizeof(ct));
        if (VR_GeomodClipEntity(e, s, zero, zero, en, &ct))
        {
            t = ct.fraction * range;
            return ct.fraction < 1.f && !ct.startsolid;
        }
    }
    const int idx = static_cast<int>(e->v.modelindex);
    if (const za::Optional<float> shape = runtimeShapeHit(idx > 0 && idx < MAX_MODELS ? sv.models[idx] : nullptr,
                                                          geom::vec(e->v.origin),
                                                          from,
                                                          dir,
                                                          range))
    {
        t = *shape;
        return t >= 0.f;
    }
    const glm::vec3 lo = geom::vec(e->v.absmin) - glm::vec3{1.f};
    const glm::vec3 hi = geom::vec(e->v.absmax) + glm::vec3{1.f};
    return rayBox(from, dir, lo, hi, t);
}

// The entity the aim meets first, within `range`: entityHit's, not the world, the player, what his hands hold, nor
// anything not drawn. 0: none.
[[nodiscard]] int pickTarget(edict_t* player, const glm::vec3& from, const glm::vec3& dir, float range, float& distance)
{
    int best = 0;
    distance = range;
    for (int i = svs.maxclients + 1; i < qcvm->num_edicts; i++)
    {
        edict_t* e = EDICT_NUM(i);
        if (e->free || e->v.modelindex == 0.f || heldByPlayer(player, i))
        {
            continue;
        }
        float t = 0.f;
        if (entityHit(e, from, dir, distance, t) && t < distance && t > 0.f)
        {
            distance = t;
            best     = i;
        }
    }
    // The climbable ropes (no model, no box: their pieces, a little grown) -- the Remove tool, the physgun (its top).
    if (float t = distance; const int rope = climbrope::pick(from, dir, distance, t))
    {
        distance = t;
        best     = rope;
    }
    // The ladders (no model: their boxes; their rails and rungs are brush entities, met above, taken as the ladder by
    // the tools: ladders::ofBrushEntity).
    if (float t = distance; const int ladder = ladders::pick(from, dir, distance, t))
    {
        distance = t;
        best     = ladder;
    }
    return best;
}

} // namespace qvr::toolgun::local


namespace qvr::toolgun::local
{

using geom::yawOf;


// What the aim from a.from along a.dir (unit) meets: the world (the carved world's too: SV_Move's) and the things.
void traceAim(int seat, Aim& a)
{
    const float range = za::max(vr_toolgun_range.value, 64.f);
    vec3_t      start, end;
    for (int k = 0; k < 3; k++)
    {
        start[k] = a.from[k];
        end[k]   = a.from[k] + a.dir[k] * range;
    }
    if (!toolact::hosting())
    {
        remoteAim(a, start, end, range); // (toolsync: a remote client's aim, from its own copy of the world)
        return;
    }
    const progs::ServerVm vm;
    auto*                 player = progs::loopbackPlayer(seat);
    const trace_t         tr     = SV_Move(start, vec3_origin, vec3_origin, end, MOVE_NOMONSTERS, player);
    a.worldDistance              = range * tr.fraction;
    a.end                        = a.from + a.dir * a.worldDistance;
    if (tr.fraction < 1.f)
    {
        a.normal    = geom::vec(tr.plane.normal);
        a.hitEntity = tr.ent ? NUM_FOR_EDICT(tr.ent) : 0;
    }
    a.target = pickTarget(player, a.from, a.dir, a.worldDistance, a.targetDistance);
}

#include "vr_toolgun_pick.inc"
#include "vr_toolgun_physgun.inc"
#include "vr_toolgun_tworope.inc"
// ---------------------------------------------------------------------------------------------------------------------
// The look: the beam, the target's glow, the gun's screen.

// The gun's screen's text: one short line.
[[nodiscard]] const char* screenLine()
{
    char (&text)[96] = readouts.screen;
    // The trigger fires nothing while the panel is open (key_dest is the menu's): say so, not a silent START.
    if (currentTool() == Tool::Spawn && !tg().picking && tg().sel.valid && toolgun::panel::shown())
    {
        q_snprintf(text, sizeof(text), "CLOSE MENU TO PLACE");
        return text;
    }
    switch (currentTool())
    {
        case Tool::Spawn:
            q_snprintf(text,
                       sizeof(text),
                       "%s%s",
                       tg().picking     ? "PICK"
                       : tg().sel.valid ? tg().sel.label
                                        : "SPAWN",
                       !tg().picking && tg().sel.valid && tg().sel.twoPoint ? (tg().twoSet ? ": END" : ": START") : "");
            break;
        case Tool::Remove:
            q_snprintf(text, sizeof(text), "REMOVE");
            break;
        case Tool::Physgun:
            q_snprintf(text, sizeof(text), "PHYSGUN");
            break;
        case Tool::Scale:
            q_snprintf(text, sizeof(text), "SCALE");
            break;
        case Tool::Joint:
            q_snprintf(text, sizeof(text), "%s%s", jointNames[jointKind()], tg().jointFirst ? " 1/2" : "");
            break;
        case Tool::Brush:
            q_snprintf(text, sizeof(text), "%s", toolgun::brushtool::screenText());
            break;
        default:
            text[0] = '\0';
            break;
    }
    return text;
}


int resolved(int num)
{
    const progs::ServerVm vm;
    return resolveTarget(num);
}
int partAt(int num, const glm::vec3& grab)
{
    const progs::ServerVm vm;
    return box3d::ragdollBone(num, grab);
}
const char* entityName(int num)
{
    const progs::ServerVm vm;
    return PR_GetString(EDICT_NUM(num)->v.classname);
}
double hostedTime()
{
    const progs::ServerVm vm;
    return qcvm->time;
}
void testStep()
{
    traceFrame();
    if (sv.active)
    {
        const progs::ServerVm testVm;
        twoPointTestFrame(); // (vr_toolgun_tworope_test's step)
    }
}
void testPoint(Aim& a)
{
    twoPointTestAim(a);
}
void drawJoints(bool jointTool)
{
    if (sv.active)
    {
        const progs::ServerVm jointVm;
        box3d::forEachToolJoint([jointTool](const glm::vec3& atA, const glm::vec3& atB, box3d::ToolJoint kind)
        {
            if (kind == box3d::ToolJoint::Rope || kind == box3d::ToolJoint::Spring)
            {
                const glm::vec4 c = kind == box3d::ToolJoint::Rope ? glm::vec4{0.45f, 0.32f, 0.18f, 1.f}
                                                                   : glm::vec4{0.6f, 0.62f, 0.66f, 1.f};
                lines::sceneLine(atA, atB, 0.8f, c, c);
            }
            if (jointTool)
            {
                lines::glowPoint(atA, 1.2f, glm::vec4{0.4f, 1.f, 0.4f, 1.f});
                lines::glowPoint(atB, 1.2f, glm::vec4{0.4f, 1.f, 0.4f, 1.f});
            }
        });
    }
}
bool jointPoint(int num, const glm::vec3& offset, glm::vec3& point)
{
    if (!toolact::hosting() || num <= 0)
        return false;
    const progs::ServerVm vm;
    if (num >= qcvm->num_edicts || EDICT_NUM(num)->free)
        return false;
    edict_t* first = EDICT_NUM(num);
    point          = geom::vec(first->v.origin) + held::axesFromAngles(first->v.angles, false) * offset;
    return true;
}
glm::vec3 jointNormal(const Aim& a)
{
    const progs::ServerVm vm;
    edict_t*              e      = EDICT_NUM(a.target);
    float                 t      = 0.f;
    glm::vec3             normal = glm::vec3{0.f, 0.f, 1.f};
    (void)rayBox(a.from, a.dir, geom::vec(e->v.absmin), geom::vec(e->v.absmax), t, &normal);

    return normal;
}
void spawnStep(bool fire, climbrope::Preview& preview)
{
    const progs::ServerVm vm;
    const auto&           a = tg().aim;
    if (tg().picking)
    {
        tg().glowNum = a.target;
        tg().glow    = 0.8f;
        if (fire && a.target)
        {
            pick(a.target);
            tg().picking = false;
        }
        return;
    }
    if (tg().sel.valid && tg().sel.twoPoint)
    {
        twoPointFrame(fire, preview); // (tworope: no ghost; its two points and the line between, vr_toolgun_tworope.inc)
        return;
    }
    updateGhost();
    if (tg().ghost && climbrope::isRopeClass(tg().sel.classname))
        preview = {tg().sel.classname, tg().ghostOrigin, {}, tg().ghostAngles.y};
    if (fire)
    {
        spawnHere();
    }
}
} // namespace qvr::toolgun::local
namespace qvr::toolgun
{

void reset()
{
    spawnTrace = {};
    twoPointWorld();
    for (ServerDrag& d : serverDrags)
    {
        d = {};
    }
}

namespace
{
// Forgotten with the server's world (vr_mem.hpp's resets): what the tools hold, by entity number.
// seat-shared: the server's reset hook
mem::Reset serverWorldReset{"toolgun", mem::ResetEvent::ServerWorld, mem::ResetPhase::State, &reset};
} // namespace

void clientDropped(int slot)
{
    TOOLACT_HOST_ONLY("the server's own: a client left (VR_ClientReset), his hold let go of");
    if (slot < 0 || slot >= MAX_SCOREBOARD || !sv.active || !serverDrags[slot].num)
    {
        return;
    }
    const progs::ServerVm vm;
    const ServerDrag      held = serverDrags[slot];
    serverDrags[slot]          = {};
    releaseStrandedDrag(held, slot);
    Con_Printf("toolgun: client %d left: his physgun let go of %d\n", slot, held.num);
}

void forget(int num)
{
    for (ServerDrag& d : serverDrags)
    {
        if (d.num == num)
        {
            d = {};
        }
    }
    forgetLocal(num);
}


int spawnableCount()
{
    return spawnableTotal;
}

const char* spawnableLabel(int i)
{
    if (i < 0 || i >= spawnableTotal)
    {
        return "";
    }
    char (&text)[64] = readouts.label;
    q_snprintf(text, sizeof(text), "%s%s", tg().sel.valid && tg().sel.entry == i ? "> " : "", spawnables[i].label);
    return text;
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

// AD support: the panel and Debug menus use the same catalog and availability checks.
bool spawnableAvailable(int i)
{
    return i >= 0 && i < spawnableTotal && entryAvailable(spawnables[i]);
}
const char* spawnableUnavailableWhy(int i)
{
    return i >= 0 && i < spawnableTotal ? unavailableWhy(spawnables[i]) : "";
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

int selectedSpawnable()
{
    return tg().sel.valid ? tg().sel.entry : -1;
}

void selectSpawnable(int i, bool say)
{
    select(i);
    if (say)
    {
        Con_Printf("toolgun: spawn %s\n", tg().sel.valid ? tg().sel.label : "nothing");
    }
}

namespace armed
{
void refresh()
{
    armedRefresh();
}
int generation()
{
    return armedCat.valid ? armedCat.generation : 0;
}
int kindCount()
{
    return armedCat.valid ? armedCat.kindCount : 0;
}
const char* kindName(int k)
{
    return k >= 0 && k < kindCount() ? armedCat.kinds[k].name : "";
}
const char* kindModel(int k)
{
    return k >= 0 && k < kindCount() ? armedCat.kinds[k].model : "";
}
const char* kindSpawn(int k)
{
    return k >= 0 && k < kindCount() ? armedCat.kinds[k].spawn : "";
}
int weaponCount()
{
    return armedCat.valid ? static_cast<int>(armedCat.weapons.size()) : 0;
}
int weaponCode(int i)
{
    return i >= 0 && i < weaponCount() ? armedCat.weapons[i].code : 0;
}
const char* codeName(int code)
{
    return armedCodeName(code);
}
int fits(int kind, int code)
{
    return armedFits(kind, code);
}
const char* weaponModel(int code)
{
    return armedWeaponModel(code);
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
    return armedCat.valid ? armedCat.infectCount : 0;
}
const char* infectName(int row)
{
    return row >= 0 && row < infectCount() ? armedCat.infect[row] : "";
}
bool chosen()
{
    return tg().sel.valid && tg().sel.armed;
}

void choose()
{
    armedChoose();
    Con_Printf("toolgun: spawn %s\n", tg().sel.valid ? tg().sel.label : "nothing");
}

const char* ghostModel(int hand)
{
    const ArmedGhost& g = gh().armed;
    return hand >= 0 && hand < g.count && chosen() && g.kind == tg().sel.kind && g.code == tg().sel.value &&
                   g.code2 == tg().sel.value2
               ? g.model[hand]
               : "";
}
} // namespace armed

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

int currentToolIndex()
{
    return static_cast<int>(currentTool());
}

int serverHeld(int slot)
{
    return slot >= 0 && slot < MAX_SCOREBOARD ? serverDrags[slot].num : 0;
}

int jointChoice()
{
    return jointKind();
}

void setJoint(int joint)
{
    if (firstSeat())
    {
        Cvar_SetValueQuick(&vr_toolgun_joint, static_cast<float>(joint));
    }
    tg().joint = joint;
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

void setTool(int tool)
{
    tool = za::clamp(tool, 0, static_cast<int>(Tool::Count) - 1);
    if (firstSeat())
    {
        Cvar_SetValueQuick(&vr_toolgun_tool, static_cast<float>(tool));
    }
    tg().tool = tool;
    Con_Printf("toolgun: tool %s\n", toolNames[tool]);
    haptics::pulse(heldHand(), 0.02f, 0.25f, 200.f);
}

const char* screenText()
{
    return screenLine();
}

const char* stateLine()
{
    char (&text)[192] = readouts.state;
    switch (currentTool())
    {
        case Tool::Spawn:
            if (tg().picking)
            {
                q_snprintf(text, sizeof(text), "Spawn: shoot what to pick");
            }
            else
            {
                q_snprintf(text,
                           sizeof(text),
                           "Spawn: %s\noffset %.0f %.0f %.0f, turn %.0f %.0f %.0f",
                           tg().sel.valid ? tg().sel.label : "nothing chosen",
                           tg().offset.x,
                           tg().offset.y,
                           tg().offset.z,
                           tg().turn.x,
                           tg().turn.y,
                           tg().turn.z);
            }
            break;
        case Tool::Remove:
            q_snprintf(text, sizeof(text), "Remove");
            break;
        case Tool::Physgun:
            q_snprintf(text,
                       sizeof(text),
                       "Physgun%s",
                       tg().drag.num ? (tg().drag.prop ? ": holding (other trigger freezes)" : ": holding") : "");
            break;
        case Tool::Scale:
            q_snprintf(text, sizeof(text), "Scale: %s", vr_toolgun_scale_uniform.value != 0.f ? "proportional" : "per axis");
            break;
        case Tool::Joint:
            q_snprintf(text, sizeof(text), "Joint: %s%s", jointNames[jointKind()], tg().jointFirst ? " (shoot the second)" : "");
            break;
        case Tool::Brush:
            q_snprintf(text, sizeof(text), "%s", toolgun::brushtool::stateLine());
            break;
        default:
            text[0] = '\0';
            break;
    }
    return text;
}

} // namespace qvr::toolgun

namespace qvr::toolgun::local
{

// vr_toolgun_spawn_test [<first> [<last>]]: the spawn list's entries first..last (all by default) each made once as the
// spawn tool makes it (box3d::spawnClass and its field), on a ring around the player at its feet's height, each printed
// "spawned <edict>", "failed" (its spawn function made nothing, or removed it at once) or "unavailable" (not here:
// toolgun::spawnableAvailable); `vr_toolgun_spawn_test check` a moment later: each one made still there ("alive") or
// gone since (its own think removed it), then every one removed. For tests and Debug > Toolgun's "Spawn Every Entry".
struct SpawnTestMade
{
    int entry;
    int num;
};
struct SpawnTest
{
    za::InPlaceVector<SpawnTestMade, 512> made;
};
// seat-shared: a test's own (one at a time)
SpawnTest spawnTest;

// vr_toolgun_spawn_test every [<first> [<last>]] (the toolgun spawn sweep, tgspawn): every available entry first..last
// made alone, one after another, as the spawn tool makes it (toolgun::spawnEntryAt) 128 units ahead of the player;
// `frames` frames later it passes when it is there and drawn (or modelless: a spawner), or when it is gone but
// something it made in its place is (a pool's pick); then all it made is removed and the next made. Each failure
// printed "spawnsweep: FAIL ...", the end "spawnsweep: K unavailable here" and the verdict "spawnsweep: N passed, M
// failed" (toolgun_spawnall_test.sh's).
struct SpawnSweep
{
    int                       seat{-1};
    bool                      active{false};
    int                       entry{0}; // the entry made (or next to make)
    int                       last{0};
    int                       num{0};  // its edict, 0: none made yet
    int                       wait{0}; // frames left before its check
    testkit::Tally            tally;
    int                       unavailable{0};
    za::Vector<unsigned char> wasLive; // each edict's state just before the entry was made: what is new since
};
constexpr int spawnSweepFrames = 12; // (a monster's start, an item's settling: QC walkmonster_start's first think)
// seat-shared: a test's own (one at a time)
SpawnSweep spawnSweep;

// How the client draws edict `num` (the server's VM pushed): "drawn", "modelless" (the server gave it none: a spawner,
// a hidden thing), or "invisible (...)": the server has a model the client doesn't draw (it never got it, or a brush
// model loaded after the map: client::lateBrushModel).
[[nodiscard]] const char* clientLook(int num)
{
    const edict_t* e = EDICT_NUM(num);
    if (!PR_GetString(e->v.model)[0] || e->v.modelindex <= 0.f)
    {
        return "modelless";
    }
    return replicaLook(num);
}

void spawnTestCheck()
{
    int alive = 0, gone = 0, invisible = 0;
    {
        const progs::ServerVm vm;
        for (const SpawnTestMade& m : spawnTest.made)
        {
            // (its class as it is now: a spawn function may rename it, weapon_bloody_sg a weapon_shotgun)
            const edict_t* e    = EDICT_NUM(m.num);
            const bool     kept = !e->free;
            const char*    look = kept ? clientLook(m.num) : "";
            Con_Printf("spawntest: %d \"%s\" %s %s %s\n",
                       m.entry,
                       spawnables[m.entry].label,
                       kept ? "alive" : "gone",
                       e->free ? "(freed)" : PR_GetString(e->v.classname),
                       look);
            (kept ? alive : gone)++;
            invisible += !ZA_STRNCMP(look, "invisible", 9) ? 1 : 0;
        }
    }
    for (const SpawnTestMade& m : spawnTest.made)
    {
        const progs::ServerVm vm;
        if (!EDICT_NUM(m.num)->free)
        {
            hostRemove(toolact::actor(), m.num, false);
        }
    }
    Con_Printf("spawntest: check %d alive, %d gone, %d invisible\n", alive, gone, invisible);
    // Every late precache on the client too (VR_WriteRecentPrecaches and the reliable copy): the names the server has
    // that the client lacks.
    int models = 0, sounds = 0, missing = 0;
    for (int i = 1; i < MAX_MODELS && sv.model_precache[i]; i++, models++)
    {
        if (!modelMatches(i, sv.model_precache[i]))
        {
            Con_Printf("spawntest: the client lacks model %d %s\n", i, sv.model_precache[i]);
            missing++;
        }
    }
    for (int i = 1; i < MAX_SOUNDS && sv.sound_precache[i]; i++, sounds++)
    {
        if (soundName(i) && ZA_STRCMP(soundName(i), sv.sound_precache[i]) != 0)
        {
            Con_Printf("spawntest: the client has sound %d %s as %s\n", i, sv.sound_precache[i], soundName(i));
            missing++;
        }
    }
    Con_Printf("spawntest: precaches %d models, %d sounds, %d not on the client\n", models, sounds, missing);
    spawnTest.made.clear();
}

// Whether edict `n` is live now and was not when the sweep's entry was made.
[[nodiscard]] bool sweepFresh(int n)
{
    const SpawnSweep& w = spawnSweep;
    return !EDICT_NUM(n)->free && (n >= static_cast<int>(w.wasLive.size()) || !w.wasLive[static_cast<za::SizeT>(n)]);
}

// The spawn sweep's check of the entry made `spawnSweepFrames` ago (the server's VM pushed): passed or failed, then
// removed (and what took its place). What else it made stays (a monster's gear, AD's world kept for its next ones).
void sweepCheck()
{
    SpawnSweep&      w           = spawnSweep;
    const Spawnable& s           = spawnables[w.entry];
    const edict_t*   e           = EDICT_NUM(w.num);
    const char*      why         = nullptr;
    const char*      look        = "";
    int              replacement = 0;
    if (!e->free)
    {
        look = clientLook(w.num);
        why  = !ZA_STRNCMP(look, "invisible", 9) ? look : nullptr;
    }
    else
    {
        for (int n = 1; n < qcvm->num_edicts && !replacement; n++) // (gone: anything new in its place with a model)
        {
            replacement = sweepFresh(n) && PR_GetString(EDICT_NUM(n)->v.model)[0] ? n : 0;
        }
        why = replacement ? nullptr : "gone, nothing in its place (its spawn removed it)";
    }
    if (why)
    {
        Con_Printf("spawnsweep: FAIL %d %s \"%s\" %s: %s\n", w.entry, s.section, s.label, s.classname, why);
        w.tally.check(false);
    }
    else
    {
        // (an AD light's flame particles: its emitter, AD's ad_spawn_pemitter)
        const int  emitterOfs = replacement ? -1 : fields().ad_part_emitter;
        const bool emitter    = emitterOfs >= 0 && fieldInt(EDICT_NUM(w.num), emitterOfs) != 0;
        Con_Printf("spawnsweep: ok %d \"%s\" %s %s%s\n",
                   w.entry,
                   s.label,
                   replacement ? PR_GetString(EDICT_NUM(replacement)->v.classname) : PR_GetString(e->v.classname),
                   replacement ? "(in its place)" : look,
                   emitter ? ", particles" : "");
        w.tally.check(true);
    }
    const int made = replacement ? replacement : w.num;
    if (!EDICT_NUM(made)->free)
    {
        hostRemove(progs::placementPlayer(w.seat), made);
    }
    w.num = 0;
    w.entry++;
}

// The spawn sweep's frame: the entry made waits for its check; then the next available one made.
void sweepFrame()
{
    SpawnSweep& w = spawnSweep;
    if (!w.active || !sv.active)
    {
        w.active = false;
        return;
    }
    const progs::ServerVm vm;
    if (w.num)
    {
        if (--w.wait <= 0)
        {
            sweepCheck();
        }
        return;
    }
    for (; w.entry <= w.last && !entryAvailable(spawnables[w.entry]); w.entry++)
    {
        w.unavailable++;
    }
    if (w.entry > w.last)
    {
        Con_Printf("spawnsweep: %d unavailable here (not made)\n", w.unavailable);
        w.tally.verdict("spawnsweep");
        w.active = false;
        return;
    }
    w.wasLive.clear();
    for (int n = 0; n < qcvm->num_edicts; n++)
    {
        w.wasLive.pushBack(EDICT_NUM(n)->free ? 0 : 1);
    }
    edict_t* player = progs::placementPlayer(w.seat);
    if (!player)
    {
        w.active = false;
        return;
    }
    const float            yaw = player->v.angles[1];
    const glm::vec3        feet{player->v.origin[0] + za::cos(glm::radians(yaw)) * 128.f,
                                player->v.origin[1] + za::sin(glm::radians(yaw)) * 128.f,
                                player->v.origin[2] + player->v.mins[2]};
    const progs::ToolSpawn plain;
    edict_t*               e = toolgun::spawnEntryAt(player, w.entry, feet, yaw + 180.f);
    if (!e)
    {
        // NOLINTNEXTLINE(clang-analyzer-security.ArrayBound): entry <= last < spawnableTotal
        const Spawnable& s = spawnables[w.entry];
        Con_Printf("spawnsweep: FAIL %d %s \"%s\" %s: nothing made (its spawn function made nothing)\n",
                   w.entry,
                   s.section,
                   s.label,
                   s.classname);
        w.tally.check(false);
        w.entry++;
        return;
    }
    w.num  = NUM_FOR_EDICT(e);
    w.wait = spawnSweepFrames;
}

// vr_toolgun_spawn_trace (SpawnTrace): one line of the traced thing's state, `frame` frames after it was made.
void traceLine()
{
    SpawnTrace& t = spawnTrace;
    edict_t*    e = EDICT_NUM(t.num);
    if (e->free)
    {
        Con_Printf("spawntrace: %d f%d gone\n", t.entry, t.frame);
        t = {};
        return;
    }
    const glm::vec3 k   = glm::vec3{1.f} + fieldVec(e, fields().model_scale);
    const glm::vec3 off = fieldVec(e, fields().model_offset);
    const float     ck  = replicaScale(t.num);
    // (three short lines: the console wraps long ones)
    Con_Printf("spawntrace: %d f%d sv %s#%d skin %d frame %d scale %.3f %.3f %.3f\n",
               t.entry,
               t.frame,
               PR_GetString(e->v.model),
               static_cast<int>(e->v.modelindex),
               static_cast<int>(e->v.skin),
               static_cast<int>(e->v.frame),
               k.x,
               k.y,
               k.z);
    Con_Printf("spawntrace: %d f%d box %.1f %.1f %.1f %.1f %.1f %.1f o %.1f %.1f %.1f off %.1f %.1f %.1f\n",
               t.entry,
               t.frame,
               e->v.mins[0],
               e->v.mins[1],
               e->v.mins[2],
               e->v.maxs[0],
               e->v.maxs[1],
               e->v.maxs[2],
               e->v.origin[0],
               e->v.origin[1],
               e->v.origin[2],
               off.x,
               off.y,
               off.z);
    Con_Printf("spawntrace: %d f%d cl %s scale %.3f | %s\n", t.entry, t.frame, replicaModel(t.num, "none"), ck, clientLook(t.num));
}

void traceFrame()
{
    sweepFrame();
    SpawnTrace& t = spawnTrace;
    if (!t.num || !sv.active)
    {
        return;
    }
    const progs::ServerVm vm;
    t.frame++;
    traceLine();
    if (t.num && t.frame >= t.frames)
    {
        if (!EDICT_NUM(t.num)->free)
        {
            hostRemove(progs::placementPlayer(t.seat), t.num);
        }
        Con_Printf("spawntrace: %d end\n", t.entry);
        t = {};
    }
}

// vr_toolgun_spawn_trace [entry] [frames]: the entry (the panel's choice) made 128 units ahead of the player (as the
// spawn tool makes it), its state printed then and for `frames` frames after (default 4), then removed.
void spawnTrace_f()
{
    TOOLACT_HOST_ONLY("a console test command: the host's own spawns");
    const toolact::HostScope host{Cmd_LocalSeat()};
    if (!sv.active || svs.maxclients < 1 || (Cmd_Argc() < 2 && tg().sel.entry < 0))
    {
        Con_Printf("usage: vr_toolgun_spawn_trace [entry (default: the spawn panel's choice)] [frames] (in a game)\n");
        return;
    }
    const int        i = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : tg().sel.entry, 0, spawnableTotal - 1);
    const Spawnable& s = spawnables[i];
    if (!entryAvailable(s))
    {
        Con_Printf("spawntrace: %d %s unavailable\n", i, s.label);
        return;
    }
    const progs::ServerVm vm;
    if (spawnTrace.num && !EDICT_NUM(spawnTrace.num)->free)
    {
        hostRemove(progs::placementPlayer(spawnTrace.seat), spawnTrace.num);
    }
    const edict_t* player = toolact::actor();
    if (!player)
        return;
    const float            yaw = glm::radians(player->v.angles[1]);
    const glm::vec3        at  = glm::vec3{player->v.origin[0] + za::cos(yaw) * 128.f,
                                           player->v.origin[1] + za::sin(yaw) * 128.f,
                                           player->v.origin[2] + player->v.mins[2] + s.lift + 1.f};
    const progs::ToolSpawn plain; // (the toolgun's Grunt is a plain grunt; its armed ones are their own entries)
    edict_t*               e = box3d::spawnClass(s.classname,
                                                 at,
                                                 glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f},
                                                 s.setModel ? s.model : nullptr,
                                                 s.key,
                                                 s.value,
                                                 false,
                                                 s.weaponFlags);
    if (!e)
    {
        Con_Printf("spawntrace: %d %s failed\n", i, s.label);
        return;
    }
    spawnTrace = SpawnTrace{Cmd_LocalSeat(), i, NUM_FOR_EDICT(e), 0, Cmd_Argc() > 2 ? za::max(Q_atoi(Cmd_Argv(2)), 1) : 4};
    Con_Printf("spawntrace: %d \"%s\" %s made %d\n", i, s.label, s.classname, spawnTrace.num);
    traceLine();
}

void spawnTest_f()
{
    TOOLACT_HOST_ONLY("a console test command: the host's own spawns");
    const toolact::HostScope host{Cmd_LocalSeat()};
    if (!sv.active || svs.maxclients < 1)
    {
        Con_Printf("vr_toolgun_spawn_test: no game running\n");
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "check"))
    {
        spawnTestCheck();
        return;
    }
    if (Cmd_Argc() > 1 && !q_strcasecmp(Cmd_Argv(1), "every")) // (the sweep: one at a time, sweepFrame)
    {
        const int from    = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : 0, 0, spawnableTotal - 1);
        spawnSweep        = SpawnSweep{};
        spawnSweep.seat   = Cmd_LocalSeat();
        spawnSweep.active = true;
        spawnSweep.entry  = from;
        spawnSweep.last = za::clamp(Cmd_Argc() > 3 ? Q_atoi(Cmd_Argv(3)) : spawnableTotal - 1, from, spawnableTotal - 1);
        Con_Printf("spawnsweep: entries %d..%d, one at a time\n", from, spawnSweep.last);
        return;
    }
    const int first = za::clamp(Cmd_Argc() > 1 ? Q_atoi(Cmd_Argv(1)) : 0, 0, spawnableTotal - 1);
    const int last  = za::clamp(Cmd_Argc() > 2 ? Q_atoi(Cmd_Argv(2)) : spawnableTotal - 1, first, spawnableTotal - 1);
    glm::vec3 feet{0.f};
    float     yaw = 0.f;
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        feet = glm::vec3{player->v.origin[0], player->v.origin[1], player->v.origin[2] + player->v.mins[2]};
        yaw  = player->v.angles[1];
    }
    const int count   = last - first + 1;
    int       spawned = 0, failed = 0, unavailable = 0;
    for (int i = first; i <= last; i++)
    {
        const Spawnable& s = spawnables[i];
        if (!entryAvailable(s))
        {
            Con_Printf("spawntest: %d %s \"%s\" %s: unavailable\n", i, s.section, s.label, s.classname);
            unavailable++;
            continue;
        }
        // A ring 160 units out (the entries a ring's step apart), facing the player.
        const float     a  = glm::radians(yaw + 360.f * static_cast<float>(i - first) / static_cast<float>(count));
        const glm::vec3 at = feet + glm::vec3{za::cos(a) * 160.f, za::sin(a) * 160.f, s.lift + 1.f};
        const glm::vec3 angles{0.f, glm::degrees(a) + 180.f, 0.f};
        const progs::ToolSpawn plain;
        edict_t* e = box3d::spawnClass(s.classname, at, angles, s.setModel ? s.model : nullptr, s.key, s.value, false, s.weaponFlags);
        if (e)
        {
            const progs::ServerVm vm;
            Con_Printf("spawntest: %d %s \"%s\" %s: spawned %d\n", i, s.section, s.label, s.classname, NUM_FOR_EDICT(e));
            if (spawnTest.made.size() < spawnTest.made.capacity())
            {
                spawnTest.made.pushBack(SpawnTestMade{i, NUM_FOR_EDICT(e)});
            }
            spawned++;
        }
        else
        {
            Con_Printf("spawntest: %d %s \"%s\" %s: failed\n", i, s.section, s.label, s.classname);
            failed++;
        }
    }
    Con_Printf("spawntest: %d spawned, %d failed, %d unavailable\n", spawned, failed, unavailable);
}

} // namespace qvr::toolgun::local

edict_t* qvr::toolgun::spawnEntryAt(edict_t* player, int i, const glm::vec3& feet, float yaw, bool permanent, bool asMap)
{
    if (i < 0 || i >= spawnableTotal || !sv.active || !entryAvailable(spawnables[i]))
    {
        return nullptr;
    }
    // (toolsync) The spawn tool's action for the entry, the host's own (trusted): standing at the feet, facing `yaw`.
    const Spawnable& s = spawnables[i];
    Selection        sel;
    sel.valid       = true;
    sel.entry       = i;
    sel.setModel    = s.setModel;
    sel.value       = s.value;
    sel.weaponFlags = s.weaponFlags;
    copyText(sel.classname, sizeof(sel.classname), s.classname);
    copyText(sel.model, sizeof(sel.model), s.model);
    copyText(sel.key, sizeof(sel.key), s.key ? s.key : "");
    toolact::Action a = spawnAction(sel, feet + glm::vec3{0.f, 0.f, s.lift + 1.f}, glm::vec3{0.f, yaw, 0.f});
    a.flags = (a.flags & ~toolact::spawnPermanent) | (permanent ? toolact::spawnPermanent : 0) | toolact::spawnQuiet |
              (asMap ? toolact::spawnAsMap : 0);
    a.c     = feet;    // (a rope: hung from the ceiling above the feet, as the spawn tool hangs one)
    a.armour[4] = 5.f; // (no beast armour of the page's: the skill's roll)
    a.armour[0] = a.armour[1] = a.armour[2] = a.armour[3] = 0.f;
    const toolact::Result r                               = toolact::submitFor(player, a);
    return r.ok ? progs::edictAt(r.num) : nullptr;
}

edict_t* qvr::toolgun::armed::spawnAt(edict_t* player, int kind, int code, int code2, const glm::vec3& feet, float yaw)
{
    armedRefresh();
    const ArmedCatalogue& c = armedCat;
    if (!sv.active || !c.valid || kind < 0 || kind >= c.kindCount)
    {
        return nullptr;
    }
    // (As armedChoose makes the page's choice, without the page's cvars: no armour, not infected, not elite.)
    const ArmedKind& k = c.kinds[kind];
    Selection        sel;
    sel.valid = true;
    sel.entry = -1;
    sel.armed = true;
    sel.kind  = kind;
    copyText(sel.classname, sizeof(sel.classname), k.spawn);
    copyText(sel.model, sizeof(sel.model), k.model);
    copyText(sel.key, sizeof(sel.key), "weapon");
    sel.value = static_cast<float>(code);
    copyText(sel.key2, sizeof(sel.key2), "weapon2");
    sel.value2        = static_cast<float>(armedPairs(kind, code, code2) ? code2 : 0);
    toolact::Action a = spawnAction(sel, feet + glm::vec3{0.f, 0.f, armedLift + 1.f}, glm::vec3{0.f, yaw, 0.f});
    a.flags           = (a.flags & ~toolact::spawnPermanent) | toolact::spawnQuiet;
    for (float& f : a.armour)
    {
        f = 0.f;
    }
    const toolact::Result r = toolact::submitFor(player, a);
    return r.ok ? progs::edictAt(r.num) : nullptr;
}

bool qvr::toolgun::physgunMove(edict_t* player, int num, const glm::vec3& to, float yaw)
{
    if (!sv.active || num <= svs.maxclients)
    {
        return false;
    }
    EntityRead r;
    {
        const progs::ServerVm vm;
        if (num >= qcvm->num_edicts || EDICT_NUM(num)->free)
        {
            return false;
        }
        if (const int ladder = ladders::ofBrushEntity(num))
        {
            num = ladder;
        }
    }
    if (!readEntity(num, r))
    {
        return false;
    }
    // (toolsync) Taken, moved and frozen there through the one path, as the host's own (trusted) actions.
    toolact::Action a;
    a.op  = toolact::Op::DragStart;
    a.num = num;
    a.a   = to;
    a.b   = glm::vec3{1.f, 0.f, 0.f};
    if (!toolact::submitFor(player, a).ok)
    {
        return false;
    }
    a.op = toolact::Op::DragMove;
    a.c  = glm::vec3{r.angles.x, yaw, r.angles.z};
    a.d  = to;
    (void)toolact::submitFor(player, a);
    a      = {};
    a.op   = toolact::Op::DragEnd;
    a.num  = num;
    a.kind = 1;
    (void)toolact::submitFor(player, a);
    return true;
}

void qvr::toolgun::armArmedSpawn(edict_t* player, edict_t* e)
{
    armedArmour(player, e, armourNow());
}

bool qvr::toolgun::beastChosen()
{
    return tg().sel.valid && !tg().sel.armed && beastarmour::kindNamed(tg().sel.model);
}

namespace qvr::toolgun::local
{
// vr_toolgun_select <n | label | clear>: the spawn list's entry n (the spawnables' order: 0 the Grunt), the entry with
// that label (any case, e.g. "Wall Torch"), or nothing.
// AD support: catalog evidence for the shared Debug and toolgun spawn menus.
void spawnlist_f()
{
    int adCount = 0, available = 0;
    for (int i = 0; i < spawnableTotal; ++i)
    {
        if (!spawnables[i].adOnly &&
            !entryAvailable(spawnables[i])) // (the packs' and the rest's: only those refused, and why)
        {
            Con_Printf("toolgun spawn: %d %s %s unavailable: %s\n",
                       i,
                       spawnables[i].section,
                       spawnables[i].label,
                       unavailableWhy(spawnables[i]));
        }
        if (!spawnables[i].adOnly)
        {
            continue;
        }
        ++adCount;
        const bool ready = toolgun::spawnableAvailable(i);
        available += ready;
        Con_Printf("toolgun spawn: %d %s %s %s\n", i, spawnables[i].section, spawnables[i].label, ready ? "ready" : "disabled");
    }
    Con_Printf("toolgun spawns: %d entries, %d AD, %d AD ready, %d AD disabled\n",
               spawnableTotal,
               adCount,
               available,
               adCount - available);
}

void select_f()
{
    if (Cmd_Argc() < 2)
    {
        Con_Printf("usage: vr_toolgun_select <0..%d | label | clear>\n", spawnableTotal - 1);
        return;
    }
    const char* const arg = Cmd_Argv(1);
    if (!q_strcasecmp(arg, "clear"))
    {
        toolgun::selectSpawnable(-1);
        return;
    }
    const char* const digits = arg[0] == '-' ? arg + 1 : arg;
    if (digits[0] >= '0' && digits[0] <= '9')
    {
        toolgun::selectSpawnable(Q_atoi(arg));
        return;
    }
    // A label, its words the arguments ("vr_toolgun_select Wall Torch"): test scripts stay right as entries are added.
    char label[128] = "";
    for (int a = 1; a < Cmd_Argc(); ++a)
    {
        if (a > 1)
        {
            q_strlcat(label, " ", sizeof(label));
        }
        q_strlcat(label, Cmd_Argv(a), sizeof(label));
    }
    for (int i = 0; i < spawnableTotal; ++i)
    {
        if (!q_strcasecmp(spawnables[i].label, label))
        {
            toolgun::selectSpawnable(i);
            return;
        }
    }
    Con_Printf("vr_toolgun_select: no entry labelled \"%s\"\n", label);
}

// vr_toolgun_select_armed [<kind> [<weapon> [<weapon2>]]]: the Armed Humanoid page's choice (vr_toolgun_armed_kind,
// _weapon, _weapon2 set to those given first): the table's row, its right hand's "weapon" (0 random from the pool, -1
// unarmed, a weapon's code: vr_toolgun_armed_list), its left hand's (0 none).
void selectArmed_f()
{
    cvar_t* const cvars[3] = {&vr_toolgun_armed_kind, &vr_toolgun_armed_weapon, &vr_toolgun_armed_weapon2};
    for (int a = 1; a < Cmd_Argc() && a <= 3; a++)
    {
        Cvar_SetValueQuick(cvars[a - 1], Q_atof(Cmd_Argv(a)));
    }
    toolgun::armed::choose();
}

// vr_toolgun_armed_list: the Armed Humanoid page's lists: the kinds (the armed monsters' table's rows), each weapon's
// code and name and what each kind makes of it ("pair": it pairs, one in each hand; "one": held alone; "-": not held).
void armedList_f()
{
    armedRefresh();
    const ArmedCatalogue& c = armedCat;
    if (!c.valid)
    {
        Con_Printf("armedlist: no game running\n");
        return;
    }
    for (int k = 0; k < c.kindCount; k++)
    {
        Con_Printf("armedlist: kind %d %s %s %s frame %d\n",
                   k,
                   c.kinds[k].name,
                   c.kinds[k].spawn,
                   c.kinds[k].model,
                   c.kinds[k].frame);
    }
    for (const ArmedWeapon& w : c.weapons)
    {
        char fits[64] = "";
        for (int k = 0; k < c.kindCount; k++)
        {
            q_strlcat(fits, !w.fits[k] ? " -" : (w.fits[k] & 2) ? " pair" : " one", sizeof(fits));
        }
        Con_Printf("armedlist: weapon %d \"%s\" class %d:%s\n", w.code, w.name, w.fits[0] / 4, fits);
    }
    Con_Printf("armedlist: %d kinds, %d weapons\n", c.kindCount, static_cast<int>(c.weapons.size()));
}

void pick_f()
{
    tg().picking = !tg().picking;
    Cvar_SetValueQuick(&vr_toolgun_tool, static_cast<float>(Tool::Spawn));
    Con_Printf("toolgun: %s\n", tg().picking ? "the next shot picks what to spawn" : "picking off");
}


// vr_toolgun_test_trigger <1|0>: the current seat's toolgun trigger pressed or let go (as its hand's button).
void testTrigger_f()
{
    toolgun::testTrigger(Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) != 0);
}

void reset_f()
{
    tg().offset = tg().turn = glm::vec3{0.f};
    Con_Printf("toolgun: offsets and turn reset\n");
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

// vr_toolgun_armed_reset: the page's Reset: its choices to their defaults and the spawn's offsets and turn reset, the
// default armed humanoid the spawn tool's choice (no game running: the choices alone).
void armedReset_f()
{
    armedDefaults();
    tg().offset = tg().turn = glm::vec3{0.f};
    armedRefresh();
    if (armedCat.valid && armedCat.kindCount > 0)
    {
        toolgun::armed::choose();
    }
    Con_Printf("toolgun: armed humanoid reset (kind %g, right %g, left %g; offsets and turn reset)\n",
               vr_toolgun_armed_kind.value,
               vr_toolgun_armed_weapon.value,
               vr_toolgun_armed_weapon2.value);
}

// vr_toolgun_armed_clear: the page's Clear: its choices to their defaults, nothing to spawn.
void armedClear_f()
{
    armedDefaults();
    toolgun::selectSpawnable(-1);
    Con_Printf("toolgun: armed humanoid cleared (kind %g, right %g, left %g; spawn nothing)\n",
               vr_toolgun_armed_kind.value,
               vr_toolgun_armed_weapon.value,
               vr_toolgun_armed_weapon2.value);
}

// vr_toolgun_armed_infected_test: the Armed Humanoid page's Infected With on what it spawns: each armed kind with each
// outcome, spawned ahead of the player as the spawn tool does (spawnChoice), killed and looked at by QC
// (VR_Infect_TestOne), the choices back to their defaults. Ends on "toolgun infected test: N passed, M failed".
void armedInfectedTest_f()
{
    TOOLACT_HOST_ONLY("a console test command: the host's own spawns");
    const toolact::HostScope host{Cmd_LocalSeat()};
    int                      passed = 0, failed = 0;
    armedRefresh();
    const func_t one = sv.active ? []
    {
        const progs::ServerVm vm;
        return findFunction("VR_Infect_TestOne");
    }() : 0;
    if (!sv.active || !armedCat.valid || armedCat.kindCount < 2 || armedCat.infectCount < 3 || !one)
    {
        Con_Printf("toolgun infected test: FAIL: a game with the armed monsters' table, the outcomes and the tests' QC\n");
        qvr::testkit::verdict("toolgun infected test", passed, 1);
        return;
    }
    glm::vec3 at{0.f}, angles{0.f};
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        const float yaw = glm::radians(player->v.angles[1]);
        at              = glm::vec3{player->v.origin[0] + za::cos(yaw) * 200.f,
                                    player->v.origin[1] + za::sin(yaw) * 200.f,
                                    player->v.origin[2] + 8.f};
        angles          = glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f};
    }
    for (int kind = 0; kind < armedCat.kindCount; kind++)
    {
        Cvar_SetValueQuick(&vr_toolgun_armed_kind, static_cast<float>(kind));
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon, -1.f); // (its fists: the quickest spawn)
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon2, 0.f);
        toolgun::armed::choose();
        for (int row = 1; row < armedCat.infectCount; row++)
        {
            Cvar_SetValueQuick(&vr_toolgun_armed_infected, static_cast<float>(row));
            edict_t*              e = spawnChoice(tg().sel, at, angles);
            const progs::ServerVm vm;
            bool                  ok = false;
            if (e)
            {
                pr_global_struct->time = qcvm->time;
                pr_global_struct->self = EDICT_TO_PROG(toolact::actor());
                G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
                G_FLOAT(OFS_PARM1)     = static_cast<float>(row);
                PR_ExecuteProgram(one);
                ok = G_FLOAT(OFS_RETURN) != 0.f;
            }
            if (!ok)
            {
                Con_Printf("toolgun infected test: FAIL: %s infected with %s\n",
                           armedCat.kinds[kind].name,
                           armedCat.infect[row]);
            }
            (ok ? passed : failed)++;
        }
    }
    armedDefaults();
    Con_Printf("toolgun infected test: the choice back to %g\n", vr_toolgun_armed_infected.value);
    qvr::testkit::verdict("toolgun infected test", passed, failed + (vr_toolgun_armed_infected.value != 0.f ? 1 : 0));
}

// vr_toolgun_armed_elite_test: the Armed Humanoid page's Elite and Infected With together on what it spawns (archive/ROUND26.md,
// "elite"): each armed kind elite alone, elite and infected (the first outcome), neither, spawned ahead of the player as
// the spawn tool does (spawnChoice) and looked at by QC (VR_Attr_TestOne: its bits, its infection's row, its look's
// elite bit, its stats), the choices back to their defaults. Ends on "toolgun elite test: N passed, M failed".
void armedEliteTest_f()
{
    TOOLACT_HOST_ONLY("a console test command: the host's own spawns");
    const toolact::HostScope host{Cmd_LocalSeat()};
    int                      passed = 0, failed = 0;
    armedRefresh();
    const func_t one = sv.active ? []
    {
        const progs::ServerVm vm;
        return findFunction("VR_Attr_TestOne");
    }() : 0;
    if (!sv.active || !armedCat.valid || armedCat.kindCount < 2 || armedCat.infectCount < 2 || !one)
    {
        Con_Printf("toolgun elite test: FAIL: a game with the armed monsters' table and the tests' QC\n");
        qvr::testkit::verdict("toolgun elite test", passed, 1);
        return;
    }
    glm::vec3 at{0.f}, angles{0.f};
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        const float yaw = glm::radians(player->v.angles[1]);
        at              = glm::vec3{player->v.origin[0] + za::cos(yaw) * 200.f,
                                    player->v.origin[1] + za::sin(yaw) * 200.f,
                                    player->v.origin[2] + 8.f};
        angles          = glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f};
    }
    constexpr int combos[3][2] = {{1, 0}, {1, 1}, {0, 0}}; // (elite, infected row)
    for (int kind = 0; kind < armedCat.kindCount; kind++)
    {
        Cvar_SetValueQuick(&vr_toolgun_armed_kind, static_cast<float>(kind));
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon, -1.f); // (its fists: the quickest spawn)
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon2, 0.f);
        toolgun::armed::choose();
        for (const auto& c : combos)
        {
            Cvar_SetValueQuick(&vr_toolgun_armed_elite, static_cast<float>(c[0]));
            Cvar_SetValueQuick(&vr_toolgun_armed_infected, static_cast<float>(c[1]));
            edict_t*              e = spawnChoice(tg().sel, at, angles);
            const progs::ServerVm vm;
            bool                  ok = false;
            if (e)
            {
                pr_global_struct->time = qcvm->time;
                pr_global_struct->self = EDICT_TO_PROG(toolact::actor());
                G_INT(OFS_PARM0)       = EDICT_TO_PROG(e);
                G_FLOAT(OFS_PARM1)     = static_cast<float>(c[0]);
                G_FLOAT(OFS_PARM2)     = static_cast<float>(c[1]);
                PR_ExecuteProgram(one);
                ok = G_FLOAT(OFS_RETURN) != 0.f;
            }
            Con_Printf("toolgun elite test: %s: %s elite %d infected %d\n",
                       ok ? "PASS" : "FAIL",
                       armedCat.kinds[kind].name,
                       c[0],
                       c[1]);
            (ok ? passed : failed)++;
        }
    }
    armedDefaults();
    Con_Printf("toolgun elite test: the choices back to elite %g, infected %g\n",
               vr_toolgun_armed_elite.value,
               vr_toolgun_armed_infected.value);
    qvr::testkit::verdict("toolgun elite test",
                          passed,
                          failed + (vr_toolgun_armed_elite.value != 0.f || vr_toolgun_armed_infected.value != 0.f ? 1 : 0));
}

// vr_toolgun_armed_altammo_test (altammo, archive/ROUND26.md "altammo"): the Armed Humanoid page's Alt Ammo through the
// Spawn action as the panel sends it (spawnAction, served: spawnAltAmmo): a grenade launcher grunt (multi grenades,
// Quake VR's own: every game) loaded with them only with Alt Ammo on, Elite on or off; a shotgun grunt (none) never;
// each removed after. Ends on "toolgun altammo test: N passed, M failed".
void armedAltAmmoTest_f()
{
    TOOLACT_HOST_ONLY("a console test command: the host's own spawns");
    const toolact::HostScope   host{Cmd_LocalSeat()};
    int                        passed = 0, failed = 0;
    const progs::FieldOffsets& f = fields();
    armedRefresh();
    if (!sv.active || !armedCat.valid || armedCat.kindCount < 1 || f.vr_ag_prop < 0 || f.weaponflags < 0)
    {
        Con_Printf("toolgun altammo test: FAIL: a game with the armed monsters' table and the armed grunts' fields\n");
        qvr::testkit::verdict("toolgun altammo test", passed, 1);
        return;
    }
    glm::vec3 at{0.f}, angles{0.f};
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        const float yaw = glm::radians(player->v.angles[1]);
        at              = glm::vec3{player->v.origin[0] + za::cos(yaw) * 200.f,
                                    player->v.origin[1] + za::sin(yaw) * 200.f,
                                    player->v.origin[2] + 8.f};
        angles          = glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f};
    }
    constexpr int codes[2] = {8, 4}; // (WID_GRENADE_LAUNCHER, WID_SHOTGUN)
    for (const int code : codes)
    {
        for (int combo = 0; combo < 4; combo++)
        {
            const bool alt = (combo & 1) != 0, elite = (combo & 2) != 0;
            Cvar_SetValueQuick(&vr_toolgun_armed_kind, 0.f);
            Cvar_SetValueQuick(&vr_toolgun_armed_weapon, static_cast<float>(code));
            Cvar_SetValueQuick(&vr_toolgun_armed_weapon2, 0.f);
            Cvar_SetValueQuick(&vr_toolgun_armed_elite, elite ? 1.f : 0.f);
            Cvar_SetValueQuick(&vr_toolgun_armed_altammo, alt ? 1.f : 0.f);
            toolgun::armed::choose();
            toolact::Action a = spawnAction(tg().sel, at, angles);
            a.flags |= toolact::spawnQuiet;
            const toolact::Result r   = toolact::submitFor(toolact::actor(), a);
            int                   wid = -9, flags = -9;
            {
                const progs::ServerVm vm;
                edict_t* const        e = r.ok && r.num > 0 && r.num < qcvm->num_edicts ? EDICT_NUM(r.num) : nullptr;
                edict_t* const        p = e && !e->free ? PROG_TO_EDICT(progs::fieldInt(e, f.vr_ag_prop)) : nullptr;
                if (p && p != qcvm->edicts && !p->free)
                {
                    wid   = static_cast<int>(p->v.weapon);
                    flags = static_cast<int>(progs::fieldFloat(p, f.weaponflags));
                }
            }
            const bool loaded = flags >= 0 && (flags & 1) != 0; // (QVR_WPNFLAG_USE_SECONDARY_AMMO)
            const bool ok     = wid == code && loaded == (alt && code == 8);
            Con_Printf("toolgun altammo test: %s: weapon %d (spawned holding %d), alt ammo %d, elite %d: loaded %d\n",
                       ok ? "PASS" : "FAIL",
                       code,
                       wid,
                       alt,
                       elite,
                       loaded);
            (ok ? passed : failed)++;
            if (r.ok && r.num > 0)
            {
                hostRemove(toolact::actor(), r.num, true);
            }
        }
    }
    armedDefaults();
    Con_Printf("toolgun altammo test: the choices back to alt ammo %g, elite %g\n",
               vr_toolgun_armed_altammo.value,
               vr_toolgun_armed_elite.value);
    qvr::testkit::verdict("toolgun altammo test",
                          passed,
                          failed + (vr_toolgun_armed_altammo.value != 0.f || vr_toolgun_armed_elite.value != 0.f ? 1 : 0));
}

// The armour test's beasts (archive/ROUND26.md, "toolbeast"): the Monsters page's Armour and Pieces (vr_toolgun_beast_armor,
// _pieces) on a rottweiler, an ogre, a scrag and a fiend spawned as the spawn tool does (spawnChoice), the skill's
// chance made certain meanwhile: By Skill their own roll (armoured); None bare, Red Full every slot of the kind, Green
// Core its cuirass group and helmet, Random Random a type and the core and some of the rest, each with the skill's roll
// held (vr_ar_beast_rolls unmoved); the page's choices and the skill's chances back after.
template <typename Verdict>
void beastArmourTest(Verdict& verdict, const glm::vec3& at, const glm::vec3& angles)
{
    const progs::FieldOffsets& f     = fields();
    const float* const         rolls = progs::bindings().arBeastRolls;
    cvar_t* const chances[] = {&vr_agarmor_skill0, &vr_agarmor_skill1, &vr_agarmor_skill2, &vr_agarmor_skill3, &vr_agarmor_beasts};
    char kept[5][32];
    for (int i = 0; i < 5; i++)
    {
        q_strlcpy(kept[i], chances[i]->string, sizeof(kept[i]));
        Cvar_SetValueQuick(chances[i], 1.f);
    }
    constexpr const char* beasts[] = {"monster_dog", "monster_ogre", "monster_wizard", "monster_demon1"};
    struct Case
    {
        int         armour, pieces;
        const char* what;
    };
    constexpr Case cases[] = {{5, 1, "By Skill"},
                              {0, 1, "None"},
                              {3, 1, "Red Full"},
                              {1, 0, "Green Core"},
                              {4, 2, "Random Random"},
                              {4, 2, "Random Random"},
                              {4, 2, "Random Random"},
                              {4, 2, "Random Random"}};
    bool between = false; // a Random pieces set neither the core nor every slot (one at least, over every beast)
    for (const char* classname : beasts)
    {
        int entry = -1;
        for (int i = 0; i < spawnableTotal && entry < 0; i++)
        {
            entry = !ZA_STRCMP(spawnables[i].classname, classname) ? i : -1;
        }
        toolgun::selectSpawnable(entry, false);
        verdict(entry >= 0 && toolgun::beastChosen(), va("%s: the Monsters page's choice, a beast's", classname));
        for (const Case& c : cases)
        {
            Cvar_SetValueQuick(&vr_toolgun_beast_armor, static_cast<float>(c.armour));
            Cvar_SetValueQuick(&vr_toolgun_beast_pieces, static_cast<float>(c.pieces));
            const float           before = rolls ? *rolls : -1.f;
            edict_t*              e      = entry >= 0 ? spawnChoice(tg().sel, at, angles) : nullptr;
            const progs::ServerVm vm;
            const int             type  = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_type)) : -1;
            const int             mask  = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_mask)) : -1;
            const int             slots = e ? beastarmour::slots(e) : 0;
            // Independently breakable segments start equipped with their owner (e.g. the scrag's tail).
            const auto worn = [&](int base)
            {
                int bits = base & slots;
                for (int i = agarmor::NumPieces; i < agarmor::NumMaskBits; ++i)
                {
                    if (!(slots & (1 << i)))
                        continue;
                    const int owner = beastarmour::bitOwner(e, i);
                    if (owner >= 0 && owner < agarmor::NumPieces && (base & (1 << owner)))
                        bits |= 1 << i;
                }
                return bits;
            };
            const int  core   = worn(3 | (e ? beastarmour::cuirassGroup(e) : 0));
            const bool rolled = rolls && *rolls == before + 1.f;
            bool       ok     = e && slots > 0 && rolled == (c.armour == 5);
            if (c.armour == 5)
            {
                ok = ok && type >= 1 && type <= 3 && mask != 0 && (mask & ~slots) == 0;
            }
            else if (c.armour == 0)
            {
                ok = ok && type == 0 && mask == 0;
            }
            else
            {
                const bool typeOk = c.armour < 4 ? type == c.armour : type >= 1 && type <= 3;
                const bool maskOk = c.pieces == 0   ? mask == core
                                    : c.pieces == 1 ? mask == slots
                                                    : (mask & core) == core && mask == worn(mask & agarmor::allPieces);
                ok                = ok && typeOk && maskOk;
                between           = between || (c.pieces == 2 && mask != core && mask != slots);
            }
            verdict(ok,
                    va("%s, %s: type %d, pieces %d (slots %d, core %d), %s",
                       classname,
                       c.what,
                       type,
                       mask,
                       slots,
                       core,
                       rolled ? "rolled" : "roll held"));
            if (e)
            {
                hostRemove(toolact::actor(), NUM_FOR_EDICT(e));
            }
        }
    }
    verdict(between, "beasts: Random pieces some of the rest (neither the core alone nor every slot, once at least)");
    for (int i = 0; i < 5; i++)
    {
        Cvar_SetQuick(chances[i], kept[i]);
    }
    Cvar_SetQuick(&vr_toolgun_beast_armor, vr_toolgun_beast_armor.default_string);
    Cvar_SetQuick(&vr_toolgun_beast_pieces, vr_toolgun_beast_pieces.default_string);
    toolgun::selectSpawnable(-1, false);
    verdict(vr_toolgun_beast_armor.value == 5.f && vr_toolgun_beast_pieces.value == 1.f,
            "beasts: Armour By Skill, Pieces Full again");
}

// vr_toolgun_armed_armor_test: the Armed Humanoid page's Armour and Pieces on what it spawns: a grunt and an enforcer
// (the table's rows 0 and 1), every Armour (None .. Random) by every Pieces (Chest+Helmet, Full, Random), spawned ahead
// of the player as the spawn tool does (spawnChoice), checked and removed; the Monsters page's on the beasts (beastArmourTest);
// then Reset and Clear putting both back to their defaults. Ends on "toolgun armour test: N passed, M failed".
void armedArmourTest_f()
{
    const toolact::HostScope host{Cmd_LocalSeat()};
    int                      passed = 0, failed = 0;
    const auto               verdict = [&](bool ok, const char* what)
    {
        Con_Printf("toolgun armour test: %s: %s\n", ok ? "PASS" : "FAIL", what);
        (ok ? passed : failed)++;
    };
    armedRefresh();
    const progs::FieldOffsets& f = fields();
    if (!sv.active || svs.maxclients < 1 || !armedCat.valid || armedCat.kindCount < 2 || f.vr_ar_type < 0 ||
        f.vr_ar_mask < 0)
    {
        verdict(false, "a game with the armed monsters' table (grunt, enforcer) and the armour's fields");
        qvr::testkit::verdict("toolgun armour test", passed, failed);
        return;
    }
    glm::vec3 at{0.f}, angles{0.f};
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        const float yaw = glm::radians(player->v.angles[1]);
        at              = glm::vec3{player->v.origin[0] + za::cos(yaw) * 128.f,
                                    player->v.origin[1] + za::sin(yaw) * 128.f,
                                    player->v.origin[2] + 1.f};
        angles          = glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f};
    }
    constexpr const char* kindModels[2]  = {"progs/vrgrunt.mdl", "progs/vrenforcer.mdl"};
    constexpr const char* armourNames[5] = {"None", "Green", "Yellow", "Red", "Random"};
    constexpr const char* piecesNames[3] = {"Chest+Helmet", "Full", "Random"};
    for (int kind = 0; kind < 2; kind++)
    {
        Cvar_SetValueQuick(&vr_toolgun_armed_kind, static_cast<float>(kind));
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon, -1.f); // (its fists: the quickest spawn)
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon2, 0.f);
        toolgun::armed::choose();
        for (int armour = 0; armour < 5; armour++)
        {
            for (int pieces = 0; pieces < 3; pieces++)
            {
                Cvar_SetValueQuick(&vr_toolgun_armed_armor, static_cast<float>(armour));
                Cvar_SetValueQuick(&vr_toolgun_armed_pieces, static_cast<float>(pieces));
                edict_t*              e = spawnChoice(tg().sel, at, angles);
                const progs::ServerVm vm;
                const int             type  = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_type)) : -1;
                const int             mask  = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ar_mask)) : -1;
                const char*           model = e ? PR_GetString(e->v.model) : "";
                const bool typeOk = armour == 0 ? type == 0 : armour < 4 ? type == armour : type >= 1 && type <= 3;
                const bool maskOk = armour == 0   ? mask == 0
                                    : pieces == 0 ? mask == 3
                                    : pieces == 1 ? mask == 1023
                                                  : (mask & 3) == 3 && mask <= 1023;
                char       what[160];
                q_snprintf(what,
                           sizeof(what),
                           "%s, %s, %s: %s type %d, pieces %d",
                           kind ? "enforcer" : "grunt",
                           armourNames[armour],
                           piecesNames[pieces],
                           model,
                           type,
                           mask);
                verdict(e && !ZA_STRCMP(model, kindModels[kind]) && typeOk && maskOk, what);
                if (e)
                {
                    hostRemove(toolact::actor(), NUM_FOR_EDICT(e));
                }
            }
        }
    }
    beastArmourTest(verdict, at, angles);
    Cvar_SetValueQuick(&vr_toolgun_armed_armor, 3.f);
    Cvar_SetValueQuick(&vr_toolgun_armed_pieces, 2.f);
    armedReset_f();
    verdict(vr_toolgun_armed_armor.value == 0.f && vr_toolgun_armed_pieces.value == 1.f,
            "Reset: Armour None, Pieces Full again");
    Cvar_SetValueQuick(&vr_toolgun_armed_armor, 2.f);
    Cvar_SetValueQuick(&vr_toolgun_armed_pieces, 0.f);
    armedClear_f();
    verdict(vr_toolgun_armed_armor.value == 0.f && vr_toolgun_armed_pieces.value == 1.f,
            "Clear: Armour None, Pieces Full again");
    qvr::testkit::verdict("toolgun armour test", passed, failed);
}

// vr_toolgun_armed_icons_test: every kind the Armed Humanoid page lists has a preview (the kind's gunless model drawn
// as an icon, the tile's and the page's picture), AD's death guard and crossbow knight too (their models are made as
// they load). Ends on "toolgun armed icons test: N passed, M failed".
void armedIconsTest_f()
{
    int passed = 0, failed = 0;
    armedRefresh();
    if (!sv.active || !armedCat.valid || armedCat.kindCount < 1)
    {
        Con_Printf("toolgun armed icons test: FAIL: a game with the armed monsters' table\n");
        qvr::testkit::verdict("toolgun armed icons test", passed, 1);
        return;
    }
    for (int k = 0; k < armedCat.kindCount; k++)
    {
        (void)toolgun::icons::get(armedCat.kinds[k].model, 0, false); // (asked for: made below)
    }
    toolgun::icons::makePending(armedMaxKinds * 2);
    for (int k = 0; k < armedCat.kindCount; k++)
    {
        const bool ok = toolgun::icons::get(armedCat.kinds[k].model, 0, false) != nullptr;
        Con_Printf("toolgun armed icons test: %s: %s (%s)\n",
                   ok ? "PASS" : "FAIL",
                   armedCat.kinds[k].name,
                   armedCat.kinds[k].model);
        (ok ? passed : failed)++;
    }
    qvr::testkit::verdict("toolgun armed icons test", passed, failed);
}

// vr_toolgun_armed_pair_test: the Armed Humanoid page's two hands (armedPairs: its Left Hand list) and what the spawn tool
// makes of them (spawnChoice): a grunt with a gun and an axe or a dagger (the replacements' gun and axe: QC vr_ag_gunaxe),
// two guns, two blades; never a blade then a gun, nor a big gun with a blade. Ends on "toolgun pair test: N passed, M failed".
void armedPairTest_f()
{
    const toolact::HostScope host{Cmd_LocalSeat()};
    int                      passed = 0, failed = 0;
    const auto               verdict = [&](bool ok, const char* what)
    {
        Con_Printf("toolgun pair test: %s: %s\n", ok ? "PASS" : "FAIL", what);
        (ok ? passed : failed)++;
    };
    armedRefresh();
    const progs::FieldOffsets& f = fields();
    if (!sv.active || svs.maxclients < 1 || !armedCat.valid || armedCat.kindCount < 1 || f.vr_ag_wid < 0 ||
        f.vr_ag_wid2 < 0 || f.vr_ag_gunaxe < 0)
    {
        verdict(false, "a game with the armed monsters' table and the armed grunts' fields");
        qvr::testkit::verdict("toolgun pair test", passed, failed);
        return;
    }
    glm::vec3 at{0.f}, angles{0.f};
    {
        const progs::ServerVm vm;
        const edict_t*        player = toolact::actor();
        if (!player)
            return;
        const float yaw = glm::radians(player->v.angles[1]);
        at              = glm::vec3{player->v.origin[0] + za::cos(yaw) * 128.f,
                                    player->v.origin[1] + za::sin(yaw) * 128.f,
                                    player->v.origin[2] + 1.f};
        angles          = glm::vec3{0.f, player->v.angles[1] + 180.f, 0.f};
    }
    struct Case
    {
        int         code, code2;
        bool        pairs, gunAxe;
        const char* what;
    };
    // (WID_SHOTGUN 4, WID_NAILGUN 6, WID_ROCKET_LAUNCHER 10, WID_AXE 2, WID_CROWBAR 17, the dagger 105, WID_GRUNTGUN 15)
    constexpr Case cases[] = {
        {4, 2, true, true, "shotgun + axe: a gun and an axe"},
        {15, 2, true, true, "Burst Rifle + axe: a gun and an axe"},
        {4, 105, true, true, "shotgun + dagger: a gun and a dagger"},
        {4, 6, true, false, "shotgun + nailgun: two guns"},
        {2, 17, true, false, "axe + crowbar: two blades"},
        {2, 4, false, false, "axe + shotgun: not offered (the gun goes in the right hand)"},
        {10, 2, false, false, "rocket launcher + axe: not offered (too big for one hand)"},
    };
    Cvar_SetValueQuick(&vr_toolgun_armed_kind, 0.f); // (the grunt)
    for (const Case& c : cases)
    {
        const bool offered = armedPairs(0, c.code, c.code2);
        char       what[200];
        q_snprintf(what, sizeof(what), "%s: offered %d", c.what, offered);
        if (!offered || !c.pairs)
        {
            verdict(offered == c.pairs, what);
            continue;
        }
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon, static_cast<float>(c.code));
        Cvar_SetValueQuick(&vr_toolgun_armed_weapon2, static_cast<float>(c.code2));
        toolgun::armed::choose();
        edict_t*              e = spawnChoice(tg().sel, at, angles);
        const progs::ServerVm vm;
        const int             wid    = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ag_wid)) : -9;
        const int             wid2   = e ? static_cast<int>(progs::fieldFloat(e, f.vr_ag_wid2)) : -9;
        const bool            gunAxe = e && progs::fieldFloat(e, f.vr_ag_gunaxe) != 0.f;
        const za::SizeT       n      = ZA_STRLEN(what);
        q_snprintf(what + n, sizeof(what) - n, ", spawned %s holding %d and %d, gun and axe %d", e ? "one" : "none", wid, wid2, gunAxe);
        verdict(e && wid > 0 && wid2 > 0 && wid != wid2 && gunAxe == c.gunAxe &&
                    tg().sel.value2 == static_cast<float>(c.code2),
                what);
        if (e)
        {
            hostRemove(toolact::actor(), NUM_FOR_EDICT(e));
        }
    }
    armedDefaults();
    qvr::testkit::verdict("toolgun pair test", passed, failed);
}

// vr_toolgun_menu: the panel opened or closed (as B/Y).
void menu_f()
{
    toolgun::panel::toggle();
}

// vr_toolgun_next [-1]: the next tool (as the gun's stick press), or the one before.
void next_f()
{
    const int step  = Cmd_Argc() > 1 && Q_atoi(Cmd_Argv(1)) < 0 ? -1 : 1;
    const int count = static_cast<int>(Tool::Count);
    toolgun::setTool((static_cast<int>(currentTool()) + step + count) % count);
}

// (systool, sysaudit Toolgun 4) The panel's buttons as tool actions: the seat's own (served for its player; a remote
// client's sent, before: host-only code that did nothing there), or, with no toolgun in the seat's hand, the host's
// console's (trusted; not hosting: nothing).
toolact::Result submitOwn(const toolact::Action& a)
{
    return toolgun::heldHand() >= 0 || !toolact::hosting() ? toolact::submit(a) : toolact::submitHost(a);
}

// vr_toolgun_unfreeze_all: every frozen prop falls again, but those a player holds (UnfreezeAll).
void unfreezeAll_f()
{
    toolact::Action a;
    a.op = toolact::Op::UnfreezeAll;
    (void)submitOwn(a);
}

void unjoinAll_f()
{
    toolact::Action a;
    a.op  = toolact::Op::Unjoin;
    a.num = 0; // (every prop's)
    (void)submitOwn(a);
}

// vr_toolgun_scale_reset: the aimed prop (or the last scaled) back to its size (a Scale action of 1).
void scaleReset_f()
{
    const int num = tg().gizmo.num ? tg().gizmo.num : tg().aim.target;
    if (num <= 0)
    {
        Con_Printf("toolgun: no prop to reset\n");
        return;
    }
    toolact::Action a;
    a.op                    = toolact::Op::Scale;
    a.num                   = num;
    a.a                     = glm::vec3{1.f};
    const toolact::Result r = submitOwn(a);
    if (r.ok || r.sent)
    {
        Con_Printf("toolgun: %d back to its size%s\n", num, r.sent ? " (asked of the server)" : "");
    }
}

// vr_toolgun_status: the tool, the hand, the aim and what is held, pinned and joined (tests).
void toolgunStatus_f()
{
    const progs::ServerVm vm;
    const Aim&            a = tg().aim;
    Con_Printf("toolgun: hand %d, tool %s, panel %s, adjust %d, screen \"%s\"\n",
               toolgun::heldHand(),
               toolNames[static_cast<int>(currentTool())],
               toolgun::panel::shown() ? "open" : "closed",
               tg().adjust ? 1 : 0,
               toolgun::screenText());
    if (tg().drag.num)
    {
        Con_Printf("toolgun: physgun holds %d, distance %.1f, turn %.1f %.1f %.1f\n",
                   tg().drag.num,
                   tg().drag.distance,
                   tg().drag.turn[0],
                   tg().drag.turn[1],
                   tg().drag.turn[2]);
    }
    if (a.valid)
    {
        Con_Printf("toolgun: aim from %.1f %.1f %.1f dir %.2f %.2f %.2f, world at %.0f, target %d %s at %.0f\n",
                   a.from.x,
                   a.from.y,
                   a.from.z,
                   a.dir.x,
                   a.dir.y,
                   a.dir.z,
                   a.worldDistance,
                   a.target,
                   !a.target ? "-"
                   : toolact::hosting()
                       ? PR_GetString(EDICT_NUM(a.target)->v.classname)
                       // (toolsync3: a remote client has no server edicts -- EDICT_NUM was a Host_Error -- its model)
                       : replicaModel(a.target, "?"),
                   a.targetDistance);
    }
    if (a.valid && a.target && toolact::hosting()) // (the server's: a remote client has none)
    {
        edict_t* e = EDICT_NUM(a.target);
        Con_Printf("toolgun: target %d at %.1f %.1f %.1f, %s, %d joints\n",
                   a.target,
                   e->v.origin[0],
                   e->v.origin[1],
                   e->v.origin[2],
                   box3d::isPinned(a.target) ? "pinned" : "loose",
                   box3d::toolJointCount(a.target));
    }
    Con_Printf("toolgun: selection %s, ghost %s at %.0f %.0f %.0f yaw %.0f\n",
               tg().sel.valid ? tg().sel.label : "none",
               tg().ghost ? "shown" : "none",
               tg().ghostOrigin.x,
               tg().ghostOrigin.y,
               tg().ghostOrigin.z,
               tg().ghostAngles.y);
    if (tg().sel.valid && tg().sel.twoPoint)
    {
        Con_Printf("toolgun: two-point %s, first point %s at %.1f %.1f %.1f\n",
                   tg().sel.label,
                   tg().twoSet ? "set" : "none",
                   tg().twoAt.x,
                   tg().twoAt.y,
                   tg().twoAt.z);
    }
    if (currentTool() == Tool::Spawn)
    {
        Con_Printf("toolgun: ghost offsets %.1f %.1f %.1f, turn %.1f %.1f %.1f, held %s %s, %s\n",
                   tg().offset.x,
                   tg().offset.y,
                   tg().offset.z,
                   tg().turn.x,
                   tg().turn.y,
                   tg().turn.z,
                   gh().ghostHold.move >= 0 ? (gh().ghostHold.move == HAND_MAIN ? "move:main" : "move:off") : "move:none",
                   gh().ghostHold.turn >= 0 ? (gh().ghostHold.turn == HAND_MAIN ? "turn:main" : "turn:off") : "turn:none",
                   gh().ghostHold.fixed ? "fixed" : "following");
        if (tg().ghostEnt && tg().ghostLooked)
        {
            // (as the item will be once placed: its probe's, GhostLook)
            const GhostLook& l = gh().ghostLook;
            Con_Printf("toolgun: ghost drawn %s at %.1f %.1f %.1f, scale %.3f, offset %.1f %.1f %.1f (probed)\n",
                       l.model,
                       tg().ghostEnt->origin[0],
                       tg().ghostEnt->origin[1],
                       tg().ghostEnt->origin[2],
                       1.f + l.vr.scale.x,
                       l.vr.offset.x,
                       l.vr.offset.y,
                       l.vr.offset.z);
        }
        else if (tg().ghostEnt)
        {
            Con_Printf("toolgun: ghost drawn %s at %.1f %.1f %.1f\n",
                       tg().ghostEnt->model ? tg().ghostEnt->model->name : "?",
                       tg().ghostEnt->origin[0],
                       tg().ghostEnt->origin[1],
                       tg().ghostEnt->origin[2]);
        }
        for (int h = 0; h < 2; h++)
        {
            if (const entity_t* w = tg().ghostParts[h]; w && tg().ghostEnt)
            {
                // (an armed monster's held weapon: its place from the body's)
                Con_Printf("toolgun: ghost holds %s in its %s hand at %.1f %.1f %.1f from it, angles %.0f %.0f %.0f\n",
                           w->model ? w->model->name : "?",
                           h ? "left" : "right",
                           w->origin[0] - tg().ghostEnt->origin[0],
                           w->origin[1] - tg().ghostEnt->origin[1],
                           w->origin[2] - tg().ghostEnt->origin[2],
                           w->angles[0],
                           w->angles[1],
                           w->angles[2]);
            }
        }
        if (gh().ghostHold.move >= 0)
        {
            const glm::vec3& p = hands::current().pos[gh().ghostHold.move];
            const glm::vec3& v = hands::current().vel[gh().ghostHold.move];
            Con_Printf("toolgun: the holding hand at %.1f %.1f %.1f, moving %.1f %.1f %.1f, followed %.1f %.1f %.1f\n",
                       p.x,
                       p.y,
                       p.z,
                       v.x,
                       v.y,
                       v.z,
                       gh().ghostHold.seen.x,
                       gh().ghostHold.seen.y,
                       gh().ghostHold.seen.z);
        }
    }
    // (A remote client's hold read from his copy: EDICT_NUM there was a Host_Error, no server edicts: review H3's test.)
    EntityRead held;
    if (tg().drag.num && readEntity(tg().drag.num, held))
    {
        Con_Printf("toolgun: physgun holds %d at %.0f %.0f %.0f (distance %.0f), angles %.1f %.1f %.1f\n",
                   tg().drag.num,
                   held.origin.x,
                   held.origin.y,
                   held.origin.z,
                   tg().drag.distance,
                   held.angles.x,
                   held.angles.y,
                   held.angles.z);
        if (tg().drag.part >= 0 && toolact::hosting())
        {
            // (A ragdoll's held part's and root part's places, either way it is held: the physgun ragdoll test's jitter.)
            const glm::vec3  p    = box3d::ragdollPoint(tg().drag.num, tg().drag.part, glm::vec3{0.f}, true);
            const glm::vec3  root = box3d::ragdollPoint(tg().drag.num, 0, glm::vec3{0.f}, true);
            const glm::vec3& to   = tg().drag.last;
            glm::vec3        grip{0.f}, r0{0.f};
            const int        holder = progs::clientSlot(progs::loopbackPlayer(Cmd_LocalSeat()));
            const float      lag    = tg().drag.ragdoll && box3d::physgunRagdollPoints(holder, grip, r0)
                                          ? glm::distance(grip, to)
                                          : -1.f;
            Con_Printf("toolgun: rag %s %.3f %d %.2f %.2f %.2f r %.2f %.2f %.2f g %.2f %.2f %.2f e %.1f\n",
                       tg().drag.ragdoll ? "spring" : "origin",
                       qcvm->time - tg().drag.since,
                       tg().drag.part,
                       p.x,
                       p.y,
                       p.z,
                       root.x,
                       root.y,
                       root.z,
                       to.x,
                       to.y,
                       to.z,
                       lag);
        }
    }
    if (tg().gizmo.num)
    {
        const glm::vec3 k = propScale(tg().gizmo.num);
        Con_Printf("toolgun: gizmo on %d, scale %.2f %.2f %.2f, handle %d (held %d), centre %.1f %.1f %.1f, half %.1f %.1f %.1f\n",
                   tg().gizmo.num,
                   k.x,
                   k.y,
                   k.z,
                   tg().gizmo.hover,
                   tg().gizmo.held,
                   tg().gizmo.centre.x,
                   tg().gizmo.centre.y,
                   tg().gizmo.centre.z,
                   tg().gizmo.half.x,
                   tg().gizmo.half.y,
                   tg().gizmo.half.z);
    }
    Con_Printf("toolgun: joints %d\n", box3d::toolJointCount(0));
}

} // namespace qvr::toolgun::local

void qvr::toolgun::registerCommands()
{
    Cmd_AddCommand("vr_toolgun_spawnlist", spawnlist_f); // AD support
    Cmd_AddCommand("vr_toolgun_spawn_test", spawnTest_f);
    Cmd_AddCommand("vr_toolgun_spawn_trace", spawnTrace_f);
    Cmd_AddCommand("vr_toolgun_tworope_test", twoPointTest_f);
    registerRopeGhostTest(); // (toolpreview: vr_toolgun_ropeghost_test)
    Cmd_AddCommand("vr_toolgun_select", select_f);
    Cmd_AddCommand("vr_toolgun_select_armed", selectArmed_f);
    Cmd_AddCommand("vr_toolgun_armed_list", armedList_f);
    Cmd_AddCommand("vr_toolgun_armed_pair_test", armedPairTest_f);
    Cmd_AddCommand("vr_toolgun_armed_icons_test", armedIconsTest_f);
    Cmd_AddCommand("vr_toolgun_pick", pick_f);
    Cmd_AddCommand("vr_toolgun_reset", reset_f);
    Cmd_AddCommand("vr_toolgun_test_aim", testAim_f);
    Cmd_AddCommand("vr_toolgun_test_trigger", testTrigger_f);
    Cmd_AddCommand("vr_toolgun_seen", seen_f);
    Cmd_AddCommand("vr_toolgun_armed_reset", armedReset_f);
    Cmd_AddCommand("vr_toolgun_armed_clear", armedClear_f);
    Cmd_AddCommand("vr_toolgun_armed_armor_test", armedArmourTest_f);
    Cmd_AddCommand("vr_toolgun_armed_infected_test", armedInfectedTest_f);
    Cmd_AddCommand("vr_toolgun_armed_elite_test", armedEliteTest_f);
    Cmd_AddCommand("vr_toolgun_armed_altammo_test", armedAltAmmoTest_f);
    Cmd_AddCommand("vr_toolgun_menu", menu_f);
    Cmd_AddCommand("vr_toolgun_next", next_f);
    Cmd_AddCommand("vr_toolgun_unfreeze_all", unfreezeAll_f);
    Cmd_AddCommand("vr_toolgun_unjoin_all", unjoinAll_f);
    Cmd_AddCommand("vr_toolgun_scale_reset", scaleReset_f);
    Cmd_AddCommand("vr_toolgun_status", toolgunStatus_f);
    toolact::registerCommands();   // vr_toolact (the server's), _wire, _stats, _check (vr_toolact.cpp)
    permanent::registerCommands(); // vr_toolgun_permanent_list, _test (vr_permanent.cpp)
}
