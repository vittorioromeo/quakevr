// ad_client.cpp -- the game code of QuakeC's ad/ad_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_client.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_misc.h"
#include "decls/ad_player.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_client.h"
#include "game_fields.h"
#include "game_ent.h"
#include "../vr_radiuslist.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int ad_air_finished = 3049;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int angles_z = 21;
constexpr int ad_jumptimer = 3534;
constexpr int ad_jumptouch = 3533;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
constexpr int ad_pain_finished = 3035;
constexpr int frags = 49;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_SetNewParms = 10409;
constexpr int ad_DecodeWorldParms = 10411;
constexpr int ad_SyncModInventory = 10412;
constexpr int ad_DecodeLevelParms = 10413;
constexpr int ad_GotoNextMap = 10414;
constexpr int ad_NextLevel = 10415;
constexpr int ad_CheckRules = 10416;
constexpr int ad_SetupSpawnCoopLocations = 10417;
constexpr int ad_SelectSpawnPoint = 10418;
constexpr int ad_PutClientInServer = 10419;
constexpr int ad_Client_LadderSounds = 10420;
constexpr int ad_PlayerPreThink = 10421;
constexpr int ad_PlayerPostThink = 10422;
constexpr int ad_PlayerJump = 10423;
constexpr int ad_WaterMove = 10424;
constexpr int ad_CheckWaterJump = 10425;
constexpr int ad_ClientRespawn = 10426;
constexpr int ad_ClientDeath = 10427;
constexpr int ad_ClientObituary = 10431;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm accepts {56626}; // " accepts "
constexpr game::StrImm ammo_cells {67866}; // "........ Ammo Cells ("
constexpr game::StrImm ammo_rockets {67865}; // "........ Ammo Rockets ("
constexpr game::StrImm ammo_shells {67863}; // "........ Ammo Shells ("
constexpr game::StrImm ammo_spikes {67864}; // "........ Ammo Spikes ("
constexpr game::StrImm ate_2_loads_of {56618}; // " ate 2 loads of "
constexpr game::StrImm ate_a_lavaball_nl {56609}; // " ate a lavaball\n"
constexpr game::StrImm becomes_bored_with_life_nl {56637}; // " becomes bored with life\n"
constexpr game::StrImm bled_to_death_nl {67911}; // " bled to death\n"
constexpr game::StrImm blew_up_nl {56668}; // " blew up\n"
constexpr game::StrImm burst_into_flames_nl {56682}; // " burst into flames\n"
constexpr game::StrImm can_t_exist_on_slime_alone {56680}; // " can't exist on slime alone\n"
constexpr game::StrImm cannot_resurrect_evil_mode_nl {67900}; // "Cannot resurrect EVIL mode!?!\n"
constexpr game::StrImm checks_his_glasses_nl {56640}; // " checks his glasses\n"
constexpr game::StrImm chewed_on {56616}; // " chewed on "
constexpr game::StrImm decode_level_parms_nl {67885}; // "........ Decode (Level) Parms\n"
constexpr game::StrImm decode_worldspawn_inv_parms_nl {67848}; // "........ Decode Worldspawn Inv Parms\n"
constexpr game::StrImm developer_only_start_nl {67890}; // ".............. Developer only start!\n"
constexpr game::StrImm did_not_stick_around_nl {67905}; // " did not stick around\n"
constexpr game::StrImm discharges_into_the_water_nl {56633}; // " discharges into the water.\n"
constexpr game::StrImm e1m1 {56156}; // "e1m1"
constexpr game::StrImm e2m1 {56556}; // "e2m1"
constexpr game::StrImm e3m1 {56557}; // "e3m1"
constexpr game::StrImm e4m1 {56558}; // "e4m1"
constexpr game::StrImm eats {56622}; // " eats "
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm falling {56575}; // "falling"
constexpr game::StrImm fc {67894}; // ".......... FC ("
constexpr game::StrImm fell_to_his_death_nl {56670}; // " fell to his death\n"
constexpr game::StrImm fraglimit {51093}; // "fraglimit"
constexpr game::StrImm gets_a_frag_for_the_other {56641}; // " gets a frag for the other team\n"
constexpr game::StrImm gl {67855}; // "GL "
constexpr game::StrImm green_armor {67868}; // "........ Green Armor ("
constexpr game::StrImm gulped_a_load_of_slime_nl {56679}; // " gulped a load of slime\n"
constexpr game::StrImm info_player_coop {55342}; // "info_player_coop"
constexpr game::StrImm info_player_deathmatch {56544}; // "info_player_deathmatch"
constexpr game::StrImm info_player_start {56503}; // "info_player_start"
constexpr game::StrImm info_player_start2 {56550}; // "info_player_start2"
constexpr game::StrImm info_player_startdev {67889}; // "info_player_startdev"
constexpr game::StrImm inventory_adding_axe_upgrade_nl {67874}; // "........ Inventory adding Axe Upgrade\n"
constexpr game::StrImm inventory_adding_grapple_hook_nl {67878}; // "........ Inventory adding Grapple Hook\n"
constexpr game::StrImm inventory_adding_lg_upgrade_nl {67884}; // "........ Inventory adding LG Upgrade\n"
constexpr game::StrImm inventory_adding_ssg_upgrade_nl {67881}; // "........ Inventory adding SSG Upgrade\n"
constexpr game::StrImm is_dead_jim_nl {67914}; // " is dead Jim!\n"
constexpr game::StrImm is_too_evil_to_live_again {67912}; // " is too EVIL to live again!\n"
constexpr game::StrImm lg {67857}; // "LG "
constexpr game::StrImm live_map_variables_detected_nl {67843}; // "........ LIVE Map Variables Detected\n"
constexpr game::StrImm loadingevil {67899}; // "loadingevil"
constexpr game::StrImm loses_another_friend_nl {56642}; // " loses another friend\n"
constexpr game::StrImm maps_start_bsp {53881}; // "maps/start.bsp"
constexpr game::StrImm max_health {67862}; // "........ Max Health ("
constexpr game::StrImm min_health {67861}; // "........ Min Health ("
constexpr game::StrImm misc_outwater_wav {56564}; // "misc/outwater.wav"
constexpr game::StrImm misc_water1_wav {56559}; // "misc/water1.wav"
constexpr game::StrImm misc_water2_wav {56560}; // "misc/water2.wav"
constexpr game::StrImm missing_info_player_start_nl {67892}; // ".............. missing info_player_start!\n"
constexpr game::StrImm mows_down_a_teammate_nl {56639}; // " mows down a teammate\n"
constexpr game::StrImm ng {67853}; // "NG "
constexpr game::StrImm nl {62831}; // ")\n"
constexpr game::StrImm nl_2 {53510}; // "\n"
constexpr game::StrImm nl_r_wateralpha {67901}; // "\nr_wateralpha "
constexpr game::StrImm no_axe_start_detected_nl {67849}; // "........ No Axe start detected\n"
constexpr game::StrImm player {53483}; // "player"
constexpr game::StrImm player_gasp1_wav {54521}; // "player/gasp1.wav"
constexpr game::StrImm player_gasp2_wav {54522}; // "player/gasp2.wav"
constexpr game::StrImm player_h2ojump_wav {56590}; // "player/h2ojump.wav"
constexpr game::StrImm player_inh2o_wav {56566}; // "player/inh2o.wav"
constexpr game::StrImm player_inlava_wav {56565}; // "player/inlava.wav"
constexpr game::StrImm player_land2_wav {56591}; // "player/land2.wav"
constexpr game::StrImm player_land_wav {53912}; // "player/land.wav"
constexpr game::StrImm player_slimbrn2_wav {56567}; // "player/slimbrn2.wav"
constexpr game::StrImm pr_checkextension {67897}; // "pr_checkextension"
constexpr game::StrImm putclientinserver_nl {67893}; // "........ PutClientInServer\n"
constexpr game::StrImm r_wateralpha {51096}; // "r_wateralpha"
constexpr game::StrImm reading_map_variables_nl {67886}; // "........ Reading Map Variables\n"
constexpr game::StrImm red_armor {67870}; // "........ Red Armor ("
constexpr game::StrImm registered {51097}; // "registered"
constexpr game::StrImm removing_grapple_hook_nl {67873}; // "........ Removing Grapple Hook!\n"
constexpr game::StrImm removing_shadow_axe_nl {67877}; // "........ Removing Shadow Axe!\n"
constexpr game::StrImm reset_health {67859}; // "........ Reset Health ("
constexpr game::StrImm resetting_map_variables_nl {67844}; // "........ RESETTING Map Variables\n"
constexpr game::StrImm restart_nl {56537}; // "restart\n"
constexpr game::StrImm rides {56624}; // " rides "
constexpr game::StrImm rl {67856}; // "RL "
constexpr game::StrImm s_boomstick_nl {56617}; // "'s boomstick\n"
constexpr game::StrImm s_buckshot_nl {56619}; // "'s buckshot\n"
constexpr game::StrImm s_discharge_nl {56652}; // "'s discharge\n"
constexpr game::StrImm s_grenade_nl {56651}; // "'s grenade\n"
constexpr game::StrImm s_pineapple_nl {56623}; // "'s pineapple\n"
constexpr game::StrImm s_rocket_nl {56625}; // "'s rocket\n"
constexpr game::StrImm s_shaft_nl {56627}; // "'s shaft\n"
constexpr game::StrImm s_telefrag_nl {56632}; // "'s telefrag\n"
constexpr game::StrImm samelevel {51098}; // "samelevel"
constexpr game::StrImm satan_s_power_deflects {56631}; // "Satan's power deflects "
constexpr game::StrImm save_game_found_nl {67896}; // ") Save Game Found!\n"
constexpr game::StrImm setnewparms_nl {67842}; // "........ SetNewParms\n"
constexpr game::StrImm sg {67851}; // "SG "
constexpr game::StrImm skill_4_death_detected_nl {67895}; // ") Skill 4 death detected!\n"
constexpr game::StrImm sleeps_with_the_fishes_nl {56677}; // " sleeps with the fishes\n"
constexpr game::StrImm sliding_unbreakable_obj_at {67903}; // "[SLIDING] Unbreakable obj at "
constexpr game::StrImm sng {67854}; // "SNG "
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm spawn_locations_found {67887}; // "...... Spawn locations found ("
constexpr game::StrImm spawn_locations_missing_nl {67888}; // "...... Spawn locations Missing!\n"
constexpr game::StrImm ssg {67852}; // "SSG "
constexpr game::StrImm start {54065}; // "start"
constexpr game::StrImm sucks_it_down_nl {56678}; // " sucks it down\n"
constexpr game::StrImm sv_aim {51109}; // "sv_aim"
constexpr game::StrImm sv_gravity {51111}; // "sv_gravity"
constexpr game::StrImm teledeath {56628}; // "teledeath"
constexpr game::StrImm teledeath2 {56630}; // "teledeath2"
constexpr game::StrImm timelimit {51116}; // "timelimit"
constexpr game::StrImm to {67860}; // ") To ("
constexpr game::StrImm touched_the_void_nl {67913}; // " touched the void\n"
constexpr game::StrImm tried_to_leave_nl {56610}; // " tried to leave\n"
constexpr game::StrImm tries_to_put_the_pin_back {56634}; // " tries to put the pin back in\n"
constexpr game::StrImm trigger_changelevel {55380}; // "trigger_changelevel"
constexpr game::StrImm turned_into_hot_slag_nl {56683}; // " turned into hot slag\n"
constexpr game::StrImm unique_info_player_start2_active_nl {67891}; // "........ Unique Info_Player_Start2 Active\n"
constexpr game::StrImm visits_the_volcano_god_nl {56684}; // " visits the Volcano God\n"
constexpr game::StrImm was_ax_murdered_by {56615}; // " was ax-murdered by "
constexpr game::StrImm was_blasted_nl {67907}; // " was blasted\n"
constexpr game::StrImm was_burnt_to_a_crisp_nl {67909}; // " was burnt to a crisp\n"
constexpr game::StrImm was_cleaved_in_two_nl {56613}; // " was cleaved in two\n"
constexpr game::StrImm was_gibbed_by {56650}; // " was gibbed by "
constexpr game::StrImm was_killed_by_quake_nl {67904}; // " was killed by Quake!\n"
constexpr game::StrImm was_nailed_by {56620}; // " was nailed by "
constexpr game::StrImm was_pineappled_nl {67906}; // " was pineappled\n"
constexpr game::StrImm was_poisoned_nl {67910}; // " was poisoned\n"
constexpr game::StrImm was_punctured_by {56621}; // " was punctured by "
constexpr game::StrImm was_sliced_to_pieces_nl {56614}; // " was sliced to pieces\n"
constexpr game::StrImm was_squished_nl {56669}; // " was squished\n"
constexpr game::StrImm was_struck_down_nl {67908}; // " was struck down\n"
constexpr game::StrImm was_telefragged_by {56629}; // " was telefragged by "
constexpr game::StrImm water_alpha {67902}; // "........ Water Alpha ("
constexpr game::StrImm weapon_give {67850}; // "........ Weapon Give ( "
constexpr game::StrImm weapon_take {67858}; // "........ Weapon Take ( "
constexpr game::StrImm worldspawn_adding_axe_upgrade_nl {67872}; // "........ Worldspawn adding Axe Upgrade\n"
constexpr game::StrImm worldspawn_adding_grapple_hook_nl {67876}; // "........ Worldspawn adding Grapple Hook\n"
constexpr game::StrImm worldspawn_adding_lg_upgrade_nl {67883}; // "........ Worldspawn adding LG Upgrade\n"
constexpr game::StrImm worldspawn_adding_ssg_upgrade_nl {67880}; // "........ Worldspawn adding SSG Upgrade\n"
constexpr game::StrImm worldspawn_removing_axe_upgrade_nl {67871}; // "........ Worldspawn removing Axe Upgrade\n"
constexpr game::StrImm worldspawn_removing_grapple_hook_nl {67875}; // "........ Worldspawn removing Grapple Hook\n"
constexpr game::StrImm worldspawn_removing_lg_upgrade_nl {67882}; // "........ Worldspawn removing LG Upgrade\n"
constexpr game::StrImm worldspawn_removing_ssg_upgrade_nl {67879}; // "........ Worldspawn removing SSG Upgrade\n"
constexpr game::StrImm yellow_armor {67869}; // "........ Yellow Armor ("
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_client.qc:53
void ad_SetNewParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetNewParms);
	float t0;
	// dprint("\b[CLIENT]\b SetNewParms\n");
	bi::dprint (qstr::setnewparms_nl);
	// ad_update_configflag(ad_SVR_SPAWN_BIT1, ad_FALSE);
	qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_, G->cVR_OffHand);
	// ad_update_configflag(ad_SVR_SPAWN_BIT2, ad_FALSE);
	qc::ad_update_configflag (G->FL_MONSTER_, G->cVR_OffHand);
	// ad_update_configflag(ad_SVR_SPAWN_BIT3, ad_FALSE);
	qc::ad_update_configflag (G->QVR_VRBITS0_OFFHAND_RELOADING_, G->cVR_OffHand);
	// ad_fog_active = ad_FALSE;
	G->ad_fog_active = G->cVR_OffHand;
	// ad_skyfog_active = ad_FALSE;
	G->ad_skyfog_active = G->cVR_OffHand;
	// parm1 = ad_IT_SHOTGUN | ad_IT_AXE; // Default ID weapon start
	G->parm1 = 4097.0f;
	// if (ad_Client_QueryEvilmode()) parm2 = ad_HEAL_EVILMAX;
	t0 = qc::ad_Client_QueryEvilmode () != 0.0f;
	if (QI (t0))
	{
		G->parm2 = G->MG3_BASE_HEALTH_;
		// else parm2 = ad_HEAL_PLAYMAX;  // Starting Health (def=100)
	}
	else
	{
		G->parm2 = G->VR_SHOVE_MINSPEED_;
		// parm3 = 0;  parm9 = 0;   // Armourtype and value
	}
	G->parm3 = 0.0f;
	G->parm9 = 0.0f;
	// parm4 = 25; parm5 = 0;   // Ammo qty (shell/nail/rocket/cells)
	G->parm4 = 25.0f;
	G->parm5 = 0.0f;
	// parm6 = 0; parm7 = 0;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	// parm8 = ad_IT_SHOTGUN;    // Current selected weapon (shotgun)
	G->parm8 = G->TRUE_;
	// parm10 = 0;      // AD MOD items
	G->parm10 = 0.0f;
	// if (ad_query_configflag(ad_SVR_UPDAXE)) {
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_AXE;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// if (ad_query_configflag(ad_SVR_UPDGHOOK)) {
	t0 = qc::ad_query_configflag (G->FL_FORCEGRABBABLE_) != 0.0f;
	if (QI (t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_GHOOK;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_HANDGUARD_MAIN_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
	}
	// if (ad_query_configflag(ad_SVR_UPDSSG)) {
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f;
	if (QI (t0))
	{
		// parm1 = parm1 | ad_IT_SUPER_SHOTGUN;
		G->parm1 = (float)((int)G->parm1 | (int)G->VR_ATT_DAGGER_);
		// parm10 = parm10 | ad_IT_UPGRADE_SSG;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_ATT_DAGGER_);
		// parm8 = ad_IT_SUPER_SHOTGUN;
		G->parm8 = G->VR_ATT_DAGGER_;
	}
	// if (ad_query_configflag(ad_SVR_UPDLG)) {
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f;
	if (QI (t0))
	{
		// parm1 = parm1 | ad_IT_LIGHTNING;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm10 = parm10 | ad_IT_UPGRADE_LG;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm8 = ad_IT_LIGHTNING;
		G->parm8 = G->QVR_VRBITS0_OFFHAND_RELOADING_;
	}
	// if (ad_Client_QueryEvilmode()) {
	t0 = qc::ad_Client_QueryEvilmode () != 0.0f;
	if (QI (t0))
	{
		// parm1 = parm1 | ad_IT_AXE;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 | ad_IT_UPGRADE_AXE;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// parm8 = ad_IT_AXE;
		G->parm8 = G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_;
		// else if (world.ad_no_axestart == ad_TRUE) {
	}
	else if (E (G->world)->ad_no_axestart == G->TRUE_)
	{
		// parm1 = parm8 = 0;
		G->parm8 = 0.0f;
		G->parm1 = 0.0f;
	}
	// if (ad_mapvar_cvar) dprint("\b[CLIENT]\b LIVE Map Variables Detected\n");
	if (G->ad_mapvar_cvar != 0.0f)
	{
		bi::dprint (qstr::live_map_variables_detected_nl);
		// };
		return;
	}
	// dprint("\b[CLIENT]\b RESETTING Map Variables\n");
	bi::dprint (qstr::resetting_map_variables_nl);
	// parm11 = parm12 = parm13 = parm14 = parm15 = parm16 = 0;
	G->parm16 = 0.0f;
	G->parm15 = 0.0f;
	G->parm14 = 0.0f;
	G->parm13 = 0.0f;
	G->parm12 = 0.0f;
	G->parm11 = 0.0f;
	// ad_mapvar_reset();
	qc::ad_mapvar_reset ();
	// };
}

// ad/ad_client.qc:170
void ad_DecodeWorldParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DecodeWorldParms);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_parm_items, t0;
	// ad_parm_items = parm1;
	ad_parm_items = G->parm1;
	// dprint("\b[CLIENT]\b Decode Worldspawn Inv Parms\n");
	bi::dprint (qstr::decode_worldspawn_inv_parms_nl);
	// if (world.ad_no_axestart) dprint("\b[CLIENT]\b No Axe start detected\n");
	if (E (G->world)->ad_no_axestart != 0.0f)
	{
		bi::dprint (qstr::no_axe_start_detected_nl);
	}
	// if (world.ad_give_weapons) {
	if (E (G->world)->ad_give_weapons != 0.0f)
	{
		// dprint("\b[CLIENT]\b Weapon Give ( ");
		bi::dprint (qstr::weapon_give);
		// if (world.ad_give_weapons & ad_IT_SHOTGUN) dprint("SG ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->TRUE_) != 0.0f)
		{
			bi::dprint (qstr::sg);
		}
		// if (world.ad_give_weapons & ad_IT_SUPER_SHOTGUN) dprint("SSG ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			bi::dprint (qstr::ssg);
		}
		// if (world.ad_give_weapons & ad_IT_NAILGUN) dprint("NG ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			bi::dprint (qstr::ng);
		}
		// if (world.ad_give_weapons & ad_IT_SUPER_NAILGUN) dprint("SNG ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->FL_CLIENT_) != 0.0f)
		{
			bi::dprint (qstr::sng);
		}
		// if (world.ad_give_weapons & ad_IT_GRENADE_LAUNCHER) dprint("GL ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			bi::dprint (qstr::gl);
		}
		// if (world.ad_give_weapons & ad_IT_ROCKET_LAUNCHER) dprint("RL ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->FL_MONSTER_) != 0.0f)
		{
			bi::dprint (qstr::rl);
		}
		// if (world.ad_give_weapons & ad_IT_LIGHTNING) dprint("LG ");
		if ((float)((int)E (G->world)->ad_give_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			bi::dprint (qstr::lg);
		}
		// dprint(")\n");
		bi::dprint (qstr::nl);
	}
	// if (world.ad_take_weapons) {
	if (E (G->world)->ad_take_weapons != 0.0f)
	{
		// dprint("\b[CLIENT]\b Weapon Take ( ");
		bi::dprint (qstr::weapon_take);
		// if (world.ad_take_weapons & ad_IT_SHOTGUN) dprint("SG ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->TRUE_) != 0.0f)
		{
			bi::dprint (qstr::sg);
		}
		// if (world.ad_take_weapons & ad_IT_SUPER_SHOTGUN) dprint("SSG ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			bi::dprint (qstr::ssg);
		}
		// if (world.ad_take_weapons & ad_IT_NAILGUN) dprint("NG ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
		{
			bi::dprint (qstr::ng);
		}
		// if (world.ad_take_weapons & ad_IT_SUPER_NAILGUN) dprint("SNG ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->FL_CLIENT_) != 0.0f)
		{
			bi::dprint (qstr::sng);
		}
		// if (world.ad_take_weapons & ad_IT_GRENADE_LAUNCHER) dprint("GL ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			bi::dprint (qstr::gl);
		}
		// if (world.ad_take_weapons & ad_IT_ROCKET_LAUNCHER) dprint("RL ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->FL_MONSTER_) != 0.0f)
		{
			bi::dprint (qstr::rl);
		}
		// if (world.ad_take_weapons & ad_IT_LIGHTNING) dprint("LG ");
		if ((float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			bi::dprint (qstr::lg);
		}
		// dprint(")\n");
		bi::dprint (qstr::nl);
	}
	// if (world.ad_no_axestart == ad_TRUE && ad_Client_QueryEvilmode() == ad_FALSE) {
	t0 = E (G->world)->ad_no_axestart == G->TRUE_;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::ad_Client_QueryEvilmode ();
		t1 = F (OFS_RETURN) == G->cVR_OffHand;
	}
	if (t0 && t1)
	{
		// ad_parm_items = ad_parm_items - (ad_parm_items & ad_NO_WEAPONS);
		ad_parm_items = ad_parm_items - (float)((int)ad_parm_items & (int)G->ad_NO_WEAPONS);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
		// else {
		// if (world.ad_give_weapons) {
	}
	else
	{
		if (E (G->world)->ad_give_weapons != 0.0f)
		{
			// ad_parm_items = ad_parm_items | (world.ad_give_weapons & ad_ALL_WEAPONS);
			ad_parm_items = (float)((int)ad_parm_items |
			                        (int)(float)((int)E (G->world)->ad_give_weapons & (int)G->ad_SVR_RUNEFLAG));
		}
		// if (world.ad_take_weapons > 0) {
		if (E (G->world)->ad_take_weapons > 0.0f)
		{
			// if (world.ad_take_weapons & ad_IT_SHOTGUN && ad_parm_items & ad_IT_SHOTGUN)
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->TRUE_);
			if (t0 && (float)((int)ad_parm_items & (int)G->TRUE_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SHOTGUN;
				ad_parm_items = ad_parm_items - G->TRUE_;
			}
			// if (world.ad_take_weapons & ad_IT_SUPER_SHOTGUN && ad_parm_items & ad_IT_SUPER_SHOTGUN) {
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->VR_ATT_DAGGER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->VR_ATT_DAGGER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SUPER_SHOTGUN;
				ad_parm_items = ad_parm_items - G->VR_ATT_DAGGER_;
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
			}
			// if (world.ad_take_weapons & ad_IT_NAILGUN && ad_parm_items & ad_IT_NAILGUN)
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_NAILGUN;
				ad_parm_items = ad_parm_items - G->QVR_HS_RIGHT_SHOULDER_HOLSTER_;
			}
			// if (world.ad_take_weapons & ad_IT_SUPER_NAILGUN && ad_parm_items & ad_IT_SUPER_NAILGUN)
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->FL_CLIENT_);
			if (t0 && (float)((int)ad_parm_items & (int)G->FL_CLIENT_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_SUPER_NAILGUN;
				ad_parm_items = ad_parm_items - G->FL_CLIENT_;
			}
			// if (world.ad_take_weapons & ad_IT_GRENADE_LAUNCHER && ad_parm_items & ad_IT_GRENADE_LAUNCHER)
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
			if (t0 && (float)((int)ad_parm_items & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_GRENADE_LAUNCHER;
				ad_parm_items = ad_parm_items - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_;
			}
			// if (world.ad_take_weapons & ad_IT_ROCKET_LAUNCHER && ad_parm_items & ad_IT_ROCKET_LAUNCHER)
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->FL_MONSTER_);
			if (t0 && (float)((int)ad_parm_items & (int)G->FL_MONSTER_))
			{
				// ad_parm_items = ad_parm_items - ad_IT_ROCKET_LAUNCHER;
				ad_parm_items = ad_parm_items - G->FL_MONSTER_;
			}
			// if (world.ad_take_weapons & ad_IT_LIGHTNING && ad_parm_items & ad_IT_LIGHTNING) {
			t0 = (float)((int)E (G->world)->ad_take_weapons & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			t1 = (float)((int)ad_parm_items & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			if (t0 && t1)
			{
				// ad_parm_items = ad_parm_items - ad_IT_LIGHTNING;
				ad_parm_items = ad_parm_items - G->QVR_VRBITS0_OFFHAND_RELOADING_;
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
			}
			// parm1 = ad_parm_items;
		}
	}
	G->parm1 = ad_parm_items;
	// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	F (OFS_RETURN) = qc::ad_Client_QueryEvilmode ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_reset_health > 0 && world.ad_reset_health <= ad_HEAL_PLAYMAX) {
		if (E (G->world)->ad_reset_health > 0.0f && E (G->world)->ad_reset_health <= G->VR_SHOVE_MINSPEED_)
		{
			// dprint("\b[CLIENT]\b Reset Health ("); dprint(ftos(parm2)); dprint(") To (");
			bi::dprint (qstr::reset_health);
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::to);
			// parm2 = world.ad_reset_health;
			G->parm2 = E (G->world)->ad_reset_health;
			// dprint(ftos(parm2)); dprint(")\n");
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::nl);
			// else if (world.max_health > 0 && parm2 < world.max_health) {
		}
		else
		{
			if (E (G->world)->max_health > 0.0f && G->parm2 < E (G->world)->max_health)
			{
				// dprint("\b[CLIENT]\b Min Health ("); dprint(ftos(parm2)); dprint(") To (");
				bi::dprint (qstr::min_health);
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (qstr::to);
				// if (parm2 < world.max_health) parm2 = world.max_health;
				if (G->parm2 < E (G->world)->max_health)
				{
					G->parm2 = E (G->world)->max_health;
				}
				// dprint(ftos(parm2)); dprint(")\n");
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (qstr::nl);
			}
			// if (parm2 > self.max_health && self.max_health > 0) {
		}
		if (G->parm2 > self->max_health && self->max_health > 0.0f)
		{
			// dprint("\b[CLIENT]\b Max Health ("); dprint(ftos(parm2)); dprint(") To (");
			bi::dprint (qstr::max_health);
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::to);
			// parm2 = self.max_health;
			G->parm2 = self->max_health;
			// dprint(ftos(parm2)); dprint(")\n");
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::nl);
		}
		// if (world.ammo_shells || (world.currentammo && parm4 > 0)) {
	}
	t0 = E (G->world)->ammo_shells;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm4 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Shells ("); dprint(ftos(parm4)); dprint(") To (");
		bi::dprint (qstr::ammo_shells);
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (qstr::to);
		// if (world.currentammo) parm4 = world.ammo_shells;
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm4 = E (G->world)->ammo_shells;
			// else if (parm4 < world.ammo_shells) parm4 = world.ammo_shells;
		}
		else if (G->parm4 < E (G->world)->ammo_shells)
		{
			G->parm4 = E (G->world)->ammo_shells;
		}
		// if (parm4 > ad_AMMO_MAXSHELLS) parm4 = ad_AMMO_MAXSHELLS;
		if (G->parm4 > G->MAX_CHARMER_DISTANCE_)
		{
			G->parm4 = G->MAX_CHARMER_DISTANCE_;
			// else if (parm4 < 0) parm4 = 0;
		}
		else if (G->parm4 < 0.0f)
		{
			G->parm4 = 0.0f;
		}
		// dprint(ftos(parm4)); dprint(")\n");
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (qstr::nl);
	}
	// if (world.ammo_nails || (world.currentammo && parm5 > 0)) {
	t0 = E (G->world)->ammo_nails;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm5 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Spikes ("); dprint(ftos(parm5)); dprint(") To (");
		bi::dprint (qstr::ammo_spikes);
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (qstr::to);
		// if (world.currentammo) parm5 = world.ammo_nails;
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm5 = E (G->world)->ammo_nails;
			// else if (parm5 < world.ammo_nails) parm5 = world.ammo_nails;
		}
		else if (G->parm5 < E (G->world)->ammo_nails)
		{
			G->parm5 = E (G->world)->ammo_nails;
		}
		// if (parm5 > ad_AMMO_MAXNAILS) parm5 = ad_AMMO_MAXNAILS;
		if (G->parm5 > G->MAX_CHARMER_DISTANCE_)
		{
			G->parm5 = G->MAX_CHARMER_DISTANCE_;
			// else if (parm5 < 0) parm5 = 0;
		}
		else if (G->parm5 < 0.0f)
		{
			G->parm5 = 0.0f;
		}
		// dprint(ftos(parm5)); dprint(")\n");
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (qstr::nl);
	}
	// if (world.ammo_rockets || (world.currentammo && parm6 > 0)) {
	t0 = E (G->world)->ammo_rockets;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm6 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Rockets ("); dprint(ftos(parm6)); dprint(") To (");
		bi::dprint (qstr::ammo_rockets);
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (qstr::to);
		// if (world.currentammo) parm6 = world.ammo_rockets;
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm6 = E (G->world)->ammo_rockets;
			// else if (parm6 < world.ammo_rockets) parm6 = world.ammo_rockets;
		}
		else if (G->parm6 < E (G->world)->ammo_rockets)
		{
			G->parm6 = E (G->world)->ammo_rockets;
		}
		// if (parm6 > ad_AMMO_MAXROCKETS) parm6 = ad_AMMO_MAXROCKETS;
		if (G->parm6 > G->VR_SHOVE_MINSPEED_)
		{
			G->parm6 = G->VR_SHOVE_MINSPEED_;
			// else if (parm6 < 0) parm6 = 0;
		}
		else if (G->parm6 < 0.0f)
		{
			G->parm6 = 0.0f;
		}
		// dprint(ftos(parm6)); dprint(")\n");
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (qstr::nl);
	}
	// if (world.ammo_cells || (world.currentammo && parm7 > 0)) {
	t0 = E (G->world)->ammo_cells;
	t1 = t0 != 0.0f;
	if (!QI (t1))
	{
		t1 = E (G->world)->currentammo;
		t1 = t1 && (G->parm7 > 0.0f);
	}
	if (t0 || t1)
	{
		// dprint("\b[CLIENT]\b Ammo Cells ("); dprint(ftos(parm7)); dprint(") To (");
		bi::dprint (qstr::ammo_cells);
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (qstr::to);
		// if (world.currentammo) parm7 = world.ammo_cells;
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm7 = E (G->world)->ammo_cells;
			// else if (parm7 < world.ammo_cells) parm7 = world.ammo_cells;
		}
		else if (G->parm7 < E (G->world)->ammo_cells)
		{
			G->parm7 = E (G->world)->ammo_cells;
		}
		// if (parm7 > ad_AMMO_MAXROCKETS) parm7 = ad_AMMO_MAXROCKETS;
		if (G->parm7 > G->VR_SHOVE_MINSPEED_)
		{
			G->parm7 = G->VR_SHOVE_MINSPEED_;
			// else if (parm7 < 0) parm7 = 0;
		}
		else if (G->parm7 < 0.0f)
		{
			G->parm7 = 0.0f;
		}
		// dprint(ftos(parm7)); dprint(")\n");
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (qstr::nl);
	}
	// if (world.armortype > 0) {
	if (E (G->world)->armortype > 0.0f)
	{
		// parm1 = parm1 - (parm1 & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		// if (world.armorvalue > 0) parm3 = world.armorvalue;
		if (E (G->world)->armorvalue > 0.0f)
		{
			G->parm3 = E (G->world)->armorvalue;
		}
		// if (world.armortype == 1) {
		if (E (G->world)->armortype == 1.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR1;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_);
			// parm9 = ad_ARMOR_GRN_TYPE * 100;
			G->parm9 = 30.0000019f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_GRN_VALUE) parm3 = ad_ARMOR_GRN_VALUE;
			if ((!E (G->world)->armorvalue) || (G->parm3 > G->VR_SHOVE_MINSPEED_))
			{
				G->parm3 = G->VR_SHOVE_MINSPEED_;
			}
			// dprint("\b[CLIENT]\b Green Armor ("); dprint(ftos(parm3)); dprint(")\n");
			bi::dprint (qstr::green_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			// };
			return;
		}
		// else if (world.armortype == 2) {
		if (E (G->world)->armortype == 2.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR2;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_HANDSTRACKED_);
			// parm9 = ad_ARMOR_YEL_TYPE * 100;
			G->parm9 = 60.0000038f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_YEL_VALUE) parm3 = ad_ARMOR_YEL_VALUE;
			if ((!E (G->world)->armorvalue) || (G->parm3 > G->MIN_CHARMER_DISTANCE_))
			{
				G->parm3 = G->MIN_CHARMER_DISTANCE_;
			}
			// dprint("\b[CLIENT]\b Yellow Armor ("); dprint(ftos(parm3)); dprint(")\n");
			bi::dprint (qstr::yellow_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			// };
			return;
		}
		// else if (world.armortype == 3) {
		if (E (G->world)->armortype == 3.0f)
		{
			// parm1 = parm1 | ad_IT_ARMOR3;
			G->parm1 = (float)((int)G->parm1 | (int)G->FL_FORCEGRABBABLE_);
			// parm9 = ad_ARMOR_RED_TYPE * 100;
			G->parm9 = 80.0f;
			// if (!world.armorvalue || parm3 > ad_ARMOR_RED_VALUE) parm3 = ad_ARMOR_RED_VALUE;
			if ((!E (G->world)->armorvalue) || (G->parm3 > G->MAX_CHARMER_DISTANCE_))
			{
				G->parm3 = G->MAX_CHARMER_DISTANCE_;
			}
			// dprint("\b[CLIENT]\b Red Armor ("); dprint(ftos(parm3)); dprint(")\n");
			bi::dprint (qstr::red_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			// };
			return;
		}
		// else parm3 = 0;
		G->parm3 = 0.0f;
	}
	// };
}

// ad/ad_client.qc:346
void ad_SyncModInventory ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SyncModInventory);
	// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	F (OFS_RETURN) = qc::ad_Client_QueryEvilmode ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_upgrade_axe < 0) {
		if (E (G->world)->ad_upgrade_axe < 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn removing Axe Upgrade\n");
			bi::dprint (qstr::worldspawn_removing_axe_upgrade_nl);
			// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
			qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
			// else if (world.ad_upgrade_axe > 0) {
		}
		else if (E (G->world)->ad_upgrade_axe > 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn adding Axe Upgrade\n");
			bi::dprint (qstr::worldspawn_adding_axe_upgrade_nl);
			// parm10 = parm10 | ad_IT_UPGRADE_AXE;
			G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// parm1 = parm1 | ad_IT_AXE;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
			qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
			// if (parm10 & ad_IT_UPGRADE_GHOOK) {
			if ((float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
			{
				// dprint ("\b[MODINV]\b Removing Grapple Hook!\n");
				bi::dprint (qstr::removing_grapple_hook_nl);
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
				// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
				qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			}
			// else if (parm10 & ad_IT_UPGRADE_AXE) {
		}
		else if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
		{
			// dprint("\b[MODINV]\b Inventory adding Axe Upgrade\n");
			bi::dprint (qstr::inventory_adding_axe_upgrade_nl);
			// ad_update_configflag(ad_SVR_UPDAXE, ad_TRUE);
			qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->TRUE_);
		}
		// if (ad_Client_QueryEvilmode() == ad_FALSE) {
	}
	F (OFS_RETURN) = qc::ad_Client_QueryEvilmode ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// if (world.ad_upgrade_ghook < 0) {
		if (E (G->world)->ad_upgrade_ghook < 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn removing Grapple Hook\n");
			bi::dprint (qstr::worldspawn_removing_grapple_hook_nl);
			// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_GHOOK);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_FALSE);
			qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->cVR_OffHand);
			// else if (world.ad_upgrade_ghook > 0) {
		}
		else if (E (G->world)->ad_upgrade_ghook > 0.0f)
		{
			// dprint("\b[MODINV]\b Worldspawn adding Grapple Hook\n");
			bi::dprint (qstr::worldspawn_adding_grapple_hook_nl);
			// parm10 = parm10 | ad_IT_UPGRADE_GHOOK;
			G->parm10 = (float)((int)G->parm10 | (int)G->VR_HANDGUARD_MAIN_);
			// parm1 = parm1 | ad_IT_AXE;
			G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
			qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->TRUE_);
			// if (parm10 & ad_IT_UPGRADE_AXE) {
			if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
			{
				// dprint ("\b[MODINV]\b Removing Shadow Axe!\n");
				bi::dprint (qstr::removing_shadow_axe_nl);
				// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_AXE);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				// ad_update_configflag(ad_SVR_UPDAXE, ad_FALSE);
				qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_, G->cVR_OffHand);
			}
			// else if (parm10 & ad_IT_UPGRADE_GHOOK) {
		}
		else if ((float)((int)G->parm10 & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
		{
			// dprint("\b[MODINV]\b Inventory adding Grapple Hook\n");
			bi::dprint (qstr::inventory_adding_grapple_hook_nl);
			// ad_update_configflag(ad_SVR_UPDGHOOK, ad_TRUE);
			qc::ad_update_configflag (G->FL_FORCEGRABBABLE_, G->TRUE_);
		}
		// if (world.ad_upgrade_ssg < 0) {
	}
	if (E (G->world)->ad_upgrade_ssg < 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn removing SSG Upgrade\n");
		bi::dprint (qstr::worldspawn_removing_ssg_upgrade_nl);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_FALSE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->cVR_OffHand);
		// else if (world.ad_upgrade_ssg > 0) {
	}
	else if (E (G->world)->ad_upgrade_ssg > 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn adding SSG Upgrade\n");
		bi::dprint (qstr::worldspawn_adding_ssg_upgrade_nl);
		// parm10 = parm10 | ad_IT_UPGRADE_SSG;
		G->parm10 = (float)((int)G->parm10 | (int)G->VR_ATT_DAGGER_);
		// parm1 = parm1 | ad_IT_SUPER_SHOTGUN;
		G->parm1 = (float)((int)G->parm1 | (int)G->VR_ATT_DAGGER_);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
		// else if (parm10 & ad_IT_UPGRADE_SSG) {
	}
	else if ((float)((int)G->parm10 & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// dprint("\b[MODINV]\b Inventory adding SSG Upgrade\n");
		bi::dprint (qstr::inventory_adding_ssg_upgrade_nl);
		// ad_update_configflag(ad_SVR_UPDSSG, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_, G->TRUE_);
	}
	// if (world.ad_no_sgprojectile > 0)
	if (E (G->world)->ad_no_sgprojectile > 0.0f)
	{
		// ad_update_configflag(ad_SVR_SHOTGPROJ, ad_TRUE);
		qc::ad_update_configflag (G->SPAWNFLAG_SF_AI_BBOX_CHECK_, G->TRUE_);
	}
	// if (world.ad_no_sgcasing > 0)
	if (E (G->world)->ad_no_sgcasing > 0.0f)
	{
		// ad_update_configflag(ad_SVR_SHOTGCASE, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_MAINHAND_BUSY_, G->TRUE_);
	}
	// if (world.ad_upgrade_lg < 0) {
	if (E (G->world)->ad_upgrade_lg < 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn removing LG Upgrade\n");
		bi::dprint (qstr::worldspawn_removing_lg_upgrade_nl);
		// parm10 = parm10 - (parm10 & ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_update_configflag(ad_SVR_UPDLG, ad_FALSE);
		qc::ad_update_configflag (G->QVR_VRBITS0_HANDSTRACKED_, G->cVR_OffHand);
		// };
		return;
	}
	// else if (world.ad_upgrade_lg > 0) {
	if (E (G->world)->ad_upgrade_lg > 0.0f)
	{
		// dprint("\b[MODINV]\b Worldspawn adding LG Upgrade\n");
		bi::dprint (qstr::worldspawn_adding_lg_upgrade_nl);
		// parm10 = parm10 | ad_IT_UPGRADE_LG;
		G->parm10 = (float)((int)G->parm10 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// parm1 = parm1 | ad_IT_LIGHTNING;
		G->parm1 = (float)((int)G->parm1 | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_);
		// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
		// };
		return;
	}
	// else if (parm10 & ad_IT_UPGRADE_LG) {
	if ((float)((int)G->parm10 & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		// dprint("\b[MODINV]\b Inventory adding LG Upgrade\n");
		bi::dprint (qstr::inventory_adding_lg_upgrade_nl);
		// ad_update_configflag(ad_SVR_UPDLG, ad_TRUE);
		qc::ad_update_configflag (G->QVR_VRBITS0_HANDSTRACKED_, G->TRUE_);
	}
	// };
}

// ad/ad_client.qc:466
void ad_DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DecodeLevelParms);
	const Ent self = game::self ();
	// dprint("\b[CLIENT]\b Decode (Level) Parms\n");
	bi::dprint (qstr::decode_level_parms_nl);
	// ad_mapvar_cvar = ad_TRUE;
	G->ad_mapvar_cvar = G->TRUE_;
	// if (serverflags & ad_SVR_RUNE_ALL) {
	if ((float)((int)G->serverflags & (int)G->VR_GRAB_AMMO_POUCH_) != 0.0f)
	{
		// if (world.model == "maps/start.bsp") ad_SetNewParms ();
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
		{
			qc::ad_SetNewParms ();
		}
		// ad_Client_SyncPrevEvilmode();
	}
	qc::ad_Client_SyncPrevEvilmode ();
	// ad_DecodeWorldParms();  // Decode worldspawn client inv updates
	qc::ad_DecodeWorldParms (self);
	// ad_sync_serverflags();  // update/sync serverflags to worldspawn
	qc::ad_sync_serverflags ();
	// ad_SyncModInventory();  // update/sync mod inventory items
	qc::ad_SyncModInventory ();
	// self.items = parm1;
	self.set (&qfields::items, G->parm1);
	// self.health = parm2;
	self.set (&qfields::health, G->parm2);
	// ad_Client_CheckMaxHP(self, ad_FALSE);
	qc::ad_Client_CheckMaxHP (G->self, G->cVR_OffHand);
	// self.ammo_shells = parm4;
	self.set (&qfields::ammo_shells, G->parm4);
	// self.ammo_nails = parm5;
	self.set (&qfields::ammo_nails, G->parm5);
	// self.ammo_rockets = parm6;
	self.set (&qfields::ammo_rockets, G->parm6);
	// self.ammo_cells = parm7;
	self.set (&qfields::ammo_cells, G->parm7);
	// if (self.items & ad_NO_WEAPONS) self.weapon = 0;
	if ((float)((int)self->items & (int)G->ad_NO_WEAPONS) != 0.0f)
	{
		self.set (&qfields::weapon, 0.0f);
		// else self.weapon = parm8;
	}
	else
	{
		self.set (&qfields::weapon, G->parm8);
		// self.armortype = parm9 * 0.01;
	}
	self.set (&qfields::armortype, G->parm9 * 0.00999999978f);
	// self.armorvalue = parm3;
	self.set (&qfields::armorvalue, G->parm3);
	// self.ad_moditems = parm10;
	self.set (&qfields::ad_moditems, G->parm10);
	// ad_Client_CheckEvilInv(self);
	qc::ad_Client_CheckEvilInv (G->self);
	// dprint("\b[CLIENT]\b Reading Map Variables\n");
	bi::dprint (qstr::reading_map_variables_nl);
	// ad_mapvar[0] = parm11; ad_mapvar[1] = parm12; ad_mapvar[2] = parm13;
	G->ad_mapvar[0] = G->parm11;
	G->ad_mapvar[1] = G->parm12;
	G->ad_mapvar[2] = G->parm13;
	// ad_mapvar[3] = parm14; ad_mapvar[4] = parm15; ad_mapvar[5] = parm16;
	G->ad_mapvar[3] = G->parm14;
	G->ad_mapvar[4] = G->parm15;
	G->ad_mapvar[5] = G->parm16;
	// if (ad_CheckZeroVector(world.ad_mapvar_update) == ad_FALSE)
	F (OFS_RETURN) = qc::ad_CheckZeroVector (E (G->world)->ad_mapvar_update);
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_mapvar_range(world.ad_mapvar_update);
		qc::ad_mapvar_range (E (G->world)->ad_mapvar_update);
	}
	// };
}

// ad/ad_client.qc:520
void ad_GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GotoNextMap);
	bool t0;
	// if (cvar("samelevel")) changelevel (mapname);
	t0 = bi::cvar (qstr::samelevel) != 0.0f;
	if (t0)
	{
		bi::changelevel (G->mapname);
		// };
		return;
	}
	// else changelevel (ad_nextmap);
	bi::changelevel (G->ad_nextmap);
	// };
}

// ad/ad_client.qc:533
void ad_NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NextLevel);
	float t0;
	int ad_o;
	// if (mapname == "start") {
	if (QCPP_SEQ (G->mapname, qstr::start))
	{
		// if (!cvar("registered")) mapname = "e1m1";
		t0 = bi::cvar (qstr::registered);
		if (!QI (t0))
		{
			G->mapname = qstr::e1m1;
			// else if (ad_query_configflag(ad_SVR_RUNE_KEY1) == ad_FALSE) {
		}
		else
		{
			F (OFS_RETURN) = qc::ad_query_configflag (G->TRUE_);
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// mapname = "e1m1";
				G->mapname = qstr::e1m1;
				// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
				qc::ad_update_configflag (G->TRUE_, G->TRUE_);
				// else if (ad_query_configflag(ad_SVR_RUNE_KEY2) == ad_FALSE) {
			}
			else
			{
				F (OFS_RETURN) = qc::ad_query_configflag (G->VR_ATT_DAGGER_);
				if (F (OFS_RETURN) == G->cVR_OffHand)
				{
					// mapname = "e2m1";
					G->mapname = qstr::e2m1;
					// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
					qc::ad_update_configflag (G->TRUE_, G->TRUE_);
					// else if (ad_query_configflag(ad_SVR_RUNE_KEY3) == ad_FALSE) {
				}
				else
				{
					F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
					if (F (OFS_RETURN) == G->cVR_OffHand)
					{
						// mapname = "e3m1";
						G->mapname = qstr::e3m1;
						// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_TRUE);
						qc::ad_update_configflag (G->TRUE_, G->TRUE_);
						// else if (ad_query_configflag(ad_SVR_RUNE_KEY4) == ad_FALSE) {
					}
					else
					{
						F (OFS_RETURN) = qc::ad_query_configflag (G->FL_CLIENT_);
						if (F (OFS_RETURN) == G->cVR_OffHand)
						{
							// mapname = "e4m1";
							G->mapname = qstr::e4m1;
							// ad_update_configflag(ad_SVR_RUNE_KEY1, ad_FALSE);
							qc::ad_update_configflag (G->TRUE_, G->cVR_OffHand);
							// ad_update_configflag(ad_SVR_RUNE_KEY2, ad_FALSE);
							qc::ad_update_configflag (G->VR_ATT_DAGGER_, G->cVR_OffHand);
							// ad_update_configflag(ad_SVR_RUNE_KEY3, ad_FALSE);
							qc::ad_update_configflag (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, G->cVR_OffHand);
						}
						// ad_o = spawn();
					}
				}
			}
		}
		ad_o = bi::spawn ().ofs ();
		// ad_o.map = mapname;
		Ent (ad_o).set (&qfields::map, G->mapname);
		// else {
		// ad_o = find(world, classname, "trigger_changelevel");
	}
	else
	{
		ad_o = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		// if (!ad_o) {
		if (!ad_o)
		{
			// mapname = "start";
			G->mapname = qstr::start;
			// ad_o = spawn();
			ad_o = bi::spawn ().ofs ();
			// ad_o.map = mapname;
			Ent (ad_o).set (&qfields::map, G->mapname);
		}
		// ad_nextmap = ad_o.map;
	}
	G->ad_nextmap = E (ad_o)->map;
	// ad_gameover = ad_TRUE;
	G->ad_gameover = G->TRUE_;
	// if (ad_o.nextthink < time) {
	if (E (ad_o)->nextthink < G->time)
	{
		// ad_o.think = ad_trigger_changelevel_finish;
		Ent (ad_o).set (&qfields::think, G->ad_trigger_changelevel_finish);
		// ad_o.nextthink = time + 0.1;
		Ent (ad_o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
	// };
}

// ad/ad_client.qc:587
void ad_CheckRules (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckRules);
	float ad_timelimit, ad_fraglimit, t0;
	// if (deathmatch == 0) return; // Playing SP?
	if (G->deathmatch == 0.0f)
	{
		return;
	}
	// if (ad_gameover) return;   // someone else quit the game already
	if (G->ad_gameover != 0.0f)
	{
		return;
	}
	// ad_timelimit = cvar("timelimit") * 60;
	ad_timelimit = bi::cvar (qstr::timelimit) * 60.0f;
	// ad_fraglimit = cvar("fraglimit");
	ad_fraglimit = bi::cvar (qstr::fraglimit);
	// if (ad_timelimit && time >= ad_timelimit) ad_NextLevel();
	if (ad_timelimit && (G->time >= ad_timelimit))
	{
		qc::ad_NextLevel ();
		// };
		return;
	}
	// else if (ad_fraglimit && self.frags >= ad_fraglimit) ad_NextLevel();
	t0 = ad_fraglimit != 0.0f;
	if (QI (t0))
	{
		t0 = self->frags >= ad_fraglimit;
	}
	if (ad_fraglimit && t0)
	{
		qc::ad_NextLevel ();
	}
	// };
}

// ad/ad_client.qc:602
void ad_SetupSpawnCoopLocations ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetupSpawnCoopLocations);
	int ad_cooploc, ad_prevloc;
	// ad_cooploc = find (world, classname, "info_player_coop");
	ad_cooploc = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	// ad_prevloc = world;
	ad_prevloc = G->world.ofs ();
	// if (ad_cooploc) {
	if (ad_cooploc)
	{
		// while(ad_cooploc) {
		for (;;)
		{
			frame.loop ();
			if (!ad_cooploc)
				break;
			// if (!ad_prevloc) {
			if (!ad_prevloc)
			{
				// ad_coop_ent = ad_cooploc;
				G->ad_coop_ent = Ent (ad_cooploc);
				// ad_coop_ent.count = 0;
				G->ad_coop_ent.set (&qfields::count, 0.0f);
				// else ad_prevloc.owner = ad_cooploc;
			}
			else
			{
				Ent (ad_prevloc).set (&qfields::owner, Ent (ad_cooploc));
				// ad_prevloc = ad_cooploc;
			}
			ad_prevloc = ad_cooploc;
			// ad_coop_ent.count = ad_coop_ent.count + 1;
			G->ad_coop_ent.set (&qfields::count, E (G->ad_coop_ent)->count + 1.0f);
			// ad_cooploc = find(ad_cooploc, classname, "info_player_coop");
			ad_cooploc = bi::find (Ent (ad_cooploc), fld::classname, qstr::info_player_coop).ofs ();
		}
		// }
		// ad_prevloc.owner = ad_coop_ent;
		Ent (ad_prevloc).set (&qfields::owner, G->ad_coop_ent);
		// dprint("\b[COOP]\b Spawn locations found (");
		// dprint(ftos(ad_coop_ent.count)); dprint(")\n");
		game::dprint (qstr::spawn_locations_found, E (G->ad_coop_ent)->count, qstr::nl);
		// };
		return;
	}
	// dprint("\b[COOP]\b Spawn locations Missing!\n");
	bi::dprint (qstr::spawn_locations_missing_nl);
	// ad_coop_ent = find (world, classname, "info_player_start");
	G->ad_coop_ent = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
	// if (!ad_coop_ent) ad_coop_ent = ad_client_ent;
	if (!G->ad_coop_ent)
	{
		G->ad_coop_ent = G->ad_client_ent;
	}
	// ad_coop_ent.owner = ad_coop_ent;
	G->ad_coop_ent.set (&qfields::owner, G->ad_coop_ent);
	// };
}

// ad/ad_client.qc:645
Ent ad_SelectSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SelectSpawnPoint);
	float ad_pcount, ad_start2, ad_runeactive, t0, t1;
	int ad_spot, ad_thing;
	// if (!ad_lastspawn) ad_lastspawn = find (world, classname, "info_player_start");
	if (!G->ad_lastspawn)
	{
		G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
	}
	// if (ad_developer > 0 && coop == 0 && deathmatch == 0) {
	t0 = (G->ad_developer > 0.0f) && (G->coop == 0.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		// ad_spot = find( world, classname, "info_player_startdev");
		ad_spot = bi::find (G->world, fld::classname, qstr::info_player_startdev).ofs ();
		// if (ad_spot) {
		if (ad_spot)
		{
			// dprint ("\b[CLIENT_SPAWN]\b Developer only start!\n");
			bi::dprint (qstr::developer_only_start_nl);
			// return ad_spot;
			return Ent (ad_spot);
		}
		// if (coop > 0) {
	}
	if (G->coop > 0.0f)
	{
		// if (!ad_coop_ent) return ad_lastspawn;
		if (!G->ad_coop_ent)
		{
			return G->ad_lastspawn;
		}
		// else if (ad_coop_ent.ad_classtype == ad_CT_SPAWNSP) return ad_lastspawn;
		if (E (G->ad_coop_ent)->ad_classtype == G->VR_SHOVE_MINSPEED_)
		{
			return G->ad_lastspawn;
		}
		// if (ad_lastspawn.ad_classtype == ad_CT_SPAWNSP) ad_lastspawn = ad_coop_ent;
		if (E (G->ad_lastspawn)->ad_classtype == G->VR_SHOVE_MINSPEED_)
		{
			G->ad_lastspawn = G->ad_coop_ent;
		}
		// ad_lastspawn = ad_lastspawn.owner;
		G->ad_lastspawn = E (G->ad_lastspawn)->owner;
		// if (ad_lastspawn.ad_estate & ad_ESTATE_BLOCK) {
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			// ad_pcount = ad_coop_ent.count;
			ad_pcount = E (G->ad_coop_ent)->count;
			// while(ad_pcount > 0) {
			for (;;)
			{
				frame.loop ();
				if (!(ad_pcount > 0.0f))
					break;
				// ad_lastspawn = ad_lastspawn.owner;
				G->ad_lastspawn = E (G->ad_lastspawn)->owner;
				// if (ad_lastspawn.ad_estate == ad_ESTATE_ON) ad_pcount = -1;
				if (E (G->ad_lastspawn)->ad_estate == G->TRUE_)
				{
					ad_pcount = -1.0f;
					// else ad_pcount = ad_pcount - 1;
					continue;
				}
				ad_pcount = ad_pcount - 1.0f;
			}
			// }
		}
		// if (ad_lastspawn.ad_estate & ad_ESTATE_BLOCK) {
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)G->QVR_HS_RIGHT_HIP_HOLSTER_) != 0.0f)
		{
			// ad_lastspawn = find (world, classname, "info_player_start");
			G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
		}
		// return ad_lastspawn;
		return G->ad_lastspawn;
	}
	// else if (deathmatch > 0) {
	if (G->deathmatch > 0.0f)
	{
		// ad_spot = ad_lastspawn;
		ad_spot = G->ad_lastspawn.ofs ();
		// ad_spot = find(ad_spot, classname, "info_player_deathmatch");
	s489470:
		frame.loop ();
		ad_spot = bi::find (Ent (ad_spot), fld::classname, qstr::info_player_deathmatch).ofs ();
		// if (ad_spot == world) ad_spot = find (world, classname, "info_player_start");
		if (ad_spot == G->world.ofs ())
		{
			ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		}
		// if (ad_spot != world) {
		if (!(ad_spot != G->world.ofs ()))
			goto s489470;
		// if (ad_spot == ad_lastspawn) return ad_lastspawn;
		if (ad_spot == G->ad_lastspawn.ofs ())
		{
			return G->ad_lastspawn;
		}
		// ad_pcount = 0;
		ad_pcount = 0.0f;
		// ad_thing = findradius(ad_spot.origin, 32);
		RadiusList inRange (E (ad_spot)->origin, 32.0f);
		ad_thing = inRange.next ();
		// while(ad_thing) {
		for (;;)
		{
			frame.loop ();
			if (!ad_thing)
				break;
			// if (ad_thing.flags & ad_FL_CLIENT) ad_pcount = ad_pcount + 1;
			if ((float)((int)E (ad_thing)->flags & (int)G->FL_CLIENT_) != 0.0f)
			{
				ad_pcount = ad_pcount + 1.0f;
			}
			// ad_thing = ad_thing.chain;
			ad_thing = inRange.next ();
		}
		// }
		// if (ad_pcount == 0) {
		if (!(ad_pcount == 0.0f))
			goto s489470;
		// ad_lastspawn = ad_spot;
		G->ad_lastspawn = Ent (ad_spot);
		// return ad_spot;
		return Ent (ad_spot);
	}
	// if (ad_query_configflag(ad_SVR_SPAWN_BIT1) > 0) ad_start2 = 1;
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = 1.0f;
		// else ad_start2 = 0;
	}
	else
	{
		ad_start2 = 0.0f;
		// if (ad_query_configflag(ad_SVR_SPAWN_BIT2) > 0) ad_start2 = ad_start2 + 2;
	}
	t0 = qc::ad_query_configflag (G->FL_MONSTER_) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 2.0f;
	}
	// if (ad_query_configflag(ad_SVR_SPAWN_BIT3) > 0) ad_start2 = ad_start2 + 4;
	t0 = qc::ad_query_configflag (G->QVR_VRBITS0_OFFHAND_RELOADING_) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 4.0f;
	}
	// if (ad_start2 > 0) dprint("\b[CLIENT]\b Unique Info_Player_Start2 Active\n");
	if (ad_start2 > 0.0f)
	{
		bi::dprint (qstr::unique_info_player_start2_active_nl);
	}
	// ad_runeactive = ad_query_configflag(ad_SVR_RUNE_ALL);
	ad_runeactive = qc::ad_query_configflag (G->VR_GRAB_AMMO_POUCH_);
	// if ( ad_runeactive > 0 || ad_start2 > 0 ) {
	t1 = ad_start2 > 0.0f;
	if ((ad_runeactive > 0.0f) || t1)
	{
		// ad_spot = find (world, classname, "info_player_start2");
		ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start2).ofs ();
		// while (ad_spot) {
		for (;;)
		{
			frame.loop ();
			if (!ad_spot)
				break;
			// if (ad_runeactive > 0 && ad_spot.ad_startspawn2 == 0)
			t0 = ad_runeactive > 0.0f;
			if (QI (t0))
			{
				t1 = E (ad_spot)->ad_startspawn2 == 0.0f;
			}
			if (t0 && t1)
			{
				// return ad_spot;
				return Ent (ad_spot);
			}
			// else if (ad_spot.ad_startspawn2 == ad_start2)
			if (E (ad_spot)->ad_startspawn2 == ad_start2)
			{
				// return ad_spot;
				return Ent (ad_spot);
			}
			// ad_spot = find(ad_spot, classname, "info_player_start2");
			ad_spot = bi::find (Ent (ad_spot), fld::classname, qstr::info_player_start2).ofs ();
		}
		// }
	}
	// ad_spot = find (world, classname, "info_player_start");
	ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	// if (!ad_spot) dprint ("\b[CLIENT_SPAWN]\b missing info_player_start!\n");
	if (!ad_spot)
	{
		bi::dprint (qstr::missing_info_player_start_nl);
	}
	// return ad_spot;
	return Ent (ad_spot);
}

// ad/ad_client.qc:748
void ad_PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PutClientInServer);
	const Ent self = game::self ();
	int ad_spot, t0;
	// dprint("\b[CLIENT]\b PutClientInServer\n");
	bi::dprint (qstr::putclientinserver_nl);
	// ad_client_ent = self;
	G->ad_client_ent = G->self;
	// self.classname = "player";
	self.set (&qfields::classname, qstr::player);
	// self.ad_classtype = ad_CT_PLAYER;
	self.set (&qfields::ad_classtype, G->AID_PLASMA_);
	// self.ad_classgroup = ad_CG_PLAYERS;
	self.set (&qfields::ad_classgroup, G->MG3_BASE_HEALTH_);
	// self.flags = ad_FL_CLIENT;
	self.set (&qfields::flags, G->FL_CLIENT_);
	// self.ad_estate = ad_ESTATE_ON;
	self.set (&qfields::ad_estate, G->TRUE_);
	// self.ad_estate_off = ad_SUB_Null;
	self.set (&qfields::ad_estate_off, G->ad_SUB_Null);
	// ad_intermission_running = ad_cinematic_running = 0;
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	// if (ad_Client_QueryEvilmode()) ad_Client_SetupEvilmode();
	t0 = QI (qc::ad_Client_QueryEvilmode () != 0.0f);
	if (t0)
	{
		qc::ad_Client_SetupEvilmode ();
		// else ad_Client_ResetEvilmode(-1);
	}
	else
	{
		qc::ad_Client_ResetEvilmode (-1.0f);
		// ad_SetupSpawnCoopLocations();
	}
	qc::ad_SetupSpawnCoopLocations ();
	// ad_SetupIntermissionCamera();
	qc::ad_SetupIntermissionCamera ();
	// ad_spot = ad_SelectSpawnPoint ();
	ad_spot = qc::ad_SelectSpawnPoint ().ofs ();
	// if (ad_spot.target) self.ad_target2 = ad_spot.target;
	if (E (ad_spot)->target.id ())
	{
		self.set (&qfields::ad_target2, E (ad_spot)->target);
		// else self.ad_target2 = "";
	}
	else
	{
		self.set (&qfields::ad_target2, qstr::empty);
		// if (ad_spot.ad_cameratarget) self.ad_cameratarget = ad_spot.ad_cameratarget;
	}
	if (E (ad_spot)->ad_cameratarget.id ())
	{
		self.set (&qfields::ad_cameratarget, E (ad_spot)->ad_cameratarget);
	}
	// self.ad_headmdl = ad_MODEL_PLAYER_HEAD;
	self.set (&qfields::ad_headmdl, game::Str (G->ad_MODEL_PLAYER_HEAD));
	// self.takedamage = ad_DAMAGE_AIM;
	self.set (&qfields::takedamage, G->VR_ATT_DAGGER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_WALK;
	self.set (&qfields::movetype, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// self.ad_show_hostile = 0;
	self.set (&qfields::ad_show_hostile, 0.0f);
	// self.ad_gibhealth = -40;
	self.set (&qfields::ad_gibhealth, -40.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_air_finished = time + ad_WATER_AIR;
	self.set (&qfields::ad_air_finished, G->time + G->IID_EMPATHY_SHIELDS_);
	// self.dmg = ad_WATER_DAMAGE;
	self.set (&qfields::dmg, G->VR_ATT_DAGGER_);
	// self.effects = 0;
	self.set (&qfields::effects, 0.0f);
	// self.ad_steplast = 1;
	self.set (&qfields::ad_steplast, 1.0f);
	// self.jump_flag = 0;
	self.set (&qfields::jump_flag, 0.0f);
	// self.ad_oldgravity = 0;    // Reset gravity effects
	self.set (&qfields::ad_oldgravity, 0.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;  // Standard feet sounds
	self.set (&qfields::ad_steptype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_suppressCenterPrint = ad_FALSE; // No centerprint active
	self.set (&qfields::ad_suppressCenterPrint, 0.0f);
	// if (world.ad_ckeyhint == ad_TRUE) self.ad_ckeyhint = ad_TRUE;
	if (E (G->world)->ad_ckeyhint == G->TRUE_)
	{
		self.set (&qfields::ad_ckeyhint, G->TRUE_);
	}
	// ad_ResetPowerSystem(self,0,ad_FALSE);  // Remove powerup effects (not vania)
	qc::ad_ResetPowerSystem (G->self, 0.0f, G->cVR_OffHand);
	// ad_ResetDebuffSystem(self);   // Reset/initialize debuff system
	qc::ad_ResetDebuffSystem (G->self);
	// self.enemy = world;
	self.set (&qfields::enemy, G->world);
	// ad_DecodeLevelParms ();
	qc::ad_DecodeLevelParms ();
	// if (ad_Client_QueryEvilmode()) self.weapon = ad_IT_AXE;
	t0 = QI (qc::ad_Client_QueryEvilmode () != 0.0f);
	if (t0)
	{
		self.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// else self.weapon = ad_W_BestWeapon (self); // Pick best weapon from inventory
	}
	else
	{
		self.set (&qfields::weapon, qc::ad_W_BestWeapon (G->self));
		// ad_W_SetCurrentAmmo (self);   // Update hud icons and v_model
	}
	qc::ad_W_SetCurrentAmmo (G->self);
	// self.ad_attack_finished = time;
	self.set (&qfields::ad_attack_finished, G->time);
	// self.ad_th_pain = ad_player_pain;
	self.set (&qfields::ad_th_pain, G->ad_player_pain);
	// self.ad_th_die = ad_player_death;
	self.set (&qfields::ad_th_die, G->ad_player_death);
	// self.deadflag = ad_DEAD_NO;   // The player is alive!
	self.set (&qfields::deadflag, 0.0f);
	// self.ad_pausetime = 0;     // make sure player has 0 velocity when spawning
	self.set (&qfields::ad_pausetime, 0.0f);
	// ad_update_hud_totals(ad_HUD_MONSTERS); // Make screen total is correct
	qc::ad_update_hud_totals (G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// ad_update_hud_totals(ad_HUD_SECRETS);  // Update monsters and secrets
	qc::ad_update_hud_totals (G->VR_ATT_DAGGER_);
	// self.ad_randomshells = self.ad_randomcells = 0;
	self.set (&qfields::ad_randomcells, 0.0f);
	self.set (&qfields::ad_randomshells, 0.0f);
	// self.origin = ad_spot.origin + '0 0 1';
	self.set (&qfields::origin, E (ad_spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	// if (ad_spot.mangle) self.angles = ad_spot.mangle;
	if (!qvnot (E (ad_spot)->mangle))
	{
		self.set (&qfields::angles, E (ad_spot)->mangle);
		// else self.angles = ad_spot.angles;
	}
	else
	{
		self.set (&qfields::angles, E (ad_spot)->angles);
		// self.v_angle = self.angles;
	}
	self.set (&qfields::v_angle, self->angles);
	// self.fixangle = ad_TRUE;    // turn this way immediately
	self.set (&qfields::fixangle, G->TRUE_);
	// setmodel (self, ad_MODEL_PLAYER_EYES);
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER_EYES));
	// ad_modelindex_eyes = self.modelindex;
	G->ad_modelindex_eyes = self->modelindex;
	// setmodel (self, ad_MODEL_PLAYER);
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER));
	// ad_modelindex_player = self.modelindex;
	G->ad_modelindex_player = self->modelindex;
	// self.ad_bbmins = ad_VEC_HULLSHORT_MIN; // -16 -16 -24, 16 16 32
	self.set (&qfields::ad_bbmins, G->VEC_HULL_MIN_);
	// self.ad_bbmaxs = ad_VEC_HULLSHORT_MAX;
	self.set (&qfields::ad_bbmaxs, G->VEC_HULL_MAX_);
	// setsize (self, self.ad_bbmins, self.ad_bbmaxs);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	// self.view_ofs = '0 0 22';
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	// ad_player_stand1 ();
	game::playFrame (G->ad_player_stand1, self);
	// if (self.ad_cameratarget != "" && coop == 0) {
	if (QCPP_SNE (self->ad_cameratarget, qstr::empty) && (G->coop == 0.0f))
	{
		// self.enemy = find(world, targetname, self.ad_cameratarget);
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->ad_cameratarget));
		// if (self.enemy.ad_classtype == ad_CT_MISCCAM) {
		if (!(E (self->enemy)->ad_classtype == G->ad_CT_MISCCAM))
		{
			return;
		}
		// ad_cam_focus = self.enemy;   // Camera
		G->ad_cam_focus = self->enemy;
		// ad_cam_client = self;    // Player
		G->ad_cam_client = G->self;
		// ad_cam_startup = ad_TRUE;    // Special start
		G->ad_cam_startup = G->TRUE_;
		// ad_cam_active = ad_CINECAM_SETUP;  // Lets begin!
		G->ad_cam_active = G->TRUE_;
		// };
		return;
	}
	// if (deathmatch || coop) {
	if (G->deathmatch || G->coop)
	{
		// makevectors(self.angles);
		bi::makevectors (self->angles);
		// ad_spawn_tfog (self.origin + v_forward*20);
		qc::ad_spawn_tfog (self->origin + (G->v_forward * 20.0f));
	}
	// ad_spawn_tdeath (self.origin, self);
	qc::ad_spawn_tdeath (self->origin, G->self);
	// };
}

// ad/ad_client.qc:877
void ad_Client_LadderSounds (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_LadderSounds);
	float ad_rndsound, t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// if (ad_query_configflag(ad_SVR_FOOTSTEP) == ad_TRUE) return;
	F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	if (F (OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_targ.ad_entladder.sounds == 4) return;
	if (E (E (ad_targ)->ad_entladder)->sounds == 4.0f)
	{
		return;
	}
	// ad_rndsound = random();
	ad_rndsound = qbi::random ();
	// if (ad_rndsound < 0.25 && ad_targ.ad_entladder.noise1)
	t0 = ad_rndsound < 0.25f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise1.id ();
	}
	if (t0 && QF (t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise1, 1, ad_ATTN_NORM);
		qc::sound (ad_targ,
		           G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		           Str (QI (E (E (ad_targ)->ad_entladder)->noise1.bits ())),
		           1.0f,
		           G->TRUE_);
		// };
		return;
	}
	// else if (ad_rndsound < 0.5 && ad_targ.ad_entladder.noise2)
	t0 = ad_rndsound < 0.5f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise2.id ();
	}
	if (t0 && QF (t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise2, 1, ad_ATTN_NORM);
		qc::sound (ad_targ,
		           G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		           Str (QI (E (E (ad_targ)->ad_entladder)->noise2.bits ())),
		           1.0f,
		           G->TRUE_);
		// };
		return;
	}
	// else if (ad_rndsound < 0.75 && ad_targ.ad_entladder.noise3)
	t0 = ad_rndsound < 0.75f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise3.id ();
	}
	if (t0 && QF (t1))
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise3, 1, ad_ATTN_NORM);
		qc::sound (ad_targ,
		           G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		           Str (QI (E (E (ad_targ)->ad_entladder)->noise3.bits ())),
		           1.0f,
		           G->TRUE_);
		// };
		return;
	}
	// else if (ad_targ.ad_entladder.noise4)
	if (E (E (ad_targ)->ad_entladder)->noise4.id ())
	{
		// sound (ad_targ, ad_CHAN_BODY, ad_targ.ad_entladder.noise4, 1, ad_ATTN_NORM);
		qc::sound (ad_targ,
		           G->QVR_HS_RIGHT_SHOULDER_HOLSTER_,
		           Str (QI (E (E (ad_targ)->ad_entladder)->noise4.bits ())),
		           1.0f,
		           G->TRUE_);
	}
	// };
}

// ad/ad_client.qc:897
void ad_PlayerPreThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerPreThink);
	float t0;
	int t1;
	// if (ad_chaoscount <= 2) {
	if (G->ad_chaoscount <= 2.0f)
	{
		// ad_chaoscount = ad_chaoscount + 1;
		G->ad_chaoscount = G->ad_chaoscount + 1.0f;
		// if (ad_framecount > ad_RND_FRAMECOUNT) {
		if (G->ad_framecount > G->ad_RND_OFFSET)
		{
			// ad_Client_SyncPrevEvilmode();
			qc::ad_Client_SyncPrevEvilmode ();
			// if (ad_rnd_CheckNoQuickLoad()) {
			t0 = qc::ad_rnd_CheckNoQuickLoad () != 0.0f;
			if (QI (t0))
			{
				// dprint("\b[RND_SYNC]\b FC ("); dprint(ftos(ad_framecount));
				// dprint(") Skill 4 death detected!\n");
				game::dprint (qstr::fc, G->ad_framecount, qstr::skill_4_death_detected_nl);
				// ad_chaoscount = 10;
				G->ad_chaoscount = 10.0f;
				// ad_framecount = ad_framecount + ad_RND_FRAMECOUNT;
				G->ad_framecount = G->ad_framecount + G->ad_RND_OFFSET;
				// else {
				// dprint("\b[RND_SYNC]\b FC ("); dprint(ftos(ad_framecount));
			}
			else
			{
				// dprint(") Save Game Found!\n");
				game::dprint (qstr::fc, G->ad_framecount, qstr::save_game_found_nl);
				// if (ad_chaoscount == 2) {
			}
		}
		if (G->ad_chaoscount == 2.0f)
		{
			// if (ad_rnd_CheckSaveGameReboot()) {
			t0 = qc::ad_rnd_CheckSaveGameReboot () != 0.0f;
			if (QI (t0))
			{
				// localcmd ("restart\n");
				bi::localcmd (qstr::restart_nl);
				// ad_prethink = ad_postthink = ad_TRUE;
				G->ad_postthink = G->TRUE_;
				G->ad_prethink = G->TRUE_;
				// return;
				return;
			}
			// if (ad_prethink == ad_FALSE) {
		}
	}
	if (G->ad_prethink == G->cVR_OffHand)
	{
		// ad_prethink = ad_TRUE;   // prethink flag complete
		G->ad_prethink = G->TRUE_;
		// ad_postthink = ad_FALSE;   // postthink flag reset
		G->ad_postthink = G->cVR_OffHand;
		// ad_sync_configflag();   // Setup and sync serverflag
		qc::ad_sync_configflag ();
		// self.ad_air_finished = time + ad_WATER_AIR;
		game::self ().set (&qfields::ad_air_finished, G->time + G->IID_EMPATHY_SHIELDS_);
		// ad_ext_active = cvar("pr_checkextension");
		G->ad_ext_active = bi::cvar (qstr::pr_checkextension);
		// if (!ad_ext_active) {
		if (!QI (G->ad_ext_active))
		{
			// ad_engine = ad_ENG_FITZ;
			G->ad_engine = G->TRUE_;
			// ad_ext_dppart = ad_ext_dpfog = ad_ext_dpsurf = ad_FALSE;
			G->ad_ext_dpsurf = G->cVR_OffHand;
			G->ad_ext_dpfog = G->cVR_OffHand;
			G->ad_ext_dppart = G->cVR_OffHand;
			// ad_ext_dprain = ad_ext_dpsnow = ad_FALSE;
			G->ad_ext_dpsnow = G->cVR_OffHand;
			G->ad_ext_dprain = G->cVR_OffHand;
		}
		// if (ad_trig_cdtrack > 0) ad_trigger_cdtrack_change();
		if (G->ad_trig_cdtrack > 0.0f)
		{
			qc::ad_trigger_cdtrack_change (game::self ());
		}
		// if (ad_trig_skybox != "") ad_trigger_skybox_change(self);
		if (QI (QCPP_SNE (G->ad_trig_skybox, qstr::empty)))
		{
			qc::ad_trigger_skybox_change (G->self);
		}
		// if (ad_map_gravity != ad_DEF_GRAVITY) {
		if (G->ad_map_gravity != G->ad_DEF_GRAVITY)
		{
			// cvar_set("sv_gravity", ftos(ad_map_gravity));
			bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (G->ad_map_gravity).bits ())));
		}
		// if (ad_intermission_running > 0) { ad_impulse_notvalid(); ad_CycleIntermissionCamera(); return; }
	}
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CycleIntermissionCamera ();
		return;
	}
	// if (ad_secloc_running > 0) { ad_impulse_notvalid(); ad_CheckSecretCamera(); return; }
	if (G->ad_secloc_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CheckSecretCamera (game::self ());
		return;
	}
	// if (self.ad_entactive && self.ad_entattachment)
	t0 = E (G->self)->ad_entactive;
	if (t0 && E (G->self)->ad_entattachment.bits ())
	{
		// setorigin(self.ad_entattachment, self.origin);
		bi::setorigin (E (G->self)->ad_entattachment, E (G->self)->origin);
	}
	// if (ad_cinematic_running > 0) { ad_impulse_notvalid(); return; }
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		return;
	}
	// if (ad_skill != ad_oskill) {
	if (G->ad_skill != G->ad_oskill)
	{
		// if (ad_Client_QueryEvilskill()) {
		t0 = qc::ad_Client_QueryEvilskill () != 0.0f;
		if (QI (t0))
		{
			// ad_Client_SetupEvilmode();
			qc::ad_Client_SetupEvilmode ();
			// ad_Client_DispEvilmsg();
			qc::ad_Client_DispEvilmsg (game::self ());
			// else ad_Client_ResetEvilmode(ad_oskill);
		}
		else
		{
			qc::ad_Client_ResetEvilmode (G->ad_oskill);
			// ad_oskill = ad_skill;
		}
		G->ad_oskill = G->ad_skill;
	}
	// makevectors (self.v_angle);
	bi::makevectors (E (G->self)->v_angle);
	// ad_CheckRules ();
	qc::ad_CheckRules (game::self ());
	// ad_WaterMove ();
	qc::ad_WaterMove ();
	// if (self.waterlevel == 2) ad_CheckWaterJump ();
	if (E (G->self)->waterlevel == 2.0f)
	{
		qc::ad_CheckWaterJump (game::self ());
	}
	// if (self.deadflag >= ad_DEAD_DEAD) {
	if (E (G->self)->deadflag >= G->VR_ATT_DAGGER_)
	{
		// ad_ClientDeath ();
		qc::ad_ClientDeath ();
		// return;
		return;
	}
	// if (self.deadflag == ad_DEAD_DYING) return;
	if (E (G->self)->deadflag == G->TRUE_)
	{
		return;
	}
	// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS && self.flags & ad_FL_ONGROUND)
	t0 = (float)((int)E (G->self)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_);
	t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_));
	}
	if (t0 && QF (t1))
	{
		// self.ad_jumpboots_onground = ad_TRUE;
		game::self ().set (&qfields::ad_jumpboots_onground, G->TRUE_);
	}
	// ad_GrappleHook_Client();
	qc::ad_GrappleHook_Client (game::self ());
	// if (self.ad_onladder == ad_LADDER_JUMP) {
	if (E (G->self)->ad_onladder == G->TRUE_)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		game::self ().set (&qfields::ad_onladder, 0.0f);
		// if (ad_ext_fteskin && self.ad_entladder.skin == -16) {
		t0 = G->ad_ext_fteskin != 0.0f;
		if (QI (t0))
		{
			t0 = E (E (G->self)->ad_entladder)->skin == -16.0f;
		}
		if (G->ad_ext_fteskin && t0)
		{
			// if (self.ad_timeladder < time && self.velocity_x != 0 && self.velocity_y != 0) {
			t0 = E (G->self)->ad_timeladder < G->time;
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.x != 0.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (G->self)->velocity.y != 0.0f);
			}
			if (t0 && QF (t1))
			{
				// self.ad_timeladder = time + self.ad_entladder.waitmin;
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				// ad_Client_LadderSounds(self);
				qc::ad_Client_LadderSounds (G->self);
			}
			// else if (self.button2) {
		}
		else if (E (G->self)->button2 != 0.0f)
		{
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// self.velocity_z = self.ad_entladder.speed;
			QSETF (G->self, fld::velocity_z, 489988, E (E (G->self)->ad_entladder)->speed);
			// self.gravity = 0.0000001;
			game::self ().set (&qfields::gravity, 1.00000001e-07f);
			// if (self.ad_timeladder < time) {
			if (E (G->self)->ad_timeladder < G->time)
			{
				// self.ad_timeladder = time + self.ad_entladder.waitmin;
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				// ad_Client_LadderSounds(self);
				qc::ad_Client_LadderSounds (G->self);
			}
			// else {
			// self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			game::self ().set (&qfields::flags,
			                   (float)((int)E (G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// self.velocity = 0.9 * self.velocity;
			game::self ().set (&qfields::velocity, 0.899999976f * E (G->self)->velocity);
			// self.velocity_z = 0;
			QSETF (G->self, fld::velocity_z, 490011, 0.0f);
			// else if (self.ad_onladder == ad_LADDER_VEL) {
		}
	}
	else if (E (G->self)->ad_onladder == G->VR_ATT_DAGGER_)
	{
		// if (self.button2) {
		if (E (G->self)->button2 != 0.0f)
		{
			// self.ad_blockladder = time + 0.1;
			game::self ().set (&qfields::ad_blockladder, G->time + 0.100000001f);
			// self.flags = self.flags - ad_FL_ONGROUND;
			game::self ().set (&qfields::flags, E (G->self)->flags - G->FL_ONGROUND_);
			// ad_PlayerJump ();
			qc::ad_PlayerJump (game::self ());
			// else self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			game::self ().set (&qfields::flags,
			                   (float)((int)E (G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// self.ad_onladder = ad_LADDER_NONE;
		}
		game::self ().set (&qfields::ad_onladder, 0.0f);
		// else {
		// if (self.ad_oldgravity > 0) self.gravity = self.ad_oldgravity;
	}
	else
	{
		if (E (G->self)->ad_oldgravity > 0.0f)
		{
			game::self ().set (&qfields::gravity, E (G->self)->ad_oldgravity);
			// else self.gravity = 1;
		}
		else
		{
			game::self ().set (&qfields::gravity, 1.0f);
			// if (self.button2) ad_PlayerJump ();
		}
		if (E (G->self)->button2 != 0.0f)
		{
			qc::ad_PlayerJump (game::self ());
			// else self.flags = self.flags | ad_FL_JUMPRELEASED;
		}
		else
		{
			game::self ().set (&qfields::flags,
			                   (float)((int)E (G->self)->flags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
			// if (time < self.ad_pausetime) self.velocity = '0 0 0';
		}
	}
	if (G->time < E (G->self)->ad_pausetime)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
	// };
}

// ad/ad_client.qc:1109
void ad_PlayerPostThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerPostThink);
	float t0, t1;
	glm::vec3 v0;
	// if (ad_prethink == ad_TRUE && ad_postthink == ad_FALSE) {
	if ((G->ad_prethink == G->TRUE_) && (G->ad_postthink == G->cVR_OffHand))
	{
		// if (self.flags & ad_FL_CLIENT) {
		if ((float)((int)E (G->self)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// ad_postthink = ad_TRUE;   // postthink flag complete
			G->ad_postthink = G->TRUE_;
			// ad_mapvar_cvar = ad_TRUE;   // Map Variable are live
			G->ad_mapvar_cvar = G->TRUE_;
			// if (ad_rnd_CheckNoQuickLoad() && ad_framecount > ad_RND_FRAMECOUNT) {
			t0 = qc::ad_rnd_CheckNoQuickLoad ();
			if (t0 && (G->ad_framecount > G->ad_RND_OFFSET))
			{
				// self.deathtype = "loadingevil";
				game::self ().set (&qfields::deathtype, qstr::loadingevil);
				// ad_centerprint(self,"Cannot resurrect EVIL mode!?!\n");
				qc::ad_centerprint (G->self, qstr::cannot_resurrect_evil_mode_nl);
				// ad_T_Damage(self, world, world, ad_MEGADEATH, ad_NOARMOR);
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_MEGADEATH, G->VR_ATT_DAGGER_);
				// return;
				return;
			}
			// if (!self.ad_cshift_upd) self.ad_cshift_time = -1;
			if (!QI (E (G->self)->ad_cshift_upd))
			{
				game::self ().set (&qfields::ad_cshift_time, -1.0f);
			}
			// if (world.ad_water_alpha) {
			if (E (G->world)->ad_water_alpha != 0.0f)
			{
				// ad_liquid_alpha = world.ad_water_alpha;
				G->ad_liquid_alpha = E (G->world)->ad_water_alpha;
				// stuffcmd(self, "\nr_wateralpha ");
				qc::stuffcmd (G->self, qstr::nl_r_wateralpha);
				// ad_lftos(self, ad_liquid_alpha ,1,3, ad_BUFFER_STUFFCMD);
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, G->TRUE_);
				// stuffcmd(self, "\n");
				qc::stuffcmd (G->self, qstr::nl_2);
				// dprint("\b[CLIENT]\b Water Alpha (");
				bi::dprint (qstr::water_alpha);
				// ad_lftos(self, ad_liquid_alpha ,1,3, ad_BUFFER_DPRINT);
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
				// dprint(")\n");
				bi::dprint (qstr::nl);
				// else ad_liquid_alpha = cvar("r_wateralpha");
			}
			else
			{
				G->ad_liquid_alpha = bi::cvar (qstr::r_wateralpha);
				// ad_autoaim_cvar = cvar("sv_aim");
			}
			G->ad_autoaim_cvar = bi::cvar (qstr::sv_aim);
			// if (ad_fog_active) ad_change_fog(self);
			if (G->ad_fog_active != 0.0f)
			{
				qc::ad_change_fog (G->self);
				// else ad_setup_fog_controller();
			}
			else
			{
				qc::ad_setup_fog_controller (game::self ());
				// if (ad_skyfog_active) ad_change_skyfog(self);
			}
			if (G->ad_skyfog_active != 0.0f)
			{
				qc::ad_change_skyfog (G->self);
				// else ad_setup_skyfog_controller();
			}
			else
			{
				qc::ad_setup_skyfog_controller (game::self ());
				// ad_display_configflag();
			}
			qc::ad_display_configflag (game::self ());
			// ad_display_version();
			qc::ad_display_version (game::self ());
			// ad_warning_chaosmode();
			qc::ad_warning_chaosmode (game::self ());
		}
		// if (ad_intermission_running > 0) return;
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	// if (ad_secloc_running > 0) return;
	if (G->ad_secloc_running > 0.0f)
	{
		return;
	}
	// if (ad_cinematic_running > 0) {
	if (G->ad_cinematic_running > 0.0f)
	{
		// if (ad_cam_client == self && ad_cam_locked) {
		if ((G->ad_cam_client == G->self) && G->ad_cam_locked)
		{
			// if (ad_cam_movement) {
			if (G->ad_cam_movement != 0.0f)
			{
				// if (ad_cam_track.ad_attack_finished < time) {
				if (E (G->ad_cam_track)->ad_attack_finished < G->time)
				{
					// if (!ad_CheckZeroVector(ad_cam_track.enemy.origin))
					t0 = qc::ad_CheckZeroVector (E (E (G->ad_cam_track)->enemy)->origin);
					if (!QI (t0))
					{
						// setorigin(self, ad_cam_track.enemy.origin);
						bi::setorigin (G->self, E (E (G->ad_cam_track)->enemy)->origin);
					}
					// ad_cam_movement = ad_FALSE;
					G->ad_cam_movement = G->cVR_OffHand;
					// else {
					// if (ad_cam_bezier) {
				}
				else if (G->ad_cam_bezier != 0.0f)
				{
					// ad_cam_track.delay = ad_cam_track.wait - (ad_cam_track.ad_attack_finished - time);
					t0 = E (G->ad_cam_track)->wait - (E (G->ad_cam_track)->ad_attack_finished - G->time);
					G->ad_cam_track.set (&qfields::delay, t0);
					// ad_cam_track.origin = ad_bezier_curve(ad_cam_track.ad_pos4, ad_cam_track.ad_pos5, ad_cam_track.ad_pos6, ad_cam_track.wait, ad_cam_track.delay);
					QSETV (OFS_RETURN,
					       qc::ad_bezier_curve (E (G->ad_cam_track)->ad_pos4,
					                            E (G->ad_cam_track)->ad_pos5,
					                            E (G->ad_cam_track)->ad_pos6,
					                            E (G->ad_cam_track)->wait,
					                            E (G->ad_cam_track)->delay));
					QSETV3 (G->ad_cam_track, fld::origin, 490181, QV (OFS_RETURN));
					// if (!ad_CheckZeroVector(ad_cam_track.origin))
					t0 = qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin);
					if (!QI (t0))
					{
						// setorigin(self, ad_cam_track.origin);
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
					// else {
					// if (!ad_CheckZeroVector(ad_cam_track.origin))
				}
				else
				{
					t0 = qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin);
					if (!QI (t0))
					{
						// setorigin(self, ad_cam_track.origin);
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
					// if (ad_cam_focus.ad_focalpoint > 0) {
				}
			}
			if (E (G->ad_cam_focus)->ad_focalpoint > 0.0f)
			{
				// self.ad_angletarget = ad_cam_focus.ad_angletarget;
				game::self ().set (&qfields::ad_angletarget, E (G->ad_cam_focus)->ad_angletarget);
				// ad_TargetMovedir(self, ad_TRUE);
				qc::ad_TargetMovedir (game::self (), G->self, G->TRUE_);
				// ad_cam_newangle = vectoangles(self.movedir);
				G->ad_cam_newangle = bi::vectoangles (E (G->self)->movedir);
				// if (!ad_cam_lastanglevalid) {
				if (!QI (G->ad_cam_lastanglevalid))
				{
					// ad_cam_lastanglevalid = ad_TRUE;
					G->ad_cam_lastanglevalid = G->TRUE_;
					// ad_cam_lastangle = ad_cam_newangle;
					G->ad_cam_lastangle = G->ad_cam_newangle;
				}
				// ad_cam_newangle = ad_vectormod(ad_cam_newangle);
				G->ad_cam_newangle = qc::ad_vectormod (G->ad_cam_newangle);
				// ad_cam_lastangle = ad_vectormod(ad_cam_lastangle);
				G->ad_cam_lastangle = qc::ad_vectormod (G->ad_cam_lastangle);
				// if (ad_camera_check_anglezero(ad_cam_newangle_x, ad_cam_lastangle_x)) {
				t0 = qc::ad_camera_check_anglezero (G->ad_cam_newangle.x, G->ad_cam_lastangle.x) != 0.0f;
				if (QI (t0))
				{
					// if (ad_cam_newangle_x > ad_cam_lastangle_x) ad_cam_newangle_x -= 360;
					if (G->ad_cam_newangle.x > G->ad_cam_lastangle.x)
					{
						G->ad_cam_newangle.x = G->ad_cam_newangle.x - 360.0f;
						// else ad_cam_lastangle_x -= 360;
					}
					else
					{
						G->ad_cam_lastangle.x = G->ad_cam_lastangle.x - 360.0f;
						// if (ad_camera_check_anglezero(ad_cam_newangle_y, ad_cam_lastangle_y)) {
					}
				}
				t0 = qc::ad_camera_check_anglezero (G->ad_cam_newangle.y, G->ad_cam_lastangle.y) != 0.0f;
				if (QI (t0))
				{
					// if (ad_cam_newangle_y > ad_cam_lastangle_y) ad_cam_newangle_y -= 360;
					if (G->ad_cam_newangle.y > G->ad_cam_lastangle.y)
					{
						G->ad_cam_newangle.y = G->ad_cam_newangle.y - 360.0f;
						// else ad_cam_lastangle_y -= 360;
					}
					else
					{
						G->ad_cam_lastangle.y = G->ad_cam_lastangle.y - 360.0f;
						// if (ad_camera_check_anglezero(ad_cam_newangle_z, ad_cam_lastangle_z)) {
					}
				}
				t0 = qc::ad_camera_check_anglezero (G->ad_cam_newangle.z, G->ad_cam_lastangle.z) != 0.0f;
				if (QI (t0))
				{
					// if (ad_cam_newangle_z > ad_cam_lastangle_z) ad_cam_newangle_z -= 360;
					if (G->ad_cam_newangle.z > G->ad_cam_lastangle.z)
					{
						G->ad_cam_newangle.z = G->ad_cam_newangle.z - 360.0f;
						// else ad_cam_lastangle_z -= 360;
					}
					else
					{
						G->ad_cam_lastangle.z = G->ad_cam_lastangle.z - 360.0f;
						// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
					}
				}
				G->ad_cam_focus.set (&qfields::ad_angleblend, G->ad_CINECAM_ANGLEBLEND);
				// ad_cam_angle = (ad_cam_newangle * ad_cam_focus.ad_angleblend) + (ad_cam_lastangle * (1 - ad_cam_focus.ad_angleblend));
				v0 = G->ad_cam_newangle * E (G->ad_cam_focus)->ad_angleblend;
				G->ad_cam_angle = v0 + (G->ad_cam_lastangle * (1.0f - E (G->ad_cam_focus)->ad_angleblend));
				// ad_cam_angle = ad_vectormod(ad_cam_angle);
				G->ad_cam_angle = qc::ad_vectormod (G->ad_cam_angle);
				// ad_cam_lastangle = ad_cam_angle;
				G->ad_cam_lastangle = G->ad_cam_angle;
				// ad_cam_angle_x = -ad_cam_angle_x;
				G->ad_cam_angle.x = 0.0f - G->ad_cam_angle.x;
				// self.angles = self.v_angle = ad_cam_angle;
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
				// else {
				// self.angles = self.v_angle = ad_cam_angle;
			}
			else
			{
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
				// self.angles_z = 0;
				QSETF (G->self, fld::angles_z, 490271, 0.0f);
				// self.fixangle = ad_TRUE;
			}
			game::self ().set (&qfields::fixangle, G->TRUE_);
		}
		// return;
		return;
	}
	// if (self.deadflag) return;
	if (E (G->self)->deadflag != 0.0f)
	{
		return;
	}
	// if (self.ad_target2 != "") {
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		// ad_trigger_strs(self.ad_target2, self); self.ad_target2 = "";
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_target2.bits ())), G->self);
		game::self ().set (&qfields::ad_target2, qstr::empty);
	}
	// ad_W_WeaponFrame ();
	qc::ad_W_WeaponFrame ();
	// if (ad_map_fallspeeddebug == ad_TRUE && ad_developer == 1 && self.jump_flag != 0) {
	t1 = G->ad_developer == 1.0f;
	t0 = (G->ad_map_fallspeeddebug == G->TRUE_) && t1;
	if (QI (t0))
	{
		t1 = E (G->self)->jump_flag != 0.0f;
	}
	if (t0 && t1)
	{
		// dprint(ftos(self.jump_flag)); dprint(" ");
		game::dprint (E (G->self)->jump_flag, qstr::space);
	}
	// if (self.velocity_z == 0 && !(self.flags & ad_FL_ONGROUND) && ad_postthink) {
	t0 = E (G->self)->velocity.z == 0.0f;
	if (QI (t0))
	{
		t1 = !(float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if ((t0 && t1) && G->ad_postthink)
	{
		// if (self.ad_jumptimer < time && self.movetype != ad_MOVETYPE_NOCLIP ) {
		t0 = E (G->self)->ad_jumptimer < G->time;
		if (QI (t0))
		{
			t1 = E (G->self)->movetype != G->FL_CLIENT_;
		}
		if (t0 && t1)
		{
			// self.ad_jumptimer = time + 0.1;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_jumptimer, 490320));
			QCPP_STOREP (QI (t1), QI (G->time + 0.100000001f));
			// self.ad_jumptouch = findradius(self.origin, 96);
			RadiusList inRange (E (G->self)->origin, 96.0f);
			game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			// while (self.ad_jumptouch) {
			for (;;)
			{
				frame.loop ();
				if (!E (G->self)->ad_jumptouch)
					break;
				// if (self.ad_jumptouch.ad_classtype == ad_CT_FUNCBREAKMDL) {
				if (E (E (G->self)->ad_jumptouch)->ad_classtype == G->ad_CT_FUNCBREAKMDL)
				{
					// if (self.ad_jumptouch.spawnflags & ad_BREAK_NOSHOOT) {
					if ((float)((int)E (E (G->self)->ad_jumptouch)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
					{
						// self.ad_jumptimer = time + 2;
						game::self ().set (&qfields::ad_jumptimer, G->time + 2.0f);
						// dprint("[SLIDING] Unbreakable obj at ");
						// dprint(vtos(self.ad_jumptouch.origin));
						// dprint("\n");
						game::dprint (qstr::sliding_unbreakable_obj_at, E (E (G->self)->ad_jumptouch)->origin, qstr::nl_2);
						// else {
						// if ( (self.ad_jumptouch.origin_z + self.ad_jumptouch.ad_bbmaxs_z) < self.origin_z-self.view_ofs_z &&
					}
					else
					{
						t0 = E (E (G->self)->ad_jumptouch)->origin.z + E (E (G->self)->ad_jumptouch)->ad_bbmaxs.z;
						t1 = E (G->self)->origin.z - E (G->self)->view_ofs.z;
						t0 = t0 < t1;
						if (QI (t0))
						{
							// vlen(self.ad_jumptouch.origin - self.origin) <= 64) {
							t1 = qbi::vlen (E (E (G->self)->ad_jumptouch)->origin - E (G->self)->origin) <= 64.0f;
						}
						if (t0 && t1)
						{
							// self.ad_jumptouch.ad_jumpsquash = ad_TRUE;
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_jumpsquash, G->TRUE_);
							// self.ad_jumptouch.ad_nodebuginfo = ad_TRUE;
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_nodebuginfo, G->TRUE_);
							// ad_trigger_ent(self.ad_jumptouch, self);
							qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_jumptouch.bits ())), G->self);
						}
						// self.ad_jumptouch = self.ad_jumptouch.chain;
					}
				}
				game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			}
			// }
		}
		// if ((self.jump_flag < ad_map_fallspeedlow) && (self.flags & ad_FL_ONGROUND) && (self.health > 0)) {
	}
	t0 = E (G->self)->jump_flag < G->ad_map_fallspeedlow;
	if (QI (t0))
	{
		t1 = (float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_);
	}
	if ((t0 && t1) && E (G->self)->health > 0.0f)
	{
		// if (self.watertype == ad_CONTENT_WATER) {
		if (E (G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound (self, ad_CHAN_BODY, "player/h2ojump.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_h2ojump_wav, 1.0f, G->TRUE_);
			// if (ad_map_falldmgwater > 0) {
			if (G->ad_map_falldmgwater > 0.0f)
			{
				// ad_T_Damage (self, world, world, ad_map_falldmgwater, ad_DAMARMOR);
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmgwater, G->TRUE_);
				// sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land_wav, 1.0f, G->TRUE_);
				// self.deathtype = "falling";
				game::self ().set (&qfields::deathtype, qstr::falling);
			}
			// else if (self.jump_flag < ad_map_fallspeedhigh) {
		}
		else if (E (G->self)->jump_flag < G->ad_map_fallspeedhigh)
		{
			// if (ad_map_falldmg > 0) {
			if (G->ad_map_falldmg > 0.0f)
			{
				// ad_T_Damage (self, world, world, ad_map_falldmg, ad_DAMARMOR);
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmg, G->TRUE_);
				// sound (self, ad_CHAN_VOICE, "player/land2.wav", 1, ad_ATTN_NORM);
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land2_wav, 1.0f, G->TRUE_);
				// self.deathtype = "falling";
				game::self ().set (&qfields::deathtype, qstr::falling);
				// else sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
			}
			else
			{
				qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land_wav, 1.0f, G->TRUE_);
				// else
				// sound (self, ad_CHAN_VOICE, "player/land.wav", 1, ad_ATTN_NORM);
			}
		}
		else
		{
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_land_wav, 1.0f, G->TRUE_);
			// self.jump_flag = 0;
		}
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	// if (self.ad_touchedliquid < time && self.ad_touchedsound != "") {
	if (E (G->self)->ad_touchedliquid < G->time && QCPP_SNE (E (G->self)->ad_touchedsound, qstr::empty))
	{
		// sound (self, ad_CHAN_BODY, self.ad_touchedsound, 1, ad_ATTN_NORM);
		qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (QI (E (G->self)->ad_touchedsound.bits ())), 1.0f, G->TRUE_);
		// self.ad_touchedsound = "";
		game::self ().set (&qfields::ad_touchedsound, qstr::empty);
	}
	// if (!(self.flags & ad_FL_ONGROUND)) self.jump_flag = self.velocity_z;
	if (!QI ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_)))
	{
		game::self ().set (&qfields::jump_flag, E (G->self)->velocity.z);
		// else self.jump_flag = 0;
	}
	else
	{
		game::self ().set (&qfields::jump_flag, 0.0f);
		// ad_ClientPowerups ();
	}
	qc::ad_ClientPowerups (game::self ());
	// ad_ClientDeBuff ();
	qc::ad_ClientDeBuff ();
	// };
}

// ad/ad_client.qc:1393
void ad_PlayerJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerJump);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.flags & ad_FL_WATERJUMP) return;
	if ((float)((int)self->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		return;
	}
	// if (self.waterlevel >= 2) {
	if (self->waterlevel >= 2.0f)
	{
		// if (self.watertype == ad_CONTENT_WATER) self.velocity_z = 100;
		if (self->watertype == G->CONTENT_WATER_)
		{
			QSETF (self, fld::velocity_z, 490493, 100.0f);
			// else if (self.watertype == ad_CONTENT_SLIME) self.velocity_z = 80;
		}
		else if (self->watertype == G->CONTENT_SLIME_)
		{
			QSETF (self, fld::velocity_z, 490499, 80.0f);
			// else self.velocity_z = 50;
		}
		else
		{
			QSETF (self, fld::velocity_z, 490502, 50.0f);
			// if (self.ad_swim_flag < time) {
		}
		if (self->ad_swim_flag < G->time)
		{
			// self.ad_swim_flag = time + 1;
			self.set (&qfields::ad_swim_flag, G->time + 1.0f);
			// if (random() < 0.5) sound (self, ad_CHAN_BODY, "misc/water1.wav", 1, ad_ATTN_NORM);
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_water1_wav, 1.0f, G->TRUE_);
				// return;
				return;
			}
			// else sound (self, ad_CHAN_BODY, "misc/water2.wav", 1, ad_ATTN_NORM);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_water2_wav, 1.0f, G->TRUE_);
		}
		// return;
		return;
	}
	// if (self.ad_moditems & ad_IT_ARTJUMPBOOTS) {
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_) != 0.0f)
	{
		// if(self.flags & ad_FL_ONGROUND) {
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// if (!(self.flags & ad_FL_JUMPRELEASED)) return;
			if (!QI ((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
			{
				return;
			}
			// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
			t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::flags, t0);
			// self.button2 = 0;
			self.set (&qfields::button2, 0.0f);
			// self.ad_jumpboots_sound = ad_FALSE;
			self.set (&qfields::ad_jumpboots_sound, 0.0f);
			// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
			t0 = self->flags - (float)((int)self->flags & (int)G->FL_ONGROUND_);
			self.set (&qfields::flags, t0);
			// self.ad_jumpboots_onground = ad_FALSE;
			self.set (&qfields::ad_jumpboots_onground, 0.0f);
			// self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
			self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
			// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3A, 1, ad_ATTN_NORM);
			qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3A), 1.0f, G->TRUE_);
			// self.velocity_z = self.velocity_z + ad_map_jumpheight;
			QSETF (self, fld::velocity_z, 490568, self->velocity.z + G->ad_map_jumpheight);
			// else {
			// if(self.ad_jumpboots_airmax == -1 || self.ad_jumpboots_airlvl >= 1 || self.ad_jumpboots_onground) {
		}
		else
		{
			t0 = self->ad_jumpboots_airmax == -1.0f;
			if (!QI (t0))
			{
				t1 = QI (self->ad_jumpboots_airlvl >= 1.0f);
			}
			t0 = t0 || QF (t1);
			if (t0 || self->ad_jumpboots_onground)
			{
				// if (!(self.flags & ad_FL_JUMPRELEASED)) return;
				if (!QI ((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
				{
					return;
				}
				// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
				t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
				self.set (&qfields::flags, t0);
				// self.button2 = 0;
				self.set (&qfields::button2, 0.0f);
				// self.ad_jumpboots_sound = time + 0.4;
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.400000006f);
				// if (self.ad_jumpboots_onground) self.ad_jumpboots_airlvl = self.ad_jumpboots_airmax;
				if (self->ad_jumpboots_onground != 0.0f)
				{
					self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
				}
				// self.ad_jumpboots_onground = ad_FALSE;
				self.set (&qfields::ad_jumpboots_onground, 0.0f);
				// self.ad_jumpboots_airlvl = self.ad_jumpboots_airlvl - 1;
				self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl - 1.0f);
				// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3B, 1, ad_ATTN_NORM);
				qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3B), 1.0f, G->TRUE_);
				// self.velocity_z = self.ad_jumpboots_height;
				QSETF (self, fld::velocity_z, 490614, self->ad_jumpboots_height);
				// else {
				// if (self.ad_jumpboots_sound < time) {
			}
			else if (self->ad_jumpboots_sound < G->time)
			{
				// self.ad_jumpboots_sound = time + 0.2;
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.200000003f);
				// sound (self, ad_CHAN_BODY, ad_SOUND_ARTJUMPBOOTS3C, 1, ad_ATTN_NORM);
				qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_ARTJUMPBOOTS3C), 1.0f, G->TRUE_);
			}
			// if (self.ad_jumpboots_forward > 0) {
		}
		if (!(self->ad_jumpboots_forward > 0.0f))
		{
			return;
		}
		// self.pos1 = self.origin;
		self.set (&qfields::pos1, self->origin);
		// self.pos2 = self.velocity;
		self.set (&qfields::pos2, self->velocity);
		// self.pos1_z = self.pos2_z = 0;
		QSETF (self, fld::pos2_z, 490638, 0.0f);
		QSETF (self, fld::pos1_z, 490640, 0.0f);
		// self.ad_pos3 = self.pos1 + self.pos2;
		self.set (&qfields::ad_pos3, self->pos1 + self->pos2);
		// self.t_length = vlen(self.ad_pos3 - self.pos1);
		self.set (&qfields::t_length, qbi::vlen (self->ad_pos3 - self->pos1));
		// if (self.t_length < self.ad_jumpboots_forward) {
		if (!(self->t_length < self->ad_jumpboots_forward))
		{
			return;
		}
		// makevectors (self.v_angle);
		bi::makevectors (self->v_angle);
		// self.finalangle = normalize(v_forward);
		self.set (&qfields::finalangle, qbi::normalize (G->v_forward));
		// self.velocity = self.velocity + (self.finalangle * (self.ad_jumpboots_forward - self.t_length));
		v0 = self->velocity + (self->finalangle * (self->ad_jumpboots_forward - self->t_length));
		self.set (&qfields::velocity, v0);
		// };
		return;
	}
	// else if (self.ad_onladder == ad_LADDER_VEL) {
	if (self->ad_onladder == G->VR_ATT_DAGGER_)
	{
		// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
		t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		self.set (&qfields::flags, t0);
		// self.flags = self.flags - ad_FL_ONGROUND; // don't stairwalk
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
		// self.button2 = 0;
		self.set (&qfields::button2, 0.0f);
		// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
		qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, G->TRUE_);
		// makevectors(self.v_angle);
		bi::makevectors (self->v_angle);
		// self.velocity = v_forward * (ad_map_jumpheight*1);
		self.set (&qfields::velocity, G->v_forward * G->ad_map_jumpheight);
		// };
		return;
	}
	// if (!(self.flags & ad_FL_ONGROUND)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_ONGROUND_)))
	{
		return;
	}
	// if (!(self.flags & ad_FL_JUMPRELEASED)) return; // don't pogo stick
	if (!QI ((float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)))
	{
		return;
	}
	// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
	t0 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	self.set (&qfields::flags, t0);
	// self.flags = self.flags - ad_FL_ONGROUND; // don't stairwalk
	self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	// self.button2 = 0;
	self.set (&qfields::button2, 0.0f);
	// sound (self, ad_CHAN_BODY, ad_SOUND_PLAYER_JUMP, 1, ad_ATTN_NORM);
	qc::sound (self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, G->TRUE_);
	// self.velocity_z = self.velocity_z + ad_map_jumpheight;
	QSETF (self, fld::velocity_z, 490728, self->velocity.z + G->ad_map_jumpheight);
	// };
}

// ad/ad_client.qc:1534
void ad_WaterMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WaterMove);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.movetype == ad_MOVETYPE_NOCLIP) {
	if (E (G->self)->movetype == G->FL_CLIENT_)
	{
		// if (self.ad_air_finished < time + 2) self.ad_air_finished = time + 2;
		if (E (G->self)->ad_air_finished < (G->time + 2.0f))
		{
			game::self ().set (&qfields::ad_air_finished, G->time + 2.0f);
		}
		// return;
		return;
	}
	// if (self.health < 0) return;
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	// if (self.waterlevel != 3) {
	if (E (G->self)->waterlevel != 3.0f)
	{
		// if (self.ad_air_finished < time)
		if (E (G->self)->ad_air_finished < G->time)
		{
			// sound (self, ad_CHAN_VOICE, "player/gasp2.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_gasp2_wav, 1.0f, G->TRUE_);
			// else if (self.ad_air_finished < time + (ad_WATER_AIR-3))
		}
		else if (E (G->self)->ad_air_finished < (G->time + 9.0f))
		{
			// sound (self, ad_CHAN_VOICE, "player/gasp1.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::player_gasp1_wav, 1.0f, G->TRUE_);
		}
		// self.ad_air_finished = time + ad_WATER_AIR;
		t1 = QF (QCPP_ADDRESS (G->self, fld::ad_air_finished, 490770));
		QCPP_STOREP (QI (t1), QI (G->time + G->IID_EMPATHY_SHIELDS_));
		// self.dmg = ad_map_hazarddmg_x;
		game::self ().set (&qfields::dmg, G->ad_map_hazarddmg_x);
		// else if (self.ad_air_finished < time) { // drown!
	}
	else if (E (G->self)->ad_air_finished < G->time)
	{
		// if (self.ad_pain_finished < time) {
		if (E (G->self)->ad_pain_finished < G->time)
		{
			// self.dmg = self.dmg + ad_map_hazarddmg_x;
			game::self ().set (&qfields::dmg, E (G->self)->dmg + G->ad_map_hazarddmg_x);
			// if (self.dmg > 15) self.dmg = 10;
			if (E (G->self)->dmg > 15.0f)
			{
				game::self ().set (&qfields::dmg, 10.0f);
			}
			// ad_T_Damage (self, world, world, self.dmg, ad_DAMARMOR);
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->dmg, G->TRUE_);
			// self.ad_pain_finished = time + 1;
			t1 = QF (QCPP_ADDRESS (G->self, fld::ad_pain_finished, 490797));
			QCPP_STOREP (QI (t1), QI (G->time + 1.0f));
		}
		// if (!self.waterlevel) {
	}
	if (!QI (E (G->self)->waterlevel))
	{
		// if (self.flags & ad_FL_INWATER) {
		if ((float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
		{
			// sound (self, ad_CHAN_BODY, "misc/outwater.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::misc_outwater_wav, 1.0f, G->TRUE_);
			// self.flags = self.flags - ad_FL_INWATER;
			game::self ().set (&qfields::flags, E (G->self)->flags - G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		}
		// return;
		return;
	}
	// if (self.watertype == ad_CONTENT_LAVA) {
	if (E (G->self)->watertype == G->CONTENT_LAVA_)
	{
		// if (self.ad_moditems & ad_IT_ARTLAVASHIELD) ad_PlayLavaShieldSound(self);
		if ((float)((int)E (G->self)->ad_moditems & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f)
		{
			qc::ad_PlayLavaShieldSound (G->self);
			// else {
			// if (self.ad_dmgtime < time) {
		}
		else if (E (G->self)->ad_dmgtime < G->time)
		{
			// if (self.ad_radsuit_finished > time) self.ad_dmgtime = time + 1;
			if (E (G->self)->ad_radsuit_finished > G->time)
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
				// else self.ad_dmgtime = time + 0.2;
			}
			else
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 0.200000003f);
				// ad_T_Damage (self, world, world, ad_map_hazarddmg_z*self.waterlevel, ad_DAMARMOR);
			}
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_z * E (G->self)->waterlevel, G->TRUE_);
		}
		// else if (self.watertype == ad_CONTENT_SLIME) { // do damage
	}
	else if (E (G->self)->watertype == G->CONTENT_SLIME_)
	{
		// if (self.ad_dmgtime < time && self.ad_radsuit_finished < time) {
		if (E (G->self)->ad_dmgtime < G->time && E (G->self)->ad_radsuit_finished < G->time)
		{
			// self.ad_dmgtime = time + 1;
			game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
			// ad_T_Damage (self, world, world, ad_map_hazarddmg_y*self.waterlevel, ad_DAMARMOR);
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_y * E (G->self)->waterlevel, G->TRUE_);
		}
		// if ( !(self.flags & ad_FL_INWATER) ) {  // player enter water sound
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)))
	{
		// if (self.watertype == ad_CONTENT_LAVA)
		if (E (G->self)->watertype == G->CONTENT_LAVA_)
		{
			// sound (self, ad_CHAN_BODY, "player/inlava.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_inlava_wav, 1.0f, G->TRUE_);
		}
		// if (self.watertype == ad_CONTENT_WATER)
		if (E (G->self)->watertype == G->CONTENT_WATER_)
		{
			// sound (self, ad_CHAN_BODY, "player/inh2o.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_inh2o_wav, 1.0f, G->TRUE_);
		}
		// if (self.watertype == ad_CONTENT_SLIME)
		if (E (G->self)->watertype == G->CONTENT_SLIME_)
		{
			// sound (self, ad_CHAN_BODY, "player/slimbrn2.wav", 1, ad_ATTN_NORM);
			qc::sound (G->self, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, qstr::player_slimbrn2_wav, 1.0f, G->TRUE_);
		}
		// self.flags = self.flags + ad_FL_INWATER;
		game::self ().set (&qfields::flags, E (G->self)->flags + G->QVR_VRBITS0_MAINHAND_PREVGRABBING_);
		// self.ad_dmgtime = 0;
		game::self ().set (&qfields::ad_dmgtime, 0.0f);
	}
	// if (! (self.flags & ad_FL_WATERJUMP) )
	if (!QI ((float)((int)E (G->self)->flags & (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_)))
	{
		// self.velocity = self.velocity - 0.8*self.waterlevel*frametime*self.velocity;
		v0 = E (G->self)->velocity - (((0.800000012f * E (G->self)->waterlevel) * G->frametime) * E (G->self)->velocity);
		game::self ().set (&qfields::velocity, v0);
	}
	// };
}

// ad/ad_client.qc:1610
void ad_CheckWaterJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckWaterJump);
	float t1;
	glm::vec3 ad_start, ad_end;
	// makevectors (self.angles);
	bi::makevectors (self->angles);
	// ad_start = self.origin;
	ad_start = self->origin;
	// ad_start_z = ad_start_z + 8;
	ad_start.z = ad_start.z + 8.0f;
	// v_forward_z = 0;
	G->v_forward.z = 0.0f;
	// normalize(v_forward);
	qbi::normalize (G->v_forward);
	// ad_end = ad_start + v_forward*24;
	ad_end = ad_start + (G->v_forward * 24.0f);
	// traceline (ad_start, ad_end, ad_TRUE, self);
	bi::traceline (ad_start, ad_end, G->TRUE_, self);
	// if (trace_fraction < 1) { // solid at waist
	if (G->trace_fraction < 1.0f)
	{
		// ad_start_z = ad_start_z + self.maxs_z - 8;
		ad_start.z = (ad_start.z + self->maxs.z) - 8.0f;
		// ad_end = ad_start + v_forward*24;
		ad_end = ad_start + (G->v_forward * 24.0f);
		// self.movedir = trace_plane_normal * -50;
		self.set (&qfields::movedir, G->trace_plane_normal * -50.0f);
		// traceline (ad_start, ad_end, ad_TRUE, self);
		bi::traceline (ad_start, ad_end, G->TRUE_, self);
		// if (trace_fraction == 1) { // open at eye level
		if (G->trace_fraction == 1.0f)
		{
			// self.flags = self.flags | ad_FL_WATERJUMP;
			self.set (&qfields::flags, (float)((int)self->flags | (int)G->QVR_VRBITS0_OFFHAND_PREVRELOADFLICKING_));
			// self.velocity_z = 225;
			QSETF (self, fld::velocity_z, 490953, 225.0f);
			// self.flags = self.flags - (self.flags & ad_FL_JUMPRELEASED);
			t1 = self->flags - (float)((int)self->flags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
			self.set (&qfields::flags, t1);
			// self.teleport_time = time + 2; // safety net
			self.set (&qfields::teleport_time, G->time + 2.0f);
			// return;
			return;
		}
		// };
	}
}

// ad/ad_client.qc:1645
void ad_ClientRespawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientRespawn);
	// ad_rnd_ResetRandomSeed(ad_RND_NORESETDEATH);
	qc::ad_rnd_ResetRandomSeed (game::self (), G->QVR_VRBITS0_HANDSTRACKED_);
	// if (coop) {
	if (G->coop != 0.0f)
	{
		// ad_CopyToBodyQue (self); // make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// setspawnparms (self); // get the spawn parms as they were at level start
		qc::setspawnparms (G->self);
		// ad_PutClientInServer (); // respawn
		qc::ad_PutClientInServer ();
		// };
		return;
	}
	// else if (deathmatch) {
	if (G->deathmatch != 0.0f)
	{
		// ad_CopyToBodyQue (self); // make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// ad_SetNewParms ();   // set default spawn parms
		qc::ad_SetNewParms ();
		// ad_PutClientInServer (); // respawn
		qc::ad_PutClientInServer ();
		// };
		return;
	}
	// else localcmd ("restart\n");
	bi::localcmd (qstr::restart_nl);
	// };
}

// ad/ad_client.qc:1665
void ad_ClientDeath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientDeath);
	float t1 = F (86474); // (read before written on a path: the VM's slot)
	float ad_forward, t0;
	glm::vec3 v0;
	// if ((self.flags & ad_FL_ONGROUND)) {
	if ((float)((int)E (G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// ad_forward = vlen (self.velocity);
		ad_forward = qbi::vlen (E (G->self)->velocity);
		// ad_forward = ad_forward - 20;
		ad_forward = ad_forward - 20.0f;
		// if (ad_forward <= 0)
		if (ad_forward <= 0.0f)
		{
			// self.velocity = '0 0 0';
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			// else
			// self.velocity = ad_forward * normalize(self.velocity);
		}
		else
		{
			v0 = ad_forward * qbi::normalize (E (G->self)->velocity);
			game::self ().set (&qfields::velocity, v0);
			// if (self.deadflag == ad_DEAD_DEAD) {
		}
	}
	if (E (G->self)->deadflag == G->VR_ATT_DAGGER_)
	{
		// if (self.button2 || self.button1 || self.button0) return;
		t0 = E (G->self)->button2;
		t0 = t0 || E (G->self)->button1;
		if (t0 || E (G->self)->button0)
		{
			return;
		}
		// self.deadflag = ad_DEAD_RESPAWNABLE;
		game::self ().set (&qfields::deadflag, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// return;
		return;
	}
	// if (!self.button2 && !self.button1 && !self.button0) return;
	t0 = !E (G->self)->button2;
	if (QI (t0))
	{
		t1 = !E (G->self)->button1;
	}
	if ((t0 && t1) && !E (G->self)->button0)
	{
		return;
	}
	// self.button0 = self.button1 = self.button2 = 0;
	game::self ().set (&qfields::button2, 0.0f);
	game::self ().set (&qfields::button1, 0.0f);
	game::self ().set (&qfields::button0, 0.0f);
	// ad_ClientRespawn();
	qc::ad_ClientRespawn ();
	// };
}

// ad/ad_client.qc:1737
void ad_ClientObituary (Ent ad_targ, Ent ad_attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientObituary);
	float ad_rnum, t0;
	int ad_clientstring = I (77227); // (read before written on a path: the VM's slot)
	int ad_clientstring2 = I (77228); // (read before written on a path: the VM's slot)
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// ad_rnum = random();
	ad_rnum = qbi::random ();
	// if (ad_targ.flags & ad_FL_CLIENT) {
	if ((float)((int)E (ad_targ)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		// if (ad_attacker.classname == "teledeath") {
		if (QCPP_SEQ (E (ad_attacker)->classname, qstr::teledeath))
		{
			// bprint (ad_targ.netname);
			bi::bprint (E (ad_targ)->netname);
			// bprint (" was telefragged by ");
			bi::bprint (qstr::was_telefragged_by);
			// bprint (ad_attacker.owner.netname);
			bi::bprint (E (E (ad_attacker)->owner)->netname);
			// bprint ("\n");
			bi::bprint (qstr::nl_2);
			// ad_attacker.owner.frags = ad_attacker.owner.frags + 1;
			E (ad_attacker)->owner.set (&qfields::frags, E (E (ad_attacker)->owner)->frags + 1.0f);
			// return;
			return;
		}
		// if (ad_attacker.classname == "teledeath2") {
		if (QCPP_SEQ (E (ad_attacker)->classname, qstr::teledeath2))
		{
			// bprint ("Satan's power deflects ");
			bi::bprint (qstr::satan_s_power_deflects);
			// bprint (ad_targ.netname);
			bi::bprint (E (ad_targ)->netname);
			// bprint ("'s telefrag\n");
			bi::bprint (qstr::s_telefrag_nl);
			// ad_targ.frags = ad_targ.frags - 1;
			ad_targ.set (&qfields::frags, E (ad_targ)->frags - 1.0f);
			// return;
			return;
		}
		// if (ad_attacker.flags & ad_FL_CLIENT) {
		if ((float)((int)E (ad_attacker)->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// if (ad_targ == ad_attacker) {
			if (ad_targ == ad_attacker)
			{
				// ad_attacker.frags = ad_attacker.frags - 1;
				t1 = QCPP_ADDRESS (ad_attacker, fld::frags, 491127);
				QCPP_STOREP (t1, QI (E (ad_attacker)->frags - 1.0f));
				// bprint (ad_targ.netname);
				bi::bprint (E (ad_targ)->netname);
				// if (ad_targ.weapon == 64 && ad_targ.waterlevel > 1) {
				t0 = E (ad_targ)->weapon == 64.0f;
				if (QI (t0))
				{
					t1 = QI (E (ad_targ)->waterlevel > 1.0f);
				}
				if (t0 && QF (t1))
				{
					// bprint (" discharges into the water.\n");
					bi::bprint (qstr::discharges_into_the_water_nl);
					// return;
					return;
				}
				// if (ad_targ.weapon == ad_IT_GRENADE_LAUNCHER)
				if (E (ad_targ)->weapon == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
				{
					// bprint (" tries to put the pin back in\n");
					bi::bprint (qstr::tries_to_put_the_pin_back);
					// return;
					return;
				}
				// bprint (" becomes bored with life\n");
				bi::bprint (qstr::becomes_bored_with_life_nl);
				// return;
				return;
			}
			// else if ( (teamplay == 2) && (ad_targ.team > 0)&&(ad_targ.team == ad_attacker.team) ) {
			t0 = G->teamplay == 2.0f;
			if (QI (t0))
			{
				t1 = QI (E (ad_targ)->team > 0.0f);
			}
			t0 = t0 && QF (t1);
			if (QI (t0))
			{
				t1 = QI (E (ad_targ)->team == E (ad_attacker)->team);
			}
			if (t0 && QF (t1))
			{
				// if (ad_rnum < 0.25) ad_clientstring = " mows down a teammate\n";
				if (ad_rnum < 0.25f)
				{
					ad_clientstring = qstr::mows_down_a_teammate_nl.id ();
					// else if (ad_rnum < 0.50) ad_clientstring = " checks his glasses\n";
				}
				else if (ad_rnum < 0.5f)
				{
					ad_clientstring = qstr::checks_his_glasses_nl.id ();
					// else if (ad_rnum < 0.75) ad_clientstring = " gets a frag for the other team\n";
				}
				else if (ad_rnum < 0.75f)
				{
					ad_clientstring = qstr::gets_a_frag_for_the_other.id ();
					// else ad_clientstring = " loses another friend\n";
				}
				else
				{
					ad_clientstring = qstr::loses_another_friend_nl.id ();
					// bprint (ad_attacker.netname);
				}
				bi::bprint (E (ad_attacker)->netname);
				// bprint (ad_clientstring);
				bi::bprint (Str (ad_clientstring));
				// ad_attacker.frags = ad_attacker.frags - 1;
				ad_attacker.set (&qfields::frags, E (ad_attacker)->frags - 1.0f);
				// return;
				return;
			}
			// ad_attacker.frags = ad_attacker.frags + 1;
			ad_attacker.set (&qfields::frags, E (ad_attacker)->frags + 1.0f);
			// ad_rnum = ad_attacker.weapon;
			ad_rnum = E (ad_attacker)->weapon;
			// if (ad_rnum == ad_IT_AXE) {
			if (ad_rnum == G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_)
			{
				// ad_clientstring = " was ax-murdered by ";
				ad_clientstring = qstr::was_ax_murdered_by.id ();
				// ad_clientstring2 = "\n";
				ad_clientstring2 = qstr::nl_2.id ();
			}
			// if (ad_rnum == ad_IT_SHOTGUN) {
			if (ad_rnum == G->TRUE_)
			{
				// ad_clientstring = " chewed on ";
				ad_clientstring = qstr::chewed_on.id ();
				// ad_clientstring2 = "'s boomstick\n";
				ad_clientstring2 = qstr::s_boomstick_nl.id ();
			}
			// if (ad_rnum == ad_IT_SUPER_SHOTGUN) {
			if (ad_rnum == G->VR_ATT_DAGGER_)
			{
				// ad_clientstring = " ate 2 loads of ";
				ad_clientstring = qstr::ate_2_loads_of.id ();
				// ad_clientstring2 = "'s buckshot\n";
				ad_clientstring2 = qstr::s_buckshot_nl.id ();
			}
			// if (ad_rnum == ad_IT_NAILGUN) {
			if (ad_rnum == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
			{
				// ad_clientstring = " was nailed by ";
				ad_clientstring = qstr::was_nailed_by.id ();
				// ad_clientstring2 = "\n";
				ad_clientstring2 = qstr::nl_2.id ();
			}
			// if (ad_rnum == ad_IT_SUPER_NAILGUN) {
			if (ad_rnum == G->FL_CLIENT_)
			{
				// ad_clientstring = " was punctured by ";
				ad_clientstring = qstr::was_punctured_by.id ();
				// ad_clientstring2 = "\n";
				ad_clientstring2 = qstr::nl_2.id ();
			}
			// if (ad_rnum == ad_IT_GRENADE_LAUNCHER) {
			if (ad_rnum == G->QVR_VRBITS0_MAINHAND_PREVGRABBING_)
			{
				// ad_clientstring = " eats ";
				ad_clientstring = qstr::eats.id ();
				// ad_clientstring2 = "'s pineapple\n";
				ad_clientstring2 = qstr::s_pineapple_nl.id ();
				// if (ad_targ.health < -40) {
				if (E (ad_targ)->health < -40.0f)
				{
					// ad_clientstring = " was gibbed by ";
					ad_clientstring = qstr::was_gibbed_by.id ();
					// ad_clientstring2 = "'s grenade\n";
					ad_clientstring2 = qstr::s_grenade_nl.id ();
				}
				// if (ad_rnum == ad_IT_ROCKET_LAUNCHER) {
			}
			if (ad_rnum == G->FL_MONSTER_)
			{
				// ad_clientstring = " rides ";
				ad_clientstring = qstr::rides.id ();
				// ad_clientstring2 = "'s rocket\n";
				ad_clientstring2 = qstr::s_rocket_nl.id ();
				// if (ad_targ.health < -40) {
				if (E (ad_targ)->health < -40.0f)
				{
					// ad_clientstring = " was gibbed by ";
					ad_clientstring = qstr::was_gibbed_by.id ();
					// ad_clientstring2 = "'s rocket\n" ;
					ad_clientstring2 = qstr::s_rocket_nl.id ();
				}
				// if (ad_rnum == ad_IT_LIGHTNING) {
			}
			if (ad_rnum == G->QVR_VRBITS0_OFFHAND_RELOADING_)
			{
				// ad_clientstring = " accepts ";
				ad_clientstring = qstr::accepts.id ();
				// if (ad_attacker.waterlevel > 1) ad_clientstring2 = "'s discharge\n";
				if (E (ad_attacker)->waterlevel > 1.0f)
				{
					ad_clientstring2 = qstr::s_discharge_nl.id ();
					// else ad_clientstring2 = "'s shaft\n";
				}
				else
				{
					ad_clientstring2 = qstr::s_shaft_nl.id ();
					// bprint (ad_targ.netname);
				}
			}
			bi::bprint (E (ad_targ)->netname);
			// bprint (ad_clientstring);
			bi::bprint (Str (ad_clientstring));
			// bprint (ad_attacker.netname);
			bi::bprint (E (ad_attacker)->netname);
			// bprint (ad_clientstring2);
			bi::bprint (Str (ad_clientstring2));
			// return;
			return;
		}
		// ad_targ.frags = ad_targ.frags - 1;
		t1 = QCPP_ADDRESS (ad_targ, fld::frags, 491246);
		QCPP_STOREP (t1, QI (E (ad_targ)->frags - 1.0f));
		// bprint (ad_targ.netname);
		bi::bprint (E (ad_targ)->netname);
		// if (ad_attacker.ad_bossflag > 0 || ad_attacker.flags & ad_FL_MONSTER) {
		t0 = E (ad_attacker)->ad_bossflag > 0.0f;
		if (!QI (t0))
		{
			t1 = QI ((float)((int)E (ad_attacker)->flags & (int)G->FL_MONSTER_));
		}
		if (t0 || QF (t1))
		{
			// if (ad_attacker.ad_deathstring != "") bprint (ad_attacker.ad_deathstring);
			if (QI (QCPP_SNE (E (ad_attacker)->ad_deathstring, qstr::empty)))
			{
				bi::bprint (E (ad_attacker)->ad_deathstring);
				// return;
				return;
			}
			// else bprint(" was killed by Quake!\n");
			bi::bprint (qstr::was_killed_by_quake_nl);
			// return;
			return;
		}
		// if (ad_attacker.solid == ad_SOLID_BSP && ad_attacker != world) bprint (" was squished\n");
		if ((E (ad_attacker)->solid == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) && (ad_attacker != G->world))
		{
			bi::bprint (qstr::was_squished_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_EXPLO_BOX) bprint (" blew up\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_EXPLO_BOX)
		{
			bi::bprint (qstr::blew_up_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_SPIKESHOOTER) bprint (" did not stick around\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_SPIKESHOOTER)
		{
			bi::bprint (qstr::did_not_stick_around_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_GRENADESHOOTER) bprint (" was pineappled\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_GRENADESHOOTER)
		{
			bi::bprint (qstr::was_pineappled_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_ROCKETSHOOTER) bprint (" was blasted\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_ROCKETSHOOTER)
		{
			bi::bprint (qstr::was_blasted_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_LIGHTSHOOTER) bprint (" was struck down\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_LIGHTSHOOTER)
		{
			bi::bprint (qstr::was_struck_down_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_GASSHOOTER) bprint (" was burnt to a crisp\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_GASSHOOTER)
		{
			bi::bprint (qstr::was_burnt_to_a_crisp_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_PENDULUM) bprint (" was cleaved in two\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_PENDULUM)
		{
			bi::bprint (qstr::was_cleaved_in_two_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_SAWBLADE) bprint (" was sliced to pieces\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_SAWBLADE)
		{
			bi::bprint (qstr::was_sliced_to_pieces_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_FIREBALL) bprint (" ate a lavaball\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_FIREBALL)
		{
			bi::bprint (qstr::ate_a_lavaball_nl);
			// };
			return;
		}
		// else if (ad_attacker.ad_classtype == ad_CT_TRIGLEVEL) bprint (" tried to leave\n");
		if (E (ad_attacker)->ad_classtype == G->ad_CT_TRIGLEVEL)
		{
			bi::bprint (qstr::tried_to_leave_nl);
			// };
			return;
		}
		// else if (ad_targ.watertype == -3) {
		if (E (ad_targ)->watertype == -3.0f)
		{
			// if (random() < 0.5) bprint (" sleeps with the fishes\n");
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				bi::bprint (qstr::sleeps_with_the_fishes_nl);
				// else bprint (" sucks it down\n");
				return;
			}
			bi::bprint (qstr::sucks_it_down_nl);
			// };
			return;
		}
		// else if (ad_targ.watertype == -4) {
		if (E (ad_targ)->watertype == -4.0f)
		{
			// if (random() < 0.5) bprint (" gulped a load of slime\n");
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				bi::bprint (qstr::gulped_a_load_of_slime_nl);
				// else bprint (" can't exist on slime alone\n");
				return;
			}
			bi::bprint (qstr::can_t_exist_on_slime_alone);
			// };
			return;
		}
		// else if (ad_targ.watertype == -5) {
		if (E (ad_targ)->watertype == -5.0f)
		{
			// if (ad_targ.health < -15) bprint (" burst into flames\n");
			if (E (ad_targ)->health < -15.0f)
			{
				bi::bprint (qstr::burst_into_flames_nl);
				// else if (random() < 0.5) bprint (" turned into hot slag\n");
				return;
			}
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				bi::bprint (qstr::turned_into_hot_slag_nl);
				// else bprint (" visits the Volcano God\n");
				return;
			}
			bi::bprint (qstr::visits_the_volcano_god_nl);
			// };
			return;
		}
		// else if (ad_targ.ad_burning) bprint (" was burnt to a crisp\n");
		if (E (ad_targ)->ad_burning != 0.0f)
		{
			bi::bprint (qstr::was_burnt_to_a_crisp_nl);
			// };
			return;
		}
		// else if (ad_targ.ad_poisoned) bprint (" was poisoned\n");
		if (E (ad_targ)->ad_poisoned != 0.0f)
		{
			bi::bprint (qstr::was_poisoned_nl);
			// };
			return;
		}
		// else if (ad_targ.ad_bleeding) bprint (" bled to death\n");
		if (E (ad_targ)->ad_bleeding != 0.0f)
		{
			bi::bprint (qstr::bled_to_death_nl);
			// };
			return;
		}
		// else if(ad_targ.deathtype == "loadingevil") {
		if (QCPP_SEQ (E (ad_targ)->deathtype, qstr::loadingevil))
		{
			// ad_targ.deathtype = ad_string_null;
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			// bprint (" is too EVIL to live again!\n");
			bi::bprint (qstr::is_too_evil_to_live_again);
			// };
			return;
		}
		// else if (ad_targ.deathtype == "falling") {
		if (QCPP_SEQ (E (ad_targ)->deathtype, qstr::falling))
		{
			// ad_targ.deathtype = ad_string_null;
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			// bprint (" fell to his death\n");
			bi::bprint (qstr::fell_to_his_death_nl);
			// };
			return;
		}
		// else if (ad_targ.ad_touchedvoid) {
		if (E (ad_targ)->ad_touchedvoid != 0.0f)
		{
			// ad_targ.deathtype = ad_string_null;
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			// bprint (" touched the void\n");
			bi::bprint (qstr::touched_the_void_nl);
			// };
			return;
		}
		// bprint (" is dead Jim!\n");
		bi::bprint (qstr::is_dead_jim_nl);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_SetNewParms ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetNewParms ();
	QCPP_DONEG ();
}
void ad_DecodeWorldParms ()
{
	float* const qg = qcvm->globals;
	qc::ad_DecodeWorldParms (game::self ());
	QCPP_DONEG ();
}
void ad_SyncModInventory ()
{
	float* const qg = qcvm->globals;
	qc::ad_SyncModInventory ();
	QCPP_DONEG ();
}
void ad_DecodeLevelParms ()
{
	float* const qg = qcvm->globals;
	qc::ad_DecodeLevelParms ();
	QCPP_DONEG ();
}
void ad_GotoNextMap ()
{
	float* const qg = qcvm->globals;
	qc::ad_GotoNextMap ();
	QCPP_DONEG ();
}
void ad_NextLevel ()
{
	float* const qg = qcvm->globals;
	qc::ad_NextLevel ();
	QCPP_DONEG ();
}
void ad_CheckRules ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckRules (game::self ());
	QCPP_DONEG ();
}
void ad_SetupSpawnCoopLocations ()
{
	float* const qg = qcvm->globals;
	qc::ad_SetupSpawnCoopLocations ();
	QCPP_DONEG ();
}
void ad_SelectSpawnPoint ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::ad_SelectSpawnPoint ().ofs ();
}
void ad_PutClientInServer ()
{
	float* const qg = qcvm->globals;
	qc::ad_PutClientInServer ();
	QCPP_DONEG ();
}
void ad_Client_LadderSounds ()
{
	float* const qg = qcvm->globals;
	qc::ad_Client_LadderSounds (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void ad_PlayerPreThink ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayerPreThink ();
	QCPP_DONEG ();
}
void ad_PlayerPostThink ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayerPostThink ();
	QCPP_DONEG ();
}
void ad_PlayerJump ()
{
	float* const qg = qcvm->globals;
	qc::ad_PlayerJump (game::self ());
	QCPP_DONEG ();
}
void ad_WaterMove ()
{
	float* const qg = qcvm->globals;
	qc::ad_WaterMove ();
	QCPP_DONEG ();
}
void ad_CheckWaterJump ()
{
	float* const qg = qcvm->globals;
	qc::ad_CheckWaterJump (game::self ());
	QCPP_DONEG ();
}
void ad_ClientRespawn ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClientRespawn ();
	QCPP_DONEG ();
}
void ad_ClientDeath ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClientDeath ();
	QCPP_DONEG ();
}
void ad_ClientObituary ()
{
	float* const qg = qcvm->globals;
	qc::ad_ClientObituary (Ent (I (OFS_PARM0)), Ent (I (OFS_PARM1)));
	QCPP_DONEG ();
}
} // namespace qct
