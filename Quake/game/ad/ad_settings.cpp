// ad_settings.cpp -- the game code of QuakeC's ad/ad_settings.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/frikbot.h"
#include "decls/vr_ad.h"
#include "gview/ad/ad_settings.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_display_version = 9902;
constexpr int ad_display_playinfo = 9903;
constexpr int ad_display_customkeys = 9904;
constexpr int ad_CycleThroughHuds = 9905;
constexpr int ad_impulse_playeronly = 9906;
constexpr int ad_impulse_devonlymode = 9907;
constexpr int ad_impulse_notvalid = 9908;
constexpr int ad_impulse_activecameras = 9909;
constexpr int ad_impulse_dmcoopmode = 9910;
constexpr int ad_impulse_cooponlymode = 9911;
constexpr int ad_impulse_skill03only = 9912;
constexpr int ad_ImpulseCommands = 9913;
constexpr int ad_update_worldspawn = 9914;
constexpr int ad_sycn_worldspawn = 9915;
constexpr int ad_sync_serverflags = 9916;
constexpr int ad_update_configflag = 9917;
constexpr int ad_query_configflag = 9918;
constexpr int ad_query_temp1flag = 9919;
constexpr int ad_showbits_configflag = 9920;
constexpr int ad_sync_configflag = 9921;
constexpr int ad_display_configflag = 9922;
constexpr int ad_givesigil = 9923;
constexpr int ad_givekey = 9924;
constexpr int ad_toggleautoaim = 9925;
constexpr int ad_toggleprojsize = 9926;
constexpr int ad_togglezaware = 9927;
constexpr int ad_togglepixels = 9928;
constexpr int ad_togglefootstep = 9929;
constexpr int ad_toggleliquiddmg = 9930;
constexpr int ad_toggleshotgunproj = 9931;
constexpr int ad_toggleshotguncase = 9932;
constexpr int ad_togglenomwheelskip = 9933;
constexpr int ad_toggletrackmissile = 9934;
constexpr int ad_togglecoopartifacts = 9935;
constexpr int ad_togglecoopweapons = 9936;
constexpr int ad_togglecoopammoboxes = 9937;
constexpr int ad_togglecoophealth = 9938;
constexpr int ad_togglecooppowerups = 9939;
constexpr int ad_query_weathersystem = 9940;
constexpr int ad_toggleweather = 9941;
constexpr int ad_togglebodyremoval = 9942;
constexpr int ad_togglenotargetblock = 9943;
constexpr int ad_display_randomizer = 9944;
constexpr int ad_display_randflags = 9945;
constexpr int ad_display_randupgrade = 9946;
constexpr int ad_reset_randomizer = 9947;
constexpr int ad_togglehpmax = 9948;
constexpr int ad_toggleupgradeaxe = 9949;
constexpr int ad_toggleupgradehook = 9950;
constexpr int ad_toggleupgradessg = 9951;
constexpr int ad_toggleupgradelg = 9952;
constexpr int ad_toggledevhelpers = 9953;
constexpr int ad_CycleParticleDebug = 9954;
constexpr int ad_CheatCommand = 9955;
constexpr int ad_AirTankCheat = 9956;
constexpr int ad_LavaShieldCheat = 9957;
constexpr int ad_BlastBeltCheat = 9958;
constexpr int ad_JumpBootsCheat = 9959;
constexpr int ad_SharpshooterCheat = 9960;
constexpr int ad_NailPiercerCheat = 9961;
constexpr int ad_EnvSuitCheat = 9962;
constexpr int ad_PentagramCheat = 9963;
constexpr int ad_InvisibleCheat = 9964;
constexpr int ad_QuadDamageCheat = 9965;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm active_nl {67163}; // ") active\n"
constexpr game::StrImm air_tank_cheat_nl {67312}; // "............. Air Tank Cheat\n"
constexpr game::StrImm all_items_are_randomly_rotated_nl {67203}; // "+ All items are randomly rotated\n"
constexpr game::StrImm all_items_use_center_origin_nl {67201}; // "+ All items use center origin\n"
constexpr game::StrImm all_items_use_corner_origin_nl {67202}; // "- All items use corner origin\n"
constexpr game::StrImm all_monsters_start_in_passive_mode {67220}; // "+ All monsters start in passive mode\n"
constexpr game::StrImm always_use_sprite_particles_nl {67135}; // "Always use sprite particles\n"
constexpr game::StrImm ammo_hp_item_are_offset_nl {67134}; // "Ammo/HP item are offset\n"
constexpr game::StrImm ang {67094}; // ") Ang ("
constexpr game::StrImm arcane_dimensions_v {67089}; // "...... Arcane Dimensions V"
constexpr game::StrImm arcane_key_inventory_msg_disabled_nl {67221}; // "- Arcane Key Inventory Msg disabled\n"
constexpr game::StrImm arcane_key_inventory_msg_enabled_nl {67222}; // "+ Arcane Key Inventory Msg enabled\n"
constexpr game::StrImm auto_aim_state {67258}; // "......... Auto aim state ("
constexpr game::StrImm axe_upgrade_from_inventory_nl {67174}; // "+ Axe Upgrade from inventory\n"
constexpr game::StrImm axe_upgrade_in_quake_rc_nl {67173}; // "* Axe Upgrade in quake.rc\n"
constexpr game::StrImm beta {67091}; // " (Beta"
constexpr game::StrImm blast_belt_cheat_nl {67314}; // "............. Blast Belt Cheat\n"
constexpr game::StrImm bleeding_hot_pause {67200}; // "+ Bleeding %/HoT/Pause ("
constexpr game::StrImm blurry_nl {67269}; // "blurry)\n"
constexpr game::StrImm boost_grapple_hook_style_nl {67300}; // "......... BOOST Grapple Hook Style\n"
constexpr game::StrImm cannot_work_active_nl {67114}; // "] cannot work, ............ active!\n"
constexpr game::StrImm cannot_work_active_nl_2 {67115}; // "] cannot work, ......... active!\n"
constexpr game::StrImm changing {67120}; // "....... Changing ("
constexpr game::StrImm cl_nocsqc {67098}; // "cl_nocsqc"
constexpr game::StrImm client_server_qc_hud_disabled_nl {67159}; // "- Client Server QC HUD disabled\n"
constexpr game::StrImm client_server_qc_hud_enabled_nl {67160}; // "+ Client Server QC HUD enabled\n"
constexpr game::StrImm coop_ammo_boxes_respawn {67280}; // ".......... COOP Ammo Boxes Respawn ("
constexpr game::StrImm coop_ammo_boxes_respawn_false_nl {67250}; // "- COOP ammo boxes respawn FALSE\n"
constexpr game::StrImm coop_ammo_boxes_respawn_true_nl {67251}; // "+ COOP ammo boxes respawn TRUE\n"
constexpr game::StrImm coop_drop_artifacts {67278}; // ".......... COOP Drop Artifacts ("
constexpr game::StrImm coop_health_packs_respawn {67281}; // ".......... COOP Health Packs Respawn ("
constexpr game::StrImm coop_health_packs_respawn_false_nl {67252}; // "- COOP health packs respawn FALSE\n"
constexpr game::StrImm coop_health_packs_respawn_true_nl {67253}; // "+ COOP health packs respawn TRUE\n"
constexpr game::StrImm coop_powerups_respawn {67282}; // ".......... COOP Powerups Respawn ("
constexpr game::StrImm coop_powerups_respawn_false_nl {67254}; // "- COOP powerups respawn FALSE\n"
constexpr game::StrImm coop_powerups_respawn_true_nl {67255}; // "+ COOP powerups respawn TRUE\n"
constexpr game::StrImm coop_weapons_respawn {67279}; // ".......... COOP Weapons Respawn ("
constexpr game::StrImm coop_weapons_respawn_false_nl {67249}; // "- COOP weapons respawn FALSE\n"
constexpr game::StrImm coop_weapons_respawn_true_nl {67248}; // "+ COOP weapons respawn TRUE\n"
constexpr game::StrImm crispy_nl {67271}; // "crispy)\n"
constexpr game::StrImm dev_helpers_are {67308}; // "......... Dev Helpers are ("
constexpr game::StrImm dev_helpers_mark_arrow_disabled_nl {67212}; // "- Dev helpers (mark/arrow) disabled\n"
constexpr game::StrImm dev_helpers_mark_arrow_enabled_nl {67213}; // "+ Dev helpers (mark/arrow) enabled\n"
constexpr game::StrImm disabled_nl {67265}; // "Disabled)\n"
constexpr game::StrImm does_not_work_at_the_moment {67113}; // "] does not work at the moment!\n"
constexpr game::StrImm does_not_work_in_or_mode {67116}; // "] does not work in .. or .... mode!\n"
constexpr game::StrImm dp_features {67241}; // "+ DP features ( "
constexpr game::StrImm enabled_nl {67266}; // "Enabled)\n"
constexpr game::StrImm endless_jump_boots_cheat_nl {67315}; // "............. Endless Jump Boots Cheat\n"
constexpr game::StrImm enemy_player_footsteps_nl {67146}; // "Enemy/player footsteps\n"
constexpr game::StrImm engine_does_not_support_weather_nl {67283}; // "......... Engine does not support weather.\n"
constexpr game::StrImm environmental_suit_cheat_nl {67318}; // "............. Environmental Suit Cheat\n"
constexpr game::StrImm fog {67242}; // "FOG "
constexpr game::StrImm footstep_sounds_disabled_nl {67208}; // "- footstep sounds disabled\n"
constexpr game::StrImm footstep_sounds_enabled_nl {67209}; // "+ footstep sounds enabled\n"
constexpr game::StrImm footsteps {67272}; // "......... footsteps ("
constexpr game::StrImm fte_features {67246}; // "+ FTE features ( "
constexpr game::StrImm fte_sv_pointparticles {67286}; // "FTE_SV_POINTPARTICLES"
constexpr game::StrImm gfog {67233}; // "+ Gfog ("
constexpr game::StrImm global_fog_default_not_defined_nl {67235}; // "* Global fog default not defined\n"
constexpr game::StrImm grapple_hook_nl_nl {67141}; // "Grapple Hook\n\n"
constexpr game::StrImm grapple_hook_removed_nl {67301}; // "......... Grapple Hook Removed!\n"
constexpr game::StrImm hazard_dmg_wa {67225}; // "+ Hazard dmg Wa ("
constexpr game::StrImm impulse {67110}; // "[Impulse "
constexpr game::StrImm impulse_custom_huds_are_disabled_nl {67099}; // "[IMPULSE] Custom HUDS are disabled!\n"
constexpr game::StrImm impulse_custom_huds_not_supported_nl {67097}; // "[IMPULSE] Custom HUDS not supported!\n"
constexpr game::StrImm inventory_updated {67257}; // "...... Inventory updated ("
constexpr game::StrImm l_nl {67153}; // ") L\n"
constexpr game::StrImm la {67227}; // ") La ("
constexpr game::StrImm large_nl {67263}; // "LARGE)\n"
constexpr game::StrImm large_projectile_collision_nl {67195}; // "+ Large Projectile Collision\n"
constexpr game::StrImm lava_shield_cheat_nl {67313}; // "............. Lava Shield Cheat\n"
constexpr game::StrImm lg_upgrade_from_inventory_nl {67187}; // "+ LG Upgrade from inventory\n"
constexpr game::StrImm lg_upgrade_in_quake_rc_nl {67186}; // "* LG Upgrade in quake.rc\n"
constexpr game::StrImm lightstyle_compiler_lights_at {67240}; // "+ Lightstyle compiler lights at ("
constexpr game::StrImm line_grapple_hook_added_nl {67303}; // "......... LINE Grapple Hook Added\n"
constexpr game::StrImm live_data_detected_nl {67150}; // "............ LIVE data detected\n"
constexpr game::StrImm map_gravity_has_changed {67239}; // "+ Map gravity has changed ("
constexpr game::StrImm map_load_reset_sync_nl {67119}; // "............ MAP LOAD reset/sync\n"
constexpr game::StrImm max_hp_mega {67295}; // "......... Max HP/Mega ("
constexpr game::StrImm missile_tracking_uses_default_nl {67224}; // "- Missile tracking uses default\n"
constexpr game::StrImm monster_body_removal {67293}; // "......... Monster body removal ("
constexpr game::StrImm monster_dead_body_check_floor_nl {67218}; // "+ Monster dead body check floor\n"
constexpr game::StrImm monster_dead_body_fade_away_nl {67216}; // "+ Monster dead body fade away\n"
constexpr game::StrImm monster_liquid_damage {67273}; // "......... Monster Liquid Damage ("
constexpr game::StrImm monster_liquid_damage_disabled_nl {67210}; // "- monster liquid damage disabled\n"
constexpr game::StrImm monster_liquid_damage_enabled_nl {67211}; // "+ monster liquid damage enabled\n"
constexpr game::StrImm monster_liquid_damage_nl {67148}; // "Monster Liquid damage\n"
constexpr game::StrImm mouse_wheel_ng_sng_skip {67276}; // "......... Mouse Wheel NG/SNG skip ("
constexpr game::StrImm mwheel_ng_sng_skip_disabled_nl {67214}; // "- MWheel ng/sng skip disabled\n"
constexpr game::StrImm mwheel_ng_sng_skip_enabled_nl {67215}; // "+ MWheel ng/sng skip enabled\n"
constexpr game::StrImm mwheel_ng_sng_skip_nl {67147}; // "MWheel NG/SNG Skip\n"
constexpr game::StrImm n0 {67125}; // " 0 "
constexpr game::StrImm n0_classic_quake_hud_nl {67109}; // "0 = Classic Quake HUD!\n"
constexpr game::StrImm n1 {67124}; // " 1 "
constexpr game::StrImm n1_inventory_around_middle_nl {67100}; // "1 = Inventory Around middle\n"
constexpr game::StrImm n2_inventory_on_screen_sides_nl {67101}; // "2 = Inventory on Screen Sides\n"
constexpr game::StrImm n3_blank_nl {67102}; // "3 = Blank\n"
constexpr game::StrImm n4_classic_doom_inspired_nl {67103}; // "4 = Classic Doom Inspired!\n"
constexpr game::StrImm n5_quake_champions_inspired_nl {67104}; // "5 = Quake Champions Inspired!\n"
constexpr game::StrImm n6_extra_wide_single_bar_nl {67105}; // "6 = Extra Wide Single Bar\n"
constexpr game::StrImm n7_clustered_around_crosshair_nl {67106}; // "7 = Clustered Around Crosshair\n"
constexpr game::StrImm n8_blank_nl {67107}; // "8 = Blank\n"
constexpr game::StrImm n9_blank_nl {67108}; // "9 = Blank\n"
constexpr game::StrImm nail_piercer_cheat_nl {67317}; // "............. Nail Piercer Cheat\n"
constexpr game::StrImm new_game_detected_nl {67151}; // "............ new game detected\n"
constexpr game::StrImm nl {67092}; // " \n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_3 {53510}; // "\n"
constexpr game::StrImm nl_4 {67122}; // "--------------------------------------\n"
constexpr game::StrImm nl_5 {67123}; // ".....................\n"
constexpr game::StrImm nl_6 {67142}; // "--\n"
constexpr game::StrImm nl_7 {67149}; // "-----------------------------------\n"
constexpr game::StrImm nl_cl_particles_rain_0_nl {67291}; // "\ncl_particles_rain 0\n"
constexpr game::StrImm nl_cl_particles_rain_1_nl {67289}; // "\ncl_particles_rain 1\n"
constexpr game::StrImm nl_cl_particles_snow_0_nl {67292}; // "\ncl_particles_snow 0\n"
constexpr game::StrImm nl_cl_particles_snow_1_nl {67290}; // "\ncl_particles_snow 1\n"
constexpr game::StrImm nl_configflag {67121}; // "\n........ Configflag ("
constexpr game::StrImm nl_gl_texturemode_gl_linear_mipmap {67268}; // "\ngl_texturemode GL_LINEAR_MIPMAP_LINEAR\n"
constexpr game::StrImm nl_gl_texturemode_gl_nearest_mipmap {67270}; // "\ngl_texturemode GL_NEAREST_MIPMAP_LINEAR\n"
constexpr game::StrImm nl_mod_settings {67152}; // "\n........ MOD Settings ("
constexpr game::StrImm nl_nl_is_empty_nl {67096}; // "-[ .................... ]-\n\nIs Empty!\n"
constexpr game::StrImm nl_r_part_rain_0_nl {67288}; // "\nr_part_rain 0\n"
constexpr game::StrImm nl_r_part_rain_1_nl {67287}; // "\nr_part_rain 1\n"
constexpr game::StrImm nl_you_have_the_following_nl {67095}; // "-[ .................... ]-\nYou have the following\n\n"
constexpr game::StrImm no_axe_upgrade_detected_nl {67175}; // "- NO Axe upgrade detected\n"
constexpr game::StrImm no_fade_away_for_monster_bodies {67217}; // "- No fade away for monster bodies\n"
constexpr game::StrImm no_floor_checks_for_monster_bodies {67219}; // "- No floor checks for monster bodies\n"
constexpr game::StrImm no_grapple_hook_detected_nl {67178}; // "- NO Grapple Hook detected\n"
constexpr game::StrImm no_lg_upgrade_detected_nl {67188}; // "- NO LG upgrade detected\n"
constexpr game::StrImm no_missile_tracking_on_death_nl {67223}; // "+ No missile tracking on death\n"
constexpr game::StrImm no_ssg_upgrade_detected_nl {67183}; // "- NO SSG upgrade detected\n"
constexpr game::StrImm notarget_item_block {67294}; // "......... notarget item block ("
constexpr game::StrImm off_nl {67260}; // "OFF)\n"
constexpr game::StrImm on_nl {67259}; // "ON)\n"
constexpr game::StrImm only_works_for_nl {67111}; // "] only works for ...........\n"
constexpr game::StrImm only_works_in_mode_nl {67112}; // "] only works in ......... mode!\n"
constexpr game::StrImm only_works_in_mode_nl_2 {67117}; // "] only works in .... mode!\n"
constexpr game::StrImm org {67093}; // "...... Org ("
constexpr game::StrImm particle_debug_level {67309}; // "......... Particle debug level ("
constexpr game::StrImm particle_system_disabled_nl {67155}; // "- Particle System disabled\n"
constexpr game::StrImm particle_system_enabled_nl {67154}; // "+ Particle System enabled\n"
constexpr game::StrImm particle_weather_system {67285}; // "......... Particle weather system ("
constexpr game::StrImm patch {67090}; // " Patch "
constexpr game::StrImm pentagram_of_protection_cheat_nl {67319}; // "............. Pentagram of Protection Cheat\n"
constexpr game::StrImm plasma_gun_added_nl {67307}; // "......... Plasma Gun Added\n"
constexpr game::StrImm plasma_gun_damage {67197}; // "+ Plasma gun damage ("
constexpr game::StrImm plasma_gun_nl {67140}; // "Plasma Gun\n"
constexpr game::StrImm plasma_gun_removed_nl {67306}; // "......... Plasma Gun Removed\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_fall_damage {67231}; // "+ Player Fall Damage ("
constexpr game::StrImm player_fall_speed_high {67230}; // "+ Player Fall Speed High ("
constexpr game::StrImm player_fall_speed_low {67229}; // "+ Player Fall Speed Low ("
constexpr game::StrImm player_fall_water_damage {67232}; // "+ Player Fall Water Damage ("
constexpr game::StrImm player_jump_height {67228}; // "+ Player jump height ("
constexpr game::StrImm player_max_hp {67198}; // "+ Player Max HP ("
constexpr game::StrImm player_proj_size {67261}; // "......... Player proj size ("
constexpr game::StrImm player_weapon_autoaim_disabled_nl {67204}; // "+ Player weapon autoaim disabled\n"
constexpr game::StrImm player_weapon_autoaim_enabled_nl {67205}; // "- Player weapon autoaim enabled\n"
constexpr game::StrImm quad_damage_cheat_nl {67321}; // "............. Quad Damage Cheat\n"
constexpr game::StrImm rain {67244}; // "RAIN "
constexpr game::StrImm removing_grapple_hook_nl {67298}; // "......... Removing Grapple Hook!\n"
constexpr game::StrImm removing_shadow_axe_nl {67302}; // "......... Removing Shadow Axe!\n"
constexpr game::StrImm ring_of_shadows_cheat_nl {67320}; // "............. Ring of Shadows Cheat\n"
constexpr game::StrImm rp {66956}; // ")"
constexpr game::StrImm rp_lp {67234}; // ")("
constexpr game::StrImm rp_space_dash_space_lp {67296}; // ") - ("
constexpr game::StrImm rune_1_nl {67126}; // "Rune 1\n"
constexpr game::StrImm rune_2_nl {67127}; // "Rune 2\n"
constexpr game::StrImm rune_3_nl {67128}; // "Rune 3\n"
constexpr game::StrImm rune_4_nl {67129}; // "Rune 4\n"
constexpr game::StrImm saved1 {51099}; // "saved1"
constexpr game::StrImm saved1_sprite_particles_enabled_nl {67167}; // "- Saved1 Sprite Particles enabled\n"
constexpr game::StrImm saved2 {51100}; // "saved2"
constexpr game::StrImm saved2_enemy_player_footsteps_off_nl {67168}; // "- Saved2 Enemy/player footsteps off\n"
constexpr game::StrImm saved3 {51101}; // "saved3"
constexpr game::StrImm saved3_shotgun_casings_disabled_nl {67169}; // "- Saved3 Shotgun casings disabled\n"
constexpr game::StrImm saved4 {51102}; // "saved4"
constexpr game::StrImm saved4_shotgun_projectiles_disabled_nl {67170}; // "- Saved4 Shotgun Projectiles disabled\n"
constexpr game::StrImm scratch1 {51103}; // "scratch1"
constexpr game::StrImm scratch1_csqc_hud {67162}; // "+ Scratch1 CSQC Hud ("
constexpr game::StrImm scratch2 {51104}; // "scratch2"
constexpr game::StrImm scratch2_seed {67164}; // "+ Scratch2 Seed ("
constexpr game::StrImm scratch3 {51105}; // "scratch3"
constexpr game::StrImm scratch3_chaos_mode {67165}; // "+ Scratch3 Chaos mode ("
constexpr game::StrImm scratch4 {51106}; // "scratch4"
constexpr game::StrImm scratch4_skill_4_evil_enabled_nl {67166}; // "+ Scratch4 Skill 4 (EVIL) enabled\n"
constexpr game::StrImm server_side_engine_hud_active_nl {67161}; // "* Server side engine HUD active\n"
constexpr game::StrImm server_updated {67256}; // "....... Server updated ("
constexpr game::StrImm serverflag_has_active_data_nl_nl {67133}; // "Serverflag has active data\n\n"
constexpr game::StrImm shadow_axe_added_nl {67299}; // "......... Shadow Axe Added\n"
constexpr game::StrImm shadow_axe_nl {67138}; // "Shadow Axe\n"
constexpr game::StrImm shadow_axe_removed_nl {67297}; // "......... Shadow Axe Removed\n"
constexpr game::StrImm sharp_shooter_cheat_nl {67316}; // "............. Sharp Shooter Cheat\n"
constexpr game::StrImm shotgun_casing {67275}; // "......... Shotgun Casing ("
constexpr game::StrImm shotgun_casing_disabled_nl {67193}; // "- Shotgun casing disabled\n"
constexpr game::StrImm shotgun_casing_enabled_nl {67194}; // "+ Shotgun casing enabled\n"
constexpr game::StrImm shotgun_casings_nl {67144}; // "Shotgun casings\n"
constexpr game::StrImm shotgun_hitscan_system_nl {67190}; // "- Shotgun hitscan system\n"
constexpr game::StrImm shotgun_projectiles {67274}; // "......... Shotgun Projectiles ("
constexpr game::StrImm shotgun_projectiles_nl {67143}; // "Shotgun projectiles\n"
constexpr game::StrImm shotgun_projectiles_system_nl {67191}; // "+ Shotgun projectiles system\n"
constexpr game::StrImm skill {67199}; // ") Skill ("
constexpr game::StrImm skill_lvl_out_of_range_nl {67118}; // "] skill lvl out of range!\n"
constexpr game::StrImm skin_ladder {67247}; // "SKIN/LADDER "
constexpr game::StrImm sky_fog_default_not_defined_nl {67237}; // "* Sky fog default not defined\n"
constexpr game::StrImm skyfog_density_changed {67236}; // "+ Skyfog density changed ("
constexpr game::StrImm sl {67226}; // ") Sl ("
constexpr game::StrImm small_nl {67262}; // "SMALL)\n"
constexpr game::StrImm small_projectile_collision_nl {67196}; // "- Small Projectile Collision\n"
constexpr game::StrImm snow {67245}; // "SNOW "
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm spawn_bit_1_nl {67130}; // "Spawn bit 1\n"
constexpr game::StrImm spawn_bit_2_nl {67131}; // "Spawn bit 2\n"
constexpr game::StrImm spawn_bit_3_nl {67132}; // "Spawn bit 3\n"
constexpr game::StrImm sprite_dot_particles_only_nl {67156}; // "* Sprite/Dot particles ONLY\n"
constexpr game::StrImm ssg_upgrade_from_inventory_nl {67182}; // "+ SSG Upgrade from inventory\n"
constexpr game::StrImm ssg_upgrade_in_quake_rc_nl {67181}; // "* SSG Upgrade in quake.rc\n"
constexpr game::StrImm surf {67243}; // "SURF "
constexpr game::StrImm sv_aim {51109}; // "sv_aim"
constexpr game::StrImm temp1 {51115}; // "temp1"
constexpr game::StrImm texture_filtering {67267}; // ".......... texture filtering ("
constexpr game::StrImm tracking_missiles {67277}; // "......... Tracking Missiles ("
constexpr game::StrImm turn_off_dev_helpers_nl_nl {67137}; // "Turn OFF Dev helpers\n\n"
constexpr game::StrImm turn_on_particle_system_nl {67136}; // "Turn ON particle system\n"
constexpr game::StrImm use_impulse_245_to_get_silver {67311}; // "- Use Impulse 245 to get silver/gold keys!\n"
constexpr game::StrImm w_axe_upg_added_on_worldspawn {67172}; // "W Axe Upg Added on Worldspawn\n"
constexpr game::StrImm w_axe_upg_removed_on_worldspawn {67171}; // "W Axe Upg Removed on Worldspawn\n"
constexpr game::StrImm w_ghook_added_on_worldspawn_nl {67177}; // "W GHook Added on Worldspawn\n"
constexpr game::StrImm w_ghook_removed_on_worldspawn_nl {67176}; // "W GHook Removed on Worldspawn\n"
constexpr game::StrImm w_lg_upg_added_on_worldspawn {67185}; // "W LG Upg Added on Worldspawn\n"
constexpr game::StrImm w_lg_upg_removed_on_worldspawn {67184}; // "W LG Upg Removed on Worldspawn\n"
constexpr game::StrImm w_sg_casing_disabled_on_worldspawn {67192}; // "W SG Casing Disabled on worldspawn\n"
constexpr game::StrImm w_sg_projs_disabled_on_worldspawn {67189}; // "W SG Projs Disabled on worldspawn\n"
constexpr game::StrImm w_ssg_upg_added_on_worldspawn {67180}; // "W SSG Upg Added on Worldspawn\n"
constexpr game::StrImm w_ssg_upg_removed_on_worldspawn {67179}; // "W SSG Upg Removed on Worldspawn\n"
constexpr game::StrImm water_alpha_has_changed {67238}; // "+ Water Alpha has changed ("
constexpr game::StrImm weapon_cheat_command_nl {67310}; // "........... Weapon Cheat Command\n"
constexpr game::StrImm weather_particles_not_available_nl {67284}; // "......... Weather particles not available.\n"
constexpr game::StrImm weather_system_disabled_nl {67158}; // "- Weather System disabled\n"
constexpr game::StrImm weather_system_enabled_nl {67157}; // "+ Weather System enabled\n"
constexpr game::StrImm widowmaker_nl {67139}; // "Widowmaker\n"
constexpr game::StrImm widowmaker_shotgun_added_nl {67305}; // "......... Widowmaker Shotgun Added\n"
constexpr game::StrImm widowmaker_shotgun_removed_nl {67304}; // "......... Widowmaker Shotgun Removed\n"
constexpr game::StrImm z_aware_monster_combat_disabled_nl {67206}; // "- Z Aware Monster combat disabled\n"
constexpr game::StrImm z_aware_monster_combat_enabled_nl {67207}; // "+ Z Aware Monster combat enabled\n"
constexpr game::StrImm z_aware_monsters {67264}; // "......... Z Aware Monsters ("
constexpr game::StrImm z_aware_monsters_nl {67145}; // "Z aware monsters\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_settings.qc:83
void ad_display_version (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_version);
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self,"\b[INFO]\b Arcane Dimensions V");
	qc::sprint (self, qstr::arcane_dimensions_v);
	// ad_lftos(self, ad_mod_version, 1, 2, ad_BUFFER_SPRINT);
	qc::ad_lftos (self, G->ad_mod_version, 1.0f, 2.0f, G->VR_ATT_DAGGER_);
	// if (ad_mod_patch > 0) {
	if (G->ad_mod_patch > 0.0f)
	{
		// sprint(self, " Patch ");
		qc::sprint (self, qstr::patch);
		// sprint(self, ftos(rint(ad_mod_patch)));
		qc::sprint (self, Str (QI (bi::ftos (qbi::rint (G->ad_mod_patch)).bits ())));
	}
	// if (ad_mod_beta > 0) {
	if (G->ad_mod_beta > 0.0f)
	{
		// sprint(self, " (Beta");
		qc::sprint (self, qstr::beta);
		// sprint(self, ftos(rint(ad_mod_beta)));
		qc::sprint (self, Str (QI (bi::ftos (qbi::rint (G->ad_mod_beta)).bits ())));
		// sprint(self, ")");
		qc::sprint (self, qstr::rp);
	}
	// sprint(self, " \n");
	qc::sprint (self, qstr::nl);
	// };
}

// ad/ad_settings.qc:107
void ad_display_playinfo (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_playinfo);
	float t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self,"\b[INFO]\b Org ("); sprint(self,vtos(self.origin));
	qc::sprint (self, qstr::org);
	qc::sprint (self, Str (QI (bi::vtos (self->origin).bits ())));
	// sprint(self,") Ang ("); sprint(self,vtos(self.v_angle));
	qc::sprint (self, qstr::ang);
	qc::sprint (self, Str (QI (bi::vtos (self->v_angle).bits ())));
	// sprint(self,")\n");
	qc::sprint (self, qstr::nl_2);
	// };
}

// ad/ad_settings.qc:121
void ad_display_customkeys (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_customkeys);
	float ad_ckey_count, t0;
	int ad_ckey_str1 = I (77112); // (read before written on a path: the VM's slot)
	int ad_ckey_str2 = I (77113); // (read before written on a path: the VM's slot)
	int ad_ckey_str3 = I (77114); // (read before written on a path: the VM's slot)
	int ad_ckey_str4 = I (77115); // (read before written on a path: the VM's slot)
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_CKEYALL) {
	if ((float)((int)self->ad_moditems & (int)G->ad_IT_CKEYALL) != 0.0f)
	{
		// ad_ckey_count = 0;
		ad_ckey_count = 0.0f;
		// if (self.ad_moditems & ad_IT_CKEY1) {
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			// ad_ckey_str1 = self.ad_ckeyname1;
			ad_ckey_str1 = self->ad_ckeyname1.id ();
			// ad_ckey_count = ad_ckey_count + 1;
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY2) {
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			// if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname2;
			if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname2.id ();
				// else ad_ckey_str1 = self.ad_ckeyname2;
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname2.id ();
				// ad_ckey_count = ad_ckey_count + 1;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY3) {
		if ((float)((int)self->ad_moditems & (int)G->FL_FORCEGRABBABLE_) != 0.0f)
		{
			// if (ad_ckey_count == 2) ad_ckey_str3 = self.ad_ckeyname3;
			if (ad_ckey_count == 2.0f)
			{
				ad_ckey_str3 = self->ad_ckeyname3.id ();
				// else if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname3;
			}
			else if (ad_ckey_count == 1.0f)
			{
				ad_ckey_str2 = self->ad_ckeyname3.id ();
				// else ad_ckey_str1 = self.ad_ckeyname3;
			}
			else
			{
				ad_ckey_str1 = self->ad_ckeyname3.id ();
				// ad_ckey_count = ad_ckey_count + 1;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (self.ad_moditems & ad_IT_CKEY4) {
		if ((float)((int)self->ad_moditems & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
		{
			// if (ad_ckey_count == 3) ad_ckey_str4 = self.ad_ckeyname4;
			switch (qcpp_case (ad_ckey_count))
			{
				case 3:
					ad_ckey_str4 = self->ad_ckeyname4.id ();
					// else if (ad_ckey_count == 2) ad_ckey_str3 = self.ad_ckeyname4;
					break;
				case 2:
					ad_ckey_str3 = self->ad_ckeyname4.id ();
					// else if (ad_ckey_count == 1) ad_ckey_str2 = self.ad_ckeyname4;
					break;
				case 1:
					ad_ckey_str2 = self->ad_ckeyname4.id ();
					// else ad_ckey_str1 = self.ad_ckeyname4;
					break;
				default:
					ad_ckey_str1 = self->ad_ckeyname4.id ();
					// ad_ckey_count = ad_ckey_count + 1;
					break;
			}
			ad_ckey_count = ad_ckey_count + 1.0f;
		}
		// if (ad_ckey_count == 4)
		if (ad_ckey_count == 4.0f)
		{
			// ad_centerprint7 (self, "-[ \bArcane Key Inventory\b ]-\nYou have the following\n\n", ad_ckey_str1, "\n", ad_ckey_str2, "\n", ad_ckey_str3, ad_ckey_str4);
			qc::ad_centerprint7 (self,
			                     qstr::nl_you_have_the_following_nl,
			                     Str (ad_ckey_str1),
			                     qstr::nl_3,
			                     Str (ad_ckey_str2),
			                     qstr::nl_3,
			                     Str (ad_ckey_str3),
			                     Str (ad_ckey_str4));
			// else
			return;
		}
		// ad_centerprint7 (self, "-[ \bArcane Key Inventory\b ]-\nYou have the following\n\n", ad_ckey_str1, "\n", ad_ckey_str2, "\n", ad_ckey_str3, "\n");
		qc::ad_centerprint7 (self,
		                     qstr::nl_you_have_the_following_nl,
		                     Str (ad_ckey_str1),
		                     qstr::nl_3,
		                     Str (ad_ckey_str2),
		                     qstr::nl_3,
		                     Str (ad_ckey_str3),
		                     qstr::nl_3);
		// };
		return;
	}
	// ad_centerprint(self, "-[ \bArcane Key Inventory\b ]-\n\nIs Empty!\n");
	qc::ad_centerprint (self, qstr::nl_nl_is_empty_nl);
	// };
}

// ad/ad_settings.qc:174
void ad_CycleThroughHuds (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleThroughHuds);
	float ad_hudact, t0;
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (self.ad_ext_csqc == ad_FALSE) {
	if (self->ad_ext_csqc == G->cVR_OffHand)
	{
		// sprint(self, "[IMPULSE] Custom HUDS not supported!\n");
		qc::sprint (self, qstr::impulse_custom_huds_not_supported_nl);
		// return;
		return;
	}
	// if (cvar("cl_nocsqc") == 1 || cvar("scratch1") < 0) {
	if (bi::cvar (qstr::cl_nocsqc) == 1.0f || bi::cvar (qstr::scratch1) < 0.0f)
	{
		// sprint(self, "[IMPULSE] Custom HUDS are disabled!\n");
		qc::sprint (self, qstr::impulse_custom_huds_are_disabled_nl);
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_hudact = cvar("scratch1");
	ad_hudact = bi::cvar (qstr::scratch1);
	// ad_hudact = ad_hudact + 1;
	ad_hudact = ad_hudact + 1.0f;
	// if (ad_hudact > 9) ad_hudact = 0;
	if (ad_hudact > 9.0f)
	{
		ad_hudact = 0.0f;
	}
	// cvar_set("scratch1", ftos(ad_hudact));
	bi::cvar_set (qstr::scratch1, Str (QI (bi::ftos (ad_hudact).bits ())));
	// if (ad_hudact == 1) ad_centerprint(self, "1 = Inventory Around middle\n");
	if (ad_hudact == 1.0f)
	{
		qc::ad_centerprint (self, qstr::n1_inventory_around_middle_nl);
		// };
		return;
	}
	// else if (ad_hudact == 2) ad_centerprint(self, "2 = Inventory on Screen Sides\n");
	if (ad_hudact == 2.0f)
	{
		qc::ad_centerprint (self, qstr::n2_inventory_on_screen_sides_nl);
		// };
		return;
	}
	// else if (ad_hudact == 3) ad_centerprint(self, "3 = Blank\n");
	if (ad_hudact == 3.0f)
	{
		qc::ad_centerprint (self, qstr::n3_blank_nl);
		// };
		return;
	}
	// else if (ad_hudact == 4) ad_centerprint(self, "4 = Classic Doom Inspired!\n");
	if (ad_hudact == 4.0f)
	{
		qc::ad_centerprint (self, qstr::n4_classic_doom_inspired_nl);
		// };
		return;
	}
	// else if (ad_hudact == 5) ad_centerprint(self, "5 = Quake Champions Inspired!\n");
	if (ad_hudact == 5.0f)
	{
		qc::ad_centerprint (self, qstr::n5_quake_champions_inspired_nl);
		// };
		return;
	}
	// else if (ad_hudact == 6) ad_centerprint(self, "6 = Extra Wide Single Bar\n");
	if (ad_hudact == 6.0f)
	{
		qc::ad_centerprint (self, qstr::n6_extra_wide_single_bar_nl);
		// };
		return;
	}
	// else if (ad_hudact == 7) ad_centerprint(self, "7 = Clustered Around Crosshair\n");
	if (ad_hudact == 7.0f)
	{
		qc::ad_centerprint (self, qstr::n7_clustered_around_crosshair_nl);
		// };
		return;
	}
	// else if (ad_hudact == 8) ad_centerprint(self, "8 = Blank\n");
	if (ad_hudact == 8.0f)
	{
		qc::ad_centerprint (self, qstr::n8_blank_nl);
		// };
		return;
	}
	// else if (ad_hudact == 9) ad_centerprint(self, "9 = Blank\n");
	if (ad_hudact == 9.0f)
	{
		qc::ad_centerprint (self, qstr::n9_blank_nl);
		// };
		return;
	}
	// else ad_centerprint(self, "0 = Classic Quake HUD!\n");
	qc::ad_centerprint (self, qstr::n0_classic_quake_hud_nl);
	// };
}

// ad/ad_settings.qc:214
float ad_impulse_playeronly (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_playeronly);
	// if (!(self.flags & ad_FL_CLIENT)) {
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		// dprint("[Impulse ");
		// dprint(ftos(self.impulse));
		// dprint("] only works for \bThe Player!\b\n");
		game::dprint (qstr::impulse, self->impulse, qstr::only_works_for_nl);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:227
float ad_impulse_devonlymode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_devonlymode);
	// if (ad_developer == ad_FALSE) {
	if (G->ad_developer == G->cVR_OffHand)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] only works in \bDeveloper\b mode!\n");
		qc::sprint (self, qstr::only_works_in_mode_nl);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:239
void ad_impulse_notvalid (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_notvalid);
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.impulse > 0) {
	if (self->impulse > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] does not work at the moment!\n");
		qc::sprint (self, qstr::does_not_work_at_the_moment);
		// self.impulse = 0;
		self.set (&qfields::impulse, 0.0f);
	}
	// };
}

// ad/ad_settings.qc:251
float ad_impulse_activecameras (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_activecameras);
	// if (ad_intermission_running > 0) {
	if (G->ad_intermission_running > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] cannot work, \bIntermission\b active!\n");
		qc::sprint (self, qstr::cannot_work_active_nl);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else if (ad_cinematic_running > 0) {
	if (G->ad_cinematic_running > 0.0f)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] cannot work, \bCinematic\b active!\n");
		qc::sprint (self, qstr::cannot_work_active_nl_2);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:270
float ad_impulse_dmcoopmode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_dmcoopmode);
	// if (deathmatch > 0 || coop > 0) {
	if ((G->deathmatch > 0.0f) || (G->coop > 0.0f))
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] does not work in \bDM\b or \bCoop\b mode!\n");
		qc::sprint (self, qstr::does_not_work_in_or_mode);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:282
float ad_impulse_cooponlymode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_cooponlymode);
	// if (coop == ad_FALSE) {
	if (G->coop == G->cVR_OffHand)
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] only works in \bCoop\b mode!\n");
		qc::sprint (self, qstr::only_works_in_mode_nl_2);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:294
float ad_impulse_skill03only (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_impulse_skill03only);
	// if (ad_skill < 0 || ad_skill > ad_SKILL_NIGHTMARE) {
	if ((G->ad_skill < 0.0f) || (G->ad_skill > G->QVR_HS_LEFT_SHOULDER_HOLSTER_))
	{
		// sprint(self, "[Impulse ");
		qc::sprint (self, qstr::impulse);
		// sprint(self, ftos(self.impulse));
		qc::sprint (self, Str (QI (bi::ftos (self->impulse).bits ())));
		// sprint(self, "] skill lvl out of range!\n");
		qc::sprint (self, qstr::skill_lvl_out_of_range_nl);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_settings.qc:308
void ad_ImpulseCommands ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ImpulseCommands);
	// if (self.impulse >= 1 && self.impulse <= 8) ad_W_ChangeWeapon (self);
	if (E (G->self)->impulse >= 1.0f && E (G->self)->impulse <= 8.0f)
	{
		qc::ad_W_ChangeWeapon (G->self);
		// else if (self.impulse == 10) ad_CycleWeaponCommand();
	}
	else
	{
		switch (qcpp_case (E (G->self)->impulse))
		{
			case 10:
				qc::ad_CycleWeaponCommand ();
				// else if (self.impulse == 12) ad_CycleWeaponReverseCommand();
				break;
			case 12:
				qc::ad_CycleWeaponReverseCommand ();
				// else if (self.impulse == 100) ad_toggleautoaim();  // Toggle auto aim
				break;
			case 100:
				qc::ad_toggleautoaim (game::self ());
				// else if (self.impulse == 105) ad_toggleprojsize();  // Toggle player proj size
				break;
			case 105:
				qc::ad_toggleprojsize (game::self ());
				// else if (self.impulse == 110) ad_togglezaware();  // Toggle Z aware monsters
				break;
			case 110:
				qc::ad_togglezaware (game::self ());
				// else if (self.impulse == 115) ad_togglepixels();  // Toggle texture modes
				break;
			case 115:
				qc::ad_togglepixels (game::self ());
				// else if (self.impulse == 120) ad_togglefootstep();  // Toggle footstep sound
				break;
			case 120:
				qc::ad_togglefootstep (game::self ());
				// else if (self.impulse == 125) ad_toggleliquiddmg(); // Toggle liquid damage
				break;
			case 125:
				qc::ad_toggleliquiddmg (game::self ());
				// else if (self.impulse == 130) ad_toggleshotgunproj(); // Toggle SG Projectile
				break;
			case 130:
				qc::ad_toggleshotgunproj (game::self ());
				// else if (self.impulse == 135) ad_toggleshotguncase(); // Toggle SG Casing
				break;
			case 135:
				qc::ad_toggleshotguncase (game::self ());
				// else if (self.impulse == 137) ad_toggletrackmissile(); // Toggle tracking missiles on death
				break;
			case 137:
				qc::ad_toggletrackmissile (game::self ());
				// else if (self.impulse == 140) ad_display_version(); // Display MOD config flag
				break;
			case 140:
				qc::ad_display_version (game::self ());
				// else if (self.impulse == 142) ad_display_playinfo(); // Display Player information
				break;
			case 142:
				qc::ad_display_playinfo (game::self ());
				// else if (self.impulse == 145) ad_StartIntermissionCamera();
				break;
			case 145:
				qc::ad_StartIntermissionCamera ();
				// else if (self.impulse == 150) ad_togglecoopartifacts();// Toggle COOP can drop artifacts
				break;
			case 150:
				qc::ad_togglecoopartifacts (game::self ());
				// else if (self.impulse == 152) ad_togglecoopweapons(); // Toggle COOP weapons to respawn
				break;
			case 152:
				qc::ad_togglecoopweapons (game::self ());
				// else if (self.impulse == 154) ad_togglecoophealth(); // Toggle COOP health to respawn
				break;
			case 154:
				qc::ad_togglecoophealth (game::self ());
				// else if (self.impulse == 156) ad_togglecoopammoboxes();// Toggle COOP ammo boxes to respawn
				break;
			case 156:
				qc::ad_togglecoopammoboxes (game::self ());
				// else if (self.impulse == 158) ad_togglecooppowerups(); // Toggle COOP powerups to respawn
				break;
			case 158:
				qc::ad_togglecooppowerups (game::self ());
				// else if (self.impulse == 160) ad_toggleweather();  // Toggle Weather Systems
				break;
			case 160:
				qc::ad_toggleweather (game::self ());
				// else if (self.impulse == 162) ad_togglehpmax(0.25); // Toggle HP Max 0.25/0.5/0.75/1.0
				break;
			case 162:
				qc::ad_togglehpmax (0.25f);
				// else if (self.impulse == 164) ad_togglehpmax(0.50); // Toggle HP Max between 0.5/1.0
				break;
			case 164:
				qc::ad_togglehpmax (0.5f);
				// else if (self.impulse == 166) ad_togglenotargetblock();// Toggle notarget block on items
				break;
			case 166:
				qc::ad_togglenotargetblock (game::self ());
				// else if (self.impulse == 168) ad_togglenomwheelskip(); // Toggle no mouse wheel skip
				break;
			case 168:
				qc::ad_togglenomwheelskip (game::self ());
				// else if (self.impulse == 170) ad_togglebodyremoval(); // Toggle monster body fade/removal
				break;
			case 170:
				qc::ad_togglebodyremoval (game::self ());
				// else if (self.impulse == 175) ad_display_customkeys(); // Display Custom Key inventory
				break;
			case 175:
				qc::ad_display_customkeys (game::self ());
				// else if (self.impulse == 178) ad_CycleThroughHuds(); // Cycle through different custom HUDS
				break;
			case 178:
				qc::ad_CycleThroughHuds (game::self ());
				// else if (self.impulse == 180) ad_display_secrets(); // Display a list of secret locations
				break;
			case 180:
				qc::ad_display_secrets (game::self ());
				// else if (self.impulse == 182) ad_display_secretlocs(); // Display secret locations
				break;
			case 182:
				qc::ad_display_secretlocs (game::self ());
				// else if (self.impulse == 184) ad_display_monsleft(); // Display a list of monsters left
				break;
			case 184:
				qc::ad_display_monsleft (game::self ());
				// else if (self.impulse == 185) ad_display_monsqty(); // Display a table of monster type/qty
				break;
			case 185:
				qc::ad_display_monsqty ();
				// else if (self.impulse == 186) ad_display_ammostats(); // Display a list of Ammo Stats
				break;
			case 186:
				qc::ad_display_ammostats (game::self ());
				// else if (self.impulse == 190) ad_display_randomizer(); // Display current random seed
				break;
			case 190:
				qc::ad_display_randomizer (game::self ());
				// else if (self.impulse == 192) ad_display_randflags(); // Display current settings
				break;
			case 192:
				qc::ad_display_randflags (game::self ());
				// else if (self.impulse == 194) ad_display_randupgrade();// Display weapon upgrades
				break;
			case 194:
				qc::ad_display_randupgrade (game::self ());
				// else if (self.impulse == 196) ad_reset_randomizer(); // Reset seed for Chaos system
				break;
			case 196:
				qc::ad_reset_randomizer (game::self ());
				// else if (self.impulse == 200) ad_toggleupgradeaxe(); // Toggle Axe Upgrade
				break;
			case 200:
				qc::ad_toggleupgradeaxe ();
				// else if (self.impulse == 202) ad_toggleupgradehook(); // Toggle GrappleHook Upgrade
				break;
			case 202:
				qc::ad_toggleupgradehook ();
				// else if (self.impulse == 205) ad_toggleupgradessg(); // Toggle Shotgun Upgrade
				break;
			case 205:
				qc::ad_toggleupgradessg ();
				// else if (self.impulse == 210) ad_toggleupgradelg(); // Toggle Lightning Upgrade
				break;
			case 210:
				qc::ad_toggleupgradelg ();
				// else if (self.impulse == 220) ad_display_configflag(); // Display MOD config flag
				break;
			case 220:
				qc::ad_display_configflag (game::self ());
				// else if (self.impulse == 222) ad_showbits_configflag();// Show exact values of flag
				break;
			case 222:
				qc::ad_showbits_configflag (game::self ());
				// else if (self.impulse == 225) ad_display_mapvar();  // Display all map variables
				break;
			case 225:
				qc::ad_display_mapvar (game::self ());
				// else if (self.impulse == 230) ad_toggledevhelpers(); // Toggle Dev Helpers (mark/arrow)
				break;
			case 230:
				qc::ad_toggledevhelpers (game::self ());
				// else if (self.impulse == 235) ad_CycleParticleDebug(); // Cycle particle debug
				break;
			case 235:
				qc::ad_CycleParticleDebug (game::self ());
				// else if (self.impulse == 240) ad_givesigil(ad_SVR_RUNE_ALL); // Give all sigils to player
				break;
			case 240:
				qc::ad_givesigil (game::self (), G->VR_GRAB_AMMO_POUCH_);
				// else if (self.impulse == 241) ad_givesigil(ad_SVR_RUNE_KEY1); // Give various sigil to player
				break;
			case 241:
				qc::ad_givesigil (game::self (), G->TRUE_);
				// else if (self.impulse == 242) ad_givesigil(ad_SVR_RUNE_KEY2); // Will be reset on map load
				break;
			case 242:
				qc::ad_givesigil (game::self (), G->VR_ATT_DAGGER_);
				// else if (self.impulse == 243) ad_givesigil(ad_SVR_RUNE_KEY3); // Mainly used for testing
				break;
			case 243:
				qc::ad_givesigil (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// else if (self.impulse == 244) ad_givesigil(ad_SVR_RUNE_KEY4);
				break;
			case 244:
				qc::ad_givesigil (game::self (), G->FL_CLIENT_);
				// else if (self.impulse == 245) ad_givekey(ad_IT_KEY1 + ad_IT_KEY2); // Both
				break;
			case 245:
				qc::ad_givekey (game::self (), 393216.0f);
				// else if (self.impulse == 9) ad_CheatCommand();
				break;
			case 9:
				qc::ad_CheatCommand ();
				// else if (self.impulse == 246) ad_LavaShieldCheat();
				break;
			case 246:
				qc::ad_LavaShieldCheat (game::self ());
				// else if (self.impulse == 247) ad_AirTankCheat();
				break;
			case 247:
				qc::ad_AirTankCheat (game::self ());
				// else if (self.impulse == 248) ad_BlastBeltCheat();
				break;
			case 248:
				qc::ad_BlastBeltCheat (game::self ());
				// else if (self.impulse == 249) ad_JumpBootsCheat();
				break;
			case 249:
				qc::ad_JumpBootsCheat (game::self ());
				// else if (self.impulse == 250) ad_SharpshooterCheat();
				break;
			case 250:
				qc::ad_SharpshooterCheat (game::self ());
				// else if (self.impulse == 251) ad_NailPiercerCheat();
				break;
			case 251:
				qc::ad_NailPiercerCheat (game::self ());
				// else if (self.impulse == 252) ad_EnvSuitCheat();
				break;
			case 252:
				qc::ad_EnvSuitCheat (game::self ());
				// else if (self.impulse == 253) ad_PentagramCheat();
				break;
			case 253:
				qc::ad_PentagramCheat (game::self ());
				// else if (self.impulse == 254) ad_InvisibleCheat();
				break;
			case 254:
				qc::ad_InvisibleCheat (game::self ());
				// else if (self.impulse == 255) ad_QuadDamageCheat();
				break;
			case 255:
				qc::ad_QuadDamageCheat (game::self ());
				break;
		}
	}
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// };
}

// ad/ad_settings.qc:409
void ad_update_worldspawn (float ad_regbitflag, float ad_worldvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_worldspawn);
	// if (ad_worldvalue > 0) ad_configflag = ad_configflag | ad_regbitflag;
	if (ad_worldvalue > 0.0f)
	{
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		// };
		return;
	}
	// else if (ad_worldvalue < 0) {
	if (ad_worldvalue < 0.0f)
	{
		// if (ad_configflag & ad_regbitflag) ad_configflag = ad_configflag - ad_regbitflag;
		if ((float)((int)G->ad_configflag & (int)ad_regbitflag) != 0.0f)
		{
			G->ad_configflag = G->ad_configflag - ad_regbitflag;
		}
		// };
	}
}

// ad/ad_settings.qc:423
void ad_sycn_worldspawn (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sycn_worldspawn);
	bool t0;
	// if (cvar("saved1") > 0) ad_update_worldspawn(ad_SVR_SPRPARTON, ad_TRUE);
	t0 = bi::cvar (qstr::saved1) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn (G->FL_ONGROUND_, G->TRUE_);
	}
	// if (cvar("saved2") > 0) ad_update_worldspawn(ad_SVR_FOOTSTEP, ad_TRUE);
	t0 = bi::cvar (qstr::saved2) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->TRUE_);
	}
	// if (cvar("saved3") > 0) ad_update_worldspawn(ad_SVR_SHOTGCASE, ad_TRUE);
	t0 = bi::cvar (qstr::saved3) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
	}
	// if (cvar("saved4") > 0) ad_update_worldspawn(ad_SVR_SHOTGPROJ, ad_TRUE);
	t0 = bi::cvar (qstr::saved4) > 0.0f;
	if (t0)
	{
		qc::ad_update_worldspawn (G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
	}
	// if (cvar("scratch4") > 0) VR_AD_SetSkill(ad_SKILL_EVIL);
	t0 = bi::cvar (qstr::scratch4) > 0.0f;
	if (t0)
	{
		qc::VR_AD_SetSkill (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// ad_update_worldspawn(ad_SVR_ITEMOFFSET, self.ad_no_item_offset);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_RELOADING_, self->ad_no_item_offset);
	// ad_update_worldspawn(ad_SVR_UPDAXE, self.ad_upgrade_axe);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, self->ad_upgrade_axe);
	// ad_update_worldspawn(ad_SVR_UPDGHOOK, self.ad_upgrade_ghook);
	qc::ad_update_worldspawn (G->FL_FORCEGRABBABLE_, self->ad_upgrade_ghook);
	// ad_update_worldspawn(ad_SVR_UPDSSG, self.ad_upgrade_ssg);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, self->ad_upgrade_ssg);
	// ad_update_worldspawn(ad_SVR_UPDLG, self.ad_upgrade_lg);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_HANDSTRACKED_, self->ad_upgrade_lg);
	// ad_update_worldspawn(ad_SVR_ZAWARE, self.ad_no_zaware);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_OFFHAND_SECONDARY_, self->ad_no_zaware);
	// ad_update_worldspawn(ad_SVR_LIQDAM, self.ad_no_liquiddmg);
	qc::ad_update_worldspawn (G->QVR_VRBITS0_MAINHAND_PRIMARY_, self->ad_no_liquiddmg);
	// };
}

// ad/ad_settings.qc:446
void ad_sync_serverflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sync_serverflags);
	float ad_checkflag, t0;
	// if (serverflags & ad_SVR_LIVE) {
	if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// dprint("\b[SERVERFLAG]\b MAP LOAD reset/sync\n");
		bi::dprint (qstr::map_load_reset_sync_nl);
		// ad_checkflag = (serverflags & ad_SVR_RUNEFLAG) + (ad_temp1flag & ad_SVR_WORLDFLAG) + (ad_configflag & ad_SVR_HIGHFLAG);
		t0 = (float)((int)G->serverflags & (int)G->ad_SVR_RUNEFLAG) +
		     (float)((int)G->ad_temp1flag & (int)G->ad_SVR_WORLDFLAG);
		ad_checkflag = t0 + (float)((int)G->ad_configflag & (int)G->ad_SVR_HIGHFLAG);
		// serverflags =  ad_configflag = ad_checkflag;
		G->ad_configflag = ad_checkflag;
		G->serverflags = ad_checkflag;
	}
	// };
}

// ad/ad_settings.qc:461
void ad_update_configflag (float ad_regbitflag, float ad_regbitvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_update_configflag);
	// if (ad_regbitvalue == ad_TRUE) {
	if (ad_regbitvalue == G->TRUE_)
	{
		// ad_configflag = ad_configflag | ad_regbitflag;
		G->ad_configflag = (float)((int)G->ad_configflag | (int)ad_regbitflag);
		// if (serverflags & ad_SVR_LIVE) serverflags = serverflags | ad_regbitflag;
		if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			G->serverflags = (float)((int)G->serverflags | (int)ad_regbitflag);
		}
		// else {
		// ad_configflag = ad_configflag - (ad_configflag & ad_regbitflag);
	}
	else
	{
		G->ad_configflag = G->ad_configflag - (float)((int)G->ad_configflag & (int)ad_regbitflag);
		// if (serverflags & ad_SVR_LIVE) {
		if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// serverflags = serverflags - (serverflags & ad_regbitflag);
			G->serverflags = G->serverflags - (float)((int)G->serverflags & (int)ad_regbitflag);
		}
		// if (ad_regbitflag & ad_SVR_HIGHFLAG) {
	}
	if ((float)((int)ad_regbitflag & (int)G->ad_SVR_HIGHFLAG) != 0.0f)
	{
		// dprint("\b[TEMP1]\b Changing ("); dprint(ftos(ad_regbitflag));
		// dprint(")\n");
		game::dprint (qstr::changing, ad_regbitflag, qstr::nl_2);
		// ad_temp1flag = cvar("temp1");
		G->ad_temp1flag = bi::cvar (qstr::temp1);
		// if (ad_regbitvalue > 0) ad_temp1flag = ad_temp1flag | ad_regbitflag;
		if (ad_regbitvalue > 0.0f)
		{
			G->ad_temp1flag = (float)((int)G->ad_temp1flag | (int)ad_regbitflag);
			// else ad_temp1flag = ad_temp1flag - (ad_temp1flag & ad_regbitflag);
		}
		else
		{
			G->ad_temp1flag = G->ad_temp1flag - (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
			// cvar_set("temp1", ftos(ad_temp1flag));
		}
		bi::cvar_set (qstr::temp1, Str (QI (bi::ftos (G->ad_temp1flag).bits ())));
	}
	// };
}

// ad/ad_settings.qc:491
float ad_query_configflag (float ad_regbitflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_configflag);
	// return (ad_configflag & ad_regbitflag);
	return (float)((int)G->ad_configflag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:498
float ad_query_temp1flag (float ad_regbitflag)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_temp1flag);
	// return (ad_temp1flag & ad_regbitflag);
	return (float)((int)G->ad_temp1flag & (int)ad_regbitflag);
}

// ad/ad_settings.qc:505
void ad_showbits_configflag (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_showbits_configflag);
	float ad_loopcnt, ad_bitcnt;
	// dprint("\n\b[CONFIG]\b Configflag (");
	// dprint(ftos(ad_configflag)); dprint(")\n");
	// dprint("--------------------------------------\n");
	// dprint("\bBitflag V Description\b\n");
	game::dprint (qstr::nl_configflag, G->ad_configflag, qstr::nl_2, qstr::nl_4, qstr::nl_5);
	// ad_loopcnt = 0;
	ad_loopcnt = 0.0f;
	// while (ad_loopcnt < 23) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_loopcnt < 23.0f))
			break;
		// if (ad_loopcnt == 0) ad_bitcnt = 1;
		if (ad_loopcnt == 0.0f)
		{
			ad_bitcnt = 1.0f;
			// else ad_bitcnt = ad_mathlib_powbit(ad_loopcnt,2);
		}
		else
		{
			ad_bitcnt = qc::ad_mathlib_powbit (ad_loopcnt, 2.0f);
			// ad_lftos(self, ad_bitcnt, 7, 0, ad_BUFFER_DPRINT);
		}
		qc::ad_lftos (self, ad_bitcnt, 7.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// if (ad_configflag & ad_bitcnt) dprint(" 1 ");
		if ((float)((int)G->ad_configflag & (int)ad_bitcnt) != 0.0f)
		{
			bi::dprint (qstr::n1);
			// else dprint(" 0 ");
		}
		else
		{
			bi::dprint (qstr::n0);
			// if (ad_loopcnt == 0) dprint("Rune 1\n");
		}
		switch (qcpp_case (ad_loopcnt))
		{
			case 0:
				bi::dprint (qstr::rune_1_nl);
				// else if (ad_loopcnt == 1) dprint("Rune 2\n");
				break;
			case 1:
				bi::dprint (qstr::rune_2_nl);
				// else if (ad_loopcnt == 2) dprint("Rune 3\n");
				break;
			case 2:
				bi::dprint (qstr::rune_3_nl);
				// else if (ad_loopcnt == 3) dprint("Rune 4\n");
				break;
			case 3:
				bi::dprint (qstr::rune_4_nl);
				// else if (ad_loopcnt == 4) dprint("Spawn bit 1\n");
				break;
			case 4:
				bi::dprint (qstr::spawn_bit_1_nl);
				// else if (ad_loopcnt == 5) dprint("Spawn bit 2\n");
				break;
			case 5:
				bi::dprint (qstr::spawn_bit_2_nl);
				// else if (ad_loopcnt == 6) dprint("Spawn bit 3\n");
				break;
			case 6:
				bi::dprint (qstr::spawn_bit_3_nl);
				// else if (ad_loopcnt == 7) dprint("Serverflag has active data\n\n");
				break;
			case 7:
				bi::dprint (qstr::serverflag_has_active_data_nl_nl);
				// else if (ad_loopcnt == 8) dprint("Ammo/HP item are offset\n");
				break;
			case 8:
				bi::dprint (qstr::ammo_hp_item_are_offset_nl);
				// else if (ad_loopcnt == 9) dprint("Always use sprite particles\n");
				break;
			case 9:
				bi::dprint (qstr::always_use_sprite_particles_nl);
				// else if (ad_loopcnt == 10) dprint("Turn ON particle system\n");
				break;
			case 10:
				bi::dprint (qstr::turn_on_particle_system_nl);
				// else if (ad_loopcnt == 11) dprint("Turn OFF Dev helpers\n\n");
				break;
			case 11:
				bi::dprint (qstr::turn_off_dev_helpers_nl_nl);
				// else if (ad_loopcnt == 12) dprint("Shadow Axe\n");
				break;
			case 12:
				bi::dprint (qstr::shadow_axe_nl);
				// else if (ad_loopcnt == 13) dprint("Widowmaker\n");
				break;
			case 13:
				bi::dprint (qstr::widowmaker_nl);
				// else if (ad_loopcnt == 14) dprint("Plasma Gun\n");
				break;
			case 14:
				bi::dprint (qstr::plasma_gun_nl);
				// else if (ad_loopcnt == 15) dprint("Grapple Hook\n\n");
				break;
			case 15:
				bi::dprint (qstr::grapple_hook_nl_nl);
				// else if (ad_loopcnt == 16) dprint("--\n");
				break;
			case 16:
				bi::dprint (qstr::nl_6);
				// else if (ad_loopcnt == 17) dprint("Shotgun projectiles\n");
				break;
			case 17:
				bi::dprint (qstr::shotgun_projectiles_nl);
				// else if (ad_loopcnt == 18) dprint("Shotgun casings\n");
				break;
			case 18:
				bi::dprint (qstr::shotgun_casings_nl);
				// else if (ad_loopcnt == 19) dprint("Z aware monsters\n");
				break;
			case 19:
				bi::dprint (qstr::z_aware_monsters_nl);
				// else if (ad_loopcnt == 20) dprint("Enemy/player footsteps\n");
				break;
			case 20:
				bi::dprint (qstr::enemy_player_footsteps_nl);
				// else if (ad_loopcnt == 21) dprint("MWheel NG/SNG Skip\n");
				break;
			case 21:
				bi::dprint (qstr::mwheel_ng_sng_skip_nl);
				// else if (ad_loopcnt == 22) dprint("Monster Liquid damage\n");
				break;
			case 22:
				bi::dprint (qstr::monster_liquid_damage_nl);
				// else if (ad_loopcnt == 23) dprint("--\n");
				break;
			case 23:
				bi::dprint (qstr::nl_6);
				break;
		}
		// ad_loopcnt = ad_loopcnt + 1;
		ad_loopcnt = ad_loopcnt + 1.0f;
	}
	// }
	// dprint("-----------------------------------\n");
	bi::dprint (qstr::nl_7);
	// };
}

// ad/ad_settings.qc:554
void ad_sync_configflag ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_sync_configflag);
	float ad_checkflag;
	// if (serverflags & ad_SVR_LIVE) {
	if ((float)((int)G->serverflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// dprint("\b[SERVERFLAG]\b LIVE data detected\n");
		bi::dprint (qstr::live_data_detected_nl);
		// ad_checkflag = (serverflags & ad_SVR_LOWFLAG) + (ad_configflag & ad_SVR_HIGHFLAG);
		ad_checkflag = (float)((int)G->serverflags & (int)G->GH_TAG_MAX_) +
		               (float)((int)G->ad_configflag & (int)G->ad_SVR_HIGHFLAG);
		// ad_configflag = serverflags = ad_checkflag | ad_SVR_LIVE;
		G->serverflags = (float)((int)ad_checkflag | (int)G->VR_HANDGUARD_MAIN_);
		G->ad_configflag = G->serverflags;
		// };
		return;
	}
	// dprint("\b[SERVERFLAG]\b new game detected\n");
	bi::dprint (qstr::new_game_detected_nl);
	// serverflags =  ad_configflag | ad_SVR_LIVE;
	G->serverflags = (float)((int)G->ad_configflag | (int)G->VR_HANDGUARD_MAIN_);
	// };
}

// ad/ad_settings.qc:577
void ad_display_configflag (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_configflag);
	float t0, t1;
	// if (ad_developer == ad_FALSE) return;
	if (G->ad_developer == G->cVR_OffHand)
	{
		return;
	}
	// dprint("\n\b[CONFIG]\b MOD Settings (");
	bi::dprint (qstr::nl_mod_settings);
	// if (ad_configflag & ad_SVR_LIVE) dprint(ftos(ad_configflag-ad_SVR_LIVE));
	if ((float)((int)G->ad_configflag & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		game::dprint (G->ad_configflag - G->VR_HANDGUARD_MAIN_);
		// else dprint(ftos(ad_configflag));
	}
	else
	{
		game::dprint (G->ad_configflag);
		// if (ad_configflag & ad_SVR_LIVE) dprint(") L\n");
	}
	if ((float)((int)G->ad_configflag & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		bi::dprint (qstr::l_nl);
		// else dprint(")\n");
	}
	else
	{
		bi::dprint (qstr::nl_2);
		// dprint("--------------------------------------\n");
	}
	bi::dprint (qstr::nl_4);
	// if (ad_query_configflag(ad_SVR_PARTICLES)) dprint("+ Particle System enabled\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::particle_system_enabled_nl);
		// else dprint("- Particle System disabled\n");
	}
	else
	{
		bi::dprint (qstr::particle_system_disabled_nl);
		// if (ad_query_configflag(ad_SVR_SPRPARTON) || world.ad_sprite_particles == ad_TRUE)
	}
	t0 = qc::ad_query_configflag (G->FL_ONGROUND_);
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->ad_sprite_particles == G->TRUE_;
	}
	if (t0 || t1)
	{
		// dprint("* Sprite/Dot particles ONLY\n");
		bi::dprint (qstr::sprite_dot_particles_only_nl);
	}
	// if (ad_query_weathersystem() == ad_TRUE) dprint("+ Weather System enabled\n");
	F (OFS_RETURN) = qc::ad_query_weathersystem ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		bi::dprint (qstr::weather_system_enabled_nl);
		// else dprint("- Weather System disabled\n");
	}
	else
	{
		bi::dprint (qstr::weather_system_disabled_nl);
		// if (ad_ext_active) {
	}
	if (G->ad_ext_active != 0.0f)
	{
		// if (cvar("cl_nocsqc") == 1) dprint("- Client Server QC HUD disabled\n");
		t0 = bi::cvar (qstr::cl_nocsqc) == 1.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::client_server_qc_hud_disabled_nl);
			// else if (self.ad_ext_csqc > 0) dprint("+ Client Server QC HUD enabled\n");
		}
		else if (self->ad_ext_csqc > 0.0f)
		{
			bi::dprint (qstr::client_server_qc_hud_enabled_nl);
		}
		// else dprint("* Server side engine HUD active\n");
	}
	else
	{
		bi::dprint (qstr::server_side_engine_hud_active_nl);
		// if (cvar("scratch1") > 0) {
	}
	t0 = bi::cvar (qstr::scratch1) > 0.0f;
	if (QI (t0))
	{
		// dprint("+ Scratch1 CSQC Hud (");
		bi::dprint (qstr::scratch1_csqc_hud);
		// dprint(ftos(cvar("scratch1")));
		bi::dprint (bi::ftos (bi::cvar (qstr::scratch1)));
		// dprint(") active\n");
		bi::dprint (qstr::active_nl);
	}
	// if (cvar("scratch2") > 0) {
	t0 = bi::cvar (qstr::scratch2) > 0.0f;
	if (QI (t0))
	{
		// dprint("+ Scratch2 Seed (");
		bi::dprint (qstr::scratch2_seed);
		// dprint(ftos(cvar("scratch2")));
		bi::dprint (bi::ftos (bi::cvar (qstr::scratch2)));
		// dprint(") active\n");
		bi::dprint (qstr::active_nl);
	}
	// if (cvar("scratch3") > 0) {
	t0 = bi::cvar (qstr::scratch3) > 0.0f;
	if (QI (t0))
	{
		// dprint("+ Scratch3 Chaos mode (");
		bi::dprint (qstr::scratch3_chaos_mode);
		// dprint(ftos(cvar("scratch3")));
		bi::dprint (bi::ftos (bi::cvar (qstr::scratch3)));
		// dprint(") active\n");
		bi::dprint (qstr::active_nl);
	}
	// if (cvar("scratch4") > 0) dprint("+ Scratch4 Skill 4 (EVIL) enabled\n");
	t0 = bi::cvar (qstr::scratch4) > 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::scratch4_skill_4_evil_enabled_nl);
	}
	// if (cvar("saved1") > 0) dprint("- Saved1 Sprite Particles enabled\n");
	t0 = bi::cvar (qstr::saved1) > 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::saved1_sprite_particles_enabled_nl);
	}
	// if (cvar("saved2") > 0) dprint("- Saved2 Enemy/player footsteps off\n");
	t0 = bi::cvar (qstr::saved2) > 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::saved2_enemy_player_footsteps_off_nl);
	}
	// if (cvar("saved3") > 0) dprint("- Saved3 Shotgun casings disabled\n");
	t0 = bi::cvar (qstr::saved3) > 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::saved3_shotgun_casings_disabled_nl);
	}
	// if (cvar("saved4") > 0) dprint("- Saved4 Shotgun Projectiles disabled\n");
	t0 = bi::cvar (qstr::saved4) > 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::saved4_shotgun_projectiles_disabled_nl);
	}
	// if (world.ad_upgrade_axe < 0) dprint("W Axe Upg Removed on Worldspawn\n");
	if (E (G->world)->ad_upgrade_axe < 0.0f)
	{
		bi::dprint (qstr::w_axe_upg_removed_on_worldspawn);
		// else if (world.ad_upgrade_axe > 0) dprint("W Axe Upg Added on Worldspawn\n");
	}
	else if (E (G->world)->ad_upgrade_axe > 0.0f)
	{
		bi::dprint (qstr::w_axe_upg_added_on_worldspawn);
		// else if (ad_query_temp1flag(ad_SVR_UPDAXE)) dprint("* Axe Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::axe_upgrade_in_quake_rc_nl);
			// else if (ad_query_configflag(ad_SVR_UPDAXE)) dprint("+ Axe Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
			if (QI (t0))
			{
				bi::dprint (qstr::axe_upgrade_from_inventory_nl);
				// else dprint("- NO Axe upgrade detected\n");
			}
			else
			{
				bi::dprint (qstr::no_axe_upgrade_detected_nl);
				// if (world.ad_upgrade_ghook < 0) dprint("W GHook Removed on Worldspawn\n");
			}
		}
	}
	if (E (G->world)->ad_upgrade_ghook < 0.0f)
	{
		bi::dprint (qstr::w_ghook_removed_on_worldspawn_nl);
		// else if (world.ad_upgrade_ghook > 0) dprint("W GHook Added on Worldspawn\n");
	}
	else if (E (G->world)->ad_upgrade_ghook > 0.0f)
	{
		bi::dprint (qstr::w_ghook_added_on_worldspawn_nl);
		// else dprint("- NO Grapple Hook detected\n");
	}
	else
	{
		bi::dprint (qstr::no_grapple_hook_detected_nl);
		// if (world.ad_upgrade_ssg < 0) dprint("W SSG Upg Removed on Worldspawn\n");
	}
	if (E (G->world)->ad_upgrade_ssg < 0.0f)
	{
		bi::dprint (qstr::w_ssg_upg_removed_on_worldspawn);
		// else if (world.ad_upgrade_ssg > 0) dprint("W SSG Upg Added on Worldspawn\n");
	}
	else if (E (G->world)->ad_upgrade_ssg > 0.0f)
	{
		bi::dprint (qstr::w_ssg_upg_added_on_worldspawn);
		// else if (ad_query_temp1flag(ad_SVR_UPDSSG)) dprint("* SSG Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::ssg_upgrade_in_quake_rc_nl);
			// else if (ad_query_configflag(ad_SVR_UPDSSG)) dprint("+ SSG Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
			if (QI (t0))
			{
				bi::dprint (qstr::ssg_upgrade_from_inventory_nl);
				// else dprint("- NO SSG upgrade detected\n");
			}
			else
			{
				bi::dprint (qstr::no_ssg_upgrade_detected_nl);
				// if (world.ad_upgrade_lg < 0) dprint("W LG Upg Removed on Worldspawn\n");
			}
		}
	}
	if (E (G->world)->ad_upgrade_lg < 0.0f)
	{
		bi::dprint (qstr::w_lg_upg_removed_on_worldspawn);
		// else if (world.ad_upgrade_lg > 0) dprint("W LG Upg Added on Worldspawn\n");
	}
	else if (E (G->world)->ad_upgrade_lg > 0.0f)
	{
		bi::dprint (qstr::w_lg_upg_added_on_worldspawn);
		// else if (ad_query_temp1flag(ad_SVR_UPDLG)) dprint("* LG Upgrade in quake.rc\n");
	}
	else
	{
		t0 = qc::ad_query_temp1flag (G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::lg_upgrade_in_quake_rc_nl);
			// else if (ad_query_configflag(ad_SVR_UPDLG)) dprint("+ LG Upgrade from inventory\n");
		}
		else
		{
			t0 = qc::ad_query_configflag (G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
			if (QI (t0))
			{
				bi::dprint (qstr::lg_upgrade_from_inventory_nl);
				// else dprint("- NO LG upgrade detected\n");
			}
			else
			{
				bi::dprint (qstr::no_lg_upgrade_detected_nl);
				// if (world.ad_no_sgprojectile > 0) dprint("W SG Projs Disabled on worldspawn\n");
			}
		}
	}
	if (E (G->world)->ad_no_sgprojectile > 0.0f)
	{
		bi::dprint (qstr::w_sg_projs_disabled_on_worldspawn);
		// else if (ad_query_configflag(ad_SVR_SHOTGPROJ)) dprint("- Shotgun hitscan system\n");
	}
	else
	{
		t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::shotgun_hitscan_system_nl);
			// else dprint("+ Shotgun projectiles system\n");
		}
		else
		{
			bi::dprint (qstr::shotgun_projectiles_system_nl);
			// if (world.ad_no_sgcasing > 0) dprint("W SG Casing Disabled on worldspawn\n");
		}
	}
	if (E (G->world)->ad_no_sgcasing > 0.0f)
	{
		bi::dprint (qstr::w_sg_casing_disabled_on_worldspawn);
		// else if (ad_query_configflag(ad_SVR_SHOTGCASE)) dprint("- Shotgun casing disabled\n");
	}
	else
	{
		t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
		if (QI (t0))
		{
			bi::dprint (qstr::shotgun_casing_disabled_nl);
			// else dprint("+ Shotgun casing enabled\n");
		}
		else
		{
			bi::dprint (qstr::shotgun_casing_enabled_nl);
			// if (ad_playerprojsize == 0) dprint("+ Large Projectile Collision\n");
		}
	}
	if (G->ad_playerprojsize == 0.0f)
	{
		bi::dprint (qstr::large_projectile_collision_nl);
		// else dprint("- Small Projectile Collision\n");
	}
	else
	{
		bi::dprint (qstr::small_projectile_collision_nl);
		// if (!ad_CheckZeroVector(world.ad_plasmagun_dmg)) {
	}
	t0 = qc::ad_CheckZeroVector (E (G->world)->ad_plasmagun_dmg);
	if (!QI (t0))
	{
		// dprint("+ Plasma gun damage ("); dprint(ftos(rint(ad_map_plasmagundmg_x)));
		// dprint(" "); dprint(ftos(rint(ad_map_plasmagundmg_y)));
		// dprint(" "); dprint(ftos(rint(ad_map_plasmagundmg_z)));
		// dprint(")\n");
		game::dprint (qstr::plasma_gun_damage,
		              qbi::rint (G->ad_map_plasmagundmg.x),
		              qstr::space,
		              qbi::rint (G->ad_map_plasmagundmg.y),
		              qstr::space,
		              qbi::rint (G->ad_map_plasmagundmg.z),
		              qstr::nl_2);
	}
	// if (!ad_CheckZeroVector(world.ad_player_health)) {
	t0 = qc::ad_CheckZeroVector (E (G->world)->ad_player_health);
	if (!QI (t0))
	{
		// dprint("+ Player Max HP ("); dprint(ftos(rint(world.ad_player_health_x)));
		// dprint(" "); dprint(ftos(rint(world.ad_player_health_y)));
		// dprint(") Skill ("); dprint(ftos(rint(world.ad_player_health_z)));
		// dprint(")\n");
		game::dprint (qstr::player_max_hp,
		              qbi::rint (E (G->world)->ad_player_health.x),
		              qstr::space,
		              qbi::rint (E (G->world)->ad_player_health.y),
		              qstr::skill,
		              qbi::rint (E (G->world)->ad_player_health.z),
		              qstr::nl_2);
	}
	// if (!ad_CheckZeroVector(world.ad_bleeding_dmg)) {
	t0 = qc::ad_CheckZeroVector (E (G->world)->ad_bleeding_dmg);
	if (!QI (t0))
	{
		// dprint("+ Bleeding %/HoT/Pause (");
		bi::dprint (qstr::bleeding_hot_pause);
		// ad_lftos(self, world.ad_bleeding_dmg_x, 1, 2, ad_BUFFER_DPRINT);
		qc::ad_lftos (self, E (G->world)->ad_bleeding_dmg.x, 1.0f, 2.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(" "); dprint(ftos(world.ad_bleeding_dmg_y));
		// dprint(" "); dprint(ftos(world.ad_bleeding_dmg_z));
		// dprint(")\n");
		game::dprint (qstr::space, E (G->world)->ad_bleeding_dmg.y, qstr::space, E (G->world)->ad_bleeding_dmg.z, qstr::nl_2);
	}
	// if (ad_query_configflag(ad_SVR_ITEMOFFSET)) dprint("+ All items use center origin\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADING_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::all_items_use_center_origin_nl);
		// else dprint("- All items use corner origin\n");
	}
	else
	{
		bi::dprint (qstr::all_items_use_corner_origin_nl);
		// dprint("+ All items are randomly rotated\n");
	}
	bi::dprint (qstr::all_items_are_randomly_rotated_nl);
	// if (ad_autoaim_cvar >= 1) dprint("+ Player weapon autoaim disabled\n");
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		bi::dprint (qstr::player_weapon_autoaim_disabled_nl);
		// else dprint("- Player weapon autoaim enabled\n");
	}
	else
	{
		bi::dprint (qstr::player_weapon_autoaim_enabled_nl);
		// if (ad_query_configflag(ad_SVR_ZAWARE)) dprint("- Z Aware Monster combat disabled\n");
	}
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::z_aware_monster_combat_disabled_nl);
		// else dprint("+ Z Aware Monster combat enabled\n");
	}
	else
	{
		bi::dprint (qstr::z_aware_monster_combat_enabled_nl);
		// if (ad_query_configflag(ad_SVR_FOOTSTEP)) dprint("- footstep sounds disabled\n");
	}
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::footstep_sounds_disabled_nl);
		// else dprint("+ footstep sounds enabled\n");
	}
	else
	{
		bi::dprint (qstr::footstep_sounds_enabled_nl);
		// if (ad_query_configflag(ad_SVR_LIQDAM)) dprint("- monster liquid damage disabled\n");
	}
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::monster_liquid_damage_disabled_nl);
		// else dprint("+ monster liquid damage enabled\n");
	}
	else
	{
		bi::dprint (qstr::monster_liquid_damage_enabled_nl);
		// if (ad_query_configflag(ad_SVR_DEVHELPER)) dprint("- Dev helpers (mark/arrow) disabled\n");
	}
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::dev_helpers_mark_arrow_disabled_nl);
		// else dprint("+ Dev helpers (mark/arrow) enabled\n");
	}
	else
	{
		bi::dprint (qstr::dev_helpers_mark_arrow_enabled_nl);
		// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) dprint("- MWheel ng/sng skip disabled\n");
	}
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		bi::dprint (qstr::mwheel_ng_sng_skip_disabled_nl);
		// else dprint("+ MWheel ng/sng skip enabled\n");
	}
	else
	{
		bi::dprint (qstr::mwheel_ng_sng_skip_enabled_nl);
		// if (ad_map_bodyfadeaway > 0) dprint("+ Monster dead body fade away\n");
	}
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		bi::dprint (qstr::monster_dead_body_fade_away_nl);
		// else dprint("- No fade away for monster bodies\n");
	}
	else
	{
		bi::dprint (qstr::no_fade_away_for_monster_bodies);
		// if (ad_map_bodyflrcheck > 0) dprint("+ Monster dead body check floor\n");
	}
	if (G->ad_map_bodyflrcheck > 0.0f)
	{
		bi::dprint (qstr::monster_dead_body_check_floor_nl);
		// else dprint("- No floor checks for monster bodies\n");
	}
	else
	{
		bi::dprint (qstr::no_floor_checks_for_monster_bodies);
		// if (ad_map_passivestate > 0) dprint("+ All monsters start in passive mode\n");
	}
	if (G->ad_map_passivestate > 0.0f)
	{
		bi::dprint (qstr::all_monsters_start_in_passive_mode);
	}
	// if (world.ad_ckeyhint == ad_TRUE) dprint("- Arcane Key Inventory Msg disabled\n");
	if (E (G->world)->ad_ckeyhint == G->TRUE_)
	{
		bi::dprint (qstr::arcane_key_inventory_msg_disabled_nl);
		// else dprint("+ Arcane Key Inventory Msg enabled\n");
	}
	else
	{
		bi::dprint (qstr::arcane_key_inventory_msg_enabled_nl);
		// if (ad_map_notrackondeath == ad_TRUE) dprint("+ No missile tracking on death\n");
	}
	if (G->ad_map_notrackondeath == G->TRUE_)
	{
		bi::dprint (qstr::no_missile_tracking_on_death_nl);
		// else dprint("- Missile tracking uses default\n");
	}
	else
	{
		bi::dprint (qstr::missile_tracking_uses_default_nl);
		// if (!ad_CheckZeroVector(world.ad_hazard_dmg)) {
	}
	t0 = qc::ad_CheckZeroVector (E (G->world)->ad_hazard_dmg);
	if (!QI (t0))
	{
		// dprint("+ Hazard dmg Wa ("); dprint(ftos(ad_map_hazarddmg_x));
		// dprint(") Sl ("); dprint(ftos(ad_map_hazarddmg_y));
		// dprint(") La ("); dprint(ftos(ad_map_hazarddmg_z));
		// dprint(")\n");
		game::dprint (qstr::hazard_dmg_wa,
		              G->ad_map_hazarddmg_x,
		              qstr::sl,
		              G->ad_map_hazarddmg_y,
		              qstr::la,
		              G->ad_map_hazarddmg_z,
		              qstr::nl_2);
	}
	// if (ad_map_jumpheight != ad_DEF_JUMPHEIGHT) {
	if (G->ad_map_jumpheight != G->ad_DEF_JUMPHEIGHT)
	{
		// dprint("+ Player jump height (");
		// dprint(ftos(ad_map_jumpheight)); dprint(")\n");
		game::dprint (qstr::player_jump_height, G->ad_map_jumpheight, qstr::nl_2);
	}
	// if (world.ad_fall_speedlow) {
	if (E (G->world)->ad_fall_speedlow != 0.0f)
	{
		// dprint("+ Player Fall Speed Low (");
		// dprint(ftos(ad_map_fallspeedlow)); dprint(")\n");
		game::dprint (qstr::player_fall_speed_low, G->ad_map_fallspeedlow, qstr::nl_2);
	}
	// if (world.ad_fall_speedhigh) {
	if (E (G->world)->ad_fall_speedhigh != 0.0f)
	{
		// dprint("+ Player Fall Speed High (");
		// dprint(ftos(ad_map_fallspeedhigh)); dprint(")\n");
		game::dprint (qstr::player_fall_speed_high, G->ad_map_fallspeedhigh, qstr::nl_2);
	}
	// if (world.ad_fall_dmg) {
	if (E (G->world)->ad_fall_dmg != 0.0f)
	{
		// dprint("+ Player Fall Damage (");
		// dprint(ftos(ad_map_falldmg)); dprint(")\n");
		game::dprint (qstr::player_fall_damage, G->ad_map_falldmg, qstr::nl_2);
	}
	// if (world.ad_fall_dmgwater) {
	if (E (G->world)->ad_fall_dmgwater != 0.0f)
	{
		// dprint("+ Player Fall Water Damage (");
		// dprint(ftos(ad_map_falldmgwater)); dprint(")\n");
		game::dprint (qstr::player_fall_water_damage, G->ad_map_falldmgwater, qstr::nl_2);
	}
	// if (ad_fog_active && ad_fog_control) {
	if (G->ad_fog_active && G->ad_fog_control.bits ())
	{
		// dprint("+ Gfog (");
		bi::dprint (qstr::gfog);
		// ad_lftos(self, ad_fog_control.ad_fog_currden, 2,3, ad_BUFFER_DPRINT); dprint(")(");
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currden, 2.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (qstr::rp_lp);
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_x, 1,3, ad_BUFFER_DPRINT); dprint(" ");
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.x, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (qstr::space);
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_y, 1,3, ad_BUFFER_DPRINT); dprint(" ");
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.y, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (qstr::space);
		// ad_lftos(self, ad_fog_control.ad_fog_currcol_z, 1,3, ad_BUFFER_DPRINT); dprint(")\n");
		qc::ad_lftos (self, E (G->ad_fog_control)->ad_fog_currcol.z, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (qstr::nl_2);
		// else dprint("* Global fog default not defined\n");
	}
	else
	{
		bi::dprint (qstr::global_fog_default_not_defined_nl);
		// if (ad_skyfog_active && ad_skyfog_control) {
	}
	if (G->ad_skyfog_active && G->ad_skyfog_control.bits ())
	{
		// dprint("+ Skyfog density changed (");
		bi::dprint (qstr::skyfog_density_changed);
		// ad_lftos(self, ad_skyfog_control.ad_skyfog_currden, 1,3, ad_BUFFER_DPRINT);
		qc::ad_lftos (self, E (G->ad_skyfog_control)->ad_skyfog_currden, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// dprint(")\n");
		bi::dprint (qstr::nl_2);
		// else dprint("* Sky fog default not defined\n");
	}
	else
	{
		bi::dprint (qstr::sky_fog_default_not_defined_nl);
		// if (ad_liquid_alpha != 1) {
	}
	if (G->ad_liquid_alpha != 1.0f)
	{
		// dprint("+ Water Alpha has changed (");
		bi::dprint (qstr::water_alpha_has_changed);
		// ad_lftos(self, ad_liquid_alpha, 0,3, ad_BUFFER_DPRINT); dprint(")\n");
		qc::ad_lftos (self, G->ad_liquid_alpha, 0.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		bi::dprint (qstr::nl_2);
	}
	// if (ad_map_gravity != ad_DEF_GRAVITY) {
	if (G->ad_map_gravity != G->ad_DEF_GRAVITY)
	{
		// dprint("+ Map gravity has changed (");
		// dprint(ftos(ad_map_gravity)); dprint(")\n");
		game::dprint (qstr::map_gravity_has_changed, G->ad_map_gravity, qstr::nl_2);
	}
	// dprint("+ Lightstyle compiler lights at (");
	// dprint(ftos(ad_mapstyle_start)); dprint(")\n");
	game::dprint (qstr::lightstyle_compiler_lights_at, G->ad_mapstyle_start, qstr::nl_2);
	// if (ad_engine == ad_ENG_DPEXT) {
	if (G->ad_engine == G->VR_ATT_DAGGER_)
	{
		// dprint("+ DP features ( ");
		bi::dprint (qstr::dp_features);
		// if (ad_ext_dpfog) dprint("FOG ");
		if (G->ad_ext_dpfog != 0.0f)
		{
			bi::dprint (qstr::fog);
		}
		// if (ad_ext_dpsurf) dprint("SURF ");
		if (G->ad_ext_dpsurf != 0.0f)
		{
			bi::dprint (qstr::surf);
		}
		// if (ad_ext_dprain) dprint("RAIN ");
		if (G->ad_ext_dprain != 0.0f)
		{
			bi::dprint (qstr::rain);
		}
		// if (ad_ext_dpsnow) dprint("SNOW ");
		if (G->ad_ext_dpsnow != 0.0f)
		{
			bi::dprint (qstr::snow);
		}
		// dprint(")\n");
		bi::dprint (qstr::nl_2);
	}
	// if (ad_engine == ad_ENG_DPEXT && ad_ext_fteskin) {
	if ((G->ad_engine == G->VR_ATT_DAGGER_) && G->ad_ext_fteskin)
	{
		// dprint("+ FTE features ( ");
		bi::dprint (qstr::fte_features);
		// if (ad_ext_fteskin) dprint("SKIN/LADDER ");
		if (G->ad_ext_fteskin != 0.0f)
		{
			bi::dprint (qstr::skin_ladder);
		}
		// dprint(")\n");
		bi::dprint (qstr::nl_2);
	}
	// if (coop > 0) {
	if (G->coop > 0.0f)
	{
		// if (ad_coop_weapons == ad_FALSE) dprint("+ COOP weapons respawn TRUE\n");
		if (G->ad_coop_weapons == G->cVR_OffHand)
		{
			bi::dprint (qstr::coop_weapons_respawn_true_nl);
			// else dprint("- COOP weapons respawn FALSE\n");
		}
		else
		{
			bi::dprint (qstr::coop_weapons_respawn_false_nl);
			// if (ad_coop_ammoboxes == ad_FALSE) dprint("- COOP ammo boxes respawn FALSE\n");
		}
		if (G->ad_coop_ammoboxes == G->cVR_OffHand)
		{
			bi::dprint (qstr::coop_ammo_boxes_respawn_false_nl);
			// else dprint("+ COOP ammo boxes respawn TRUE\n");
		}
		else
		{
			bi::dprint (qstr::coop_ammo_boxes_respawn_true_nl);
			// if (ad_coop_health == ad_FALSE) dprint("- COOP health packs respawn FALSE\n");
		}
		if (G->ad_coop_health == G->cVR_OffHand)
		{
			bi::dprint (qstr::coop_health_packs_respawn_false_nl);
			// else dprint("+ COOP health packs respawn TRUE\n");
		}
		else
		{
			bi::dprint (qstr::coop_health_packs_respawn_true_nl);
			// if (ad_coop_powerups == ad_FALSE) dprint("- COOP powerups respawn FALSE\n");
		}
		if (G->ad_coop_powerups == G->cVR_OffHand)
		{
			bi::dprint (qstr::coop_powerups_respawn_false_nl);
			// else dprint("+ COOP powerups respawn TRUE\n");
		}
		else
		{
			bi::dprint (qstr::coop_powerups_respawn_true_nl);
			// dprint("--------------------------------------\n");
		}
	}
	bi::dprint (qstr::nl_4);
	// };
}

// ad/ad_settings.qc:816
void ad_givesigil (Ent self, float ad_sigil_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_givesigil);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// dprint("\b[SIGIL]\b Server updated (");
	// dprint(ftos(ad_sigil_bit)); dprint(")\n");
	game::dprint (qstr::server_updated, ad_sigil_bit, qstr::nl_2);
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY1) ad_update_configflag(ad_SVR_RUNE_KEY1,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_update_configflag (G->TRUE_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY2) ad_update_configflag(ad_SVR_RUNE_KEY2,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_update_configflag (G->VR_ATT_DAGGER_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY3) ad_update_configflag(ad_SVR_RUNE_KEY3,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_update_configflag (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->TRUE_);
	}
	// if (ad_sigil_bit & ad_SVR_RUNE_KEY4) ad_update_configflag(ad_SVR_RUNE_KEY4,ad_TRUE);
	if ((float)((int)ad_sigil_bit & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_update_configflag (G->FL_CLIENT_, G->TRUE_);
	}
	// };
}

// ad/ad_settings.qc:831
void ad_givekey (Ent self, float ad_key_bit)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_givekey);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// dprint("\b[KEYS]\b Inventory updated (");
	// dprint(ftos(ad_key_bit)); dprint(")\n");
	game::dprint (qstr::inventory_updated, ad_key_bit, qstr::nl_2);
	// if (ad_key_bit & ad_IT_KEY1) self.items = self.items | ad_IT_KEY1;
	if ((float)((int)ad_key_bit & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	}
	// if (ad_key_bit & ad_IT_KEY2) self.items = self.items | ad_IT_KEY2;
	if ((float)((int)ad_key_bit & (int)G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f)
	{
		self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	}
	// };
}

// ad/ad_settings.qc:846
void ad_toggleautoaim (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleautoaim);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_autoaim_cvar >= 1) ad_autoaim_cvar = 0.93;
	if (G->ad_autoaim_cvar >= 1.0f)
	{
		G->ad_autoaim_cvar = 0.930000007f;
		// else ad_autoaim_cvar = 1;
	}
	else
	{
		G->ad_autoaim_cvar = 1.0f;
		// cvar_set("sv_aim", ftos(ad_autoaim_cvar));
	}
	bi::cvar_set (qstr::sv_aim, Str (QI (bi::ftos (G->ad_autoaim_cvar).bits ())));
	// sprint(self, "\b[Impulse]\b Auto aim state (");
	qc::sprint (self, qstr::auto_aim_state);
	// if (ad_autoaim_cvar < 1) sprint(self, "ON)\n");
	if (G->ad_autoaim_cvar < 1.0f)
	{
		qc::sprint (self, qstr::on_nl);
		// };
		return;
	}
	// else sprint(self, "OFF)\n");
	qc::sprint (self, qstr::off_nl);
	// };
}

// ad/ad_settings.qc:863
void ad_toggleprojsize (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleprojsize);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_playerprojsize == 1) ad_playerprojsize = 0;
	if (G->ad_playerprojsize == 1.0f)
	{
		G->ad_playerprojsize = 0.0f;
		// else ad_playerprojsize = 1;
	}
	else
	{
		G->ad_playerprojsize = 1.0f;
		// sprint(self, "\b[Impulse]\b Player proj size (");
	}
	qc::sprint (self, qstr::player_proj_size);
	// if (ad_playerprojsize == 1) sprint(self, "SMALL)\n");
	if (G->ad_playerprojsize == 1.0f)
	{
		qc::sprint (self, qstr::small_nl);
		// };
		return;
	}
	// else sprint(self, "LARGE)\n");
	qc::sprint (self, qstr::large_nl);
	// };
}

// ad/ad_settings.qc:879
void ad_togglezaware (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglezaware);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_ZAWARE)) ad_update_configflag(ad_SVR_ZAWARE, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_ZAWARE, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Z Aware Monsters (");
	}
	qc::sprint (self, qstr::z_aware_monsters);
	// if (ad_query_configflag(ad_SVR_ZAWARE)) sprint(self, "Disabled)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::disabled_nl);
		// };
		return;
	}
	// else sprint(self, "Enabled)\n");
	qc::sprint (self, qstr::enabled_nl);
	// };
}

// ad/ad_settings.qc:895
void ad_togglepixels (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglepixels);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b texture filtering (");
	qc::sprint (self, qstr::texture_filtering);
	// if (ad_pixelmode == ad_TRUE) {
	if (G->ad_pixelmode == G->TRUE_)
	{
		// ad_pixelmode = ad_FALSE;
		G->ad_pixelmode = G->cVR_OffHand;
		// stuffcmd(self, "\ngl_texturemode GL_LINEAR_MIPMAP_LINEAR\n");
		qc::stuffcmd (self, qstr::nl_gl_texturemode_gl_linear_mipmap);
		// sprint(self, "blurry)\n");
		qc::sprint (self, qstr::blurry_nl);
		// };
		return;
	}
	// ad_pixelmode = ad_TRUE;
	G->ad_pixelmode = G->TRUE_;
	// stuffcmd(self, "\ngl_texturemode GL_NEAREST_MIPMAP_LINEAR\n");
	qc::stuffcmd (self, qstr::nl_gl_texturemode_gl_nearest_mipmap);
	// sprint(self, "crispy)\n");
	qc::sprint (self, qstr::crispy_nl);
	// };
}

// ad/ad_settings.qc:915
void ad_togglefootstep (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglefootstep);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_FOOTSTEP)) ad_update_configflag(ad_SVR_FOOTSTEP, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_FOOTSTEP, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b footsteps (");
	}
	qc::sprint (self, qstr::footsteps);
	// if (ad_query_configflag(ad_SVR_FOOTSTEP)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:931
void ad_toggleliquiddmg (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleliquiddmg);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_LIQDAM)) ad_update_configflag(ad_SVR_LIQDAM, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PRIMARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_LIQDAM, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PRIMARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Monster Liquid Damage (");
	}
	qc::sprint (self, qstr::monster_liquid_damage);
	// if (ad_query_configflag(ad_SVR_LIQDAM)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:947
void ad_toggleshotgunproj (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleshotgunproj);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) ad_update_configflag(ad_SVR_SHOTGPROJ, ad_FALSE);
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_SHOTGPROJ, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Shotgun Projectiles (");
	}
	qc::sprint (self, qstr::shotgun_projectiles);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:963
void ad_toggleshotguncase (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleshotguncase);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) ad_update_configflag(ad_SVR_SHOTGCASE, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_SHOTGCASE, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Shotgun Casing (");
	}
	qc::sprint (self, qstr::shotgun_casing);
	// if (ad_query_configflag(ad_SVR_SHOTGCASE)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:979
void ad_togglenomwheelskip (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglenomwheelskip);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) ad_update_configflag(ad_SVR_MWHEELSKIP, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_MWHEELSKIP, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Mouse Wheel NG/SNG skip (");
	}
	qc::sprint (self, qstr::mouse_wheel_ng_sng_skip);
	// if (ad_query_configflag(ad_SVR_MWHEELSKIP)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PRIMARY_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:995
void ad_toggletrackmissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggletrackmissile);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_map_notrackondeath == ad_TRUE) ad_map_notrackondeath = ad_FALSE;
	if (G->ad_map_notrackondeath == G->TRUE_)
	{
		G->ad_map_notrackondeath = G->cVR_OffHand;
		// else ad_map_notrackondeath = ad_TRUE;
	}
	else
	{
		G->ad_map_notrackondeath = G->TRUE_;
		// sprint(self, "\b[Impulse]\b Tracking Missiles (");
	}
	qc::sprint (self, qstr::tracking_missiles);
	// if (ad_map_notrackondeath == ad_FALSE) sprint(self, "OFF)\n");
	if (G->ad_map_notrackondeath == G->cVR_OffHand)
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1011
void ad_togglecoopartifacts (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopartifacts);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Drop Artifacts (");
	qc::sprint (self, qstr::coop_drop_artifacts);
	// if (ad_coop_artifacts == ad_TRUE) {
	if (G->ad_coop_artifacts == G->TRUE_)
	{
		// ad_coop_artifacts = ad_FALSE;
		G->ad_coop_artifacts = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// ad_coop_artifacts = ad_TRUE;
	G->ad_coop_artifacts = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1030
void ad_togglecoopweapons (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopweapons);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Weapons Respawn (");
	qc::sprint (self, qstr::coop_weapons_respawn);
	// if (ad_coop_weapons == ad_TRUE) {
	if (G->ad_coop_weapons == G->TRUE_)
	{
		// ad_coop_weapons = ad_FALSE;
		G->ad_coop_weapons = G->cVR_OffHand;
		// sprint(self, "ON)\n");
		qc::sprint (self, qstr::on_nl);
		// };
		return;
	}
	// ad_coop_weapons = ad_TRUE;
	G->ad_coop_weapons = G->TRUE_;
	// sprint(self, "OFF)\n");
	qc::sprint (self, qstr::off_nl);
	// };
}

// ad/ad_settings.qc:1049
void ad_togglecoopammoboxes (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoopammoboxes);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Ammo Boxes Respawn (");
	qc::sprint (self, qstr::coop_ammo_boxes_respawn);
	// if (ad_coop_ammoboxes == ad_TRUE) {
	if (G->ad_coop_ammoboxes == G->TRUE_)
	{
		// ad_coop_ammoboxes = ad_FALSE;
		G->ad_coop_ammoboxes = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// ad_coop_ammoboxes = ad_TRUE;
	G->ad_coop_ammoboxes = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1068
void ad_togglecoophealth (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecoophealth);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Health Packs Respawn (");
	qc::sprint (self, qstr::coop_health_packs_respawn);
	// if (ad_coop_health == ad_TRUE) {
	if (G->ad_coop_health == G->TRUE_)
	{
		// ad_coop_health = ad_FALSE;
		G->ad_coop_health = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// ad_coop_health = ad_TRUE;
	G->ad_coop_health = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1087
void ad_togglecooppowerups (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglecooppowerups);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_cooponlymode()) return;  // Coop only
	t0 = qc::ad_impulse_cooponlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// sprint(self, "\b[SETTINGS]\b COOP Powerups Respawn (");
	qc::sprint (self, qstr::coop_powerups_respawn);
	// if (ad_coop_powerups == ad_TRUE) {
	if (G->ad_coop_powerups == G->TRUE_)
	{
		// ad_coop_powerups = ad_FALSE;
		G->ad_coop_powerups = G->cVR_OffHand;
		// sprint(self, "OFF)\n");
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// ad_coop_powerups = ad_TRUE;
	G->ad_coop_powerups = G->TRUE_;
	// sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1106
float ad_query_weathersystem ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_query_weathersystem);
	// if (!ad_ext_active) return ad_FALSE;
	if (!QI (G->ad_ext_active))
	{
		return 0.0f;
	}
	// if (!ad_ext_dprain || !ad_ext_dpsnow) return ad_FALSE;
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		return 0.0f;
	}
	// return ad_weathersys;
	return G->ad_weathersys;
}

// ad/ad_settings.qc:1117
void ad_toggleweather (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleweather);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (!ad_ext_active) {
	if (!QI (G->ad_ext_active))
	{
		// sprint(self,"\b[Impulse]\b Engine does not support weather.\n");
		qc::sprint (self, qstr::engine_does_not_support_weather_nl);
		// return;
		return;
	}
	// if (!ad_ext_dprain || !ad_ext_dpsnow) {
	if ((!G->ad_ext_dprain) || (!G->ad_ext_dpsnow))
	{
		// sprint(self,"\b[Impulse]\b Weather particles not available.\n");
		qc::sprint (self, qstr::weather_particles_not_available_nl);
		// return;
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_weathersys == ad_TRUE) ad_weathersys = ad_FALSE;
	if (G->ad_weathersys == G->TRUE_)
	{
		G->ad_weathersys = G->cVR_OffHand;
		// else ad_weathersys = ad_TRUE;
	}
	else
	{
		G->ad_weathersys = G->TRUE_;
		// sprint(self, "\b[Impulse]\b Particle weather system (");
	}
	qc::sprint (self, qstr::particle_weather_system);
	// if (ad_weathersys == ad_FALSE) sprint(self, "OFF)\n");
	if (G->ad_weathersys == G->cVR_OffHand)
	{
		qc::sprint (self, qstr::off_nl);
		// else sprint(self, "ON)\n");
	}
	else
	{
		qc::sprint (self, qstr::on_nl);
		// if (ad_checkextension("FTE_SV_POINTPARTICLES"))
	}
	t0 = bi::ad_checkextension (qstr::fte_sv_pointparticles.id ()) != 0.0f;
	if (QI (t0))
	{
		// if (ad_weathersys == ad_TRUE) stuffcmd(self, "\nr_part_rain 1\n");
		if (G->ad_weathersys == G->TRUE_)
		{
			qc::stuffcmd (self, qstr::nl_r_part_rain_1_nl);
			// else stuffcmd(self, "\nr_part_rain 0\n");
			return;
		}
		qc::stuffcmd (self, qstr::nl_r_part_rain_0_nl);
		// };
		return;
	}
	// if (ad_weathersys == ad_TRUE) {
	if (G->ad_weathersys == G->TRUE_)
	{
		// stuffcmd(self, "\ncl_particles_rain 1\n");
		qc::stuffcmd (self, qstr::nl_cl_particles_rain_1_nl);
		// stuffcmd(self, "\ncl_particles_snow 1\n");
		qc::stuffcmd (self, qstr::nl_cl_particles_snow_1_nl);
		// };
		return;
	}
	// stuffcmd(self, "\ncl_particles_rain 0\n");
	qc::stuffcmd (self, qstr::nl_cl_particles_rain_0_nl);
	// stuffcmd(self, "\ncl_particles_snow 0\n");
	qc::stuffcmd (self, qstr::nl_cl_particles_snow_0_nl);
	// };
}

// ad/ad_settings.qc:1166
void ad_togglebodyremoval (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglebodyremoval);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_map_bodyfadeaway > 0) ad_map_bodyfadeaway = 0;
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		G->ad_map_bodyfadeaway = 0.0f;
		// else ad_map_bodyfadeaway = 5;
	}
	else
	{
		G->ad_map_bodyfadeaway = 5.0f;
		// sprint(self, "\b[Impulse]\b Monster body removal (");
	}
	qc::sprint (self, qstr::monster_body_removal);
	// if (ad_map_bodyfadeaway > 0) sprint(self, "ON)\n");
	if (G->ad_map_bodyfadeaway > 0.0f)
	{
		qc::sprint (self, qstr::on_nl);
		// };
		return;
	}
	// else sprint(self, "OFF)\n");
	qc::sprint (self, qstr::off_nl);
	// };
}

// ad/ad_settings.qc:1183
void ad_togglenotargetblock (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglenotargetblock);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_map_notargetblock =  1 - ad_map_notargetblock;
	G->ad_map_notargetblock = 1.0f - G->ad_map_notargetblock;
	// sprint(self, "\b[Impulse]\b notarget item block (");
	qc::sprint (self, qstr::notarget_item_block);
	// if (ad_map_notargetblock > 0) sprint(self, "OFF)\n");
	if (G->ad_map_notargetblock > 0.0f)
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1198
void ad_display_randomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randomizer);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaycenter_randomseed();
	qc::ad_displaycenter_randomseed (self);
	// };
}

// ad/ad_settings.qc:1209
void ad_display_randflags (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randflags);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaydebug_randflags();
	qc::ad_displaydebug_randflags (self);
	// };
}

// ad/ad_settings.qc:1220
void ad_display_randupgrade (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_display_randupgrade);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_displaydebug_weaponupgrades();
	qc::ad_displaydebug_weaponupgrades (self);
	// };
}

// ad/ad_settings.qc:1231
void ad_reset_randomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_reset_randomizer);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_rnd_ResetRandomSeed(ad_RND_ACTIVERESET);
	qc::ad_rnd_ResetRandomSeed (self, G->SPAWNFLAG_SF_SILENT_WAKEUP_);
	// };
}

// ad/ad_settings.qc:1245
void ad_togglehpmax (float ad_hpshift)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_togglehpmax);
	float t0;
	int ad_playent;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	game::self ().set (&qfields::impulse, 0.0f);
	// if (self.ad_tog_health <= 0) self.ad_tog_health = 1;
	if (E (G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	// sprint(self, "\b[Impulse]\b Max HP/Mega (");
	qc::sprint (G->self, qstr::max_hp_mega);
	// sprint(self, ftos(ad_HEAL_PLAYMAX * self.ad_tog_health));
	qc::sprint (G->self, Str (QI (bi::ftos (G->VR_SHOVE_MINSPEED_ * E (G->self)->ad_tog_health).bits ())));
	// self.ad_tog_health = self.ad_tog_health - ad_hpshift;
	game::self ().set (&qfields::ad_tog_health, E (G->self)->ad_tog_health - ad_hpshift);
	// if (self.ad_tog_health <= 0) self.ad_tog_health = 1;
	if (E (G->self)->ad_tog_health <= 0.0f)
	{
		game::self ().set (&qfields::ad_tog_health, 1.0f);
	}
	// sprint(self, ") - (");
	qc::sprint (G->self, qstr::rp_space_dash_space_lp);
	// sprint(self, ftos(ad_HEAL_PLAYMAX * self.ad_tog_health));
	qc::sprint (G->self, Str (QI (bi::ftos (G->VR_SHOVE_MINSPEED_ * E (G->self)->ad_tog_health).bits ())));
	// sprint(self, ")\n");
	qc::sprint (G->self, qstr::nl_2);
	// ad_playent = find(world, classname, "player");
	ad_playent = bi::find (G->world, fld::classname, qstr::player).ofs ();
	// while (ad_playent) {
	for (;;)
	{
		frame.loop ();
		if (!ad_playent)
			break;
		// ad_playent.ad_tog_health = self.ad_tog_health;
		Ent (ad_playent).set (&qfields::ad_tog_health, E (G->self)->ad_tog_health);
		// ad_playent.max_health = ad_HEAL_PLAYMAX * ad_playent.ad_tog_health;
		Ent (ad_playent).set (&qfields::max_health, G->VR_SHOVE_MINSPEED_ * E (ad_playent)->ad_tog_health);
		// ad_playent.ad_mega_health = ad_HEAL_MEGAMAX * ad_playent.ad_tog_health;
		Ent (ad_playent).set (&qfields::ad_mega_health, G->VR_THROW_MISSILE_SPEED_ * E (ad_playent)->ad_tog_health);
		// if (ad_playent.max_health <= 0) ad_playent.max_health = ad_HEAL_PLAYMAX;
		if (E (ad_playent)->max_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::max_health, G->VR_SHOVE_MINSPEED_);
		}
		// if (ad_playent.ad_mega_health <= 0) ad_playent.ad_mega_health = ad_HEAL_MEGAMAX;
		if (E (ad_playent)->ad_mega_health <= 0.0f)
		{
			Ent (ad_playent).set (&qfields::ad_mega_health, G->VR_THROW_MISSILE_SPEED_);
		}
		// if (ad_playent.health > ad_playent.max_health) {
		if (E (ad_playent)->health > E (ad_playent)->max_health)
		{
			// ad_T_Damage(ad_playent, world, world, 1, ad_NOARMOR);
			qc::ad_T_Damage (Ent (ad_playent), G->world, G->world, 1.0f, G->VR_ATT_DAGGER_);
			// ad_playent.health = ad_playent.max_health;
			Ent (ad_playent).set (&qfields::health, E (ad_playent)->max_health);
		}
		// ad_playent = find(ad_playent, classname, "player");
		ad_playent = bi::find (Ent (ad_playent), fld::classname, qstr::player).ofs ();
	}
	// }
	// };
}

// ad/ad_settings.qc:1292
void ad_toggleupgradeaxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradeaxe);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Shadow Axe Removed\n");
		bi::dprint (qstr::shadow_axe_removed_nl);
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_AXE;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
		// else {
		// if (self.ad_moditems & ad_IT_UPGRADE_GHOOK) {
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// dprint ("\b[Impulse]\b Removing Grapple Hook!\n");
			bi::dprint (qstr::removing_grapple_hook_nl);
			// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_UPGRADE_GHOOK);
			t0 = self->ad_moditems - (float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_);
			self.set (&qfields::ad_moditems, t0);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
		}
		// dprint("\b[Impulse]\b Shadow Axe Added\n");
		bi::dprint (qstr::shadow_axe_added_nl);
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_AXE;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		// self.weapon = ad_IT_AXE;
		self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// if (self.weapon == ad_IT_AXE) ad_W_SetCurrentAmmo(self);
	}
	if (self->weapon == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
	{
		qc::ad_W_SetCurrentAmmo (G->self);
	}
	// };
}

// ad/ad_settings.qc:1326
void ad_toggleupgradehook ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradehook);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (!self.ad_hookent) ad_GrappleHook_Setup();
	if (!self->ad_hookent)
	{
		qc::ad_GrappleHook_Setup (self);
	}
	// if (self.ad_moditems & ad_IT_UPGRADE_GHOOK) {
	if ((float)((int)self->ad_moditems & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		// if (self.ad_gh_hookstyle == ad_GNC_HOOKLINE) {
		if (self->ad_gh_hookstyle == G->cVR_OffHand)
		{
			// self.ad_gh_hookstyle = ad_GNC_HOOKBOOST;
			self.set (&qfields::ad_gh_hookstyle, G->TRUE_);
			// dprint("\b[Impulse]\b BOOST Grapple Hook Style\n");
			bi::dprint (qstr::boost_grapple_hook_style_nl);
			// else {
			// dprint("\b[Impulse]\b Grapple Hook Removed!\n");
		}
		else
		{
			bi::dprint (qstr::grapple_hook_removed_nl);
			// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_GHOOK;
			self.set (&qfields::ad_moditems, self->ad_moditems - G->VR_HANDGUARD_MAIN_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			// else {
			// if (self.ad_moditems & ad_IT_UPGRADE_AXE) {
		}
	}
	else
	{
		if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// dprint("\b[Impulse]\b Removing Shadow Axe!\n");
			bi::dprint (qstr::removing_shadow_axe_nl);
			// self.ad_moditems = self.ad_moditems - (self.ad_moditems & ad_IT_UPGRADE_AXE);
			t0 = self->ad_moditems - (float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::ad_moditems, t0);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
			qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
		}
		// dprint("\b[Impulse]\b LINE Grapple Hook Added\n");
		bi::dprint (qstr::line_grapple_hook_added_nl);
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_GHOOK;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->VR_HANDGUARD_MAIN_));
		// self.ad_gh_hookstyle = ad_GNC_HOOKLINE;
		self.set (&qfields::ad_gh_hookstyle, 0.0f);
		// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
		qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->TRUE_);
		// self.weapon = ad_IT_AXE;
		self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_GrappleHook_Display();
	}
	qc::ad_GrappleHook_Display (self);
	// ad_W_SetCurrentAmmo(self);
	qc::ad_W_SetCurrentAmmo (G->self);
	// };
}

// ad/ad_settings.qc:1375
void ad_toggleupgradessg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradessg);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG) {
	if ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Widowmaker Shotgun Removed\n");
		bi::dprint (qstr::widowmaker_shotgun_removed_nl);
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_SSG;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->VR_ATT_DAGGER_);
		// else {
		// dprint("\b[Impulse]\b Widowmaker Shotgun Added\n");
	}
	else
	{
		bi::dprint (qstr::widowmaker_shotgun_added_nl);
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_SSG;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->VR_ATT_DAGGER_));
		// self.weapon = ad_IT_SUPER_SHOTGUN;
		self.set (&qfields::weapon, G->VR_ATT_DAGGER_);
		// ad_W_SetCurrentAmmo(self);
	}
	qc::ad_W_SetCurrentAmmo (G->self);
	// };
}

// ad/ad_settings.qc:1399
void ad_toggleupgradelg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggleupgradelg);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (self.ad_moditems & ad_IT_UPGRADE_LG) {
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// dprint("\b[Impulse]\b Plasma Gun Removed\n");
		bi::dprint (qstr::plasma_gun_removed_nl);
		// self.ad_moditems = self.ad_moditems - ad_IT_UPGRADE_LG;
		self.set (&qfields::ad_moditems, self->ad_moditems - G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// else {
		// dprint("\b[Impulse]\b Plasma Gun Added\n");
	}
	else
	{
		bi::dprint (qstr::plasma_gun_added_nl);
		// self.ad_moditems = self.ad_moditems | ad_IT_UPGRADE_LG;
		self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		// self.weapon = ad_IT_LIGHTNING;
		self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_W_SetCurrentAmmo(self);
	}
	qc::ad_W_SetCurrentAmmo (G->self);
	// };
}

// ad/ad_settings.qc:1423
void ad_toggledevhelpers (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_toggledevhelpers);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) ad_update_configflag(ad_SVR_DEVHELPER, ad_FALSE);
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, G->cVR_OffHand);
		// else ad_update_configflag(ad_SVR_DEVHELPER, ad_TRUE);
	}
	else
	{
		qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_, G->TRUE_);
		// sprint(self, "\b[Impulse]\b Dev Helpers are (");
	}
	qc::sprint (self, qstr::dev_helpers_are);
	// if (ad_query_configflag(ad_SVR_DEVHELPER)) sprint(self, "OFF)\n");
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::off_nl);
		// };
		return;
	}
	// else sprint(self, "ON)\n");
	qc::sprint (self, qstr::on_nl);
	// };
}

// ad/ad_settings.qc:1441
void ad_CycleParticleDebug (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CycleParticleDebug);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// ad_part_debug = ad_part_debug + 1;
	G->ad_part_debug = G->ad_part_debug + 1.0f;
	// if (ad_part_debug > ad_PARTICLE_DEBUGMAX) ad_part_debug = 0;
	if (G->ad_part_debug > G->VR_ATT_DAGGER_)
	{
		G->ad_part_debug = 0.0f;
	}
	// sprint(self, "\b[Impulse]\b Particle debug level (");
	qc::sprint (self, qstr::particle_debug_level);
	// sprint(self, ftos(ad_part_debug));
	qc::sprint (self, Str (QI (bi::ftos (G->ad_part_debug).bits ())));
	// sprint(self, ")\n");
	qc::sprint (self, qstr::nl_2);
	// };
}

// ad/ad_settings.qc:1462
void ad_CheatCommand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheatCommand);
	const Ent self = game::self ();
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// dprint("\b[Impulse 9]\b Weapon Cheat Command\n");
	// dprint("- Use Impulse 245 to get silver/gold keys!\n");
	game::dprint (qstr::weapon_cheat_command_nl, qstr::use_impulse_245_to_get_silver);
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// self.ammo_rockets = 75;
	self.set (&qfields::ammo_rockets, 75.0f);
	// self.ammo_nails = 150;
	self.set (&qfields::ammo_nails, 150.0f);
	// self.ammo_shells = 150;
	self.set (&qfields::ammo_shells, 150.0f);
	// self.ammo_cells = 150;
	self.set (&qfields::ammo_cells, 150.0f);
	// self.items = self.items | ad_IT_AXE | ad_IT_SHOTGUN | ad_IT_SUPER_SHOTGUN | ad_IT_NAILGUN |
	// ad_IT_SUPER_NAILGUN | ad_IT_GRENADE_LAUNCHER | ad_IT_ROCKET_LAUNCHER | ad_IT_LIGHTNING;
	self.set (&qfields::items,
	          (float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)(float)((int)
	                                                                                                                 self->items |
	                                                                                                             (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) |
	                                                                                                (int)G->TRUE_) |
	                                                                                   (int)G->VR_ATT_DAGGER_) |
	                                                                      (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) |
	                                                         (int)G->FL_CLIENT_) |
	                                            (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) |
	                               (int)G->FL_MONSTER_) |
	                  (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
	// self.items = self.items | ad_IT_ARMOR1;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_));
	// self.weapon = ad_IT_LIGHTNING;
	self.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
	// ad_W_SetCurrentAmmo (self);
	qc::ad_W_SetCurrentAmmo (G->self);
	// };
}

// ad/ad_settings.qc:1487
void ad_AirTankCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_AirTankCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 247]\b Air Tank Cheat\n");
	bi::dprint (qstr::air_tank_cheat_nl);
	// self.ad_airtank_time = 1;
	self.set (&qfields::ad_airtank_time, 1.0f);
	// self.ad_airtank_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_airtank_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTAIRTANK;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_BUSY_));
	// };
}

// ad/ad_settings.qc:1503
void ad_LavaShieldCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_LavaShieldCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 246]\b Lava Shield Cheat\n");
	bi::dprint (qstr::lava_shield_cheat_nl);
	// self.ad_lavashield_time = 1;
	self.set (&qfields::ad_lavashield_time, 1.0f);
	// self.ad_lavashield_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_lavashield_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTLAVASHIELD;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
	// };
}

// ad/ad_settings.qc:1519
void ad_BlastBeltCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_BlastBeltCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 248]\b Blast Belt Cheat\n");
	bi::dprint (qstr::blast_belt_cheat_nl);
	// self.ad_blastbelt_time = 1;
	self.set (&qfields::ad_blastbelt_time, 1.0f);
	// self.ad_blastbelt_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_blastbelt_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTBLASTBELT;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1535
void ad_JumpBootsCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_JumpBootsCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 249]\b Endless Jump Boots Cheat\n");
	bi::dprint (qstr::endless_jump_boots_cheat_nl);
	// self.ad_jumpboots_time = 1;
	self.set (&qfields::ad_jumpboots_time, 1.0f);
	// self.ad_jumpboots_airmax = -1;   // Endless jumping
	self.set (&qfields::ad_jumpboots_airmax, -1.0f);
	// self.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
	self.set (&qfields::ad_jumpboots_height, G->ad_ART_JUMPHEIGHT);
	// self.ad_jumpboots_forward = 0;
	self.set (&qfields::ad_jumpboots_forward, 0.0f);
	// self.ad_jumpboots_finished = ad_POWERUP_VANIA; // Infinite
	self.set (&qfields::ad_jumpboots_finished, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTJUMPBOOTS;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1554
void ad_SharpshooterCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SharpshooterCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 250]\b Sharp Shooter Cheat\n");
	bi::dprint (qstr::sharp_shooter_cheat_nl);
	// self.ad_sharpshoot_time = 1;
	self.set (&qfields::ad_sharpshoot_time, 1.0f);
	// self.ad_sharpshoot_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_sharpshoot_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTSHARP;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1571
void ad_NailPiercerCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NailPiercerCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 251]\b Nail Piercer Cheat\n");
	bi::dprint (qstr::nail_piercer_cheat_nl);
	// self.ad_nailpiercer_time = 1;
	self.set (&qfields::ad_nailpiercer_time, 1.0f);
	// self.ad_nailpiercer_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_nailpiercer_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// self.ad_moditems = self.ad_moditems | ad_IT_ARTPIERCE;
	self.set (&qfields::ad_moditems, (float)((int)self->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1588
void ad_EnvSuitCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_EnvSuitCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 252]\b Environmental Suit Cheat\n");
	bi::dprint (qstr::environmental_suit_cheat_nl);
	// self.ad_rad_time = 1;
	self.set (&qfields::ad_rad_time, 1.0f);
	// self.ad_radsuit_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_radsuit_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_SUIT;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
	// };
}

// ad/ad_settings.qc:1604
void ad_PentagramCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PentagramCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 253]\b Pentagram of Protection Cheat\n");
	bi::dprint (qstr::pentagram_of_protection_cheat_nl);
	// self.ad_invincible_time = 1;
	self.set (&qfields::ad_invincible_time, 1.0f);
	// self.ad_invincible_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_invincible_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_INVULNERABILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1620
void ad_InvisibleCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_InvisibleCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 254]\b Ring of Shadows Cheat\n");
	bi::dprint (qstr::ring_of_shadows_cheat_nl);
	// self.ad_invisible_time = 1;
	self.set (&qfields::ad_invisible_time, 1.0f);
	// self.ad_invisible_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::ad_invisible_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_INVISIBILITY;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
	// };
}

// ad/ad_settings.qc:1636
void ad_QuadDamageCheat (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_QuadDamageCheat);
	float t0;
	// if (ad_impulse_activecameras()) return; // Are cameras active
	t0 = qc::ad_impulse_activecameras (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_playeronly()) return;  // Player only
	t0 = qc::ad_impulse_playeronly (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_devonlymode()) return;  // Dev mode only
	t0 = qc::ad_impulse_devonlymode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_dmcoopmode()) return;  // No Dm/Coop mode
	t0 = qc::ad_impulse_dmcoopmode (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (ad_impulse_skill03only()) return;  // skill 0-3 only
	t0 = qc::ad_impulse_skill03only (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// self.impulse = 0;
	self.set (&qfields::impulse, 0.0f);
	// dprint("\b[Impulse 255]\b Quad Damage Cheat\n");
	bi::dprint (qstr::quad_damage_cheat_nl);
	// self.super_time = 1;
	self.set (&qfields::super_time, 1.0f);
	// self.super_damage_finished = time + ad_POWERUP_TIMER;
	self.set (&qfields::super_damage_finished, G->time + G->IID_LAVA_NAILGUN_);
	// self.items = self.items | ad_IT_QUAD;
	self.set (&qfields::items, (float)((int)self->items | (int)G->QVR_VRBITS0_MAINHAND_PRIMARY_));
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_display_version ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_version (game::self ());
	QCPP_DONEG ();
}
void ad_display_playinfo ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_playinfo (game::self ());
	QCPP_DONEG ();
}
void ad_display_customkeys ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_customkeys (game::self ());
	QCPP_DONEG ();
}
void ad_CycleThroughHuds ()
{
	float* const qg = qcvm->globals;
	qc::ad_CycleThroughHuds (game::self ());
	QCPP_DONEG ();
}
void ad_impulse_playeronly ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_playeronly (game::self ());
}
void ad_impulse_devonlymode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_devonlymode (game::self ());
}
void ad_impulse_notvalid ()
{
	float* const qg = qcvm->globals;
	qc::ad_impulse_notvalid (game::self ());
	QCPP_DONEG ();
}
void ad_impulse_activecameras ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_activecameras (game::self ());
}
void ad_impulse_dmcoopmode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_dmcoopmode (game::self ());
}
void ad_impulse_cooponlymode ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_cooponlymode (game::self ());
}
void ad_impulse_skill03only ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_impulse_skill03only (game::self ());
}
void ad_ImpulseCommands ()
{
	float* const qg = qcvm->globals;
	qc::ad_ImpulseCommands ();
	QCPP_DONEG ();
}
void ad_update_worldspawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_update_worldspawn (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_sycn_worldspawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_sycn_worldspawn (game::self ());
	QCPP_DONEG ();
}
void ad_sync_serverflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_sync_serverflags ();
	QCPP_DONEG ();
}
void ad_update_configflag ()
{
	float* const qg = qcvm->globals;
	qc::ad_update_configflag (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_query_configflag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_query_configflag (F (OFS_PARM0));
}
void ad_query_temp1flag ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_query_temp1flag (F (OFS_PARM0));
}
void ad_showbits_configflag ()
{
	float* const qg = qcvm->globals;
	qc::ad_showbits_configflag (game::self ());
	QCPP_DONEG ();
}
void ad_sync_configflag ()
{
	float* const qg = qcvm->globals;
	qc::ad_sync_configflag ();
	QCPP_DONEG ();
}
void ad_display_configflag ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_configflag (game::self ());
	QCPP_DONEG ();
}
void ad_givesigil ()
{
	float* const qg = qcvm->globals;
	qc::ad_givesigil (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_givekey ()
{
	float* const qg = qcvm->globals;
	qc::ad_givekey (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_toggleautoaim ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleautoaim (game::self ());
	QCPP_DONEG ();
}
void ad_toggleprojsize ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleprojsize (game::self ());
	QCPP_DONEG ();
}
void ad_togglezaware ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglezaware (game::self ());
	QCPP_DONEG ();
}
void ad_togglepixels ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglepixels (game::self ());
	QCPP_DONEG ();
}
void ad_togglefootstep ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglefootstep (game::self ());
	QCPP_DONEG ();
}
void ad_toggleliquiddmg ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleliquiddmg (game::self ());
	QCPP_DONEG ();
}
void ad_toggleshotgunproj ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleshotgunproj (game::self ());
	QCPP_DONEG ();
}
void ad_toggleshotguncase ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleshotguncase (game::self ());
	QCPP_DONEG ();
}
void ad_togglenomwheelskip ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglenomwheelskip (game::self ());
	QCPP_DONEG ();
}
void ad_toggletrackmissile ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggletrackmissile (game::self ());
	QCPP_DONEG ();
}
void ad_togglecoopartifacts ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglecoopartifacts (game::self ());
	QCPP_DONEG ();
}
void ad_togglecoopweapons ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglecoopweapons (game::self ());
	QCPP_DONEG ();
}
void ad_togglecoopammoboxes ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglecoopammoboxes (game::self ());
	QCPP_DONEG ();
}
void ad_togglecoophealth ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglecoophealth (game::self ());
	QCPP_DONEG ();
}
void ad_togglecooppowerups ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglecooppowerups (game::self ());
	QCPP_DONEG ();
}
void ad_query_weathersystem ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_query_weathersystem ();
}
void ad_toggleweather ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleweather (game::self ());
	QCPP_DONEG ();
}
void ad_togglebodyremoval ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglebodyremoval (game::self ());
	QCPP_DONEG ();
}
void ad_togglenotargetblock ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglenotargetblock (game::self ());
	QCPP_DONEG ();
}
void ad_display_randomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_randomizer (game::self ());
	QCPP_DONEG ();
}
void ad_display_randflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_randflags (game::self ());
	QCPP_DONEG ();
}
void ad_display_randupgrade ()
{
	float* const qg = qcvm->globals;
	qc::ad_display_randupgrade (game::self ());
	QCPP_DONEG ();
}
void ad_reset_randomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_reset_randomizer (game::self ());
	QCPP_DONEG ();
}
void ad_togglehpmax ()
{
	float* const qg = qcvm->globals;
	qc::ad_togglehpmax (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_toggleupgradeaxe ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleupgradeaxe ();
	QCPP_DONEG ();
}
void ad_toggleupgradehook ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleupgradehook ();
	QCPP_DONEG ();
}
void ad_toggleupgradessg ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleupgradessg ();
	QCPP_DONEG ();
}
void ad_toggleupgradelg ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggleupgradelg ();
	QCPP_DONEG ();
}
void ad_toggledevhelpers ()
{
	float* const qg = qcvm->globals;
	qc::ad_toggledevhelpers (game::self ());
	QCPP_DONEG ();
}
void ad_CycleParticleDebug ()
{
	float* const qg = qcvm->globals;
	qc::ad_CycleParticleDebug (game::self ());
	QCPP_DONEG ();
}
void ad_CheatCommand ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheatCommand ();
	QCPP_DONEG ();
}
void ad_AirTankCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_AirTankCheat (game::self ());
	QCPP_DONEG ();
}
void ad_LavaShieldCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_LavaShieldCheat (game::self ());
	QCPP_DONEG ();
}
void ad_BlastBeltCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_BlastBeltCheat (game::self ());
	QCPP_DONEG ();
}
void ad_JumpBootsCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_JumpBootsCheat (game::self ());
	QCPP_DONEG ();
}
void ad_SharpshooterCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_SharpshooterCheat (game::self ());
	QCPP_DONEG ();
}
void ad_NailPiercerCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_NailPiercerCheat (game::self ());
	QCPP_DONEG ();
}
void ad_EnvSuitCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_EnvSuitCheat (game::self ());
	QCPP_DONEG ();
}
void ad_PentagramCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_PentagramCheat (game::self ());
	QCPP_DONEG ();
}
void ad_InvisibleCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_InvisibleCheat (game::self ());
	QCPP_DONEG ();
}
void ad_QuadDamageCheat ()
{
	float* const qg = qcvm->globals;
	qc::ad_QuadDamageCheat (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
