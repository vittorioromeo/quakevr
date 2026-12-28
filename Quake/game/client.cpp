// client.cpp -- the game code of QuakeC's client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
#include "vr/vr_host_status.h"
#include "vr/vr_levelexit.h" // (VR_LevelExitFade)
#include "vr/vr_tracy.h" // (QVR_TRACY_SCOPE: the game functions' zones)
#include "decls/vr_arena.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/dwell.h"
#include "decls/frikbot.h"
#include "decls/hip.h"
#include "decls/honey.h"
#include "decls/items.h"
#include "decls/player.h"
#include "decls/rogue.h"
#include "decls/vr.h"
#include "decls/vr_ad.h"
#include "decls/vr_carry.h"
#include "decls/vr_grapple.h"
#include "decls/vr_melee.h"
#include "decls/vr_mg.h"
#include "decls/vr_mg3.h"
#include "decls/vr_mg3_shub.h"
#include "decls/vr_reload.h"
#include "decls/vr_run.h"
#include "decls/vr_smallgibs.h"
#include "decls/vr_stealth.h"
#include "decls/vr_util.h"
#include "decls/vr_wpnholster.h"
#include "decls/weapons.h"
#include "gview/client.h"
#include "game_fields.h"
#include "game_ent.h"
#include "vr_achieve.h"
#include "vr_to.h"
#include "vr_radiuslist.h"
#include "vr_mpwpnhands.h"
#include "vr/vr_weapon_ids.h"

namespace
{
namespace g
{
constexpr int VR_OBIT_WEAPONS_ = 11806;
constexpr int VR_OBIT_MONSTERS_ = 11740;
constexpr int VR_OBIT_TRAPS_ = 11788;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int targetname = 91;
constexpr int nextthink = 46;
constexpr int frags = 49;
constexpr int flags = 76;
constexpr int air_finished = 493;
constexpr int super_damage_finished = 479;
constexpr int radsuit_finished = 480;
constexpr int lavasuit_finished = 705;
constexpr int invisible_finished = 478;
constexpr int invincible_finished = 477;
constexpr int invincible_time = 481;
constexpr int wetsuit_finished = 2739;
constexpr int empathy_finished = 2741;
constexpr int mainhand_melee_attack_finished = 621;
constexpr int offhand_melee_attack_finished = 624;
constexpr int velocity = 16;
constexpr int velocity_z = 18;
constexpr int pain_finished = 476;
constexpr int dmgtime = 2093;
constexpr int velocity_y = 17;
constexpr int invisible_time = 483;
constexpr int super_time = 485;
constexpr int rad_time = 487;
constexpr int lavasuit_time = 706;
constexpr int wetsuit_time = 2740;
constexpr int empathy_time = 2742;
constexpr int in_melee = 622;
constexpr int melee_hit_sound_played = 623;
constexpr int offhand_in_melee = 625;
constexpr int offhand_melee_hit_sound_played = 626;
} // namespace fld
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int info_intermission = 2307;
constexpr int SetChangeParms = 2308;
constexpr int OnSpawnServerBeforeLoad = 2309;
constexpr int OnSpawnServerAfterLoad = 2310;
constexpr int OnLoadGame = 2311;
constexpr int SetNewParms = 2312;
constexpr int DecodeLevelParms = 2313;
constexpr int FindIntermission = 2314;
constexpr int GotoNextMap = 2315;
constexpr int ExitIntermission = 2316;
constexpr int IntermissionThink = 2317;
constexpr int execute_changelevel = 2318;
constexpr int changelevel_touch = 2319;
constexpr int trigger_changelevel = 2320;
constexpr int respawn = 2321;
constexpr int ClientKill = 2322;
constexpr int VR_DMPlaceBlocked = 2323;
constexpr int VR_DMSpotBlocked = 2324;
constexpr int VR_DMSpotBeside = 2325;
constexpr int VR_BesideSpotTake = 2326;
constexpr int VR_DMBesideSpot = 2327;
constexpr int VR_DMSpotClear = 2328;
constexpr int VR_CoopSpotNext = 2329;
constexpr int VR_CoopSpotRound = 2330;
constexpr int VR_CoopSpawnPoint = 2331;
constexpr int SelectSpawnPoint = 2332;
constexpr int PutClientInServer = 2333;
constexpr int SpawnAllAmmoBoxWeapons = 2334;
constexpr int info_player_start = 2335;
constexpr int info_player_start2 = 2336;
constexpr int testplayerstart = 2337;
constexpr int info_player_deathmatch = 2338;
constexpr int info_player_coop = 2339;
constexpr int NextLevel = 2340;
constexpr int CheckRules = 2341;
constexpr int PlayerDeathThink = 2342;
constexpr int PlayerJump = 2343;
constexpr int VR_PlayerWaterSplash = 2344;
constexpr int WaterMove = 2345;
constexpr int WaterJumpTry = 2346;
constexpr int VR_WaterClimb_FreeHands = 2347;
constexpr int VR_WaterClimb_Climbed = 2348;
constexpr int VR_WaterJumpByHand = 2349;
constexpr int CheckWaterJump = 2350;
constexpr int doWetsuit = 2351;
constexpr int PlayerPreThink = 2352;
constexpr int VR_Powerup_Warn = 2353;
constexpr int VR_Powerup_Expire = 2354;
constexpr int VR_Powerup_Glow = 2355;
constexpr int CheckPowerups = 2356;
constexpr int PlayerPostThink = 2357;
constexpr int ClientConnect = 2358;
constexpr int ClientDisconnect = 2359;
constexpr int ClientObituary = 2360;
constexpr int DoMainHandMeleeImpl = 2361;
constexpr int DoMainHandMelee = 2362;
constexpr int DoOffHandMeleeImpl = 2363;
constexpr int DoOffHandMelee = 2364;
constexpr int DoXHandMeleeImpl = 2365;
constexpr int DoXHandMelee = 2366;
constexpr int VR_Melee_Deal = 2367;
constexpr int VR_Melee_DealAll = 2368;
constexpr int PlayerVRMeleeImpl = 2369;
constexpr int VR_Headbutt_Reaches = 2370;
constexpr int VR_Headbutt_Target = 2371;
constexpr int VR_Headbutt_TargetNow = 2372;
constexpr int VR_Headbutt_Hit = 2373;
constexpr int PlayerVRMeleeHeadbutt = 2374;
constexpr int PlayerVRMelee = 2375;
constexpr int PlaceItem = 803;
constexpr int SUB_Null = 879;
constexpr int player_pain = 2563;
constexpr int PlayerDie = 2573;
constexpr int player_touch = 2637;
constexpr int HIP_FireMjolnir = 2814;
constexpr int W_FireAxe = 2816;
constexpr int W_GunMelee = 2817;
constexpr int W_SwordMelee = 2818;
constexpr int W_ChainsawMelee = 2819;
constexpr int W_FistMelee = 2821;
constexpr int VR_EnemyGuns_Frame = 3551;
constexpr int W_CrowbarMelee = 3560;
constexpr int W_SuperAxeMelee = 3637;
constexpr int VR_Crackles_AfterLoad = 3907;
constexpr int Honey_UpdateSecrets = 8302;
constexpr int info_stuffcmd_do = 8349;
constexpr int VR_PoleMelee = 24510;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm a_wall {54592}; // "a wall"
constexpr game::StrImm after_destroying_the_power_generator_nl {
    56519}; // "After destroying the power generator,\nyou pass beyond th..."
constexpr game::StrImm after_the_last_echoes_of_armagon {56521}; // "After the last echoes of Armagon's\ndeath yell fade away,..."
constexpr game::StrImm after_what_seems_like_an_eternity {56527}; // "After what seems like an eternity,\nyou feel the presence..."
constexpr game::StrImm air_supply_in_biosuit_expiring_nl {56580}; // "Air supply in Biosuit expiring\n"
constexpr game::StrImm air_supply_in_wetsuit_is_running {56582}; // "Air supply in Wetsuit is running out\n"
constexpr game::StrImm antigrav_failing_nl {56587}; // "Antigrav failing...\n"
constexpr game::StrImm antigrav_lost_nl {56589}; // "Antigrav Lost.\n"
constexpr game::StrImm as_the_corpse_of_the_monstrous {56508}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm as_the_corpse_of_the_monstrous_2 {56509}; // "As the corpse of the monstrous entity\nChthon sinks back ..."
constexpr game::StrImm became_one_with_shub_niggurath_nl {56661}; // " became one with Shub-Niggurath\n"
constexpr game::StrImm becomes_bored_with_life_nl {56637}; // " becomes bored with life\n"
constexpr game::StrImm belt_fadeout_wav {56588}; // "belt/fadeout.wav"
constexpr game::StrImm belt_use_wav {56576}; // "belt/use.wav"
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm blew_up_nl {56668}; // " blew up\n"
constexpr game::StrImm boss2 {55734}; // "boss2"
constexpr game::StrImm burst_into_flames_nl {56682}; // " burst into flames\n"
constexpr game::StrImm can_t_exist_on_slime_alone {56680}; // " can't exist on slime alone\n"
constexpr game::StrImm changed_teams_nl {56635}; // " changed teams\n"
constexpr game::StrImm changelevel_trigger_doesn_t_have_map {56536}; // "changelevel trigger doesn't have map"
constexpr game::StrImm checks_his_glasses_nl {56640}; // " checks his glasses\n"
constexpr game::StrImm checks_if_his_weapon_is_loaded {56638}; // " checks if his weapon is loaded\n"
constexpr game::StrImm congratulations_you_are_victorious_nl {56528}; // "Congratulations!  You are victorious!\nThe minions of Qua..."
constexpr game::StrImm coop_spawn_every_start_taken_beside {56546}; // "coop spawn: every start taken; beside one at %s\n"
constexpr game::StrImm deep_within_the_bowels_of_the {56517}; // "Deep within the bowels of the\nResearch Facility, you dis..."
constexpr game::StrImm despite_the_awful_might_of_the {56515}; // "Despite the awful might of the Elder\nWorld, you have ach..."
constexpr game::StrImm did_the_rhumba_with {56647}; // " did the rhumba with "
constexpr game::StrImm died_nl {56685}; // " died\n"
constexpr game::StrImm discharges_into_the_water_nl {56633}; // " discharges into the water.\n"
constexpr game::StrImm disconnect_nl_menu_credits_nl {56506}; // "disconnect\nmenu_credits\n"
constexpr game::StrImm dm_spawn_every_start_taken_beside {56545}; // "dm spawn: every start taken; beside one at %s (%.0f units..."
constexpr game::StrImm doxhandmelee_invalid_hand {56688}; // "'DoXHandMelee': Invalid hand '"
constexpr game::StrImm doxhandmeleeimpl_invalid_hand {56686}; // "'DoXHandMeleeImpl': Invalid hand '"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e2m1 {56556}; // "e2m1"
constexpr game::StrImm e3m1 {56557}; // "e3m1"
constexpr game::StrImm e4m1 {56558}; // "e4m1"
constexpr game::StrImm empathy_shields_are_running_out_nl {56583}; // "Empathy Shields are running out\n"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm entered_the_game_nl {56592}; // " entered the game\n"
constexpr game::StrImm exited_the_level_nl {56531}; // " exited the level\n"
constexpr game::StrImm explo_box {55113}; // "explo_box"
constexpr game::StrImm falling {56575}; // "falling"
constexpr game::StrImm feels {56644}; // " feels "
constexpr game::StrImm fell_into_a_deep_and_dark {56673}; // " fell into a deep and dark crevasse"
constexpr game::StrImm fell_to_his_death_nl {56670}; // " fell to his death\n"
constexpr game::StrImm findintermission_no_spot {56505}; // "FindIntermission: no spot"
constexpr game::StrImm fisthit_wav {53746}; // "fisthit.wav"
constexpr game::StrImm frags_nl {56594}; // " frags\n"
constexpr game::StrImm fries_in_hephaestus_fury_nl {56667}; // " fries in Hephaestus' fury\n"
constexpr game::StrImm gets_a_frag_for_the_other {56641}; // " gets a frag for the other team\n"
constexpr game::StrImm got_too_friendly_with {56646}; // " got too friendly with "
constexpr game::StrImm gulped_a_load_of_slime_nl {56679}; // " gulped a load of slime\n"
constexpr game::StrImm headbutt_s_2f_m_s {56689}; // "headbutt %s, %.2f m/s"
constexpr game::StrImm hub {56534}; // "hub"
constexpr game::StrImm if_you_can_find_the_source {56526}; // "If you can find the source of the\nportal's power, you ca..."
constexpr game::StrImm info_intermission {56502}; // "info_intermission"
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm info_player_start2 {56550}; // "info_player_start2"
constexpr game::StrImm info_player_team1 {56547}; // "info_player_team1"
constexpr game::StrImm info_player_team2 {56548}; // "info_player_team2"
constexpr game::StrImm items_damage2_wav {54017}; // "items/damage2.wav"
constexpr game::StrImm items_inv2_wav {54012}; // "items/inv2.wav"
constexpr game::StrImm items_inv3_wav {54013}; // "items/inv3.wav"
constexpr game::StrImm items_protect2_wav {54004}; // "items/protect2.wav"
constexpr game::StrImm items_suit2_wav {54008}; // "items/suit2.wav"
constexpr game::StrImm knight_sword1_wav {54513}; // "knight/sword1.wav"
constexpr game::StrImm left_the_game_with {56593}; // " left the game with "
constexpr game::StrImm loses_another_friend_nl {56642}; // " loses another friend\n"
constexpr game::StrImm maps_e1m7_bsp {56507}; // "maps/e1m7.bsp"
constexpr game::StrImm maps_e2m6_bsp {56510}; // "maps/e2m6.bsp"
constexpr game::StrImm maps_e3m6_bsp {56512}; // "maps/e3m6.bsp"
constexpr game::StrImm maps_e4m7_bsp {56514}; // "maps/e4m7.bsp"
constexpr game::StrImm maps_hip1m1_bsp {56498}; // "maps/hip1m1.bsp"
constexpr game::StrImm maps_hip1m4_bsp {56516}; // "maps/hip1m4.bsp"
constexpr game::StrImm maps_hip2m1_bsp {56499}; // "maps/hip2m1.bsp"
constexpr game::StrImm maps_hip2m5_bsp {56518}; // "maps/hip2m5.bsp"
constexpr game::StrImm maps_hip3m1_bsp {56500}; // "maps/hip3m1.bsp"
constexpr game::StrImm maps_hipdm1_bsp {56574}; // "maps/hipdm1.bsp"
constexpr game::StrImm maps_hipend_bsp {56520}; // "maps/hipend.bsp"
constexpr game::StrImm maps_mgend_bsp {56535}; // "maps/mgend.bsp"
constexpr game::StrImm maps_r1m7_bsp {56522}; // "maps/r1m7.bsp"
constexpr game::StrImm maps_r2m1_bsp {56501}; // "maps/r2m1.bsp"
constexpr game::StrImm maps_start_bsp {53881}; // "maps/start.bsp"
constexpr game::StrImm mg3_qc_lavasuit_wearing_out {56581}; // "$mg3_qc_lavasuit_wearing_out"
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm misc_water1_wav {56559}; // "misc/water1.wav"
constexpr game::StrImm misc_water2_wav {56560}; // "misc/water2.wav"
constexpr game::StrImm misc_wetsuit_wav {56571}; // "misc/wetsuit.wav"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_lava_man {53859}; // "monster_lava_man"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_oldone {53858}; // "monster_oldone"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm mows_down_a_teammate_nl {56639}; // " mows down a teammate\n"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm nl {53510}; // "\n"
constexpr game::StrImm now_you_have_all_four_runes {56525}; // "Now, you have all four Runes. You sense\ntremendous invis..."
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_gasp1_wav {54521}; // "player/gasp1.wav"
constexpr game::StrImm player_gasp2_wav {54522}; // "player/gasp2.wav"
constexpr game::StrImm player_h2ojump_wav {56590}; // "player/h2ojump.wav"
constexpr game::StrImm player_inh2o_wav {56566}; // "player/inh2o.wav"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_land_wav {53912}; // "player/land.wav"
constexpr game::StrImm player_plyrjmp8_wav {56561}; // "player/plyrjmp8.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm player_tornoff2_wav {55763}; // "player/tornoff2.wav"
constexpr game::StrImm power_shield {56675}; // "power_shield"
constexpr game::StrImm progs_eyes_mdl {56552}; // "progs/eyes.mdl"
constexpr game::StrImm progs_player_mdl {55482}; // "progs/player.mdl"
constexpr game::StrImm protection_is_almost_burned_out_nl {56578}; // "Protection is almost burned out\n"
constexpr game::StrImm proximity_grenade {54665}; // "proximity_grenade"
constexpr game::StrImm qc_mg1_endtext_all_runes {56524}; // "$qc_mg1_endtext_all_runes"
constexpr game::StrImm quad_damage_is_wearing_off_nl {56579}; // "Quad Damage is wearing off\n"
constexpr game::StrImm quote {56687}; // "'"
constexpr game::StrImm restart_nl {56537}; // "restart\n"
constexpr game::StrImm ring_of_shadows_magic_is_fading {56577}; // "Ring of Shadows magic is fading\n"
constexpr game::StrImm rode_a_rocket_to_hell_nl {56659}; // " rode a rocket to hell\n"
constexpr game::StrImm s {56655}; // "'s "
constexpr game::StrImm s_bomb_nl {56648}; // "'s bomb\n"
constexpr game::StrImm s_discharge_nl {56652}; // "'s discharge\n"
constexpr game::StrImm s_grenade_nl {56651}; // "'s grenade\n"
constexpr game::StrImm s_pain_nl {56645}; // "'s pain\n"
constexpr game::StrImm s_rocket_nl {56625}; // "'s rocket\n"
constexpr game::StrImm s_telefrag_nl {56632}; // "'s telefrag\n"
constexpr game::StrImm satan_s_power_deflects {56631}; // "Satan's power deflects "
constexpr game::StrImm secret2 {55746}; // "secret2"
constexpr game::StrImm selectspawnpoint_deathmatch_no_info {56549}; // "SelectSpawnPoint: deathmatch, no info_player_deathmatch: ..."
constexpr game::StrImm shares {56643}; // " shares "
constexpr game::StrImm shield_fadeout_wav {56585}; // "shield/fadeout.wav"
constexpr game::StrImm shield_failing_nl {56584}; // "Shield failing...\n"
constexpr game::StrImm shield_lost_nl {56586}; // "Shield Lost.\n"
constexpr game::StrImm skill {51107}; // "skill"
constexpr game::StrImm sleeps_with_the_fishes_nl {56677}; // " sleeps with the fishes\n"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm sucks_it_down_nl {56678}; // " sucks it down\n"
constexpr game::StrImm suicides_nl {56539}; // " suicides\n"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm testplayerstart {56504}; // "testplayerstart"
constexpr game::StrImm the_charred_viscera_of_diabolic_horrors {
    56513}; // "The charred viscera of diabolic horrors\nbubble viscously..."
constexpr game::StrImm the_rune_of_black_magic_throbs {56511}; // "The Rune of Black Magic throbs evilly in\nyour hand and w..."
constexpr game::StrImm tried_to_change_teams_nl {56636}; // " tried to change teams\n"
constexpr game::StrImm tries_to_put_the_pin_back {56634}; // " tries to put the pin back in\n"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm trigger_deathpit {56672}; // "trigger_deathpit"
constexpr game::StrImm trigger_fogcontroller {56530}; // "trigger_fogcontroller"
constexpr game::StrImm turned_into_hot_slag_nl {56683}; // " turned into hot slag\n"
constexpr game::StrImm vengeance {53700}; // "Vengeance"
constexpr game::StrImm victory_the_overlord_s_mangled_nl {56523}; // "Victory! The Overlord's mangled\nremains are the evidence..."
constexpr game::StrImm visits_the_volcano_god_nl {56684}; // " visits the Volcano God\n"
constexpr game::StrImm vr_dm_beside {56543}; // "vr_dm_beside"
constexpr game::StrImm vrcalibration {56532}; // "vrcalibration"
constexpr game::StrImm vrstart {56533}; // "vrstart"
constexpr game::StrImm vrtutorial {54064}; // "vrtutorial"
constexpr game::StrImm warning_putclientinserver_no_info_player {56551}; // "WARNING: PutClientInServer: no info_player_start on level"
constexpr game::StrImm was_blown_up_by_a_demo {56657}; // " was blown up by a demo dog\n"
constexpr game::StrImm was_burned_to_a_crisp_nl {56666}; // " was burned to a crisp\n"
constexpr game::StrImm was_destroyed_by_an_ogre_nl {56660}; // " was destroyed by an Ogre\n"
constexpr game::StrImm was_exploded_by_a_vore_nl {56663}; // " was exploded by a Vore\n"
constexpr game::StrImm was_gibbed_by {56650}; // " was gibbed by "
constexpr game::StrImm was_killed_by {56654}; // " was killed by "
constexpr game::StrImm was_mauled_by_a_rottweiler_nl {56658}; // " was mauled by a Rottweiler\n"
constexpr game::StrImm was_purged_by_the_vengeance_sphere {56674}; // " was purged by the Vengeance Sphere\n"
constexpr game::StrImm was_radiated_by {56653}; // " was radiated by "
constexpr game::StrImm was_slimed_by_a_spawn_nl {56665}; // " was slimed by a Spawn\n"
constexpr game::StrImm was_slimed_nl {56664}; // " was slimed\n"
constexpr game::StrImm was_smashed_by {56676}; // " was smashed by "
constexpr game::StrImm was_squished_nl {56669}; // " was squished\n"
constexpr game::StrImm was_swatted_by_a_vore_nl {56662}; // " was swatted by a Vore\n"
constexpr game::StrImm was_telefragged_by {56629}; // " was telefragged by "
constexpr game::StrImm waterjump_out_of_the_water_at {56569}; // "waterjump: out of the water at %v\n"
constexpr game::StrImm you_have_suicided_too_much_already {56538}; // "You have suicided too much already.\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{


/*QUAKED info_intermission (1 0.5 0.5) (-16 -16 -16) (16 16 16)
This is the camera point for the intermission.
Use mangle instead of angle, so you can set pitch or roll as well as yaw.  'pitch roll yaw'
*/
// client.qc:18
void info_intermission (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_intermission);
	// Dawn of the Machine: a view only with so many runes (vr_mg3_defs.qc)
	qc::MG3_RuneRemoved (self);
}

// client.qc:32
void SetChangeParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetChangeParms);
	// (flat-screen play's dual reload under way: the holstered gun back in its hand first)
	qc::VR_FlatDual_LevelEnd ();
	qc::VR_FlatToolgun_PutAway (G->self); // (ammosync: the flat toolgun out: its kept weapon back in the hand, as the parms carry)
	// AD support: AD's level state (parm57..72), an exit's inventory reset (vr_ad_bridge.qc)
	if (qc::AD_SetChangeParms () != 0.0f)
	{
		return;
	}
	// (a blade held in a body: back in the hand, vr_embedhold.qc)
	qc::VR_Embed_LevelEnd (G->self);
	// (Dawn of the Machine's upgrades: kept even by the SetNewParms below, vr_mg3_defs.qc)
	qc::MG3_EncodeParms ();
	// (parm73: the bound weapons home first, so the holsters' parms below have them)
	qc::VR_MagHolster_EncodeParms (game::self ());
	if (E (G->self)->health <= 0.0f)
	{
		qc::SetNewParms ();
		// Save the current team of the player
		G->parm22 = E (G->self)->steam;
		return;
	}
	if (qc::MG1_Hub () != 0.0f)
	{
		qc::SetNewParms ();
		return;
	}
	// an unarmed hand grenade in a hand: its rocket goes on with you (vr_grenade.qc)
	qc::VR_HandGrenade_LevelEnd (game::self ());
	// a round in a hand back into the reserve (vr_reload.qc)
	qc::VR_Reload_LevelEnd ();
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_KEY1);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_KEY2);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_INVISIBILITY);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_INVULNERABILITY);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_SUIT);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_QUAD);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_WETSUIT);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_EMPATHY_SHIELDS);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_ANTIGRAV);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_SHIELD);
	qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_SUPERHEALTH);
	game::self ().set (&qfields::gravity, 1.0f);
	float carryHealthCap = qc::VR_MaxHealth (G->self);
	if (E (G->self)->health > carryHealthCap)
	{
		game::self ().set (&qfields::health, carryHealthCap);
	}
	if (E (G->self)->health < (carryHealthCap * 0.5f))
	{
		game::self ().set (&qfields::health, carryHealthCap * 0.5f);
	}
	G->teamplay = qbi::cvar_hget (G->cvarh_teamplay);
	if (G->teamplay >= qk::TEAM_CTF)
	{
		qc::SetNewParms ();
		G->parm22 = E (G->self)->steam;
		return;
	}
	G->parm1 = E (G->self)->items;
	G->parm2 = E (G->self)->health;
	G->parm3 = E (G->self)->armorvalue;
	if (E (G->self)->ammo_shells < 25.0f)
	{
		G->parm4 = 25.0f;
	}
	else
	{
		G->parm4 = E (G->self)->ammo_shells;
	}
	G->parm5 = E (G->self)->ammo_nails;
	G->parm6 = E (G->self)->ammo_rockets;
	G->parm7 = E (G->self)->ammo_cells;
	G->parm8 = E (G->self)->weapon;
	G->parm9 = E (G->self)->armortype * 100.0f;
	G->parm10 = E (G->self)->weapon2;
	G->parm11 = E (G->self)->holsterweapon0;
	G->parm12 = E (G->self)->holsterweapon1;
	G->parm13 = E (G->self)->holsterweapon2;
	G->parm14 = E (G->self)->holsterweapon3;
	G->parm15 = E (G->self)->holsterweapon4;
	G->parm16 = E (G->self)->holsterweapon5;
	G->parm17 = E (G->self)->hipnotic_items;
	G->parm18 = E (G->self)->rogue_items;
	G->parm19 = E (G->self)->ammo_lava_nails;
	G->parm20 = E (G->self)->ammo_multi_rockets;
	G->parm21 = E (G->self)->ammo_plasma;
	// Save team setting
	G->parm22 = E (G->self)->steam;
	G->parm23 = E (G->self)->weaponflags;
	G->parm24 = E (G->self)->weaponflags2;
	G->parm25 = E (G->self)->holsterweaponflags0;
	G->parm26 = E (G->self)->holsterweaponflags1;
	G->parm27 = E (G->self)->holsterweaponflags2;
	G->parm28 = E (G->self)->holsterweaponflags3;
	G->parm29 = E (G->self)->holsterweaponflags4;
	G->parm30 = E (G->self)->holsterweaponflags5;
	G->parm31 = E (E (G->self)->weaponinst)->wi_clip;
	G->parm32 = E (E (G->self)->weaponinst2)->wi_clip;
	G->parm33 = E (E (G->self)->holsterweaponinst0)->wi_clip;
	G->parm34 = E (E (G->self)->holsterweaponinst1)->wi_clip;
	G->parm35 = E (E (G->self)->holsterweaponinst2)->wi_clip;
	G->parm36 = E (E (G->self)->holsterweaponinst3)->wi_clip;
	G->parm37 = E (E (G->self)->holsterweaponinst4)->wi_clip;
	G->parm38 = E (E (G->self)->holsterweaponinst5)->wi_clip;
	G->parm41 = E (E (G->self)->weaponinst)->wi_uid;
	G->parm42 = E (E (G->self)->weaponinst2)->wi_uid;
	G->parm43 = E (E (G->self)->holsterweaponinst0)->wi_uid;
	G->parm44 = E (E (G->self)->holsterweaponinst1)->wi_uid;
	G->parm45 = E (E (G->self)->holsterweaponinst2)->wi_uid;
	G->parm46 = E (E (G->self)->holsterweaponinst3)->wi_uid;
	G->parm47 = E (E (G->self)->holsterweaponinst4)->wi_uid;
	G->parm48 = E (E (G->self)->holsterweaponinst5)->wi_uid;
	G->parm49 = G->qvr_weaponinst_next;
	// AD support: the carried weapons' upgrades (vr_ad_bridge.qc)
	G->parm64 = qc::AD_PackWeaponUpgrades (G->self);
	// Dwell support: the carried weapons' variants (dwell/dw_items.qc)
	G->parm76 = qc::DW_PackWeaponVariants (G->self);
	// the carried weapons' attachments (vr_attach.qc)
	G->parm77 = qc::VR_Attach_Pack (G->self);
	// (the blades still glowing: parm65..72)
	qc::WeaponInst_PackHot (G->self);
	// (bits 0..18: the engine's lamp; bit 19: a chainsaw's cord pulled)
	G->parm50 = E (G->self)->vr_flashlight_state;
	if (E (G->self)->vr_saw_cord_pulled != 0.0f)
	{
		G->parm50 = G->parm50 + qk::VR_PARM50_SAW_CORD_PULLED;
	}
	// (bullet time's meter, kept from level to level: vr_bullettime.cpp)
	G->parm74 = E (G->self)->vr_bullettime_spent;
	// (the armour plates shown: which ones, kept from level to level: vr_playerplates.qc)
	G->parm75 = E (G->self)->vr_pp_mask;
}

// client.qc:182
void OnSpawnServerBeforeLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnSpawnServerBeforeLoad);
	qc::VR_CVars_InitAllHandles ();
}

// client.qc:190
void OnSpawnServerAfterLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnSpawnServerAfterLoad);
	qc::VR_CVars_InitAllHandles ();
}

// client.qc:200
void OnLoadGame ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::OnLoadGame);
	qc::VR_CVars_InitAllHandles ();
	// (the map's boxes rolled before the save; an older save's flag was not kept)
	G->vr_ammobox_rolled_map = 1.0f;
	// (the skewered gibs' list: an older save had none)
	qc::VR_Skewer_ListRebuild ();
	// the armed monsters' row cache: the map's spawn filled it for another kind than the save's
	qc::VR_AM_AfterLoad ();
	// the torches' and fires' crackles started again (sounds are not saved)
	qc::SUB_DoLater (game::Fn (fnum::VR_Crackles_AfterLoad), 0.100000001f);
	// (TRIGGERED tips used before the save: shown again)
	qc::VR_Tips_Reapply ();
	// AD support: the loaded game's Evil skill choice, an older save's upgrades (vr_ad_player.qc)
	qc::AD_LoadedGame ();
	// AD support: an older save's eliminator's plasma guns the centurion's (vr_ad_enemyguns.qc)
	qc::VR_ADGun_LegacyWorld ();
	// weapon references that are no records made records again (embedbay: vr_weaponinst.qc)
	qc::WeaponInst_RepairAll ();
	int p = bi::find (G->world, fld::classname, qstr::player).ofs ();
	while (frame.turn () && p)
	{
		Ent (p).set (&qfields::vr_weapon_load_until,
		             G->time + qbi::max_ (0.0f, qbi::cvar_hget (G->cvarh_vr_weapon_load_grace)));
		Ent (p).set (&qfields::vr_weapon_load_main, qc::VRGetEntWeaponInst (Ent (p), qk::cVR_MainHand));
		Ent (p).set (&qfields::vr_weapon_load_off, qc::VRGetEntWeaponInst (Ent (p), qk::cVR_OffHand));
		qc::VR_ADGun_EnsureCarried (Ent (p));
		qc::VR_ADMelee_EnsureCarried (Ent (p));
		// the variants his weapons are his (an older save's: owned from them)
		qc::WeaponInst_OwnedSync (Ent (p), 0.0f);
		p = bi::find (Ent (p), fld::classname, qstr::player).ofs ();
	}
}

// client.qc:230
void SetNewParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::SetNewParms);
	float ternary;
	if (qc::VR_GameUtil_EnableHoneyExtensions () != 0.0f)
	{
		qc::SUB_DoLater (game::Fn (fnum::Honey_UpdateSecrets), 0.200000003f);
	}
	if (qc::VR_GameUtil_InTutorialMap () != 0.0f)
	{
		G->parm1 = 0.0f;
		// parm1 = IT_SHOTGUN | IT_AXE;
	}
	else
	{
		G->parm1 = 4097.0f;
	}
	G->parm2 = qc::VR_BaseHealth ();
	G->parm3 = 0.0f;
	// (the tutorial: no shells until its range)
	if (QCPP_SEQ (G->mapname, qstr::vrtutorial))
	{
		ternary = 0.0f;
	}
	else
	{
		ternary = 25.0f;
	}
	G->parm4 = ternary;
	G->parm5 = 0.0f;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	G->parm8 = WID_FIST;
	G->parm9 = 0.0f;
	G->parm10 = WID_FIST;
	G->parm11 = WID_FIST;
	G->parm12 = WID_FIST;
	if (qc::VR_GameUtil_InTutorialMap () != 0.0f)
	{
		G->parm13 = WID_FIST;
		G->parm14 = WID_FIST;
	}
	else
	{
		G->parm13 = WID_AXE;
		G->parm14 = WID_SHOTGUN;
	}
	G->parm15 = WID_FIST;
	G->parm16 = WID_FIST;
	G->parm17 = 0.0f;
	// (the grapple is Quake VR's own)
	if (G->deathmatch && (G->teamplay >= qk::TEAM_CTF))
	{
		G->parm18 = qk::ROGUE_IT_GRAPPLE;
	}
	else
	{
		G->parm18 = 0.0f;
	}
	G->parm19 = 0.0f;
	G->parm20 = 0.0f;
	G->parm21 = 0.0f;
	// CTF: reset current team selection
	G->parm22 = -1.0f;
	G->parm23 = 0.0f;
	G->parm24 = 0.0f;
	G->parm25 = 0.0f;
	G->parm26 = 0.0f;
	G->parm27 = 0.0f;
	G->parm28 = 0.0f;
	G->parm29 = 0.0f;
	G->parm30 = 0.0f;
	G->parm31 = 0.0f;
	G->parm32 = 0.0f;
	G->parm33 = 0.0f;
	G->parm34 = 0.0f;
	G->parm35 = 0.0f;
	G->parm36 = 0.0f;
	G->parm37 = 0.0f;
	G->parm38 = 0.0f;
	if (qc::VR_Reload_ManualFor (G->parm14) && !qc::VR_FlatReload_NewGameCycles (game::self ()))
	{
		F (OFS_PARM0) = qc::WeaponIdToBaseClipSize (G->parm14);
		F (OFS_PARM1) = G->parm4;
		QCPP_BUILTIN (179442, 2, 57); // min
		G->parm36 = F (OFS_RETURN);
		G->parm4 = G->parm4 - G->parm36;
	}
	// (new weapons: new ids)
	G->parm41 = 0.0f;
	G->parm42 = 0.0f;
	G->parm43 = 0.0f;
	G->parm44 = 0.0f;
	G->parm45 = 0.0f;
	G->parm46 = 0.0f;
	G->parm47 = 0.0f;
	G->parm48 = 0.0f;
	G->parm49 = G->qvr_weaponinst_next;
	// (AD support: no upgrades)
	G->parm64 = 0.0f;
	// (no attachments)
	G->parm77 = 0.0f;
	// (cold)
	G->parm65 = 0.0f;
	G->parm66 = 0.0f;
	G->parm67 = 0.0f;
	G->parm68 = 0.0f;
	G->parm69 = 0.0f;
	G->parm70 = 0.0f;
	G->parm71 = 0.0f;
	G->parm72 = 0.0f;
	G->parm50 = 0.0f;
	// (no magnetic holster bindings)
	G->parm73 = 0.0f;
	// (bullet time's meter full)
	G->parm74 = 0.0f;
	// (no armour plates)
	G->parm75 = 0.0f;
	// (Dwell support: no variants)
	G->parm76 = 0.0f;
	// the run's mutators: Starting Weapon, Melee Only's axe (vr_run.qc)
	qc::VR_Run_NewParms ();
}

// client.qc:351
void DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::DecodeLevelParms);
	if (qc::MGH_Active () && !E (G->self)->MGH_reviving)
	{
		qc::SetNewParms ();
	}
	if (qc::MG1_Hub () != 0.0f)
	{
		qc::SetNewParms ();
	}
	if (qc::VR_GameUtil_InTutorialMap () != 0.0f)
	{
		qc::SetNewParms ();
	}
	// AD support: AD's hub keeps the inventory (AD_DecodeLevelParms)
	if (!G->deathmatch && !qc::AD_Rules ())
	{
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
		{
			// take away all stuff on starting new episode
			qc::SetNewParms ();
		}
		// (AD support, as above)
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp) && !qc::AD_Rules ())
	{
		// take away all stuff on starting new episode
		qc::SetNewParms ();
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip1m1_bsp))
	{
		// take away all stuff on starting new episode
		qc::SetNewParms ();
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip2m1_bsp))
	{
		// take away all stuff on starting new episode
		qc::SetNewParms ();
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip3m1_bsp))
	{
		// take away all stuff on starting new episode
		qc::SetNewParms ();
	}
	if (QCPP_SEQ (E (G->world)->model, qstr::maps_r2m1_bsp) && (!G->deathmatch))
	{
		// PGM - 01/29 change to have level 8 reset all your stuff.
		qc::SetNewParms ();
	}
	G->parm17 = qc::VR_Pack_KeepBit (G->parm17, qk::HIP_IT_WETSUIT, qk::IID_WETSUIT);
	G->parm17 = qc::VR_Pack_KeepBit (G->parm17, qk::HIP_IT_EMPATHY_SHIELDS, qk::IID_EMPATHY_SHIELDS);
	G->parm17 = qc::VR_Pack_KeepBit (G->parm17, qk::HIP_IT_HORN_OF_CONJURING, qk::IID_HORN_OF_CONJURING);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_LAVA_NAILGUN, qk::IID_LAVA_NAILGUN);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_LAVA_SUPER_NAILGUN, qk::IID_LAVA_SUPER_NAILGUN);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_LAVA_NAILS, qk::IID_LAVA_NAILS);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_MULTI_ROCKET, qk::IID_MULTI_ROCKET);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_PLASMA_GUN, qk::IID_PLASMA_GUN);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_PLASMA_AMMO, qk::IID_PLASMA_AMMO);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_SHIELD, qk::IID_SHIELD);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_ANTIGRAV, qk::IID_ANTIGRAV);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_EARTHQUAKE, qk::IID_EARTHQUAKE);
	G->parm18 = qc::VR_Pack_KeepBit (G->parm18, qk::ROGUE_IT_V_SPHERE, qk::IID_V_SPHERE);
	if (!QI (qc::VR_Pack_AmmoAvailable (qk::AID_LAVA_NAILS)))
	{
		G->parm19 = 0.0f;
	}
	if (!QI (qc::VR_Pack_AmmoAvailable (qk::AID_PLASMA)))
	{
		G->parm21 = 0.0f;
	}
	// if(!VR_Pack_WeaponAvailable(parm8)) { parm8 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm8)))
	{
		G->parm8 = 0.0f;
	}
	G->parm23 = qc::VR_Pack_WeaponFlags (G->parm8, G->parm23);
	// if(!VR_Pack_WeaponAvailable(parm10)) { parm10 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm10)))
	{
		G->parm10 = 0.0f;
	}
	G->parm24 = qc::VR_Pack_WeaponFlags (G->parm10, G->parm24);
	// if(!VR_Pack_WeaponAvailable(parm11)) { parm11 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm11)))
	{
		G->parm11 = 0.0f;
	}
	G->parm25 = qc::VR_Pack_WeaponFlags (G->parm11, G->parm25);
	// if(!VR_Pack_WeaponAvailable(parm12)) { parm12 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm12)))
	{
		G->parm12 = 0.0f;
	}
	G->parm26 = qc::VR_Pack_WeaponFlags (G->parm12, G->parm26);
	// if(!VR_Pack_WeaponAvailable(parm13)) { parm13 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm13)))
	{
		G->parm13 = 0.0f;
	}
	G->parm27 = qc::VR_Pack_WeaponFlags (G->parm13, G->parm27);
	// if(!VR_Pack_WeaponAvailable(parm14)) { parm14 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm14)))
	{
		G->parm14 = 0.0f;
	}
	G->parm28 = qc::VR_Pack_WeaponFlags (G->parm14, G->parm28);
	// if(!VR_Pack_WeaponAvailable(parm15)) { parm15 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm15)))
	{
		G->parm15 = 0.0f;
	}
	G->parm29 = qc::VR_Pack_WeaponFlags (G->parm15, G->parm29);
	// if(!VR_Pack_WeaponAvailable(parm16)) { parm16 = WID_FIST; }
	if (!QI (qc::VR_Pack_WeaponAvailable (G->parm16)))
	{
		G->parm16 = 0.0f;
	}
	G->parm30 = qc::VR_Pack_WeaponFlags (G->parm16, G->parm30);
	qc::MG3_BloodyNightmareLevel ();
	qc::MG3_BloodyNightmareStrip ();
	// QVR: the trailer scene starts empty-handed (vr_trailer.qc)
	qc::VR_Trailer_StripParms ();
	// AD support: AD's worldspawn inventory keys and map variables in an AD map (vr_ad_bridge.qc)
	qc::AD_DecodeLevelParms ();
	game::self ().set (&qfields::items, G->parm1);
	game::self ().set (&qfields::health, G->parm2);
	game::self ().set (&qfields::armorvalue, G->parm3);
	game::self ().set (&qfields::ammo_shells, G->parm4);
	game::self ().set (&qfields::ammo_nails, G->parm5);
	game::self ().set (&qfields::ammo_rockets, G->parm6);
	game::self ().set (&qfields::ammo_cells, G->parm7);
	game::self ().set (&qfields::weapon, G->parm8);
	game::self ().set (&qfields::armortype, G->parm9 * 0.00999999978f);
	game::self ().set (&qfields::weapon2, G->parm10);
	game::self ().set (&qfields::holsterweapon0, G->parm11);
	game::self ().set (&qfields::holsterweapon1, G->parm12);
	game::self ().set (&qfields::holsterweapon2, G->parm13);
	game::self ().set (&qfields::holsterweapon3, G->parm14);
	game::self ().set (&qfields::holsterweapon4, G->parm15);
	game::self ().set (&qfields::holsterweapon5, G->parm16);
	int t90 = qc::WeaponIdToModel (E (G->self)->holsterweapon0, G->parm25).id ();
	game::self ().set (&qfields::holsterweaponmodel0, game::Str (t90));
	int t91 = qc::WeaponIdToModel (E (G->self)->holsterweapon1, G->parm26).id ();
	game::self ().set (&qfields::holsterweaponmodel1, game::Str (t91));
	int t92 = qc::WeaponIdToModel (E (G->self)->holsterweapon2, G->parm27).id ();
	game::self ().set (&qfields::holsterweaponmodel2, game::Str (t92));
	int t93 = qc::WeaponIdToModel (E (G->self)->holsterweapon3, G->parm28).id ();
	game::self ().set (&qfields::holsterweaponmodel3, game::Str (t93));
	int t94 = qc::WeaponIdToModel (E (G->self)->holsterweapon4, G->parm29).id ();
	game::self ().set (&qfields::holsterweaponmodel4, game::Str (t94));
	int t95 = qc::WeaponIdToModel (E (G->self)->holsterweapon5, G->parm30).id ();
	game::self ().set (&qfields::holsterweaponmodel5, game::Str (t95));
	G->qvr_weaponinst_next = qbi::max_ (G->qvr_weaponinst_next, G->parm49);
	game::self ().set (&qfields::vr_saw_cord_pulled, G->parm50 >= qk::VR_PARM50_SAW_CORD_PULLED);
	game::self ().set (&qfields::vr_flashlight_state,
	                   G->parm50 - (E (G->self)->vr_saw_cord_pulled != 0.0f ? qk::VR_PARM50_SAW_CORD_PULLED : 0.0f));
	game::self ().set (&qfields::vr_bullettime_spent, G->parm74);
	game::self ().set (&qfields::vr_pp_mask, G->parm75);
	// (parm51..56: Dawn of the Machine's upgrades and bloody weapons, vr_mg3_defs.qc)
	qc::MG3_DecodeParms ();
	// (with them: upstream sets it here)
	float t96 = qc::VR_MaxHealth (G->self);
	game::self ().set (&qfields::max_health, t96);
	if (qc::MG3_Campaign () && (E (G->self)->health > E (G->self)->max_health))
	{
		game::self ().set (&qfields::health, E (G->self)->max_health);
	}
	int t97 = qc::WeaponInst_Carried (E (G->self)->weapon, G->parm31, G->parm41).ofs ();
	game::self ().set (&qfields::weaponinst, Ent (t97));
	int t98 = qc::WeaponInst_Carried (E (G->self)->weapon2, G->parm32, G->parm42).ofs ();
	game::self ().set (&qfields::weaponinst2, Ent (t98));
	int t99 = qc::WeaponInst_Carried (E (G->self)->holsterweapon0, G->parm33, G->parm43).ofs ();
	game::self ().set (&qfields::holsterweaponinst0, Ent (t99));
	int t100 = qc::WeaponInst_Carried (E (G->self)->holsterweapon1, G->parm34, G->parm44).ofs ();
	game::self ().set (&qfields::holsterweaponinst1, Ent (t100));
	int t101 = qc::WeaponInst_Carried (E (G->self)->holsterweapon2, G->parm35, G->parm45).ofs ();
	game::self ().set (&qfields::holsterweaponinst2, Ent (t101));
	int t102 = qc::WeaponInst_Carried (E (G->self)->holsterweapon3, G->parm36, G->parm46).ofs ();
	game::self ().set (&qfields::holsterweaponinst3, Ent (t102));
	int t103 = qc::WeaponInst_Carried (E (G->self)->holsterweapon4, G->parm37, G->parm47).ofs ();
	game::self ().set (&qfields::holsterweaponinst4, Ent (t103));
	int t104 = qc::WeaponInst_Carried (E (G->self)->holsterweapon5, G->parm38, G->parm48).ofs ();
	game::self ().set (&qfields::holsterweaponinst5, Ent (t104));
	// AD support: their upgrades (vr_ad_bridge.qc)
	qc::AD_UnpackWeaponUpgrades (G->self, G->parm64);
	// Dwell support: their variants (dwell/dw_items.qc)
	qc::DW_UnpackWeaponVariants (G->self, G->parm76);
	// their attachments (vr_attach.qc)
	qc::VR_Attach_Unpack (G->self, G->parm77);
	qc::WeaponInst_UnpackHot (G->self);
	// (parm73: the bindings, to the carried weapons' records)
	qc::VR_MagHolster_DecodeParms (game::self ());
	// AD support: AD soldiers' guns carried here precached (vr_ad_enemyguns.qc)
	qc::VR_ADGun_EnsureCarried (G->self);
	game::self ().set (&qfields::hipnotic_items, G->parm17);
	game::self ().set (&qfields::rogue_items, G->parm18);
	game::self ().set (&qfields::ammo_lava_nails, G->parm19);
	game::self ().set (&qfields::ammo_multi_rockets, G->parm20);
	game::self ().set (&qfields::ammo_plasma, G->parm21);
	if (qc::TeamColorIsLegal (G->parm22) != 0.0f)
	{
		game::self ().set (&qfields::steam, G->parm22);
		qc::TeamSetSkin (game::self ());
	}
	// float handOnly = QVR_WPNFLAG_FOREGRIP_CARRIED | QVR_WPNFLAG_SAW_STATE;
	float handOnly = 14.0f;
	float t105 = qc::VR_Grapple_StripTagOf (E (G->self)->weapon, G->parm23 - (float)((int)G->parm23 & (int)handOnly));
	game::self ().set (&qfields::weaponflags, t105);
	float t106 = qc::VR_Grapple_StripTagOf (E (G->self)->weapon2, G->parm24 - (float)((int)G->parm24 & (int)handOnly));
	game::self ().set (&qfields::weaponflags2, t106);
	float t107 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon0, G->parm25);
	game::self ().set (&qfields::holsterweaponflags0, t107);
	float t108 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon1, G->parm26);
	game::self ().set (&qfields::holsterweaponflags1, t108);
	float t109 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon2, G->parm27);
	game::self ().set (&qfields::holsterweaponflags2, t109);
	float t110 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon3, G->parm28);
	game::self ().set (&qfields::holsterweaponflags3, t110);
	float t111 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon4, G->parm29);
	game::self ().set (&qfields::holsterweaponflags4, t111);
	float t112 = qc::VR_Grapple_StripTagOf (E (G->self)->holsterweapon5, G->parm30);
	game::self ().set (&qfields::holsterweaponflags5, t112);
	// AD support: AD melee weapons carried here precached (vr_ad_melee.qc)
	qc::VR_ADMelee_EnsureCarried (G->self);
}

// client.qc:516
Ent FindIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::FindIntermission);
	int spot = bi::find (G->world, fld::classname, qstr::info_intermission).ofs ();
	if (spot)
	{
		float cyc = qbi::random () * 4.0f;
		while (frame.turn () && (cyc > 1.0f))
		{
			spot = bi::find (Ent (spot), fld::classname, qstr::info_intermission).ofs ();
			if (!spot)
			{
				spot = bi::find (Ent (spot), fld::classname, qstr::info_intermission).ofs ();
			}
			cyc = cyc - 1.0f;
		}
		return Ent (spot);
	}
	spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	if (spot)
	{
		return Ent (spot);
	}
	spot = bi::find (G->world, fld::classname, qstr::testplayerstart).ofs ();
	if (spot)
	{
		return Ent (spot);
	}
	bi::objerror (qstr::findintermission_no_spot);
	return G->world;
}

// client.qc:553
void GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::GotoNextMap);
	int ternary;
	// if samelevel is set, stay on same level
	if (qbi::cvar_hget (G->cvarh_samelevel) != 0.0f)
	{
		bi::changelevel (G->mapname);
		return;
	}
	if (qc::MGH_Active () != 0.0f)
	{
		float t0 = qc::MGH_NextArena ().bits ();
		ternary = QI (t0);
	}
	else
	{
		ternary = G->nextmap.id ();
	}
	bi::changelevel (Str (ternary));
}

// client.qc:566
void ExitIntermission ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ExitIntermission);
	if (qc::MGH_Active () != 0.0f)
	{
		qc::GotoNextMap ();
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		qc::GotoNextMap ();
		return;
	}
	G->intermission_exittime = G->time + 1.0f;
	G->intermission_running = G->intermission_running + 1.0f;
	if (G->intermission_running == 2.0f)
	{
		if (qc::MG_WorldCampaign () &&
		    ((bi::strlen (G->MG_intermissiontext) > 0.0f) || (bi::strlen (E (G->world)->endtext) > 0.0f)))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			int ternary = bi::strlen (G->MG_intermissiontext) > 0.0f ? G->MG_intermissiontext.id ()
			                                                         : E (G->world)->endtext.id ();
			qc::WriteString (to::everyone (), Str (ternary));
			G->MG_intermissiontext = qstr::empty;
			return;
		}
		if (qc::MG_WorldCampaign () && QCPP_SEQ (G->nextmap, qstr::start) && (!G->coop))
		{
			bi::localcmd (qstr::disconnect_nl_menu_credits_nl);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e1m7_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			if (!QI (qbi::cvar_hget (G->cvarh_registered)))
			{
				qc::WriteByte (to::everyone (), qk::SVC_FINALE);
				// WriteString(MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now tha
				qc::WriteString (to::everyone (), qstr::as_the_corpse_of_the_monstrous);
				return;
			}
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "As the corpse of the monstrous entity\nChthon sinks back into the lava whence\nit rose, you grip the Rune of Earth\nMagic tightly. Now tha
			qc::WriteString (to::everyone (), qstr::as_the_corpse_of_the_monstrous_2);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e2m6_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "The Rune of Black Magic throbs evilly in\nyour hand and whispers dark thoughts\ninto your brain. You learn the inmost\nlore of the Hell-Mo
			qc::WriteString (to::everyone (), qstr::the_rune_of_black_magic_throbs);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e3m6_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "The charred viscera of diabolic horrors\nbubble viscously as you seize the Rune\nof Hell Magic. Its heat scorches your\nhand, and its terr
			qc::WriteString (to::everyone (), qstr::the_charred_viscera_of_diabolic_horrors);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_e4m7_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "Despite the awful might of the Elder\nWorld, you have achieved the Rune of\nElder Magic, capstone of all types of\narcane wisdom. Beyond g
			qc::WriteString (to::everyone (), qstr::despite_the_awful_might_of_the);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip1m4_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 6.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "Deep within the bowels of the\nResearch Facility, you discover the\npassage that the followers of Quake\nhave used to enter our world.\nTh
			qc::WriteString (to::everyone (), qstr::deep_within_the_bowels_of_the);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip2m5_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 6.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "After destroying the power generator,\nyou pass beyond the gate of Mortum's\nKeep.  A wave of nausea suddenly flows\nover you and you find
			qc::WriteString (to::everyone (), qstr::after_destroying_the_power_generator_nl);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hipend_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
			qc::WriteByte (to::everyone (), 2.0f);
			qc::WriteByte (to::everyone (), 3.0f);
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "After the last echoes of Armagon's\ndeath yell fade away, you breathe a\nheavy sigh of relief.  With the loss\nof his magic, Armagon's for
			qc::WriteString (to::everyone (), qstr::after_the_last_echoes_of_armagon);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_r1m7_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "Victory! The Overlord's mangled\nremains are the evidence.  His evil\nWrath army?  Cast out to wander\naimlessly throughout time.\n\nAs th
			qc::WriteString (to::everyone (), qstr::victory_the_overlord_s_mangled_nl);
			return;
		}
		qc::GotoNextMap ();
	}
	if (G->intermission_running == 3.0f)
	{
		float t0 = qc::MG_WorldCampaign () && QCPP_SEQ (G->nextmap, qstr::start);
		float t1 = !G->coop;
		if (t0 && t1)
		{
			bi::localcmd (qstr::disconnect_nl_menu_credits_nl);
			return;
		}
		if (!QI (qbi::cvar_hget (G->cvarh_registered)))
		{
			qc::WriteByte (to::everyone (), qk::SVC_SELLSCREEN);
			return;
		}
		t0 = !qc::MG3_Campaign ();
		if (QI (t0))
		{
			float ternary_77500 = qc::MG1_Campaign () != 0.0f ? 31.0f : 15.0f;
			t1 = (float)((int)G->serverflags & (int)ternary_77500);
			t1 = t1 == (qc::MG1_Campaign () != 0.0f ? 31.0f : 15.0f);
		}
		if (t0 && t1)
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, MG1_Campaign() ? "$qc_mg1_endtext_all_runes" : "Now, you have all four Runes. You sense\ntremendous invisible forces moving to\nunseal anci
			int ternary_77502 = qc::MG1_Campaign () != 0.0f ? qstr::qc_mg1_endtext_all_runes.id ()
			                                                : qstr::now_you_have_all_four_runes.id ();
			qc::WriteString (to::everyone (), Str (ternary_77502));
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip1m4_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "If you can find the source of the\nportal's power, you can shut it\ndown--possibly forever!  With only a\nmoment's consideration for your
			qc::WriteString (to::everyone (), qstr::if_you_can_find_the_source);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hip2m5_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "After what seems like an eternity,\nyou feel the presence of a diabolical\nintelligence.  You are held helpless\nfor a moment as your mind
			qc::WriteString (to::everyone (), qstr::after_what_seems_like_an_eternity);
			return;
		}
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_hipend_bsp))
		{
			qc::WriteByte (to::everyone (), qk::SVC_FINALE);
			// WriteString(MSG_ALL, "Congratulations!  You are victorious!\nThe minions of Quake have once again\nfallen before your mighty hand.\nIs this the last you will se
			qc::WriteString (to::everyone (), qstr::congratulations_you_are_victorious_nl);
			achieve::finale ("hipend", "ACH_COMPLETE_HIPEND", "ACH_COMPLETE_HIPEND_NIGHTMARE");
			// never allow exit
			G->intermission_exittime = G->time + 10000000.0f;
			return;
		}
	}
	qc::GotoNextMap ();
}

// client.qc:730
void IntermissionThink (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::IntermissionThink);
	if (G->time < G->intermission_exittime)
	{
		return;
	}
	if ((!self->button0 && !self->button1) && !self->button2)
	{
		return;
	}
	qc::ExitIntermission ();
}

// client.qc:743
void execute_changelevel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::execute_changelevel);
	G->foundHoneyFogSettings = 0.0f;
	// entity fogsettings = NULLENT;
	int fogsettings = G->world.ofs ();
	G->intermission_running = 1.0f;
	if (G->deathmatch != 0.0f)
	{
		G->intermission_exittime = G->time + 5.0f;
	}
	else
	{
		G->intermission_exittime = G->time + 2.0f;
	}
	qc::WriteByte (to::everyone (), qk::SVC_CDTRACK);
	qc::WriteByte (to::everyone (), 3.0f);
	qc::WriteByte (to::everyone (), 3.0f);
	int pos = qc::FindIntermission ().ofs ();
	if (QI (QCPP_SNE (E (pos)->target, qstr::empty)))
	{
		fogsettings = bi::find (G->world, fld::targetname, E (pos)->target).ofs ();
		if (QCPP_SEQ (E (fogsettings)->classname, qstr::trigger_fogcontroller))
		{
			G->foundHoneyFogSettings = 1.0f;
			fogsettings = E (fogsettings)->owner.ofs ();
		}
	}
	G->other = Ent (bi::find (G->world, fld::classname, qstr::player).ofs ());
	while (frame.turn () && (G->other != G->world))
	{
		G->other.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f));
		glm::vec3 v0 = E (pos)->mangle;
		G->other.set (&qfields::v_angle, v0);
		G->other.set (&qfields::angles, v0);
		// turn this way immediately
		G->other.set (&qfields::fixangle, 1.0f);
		QSETF (G->other, fld::nextthink, 180330, G->time + 0.5f);
		G->other.set (&qfields::takedamage, qk::DAMAGE_NO);
		G->other.set (&qfields::solid, qk::SOLID_NOT);
		G->other.set (&qfields::movetype, qk::MOVETYPE_NONE);
		G->other.set (&qfields::modelindex, 0.0f);
		bi::setorigin (G->other, E (pos)->origin);
		if (qc::MG_WorldCampaign () != 0.0f)
		{
			qc::VR_Fog_PushFrom (G->other, Ent (pos), 0.0f);
		}
		// if(fogsettings != NULLENT && fogsettings.classname == "trigger_fogcontroller") {
		if ((fogsettings != G->world.ofs ()) && QCPP_SEQ (E (fogsettings)->classname, qstr::trigger_fogcontroller))
		{
			qc::fog_setOverrideConditional (self, G->other, E (fogsettings)->view_ofs, E (fogsettings)->ideal_yaw, 1.0f);
		}
		G->other = Ent (bi::find (G->other, fld::classname, qstr::player).ofs ());
	}
	qc::WriteByte (to::everyone (), qk::SVC_INTERMISSION);
	achieve::levelEnd ();
}

// client.qc:799
void changelevel_touch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::changelevel_touch);
	float t1 = F (77501); // (read before written on a path: the VM's slot)
	if (QI (QCPP_SNE (E (G->other)->classname, qstr::player)))
	{
		return;
	}
	// AD support: AD's exits off until triggered, its on-exit rules (vr_ad_bridge.qc)
	if (!QI (qc::AD_ChangelevelTouch (game::self ())))
	{
		return;
	}
	// the hub's teleporter: the Run Setup screen first (vr_run.qc)
	if (qc::VR_Run_HubAsks (G->self) != 0.0f)
	{
		return;
	}
	float noexit = qbi::cvar_hget (G->cvarh_noexit);
	int t0 = QI (noexit == 1.0f);
	if (!t0)
	{
		float t2 = QCPP_SNE (G->mapname, qstr::start);
		t1 = (noexit == 2.0f) && t2;
	}
	if (QF (t0) || t1)
	{
		qc::T_Damage (G->other, G->self, G->self, 50000.0f);
		return;
	}
	if (G->coop || G->deathmatch)
	{
		bi::bprint (E (G->other)->netname);
		bi::bprint (qstr::exited_the_level_nl);
	}
	G->nextmap = E (G->self)->map;
	if (QCPP_SEQ (G->mapname, qstr::vrcalibration) && QCPP_SEQ (G->nextmap, qstr::vrstart) && (!G->deathmatch) &&
	    !G->coop && !qbi::cvar_hget (G->cvarh_vr_tutorial_started))
	{
		G->nextmap = qstr::vrtutorial;
		bi::cvar_set (qstr::skill, qstr::n0);
	}
	if (qc::MG3_Campaign () && QCPP_SEQ (G->mapname, qstr::hub) && QCPP_SEQ (G->nextmap, qstr::secret2) &&
	    (float)((int)G->serverflags & (int)qk::MG3_SF_BN_NEWGAME) &&
	    (float)((int)G->serverflags & (int)qk::MG3_SF_BN_ACTIVE))
	{
		G->nextmap = qstr::boss2;
	}
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		G->MG_intermissiontext = E (G->self)->endtext;
	}
	if (qc::MG1_Campaign () && QCPP_SEQ (E (G->world)->model, qstr::maps_mgend_bsp))
	{
		G->serverflags = 0.0f;
	}
	qc::SUB_UseTargets ();
	t0 = QI ((float)((int)E (G->self)->spawnflags & (int)1.0f));
	t1 = G->deathmatch == 0.0f;
	if (QF (t0) && t1 && (!qc::MG_WorldCampaign () || bi::strlen (E (G->self)->endtext) == 0.0f))
	{
		qc::GotoNextMap ();
		return;
	}
	game::self ().set (&qfields::touch, game::Fn (fnum::SUB_Null));
	game::self ().set (&qfields::think, game::Fn (fnum::execute_changelevel));
	game::self ().set (&qfields::nextthink, G->time + 0.100000001f + VR_LevelExitFade ()); // (the view covered first)
}

/*QUAKED trigger_changelevel (0.5 0.5 0.5) ? NO_INTERMISSION
When the player touches this, he gets sent to the map listed in the "map" variable.  Unless the NO_INTERMISSION flag is set, the view will go to the info_intermission spot and display stats.
*/
// client.qc:862
void trigger_changelevel (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::trigger_changelevel);
	// AD support: AD's exit keys in an AD map (vr_ad_bridge.qc)
	qc::AD_ChangelevelSpawn (self);
	if (QCPP_SNOT (self->map))
	{
		bi::objerror (qstr::changelevel_trigger_doesn_t_have_map);
	}
	qc::InitTrigger (self);
	self.set (&qfields::touch, game::Fn (fnum::changelevel_touch));
}

// client.qc:891
void respawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::respawn);
	// (a co-op arena: down until the wave is cleared -- vr_arena_coop.cpp)
	if (qc::VR_ARENA_StaysDown (game::self ()) != 0.0f)
	{
		return;
	}
	if (qc::VR_Checkpoint_Respawn () != 0.0f)
	{
		return;
	}
	if (qc::VR_Run_Respawn () != 0.0f)
	{
		return;
	}
	if (G->coop != 0.0f)
	{
		// HONEY; VR: his ragdoll body is there already
		if (QCPP_ENOT (E (G->self)->enemy) && !qc::VR_DeathDoll_Has (G->self) &&
		    E (G->self)->vr_fallen == 0.0f) // (a co-op arena's fallen one flies a camera: their body lies there already)
		{
			qc::CopyToBodyQue (G->self);
		}
		qc::setspawnparms (G->self);
		qc::PutClientInServer ();
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		// HONEY; VR: his ragdoll body is there already
		if (QCPP_ENOT (E (G->self)->enemy) && !qc::VR_DeathDoll_Has (G->self))
		{
			qc::CopyToBodyQue (G->self);
		}
		qc::SetNewParms ();
		qc::PutClientInServer ();
		qc::TeamSetSkin (game::self ());
		return;
	}
	if (G->vr_restart_queued != 0.0f)
	{
		return;
	}
	G->vr_restart_queued = 1.0f;
	bi::localcmd (qstr::restart_nl);
}

// client.qc:954
void ClientKill ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientKill);
	if (qc::MGH_Active () != 0.0f)
	{
		game::self ().set (&qfields::health, 0.0f);
		qc::PlayerDie ();
		return;
	}
	// not allowed during intermission
	if (G->intermission_running && (G->intermission_running != 0.0f) && (G->coop || G->deathmatch))
	{
		return;
	}
	// QVR: a flat-screen dual reload under way dropped (set_suicide_frame never calls PlayerDie)
	qc::VR_FlatDual_Die ();
	if (E (G->self)->suicide_count > 3.0f)
	{
		qc::sprint (G->self, qstr::you_have_suicided_too_much_already);
		return;
	}
	qc::TeamDropFlagOfPlayer (G->self);
	game::self ().set (&qfields::suicide_count, E (G->self)->suicide_count + 1.0f);
	if (G->tag_token_owner == G->self)
	{
		game::self ().set (&qfields::health, 0.0f);
		game::self ().set (&qfields::solid, qk::SOLID_NOT);
		qc::tag_token_drop ();
	}
	if (qc::VR_ItemUtil_EntHasItem (G->self, qk::IID_V_SPHERE) != 0.0f)
	{
		int vSphere = bi::find (G->world, fld::classname, qstr::vengeance).ofs ();
		while (frame.turn () && vSphere)
		{
			if (E (vSphere)->owner == G->self)
			{
				bi::remove (Ent (vSphere));
			}
			vSphere = bi::find (Ent (vSphere), fld::classname, qstr::vengeance).ofs ();
		}
	}
	game::bprint (E (G->self)->netname, qstr::suicides_nl);
	// (QVR: respawn below follows at once, so PlayerPostThink never sees him dead: what the hands carried drops here)
	qc::VR_Carry_Dead (game::self ());
	qc::set_suicide_frame (game::self ());
	game::self ().set (&qfields::modelindex, G->modelindex_player);
	// extra penalty
	game::self ().set (&qfields::frags, E (G->self)->frags - 2.0f);
	qc::respawn ();
}

// client.qc:1016
float VR_DMPlaceBlocked (Ent self, glm::vec3 org)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMPlaceBlocked);
	RadiusList inRange (org, 64.0f);
	int thing = inRange.next ();
	while (frame.turn () && thing)
	{
		if (QCPP_SEQ (E (thing)->classname, qstr::player) && (thing != self.ofs ()) && (E (thing)->health > 0.0f) &&
		    (E (thing)->deadflag == qk::DEAD_NO))
		{
			return 1.0f;
		}
		thing = inRange.next ();
	}
	return 0.0f;
}

// client.qc:1028
float VR_DMSpotBlocked (Ent self, Ent spot)
{
	const FnFrame frame (fnum::VR_DMSpotBlocked);
	return qc::VR_DMPlaceBlocked (self, E (spot)->origin);
}

// client.qc:1044
float VR_DMSpotBeside (Ent self, Ent spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMSpotBeside);
	float t2 = F (80717); // (read before written on a path: the VM's slot)
	float r = 48.0f;
	while (frame.turn () && (r <= 144.0f))
	{
		float a = 0.0f;
		while (frame.turn () && (a < 360.0f))
		{
			bi::makevectors (glm::vec3 (0.0f, 1.0f, 0.0f) * (E (spot)->angles.y + a));
			// (coopspawn: the traces 1 unit up, where PutClientInServer puts a player (spot.origin + '0 0 1'): a start
			// standing on the floor (vrtesthall's, z 24 on a floor at 0) has its hull touching it, every trace from it
			// startsolid, so no place beside it was found and a second player telefragged the first)
			glm::vec3 p = E (spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f) + (G->v_forward * r);
			// (the level: a player on the start is no wall)
			bi::tracebox (E (spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f), qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, p, 1.0f, self);
			if (((G->trace_fraction < 1.0f) || G->trace_startsolid) || G->trace_allsolid)
			{
				// (and nothing solid there)
			}
			else
			{
				bi::tracebox (p, qk::VEC_HULL_MIN, qk::VEC_HULL_MAX, p, 0.0f, self);
				if (G->trace_startsolid || G->trace_allsolid)
				{
				}
				else
				{
					bi::traceline (p, p - glm::vec3 (0.0f, 0.0f, 64.0f), 1.0f, self);
					float t0 = G->trace_fraction == 1.0f;
					if (!QI (t0))
					{
						t2 = (p.z - G->trace_endpos.z) > 64.0f;
					}
					if (t0 || t2)
					{
					}
					else
					{
						t0 = bi::pointcontents (p + glm::vec3 (0.0f, 0.0f, 22.0f)) != qk::CONTENT_EMPTY;
						if (!QI (t0))
						{
							t2 = bi::pointcontents (p) != qk::CONTENT_EMPTY;
						}
						t0 = t0 || t2;
						if (!QI (t0))
						{
							t2 = bi::pointcontents (p - glm::vec3 (0.0f, 0.0f, 23.0f)) != qk::CONTENT_EMPTY;
						}
						if (t0 || t2)
						{
						}
						else
						{
							if (qc::VR_DMPlaceBlocked (self, p) != 0.0f)
							{
							}
							else
							{
								G->vr_dm_beside_at = p - glm::vec3 (0.0f, 0.0f, 1.0f); // (the start's height: the player is put 1 up)
								return 1.0f;
							}
						}
					}
				}
			}
			a = a + 45.0f;
		}
		r = r + 48.0f;
	}
	return 0.0f;
}

// client.qc:1074
Ent VR_BesideSpotTake (Ent spot)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_BesideSpotTake);
	if (QCPP_ENOT (G->vr_dm_beside) || QCPP_SNE (E (G->vr_dm_beside)->classname, qstr::vr_dm_beside))
	{
		G->vr_dm_beside = Ent (bi::spawn ().ofs ());
		G->vr_dm_beside.set (&qfields::classname, qstr::vr_dm_beside);
	}
	G->vr_dm_beside.set (&qfields::origin, G->vr_dm_beside_at);
	G->vr_dm_beside.set (&qfields::angles, E (spot)->angles);
	return G->vr_dm_beside;
}

// client.qc:1088
Ent VR_DMBesideSpot (Ent self, Ent from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMBesideSpot);
	if (QI (QCPP_SNE (E (from)->classname, qstr::info_player_deathmatch)))
	{
		from = G->world;
	}
	int spot = from.ofs ();
	float k = 0.0f;
	while (frame.turn () && (k < 64.0f))
	{
		spot = bi::find (Ent (spot), fld::classname, qstr::info_player_deathmatch).ofs ();
		if (!spot)
		{
			spot = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
			if (!spot)
			{
				return G->world;
			}
		}
		if (qc::VR_DMSpotBeside (self, Ent (spot)) != 0.0f)
		{
			int t0 = QI (bi::vtos (G->vr_dm_beside_at).bits ());
			bi::dprint (
			    bi::sprintf (qstr::dm_spawn_every_start_taken_beside, t0, qbi::vlen (G->vr_dm_beside_at - E (spot)->origin)));
			return qc::VR_BesideSpotTake (Ent (spot));
		}
		if (spot == from.ofs ())
		{
			return G->world;
		}
		if (!from)
		{
			// (from the first: once round)
			from = Ent (spot);
		}
		k = k + 1.0f;
	}
	return G->world;
}

// client.qc:1118
float VR_DMSpotClear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_DMSpotClear);
	if (G->teamplay >= qk::TEAM_CTF)
	{
		return 1.0f;
	}
	int spot = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
	if (!spot)
	{
		return 1.0f;
	}
	while (frame.turn () && spot)
	{
		if (!QI (qc::VR_DMSpotBlocked (game::self (), Ent (spot))))
		{
			return 1.0f;
		}
		spot = bi::find (Ent (spot), fld::classname, qstr::info_player_deathmatch).ofs ();
	}
	int t90 = qc::VR_DMBesideSpot (game::self (), G->lastspawn).ofs ();
	return t90 != G->world.ofs ();
}

// client.qc:1136
Ent VR_CoopSpotNext (Ent from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpotNext);
	int s = bi::find (from, fld::classname, qstr::info_player_coop).ofs ();
	if (!s)
	{
		s = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	}
	return Ent (s);
}

// client.qc:1144
Ent VR_CoopSpotRound (Ent from)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpotRound);
	int s = G->world.ofs ();
	if (QCPP_SEQ (E (from)->classname, qstr::info_player_coop))
	{
		s = bi::find (from, fld::classname, qstr::info_player_coop).ofs ();
	}
	else if (QI (QCPP_SNE (E (from)->classname, qstr::info_player_start)))
	{
		s = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	}
	if (QCPP_ENOT (s) && QCPP_SEQ (E (from)->classname, qstr::info_player_coop))
	{
		s = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	}
	if (!s)
	{
		s = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	}
	if (!s)
	{
		s = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	}
	return Ent (s);
}

// client.qc:1165
Ent VR_CoopSpawnPoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_CoopSpawnPoint);
	int first = qc::VR_CoopSpotNext (G->lastspawn).ofs ();
	if (!first)
	{
		return G->world;
	}
	int s = first;
	float k = 0.0f;
	while (frame.turn () && (k < 64.0f))
	{
		if (!QI (qc::VR_DMSpotBlocked (self, Ent (s))))
		{
			G->lastspawn = Ent (s);
			return Ent (s);
		}
		s = qc::VR_CoopSpotRound (Ent (s)).ofs ();
		if (QCPP_ENOT (s) || (s == first))
		{
			break;
		}
		k = k + 1.0f;
	}
	G->lastspawn = Ent (first);
	// (spawnspread: not deathmatch: the first start, taken; PutClientInServer finds the place beside it for every
	// spawn point there is, VR_SpawnPlace_Arrive. Deathmatch without its own starts: as it was, below.)
	if (!G->deathmatch)
	{
		return Ent (first);
	}
	s = first;
	float j = 0.0f;
	while (frame.turn () && (j < 64.0f))
	{
		if (qc::VR_DMSpotBeside (self, Ent (s)) != 0.0f)
		{
			bi::dprint (bi::sprintf (qstr::coop_spawn_every_start_taken_beside, bi::vtos (G->vr_dm_beside_at).bits ()));
			return qc::VR_BesideSpotTake (Ent (s));
		}
		s = qc::VR_CoopSpotRound (Ent (s)).ofs ();
		if (QCPP_ENOT (s) || (s == first))
		{
			return Ent (first);
		}
		j = j + 1.0f;
	}
	return Ent (first);
}

// client.qc:1198
Ent SelectSpawnPoint (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SelectSpawnPoint);
	float pcount, t, wraps, t0;
	int spot, startspot, first, c, beside, besideAll;
	t0 = qc::MGH_Active () != 0.0f;
	if (QI (t0))
	{
		spot = qc::MGH_SelectSpawn (self).ofs ();
		if (spot)
		{
			return Ent (spot);
		}
		// AD support: AD's spawn points in an AD map (vr_ad_bridge.qc)
	}
	spot = qc::AD_SelectSpawnPoint ().ofs ();
	if (spot)
	{
		return Ent (spot);
	}
	spot = bi::find (G->world, fld::classname, qstr::testplayerstart).ofs ();
	if (spot)
	{
		return Ent (spot);
	}
	if ((!G->coop) && (!G->deathmatch))
	{
		spot = qc::VR_Checkpoint_Latest ().ofs ();
		if (spot)
		{
			return Ent (spot);
		}
	}
	if (G->coop != 0.0f)
	{
		t0 = qc::MG_WorldCampaign () != 0.0f;
		if (QI (t0))
		{
			first = bi::find (G->lastspawn, fld::classname, qstr::info_player_coop).ofs ();
			if (!first)
			{
				first = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
			}
			c = first;
			if (c)
			{
				do
				{
					frame.loop ();
					if (E (c)->state == 73.0f)
					{
						G->lastspawn = Ent (c);
						return Ent (c);
					}
					c = bi::find (Ent (c), fld::classname, qstr::info_player_coop).ofs ();
					if (!c)
					{
						c = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
					}
				} while (QF (c) && (c != first));
			}
			return bi::find (G->world, fld::classname, qstr::info_player_start);
		}
		spot = qc::VR_CoopSpawnPoint (self).ofs ();
		if (spot != G->world.ofs ())
		{
			return Ent (spot);
		}
		G->lastspawn = G->world;
	}
	else if (G->deathmatch != 0.0f)
	{
		spot = G->lastspawn.ofs ();
		startspot = G->lastspawn.ofs ();
		t = 0.0f;
		if ((!self->ctf_killed) && (G->teamplay >= qk::TEAM_CTF))
		{
			if (self->steam == qk::TEAM1)
			{
				spot = G->team1_lastspawn.ofs ();
				startspot = G->team1_lastspawn.ofs ();
				t = qk::TEAM1;
			}
			else if (self->steam == qk::TEAM2)
			{
				spot = G->team2_lastspawn.ofs ();
				startspot = G->team2_lastspawn.ofs ();
				t = qk::TEAM2;
			}
		}
		wraps = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (t == qk::TEAM1)
			{
				spot = bi::find (Ent (spot), fld::classname, qstr::info_player_team1).ofs ();
			}
			else if (t == qk::TEAM2)
			{
				spot = bi::find (Ent (spot), fld::classname, qstr::info_player_team2).ofs ();
			}
			else
			{
				spot = bi::find (Ent (spot), fld::classname, qstr::info_player_deathmatch).ofs ();
			}
			if (spot != G->world.ofs ())
			{
				if (spot == startspot)
				{
					if (t == 0.0f)
					{
						beside = qc::VR_DMBesideSpot (self, G->lastspawn).ofs ();
						if (beside)
						{
							return Ent (beside);
						}
					}
					return Ent (startspot);
				}
				// VR (B13): a living player near it (stock: any player within 32)
				pcount = qc::VR_DMSpotBlocked (self, Ent (spot));
				if (!(pcount == 0.0f))
					continue;
				if (t == qk::TEAM1)
				{
					G->team1_lastspawn = Ent (spot);
					return Ent (spot);
				}
				if (t == qk::TEAM2)
				{
					G->team2_lastspawn = Ent (spot);
					return Ent (spot);
				}
				G->lastspawn = Ent (spot);
				return Ent (spot);
			}
			if (t == 0.0f)
			{
				wraps = wraps + 1.0f;
			}
			if (wraps >= 2.0f)
			{
				spot = bi::find (G->world, fld::classname, qstr::info_player_deathmatch).ofs ();
				if (!spot)
				{
					bi::dprint (qstr::selectspawnpoint_deathmatch_no_info);
					spot = qc::VR_CoopSpawnPoint (self).ofs ();
					if (!spot)
						break;
					return Ent (spot);
				}
				// every start taken: a place beside one, else the first
				besideAll = qc::VR_DMBesideSpot (self, Ent (spot)).ofs ();
				if (besideAll)
				{
					return Ent (besideAll);
				}
				G->lastspawn = Ent (spot);
				return Ent (spot);
			}
			t = 0.0f;
		}
	}
	t0 = qc::MG1_Campaign () != 0.0f;
	if (QI (t0))
	{
		spot = qc::MG1_ReturnSpawn ().ofs ();
		if (spot)
		{
			return Ent (spot);
		}
		// (Dawn of the Machine has no rune start spots: its serverflags mean other things)
	}
	t0 = G->serverflags != 0.0f;
	if (QI (t0))
	{
		t0 = !qc::MG3_Campaign ();
	}
	if (G->serverflags && t0)
	{
		spot = bi::find (G->world, fld::classname, qstr::info_player_start2).ofs ();
		if (spot)
		{
			return Ent (spot);
		}
	}
	spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	if (!spot)
	{
		bi::dprint (qstr::warning_putclientinserver_no_info_player);
		spot = bi::spawn ().ofs ();
		bi::setorigin (Ent (spot), glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	return Ent (spot);
}

// client.qc:1382
void PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PutClientInServer);
	// QVR: flies round a gibbed player's head don't follow it back to life
	qc::VR_Head_StopFlies (G->self);
	// QVR: alive again, his ragdoll body only a body (vr_deathdoll.qc); the others see him
	game::self ().set (&qfields::vr_deathdoll_body, G->world);
	// QVR: (B13) no deathmatch respawn waiting
	game::self ().set (&qfields::vr_spawn_wait, 0.0f);
	// QVR: a dual reload cut short by death dropped (vr_flatdualreload.qc)
	qc::VR_FlatDual_Clear (game::self ());
	// (the weapon the flat toolgun (F7) kept as he died: forgotten, else VR_FlatToolgun_Guard put it in a holster now)
	game::self ().set (&qfields::vr_flattg_on, 0.0f);
	game::self ().set (&qfields::vr_flattg_inst, G->world);
	achieve::spawned (game::self ());
	game::self ().set (&qfields::classname, qstr::player);
	game::self ().set (&qfields::health, 100.0f);
	game::self ().set (&qfields::takedamage, qk::DAMAGE_AIM);
	game::self ().set (&qfields::solid, qk::SOLID_SLIDEBOX);
	game::self ().set (&qfields::movetype, qk::MOVETYPE_WALK);
	game::self ().set (&qfields::show_hostile, 0.0f);
	// (again in DecodeLevelParms, once the level's upgrades are known)
	float t90 = qc::VR_MaxHealth (G->self);
	game::self ().set (&qfields::max_health, t90);
	game::self ().set (&qfields::flags, qk::FL_CLIENT);
	float t91 = qc::VR_AirSupply ();
	game::self ().set (&qfields::air_finished, G->time + t91);
	// initial water damage
	game::self ().set (&qfields::dmg, 2.0f);
	game::self ().set (&qfields::super_damage_finished, 0.0f);
	game::self ().set (&qfields::radsuit_finished, 0.0f);
	game::self ().set (&qfields::lavasuit_finished, 0.0f);
	game::self ().set (&qfields::invisible_finished, 0.0f);
	game::self ().set (&qfields::invincible_finished, 0.0f);
	game::self ().set (&qfields::effects, 0.0f);
	game::self ().set (&qfields::invincible_time, 0.0f);
	game::self ().set (&qfields::wetsuit_finished, 0.0f);
	game::self ().set (&qfields::empathy_finished, 0.0f);
	game::self ().set (&qfields::hipnotic_items, 0.0f);
	game::self ().set (&qfields::gravity, 1.0f);
	game::self ().set (&qfields::shield_finished, 0.0f);
	game::self ().set (&qfields::antigrav_finished, 0.0f);
	game::self ().set (&qfields::ctf_lastreturnedflag, -10.0f);
	game::self ().set (&qfields::ctf_lastfraggedcarrier, -10.0f);
	game::self ().set (&qfields::ctf_flagsince, -10.0f);
	game::self ().set (&qfields::ctf_lasthurtcarrier, -10.0f);
	game::self ().set (&qfields::enemy, G->world);
	if (G->time < 2.0f)
	{
		qc::SUB_DoLater (game::Fn (fnum::info_stuffcmd_do), 0.100000001f);
	}
	qc::VR_ItemUtil_EntClearItems (G->self);
	qc::DecodeLevelParms ();
	int spot = qc::SelectSpawnPoint (game::self ()).ofs ();
	// (spawnspread: not deathmatch, and a living player in it: a free place beside it, else the spot itself, where the
	// arrival spares him and they pass through each other -- vr_spawnplace.cpp)
	spot = qc::VR_SpawnPlace_Arrive (game::self (), Ent (spot)).ofs ();
	qc::W_SetCurrentAmmo (game::self ());
	game::self ().set (&qfields::attack_finished, G->time);
	game::self ().set (&qfields::offhand_attack_finished, G->time);
	game::self ().set (&qfields::mainhand_melee_attack_finished, G->time);
	game::self ().set (&qfields::offhand_melee_attack_finished, G->time);
	game::self ().set (&qfields::th_pain, game::Fn (fnum::player_pain));
	game::self ().set (&qfields::th_die, game::Fn (fnum::PlayerDie));
	game::self ().set (&qfields::deadflag, qk::DEAD_NO);
	game::self ().set (&qfields::pausetime, 0.0f);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		game::self ().set (&qfields::fog_active_fog_trigger, G->world);
		if (!QI (qc::VR_Fog_PushFrom (G->self, Ent (spot), 0.0f)))
		{
			qc::VR_Fog_PushFrom (G->self, G->world, 0.0f);
		}
		// 1998-07-21 Respawning where player died fix by Robert Field
	}
	glm::vec3 v0 = E (spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f);
	game::self ().set (&qfields::oldorigin, v0);
	game::self ().set (&qfields::origin, v0);
	game::self ().set (&qfields::angles, E (spot)->angles);
	// turn this way immediately
	game::self ().set (&qfields::fixangle, 1.0f);
	game::self ().set (&qfields::touch, game::Fn (fnum::player_touch));
	bi::setmodel (G->self, qstr::progs_eyes_mdl);
	G->modelindex_eyes = E (G->self)->modelindex;
	bi::setmodel (G->self, qstr::progs_player_mdl);
	G->modelindex_player = E (G->self)->modelindex;
	bi::setsize (G->self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 26.0f));
	game::self ().set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	// 1998-07-21 Player moves after respawn fix by Xian
	game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::player_stand1 (game::self (), qk::cVR_MainHand);
	qc::player_stand1 (game::self (), qk::cVR_OffHand);
	if (G->deathmatch || G->coop)
	{
		bi::makevectors (E (G->self)->angles);
		qc::spawn_tfog (E (G->self)->origin + (G->v_forward * 20.0f));
	}
	game::self ().set (&qfields::handpos, E (G->self)->origin);
	game::self ().set (&qfields::offhandpos, E (G->self)->origin);
	game::self ().set (&qfields::muzzlepos, E (G->self)->origin);
	game::self ().set (&qfields::offmuzzlepos, E (G->self)->origin);
	game::self ().set (&qfields::loadportpos, E (G->self)->origin);
	game::self ().set (&qfields::offloadportpos, E (G->self)->origin);
	// (no magazine, until a move says)
	game::self ().set (&qfields::magboxz, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::magboxy, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::magboxx, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offmagboxz, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offmagboxy, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offmagboxx, glm::vec3 (0.0f, 0.0f, 0.0f));
	// (no ammo pouch, until a move says)
	game::self ().set (&qfields::ammopouchz, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ammopouchy, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::ammopouchx, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::handvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offhandvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::handthrowvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offhandthrowvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::handavel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::offhandavel, glm::vec3 (0.0f, 0.0f, 0.0f));
	game::self ().set (&qfields::headvel, glm::vec3 (0.0f, 0.0f, 0.0f));
	qc::VRSetTeleporting (G->self, 0.0f);
	qc::VRSetOffHandGrabbingBit (G->self, 0.0f);
	qc::VRSetOffHandPrevGrabbingBit (G->self, 0.0f);
	qc::VRSetMainHandGrabbingBit (G->self, 0.0f);
	qc::VRSetMainHandPrevGrabbingBit (G->self, 0.0f);
	qc::VRSet2HAiming (G->self, 0.0f);
	qc::VRSetOffHandReloadFlickingBit (G->self, 0.0f);
	qc::VRSetOffHandPrevReloadFlickingBit (G->self, 0.0f);
	qc::VRSetMainHandReloadFlickingBit (G->self, 0.0f);
	qc::VRSetMainHandPrevReloadFlickingBit (G->self, 0.0f);
	qc::VR_Forcegrab_Reset (G->self);
	// (spawnspread: not deathmatch: the arrival's teledeath spares the other players -- vr_spawnplace.cpp)
	qc::VR_SpawnPlace_Tdeath (game::self ());
	if (G->deathmatch != 0.0f)
	{
		game::self ().set (&qfields::vr_readytime, G->time);
	}
	else
	{
		game::self ().set (&qfields::vr_readytime, G->time + 0.5f);
	}
	if (qc::MGH_Active () != 0.0f)
	{
		qc::MGH_horde_set_keys (G->self);
		qc::MGH_ResetHunger (G->self);
	}
	// AD support: what AD's code reads of a player, in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerSpawned (game::self ());
	// AD support: an older game's upgrades (the player's) onto his weapons (vr_ad_bridge.qc)
	qc::AD_UpgradesToWeapons (G->self);
	// vr_debug_spawn_toolgun (vr_toolgun.qc)
	qc::VR_Toolgun_SpawnInHolster (game::self ());
	qc::SpawnAllAmmoBoxWeapons (G->self);
	// Copper's rules: its spawn point's targets (vr_copper_bridge.qc)
	qc::CU_PlayerSpawnedAt (game::self (), Ent (spot));
	// (a co-op arena's run under way: with their fists, as it began -- vr_arena_coop.cpp)
	qc::VR_ARENA_PlayerIn (game::self ());
}

// client.qc:1544
void SpawnAllAmmoBoxWeapons (Ent p)
{
	QCPP_VM ();
	const FnFrame frame (fnum::SpawnAllAmmoBoxWeapons);
	if (G->vr_ammobox_rolled_map != 0.0f)
	{
		return;
	}
	G->vr_ammobox_rolled_map = 1.0f;
	if (!(G->deathmatch != 0.0f))
	{
		F (OFS_RETURN) = qc::VR_GameUtil_InTutorialMap ();
	}
	if (G->deathmatch || F (OFS_RETURN))
	{
		return;
	}
	int e = bi::nextent (G->world).ofs ();
	while (frame.turn () && (e != G->world.ofs ()))
	{
		float t0 = qc::IsAmmoBox (Ent (e));
		if (t0 && (t0 != 0.0f) && !E (e)->vr_ammobox_rolls && (E (e)->think != game::Fn (fnum::PlaceItem)))
		{
			qc::VR_AmmoBox_Roll (Ent (e), p);
		}
		e = bi::nextent (Ent (e)).ofs ();
	}
}

/*QUAKED info_player_start (1 0 0) (-16 -16 -24) (16 16 24)
The normal starting point for a level.
*/
// client.qc:1576
void info_player_start ()
{
	const FnFrame frame (fnum::info_player_start);
}

/*QUAKED info_player_start2 (1 0 0) (-16 -16 -24) (16 16 24)
Only used on start map for the return point from an episode.
*/
// client.qc:1584
void info_player_start2 ()
{
	const FnFrame frame (fnum::info_player_start2);
}

// client.qc:1592
void testplayerstart ()
{
	const FnFrame frame (fnum::testplayerstart);
}

/*QUAKED info_player_deathmatch (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for deathmatch games
*/
// client.qc:1599
void info_player_deathmatch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_deathmatch);
	qc::SpawnRunes ();
}

/*QUAKED info_player_coop (1 0 1) (-16 -16 -24) (16 16 24)
potential spawning position for coop games
*/
// client.qc:1607
void info_player_coop (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::info_player_coop);
	if (qc::MG_WorldCampaign () != 0.0f)
	{
		if (!QI (G->coop))
		{
			bi::remove (self);
			return;
		}
		if (QCPP_SNOT (self->targetname) || (float)((int)self->spawnflags & (int)1.0f))
		{
			self.set (&qfields::state, 73.0f);
		}
	}
}

// client.qc:1626
void NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::NextLevel);
	int o;
	// (id1's episode cycle by rune bits; MG3's start has its own exit)
	if (QCPP_SEQ (G->mapname, qstr::start) && !qc::MG3_Campaign ())
	{
		if (!QI (qbi::cvar_hget (G->cvarh_registered)))
		{
			G->mapname = qstr::e1m1;
		}
		else if (!QI ((float)((int)G->serverflags & (int)1.0f)))
		{
			G->mapname = qstr::e1m1;
			G->serverflags = (float)((int)G->serverflags | (int)1.0f);
		}
		else if (!QI ((float)((int)G->serverflags & (int)2.0f)))
		{
			G->mapname = qstr::e2m1;
			G->serverflags = (float)((int)G->serverflags | (int)2.0f);
		}
		else if (!QI ((float)((int)G->serverflags & (int)4.0f)))
		{
			G->mapname = qstr::e3m1;
			G->serverflags = (float)((int)G->serverflags | (int)4.0f);
		}
		else if (!QI ((float)((int)G->serverflags & (int)8.0f)))
		{
			G->mapname = qstr::e4m1;
			G->serverflags = G->serverflags - 7.0f;
		}
		o = bi::spawn ().ofs ();
		Ent (o).set (&qfields::map, G->mapname);
	}
	else
	{
		o = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		if (!o)
		{
			G->mapname = qstr::start;
			o = bi::spawn ().ofs ();
			Ent (o).set (&qfields::map, G->mapname);
		}
	}
	G->nextmap = E (o)->map;
	G->gameover = 1.0f;
	if (E (o)->nextthink < G->time)
	{
		Ent (o).set (&qfields::think, game::Fn (fnum::execute_changelevel));
		Ent (o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// client.qc:1691
void CheckRules (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckRules);
	// someone else quit the game already
	if (G->gameover != 0.0f)
	{
		return;
	}
	float timelimit = qbi::cvar_hget (G->cvarh_timelimit) * 60.0f;
	float fraglimit = qbi::cvar_hget (G->cvarh_fraglimit);
	// 1998-07-27 Timelimit/Fraglimit fix by Maddes
	if ((G->deathmatch && timelimit) && (G->time >= timelimit))
	{
		qc::NextLevel ();
		return;
	}
	// 1998-07-27 Timelimit/Fraglimit fix by Maddes
	if ((G->deathmatch && fraglimit) && self->frags >= fraglimit)
	{
		qc::NextLevel ();
		return;
	}
	qc::TeamCheckUpdate ();
}

// client.qc:1722
void PlayerDeathThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerDeathThink);
	// (a co-op arena: down until the wave is cleared, looking on -- vr_arena_coop.cpp)
	if (qc::VR_ARENA_FallenThink (game::self ()) != 0.0f)
	{
		return;
	}
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		float forward = qbi::vlen (E (G->self)->velocity);
		forward = forward - 20.0f;
		if (forward <= 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			game::self ().set (&qfields::velocity, forward * qbi::normalize (E (G->self)->velocity));
		}
	}
	if (G->vr_death_menu_respawn != 0.0f)
	{
		G->vr_death_menu_respawn = 0.0f;
		game::self ().set (&qfields::button0, 0.0f);
		game::self ().set (&qfields::button1, 0.0f);
		game::self ().set (&qfields::button2, 0.0f);
		if (qc::MGH_Active () != 0.0f)
		{
			qc::MGH_DeathThink ();
			return;
		}
		qc::respawn ();
		return;
	}
	if (E (G->self)->deadflag == qk::DEAD_DEAD)
	{
		if (E (G->self)->button2 || E (G->self)->button1 || E (G->self)->button0)
		{
			return;
		}
		game::self ().set (&qfields::deadflag, qk::DEAD_RESPAWNABLE);
		return;
	}
	if ((!E (G->self)->button2 && !E (G->self)->button1 && !E (G->self)->button0) && !E (G->self)->vr_spawn_wait)
	{
		return;
	}
	game::self ().set (&qfields::button0, 0.0f);
	game::self ().set (&qfields::button1, 0.0f);
	game::self ().set (&qfields::button2, 0.0f);
	if (G->vr_death_menu_hold != 0.0f)
	{
		G->vr_death_menu_asked = 1.0f;
		game::self ().set (&qfields::deadflag, qk::DEAD_DEAD);
		return;
	}
	if (qc::MGH_Active () != 0.0f)
	{
		qc::MGH_DeathThink ();
		return;
	}
	float t0 = (G->deathmatch != 0.0f) && !qc::VR_DMSpotClear ();
	if (G->deathmatch && t0)
	{
		if (!QI (E (G->self)->vr_spawn_wait))
		{
			game::self ().set (&qfields::vr_spawn_wait, G->time + qk::VR_DM_SPAWN_WAIT);
		}
		if (G->time < E (G->self)->vr_spawn_wait)
		{
			return;
		}
	}
	game::self ().set (&qfields::vr_spawn_wait, 0.0f);
	qc::respawn ();
}

// client.qc:1788
void PlayerJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerJump);
	if ((float)((int)self->flags & (int)qk::FL_WATERJUMP) != 0.0f)
	{
		return;
	}
	if (self->waterlevel >= 2.0f)
	{
		if (self->vr_movejump != 0.0f)
		{
		}
		else if (self->watertype == qk::CONTENT_WATER)
		{
			QSETF (self, fld::velocity_z, 181631, 100.0f);
		}
		else if (self->watertype == qk::CONTENT_SLIME)
		{
			QSETF (self, fld::velocity_z, 181637, 80.0f);
		}
		else
		{
			QSETF (self, fld::velocity_z, 181640, 50.0f);
		}
		if (self->swim_flag < G->time)
		{
			self.set (&qfields::swim_flag, G->time + 1.0f);
			if (qbi::random () < 0.5f)
			{
				qc::sound (self, qk::CHAN_BODY, qstr::misc_water1_wav, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, qstr::misc_water2_wav, 1.0f, qk::ATTN_NORM);
		}
		return;
	}
	// lying down (the engine's vr_prone: his box is low, he crawls): no jumping, boots or not
	if (self->vr_prone != 0.0f)
	{
		return;
	}
	// AD support: AD's Jump Boots' jumps, in the air too (vr_ad_items.qc)
	if (qc::AD_JumpBoots (self) != 0.0f)
	{
		return;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
	{
		return;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
	{
		// don't pogo stick
		return;
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
	// don't stairwalk
	self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	self.set (&qfields::button2, 0.0f);
	qc::sound (self, qk::CHAN_BODY, qstr::player_plyrjmp8_wav, 1.0f, qk::ATTN_NORM);
	QSETF (self, fld::velocity_z, 181701, self->velocity.z + 270.0f);
}

// client.qc:1850
void VR_PlayerWaterSplash (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_PlayerWaterSplash);
	glm::vec3 top = self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (self->maxs.z + 48.0f));
	glm::vec3 at = bi::liquidentry (top, self->origin + (glm::vec3 (0.0f, 0.0f, 1.0f) * (self->mins.z - 8.0f)));
	if (qveq (at, top))
	{
		return;
	}
	glm::vec3 flat = self->velocity;
	flat.z = 0.0f;
	float hard = (self->velocity.z * -0.0450000018f) + (qbi::vlen (flat) * 0.0149999997f);
	if (hard < 5.0f)
	{
		hard = 5.0f;
	}
	if (hard > 50.0f)
	{
		hard = 50.0f;
	}
	bi::watersplash (at, qbi::normalize (self->velocity), hard, qk::QVR_SPLASH_SILENT);
}

// client.qc:1870
void WaterMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaterMove);
	if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
	{
		return;
	}
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	if (qc::VR_Liquid_IsWet (E (G->self)->watertype) != 0.0f)
	{
		// VR: wet (the status component, vr_status.qc)
		qc::VR_Status_Soak (G->self, E (G->self)->waterlevel);
	}
	if (E (G->self)->waterlevel != 3.0f)
	{
		if (E (G->self)->air_finished < G->time)
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gasp2_wav, 1.0f, qk::ATTN_NORM);
			// (a quarter of the breath used: id's 3 of 12 s)
		}
		else
		{
			float t0 = E (G->self)->air_finished;
			float t1 = qc::VR_AirSupply () * 0.75f;
			if (t0 < (G->time + t1))
			{
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gasp1_wav, 1.0f, qk::ATTN_NORM);
			}
		}
		F (OFS_RETURN) = qc::VR_AirSupply ();
		QSETF (G->self, fld::air_finished, 181785, G->time + F (OFS_RETURN));
		game::self ().set (&qfields::dmg, 2.0f);
	}
	else if (E (G->self)->air_finished < G->time)
	{
		if (E (G->self)->pain_finished < G->time)
		{
			game::self ().set (&qfields::dmg, E (G->self)->dmg + 2.0f);
			if (E (G->self)->dmg > 15.0f)
			{
				game::self ().set (&qfields::dmg, 10.0f);
			}
			qc::T_Damage (G->self, G->world, G->world, E (G->self)->dmg);
			QSETF (G->self, fld::pain_finished, 181811, G->time + 1.0f);
		}
	}
	if (!QI (E (G->self)->waterlevel))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_INWATER) != 0.0f)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::misc_outwater_wav, 1.0f, qk::ATTN_NORM);
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_INWATER);
		}
		return;
	}
	if (E (G->self)->watertype == qk::CONTENT_LAVA)
	{
		// (the lava suit: none, MG3)
		// AD support: nor with AD's Lava Shield (vr_ad_items.qc)
		if ((E (G->self)->dmgtime < G->time) && (E (G->self)->lavasuit_finished <= G->time) && !qc::AD_LavaShield (G->self))
		{
			if (E (G->self)->radsuit_finished > G->time)
			{
				QSETF (G->self, fld::dmgtime, 181849, G->time + 1.0f);
				// VR: the liquids' one table (vr_liquids.qc)
			}
			else
			{
				F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (qk::CONTENT_LAVA);
				QSETF (G->self, fld::dmgtime, 181855, G->time + F (OFS_RETURN));
			}
			float t90 = qc::VR_Liquid_BurnDamage (qk::CONTENT_LAVA, E (G->self)->waterlevel);
			qc::T_Damage (G->self, G->world, G->world, t90);
		}
	}
	else if (E (G->self)->watertype == qk::CONTENT_SLIME)
	{
		// (the lava suit too)
		if ((E (G->self)->dmgtime < G->time) && (E (G->self)->radsuit_finished < G->time) &&
		    (E (G->self)->lavasuit_finished < G->time))
		{
			F (OFS_RETURN) = qc::VR_Liquid_BurnEvery (qk::CONTENT_SLIME);
			QSETF (G->self, fld::dmgtime, 181883, G->time + F (OFS_RETURN));
			float t91 = qc::VR_Liquid_BurnDamage (qk::CONTENT_SLIME, E (G->self)->waterlevel);
			qc::T_Damage (G->self, G->world, G->world, t91);
		}
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_INWATER)))
	{
		if (E (G->self)->watertype == qk::CONTENT_LAVA)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::player_inlava_wav, 1.0f, qk::ATTN_NORM);
		}
		if (E (G->self)->watertype == qk::CONTENT_WATER)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::player_inh2o_wav, 1.0f, qk::ATTN_NORM);
		}
		if (E (G->self)->watertype == qk::CONTENT_SLIME)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::player_slimbrn2_wav, 1.0f, qk::ATTN_NORM);
		}
		qc::VR_PlayerWaterSplash (game::self ());
		QSETF (G->self, fld::flags, 181926, (float)((int)E (G->self)->flags | (int)qk::FL_INWATER));
		game::self ().set (&qfields::dmgtime, 0.0f);
	}
	// (a remote client's moves drag in each: MP_PLAN B8e)
	if (!(float)((int)E (G->self)->flags & (int)qk::FL_WATERJUMP) && !E (G->self)->vr_moveswim)
	{
		game::self ().set (&qfields::velocity,
		                   E (G->self)->velocity -
		                       (((0.800000012f * E (G->self)->waterlevel) * G->frametime) * E (G->self)->velocity));
	}
}

// client.qc:1957
float WaterJumpTry (Ent self, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::WaterJumpTry);
	glm::vec3 start = self->origin;
	start.z = start.z + 8.0f;
	glm::vec3 end = start + (xDir * 24.0f);
	bi::traceline (start, end, 1.0f, self);
	if (G->trace_fraction < 1.0f)
	{
		start.z = (start.z + self->maxs.z) - 8.0f;
		end = start + (xDir * 24.0f);
		self.set (&qfields::movedir, G->trace_plane_normal * -50.0f);
		bi::traceline (start, end, 1.0f, self);
		if (G->trace_fraction == 1.0f)
		{
			self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_WATERJUMP));
			QSETF (self, fld::velocity_z, 181978, 225.0f);
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			// safety net
			self.set (&qfields::teleport_time, G->time + 2.0f);
			bi::dprint (bi::sprintf (qstr::waterjump_out_of_the_water_at, self->origin));
			return 1.0f;
		}
	}
	return 0.0f;
}

// client.qc:1990
// (retired with the hands' scripted climb out of the water, vrmantle 2026-12-12: nothing calls it; its slot in the
// function table stays, the tables being append-only: QUAKEC_MIGRATION.md "never renumber")
float VR_WaterClimb_FreeHands (Ent)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterClimb_FreeHands);
	return 0.0f;
}

// client.qc:1997
// (retired with the hands' scripted climb out of the water, vrmantle 2026-12-12: nothing calls it; its slot in the
// function table stays, the tables being append-only: QUAKEC_MIGRATION.md "never renumber")
void VR_WaterClimb_Climbed (float, float, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterClimb_Climbed);
}

// client.qc:2006
float VR_WaterJumpByHand (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_WaterJumpByHand);
	// return self.ishuman && !VR_FlatPlay(self) && !cvar_hget(cvarh_vr_water_jump); (climbing always on: tutpanels)
	return float ((self->ishuman && !qc::VR_FlatPlay (self)) && !qbi::cvar_hget (G->cvarh_vr_water_jump));
}

// client.qc:2011
void CheckWaterJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckWaterJump);
	bi::makevectors (self->angles);
	G->v_forward.z = 0.0f;
	if (qc::VR_WaterJumpByHand (self) != 0.0f)
	{
		// (vrmantle, his VR note 2026-12-12: no scripted lift out by a hand's stroke; a stroke's own push, then a
		// hold on the edge by the grip or Automatic Mantling: vr_climb.cpp)
		return;
	}
	if (self->vr_movewaterjump != 0.0f)
	{
		// (a remote client's moves try it, each: MP_PLAN B8f)
		return;
	}
	qc::WaterJumpTry (self, G->v_forward);
}

// client.qc:2042
void doWetsuit (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::doWetsuit);
	if (self->wetsuit_finished > G->time)
	{
		if (self->waterlevel == 2.0f)
		{
			self.set (&qfields::velocity, self->velocity * 1.25f);
		}
		if (self->waterlevel == 3.0f)
		{
			self.set (&qfields::velocity, self->velocity * 1.5f);
		}
		if (self->waterlevel >= 2.0f)
		{
			if (self->swim_flag < G->time)
			{
				self.set (&qfields::swim_flag, G->time + 7.0f);
				qc::sound (self, qk::CHAN_BODY, qstr::misc_wetsuit_wav, 1.0f, qk::ATTN_NORM);
				return;
			}
			if (qbi::fabs ((self->swim_flag - G->time) - 6.0f) < 0.0399999991f)
			{
				qc::DeathBubbles (self, 1.0f);
				return;
			}
			if (qbi::fabs ((self->swim_flag - G->time) - 5.5f) < 0.0399999991f)
			{
				qc::DeathBubbles (self, 1.0f);
				return;
			}
			if (qbi::fabs ((self->swim_flag - G->time) - 5.0f) < 0.0399999991f)
			{
				qc::DeathBubbles (self, 1.0f);
			}
		}
	}
}

// client.qc:2083
void PlayerPreThink ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: PlayerPreThink");
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerPreThink);
	if (qc::BotPreFrame (game::self ()) != 0.0f)
	{
		return;
	}
	// QVR: the engine's busy kinds into the hand slot, before anything reads it (vr_carry.qc)
	qc::VR_Hand_Derive (G->self);
	qc::fog_updateAll (game::self ());
	// AD support: AD's ladders in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerPreThink (game::self ());
	if (G->intermission_running != 0.0f)
	{
		qc::earthquake_prethink ();
		// otherwise a button could be missed between
		qc::IntermissionThink (game::self ());
		// the think tics
		return;
	}
	if (qveq (E (G->self)->view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		// intermission or finale
		return;
	}
	if (G->earthquake_active != 0.0f)
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			QSETF (G->self,
			       fld::velocity,
			       182184,
			       (E (G->self)->velocity.x + ((qbi::random () * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity);
			QSETF (G->self,
			       fld::velocity_y,
			       182192,
			       (E (G->self)->velocity.y + ((qbi::random () * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity);
			QSETF (G->self,
			       fld::velocity_z,
			       182200,
			       (E (G->self)->velocity.z + ((qbi::random () * G->earthquake_intensity) * 2.0f)) - G->earthquake_intensity);
		}
	}
	if ((E (G->self)->origin.z < -1300.0f) && QCPP_SEQ (E (G->world)->model, qstr::maps_hipdm1_bsp) &&
	    (E (G->self)->health > 0.0f))
	{
		game::self ().set (&qfields::deathtype, qstr::falling);
		if (E (G->self)->invincible_finished >= G->time)
		{
			game::self ().set (&qfields::invincible_finished, 0.0f);
			qc::VR_ItemUtil_EntDelItem (G->self, qk::IID_INVULNERABILITY);
			game::self ().set (&qfields::invincible_time, 0.0f);
			game::self ().set (&qfields::invincible_finished, 0.0f);
			game::self ().set (&qfields::effects,
			                   E (G->self)->effects - (float)((int)E (G->self)->effects & (int)qk::EF_DIMLIGHT));
		}
		qc::T_Damage (G->self, G->self, G->world, E (G->self)->health + 1000.0f);
	}
	qc::earthquake_prethink ();
	// is this still used
	bi::makevectors (E (G->self)->v_angle);
	qc::TeamCheckLock ();
	qc::CheckMOTD (game::self ());
	qc::CheckRules (game::self ());
	qc::WaterMove ();
	float t0 = E (G->self)->vr_moveswim && !qc::VR_WaterJumpByHand (game::self ());
	game::self ().set (&qfields::vr_movewaterjump, t0);
	qc::doWetsuit (game::self ());
	if (E (G->self)->waterlevel == 2.0f)
	{
		qc::CheckWaterJump (game::self ());
	}
	if (E (G->self)->deadflag >= qk::DEAD_DEAD)
	{
		qc::PlayerDeathThink ();
		return;
	}
	if (E (G->self)->deadflag == qk::DEAD_DYING)
	{
		// dying, so do nothing
		return;
	}
	t0 = E (G->self)->vr_movejump;
	float t1 = t0 != 0.0f;
	if (QI (t1))
	{
		t1 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS);
	}
	if (t0 && t1)
	{
		// (AD's boots jump in the air too: QuakeC's, once a frame)
		game::self ().set (&qfields::vr_movejump, 0.0f);
	}
	if (E (G->self)->vr_movejump != 0.0f)
	{
		if (E (G->self)->button2 && (E (G->self)->waterlevel >= 2.0f))
		{
			qc::PlayerJump (game::self ());
		}
	}
	else if (E (G->self)->button2 != 0.0f)
	{
		qc::PlayerJump (game::self ());
	}
	else
	{
		game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
	}
	if (G->time < E (G->self)->pausetime)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// (VR_ItemUtil_EntHasItem, directly: every frame)
	if ((float)((int)E (G->self)->rogue_items & (int)qk::ROGUE_IT_ANTIGRAV) != 0.0f)
	{
		if (G->time > E (G->self)->AGping)
		{
			qc::sound (G->self, qk::CHAN_AUTO, qstr::belt_use_wav, 0.400000006f, qk::ATTN_NORM);
			game::self ().set (&qfields::AGping, G->time + 3.0f);
			if (E (G->self)->AGping >= (E (G->self)->antigrav_finished - 3.0f))
			{
				game::self ().set (&qfields::AGping, E (G->self)->antigrav_finished + 3.0f);
			}
			// regeneration rune
		}
	}
	qc::RuneApplyElder (G->self);
	qc::VR_Grapple_PlayerFrame ();
	// its trigger re-armed, its slide, its smoke (vr_nailpistol.qc)
	qc::VR_NailPistol_PlayerFrame (game::self ());
	// its trigger re-armed, its muzzles' smoke (vr_flaregun.qc)
	qc::VR_FlareGun_PlayerFrame (game::self ());
	// its hammer, cylinder and chambers, its loading by hand (vr_revolver.qc)
	qc::VR_Revolver_PlayerFrame ();
	qc::VR_EnemyShove_PlayerFrame (game::self ());
}

// client.qc:2250
void VR_Powerup_Warn (Ent self, int xFinished, int xTime, Str xMsg, Str xSound)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Warn);
	if (QCPP_LOADF (self, xFinished) < (G->time + 3.0f))
	{
		if (QCPP_LOADF (self, xTime) == 1.0f)
		{
			qc::sprint (self, xMsg);
			qc::stuffcmd (self, qstr::bf_nl);
			qc::sound (self, qk::CHAN_AUTO, xSound, 1.0f, qk::ATTN_NORM);
			QSETF (self, xTime, 182374, G->time + 1.0f);
		}
		if (QCPP_LOADF (self, xTime) < G->time)
		{
			QSETF (self, xTime, 182380, G->time + 1.0f);
			qc::stuffcmd (self, qstr::bf_nl);
		}
	}
}

// client.qc:2271
void VR_Powerup_Expire (Ent self, int xFinished, int xTime, float xItem)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Expire);
	if (QCPP_LOADF (self, xFinished) < G->time)
	{
		qc::VR_ItemUtil_EntDelItem (self, xItem);
		QSETF (self, xFinished, 182392, 0.0f);
		QSETF (self, xTime, 182394, 0.0f);
	}
}

// client.qc:2282
void VR_Powerup_Glow (Ent self, int xFinished)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Powerup_Glow);
	if (QCPP_LOADF (self, xFinished) > G->time)
	{
		self.set (&qfields::effects, (float)((int)self->effects | (int)qk::EF_DIMLIGHT));
		return;
	}
	self.set (&qfields::effects, self->effects - (float)((int)self->effects & (int)qk::EF_DIMLIGHT));
}

// client.qc:2290
void CheckPowerups (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::CheckPowerups);
	if (self->health <= 0.0f)
	{
		return;
	}
	// Dwell's Haste, Berserk, Wetsuit (dw_items.qc)
	qc::DW_PowerupFrame (self);
	if (self->invisible_finished != 0.0f)
	{
		if (self->invisible_sound < G->time)
		{
			qc::sound (self, qk::CHAN_AUTO, qstr::items_inv3_wav, 0.5f, qk::ATTN_IDLE);
			self.set (&qfields::invisible_sound, G->time + ((qbi::random () * 3.0f) + 1.0f));
		}
		qc::VR_Powerup_Warn (self,
		                     fld::invisible_finished,
		                     fld::invisible_time,
		                     qstr::ring_of_shadows_magic_is_fading,
		                     qstr::items_inv2_wav);
		qc::VR_Powerup_Expire (self, fld::invisible_finished, fld::invisible_time, qk::IID_INVISIBILITY);
		self.set (&qfields::frame, 0.0f);
		self.set (&qfields::modelindex, G->modelindex_eyes);
		// don't use eyes
	}
	else
	{
		self.set (&qfields::modelindex, G->modelindex_player);
	}
	if (self->invincible_finished != 0.0f)
	{
		qc::VR_Powerup_Warn (self,
		                     fld::invincible_finished,
		                     fld::invincible_time,
		                     qstr::protection_is_almost_burned_out_nl,
		                     qstr::items_protect2_wav);
		qc::VR_Powerup_Expire (self, fld::invincible_finished, fld::invincible_time, qk::IID_INVULNERABILITY);
		qc::VR_Powerup_Glow (self, fld::invincible_finished);
	}
	if (self->super_damage_finished != 0.0f)
	{
		qc::VR_Powerup_Warn (self,
		                     fld::super_damage_finished,
		                     fld::super_time,
		                     qstr::quad_damage_is_wearing_off_nl,
		                     qstr::items_damage2_wav);
		qc::VR_Powerup_Expire (self, fld::super_damage_finished, fld::super_time, qk::IID_QUAD);
		qc::VR_Powerup_Glow (self, fld::super_damage_finished);
	}
	if (self->radsuit_finished != 0.0f)
	{
		// don't drown
		float t90 = qc::VR_AirSupply ();
		self.set (&qfields::air_finished, G->time + t90);
		qc::VR_Powerup_Warn (self, fld::radsuit_finished, fld::rad_time, qstr::air_supply_in_biosuit_expiring_nl, qstr::items_suit2_wav);
		qc::VR_Powerup_Expire (self, fld::radsuit_finished, fld::rad_time, qk::IID_SUIT);
	}
	if (self->lavasuit_finished != 0.0f)
	{
		// don't drown
		float t91 = qc::VR_AirSupply ();
		self.set (&qfields::air_finished, G->time + t91);
		qc::VR_Powerup_Warn (self, fld::lavasuit_finished, fld::lavasuit_time, qstr::mg3_qc_lavasuit_wearing_out, qstr::items_suit2_wav);
		if (self->lavasuit_finished < G->time)
		{
			if (self->radsuit_finished < G->time)
			{
				qc::VR_ItemUtil_EntDelItem (self, qk::IID_SUIT);
			}
			self.set (&qfields::lavasuit_time, 0.0f);
			self.set (&qfields::lavasuit_finished, 0.0f);
		}
	}
	if (self->wetsuit_finished != 0.0f)
	{
		// don't drown
		float t92 = qc::VR_AirSupply ();
		self.set (&qfields::air_finished, G->time + t92);
		qc::VR_Powerup_Warn (self,
		                     fld::wetsuit_finished,
		                     fld::wetsuit_time,
		                     qstr::air_supply_in_wetsuit_is_running,
		                     qstr::items_suit2_wav);
		qc::VR_Powerup_Expire (self, fld::wetsuit_finished, fld::wetsuit_time, qk::IID_WETSUIT);
	}
	if (self->empathy_finished != 0.0f)
	{
		qc::VR_Powerup_Warn (self,
		                     fld::empathy_finished,
		                     fld::empathy_time,
		                     qstr::empathy_shields_are_running_out_nl,
		                     qstr::items_suit2_wav);
		qc::VR_Powerup_Expire (self, fld::empathy_finished, fld::empathy_time, qk::IID_EMPATHY_SHIELDS);
		qc::VR_Powerup_Glow (self, fld::empathy_finished);
	}
	if (self->shield_finished != 0.0f)
	{
		if (self->shield_finished < (G->time + 3.0f))
		{
			if (self->shield_time == 1.0f)
			{
				qc::sprint (self, qstr::shield_failing_nl);
				qc::sound (self, qk::CHAN_AUTO, qstr::shield_fadeout_wav, 1.0f, qk::ATTN_NORM);
				self.set (&qfields::shield_time, 0.0f);
			}
			if (self->shield_time < G->time)
			{
				self.set (&qfields::shield_time, G->time + 1.0f);
				qc::stuffcmd (self, qstr::bf_nl);
			}
		}
		if (self->shield_finished < G->time)
		{
			qc::sprint (self, qstr::shield_lost_nl);
			self.set (&qfields::shield_finished, 0.0f);
			qc::VR_ItemUtil_EntDelItem (self, qk::IID_SHIELD);
		}
	}
	if (self->antigrav_finished != 0.0f)
	{
		if (self->antigrav_finished < (G->time + 3.0f))
		{
			if (self->antigrav_time == 1.0f)
			{
				qc::sprint (self, qstr::antigrav_failing_nl);
				self.set (&qfields::antigrav_time, 0.0f);
				qc::sound (self, qk::CHAN_AUTO, qstr::belt_fadeout_wav, 1.0f, qk::ATTN_NORM);
			}
			if (self->antigrav_time < G->time)
			{
				self.set (&qfields::antigrav_time, G->time + 1.0f);
				qc::stuffcmd (self, qstr::bf_nl);
			}
		}
		if (self->antigrav_finished < G->time)
		{
			qc::sprint (self, qstr::antigrav_lost_nl);
			self.set (&qfields::antigrav_finished, 0.0f);
			qc::VR_ItemUtil_EntDelItem (self, qk::IID_ANTIGRAV);
			self.set (&qfields::gravity, 1.0f);
		}
	}
}

// client.qc:2438
void PlayerPostThink ()
{
	QVR_TRACY_SCOPE (tracyZone, "game: PlayerPostThink");
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerPostThink);
	// QVR: the armour's plates follow what is left of it (vr_playerplates.qc; bots too)
	qc::VR_PP_Frame (G->self);
	// QVR: shots and projectiles on your weapons: knocked out? (vr_playerdisarm.qc)
	qc::VR_PD_Frame (G->self);
	// QVR: another player's weapon grabbed and pulled out of his hand (vr_playerdisarm_grab.qc)
	qc::VR_PDG_Frame (G->self);
	if (qc::BotPostFrame () != 0.0f)
	{
		return;
	}
	// QVR: a trigger_lore's text, gone a while after leaving it (vr_mg3_triggers.qc)
	qc::MG3_LorePostThink (game::self ());
	if (qveq (E (G->self)->view_ofs, glm::vec3 (0.0f, 0.0f, 0.0f)))
	{
		qc::earthquake_postthink (game::self ());
		// QVR: its engine's loop stops
		qc::VR_Chainsaw_Silence (game::self ());
		// intermission or finale
		return;
	}
	if (E (G->self)->wetsuit_finished > G->time)
	{
		if (E (G->self)->waterlevel == 2.0f)
		{
			game::self ().set (&qfields::velocity, E (G->self)->velocity * 0.800000012f);
		}
		if (E (G->self)->waterlevel == 3.0f)
		{
			game::self ().set (&qfields::velocity, E (G->self)->velocity * 0.660000026f);
		}
	}
	qc::earthquake_postthink (game::self ());
	if (E (G->self)->deadflag != 0.0f)
	{
		// QVR: what the hands carried drops
		qc::VR_Carry_Dead (game::self ());
		// QVR: its engine's loop stops
		qc::VR_Chainsaw_Silence (game::self ());
		return;
	}
	// QVR: Debug > Cheats and Recording's Infinite Ammo (vr_cheat_ammo; vr_cheats.qc)
	qc::VR_Cheat_AmmoFrame (game::self ());
	if (G->cutscene_running != 0.0f)
	{
		qc::xpackEnding (game::self ());
	}
	qc::VR_HandGrabUtil_UpdateState (G->self);
	// QVR: the hand slot's check (vr_carry.qc)
	qc::VR_Hand_Frame (G->self);
	qc::PlayerVRMelee ();
	qc::W_WeaponFrameImpl (qk::cVR_MainHand);
	qc::W_WeaponFrameImpl (qk::cVR_OffHand);
	qc::W_Frame ();
	// QVR: the chainsaws' engines, chains and cords (vr_chainsaw.qc)
	qc::VR_Chainsaw_Frame (qk::cVR_MainHand);
	qc::VR_Chainsaw_Frame (qk::cVR_OffHand);
	// QVR: the grunts' burst rifles' bursts (vr_enemyguns.qc), on a gun
	qc::VR_PropFire_With (qk::cVR_MainHand, game::Fn (fnum::VR_EnemyGuns_Frame));
	// stuck in a body that the hand drives too (vr_propfire.qc)
	qc::VR_PropFire_With (qk::cVR_OffHand, game::Fn (fnum::VR_EnemyGuns_Frame));
	// QVR: projectiles fired from inside what they hit meet it (weapons.qc)
	qc::VR_ShotImpacts ();
	float crushCushion = 0.0f;
	float crushGate = qbi::max_ (100.0f,
	                             qbi::min_ (qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_speed),
	                                        qbi::cvar_hget (G->cvarh_vr_ragimpact_stomp_speed)));
	if ((E (G->self)->jump_flag <= (0.0f - crushGate)) && (E (G->self)->health > 0.0f) &&
	    ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) ||
	     (E (G->self)->velocity.z > (E (G->self)->jump_flag * 0.5f))))
	{
		float onFloor = (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f ? 1.0f : 0.0f;
		if (qc::VR_RagImpact_Crush (G->self, 0.0f - E (G->self)->jump_flag, onFloor) != 0.0f)
		{
			crushCushion = qbi::cvar_hget (G->cvarh_vr_ragimpact_crush_cushion) != 0.0f;
		}
	}
	if ((E (G->self)->jump_flag < 0.0f) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) &&
	    (E (G->self)->health > 0.0f))
	{
		qc::VR_SmallGib_Stomp (G->self, 0.0f - E (G->self)->jump_flag);
	}
	// AD support: AD's fall rules in an AD map (vr_ad_bridge.qc)
	if (qc::AD_PlayerLanded () != 0.0f)
	{
	}
	else
	{
		if ((E (G->self)->jump_flag < -300.0f) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) &&
		    (E (G->self)->health > 0.0f))
		{
			if (E (G->self)->watertype == qk::CONTENT_WATER)
			{
				qc::sound (G->self, qk::CHAN_BODY, qstr::player_h2ojump_wav, 1.0f, qk::ATTN_NORM);
			}
			else
			{
				if ((E (G->self)->jump_flag < -650.0f) && !crushCushion)
				{
					qc::T_Damage (G->self, G->world, G->world, 5.0f);
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land2_wav, 1.0f, qk::ATTN_NORM);
					game::self ().set (&qfields::deathtype, qstr::falling);
				}
				else
				{
					qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
					// QVR: a hard landing's thud is heard (vr_stealth.qc)
				}
			}
			if (E (G->self)->watertype != qk::CONTENT_WATER && (G->time - E (G->self)->stl_climb_time) > 0.5f)
			{
				qc::VR_Stealth_Noise (E (G->self)->origin,
				                      qbi::min_ (500.0f, (0.0f - E (G->self)->jump_flag) * 0.600000024f),
				                      G->self,
				                      qk::STL_N_STEP);
			}
			game::self ().set (&qfields::jump_flag, 0.0f);
		}
		// QVR: a soft landing counted once (the crush's gate, above)
	}
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) && (E (G->self)->jump_flag < 0.0f))
	{
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)))
	{
		game::self ().set (&qfields::jump_flag, E (G->self)->velocity.z);
	}
	qc::CheckPowerups (game::self ());
	qc::VR_FlatToolgun_Guard (G->self); // (ammosync: the flat toolgun gone from the hand another way: its kept weapon back)
	// his weapons as the variants he owns (every path does it: one missed, counted)
	qc::WeaponInst_OwnedSync (G->self, 1.0f);
	// an attachment brought to a gun snaps on; one pulled off (vr_attach.qc)
	qc::VR_Attach_Frame (G->self);
	qc::reloadFreeAttachFrame (G->self); // sysweap2: and a bayonet brought to a gun lying about (vr_reload.cpp)
	// AD support: AD's first frame, spawn targets and debuffs in an AD map (vr_ad_bridge.qc)
	qc::AD_PlayerPostThink ();
	// the ruleset's one megahealth rot a player (Copper's: vr_rules_numbers.qc)
	qc::VR_RN_PlayerFrame (game::self ());
	// QVR: a grappling gun whose hook is out drawn empty (vr_grapple.qc)
	qc::VR_Grapple_GunFrames (game::self ());
	// QVR: his running heard, his touch felt, how lit he is (vr_stealth.qc)
	qc::VR_Stealth_PlayerFrame ();
}

// client.qc:2567
void ClientConnect ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientConnect);
	qc::ClientInRankings ();
	game::bprint (E (G->self)->netname, qstr::entered_the_game_nl);
	game::self ().set (&qfields::suicide_count, 0.0f);
	game::self ().set (&qfields::ctf_killed, 0.0f);
	qc::SetMOTD (game::self ());
	if ((G->parm14 < 0.0f) && (G->teamplay > 0.0f))
	{
		if ((float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_USE_COLOR) != 0.0f)
		{
			// accept joining players color if legal
			game::self ().set (&qfields::steam, E (G->self)->team);
			// always reassign
		}
		else
		{
			game::self ().set (&qfields::steam, -50.0f);
		}
		qc::TeamCheckLock ();
	}
	if (G->intermission_running != 0.0f)
	{
		qc::ExitIntermission ();
	}
}

// client.qc:2611
void ClientDisconnect (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientDisconnect);
	qc::ClientDisconnected (self);
	if (G->gameover != 0.0f)
	{
		return;
	}
	if (qc::MGH_Active () != 0.0f)
	{
		self.set (&qfields::health, 0.0f);
	}
	qc::VR_Carry_Dead (self);
	game::bprint (self->netname, qstr::left_the_game_with, self->frags, qstr::frags_nl);
	qc::sound (self, qk::CHAN_BODY, qstr::player_tornoff2_wav, 1.0f, qk::ATTN_NONE);
	qc::set_suicide_frame (self);
}

// client.qc:2720
void ClientObituary (Ent self, Ent targ, Ent attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ClientObituary);
	// Keep the exact obituary chosen by the game, including its random variants.
	bool first = true;
	const auto announce = [&] (Str part)
	{
		VR_DeathNotice (part.c_str (), first);
		first = false;
		bi::bprint (part);
	};
	float rnum, sec, i, m, t, t1, t2;
	int t3 = I (80717); // (read before written on a path: the VM's slot)
	int deathstring, deathstring2, ow_a2, ow_b2, ternary, ternary_77512, ternary_77513, wname, ternary_77515,
	    ternary_77517, ternary_77518, ternary_77519, t0;
	glm::vec3 v0, v1;
	deathstring = qstr::empty.id ();
	deathstring2 = qstr::empty.id ();
	rnum = qbi::random ();
	if (QCPP_SEQ (E (targ)->classname, qstr::player))
	{
		qc::TeamResetCarrier (targ);
		if (QCPP_SEQ (E (attacker)->classname, qstr::teledeath))
		{
			announce (E (targ)->netname);
			announce (qstr::was_telefragged_by);
			announce (E (E (attacker)->owner)->netname);
			announce (qstr::nl);
			E (attacker)->owner.set (&qfields::frags, E (E (attacker)->owner)->frags + 1.0f);
			return;
		}
		if (QCPP_SEQ (E (attacker)->classname, qstr::teledeath2))
		{
			announce (qstr::satan_s_power_deflects);
			announce (E (targ)->netname);
			announce (qstr::s_telefrag_nl);
			targ.set (&qfields::frags, E (targ)->frags - 1.0f);
			return;
		}
		if (QCPP_SEQ (E (attacker)->classname, qstr::player))
		{
			if (targ == attacker)
			{
				t3 = QCPP_ADDRESS (attacker, fld::frags, 182973);
				QCPP_STOREP (t3, QI (E (attacker)->frags - 1.0f));
				announce (E (targ)->netname);
				// if(targ.weapon == WID_LIGHTNING && targ.waterlevel > 1)
				t0 = QI (E (targ)->weapon == 11.0f);
				if (t0)
				{
					t3 = QI (E (targ)->waterlevel > 1.0f);
				}
				if (QF (t0) && QF (t3))
				{
					announce (qstr::discharges_into_the_water_nl);
					return;
				}
				if (E (targ)->weapon == WID_GRENADE_LAUNCHER)
				{
					announce (qstr::tries_to_put_the_pin_back);
					return;
				}
				t0 = QI (G->teamplay != 0.0f);
				if (t0)
				{
					t0 = QI (E (targ)->team != E (targ)->steam);
				}
				if (G->teamplay && QF (t0))
				{
					if ((float)((int)qbi::cvar_hget (G->cvarh_gamecfg) & (int)qk::GAMECFG_ALLOW_CHG) != 0.0f)
					{
						announce (qstr::changed_teams_nl);
						return;
					}
					announce (qstr::tried_to_change_teams_nl);
					return;
				}
				if (rnum > 0.400000006f)
				{
					announce (qstr::becomes_bored_with_life_nl);
					return;
				}
				announce (qstr::checks_if_his_weapon_is_loaded);
				return;
			}
			t0 = QI (G->teamplay == 2.0f);
			if (t0)
			{
				t3 = QI (E (targ)->team > 0.0f);
			}
			t0 = QI (QF (t0) && QF (t3));
			if (t0)
			{
				t3 = QI (E (targ)->team == E (attacker)->team);
			}
			if (QF (t0) && QF (t3))
			{
				if (rnum < 0.25f)
				{
					deathstring = qstr::mows_down_a_teammate_nl.id ();
				}
				else if (rnum < 0.5f)
				{
					deathstring = qstr::checks_his_glasses_nl.id ();
				}
				else if (rnum < 0.75f)
				{
					deathstring = qstr::gets_a_frag_for_the_other.id ();
				}
				else
				{
					deathstring = qstr::loses_another_friend_nl.id ();
				}
				announce (E (attacker)->netname);
				announce (Str (deathstring));
				attacker.set (&qfields::frags, E (attacker)->frags - 1.0f);
				return;
			}
			if (G->teamplay == qk::TEAM_DMATCH_TAG)
			{
				qc::dmatch_score (self, targ, attacker);
			}
			else
			{
				attacker.set (&qfields::frags, E (attacker)->frags + 1.0f);
				qc::TeamAssists (targ, attacker);
			}
			if (G->empathyused == 1.0f)
			{
				announce (E (targ)->netname);
				t0 = QI (qbi::random () < 0.5f);
				if (t0)
				{
					announce (qstr::shares);
				}
				else
				{
					announce (qstr::feels);
				}
				announce (E (attacker)->netname);
				announce (qstr::s_pain_nl);
				return;
			}
			if (QCPP_SEQ (E (E (targ)->dmg_inflictor)->classname, qstr::proximity_grenade))
			{
				announce (E (targ)->netname);
				t0 = QI (qbi::random () < 0.5f);
				if (t0)
				{
					announce (qstr::got_too_friendly_with);
				}
				else
				{
					announce (qstr::did_the_rhumba_with);
				}
				announce (E (attacker)->netname);
				announce (qstr::s_bomb_nl);
				return;
			}
			rnum = E (attacker)->weapon;
			sec = (float)((int)E (attacker)->weaponflags & (int)qk::QVR_WPNFLAG_USE_SECONDARY_AMMO);
			// for(float i = 0; i < VR_OBIT_WEAPONS_N; i++)
			i = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(i < 12.0f))
					break;
				// vr_obit_weapon ow = VR_OBIT_WEAPONS[i];
				t0 = QI (i * 5.0f);
				v1.x = (F (OFS_RETURN) = F (g::VR_OBIT_WEAPONS_ + game::arrayIndex (QF (t0), 60)));
				v1.y = (F (OFS_RETURN) = F (g::VR_OBIT_WEAPONS_ + game::arrayIndex (QF (t0) + 1.0f, 60)));
				v1.z = (F (OFS_RETURN) = F (g::VR_OBIT_WEAPONS_ + game::arrayIndex (QF (t0) + 2.0f, 60)));
				t1 = (F (OFS_RETURN) = F (g::VR_OBIT_WEAPONS_ + game::arrayIndex (QF (t0) + 3.0f, 60)));
				t2 = (F (OFS_RETURN) = F (g::VR_OBIT_WEAPONS_ + game::arrayIndex (QF (t0) + 4.0f, 60)));
				v0 = v1;
				ow_a2 = QI (t1);
				ow_b2 = QI (t2);
				if (v0.x == rnum)
				{
					if (sec && QCPP_SNE (ow_a2, qstr::empty))
					{
						ternary = ow_a2;
					}
					else
					{
						ternary = QI (v0.y);
					}
					deathstring = ternary;
					if (sec && QCPP_SNE (ow_a2, qstr::empty))
					{
						ternary_77512 = ow_b2;
					}
					else
					{
						ternary_77512 = QI (v0.z);
					}
					deathstring2 = ternary_77512;
					break;
				}
				i = i + 1.0f;
			}
			// if((rnum == WID_GRENADE_LAUNCHER || rnum == WID_ROCKET_LAUNCHER) && targ.health < -40)
			t3 = QI (rnum == 10.0f);
			t0 = QI ((rnum == 8.0f) || QF (t3));
			if (t0)
			{
				t3 = QI (E (targ)->health < -40.0f);
			}
			if (QF (t0) && QF (t3))
			{
				deathstring = qstr::was_gibbed_by.id ();
				if (rnum == WID_GRENADE_LAUNCHER)
				{
					ternary_77513 = qstr::s_grenade_nl.id ();
				}
				else
				{
					ternary_77513 = qstr::s_rocket_nl.id ();
				}
				deathstring2 = ternary_77513;
				// else if(rnum == WID_LIGHTNING && !sec && attacker.waterlevel > 1)
			}
			else
			{
				t3 = QI (!sec);
				t0 = QI ((rnum == 11.0f) && QF (t3));
				if (t0)
				{
					t3 = QI (E (attacker)->waterlevel > 1.0f);
				}
				if (QF (t0) && QF (t3))
				{
					deathstring2 = qstr::s_discharge_nl.id ();
					achieve::discharge (attacker);
					// else if(rnum == WID_LASER_CANNON && random() >= 0.5) //MED
				}
				else
				{
					t0 = QI (rnum == 12.0f);
					if (t0)
					{
						t3 = QI (qbi::random () >= 0.5f);
					}
					if (QF (t0) && QF (t3))
					{
						deathstring = qstr::was_radiated_by.id ();
					}
					// QVR: a weapon not in VR_OBIT_WEAPONS
				}
			}
			if (QCPP_SEQ (deathstring, qstr::empty))
			{
				announce (E (targ)->netname);
				announce (qstr::was_killed_by);
				announce (E (attacker)->netname);
				if ((rnum >= 0.0f) && (rnum <= 31.0f))
				{
					t0 = QI (qc::WeaponNameOf (rnum, E (attacker)->weaponflags).bits ());
					ternary_77515 = t0;
				}
				else
				{
					ternary_77515 = qstr::empty.id ();
				}
				wname = ternary_77515;
				if (QI (QCPP_SNE (wname, qstr::empty)))
				{
					announce (qstr::s);
					announce (Str (wname));
				}
				announce (qstr::nl);
				return;
			}
			announce (E (targ)->netname);
			announce (Str (deathstring));
			announce (E (attacker)->netname);
			announce (Str (deathstring2));
			return;
		}
		// killed self
		targ.set (&qfields::frags, E (targ)->frags - 1.0f);
		rnum = E (targ)->watertype;
		announce (E (targ)->netname);
		if (QI (QCPP_SNE (E (attacker)->deathtype, I (616))))
		{
			announce (qstr::space);
			announce (E (attacker)->deathtype);
			announce (qstr::nl);
			return;
		}
		if ((float)((int)E (attacker)->flags & (int)qk::FL_MONSTER) != 0.0f)
		{
			// for(float m = 0; m < VR_OBIT_MONSTERS_N; m += 2)
			m = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(m < 48.0f))
					break;
				// if(attacker.classname == VR_OBIT_MONSTERS[m])
				t0 = E (attacker)->classname.id ();
				t0 = QI (QCPP_SEQ (t0, (I (OFS_RETURN) = I (g::VR_OBIT_MONSTERS_ + game::arrayIndex (m, 48)))));
				if (t0)
				{
					// bprint(VR_OBIT_MONSTERS[m + 1]);
					announce (Str (QI ((F (OFS_RETURN) = F (g::VR_OBIT_MONSTERS_ + game::arrayIndex (m + 1.0f, 48))))));
				}
				m = m + 2.0f;
			}
			if (QCPP_SEQ (E (attacker)->classname, qstr::monster_dog))
			{
				// (QVR: MG3's demo dog)
				if (E (attacker)->vr_mg3_mon != 0.0f)
				{
					ternary_77517 = qstr::was_blown_up_by_a_demo.id ();
				}
				else
				{
					ternary_77517 = qstr::was_mauled_by_a_rottweiler_nl.id ();
				}
				announce (Str (ternary_77517));
			}
			if (QCPP_SEQ (E (attacker)->classname, qstr::monster_ogre))
			{
				// (QVR: MG3's rocket ogre)
				if (E (attacker)->vr_mg3_mon != 0.0f)
				{
					ternary_77518 = qstr::rode_a_rocket_to_hell_nl.id ();
				}
				else
				{
					ternary_77518 = qstr::was_destroyed_by_an_ogre_nl.id ();
				}
				// (an armed one that was AD's: its own line, VR_HUM_Replace)
				if (E (attacker)->vr_ag != 0.0f && QCPP_SNE (E (attacker)->ad_deathstring, qstr::empty))
				{
					ternary_77518 = E (attacker)->ad_deathstring.id ();
				}
				announce (Str (ternary_77518));
			}
			// (QVR: MG3's and her eyes)
			t0 = QI (QCPP_SEQ (E (attacker)->classname, qstr::monster_oldone));
			if (!t0)
			{
				F (OFS_RETURN) = qc::MG3_Shub_Is (attacker);
			}
			t0 = QI (QF (t0) || F (OFS_RETURN));
			if (!t0)
			{
				F (OFS_RETURN) = qc::MG3_Shub_IsChild (attacker);
			}
			if (QF (t0) || F (OFS_RETURN))
			{
				announce (qstr::became_one_with_shub_niggurath_nl);
			}
			if (QCPP_SEQ (E (attacker)->classname, qstr::monster_shalrath))
			{
				// (QVR: its shove)
				if (E (attacker)->vr_eshove_striking != 0.0f)
				{
					ternary_77519 = qstr::was_swatted_by_a_vore_nl.id ();
				}
				else
				{
					ternary_77519 = qstr::was_exploded_by_a_vore_nl.id ();
				}
				announce (Str (ternary_77519));
			}
			if (QCPP_SEQ (E (attacker)->classname, qstr::monster_tarbaby))
			{
				if (E (attacker)->mg3_slimekin != 0.0f)
				{
					// (Dawn of the Machine's slime: $mg3_qc_obit_slime)
					announce (qstr::was_slimed_nl);
				}
				else
				{
					announce (qstr::was_slimed_by_a_spawn_nl);
					// ROGUE
				}
			}
			if (QCPP_SEQ (E (attacker)->classname, qstr::monster_lava_man))
			{
				if (E (attacker)->mg3_lavaman != 0.0f)
				{
					// (Dawn of the Machine's: $mg3_qc_obit_lavaman)
					announce (qstr::was_burned_to_a_crisp_nl);
					return;
				}
				announce (qstr::fries_in_hephaestus_fury_nl);
			}
			return;
		}
		if (QCPP_SEQ (E (attacker)->classname, qstr::explo_box))
		{
			announce (qstr::blew_up_nl);
			return;
		}
		if ((E (attacker)->solid == qk::SOLID_BSP) && (attacker != G->world))
		{
			announce (qstr::was_squished_nl);
			return;
		}
		if (QCPP_SEQ (E (targ)->deathtype, qstr::falling))
		{
			targ.set (&qfields::deathtype, qstr::empty);
			announce (qstr::fell_to_his_death_nl);
			return;
		}
		// for(float t = 0; t < VR_OBIT_TRAPS_N; t += 2)
		t = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(t < 18.0f))
				break;
			// if(attacker.classname == VR_OBIT_TRAPS[t])
			t0 = E (attacker)->classname.id ();
			t0 = QI (QCPP_SEQ (t0, I (g::VR_OBIT_TRAPS_ + game::arrayIndex (t, 18))));
			if (t0)
			{
				// bprint(VR_OBIT_TRAPS[t + 1]);
				announce (Str (QI (F (g::VR_OBIT_TRAPS_ + game::arrayIndex (t + 1.0f, 18)))));
				return;
			}
			t = t + 2.0f;
		}
		// HONEY
		if (QCPP_SEQ (E (attacker)->classname, qstr::trigger_deathpit))
		{
			if (QI (QCPP_SNE (E (attacker)->message, I (616))))
			{
				announce (E (attacker)->message);
			}
			else
			{
				announce (qstr::fell_into_a_deep_and_dark);
			}
			announce (qstr::nl);
			return;
		}
		if (QCPP_SEQ (E (attacker)->classname, qstr::vengeance))
		{
			targ.set (&qfields::frags, E (targ)->frags + 1.0f);
			announce (qstr::was_purged_by_the_vengeance_sphere);
			return;
		}
		if (QCPP_SEQ (E (attacker)->classname, qstr::power_shield))
		{
			targ.set (&qfields::frags, E (targ)->frags + 1.0f);
			E (attacker)->owner.set (&qfields::frags, E (E (attacker)->owner)->frags + 1.0f);
			// PGM
			qc::TeamAssists (targ, E (attacker)->owner);
			deathstring = qstr::was_smashed_by.id ();
			deathstring2 = qstr::nl.id ();
			announce (Str (deathstring));
			announce (E (E (attacker)->owner)->netname);
			announce (Str (deathstring2));
			return;
		}
		rnum = E (targ)->watertype;
		if (rnum == -3.0f)
		{
			t0 = QI (qbi::random () < 0.5f);
			if (t0)
			{
				announce (qstr::sleeps_with_the_fishes_nl);
				return;
			}
			announce (qstr::sucks_it_down_nl);
			return;
		}
		if (rnum == -4.0f)
		{
			t0 = QI (qbi::random () < 0.5f);
			if (t0)
			{
				announce (qstr::gulped_a_load_of_slime_nl);
				return;
			}
			announce (qstr::can_t_exist_on_slime_alone);
			return;
		}
		if (rnum == -5.0f)
		{
			if (E (targ)->health < -15.0f)
			{
				announce (qstr::burst_into_flames_nl);
				return;
			}
			t0 = QI (qbi::random () < 0.5f);
			if (t0)
			{
				announce (qstr::turned_into_hot_slag_nl);
				return;
			}
			announce (qstr::visits_the_volcano_god_nl);
			return;
		}
		if (QCPP_SEQ (E (targ)->deathtype, qstr::falling))
		{
			targ.set (&qfields::deathtype, qstr::empty);
			announce (qstr::fell_to_his_death_nl);
			return;
		}
		announce (qstr::died_nl);
	}
}

// client.qc:3051
void DoMainHandMeleeImpl (Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoMainHandMeleeImpl);
	if (QCPP_SNE (xSound, qstr::empty) && (G->time >= E (G->self)->mainhand_melee_attack_finished))
	{
		qc::sound (G->self, qk::CHAN_WEAPON, xSound, 1.0f, qk::ATTN_NORM);
	}
	QCALLD (xWpnFn, qk::cVR_MainHand);
}

// client.qc:3061
float DoMainHandMelee (float xWpnId, Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoMainHandMelee);
	if (E (G->self)->weapon == xWpnId)
	{
		qc::DoMainHandMeleeImpl (xSound, xWpnFn);
		return 1.0f;
	}
	return 0.0f;
}

// client.qc:3072
void DoOffHandMeleeImpl (Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoOffHandMeleeImpl);
	if (QCPP_SNE (xSound, qstr::empty) && (G->time >= E (G->self)->offhand_melee_attack_finished))
	{
		qc::sound (G->self, qk::CHAN_WEAPON2, xSound, 1.0f, qk::ATTN_NORM);
	}
	QCALLD (xWpnFn, qk::cVR_OffHand);
}

// client.qc:3082
float DoOffHandMelee (float xWpnId, Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoOffHandMelee);
	if (E (G->self)->weapon2 == xWpnId)
	{
		qc::DoOffHandMeleeImpl (xSound, xWpnFn);
		return 1.0f;
	}
	return 0.0f;
}

// client.qc:3093
void DoXHandMeleeImpl (float xHand, Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoXHandMeleeImpl);
	if (xHand == qk::cVR_MainHand)
	{
		qc::DoMainHandMeleeImpl (xSound, xWpnFn);
		return;
	}
	if (xHand == qk::cVR_OffHand)
	{
		qc::DoOffHandMeleeImpl (xSound, xWpnFn);
		return;
	}
	game::bprint (qstr::doxhandmeleeimpl_invalid_hand, xHand, qstr::quote);
}

// client.qc:3103
float DoXHandMelee (float xHand, float xWpnId, Str xSound, game::Fn xWpnFn)
{
	QCPP_VM ();
	const FnFrame frame (fnum::DoXHandMelee);
	if (xHand == qk::cVR_MainHand)
	{
		return qc::DoMainHandMelee (xWpnId, xSound, xWpnFn);
	}
	if (xHand == qk::cVR_OffHand)
	{
		return qc::DoOffHandMelee (xWpnId, xSound, xWpnFn);
	}
	game::bprint (qstr::doxhandmelee_invalid_hand, xHand, qstr::quote);
	return 0.0f;
}

// client.qc:3123
void VR_Melee_Deal (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_Deal);
	int b = qc::VR_Blow (game::self (), xHand).ofs ();
	if (qc::VR_Skewer_GoesBy (game::self (), xHand, Ent (b)) != 0.0f)
	{
		return;
	}
	// (a gib on the blade where it met it)
	qc::VR_Skewer_SwingHit (game::self (), xHand, Ent (b));
	// (it may stay in: vr_embedhold.qc)
	qc::VR_Embed_Blow (game::self (),
	                   xHand,
	                   Ent (b),
	                   E (b)->mh_c_ent,
	                   E (b)->mh_c_pos,
	                   E (b)->mh_c_dir,
	                   E (b)->mh_speed,
	                   E (b)->mh_kind);
	float t5 = E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand);
	float spent = (E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) + t5;
	float t4 = spent != 0.0f;
	if (QI (t4))
	{
		t5 = E (b)->mh_hit_ent.bits ();
		t4 = E (b)->mh_c_ent.ofs () != QI (t5);
	}
	if (spent && t4)
	{
		qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 0.0f);
	}
	if (E (E (b)->mh_c_ent)->vr_gib != 0.0f)
	{
		t4 = !qc::VR_Skewer_Blow (game::self (),
		                          xHand,
		                          Ent (b),
		                          E (b)->mh_c_ent,
		                          E (b)->mh_c_pos,
		                          E (b)->mh_c_dir,
		                          E (b)->mh_speed,
		                          E (b)->mh_kind);
		if (QI (t4))
		{
			t5 = qc::VR_Blow_Strikable (game::self (), E (b)->mh_c_ent);
			if (!(t5 != 0.0f))
			{
				F (OFS_RETURN) = qc::VR_SmallGib_BlowBursts (E (b)->mh_c_ent);
			}
			t5 = t5 || F (OFS_RETURN);
		}
		if (t4 && t5)
		{
			qc::VR_Gib_Blow (game::self (), xHand, E (b)->mh_c_ent, E (b)->mh_speed, E (b)->mh_c_pos, E (b)->mh_c_dir);
		}
	}
	else
	{
		if (qc::VR_Melee_CorpseTarget (E (b)->mh_c_ent) != 0.0f)
		{
			float blunt = (E (b)->mh_kind == qk::VR_MKIND_POMMEL) ||
			              ((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
			                 (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SWORD) &&
			               qc::VR_ADMelee_Blunt (qc::VR_ADMelee_Kind (
			                   (E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
			                   (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand)))));
			qc::VR_Corpse_Struck (xHand, E (b)->mh_c_ent, E (b)->mh_c_pos, E (b)->mh_c_dir, E (b)->mh_speed, blunt);
			qc::VRSetMeleeHitSoundPlayed (game::self (), xHand, 1.0f);
		}
		else
		{
			qc::VR_Hit_Begin (qk::QVR_HITKIND_MELEE, xHand, glm::vec3 (0.0f, 0.0f, 0.0f), glm::vec3 (0.0f, 0.0f, 0.0f));
			// its own sound (VR_Melee_HitSound)
			// AD support: a hammer, a mace (vr_ad_guns_defs.qc)
			G->vr_melee_blunt = (E (b)->mh_kind == qk::VR_MKIND_POMMEL) ||
			                    ((((E (G->self)->weapon * (xHand != qk::cVR_OffHand)) +
			                       (E (G->self)->weapon2 * (xHand == qk::cVR_OffHand))) == WID_SWORD) &&
			                     qc::VR_ADMelee_Blunt (qc::VR_ADMelee_Kind (
			                         (E (G->self)->weaponflags * (xHand != qk::cVR_OffHand)) +
			                         (E (G->self)->weaponflags2 * (xHand == qk::cVR_OffHand)))));
			// a slap's sound, no blood or gore (W_FistMelee, vr_smallgibs.qc)
			G->vr_melee_slap = E (b)->mh_kind == qk::VR_MKIND_SLAP;
			// where small gibs are torn out (vr_smallgibs.qc)
			G->vr_sgib_at = E (b)->mh_c_pos;
			// a prop it breaks by the impact rule (T_Damage_VRMelee, VR_Prop_BlowDamage)
			G->vr_melee_blowhand = xHand + 1.0f;
			if (qc::VR_PoleHeld (game::self (), xHand) != 0.0f)
			{
				qc::DoXHandMeleeImpl (xHand, qstr::empty, game::Fn (fnum::VR_PoleMelee));
				// else if(!DoXHandMelee(xHand, WID_FIST, "", W_FistMelee))
			}
			else
			{
				if (!QI (qc::DoXHandMelee (xHand, 0.0f, qstr::empty, game::Fn (fnum::W_FistMelee))))
				{
					// if(!DoXHandMelee(xHand, WID_AXE, "", W_FireAxe))
					if (!QI (qc::DoXHandMelee (xHand, 2.0f, qstr::empty, game::Fn (fnum::W_FireAxe))))
					{
						// if(!DoXHandMelee(xHand, WID_MJOLNIR, "", HIP_FireMjolnir))
						if (!QI (qc::DoXHandMelee (xHand, 3.0f, qstr::empty, game::Fn (fnum::HIP_FireMjolnir))))
						{
							// if(!DoXHandMelee(xHand, WID_SWORD, "", W_SwordMelee))
							if (!QI (qc::DoXHandMelee (xHand, 13.0f, qstr::empty, game::Fn (fnum::W_SwordMelee))))
							{
								// if(!DoXHandMelee(xHand, WID_CHAINSAW, "", W_ChainsawMelee))
								if (!QI (qc::DoXHandMelee (xHand, 14.0f, qstr::empty, game::Fn (fnum::W_ChainsawMelee))))
								{
									// if(!DoXHandMelee(xHand, WID_CROWBAR, "", W_CrowbarMelee))
									if (!QI (qc::DoXHandMelee (xHand, 17.0f, qstr::empty, game::Fn (fnum::W_CrowbarMelee))))
									{
										// if(!DoXHandMelee(xHand, WID_SUPERAXE, "", W_SuperAxeMelee)) // vr_mg3_weapons.qc
										if (!QI (qc::DoXHandMelee (xHand, 18.0f, qstr::empty, game::Fn (fnum::W_SuperAxeMelee))))
										{
											qc::DoXHandMeleeImpl (xHand, qstr::empty, game::Fn (fnum::W_GunMelee));
										}
									}
								}
							}
						}
					}
				}
			}
			G->vr_melee_blowhand = 0.0f;
			G->vr_melee_blunt = 0.0f;
			G->vr_melee_slap = 0.0f;
			G->vr_sgib_at = glm::vec3 (0.0f, 0.0f, 0.0f);
			qc::VR_Hit_End ();
		}
	}
	if (((E (G->self)->melee_hit_sound_played * (xHand != qk::cVR_OffHand)) +
	     (E (G->self)->offhand_melee_hit_sound_played * (xHand == qk::cVR_OffHand))) != 0.0f)
	{
		qc::VR_Melee_Landed (game::self (), xHand);
	}
}

// client.qc:3197
void VR_Melee_DealAll (float xHand)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Melee_DealAll);
	float t90;
	qc::VR_Melee_Deal (xHand);
	// for(more = 0; (more < VR_MELEE_MULTI_LIST + 1) && VR_Melee_StrikeMore(xHand); ++more)
	float more = 0.0f;
	while (frame.turn ())
	{
		bool t0 = more < 9.0f;
		if (t0)
		{
			t90 = qc::VR_Melee_StrikeMore (game::self (), xHand);
		}
		if (!(t0 && t90))
			break;
		qc::VR_Melee_Deal (xHand);
		more = more + 1.0f;
	}
}

// client.qc:3208
void PlayerVRMeleeImpl (float xHand, float xInMelee, int xOutMeleeAttackFinished, int xOutInMelee, int)
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMeleeImpl);
	if ((qc::VR_HandLinesKept (G->self) &&
	     (G->time >= xInMelee || qc::VR_Melee_Multi (Ent (QI (qc::VR_Blow (game::self (), xHand).bits ()))))) &&
	    qc::VR_Melee_Strike (xHand))
	{
		qc::VR_Melee_DealAll (xHand);
		qc::VR_Embed_BlowsDone (xHand);
		QCPP_STOREP (xOutMeleeAttackFinished, QI (G->time + 0.100000001f));
		QCPP_STOREP (xOutInMelee, QI (G->time + 0.0199999996f));
	}
	qc::VR_Embed_WaitFrame (xHand);
	// an empty hand not striking catches a grenade in flight (vr_grenade.qc)
	qc::VR_Grenade_CatchCheck (xHand, Ent (QI (qc::VR_Blow (game::self (), xHand).bits ())));
	// batting swings (less than a blow) bat enemy projectiles back
	qc::VR_Deflect (xHand, Ent (QI (qc::VR_Blow (game::self (), xHand).bits ())));
}

// client.qc:3237
float VR_Headbutt_Reaches (Ent e, glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Reaches);
	return float (bi::hitmodel_segment (e, xHead, xHead + (xDir * 22.0f), 6.0f, qk::HITCLASS_MELEE) >= 0.0f);
}

// client.qc:3245
Ent VR_Headbutt_Target (Ent self, glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Target);
	float lc = bi::lagcompbegin (self);
	int e = qc::VR_Headbutt_TargetNow (self, xHead, xDir).ofs ();
	if (lc != 0.0f)
	{
		bi::lagcompend ();
	}
	return Ent (e);
}

// client.qc:3256
Ent VR_Headbutt_TargetNow (Ent self, glm::vec3 xHead, glm::vec3 xDir)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_TargetNow);
	float t2 = F (80750); // (read before written on a path: the VM's slot)
	int best = G->world.ofs ();
	float bestDist = 99999.0f;
	RadiusList inRange (xHead + (xDir * 14.0f), 30.0f);
	int e = inRange.next ();
	while (frame.turn () && e)
	{
		float t1 = E (e)->takedamage;
		bool t0 = (e != self.ofs ()) && t1;
		if (t0)
		{
			t1 = E (e)->health > 0.0f;
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = E (e)->solid != qk::SOLID_NOT;
		}
		t0 = t0 && t1;
		if (t0)
		{
			t1 = !bi::isragdoll (Ent (e)) || qc::VR_Headbutt_Reaches (Ent (e), xHead, xDir);
		}
		if (t0 && t1)
		{
			glm::vec3 nearest = E (e)->origin + ((E (e)->mins + E (e)->maxs) * 0.5f);
			glm::vec3 to = nearest - xHead;
			float d = qbi::vlen (to);
			t0 = d < bestDist;
			if (t0)
			{
				t1 = d < 16.0f;
				if (!QI (t1))
				{
					t2 = qdot (qbi::normalize (to), xDir);
					t2 = t2 > 0.300000012f;
				}
				t1 = t1 || t2;
			}
			if (t0 && t1)
			{
				best = e;
				bestDist = d;
			}
		}
		e = inRange.next ();
	}
	return Ent (best);
}

// client.qc:3282
void VR_Headbutt_Hit (float xThreshold)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_Headbutt_Hit);
	float dmg, t0, t1;
	int victim, ternary;
	glm::vec3 dir, head, at;
	dir = qbi::normalize (E (G->self)->headbutt_max_vec);
	t0 = qbi::vlen (E (G->self)->headbutt_max_vec) / xThreshold;
	t0 = qbi::min_ (3.0f, t0);
	dmg = t0 * qbi::cvar_hget (G->cvarh_vr_headbutt_damage);
	head = qc::VRGetHeadPos (G->self);
	victim = qc::VR_Headbutt_Target (game::self (), head, dir).ofs ();
	if (victim == G->world.ofs ())
	{
		bi::traceline (head, head + (dir * 22.0f), 0.0f, G->self);
		if (G->trace_fraction == 1.0f)
		{
			return;
		}
		victim = G->trace_ent.ofs ();
		at = G->trace_endpos;
		t0 = bi::isragdoll (Ent (victim));
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = !qc::VR_Headbutt_Reaches (Ent (victim), head, dir);
		}
		if (!(t0 && t1))
			goto s183950;
		// (its box, not its body)
		return;
	}
	at = head + (dir * 12.0f);
s183950:
	game::self ().set (&qfields::in_headbutt, 0.0f);
	game::self ().set (&qfields::headbutt_start_time, G->time + 0.400000006f);
	if (E (victim)->takedamage != 0.0f)
	{
		ternary = E (victim)->classname.id ();
	}
	else
	{
		ternary = qstr::a_wall.id ();
	}
	F (OFS_RETURN) = qbi::vlen (E (G->self)->headbutt_max_vec);
	qc::VR_Melee_Event (Str (QI (bi::sprintf (qstr::headbutt_s_2f_m_s, ternary, F (OFS_RETURN)).bits ())));
	qc::VR_SoundVaried (G->self, qk::CHAN_OTHER, qstr::fisthit_wav, 1.0f, qk::ATTN_NORM);
	qc::VR_Blunt_HitLayer (G->self, qk::CHAN_AUTO, Ent (victim));
	qc::VRGunHaptic (game::self (), qk::cVR_OffHand, 0.150000006f, 100.0f, 1.0f);
	qc::VRGunHaptic (game::self (), qk::cVR_MainHand, 0.150000006f, 100.0f, 1.0f);
	if (E (victim)->takedamage != 0.0f)
	{
		Ent (victim).set (&qfields::axhitme, 1.0f);
		qc::VR_HitBloodSplash (Ent (victim), at, dmg);
		qc::VR_Hit_Begin (qk::QVR_HITKIND_HEADBUTT, -1.0f, at, dir);
		qc::T_Damage_VRMelee (Ent (victim), G->self, G->self, dmg);
		qc::VR_Hit_End ();
		return;
	}
	// a wall: dust, and it hurts a little
	qc::BroadcastGunshotEffect (at);
	qc::PainSound (game::self ());
}

// client.qc:3331
void PlayerVRMeleeHeadbutt ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMeleeHeadbutt);
	float t1 = F (80749); // (read before written on a path: the VM's slot)
	float t0 = !qbi::cvar_hget (G->cvarh_vr_headbutt);
	if (!QI (t0))
	{
		t1 = !E (G->self)->ishuman;
	}
	t0 = t0 || t1;
	if (!QI (t0))
	{
		t1 = E (G->self)->health <= 0.0f;
	}
	if ((t0 || t1) || qc::VR_FlatPlay (G->self))
	{
		game::self ().set (&qfields::in_headbutt, 0.0f);
		return;
	}
	float threshold = qbi::max_ (0.300000012f, qbi::cvar_hget (G->cvarh_vr_headbutt_speed));
	float speed = qbi::vlen (E (G->self)->headvel);
	t0 = speed >= threshold;
	if (QI (t0))
	{
		t1 = G->time >= E (G->self)->headbutt_start_time;
	}
	t0 = t0 && t1;
	if (QI (t0))
	{
		glm::vec3 v0 = E (G->self)->headvel;
		t1 = qdot (v0, qc::VRForwardOf (E (G->self)->v_angle));
		t1 = (t1 / speed) > 0.200000003f;
	}
	if (t0 && t1)
	{
		if (!QI (E (G->self)->in_headbutt))
		{
			game::self ().set (&qfields::in_headbutt, 1.0f);
			game::self ().set (&qfields::headbutt_max_vec, E (G->self)->headvel);
			// VR_SoundVaried(self, CHAN_OTHER, "knight/sword1.wav", 1.0, ATTN_NORM); // (the swing's swish, hit or miss)
			qc::VR_SoundVaried (G->self, qk::CHAN_OTHER, qstr::knight_sword1_wav, 1.0f, qk::ATTN_NORM);
		}
		else
		{
			if (qbi::vlen (E (G->self)->headbutt_max_vec) < speed)
			{
				game::self ().set (&qfields::headbutt_max_vec, E (G->self)->headvel);
			}
		}
		glm::vec3 head = qc::VRGetHeadPos (G->self);
		int close = qc::VR_Headbutt_Target (game::self (), head, qbi::normalize (E (G->self)->headvel)).ofs ();
		if (close != G->world.ofs () &&
		    qbi::vlen ((E (close)->origin + ((E (close)->mins + E (close)->maxs) * 0.5f)) - head) < 20.0f)
		{
			qc::VR_Headbutt_Hit (threshold);
		}
		return;
	}
	if (!E (G->self)->in_headbutt || speed >= (threshold * 0.699999988f))
	{
		return;
	}
	game::self ().set (&qfields::in_headbutt, 0.0f);
	game::self ().set (&qfields::headbutt_start_time, G->time + 0.400000006f);
	qc::VR_Headbutt_Hit (threshold);
}

// client.qc:3382
void PlayerVRMelee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::PlayerVRMelee);
	qc::PlayerVRMeleeHeadbutt ();
	qc::VR_Heartbeat (game::self ());
	// both hands' new poses (vr_melee.qc)
	qc::VR_Melee_Frame ();
	// the blades in a flame heat, in water cool (vr_hotblade.qc)
	qc::VR_HotBlade_Frame (game::self ());
	// your two weapons meeting fast: sparks and a sound by their materials (vr_ownclash.qc)
	qc::VR_Clash_Frame (game::self ());
	// a held weapon touching a wall button presses it, all of it (buttons.qc)
	qc::VR_Buttons_WeaponFrame ();
	qc::VR_Buttons_FeetFrame (game::self ());
	// a gib held in one hand struck by the other (vr_carry.qc)
	qc::VR_Gib_HeldFrame ();
	qc::VR_Bash ();
	// running into a monster in a guard or a shove (the ragdoll triggers' Tackles)
	qc::VR_KdTrig_Tackle ();
	int t0 = QCPP_ADDRESS (G->self, fld::mainhand_melee_attack_finished, 184121);
	int t1 = QCPP_ADDRESS (G->self, fld::in_melee, 184122);
	int t2 = QCPP_ADDRESS (G->self, fld::melee_hit_sound_played, 184123);
	qc::PlayerVRMeleeImpl (1.0f, E (G->self)->in_melee, t0, t1, t2);
	t0 = QCPP_ADDRESS (G->self, fld::offhand_melee_attack_finished, 184130);
	t1 = QCPP_ADDRESS (G->self, fld::offhand_in_melee, 184131);
	t2 = QCPP_ADDRESS (G->self, fld::offhand_melee_hit_sound_played, 184132);
	qc::PlayerVRMeleeImpl (0.0f, E (G->self)->offhand_in_melee, t0, t1, t2);
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
