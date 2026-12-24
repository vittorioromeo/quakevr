// Shared preset data and choice synchronization. Presentation and device policy stay in the menus.
#include "vr_gfxpresets.hpp"
#include "vr_gameplaypresets.hpp"
#include "vr_gorepresets.hpp"
#include "vr_presets.hpp"
#include "vr_process.hpp"
#include "cvar.h"
#include "Zancle/Math/Clamp.hpp"
#include "vr_cvars.hpp"

namespace qvr::gfxpresets
{
using presetcore::D;

// A row of the table: a setting and its value at Off, Low, Medium, High and Ultra. D: the setting's default (its
// default_string, vr_defaults.cfg's included), so High, all D, is the game as shipped.
// Every setting a preset sets (and My Settings keeps). Off is Quake's own look (flat dynamic lights, no shadows, no
// bumps, no post-processing); Low and Medium trade the costliest effects for frame time (archive/ROUND22.md, "Graphics
// presets": what each costs); High is the defaults; Ultra goes past them where a fast card has more to give.
// clang-format off
constexpr presetcore::Row presetRows[] = {
    //                                   Off      Low      Medium   High  Ultra
    // Shadows and dynamic lights (vr_lighting.cpp)
    {&vr_shadow_dlights,              {"0",     "2",     "4",     D,    "12"}},
    {&vr_shadow_dlight_size,          {"256",   "256",   "512",   D,    D}},
    {&vr_shadow_maplights,            {"0",     "0",     "2",     D,    "6"}},
    {&vr_shadow_maplight_size,        {"512",   "512",   "512",   D,    D}},
    {&vr_shadow_filter,               {"1",     "1",     "1",     D,    D}},
    {&vr_shadow_atlas,                {"4096",  "4096",  "4096",  D,    D}},
    {&vr_shadow_distance,             {"1024",  "1024",  "1536",  D,    "4096"}},
    {&vr_shadow_muzzleflash,          {"0",     "0",     "0",     D,    D}},
    {&vr_dlight_models,               {"0",     D,       D,       D,    D}},
    {&vr_dlight_angle,                {"0",     D,       D,       D,    D}},
    {&vr_entity_shadows,              {"0",     D,       D,       D,    D}},
    {&vr_model_lighting,              {"0",     D,       D,       D,    D}},
    // The look: Quake's in Off, the defaults from Low up
    {&vr_light_contrast,              {"1",     D,       D,       D,    D}},
    {&vr_ambient_light,               {"0",     D,       D,       D,    D}}, // Quake's maps have no fill light of their own (Off: none; the default, 0.1, from Low up)
    {&vr_bloom,                       {"0",     D,       D,       D,    D}},
    {&vr_tonemap,                     {"0",     D,       D,       D,    D}}, // the float scene and tone curve (vr_tonemap.cpp)
    {&vr_grade,                       {"0",     D,       D,       D,    D}},
    {&vr_flash_scale,                 {"1",     D,       D,       D,    D}},
    {&vr_explosion_light_scale,       {"1",     D,       D,       D,    D}},
    {&vr_colored_lights,              {"0",     D,       D,       D,    D}},
    {&vr_dlight_uncapped,             {"0",     D,       D,       D,    D}},
    {&vr_dlight_falloff,              {"0",     D,       D,       D,    D}},
    {&vr_specular,                    {"0",     D,       D,       D,    D}},
    {&vr_model_light_parity,          {"0",     D,       D,       D,    D}},
    {&vr_model_ambient_dir,           {"0",     D,       D,       D,    D}}, // directional ambient on models (vr_ambient.cpp)
    {&vr_model_light_grid,            {"0",     D,       D,       D,    D}}, // models lit by the baked light grid (Off: Quake's floor light)
    {&vr_rim_light,                   {"0",     D,       D,       D,    D}}, // (vr_envmap.cpp)
    {&vr_viewmodel_minlight,          {"24",    D,       D,       D,    D}},
    {&vr_texture_smooth,              {"0",     D,       D,       D,    D}},
    {&vr_alpha_coverage,              {"0",     D,       D,       D,    D}}, // fences' mips as Quake's
    // Lights from things (vr_emissive.cpp)
    {&vr_projectile_lights,           {"0",     D,       D,       D,    D}}, // hell knights' flames, plasma bolts...
    {&vr_lavanail_lights,             {"0",     "4",     D,       D,    D}},
    {&vr_lavagun_light,               {"0",     D,       D,       D,    D}},
    {&vr_beam_lights,                 {"0",     "0",     D,       D,    D}}, // the lightning's stream of lights
    {&vr_flame_lights,                {"0",     "1",     D,       D,    D}}, // the flamethrowers'
    {&vr_torch_lights,                {"0",     "4",     D,       D,    "12"}},
    {&vr_weapon_screen_light,         {"0",     D,       D,       D,    D}},
    {&vr_gadget_light,                {"0",     D,       D,       D,    D}},
    {&vr_screen_glow,                 {"0",     D,       D,       D,    D}},
    {&vr_screen_text_glow,            {"0",     D,       D,       D,    D}},
    {&vr_weapon_glow,                 {"0",     D,       D,       D,    D}},
    {&vr_weapon_reflections,          {"0",     "0",     D,       D,    D}}, // (vr_envmap.cpp)
    {&vr_adgun_plasma_fx,             {"0",     D,       D,       D,    D}}, // AD's plasma bolts' arcs
    // Surfaces: bumps, parallax, detail, carved holes, marks
    {&vr_normalmaps,                  {"0",     "0",     D,       D,    D}}, // (next map)
    {&vr_parallax,                    {"0",     "0",     D,       D,    D}},
    // The relief's own depth written only in Ultra (off by default since config 192): its programs lose early depth
    // testing, 1.3 ms of an AD fight's 3.3 ms eye frame even split (archive/ROUND22.md, "Parallax depth write's cost")
    {&vr_parallax_depth_write,        {D,       D,       D,       D,    "1"}},
    {&vr_parallax_steps,              {D,       D,       D,       D,    "24"}},
    {&vr_detail,                      {"0",     "0",     D,       D,    D}}, // (off by default)
    {&vr_decal_carve,                 {"0",     "0",     D,       D,    D}},
    {&vr_adgun_fx_scorch,             {"0",     D,       D,       D,    D}}, // the flamethrowers' scorch marks
    // Ambient occlusion (vr_ao.cpp)
    {&vr_ao_dynamic,                  {"0",     "0",     D,       D,    D}},
    {&vr_ao_brush,                    {"0",     "0",     D,       D,    D}},
    {&vr_ao_models,                   {"0",     "0",     D,       D,    D}},
    // Particles (vr_particles.cpp)
    {&vr_water_splash,                {"0",     D,       D,       D,    D}},
    {&vr_particle_light,              {"0",     D,       D,       D,    D}},
    {&vr_soft_particles,              {"0",     "0",     D,       D,    D}},
    {&vr_particle_halfres,            {D,       D,       D,       D,    "0"}}, // Ultra: all at full resolution
    {&vr_particle_max_screen,         {"0.1",   "0.1",   "0.12",  D,    D}},
    // Quake VR's own smoke and debris (release 1.1 audit): none in Quake's look; fewer glowing chunks' lights on Low,
    // as its torch and lava nail lights
    {&vr_gunfx_smoke,                 {"0",     D,       D,       D,    D}}, // the muzzle's smoke cone
    {&vr_gunfx_wisps,                 {"0",     D,       D,       D,    D}}, // the barrels' smoke wisps after firing
    {&vr_muzzle_smoke_enemies,        {"0",     D,       D,       D,    D}}, // grunts' and enforcers' muzzle smoke
    {&vr_explosion_debris,            {"0",     D,       D,       D,    D}},
    {&vr_explosion_debris_lights,     {"0",     "4",     D,       D,    D}},
    // Liquids (vr_water.cpp), teleporters (vr_portals.cpp), heat haze (vr_haze.cpp)
    {&vr_water_waves,                 {"0",     D,       D,       D,    D}},
    {&vr_water_fresnel,               {"0",     D,       D,       D,    D}},
    {&vr_water_reflections,           {"0",     D,       D,       D,    D}},
    {&vr_water_glints,                {"0",     D,       D,       D,    D}},
    {&vr_water_lava_glow,             {"0",     D,       D,       D,    D}},
    {&vr_water_underwater,            {"0",     D,       D,       D,    D}},
    {&vr_water_wobble,                {"0",     D,       D,       D,    D}},
    {&vr_water_refraction,            {"0",     "0",     D,       D,    D}},
    {&vr_water_caustics,              {"0",     "0",     D,       D,    D}},
    {&vr_water_geo_waves,             {"0",     "0",     D,       D,    D}},
    {&vr_water_foam,                  {"0",     "0",     D,       D,    D}},
    {&vr_water_ripples,               {"0",     "0",     D,       D,    D}},
    {&vr_portals,                     {"0",     "0",     D,       D,    D}},
    {&vr_heat_haze,                   {"0",     "0",     D,       D,    D}},
    {&vr_heat_haze_half,              {"1",     "1",     "1",     D,    D}}, // full size from High (his notes 2026-10-26)
    // Grass (vr_grass.cpp): off in Quake's look and Low, on from Medium up
    {&vr_grass,                       {"0",     "0",     D,       D,    D}},
    {&vr_grass_distance,              {D,       "1200",  "1600",  D,    "3600"}}, // (thinned out with distance)
};
// clang-format on

constexpr const char* levelNames[levelCount] = {"Off (Quake)", "Low", "Medium", "High", "Ultra"};

constexpr presetcore::Table table{"graphics",
                                  "Options > Graphics Presets",
                                  presetRows,
                                  static_cast<int>(sizeof(presetRows) / sizeof(presetRows[0])),
                                  levelNames,
                                  levelCount};
} // namespace qvr::gfxpresets
namespace qvr::gameplaypresets
{
using presetcore::D;

// Every gameplay switch a preset sets: Classic, Light, Unleashed (D: the default, so Unleashed, all D, is the game as
// shipped). The author's decision row by row: docs/vr-port/GAMEPLAY_PRESET.md (a "?" there marks a taste call). Most of
// the QC's are read as a monster spawns or a map starts: a level applied mid-map shows fully from the next map.
// clang-format off
constexpr presetcore::Row rows[] = {
    //                                   Classic  Light  Unleashed
    // Monsters: who they are and what they carry
    {&vr_agrunt_repl,                   {"0",     "0",   D}}, // armed grunts and enforcers
    {&vr_agknight,                      {"0",     "0",   D}}, // armed knights
    {&vr_agdknight,                     {"0",     "0",   D}}, // armed death knights
    {&vr_agogre,                        {"0",     "0",   D}}, // armed ogres
    {&vr_grunt_burst,                   {"0",     "0",   D}}, // grunts' 3-round bursts (0: id's shotgun)
    {&vr_enemy_drops,                   {"2",     "2",   D}}, // monsters drop their weapons (2: never)
    {&vr_enemy_held_drops,              {"0",     D,     D}}, // a dying monster's own weapon to take (0: scenery)
    {&vr_ammobox_drops,                {"2",     "2",   D}}, // ammo boxes drop weapons (2: never)
    {&vr_adgun_drops,                   {"0",     "0",   D}}, // AD soldiers drop their guns
    {&vr_admelee_drops,                 {"0",     "0",   D}}, // AD melee monsters drop their weapons
    {&vr_monster_health,                {"0",     "0",   D}}, // big monsters' health cut (0: Quake's)
    // Monsters: how they fight and move
    {&vr_ai_enhanced,                   {"0",     "0",   D}}, // stealth AI (0: Quake's sight and hearing)
    {&vr_nav,                           {"0",     D,     D}}, // navmesh paths
    {&vr_mhull,                         {"0",     D,     D}}, // monsters' narrower hulls
    {&vr_enemy_shove,                   {"0",     "0",   D}}, // grunts, enforcers and vores shove you
    {&vr_enemy_melee_arc,               {"0",     D,     D}}, // a melee blow lands only in its arc
    {&vr_enemy_melee_space,             {"0",     D,     D}}, // melee attackers kept off your head
    {&vr_enemy_aim_cone,                {"0",     D,     D}}, // ranged shots leave along their facing
    {&vr_enemy_liquid_damage,           {"0",     D,     D}}, // monsters burn in lava, drown
    {&vr_portals_monsters,              {"0",     D,     D}}, // monsters walk through teleporters
    {&vr_portals_ai,                    {"0",     D,     D}}, // monsters see you through teleporters
    // Hits, knockdowns and bodies
    {&vr_knockdown,                     {"0",     "0",   D}},
    {&vr_kdtrig,                        {"0",     "0",   D}}, // ragdoll triggers (stairs, ledges, blasts)
    {&vr_hit_stagger,                   {"0",     "0",   D}},
    {&vr_ragimpact,                     {"0",     "0",   D}}, // flung bodies hurt what they hit
    {&vr_legsweep,                      {"0",     "0",   D}},
    {&vr_hit_push,                      {"0",     D,     D}}, // heavy hits shove monsters
    {&vr_kill_push,                     {"0",     D,     D}}, // killing blows throw the bodies
    {&vr_positional_damage,             {"0",     D,     D}}, // head and limb damage
    {&vr_ragdoll,                       {"0",     D,     D}},
    {&vr_ragdoll_active,                {"0",     "0",   D}}, // dying bodies stumble as active ragdolls
    {&vr_corpse_collide,                {"0",     D,     D}}, // corpses in the physics
    // Your fighting
    {&vr_parry,                         {"0",     D,     D}},
    {&vr_bash,                          {"0",     D,     D}},
    {&vr_counter,                       {"0",     D,     D}},
    {&vr_headbutt,                      {"0",     D,     D}},
    {&vr_deflect,                       {"0",     D,     D}}, // batting projectiles back
    {&vr_parry_stamina,                 {"0",     "0",   D}},
    {&vr_shove_stamina,                 {"0",     "0",   D}},
    {&vr_stamina_speed,                 {"0",     "0",   D}},
    {&vr_weight_stamina,                {"0",     "0",   D}},
    {&vr_climb_stamina,                 {"0",     "0",   D}},
    {&vr_foegrab,                       {"0",     D,     D}}, // holding living enemies
    {&vr_foegrab_ragdoll,               {"0",     "0",   D}}, // limb grabs: held enemies become active ragdolls
    {&vr_embed,                         {"0",     D,     D}}, // blades stick in bodies (0: thrown axes alone)
    {&vr_grenade_catch,                 {"0",     D,     D}}, // grenades as physics (0: Quake's)
    {&vr_grenade_shoot,                 {"0",     D,     D}}, // shots set grenades off
    {&vr_bullettime_enabled,            {"0",     "0",   D}},
    {&vr_reload_mode,                   {"0",     D,     D}}, // 0: the guns fire from the reserve
    // A gun's own reloading mode (-1: follows vr_reload_mode): Classic leaves none to override the "no reloading".
    {&vr_reload_mode_shot,              {"-1",    D,     D}},
    {&vr_reload_mode_sshot,             {"-1",    D,     D}},
    {&vr_reload_mode_nail,              {"-1",    D,     D}},
    {&vr_reload_mode_snail,             {"-1",    D,     D}},
    {&vr_reload_mode_gl,                {"-1",    D,     D}},
    {&vr_reload_mode_prox,              {"-1",    D,     D}},
    {&vr_reload_mode_rl,                {"-1",    D,     D}},
    {&vr_reload_mode_light,             {"-1",    D,     D}},
    {&vr_reload_mode_widow,             {"-1",    D,     D}},
    {&vr_reload_mode_adplasma,          {"-1",    D,     D}},
    {&vr_reload_mode_npistol,           {"-1",    D,     D}},
    {&vr_reload_mode_revolver,          {"-1",    D,     D}},
    // Flat-screen play's own reloading (at the hips, whatever the modes above): Classic has none there either.
    {&vr_flat_reload,                   {"0",     D,     D}},
    // Recoil on everywhere (his call, 2026-11-15): the models' own baked kick is always cancelled (vr_kickcancel.cpp),
    // so at 0 a gun had no kick at all, not Quake's.
    {&vr_weapon_recoil,                 {D,       D,     D}},
    // The world
    {&vr_portals_walk,                  {"0",     D,     D}}, // seamless teleporters (0: Quake's teleport)
    {&vr_teleporter_pair_exits,         {"0",     D,     D}},
    {&vr_crates,                        {"0",     D,     D}},
    {&vr_explobox_physics,              {"0",     D,     D}}, // explosive boxes pushed and carried (0: fixed, id's)
    {&vr_debris_rocks,                  {"0",     D,     D}},
    {&vr_debris_bricks,                 {"0",     D,     D}},
    {&vr_closequarters,                 {"0",     "0",   D}}, // slowed walking into a monster
    {&vr_lootbeams,                     {"0",     D,     D}},
};
// clang-format on

constexpr int               rowCount               = static_cast<int>(sizeof(rows) / sizeof(rows[0]));
constexpr const char*       levelNames[levelCount] = {"Classic", "Light", "Unleashed"};
constexpr presetcore::Table table{"gameplay", "Options > Gameplay Presets", rows, rowCount, levelNames, levelCount};
} // namespace qvr::gameplaypresets
namespace qvr::gorepresets
{
using presetcore::D;

// What Minimal keeps: the blood of a hit (Hit Blood 0.6x), its small splats on the model (wounds) and the bullet and
// blast marks. What it drops: every blood stain on the world (vr_gore 0: no sprays, pools, runs, drips, gib splats),
// blood streams and spurts, drips, mist, bloody feet and hands, blood on your gear, the small gibs and brain chunks (a
// gibbing is Quake's few chunks: vr_smallgibs 0, vr_gib_limbs 0), beheading, limbs cut off or popped, teeth, and the
// dents hits press into the models (vr_gore_dents 0).
// Off is that with no hit blood either and no blood painted on models (archive/ROUND25.md, "Gore preset").
// clang-format off
constexpr presetcore::Row rows[] = {
    //                                  Full Minimal  Off
    // Stains and sprays on the world
    {&vr_gore, {D, "0", "0"}},
    {&vr_gore_spray, {D, "0", "0"}},
    {&vr_gore_pools, {D, "0", "0"}},
    {&vr_gore_drips, {D, "0", "0"}},
    {&vr_gore_wound_drips, {D, "0", "0"}},
    {&vr_gore_stick_thrown, {D, "0", "0"}},
    {&vr_gore_strands, {D, "0", "0"}},
    {&vr_gore_backsplatter, {D, "0", "0"}},
    {&vr_gore_mist, {D, "0", "0"}},
    {&vr_gore_mist_haze, {D, "0", "0"}},
    {&vr_gore_flow, {D, "0", "0"}},
    {&vr_gore_smear, {D, "0", "0"}},
    {&vr_gore_sheen, {D, "0", "0"}},
    {&vr_gib_blood, {D, "0", "0"}},
    {&vr_water_blood, {D, "0", "0"}},
    // Streams and spurts
    {&vr_gore_streams, {D, "0", "0"}},
    // Feet, hands and gear
    {&vr_footprints, {D, "0", "0"}},
    {&vr_handprints, {D, "0", "0"}},
    {&vr_gore_hands, {D, "0", "0"}},
    {&vr_gore_spatter, {D, "0", "0"}},
    {&vr_gore_spatter_gibs, {D, "0", "0"}},
    {&vr_gore_gear, {D, "0", "0"}},
    {&vr_gore_gear_nearby, {D, "0", "0"}},
    {&vr_gore_gear_drops, {D, "0", "0"}},
    {&vr_gore_spread, {D, "0", "0"}},
    // Your own wounds
    {&vr_player_gore, {D, "0", "0"}},
    {&vr_body_blood, {D, "0", "0"}},
    {&vr_body_blood_marks, {D, "0", "0"}},
    {&vr_body_blood_floor, {D, "0", "0"}},
    // Chunks, heads and limbs
    {&vr_smallgibs, {D, "0", "0"}},
    {&vr_smallgibs_player, {D, "0", "0"}},
    {&vr_smallgibs_brains, {D, "0", "0"}},
    {&vr_gib_limbs, {D, "0", "0"}},
    {&vr_decap, {D, "0", "0"}},
    {&vr_limbs, {D, "0", "0"}},
    {&vr_teeth, {D, "0", "0"}},
    // Dents pressed into the models
    {&vr_gore_dents, {D, "0", "0"}},
    // The blood of a hit, and painted on the models
    {&vr_blood_amount, {D, "0.4", "0"}},
    {&vr_wounds, {D, D, "0"}},
};
// clang-format on

constexpr int rowCount = static_cast<int>(sizeof(rows) / sizeof(rows[0]));

// The levels: a choice less one (choiceFull 1 is level 0).
constexpr const char* levelNames[] = {"Full", "Minimal", "Off"};

constexpr presetcore::Table table{"gore", "Options > Gameplay > Gore", rows, rowCount, levelNames, 3};
} // namespace qvr::gorepresets

namespace qvr
{
namespace
{
// A process has one mounted game directory and one set of cvars for every local seat.
// Nested cvar callbacks during an apply must not issue another preset command.
struct Presets
{
    presetcore::Kind gfx{gfxpresets::table};
    presetcore::Kind gameplay{gameplaypresets::table};
    presetcore::Kind gore{gorepresets::table};
    bool             applyingGore{};
    bool             syncingClassic{};
};
mem::Process<Presets> presets;
} // namespace
} // namespace qvr
namespace qvr::gfxpresets
{
presetcore::Kind& kind()
{
    return presets.gfx;
}
int matchingLevel()
{
    return kind().matchingLevel();
}

} // namespace qvr::gfxpresets
namespace qvr::gameplaypresets
{
presetcore::Kind& kind()
{
    return presets.gameplay;
}
bool classicActive()
{
    return gfxpresets::matchingLevel() == 0 && gorepresets::matching() == gorepresets::choiceMinimal &&
           kind().matchingLevel() == levelClassic;
}

void syncClassic()
{
    const float shown = classicActive() ? 1.f : 0.f;
    if (vr_classic_quake.value != shown)
    {
        presets.syncingClassic = true;
        Cvar_SetValueQuick(&vr_classic_quake, shown);
        presets.syncingClassic = false;
    }
}

bool syncingClassic()
{
    return presets.syncingClassic;
}
} // namespace qvr::gameplaypresets
namespace qvr::gorepresets
{
presetcore::Kind& kind()
{
    return presets.gore;
}
void apply(int choice)
{
    choice               = za::clamp(choice, choiceFull, choiceOff);
    presets.applyingGore = true;
    kind().apply(choice - choiceFull);
    Cvar_SetValueQuick(&vr_gore_preset, static_cast<float>(choice));
    presets.applyingGore = false;
}

int matching()
{
    const int level = kind().matchingLevel();
    return level < 0 ? choiceCustom : level + choiceFull;
}

bool restoreMine()
{
    presets.applyingGore = true;
    const bool kept      = kind().restoreMine();
    presets.applyingGore = false;
    sync();
    return kept;
}

const char* stateName()
{
    return kind().stateName();
}

void sync()
{
    const int shown = matching();
    if (static_cast<int>(vr_gore_preset.value) != shown)
    {
        presets.applyingGore = true;
        Cvar_SetValueQuick(&vr_gore_preset, static_cast<float>(shown));
        presets.applyingGore = false;
    }
}

bool applyingChoice()
{
    return presets.applyingGore;
}
} // namespace qvr::gorepresets
