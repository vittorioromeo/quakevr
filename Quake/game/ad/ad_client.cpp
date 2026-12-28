// ad_client.cpp -- the game code of QuakeC's ad/ad_client.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "game_consts.h"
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
namespace fld
{
constexpr int classname = 28;
constexpr int ad_air_finished = 3049;
constexpr int origin = 10;
constexpr int targetname = 91;
constexpr int velocity_z = 18;
constexpr int angles_z = 21;
constexpr int ad_jumptimer = 3534;
constexpr int pos2_z = 535;
constexpr int pos1_z = 532;
constexpr int ad_pain_finished = 3035;
constexpr int frags = 49;
} // namespace fld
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
constexpr int ad_SUB_Null = 9730;
constexpr int ad_player_stand1 = 10647;
constexpr int ad_player_pain = 10721;
constexpr int ad_player_death = 10787;
constexpr int ad_trigger_changelevel_finish = 10865;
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
	bi::dprint (qstr::setnewparms_nl);
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT1, 0.0f);
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT2, 0.0f);
	qc::ad_update_configflag (qk::ad_SVR_SPAWN_BIT3, 0.0f);
	G->ad_fog_active = 0.0f;
	G->ad_skyfog_active = 0.0f;
	// parm1 = ad_IT_SHOTGUN | ad_IT_AXE; // Default ID weapon start
	G->parm1 = 4097.0f;
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		G->parm2 = qk::ad_HEAL_EVILMAX;
		// Starting Health (def=100)
	}
	else
	{
		G->parm2 = qk::ad_HEAL_PLAYMAX;
		// Armourtype and value
	}
	G->parm3 = 0.0f;
	G->parm9 = 0.0f;
	// Ammo qty (shell/nail/rocket/cells)
	G->parm4 = 25.0f;
	G->parm5 = 0.0f;
	G->parm6 = 0.0f;
	G->parm7 = 0.0f;
	// Current selected weapon (shotgun)
	G->parm8 = qk::IT_SHOTGUN;
	// AD MOD items
	G->parm10 = 0.0f;
	if (qc::ad_query_configflag (qk::ad_SVR_UPDAXE) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm8 = qk::IT_AXE;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDGHOOK) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
		G->parm8 = qk::IT_AXE;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDSSG) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_SUPER_SHOTGUN);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_SSG);
		G->parm8 = qk::IT_SUPER_SHOTGUN;
	}
	if (qc::ad_query_configflag (qk::ad_SVR_UPDLG) != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_LIGHTNING);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_LG);
		G->parm8 = qk::IT_LIGHTNING;
	}
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
		G->parm8 = qk::IT_AXE;
	}
	else if (E (G->world)->ad_no_axestart == 1.0f)
	{
		G->parm8 = 0.0f;
		G->parm1 = 0.0f;
	}
	if (G->ad_mapvar_cvar != 0.0f)
	{
		bi::dprint (qstr::live_map_variables_detected_nl);
		return;
	}
	bi::dprint (qstr::resetting_map_variables_nl);
	G->parm16 = 0.0f;
	G->parm15 = 0.0f;
	G->parm14 = 0.0f;
	G->parm13 = 0.0f;
	G->parm12 = 0.0f;
	G->parm11 = 0.0f;
	qc::ad_mapvar_reset ();
}

// ad/ad_client.qc:170
void ad_DecodeWorldParms (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DecodeWorldParms);
	float ad_parm_items = G->parm1;
	bi::dprint (qstr::decode_worldspawn_inv_parms_nl);
	if (E (G->world)->ad_no_axestart != 0.0f)
	{
		bi::dprint (qstr::no_axe_start_detected_nl);
	}
	if (E (G->world)->ad_give_weapons != 0.0f)
	{
		bi::dprint (qstr::weapon_give);
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			bi::dprint (qstr::sg);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			bi::dprint (qstr::ssg);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_NAILGUN) != 0.0f)
		{
			bi::dprint (qstr::ng);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			bi::dprint (qstr::sng);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			bi::dprint (qstr::gl);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			bi::dprint (qstr::rl);
		}
		if ((float)((int)E (G->world)->ad_give_weapons & (int)qk::IT_LIGHTNING) != 0.0f)
		{
			bi::dprint (qstr::lg);
		}
		bi::dprint (qstr::nl);
	}
	if (E (G->world)->ad_take_weapons != 0.0f)
	{
		bi::dprint (qstr::weapon_take);
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SHOTGUN) != 0.0f)
		{
			bi::dprint (qstr::sg);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_SHOTGUN) != 0.0f)
		{
			bi::dprint (qstr::ssg);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_NAILGUN) != 0.0f)
		{
			bi::dprint (qstr::ng);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_NAILGUN) != 0.0f)
		{
			bi::dprint (qstr::sng);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_GRENADE_LAUNCHER) != 0.0f)
		{
			bi::dprint (qstr::gl);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_ROCKET_LAUNCHER) != 0.0f)
		{
			bi::dprint (qstr::rl);
		}
		if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_LIGHTNING) != 0.0f)
		{
			bi::dprint (qstr::lg);
		}
		bi::dprint (qstr::nl);
	}
	if ((E (G->world)->ad_no_axestart == 1.0f) && (qc::ad_Client_QueryEvilmode () == 0.0f))
	{
		ad_parm_items = ad_parm_items - (float)((int)ad_parm_items & (int)qk::ad_NO_WEAPONS);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
	}
	else
	{
		if (E (G->world)->ad_give_weapons != 0.0f)
		{
			ad_parm_items = (float)((int)ad_parm_items |
			                        (int)(float)((int)E (G->world)->ad_give_weapons & (int)qk::ad_ALL_WEAPONS));
		}
		if (E (G->world)->ad_take_weapons > 0.0f)
		{
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SHOTGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SHOTGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SHOTGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_SHOTGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SUPER_SHOTGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SUPER_SHOTGUN;
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_NAILGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_NAILGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_NAILGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_SUPER_NAILGUN) &&
			    (float)((int)ad_parm_items & (int)qk::IT_SUPER_NAILGUN))
			{
				ad_parm_items = ad_parm_items - qk::IT_SUPER_NAILGUN;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_GRENADE_LAUNCHER) &&
			    (float)((int)ad_parm_items & (int)qk::IT_GRENADE_LAUNCHER))
			{
				ad_parm_items = ad_parm_items - qk::IT_GRENADE_LAUNCHER;
			}
			if ((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_ROCKET_LAUNCHER) &&
			    (float)((int)ad_parm_items & (int)qk::IT_ROCKET_LAUNCHER))
			{
				ad_parm_items = ad_parm_items - qk::IT_ROCKET_LAUNCHER;
			}
			if (((float)((int)E (G->world)->ad_take_weapons & (int)qk::IT_LIGHTNING)) &&
			    ((float)((int)ad_parm_items & (int)qk::IT_LIGHTNING)))
			{
				ad_parm_items = ad_parm_items - qk::IT_LIGHTNING;
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
			}
		}
	}
	G->parm1 = ad_parm_items;
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_reset_health > 0.0f && E (G->world)->ad_reset_health <= qk::ad_HEAL_PLAYMAX)
		{
			bi::dprint (qstr::reset_health);
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::to);
			G->parm2 = E (G->world)->ad_reset_health;
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::nl);
		}
		else
		{
			if (E (G->world)->max_health > 0.0f && G->parm2 < E (G->world)->max_health)
			{
				bi::dprint (qstr::min_health);
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (qstr::to);
				if (G->parm2 < E (G->world)->max_health)
				{
					G->parm2 = E (G->world)->max_health;
				}
				bi::dprint (bi::ftos (G->parm2));
				bi::dprint (qstr::nl);
			}
		}
		if (G->parm2 > self->max_health && self->max_health > 0.0f)
		{
			bi::dprint (qstr::max_health);
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::to);
			G->parm2 = self->max_health;
			bi::dprint (bi::ftos (G->parm2));
			bi::dprint (qstr::nl);
		}
	}
	if (E (G->world)->ammo_shells || (E (G->world)->currentammo && (G->parm4 > 0.0f)))
	{
		bi::dprint (qstr::ammo_shells);
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (qstr::to);
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm4 = E (G->world)->ammo_shells;
		}
		else if (G->parm4 < E (G->world)->ammo_shells)
		{
			G->parm4 = E (G->world)->ammo_shells;
		}
		if (G->parm4 > qk::ad_AMMO_MAXSHELLS)
		{
			G->parm4 = qk::ad_AMMO_MAXSHELLS;
		}
		else if (G->parm4 < 0.0f)
		{
			G->parm4 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm4));
		bi::dprint (qstr::nl);
	}
	if (E (G->world)->ammo_nails || (E (G->world)->currentammo && (G->parm5 > 0.0f)))
	{
		bi::dprint (qstr::ammo_spikes);
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (qstr::to);
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm5 = E (G->world)->ammo_nails;
		}
		else if (G->parm5 < E (G->world)->ammo_nails)
		{
			G->parm5 = E (G->world)->ammo_nails;
		}
		if (G->parm5 > qk::ad_AMMO_MAXNAILS)
		{
			G->parm5 = qk::ad_AMMO_MAXNAILS;
		}
		else if (G->parm5 < 0.0f)
		{
			G->parm5 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm5));
		bi::dprint (qstr::nl);
	}
	if (E (G->world)->ammo_rockets || (E (G->world)->currentammo && (G->parm6 > 0.0f)))
	{
		bi::dprint (qstr::ammo_rockets);
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (qstr::to);
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm6 = E (G->world)->ammo_rockets;
		}
		else if (G->parm6 < E (G->world)->ammo_rockets)
		{
			G->parm6 = E (G->world)->ammo_rockets;
		}
		if (G->parm6 > qk::ad_AMMO_MAXROCKETS)
		{
			G->parm6 = qk::ad_AMMO_MAXROCKETS;
		}
		else if (G->parm6 < 0.0f)
		{
			G->parm6 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm6));
		bi::dprint (qstr::nl);
	}
	if (E (G->world)->ammo_cells || (E (G->world)->currentammo && (G->parm7 > 0.0f)))
	{
		bi::dprint (qstr::ammo_cells);
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (qstr::to);
		if (E (G->world)->currentammo != 0.0f)
		{
			G->parm7 = E (G->world)->ammo_cells;
		}
		else if (G->parm7 < E (G->world)->ammo_cells)
		{
			G->parm7 = E (G->world)->ammo_cells;
		}
		if (G->parm7 > qk::ad_AMMO_MAXROCKETS)
		{
			G->parm7 = qk::ad_AMMO_MAXROCKETS;
		}
		else if (G->parm7 < 0.0f)
		{
			G->parm7 = 0.0f;
		}
		bi::dprint (bi::ftos (G->parm7));
		bi::dprint (qstr::nl);
	}
	if (E (G->world)->armortype > 0.0f)
	{
		// parm1 = parm1 - (parm1 & (ad_IT_ARMOR1 | ad_IT_ARMOR2 | ad_IT_ARMOR3));
		G->parm1 = G->parm1 - (float)((int)G->parm1 & (int)57344.0f);
		if (E (G->world)->armorvalue > 0.0f)
		{
			G->parm3 = E (G->world)->armorvalue;
		}
		if (E (G->world)->armortype == 1.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR1);
			// parm9 = ad_ARMOR_GRN_TYPE * 100;
			G->parm9 = 30.0000019f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_GRN_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_GRN_VALUE;
			}
			bi::dprint (qstr::green_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			return;
		}
		if (E (G->world)->armortype == 2.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR2);
			// parm9 = ad_ARMOR_YEL_TYPE * 100;
			G->parm9 = 60.0000038f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_YEL_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_YEL_VALUE;
			}
			bi::dprint (qstr::yellow_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			return;
		}
		if (E (G->world)->armortype == 3.0f)
		{
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_ARMOR3);
			// parm9 = ad_ARMOR_RED_TYPE * 100;
			G->parm9 = 80.0f;
			if ((!E (G->world)->armorvalue) || (G->parm3 > qk::ad_ARMOR_RED_VALUE))
			{
				G->parm3 = qk::ad_ARMOR_RED_VALUE;
			}
			bi::dprint (qstr::red_armor);
			bi::dprint (bi::ftos (G->parm3));
			bi::dprint (qstr::nl);
			return;
		}
		G->parm3 = 0.0f;
	}
}

// ad/ad_client.qc:346
void ad_SyncModInventory ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SyncModInventory);
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_upgrade_axe < 0.0f)
		{
			bi::dprint (qstr::worldspawn_removing_axe_upgrade_nl);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
		}
		else if (E (G->world)->ad_upgrade_axe > 0.0f)
		{
			bi::dprint (qstr::worldspawn_adding_axe_upgrade_nl);
			G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_AXE);
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
			if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
			{
				bi::dprint (qstr::removing_grapple_hook_nl);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
				qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
			}
		}
		else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
		{
			bi::dprint (qstr::inventory_adding_axe_upgrade_nl);
			qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 1.0f);
		}
	}
	if (qc::ad_Client_QueryEvilmode () == 0.0f)
	{
		if (E (G->world)->ad_upgrade_ghook < 0.0f)
		{
			bi::dprint (qstr::worldspawn_removing_grapple_hook_nl);
			G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 0.0f);
		}
		else if (E (G->world)->ad_upgrade_ghook > 0.0f)
		{
			bi::dprint (qstr::worldspawn_adding_grapple_hook_nl);
			G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_GHOOK);
			G->parm1 = (float)((int)G->parm1 | (int)qk::IT_AXE);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 1.0f);
			if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE) != 0.0f)
			{
				bi::dprint (qstr::removing_shadow_axe_nl);
				G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_AXE);
				qc::ad_update_configflag (qk::ad_SVR_UPDAXE, 0.0f);
			}
		}
		else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_GHOOK) != 0.0f)
		{
			bi::dprint (qstr::inventory_adding_grapple_hook_nl);
			qc::ad_update_configflag (qk::ad_SVR_UPDGHOOK, 1.0f);
		}
	}
	if (E (G->world)->ad_upgrade_ssg < 0.0f)
	{
		bi::dprint (qstr::worldspawn_removing_ssg_upgrade_nl);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 0.0f);
	}
	else if (E (G->world)->ad_upgrade_ssg > 0.0f)
	{
		bi::dprint (qstr::worldspawn_adding_ssg_upgrade_nl);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_SSG);
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_SUPER_SHOTGUN);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
	}
	else if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_SSG) != 0.0f)
	{
		bi::dprint (qstr::inventory_adding_ssg_upgrade_nl);
		qc::ad_update_configflag (qk::ad_SVR_UPDSSG, 1.0f);
	}
	if (E (G->world)->ad_no_sgprojectile > 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGPROJ, 1.0f);
	}
	if (E (G->world)->ad_no_sgcasing > 0.0f)
	{
		qc::ad_update_configflag (qk::ad_SVR_SHOTGCASE, 1.0f);
	}
	if (E (G->world)->ad_upgrade_lg < 0.0f)
	{
		bi::dprint (qstr::worldspawn_removing_lg_upgrade_nl);
		G->parm10 = G->parm10 - (float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 0.0f);
		return;
	}
	if (E (G->world)->ad_upgrade_lg > 0.0f)
	{
		bi::dprint (qstr::worldspawn_adding_lg_upgrade_nl);
		G->parm10 = (float)((int)G->parm10 | (int)qk::ad_IT_UPGRADE_LG);
		G->parm1 = (float)((int)G->parm1 | (int)qk::IT_LIGHTNING);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
		return;
	}
	if ((float)((int)G->parm10 & (int)qk::ad_IT_UPGRADE_LG) != 0.0f)
	{
		bi::dprint (qstr::inventory_adding_lg_upgrade_nl);
		qc::ad_update_configflag (qk::ad_SVR_UPDLG, 1.0f);
	}
}

// ad/ad_client.qc:466
void ad_DecodeLevelParms ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_DecodeLevelParms);
	const Ent self = game::self ();
	bi::dprint (qstr::decode_level_parms_nl);
	G->ad_mapvar_cvar = 1.0f;
	if ((float)((int)G->serverflags & (int)qk::ad_SVR_RUNE_ALL) != 0.0f)
	{
		if (QCPP_SEQ (E (G->world)->model, qstr::maps_start_bsp))
		{
			qc::ad_SetNewParms ();
		}
	}
	qc::ad_Client_SyncPrevEvilmode ();
	// Decode worldspawn client inv updates
	qc::ad_DecodeWorldParms (self);
	// update/sync serverflags to worldspawn
	qc::ad_sync_serverflags ();
	// update/sync mod inventory items
	qc::ad_SyncModInventory ();
	self.set (&qfields::items, G->parm1);
	self.set (&qfields::health, G->parm2);
	qc::ad_Client_CheckMaxHP (G->self, 0.0f);
	self.set (&qfields::ammo_shells, G->parm4);
	self.set (&qfields::ammo_nails, G->parm5);
	self.set (&qfields::ammo_rockets, G->parm6);
	self.set (&qfields::ammo_cells, G->parm7);
	if ((float)((int)self->items & (int)qk::ad_NO_WEAPONS) != 0.0f)
	{
		self.set (&qfields::weapon, 0.0f);
	}
	else
	{
		self.set (&qfields::weapon, G->parm8);
	}
	self.set (&qfields::armortype, G->parm9 * 0.00999999978f);
	self.set (&qfields::armorvalue, G->parm3);
	self.set (&qfields::ad_moditems, G->parm10);
	qc::ad_Client_CheckEvilInv (G->self);
	bi::dprint (qstr::reading_map_variables_nl);
	G->ad_mapvar[0] = G->parm11;
	G->ad_mapvar[1] = G->parm12;
	G->ad_mapvar[2] = G->parm13;
	G->ad_mapvar[3] = G->parm14;
	G->ad_mapvar[4] = G->parm15;
	G->ad_mapvar[5] = G->parm16;
	if (qc::ad_CheckZeroVector (E (G->world)->ad_mapvar_update) == 0.0f)
	{
		qc::ad_mapvar_range (E (G->world)->ad_mapvar_update);
	}
}

// ad/ad_client.qc:520
void ad_GotoNextMap ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_GotoNextMap);
	if (bi::cvar (qstr::samelevel) != 0.0f)
	{
		bi::changelevel (G->mapname);
		return;
	}
	bi::changelevel (G->ad_nextmap);
}

// ad/ad_client.qc:533
void ad_NextLevel ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_NextLevel);
	int ad_o;
	if (QCPP_SEQ (G->mapname, qstr::start))
	{
		if (!QI (bi::cvar (qstr::registered)))
		{
			G->mapname = qstr::e1m1;
		}
		else
		{
			if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY1) == 0.0f)
			{
				G->mapname = qstr::e1m1;
				qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
			}
			else
			{
				if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY2) == 0.0f)
				{
					G->mapname = qstr::e2m1;
					qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
				}
				else
				{
					if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY3) == 0.0f)
					{
						G->mapname = qstr::e3m1;
						qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 1.0f);
					}
					else
					{
						if (qc::ad_query_configflag (qk::ad_SVR_RUNE_KEY4) == 0.0f)
						{
							G->mapname = qstr::e4m1;
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY1, 0.0f);
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY2, 0.0f);
							qc::ad_update_configflag (qk::ad_SVR_RUNE_KEY3, 0.0f);
						}
					}
				}
			}
		}
		ad_o = bi::spawn ().ofs ();
		Ent (ad_o).set (&qfields::map, G->mapname);
	}
	else
	{
		ad_o = bi::find (G->world, fld::classname, qstr::trigger_changelevel).ofs ();
		if (!ad_o)
		{
			G->mapname = qstr::start;
			ad_o = bi::spawn ().ofs ();
			Ent (ad_o).set (&qfields::map, G->mapname);
		}
	}
	G->ad_nextmap = E (ad_o)->map;
	G->ad_gameover = 1.0f;
	if (E (ad_o)->nextthink < G->time)
	{
		Ent (ad_o).set (&qfields::think, game::Fn (fnum::ad_trigger_changelevel_finish));
		Ent (ad_o).set (&qfields::nextthink, G->time + 0.100000001f);
	}
}

// ad/ad_client.qc:587
void ad_CheckRules (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckRules);
	// Playing SP?
	if (G->deathmatch == 0.0f)
	{
		return;
	}
	// someone else quit the game already
	if (G->ad_gameover != 0.0f)
	{
		return;
	}
	float ad_timelimit = bi::cvar (qstr::timelimit) * 60.0f;
	float ad_fraglimit = bi::cvar (qstr::fraglimit);
	if (ad_timelimit && (G->time >= ad_timelimit))
	{
		qc::ad_NextLevel ();
		return;
	}
	if (ad_fraglimit && (self->frags >= ad_fraglimit))
	{
		qc::ad_NextLevel ();
	}
}

// ad/ad_client.qc:602
void ad_SetupSpawnCoopLocations ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SetupSpawnCoopLocations);
	int ad_cooploc = bi::find (G->world, fld::classname, qstr::info_player_coop).ofs ();
	int ad_prevloc = G->world.ofs ();
	if (ad_cooploc)
	{
		while (frame.turn () && ad_cooploc)
		{
			if (!ad_prevloc)
			{
				G->ad_coop_ent = Ent (ad_cooploc);
				G->ad_coop_ent.set (&qfields::count, 0.0f);
			}
			else
			{
				Ent (ad_prevloc).set (&qfields::owner, Ent (ad_cooploc));
			}
			ad_prevloc = ad_cooploc;
			G->ad_coop_ent.set (&qfields::count, E (G->ad_coop_ent)->count + 1.0f);
			ad_cooploc = bi::find (Ent (ad_cooploc), fld::classname, qstr::info_player_coop).ofs ();
		}
		Ent (ad_prevloc).set (&qfields::owner, G->ad_coop_ent);
		game::dprint (qstr::spawn_locations_found, E (G->ad_coop_ent)->count, qstr::nl);
		return;
	}
	bi::dprint (qstr::spawn_locations_missing_nl);
	G->ad_coop_ent = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
	if (!G->ad_coop_ent)
	{
		G->ad_coop_ent = G->ad_client_ent;
	}
	G->ad_coop_ent.set (&qfields::owner, G->ad_coop_ent);
}

// ad/ad_client.qc:645
Ent ad_SelectSpawnPoint ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_SelectSpawnPoint);
	float ad_pcount, ad_start2, ad_runeactive, t0, t1;
	int ad_spot, ad_thing;
	if (!G->ad_lastspawn)
	{
		G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
	}
	t0 = (G->ad_developer > 0.0f) && (G->coop == 0.0f);
	if (t0 && (G->deathmatch == 0.0f))
	{
		ad_spot = bi::find (G->world, fld::classname, qstr::info_player_startdev).ofs ();
		if (ad_spot)
		{
			bi::dprint (qstr::developer_only_start_nl);
			return Ent (ad_spot);
		}
	}
	if (G->coop > 0.0f)
	{
		if (!G->ad_coop_ent)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_coop_ent)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			return G->ad_lastspawn;
		}
		if (E (G->ad_lastspawn)->ad_classtype == qk::ad_CT_SPAWNSP)
		{
			G->ad_lastspawn = G->ad_coop_ent;
		}
		G->ad_lastspawn = E (G->ad_lastspawn)->owner;
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			ad_pcount = E (G->ad_coop_ent)->count;
			for (;;)
			{
				frame.loop ();
				if (!(ad_pcount > 0.0f))
					break;
				G->ad_lastspawn = E (G->ad_lastspawn)->owner;
				if (E (G->ad_lastspawn)->ad_estate == qk::ad_ESTATE_ON)
				{
					ad_pcount = -1.0f;
					continue;
				}
				ad_pcount = ad_pcount - 1.0f;
			}
		}
		if ((float)((int)E (G->ad_lastspawn)->ad_estate & (int)qk::ad_ESTATE_BLOCK) != 0.0f)
		{
			G->ad_lastspawn = Ent (bi::find (G->world, fld::classname, qstr::info_player_start).ofs ());
		}
		return G->ad_lastspawn;
	}
	if (G->deathmatch > 0.0f)
	{
		ad_spot = G->ad_lastspawn.ofs ();
	s489470:
		frame.loop ();
		ad_spot = bi::find (Ent (ad_spot), fld::classname, qstr::info_player_deathmatch).ofs ();
		if (ad_spot == G->world.ofs ())
		{
			ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
		}
		if (!(ad_spot != G->world.ofs ()))
			goto s489470;
		if (ad_spot == G->ad_lastspawn.ofs ())
		{
			return G->ad_lastspawn;
		}
		ad_pcount = 0.0f;
		RadiusList inRange (E (ad_spot)->origin, 32.0f);
		ad_thing = inRange.next ();
		for (;;)
		{
			frame.loop ();
			if (!ad_thing)
				break;
			if ((float)((int)E (ad_thing)->flags & (int)qk::FL_CLIENT) != 0.0f)
			{
				ad_pcount = ad_pcount + 1.0f;
			}
			ad_thing = inRange.next ();
		}
		if (!(ad_pcount == 0.0f))
			goto s489470;
		G->ad_lastspawn = Ent (ad_spot);
		return Ent (ad_spot);
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT1) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = 1.0f;
	}
	else
	{
		ad_start2 = 0.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT2) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 2.0f;
	}
	t0 = qc::ad_query_configflag (qk::ad_SVR_SPAWN_BIT3) > 0.0f;
	if (QI (t0))
	{
		ad_start2 = ad_start2 + 4.0f;
	}
	if (ad_start2 > 0.0f)
	{
		bi::dprint (qstr::unique_info_player_start2_active_nl);
	}
	ad_runeactive = qc::ad_query_configflag (qk::ad_SVR_RUNE_ALL);
	t1 = ad_start2 > 0.0f;
	if ((ad_runeactive > 0.0f) || t1)
	{
		ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start2).ofs ();
		for (;;)
		{
			frame.loop ();
			if (!ad_spot)
				break;
			t0 = ad_runeactive > 0.0f;
			if (QI (t0))
			{
				t1 = E (ad_spot)->ad_startspawn2 == 0.0f;
			}
			if (t0 && t1)
			{
				return Ent (ad_spot);
			}
			if (E (ad_spot)->ad_startspawn2 == ad_start2)
			{
				return Ent (ad_spot);
			}
			ad_spot = bi::find (Ent (ad_spot), fld::classname, qstr::info_player_start2).ofs ();
		}
	}
	ad_spot = bi::find (G->world, fld::classname, qstr::info_player_start).ofs ();
	if (!ad_spot)
	{
		bi::dprint (qstr::missing_info_player_start_nl);
	}
	return Ent (ad_spot);
}

// ad/ad_client.qc:748
void ad_PutClientInServer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PutClientInServer);
	const Ent self = game::self ();
	bi::dprint (qstr::putclientinserver_nl);
	G->ad_client_ent = G->self;
	self.set (&qfields::classname, qstr::player);
	self.set (&qfields::ad_classtype, qk::ad_CT_PLAYER);
	self.set (&qfields::ad_classgroup, qk::ad_CG_PLAYERS);
	self.set (&qfields::flags, qk::FL_CLIENT);
	self.set (&qfields::ad_estate, qk::ad_ESTATE_ON);
	self.set (&qfields::ad_estate_off, game::Fn (fnum::ad_SUB_Null));
	G->ad_cinematic_running = 0.0f;
	G->ad_intermission_running = 0.0f;
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		qc::ad_Client_SetupEvilmode ();
	}
	else
	{
		qc::ad_Client_ResetEvilmode (-1.0f);
	}
	qc::ad_SetupSpawnCoopLocations ();
	qc::ad_SetupIntermissionCamera ();
	int ad_spot = qc::ad_SelectSpawnPoint ().ofs ();
	if (E (ad_spot)->target.id ())
	{
		self.set (&qfields::ad_target2, E (ad_spot)->target);
	}
	else
	{
		self.set (&qfields::ad_target2, qstr::empty);
	}
	if (E (ad_spot)->ad_cameratarget.id ())
	{
		self.set (&qfields::ad_cameratarget, E (ad_spot)->ad_cameratarget);
	}
	self.set (&qfields::ad_headmdl, game::Str (G->ad_MODEL_PLAYER_HEAD));
	self.set (&qfields::takedamage, qk::DAMAGE_AIM);
	self.set (&qfields::solid, qk::SOLID_SLIDEBOX);
	self.set (&qfields::movetype, qk::MOVETYPE_WALK);
	self.set (&qfields::ad_classmove, qk::ad_MON_MOVEWALK);
	self.set (&qfields::ad_show_hostile, 0.0f);
	self.set (&qfields::ad_gibhealth, -40.0f);
	self.set (&qfields::ad_gibbed, 0.0f);
	self.set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
	self.set (&qfields::dmg, qk::ad_WATER_DAMAGE);
	self.set (&qfields::effects, 0.0f);
	self.set (&qfields::ad_steplast, 1.0f);
	self.set (&qfields::jump_flag, 0.0f);
	// Reset gravity effects
	self.set (&qfields::ad_oldgravity, 0.0f);
	// Standard feet sounds
	self.set (&qfields::ad_steptype, qk::ad_FS_TYPEMEDIUM);
	// No centerprint active
	self.set (&qfields::ad_suppressCenterPrint, 0.0f);
	if (E (G->world)->ad_ckeyhint == 1.0f)
	{
		self.set (&qfields::ad_ckeyhint, 1.0f);
	}
	// Remove powerup effects (not vania)
	qc::ad_ResetPowerSystem (G->self, 0.0f, 0.0f);
	// Reset/initialize debuff system
	qc::ad_ResetDebuffSystem (G->self);
	self.set (&qfields::enemy, G->world);
	qc::ad_DecodeLevelParms ();
	if (qc::ad_Client_QueryEvilmode () != 0.0f)
	{
		self.set (&qfields::weapon, qk::IT_AXE);
		// Pick best weapon from inventory
	}
	else
	{
		self.set (&qfields::weapon, qc::ad_W_BestWeapon (G->self));
		// Update hud icons and v_model
	}
	qc::ad_W_SetCurrentAmmo (G->self);
	self.set (&qfields::ad_attack_finished, G->time);
	self.set (&qfields::ad_th_pain, game::Fn (fnum::ad_player_pain));
	self.set (&qfields::ad_th_die, game::Fn (fnum::ad_player_death));
	// The player is alive!
	self.set (&qfields::deadflag, qk::DEAD_NO);
	// make sure player has 0 velocity when spawning
	self.set (&qfields::ad_pausetime, 0.0f);
	// Make screen total is correct
	qc::ad_update_hud_totals (qk::ad_HUD_MONSTERS);
	// Update monsters and secrets
	qc::ad_update_hud_totals (qk::ad_HUD_SECRETS);
	self.set (&qfields::ad_randomcells, 0.0f);
	self.set (&qfields::ad_randomshells, 0.0f);
	self.set (&qfields::origin, E (ad_spot)->origin + glm::vec3 (0.0f, 0.0f, 1.0f));
	if (!qvnot (E (ad_spot)->mangle))
	{
		self.set (&qfields::angles, E (ad_spot)->mangle);
	}
	else
	{
		self.set (&qfields::angles, E (ad_spot)->angles);
	}
	self.set (&qfields::v_angle, self->angles);
	// turn this way immediately
	self.set (&qfields::fixangle, 1.0f);
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER_EYES));
	G->ad_modelindex_eyes = self->modelindex;
	bi::setmodel (G->self, Str (G->ad_MODEL_PLAYER));
	G->ad_modelindex_player = self->modelindex;
	// -16 -16 -24, 16 16 32
	self.set (&qfields::ad_bbmins, qk::ad_VEC_HULLSHORT_MIN);
	self.set (&qfields::ad_bbmaxs, qk::ad_VEC_HULLSHORT_MAX);
	bi::setsize (G->self, self->ad_bbmins, self->ad_bbmaxs);
	self.set (&qfields::view_ofs, glm::vec3 (0.0f, 0.0f, 22.0f));
	game::playFrame (game::Fn (fnum::ad_player_stand1), self);
	if (QCPP_SNE (self->ad_cameratarget, qstr::empty) && (G->coop == 0.0f))
	{
		self.set (&qfields::enemy, bi::find (G->world, fld::targetname, self->ad_cameratarget));
		if (!(E (self->enemy)->ad_classtype == qk::ad_CT_MISCCAM))
		{
			return;
		}
		// Camera
		G->ad_cam_focus = self->enemy;
		// Player
		G->ad_cam_client = G->self;
		// Special start
		G->ad_cam_startup = 1.0f;
		// Lets begin!
		G->ad_cam_active = qk::ad_CINECAM_SETUP;
		return;
	}
	if (G->deathmatch || G->coop)
	{
		bi::makevectors (self->angles);
		qc::ad_spawn_tfog (self->origin + (G->v_forward * 20.0f));
	}
	qc::ad_spawn_tdeath (self->origin, G->self);
}

// ad/ad_client.qc:877
void ad_Client_LadderSounds (Ent ad_targ)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_Client_LadderSounds);
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	if (qc::ad_query_configflag (qk::ad_SVR_FOOTSTEP) == 1.0f)
	{
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->sounds == 4.0f)
	{
		return;
	}
	float ad_rndsound = qbi::random ();
	float t0 = ad_rndsound < 0.25f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise1.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise1.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.5f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise2.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise2.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	t0 = ad_rndsound < 0.75f;
	if (QI (t0))
	{
		t1 = E (E (ad_targ)->ad_entladder)->noise3.id ();
	}
	if (t0 && QF (t1))
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise3.bits ())), 1.0f, qk::ATTN_NORM);
		return;
	}
	if (E (E (ad_targ)->ad_entladder)->noise4.id ())
	{
		qc::sound (ad_targ, qk::CHAN_BODY, Str (QI (E (E (ad_targ)->ad_entladder)->noise4.bits ())), 1.0f, qk::ATTN_NORM);
	}
}

// ad/ad_client.qc:897
void ad_PlayerPreThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerPreThink);
	if (G->ad_chaoscount <= 2.0f)
	{
		G->ad_chaoscount = G->ad_chaoscount + 1.0f;
		if (G->ad_framecount > qk::ad_RND_FRAMECOUNT)
		{
			qc::ad_Client_SyncPrevEvilmode ();
			if (qc::ad_rnd_CheckNoQuickLoad () != 0.0f)
			{
				game::dprint (qstr::fc, G->ad_framecount, qstr::skill_4_death_detected_nl);
				G->ad_chaoscount = 10.0f;
				G->ad_framecount = G->ad_framecount + qk::ad_RND_FRAMECOUNT;
			}
			else
			{
				game::dprint (qstr::fc, G->ad_framecount, qstr::save_game_found_nl);
			}
		}
		if (G->ad_chaoscount == 2.0f)
		{
			if (qc::ad_rnd_CheckSaveGameReboot () != 0.0f)
			{
				bi::localcmd (qstr::restart_nl);
				G->ad_postthink = 1.0f;
				G->ad_prethink = 1.0f;
				return;
			}
		}
	}
	if (G->ad_prethink == 0.0f)
	{
		// prethink flag complete
		G->ad_prethink = 1.0f;
		// postthink flag reset
		G->ad_postthink = 0.0f;
		// Setup and sync serverflag
		qc::ad_sync_configflag ();
		game::self ().set (&qfields::ad_air_finished, G->time + qk::ad_WATER_AIR);
		G->ad_ext_active = bi::cvar (qstr::pr_checkextension);
		if (!QI (G->ad_ext_active))
		{
			G->ad_engine = qk::ad_ENG_FITZ;
			G->ad_ext_dpsurf = 0.0f;
			G->ad_ext_dpfog = 0.0f;
			G->ad_ext_dppart = 0.0f;
			G->ad_ext_dpsnow = 0.0f;
			G->ad_ext_dprain = 0.0f;
		}
		if (G->ad_trig_cdtrack > 0.0f)
		{
			qc::ad_trigger_cdtrack_change (game::self ());
		}
		if (QI (QCPP_SNE (G->ad_trig_skybox, qstr::empty)))
		{
			qc::ad_trigger_skybox_change (G->self);
		}
		if (G->ad_map_gravity != qk::ad_DEF_GRAVITY)
		{
			bi::cvar_set (qstr::sv_gravity, Str (QI (bi::ftos (G->ad_map_gravity).bits ())));
		}
	}
	if (G->ad_intermission_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CycleIntermissionCamera ();
		return;
	}
	if (G->ad_secloc_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		qc::ad_CheckSecretCamera (game::self ());
		return;
	}
	if (E (G->self)->ad_entactive && E (G->self)->ad_entattachment.bits ())
	{
		bi::setorigin (E (G->self)->ad_entattachment, E (G->self)->origin);
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		qc::ad_impulse_notvalid (game::self ());
		return;
	}
	if (G->ad_skill != G->ad_oskill)
	{
		if (qc::ad_Client_QueryEvilskill () != 0.0f)
		{
			qc::ad_Client_SetupEvilmode ();
			qc::ad_Client_DispEvilmsg (game::self ());
		}
		else
		{
			qc::ad_Client_ResetEvilmode (G->ad_oskill);
		}
		G->ad_oskill = G->ad_skill;
	}
	bi::makevectors (E (G->self)->v_angle);
	qc::ad_CheckRules (game::self ());
	qc::ad_WaterMove ();
	if (E (G->self)->waterlevel == 2.0f)
	{
		qc::ad_CheckWaterJump (game::self ());
	}
	if (E (G->self)->deadflag >= qk::DEAD_DEAD)
	{
		qc::ad_ClientDeath ();
		return;
	}
	if (E (G->self)->deadflag == qk::DEAD_DYING)
	{
		return;
	}
	float t0 = (float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS);
	int t1 = QI (t0 != 0.0f);
	if (t1)
	{
		t1 = QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND));
	}
	if (t0 && QF (t1))
	{
		game::self ().set (&qfields::ad_jumpboots_onground, 1.0f);
	}
	qc::ad_GrappleHook_Client (game::self ());
	if (E (G->self)->ad_onladder == qk::ad_LADDER_JUMP)
	{
		// self.ad_onladder = ad_LADDER_NONE;
		game::self ().set (&qfields::ad_onladder, 0.0f);
		if (G->ad_ext_fteskin && (G->ad_ext_fteskin != 0.0f) && (E (E (G->self)->ad_entladder)->skin == -16.0f))
		{
			if ((E (G->self)->ad_timeladder < G->time) && (E (G->self)->velocity.x != 0.0f) &&
			    (E (G->self)->velocity.y != 0.0f))
			{
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				qc::ad_Client_LadderSounds (G->self);
			}
		}
		else if (E (G->self)->button2 != 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
			QSETF (G->self, fld::velocity_z, 489988, E (E (G->self)->ad_entladder)->speed);
			game::self ().set (&qfields::gravity, 1.00000001e-07f);
			if (E (G->self)->ad_timeladder < G->time)
			{
				game::self ().set (&qfields::ad_timeladder, G->time + E (E (G->self)->ad_entladder)->waitmin);
				qc::ad_Client_LadderSounds (G->self);
			}
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
			game::self ().set (&qfields::velocity, 0.899999976f * E (G->self)->velocity);
			QSETF (G->self, fld::velocity_z, 490011, 0.0f);
		}
	}
	else if (E (G->self)->ad_onladder == qk::ad_LADDER_VEL)
	{
		if (E (G->self)->button2 != 0.0f)
		{
			game::self ().set (&qfields::ad_blockladder, G->time + 0.100000001f);
			game::self ().set (&qfields::flags, E (G->self)->flags - qk::FL_ONGROUND);
			qc::ad_PlayerJump (game::self ());
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
			// self.ad_onladder = ad_LADDER_NONE;
		}
		game::self ().set (&qfields::ad_onladder, 0.0f);
	}
	else
	{
		if (E (G->self)->ad_oldgravity > 0.0f)
		{
			game::self ().set (&qfields::gravity, E (G->self)->ad_oldgravity);
		}
		else
		{
			game::self ().set (&qfields::gravity, 1.0f);
		}
		if (E (G->self)->button2 != 0.0f)
		{
			qc::ad_PlayerJump (game::self ());
		}
		else
		{
			game::self ().set (&qfields::flags, (float)((int)E (G->self)->flags | (int)qk::FL_JUMPRELEASED));
		}
	}
	if (G->time < E (G->self)->ad_pausetime)
	{
		game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
	}
}

// ad/ad_client.qc:1109
void ad_PlayerPostThink ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerPostThink);
	if ((G->ad_prethink == 1.0f) && (G->ad_postthink == 0.0f))
	{
		if ((float)((int)E (G->self)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			// postthink flag complete
			G->ad_postthink = 1.0f;
			// Map Variable are live
			G->ad_mapvar_cvar = 1.0f;
			if (qc::ad_rnd_CheckNoQuickLoad () && (G->ad_framecount > qk::ad_RND_FRAMECOUNT))
			{
				game::self ().set (&qfields::deathtype, qstr::loadingevil);
				qc::ad_centerprint (G->self, qstr::cannot_resurrect_evil_mode_nl);
				qc::ad_T_Damage (G->self, G->world, G->world, qk::ad_MEGADEATH, qk::ad_NOARMOR);
				return;
			}
			if (!QI (E (G->self)->ad_cshift_upd))
			{
				game::self ().set (&qfields::ad_cshift_time, -1.0f);
			}
			if (E (G->world)->ad_water_alpha != 0.0f)
			{
				G->ad_liquid_alpha = E (G->world)->ad_water_alpha;
				qc::stuffcmd (G->self, qstr::nl_r_wateralpha);
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, qk::ad_BUFFER_STUFFCMD);
				qc::stuffcmd (G->self, qstr::nl_2);
				bi::dprint (qstr::water_alpha);
				qc::ad_lftos (G->self, G->ad_liquid_alpha, 1.0f, 3.0f, qk::ad_BUFFER_DPRINT);
				bi::dprint (qstr::nl);
			}
			else
			{
				G->ad_liquid_alpha = bi::cvar (qstr::r_wateralpha);
			}
			G->ad_autoaim_cvar = bi::cvar (qstr::sv_aim);
			if (G->ad_fog_active != 0.0f)
			{
				qc::ad_change_fog (G->self);
			}
			else
			{
				qc::ad_setup_fog_controller (game::self ());
			}
			if (G->ad_skyfog_active != 0.0f)
			{
				qc::ad_change_skyfog (G->self);
			}
			else
			{
				qc::ad_setup_skyfog_controller (game::self ());
			}
			qc::ad_display_configflag (game::self ());
			qc::ad_display_version (game::self ());
			qc::ad_warning_chaosmode (game::self ());
		}
	}
	if (G->ad_intermission_running > 0.0f)
	{
		return;
	}
	if (G->ad_secloc_running > 0.0f)
	{
		return;
	}
	if (G->ad_cinematic_running > 0.0f)
	{
		if ((G->ad_cam_client == G->self) && G->ad_cam_locked)
		{
			if (G->ad_cam_movement != 0.0f)
			{
				if (E (G->ad_cam_track)->ad_attack_finished < G->time)
				{
					if (!QI (qc::ad_CheckZeroVector (E (E (G->ad_cam_track)->enemy)->origin)))
					{
						bi::setorigin (G->self, E (E (G->ad_cam_track)->enemy)->origin);
					}
					G->ad_cam_movement = 0.0f;
				}
				else if (G->ad_cam_bezier != 0.0f)
				{
					G->ad_cam_track.set (&qfields::delay,
					                     E (G->ad_cam_track)->wait - (E (G->ad_cam_track)->ad_attack_finished - G->time));
					QSETV (OFS_RETURN,
					       qc::ad_bezier_curve (E (G->ad_cam_track)->ad_pos4,
					                            E (G->ad_cam_track)->ad_pos5,
					                            E (G->ad_cam_track)->ad_pos6,
					                            E (G->ad_cam_track)->wait,
					                            E (G->ad_cam_track)->delay));
					QSETV3 (G->ad_cam_track, fld::origin, 490181, QV (OFS_RETURN));
					if (!QI (qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin)))
					{
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
				}
				else
				{
					if (!QI (qc::ad_CheckZeroVector (E (G->ad_cam_track)->origin)))
					{
						bi::setorigin (G->self, E (G->ad_cam_track)->origin);
					}
				}
			}
			if (E (G->ad_cam_focus)->ad_focalpoint > 0.0f)
			{
				game::self ().set (&qfields::ad_angletarget, E (G->ad_cam_focus)->ad_angletarget);
				qc::ad_TargetMovedir (game::self (), G->self, 1.0f);
				G->ad_cam_newangle = bi::vectoangles (E (G->self)->movedir);
				if (!QI (G->ad_cam_lastanglevalid))
				{
					G->ad_cam_lastanglevalid = 1.0f;
					G->ad_cam_lastangle = G->ad_cam_newangle;
				}
				G->ad_cam_newangle = qc::ad_vectormod (G->ad_cam_newangle);
				G->ad_cam_lastangle = qc::ad_vectormod (G->ad_cam_lastangle);
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.x, G->ad_cam_lastangle.x) != 0.0f)
				{
					if (G->ad_cam_newangle.x > G->ad_cam_lastangle.x)
					{
						G->ad_cam_newangle.x = G->ad_cam_newangle.x - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.x = G->ad_cam_lastangle.x - 360.0f;
					}
				}
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.y, G->ad_cam_lastangle.y) != 0.0f)
				{
					if (G->ad_cam_newangle.y > G->ad_cam_lastangle.y)
					{
						G->ad_cam_newangle.y = G->ad_cam_newangle.y - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.y = G->ad_cam_lastangle.y - 360.0f;
					}
				}
				if (qc::ad_camera_check_anglezero (G->ad_cam_newangle.z, G->ad_cam_lastangle.z) != 0.0f)
				{
					if (G->ad_cam_newangle.z > G->ad_cam_lastangle.z)
					{
						G->ad_cam_newangle.z = G->ad_cam_newangle.z - 360.0f;
					}
					else
					{
						G->ad_cam_lastangle.z = G->ad_cam_lastangle.z - 360.0f;
						// ad_cam_focus.ad_angleblend = ad_CINECAM_ANGLEBLEND;
					}
				}
				G->ad_cam_focus.set (&qfields::ad_angleblend, 0.0299999993f);
				G->ad_cam_angle = (G->ad_cam_newangle * E (G->ad_cam_focus)->ad_angleblend) +
				                  (G->ad_cam_lastangle * (1.0f - E (G->ad_cam_focus)->ad_angleblend));
				G->ad_cam_angle = qc::ad_vectormod (G->ad_cam_angle);
				G->ad_cam_lastangle = G->ad_cam_angle;
				G->ad_cam_angle.x = 0.0f - G->ad_cam_angle.x;
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
			}
			else
			{
				game::self ().set (&qfields::v_angle, G->ad_cam_angle);
				game::self ().set (&qfields::angles, G->ad_cam_angle);
				QSETF (G->self, fld::angles_z, 490271, 0.0f);
			}
			game::self ().set (&qfields::fixangle, 1.0f);
		}
		return;
	}
	if (E (G->self)->deadflag != 0.0f)
	{
		return;
	}
	if (QI (QCPP_SNE (E (G->self)->ad_target2, qstr::empty)))
	{
		qc::ad_trigger_strs (Str (QI (E (G->self)->ad_target2.bits ())), G->self);
		game::self ().set (&qfields::ad_target2, qstr::empty);
	}
	qc::ad_W_WeaponFrame ();
	if ((G->ad_map_fallspeeddebug == 1.0f) && (G->ad_developer == 1.0f) && (E (G->self)->jump_flag != 0.0f))
	{
		game::dprint (E (G->self)->jump_flag, qstr::space);
	}
	if (((E (G->self)->velocity.z == 0.0f) && !(float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) && G->ad_postthink)
	{
		if ((E (G->self)->ad_jumptimer < G->time) && (E (G->self)->movetype != qk::MOVETYPE_NOCLIP))
		{
			QSETF (G->self, fld::ad_jumptimer, 490320, G->time + 0.100000001f);
			RadiusList inRange (E (G->self)->origin, 96.0f);
			game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			while (frame.turn () && E (G->self)->ad_jumptouch)
			{
				if (E (E (G->self)->ad_jumptouch)->ad_classtype == qk::ad_CT_FUNCBREAKMDL)
				{
					if ((float)((int)E (E (G->self)->ad_jumptouch)->spawnflags & (int)qk::ad_BREAK_NOSHOOT) != 0.0f)
					{
						game::self ().set (&qfields::ad_jumptimer, G->time + 2.0f);
						game::dprint (qstr::sliding_unbreakable_obj_at, E (E (G->self)->ad_jumptouch)->origin, qstr::nl_2);
					}
					else
					{
						float t0 = E (E (G->self)->ad_jumptouch)->origin.z + E (E (G->self)->ad_jumptouch)->ad_bbmaxs.z;
						if ((t0 < (E (G->self)->origin.z - E (G->self)->view_ofs.z)) &&
						    (qbi::vlen (E (E (G->self)->ad_jumptouch)->origin - E (G->self)->origin) <= 64.0f))
						{
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_jumpsquash, 1.0f);
							Ent (E (G->self)->ad_jumptouch).set (&qfields::ad_nodebuginfo, 1.0f);
							qc::ad_trigger_ent (Ent (QI (E (G->self)->ad_jumptouch.bits ())), G->self);
						}
					}
				}
				game::self ().set (&qfields::ad_jumptouch, Ent (inRange.next ()));
			}
		}
	}
	if (((E (G->self)->jump_flag < G->ad_map_fallspeedlow) && (float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)) &&
	    E (G->self)->health > 0.0f)
	{
		if (E (G->self)->watertype == qk::CONTENT_WATER)
		{
			qc::sound (G->self, qk::CHAN_BODY, qstr::player_h2ojump_wav, 1.0f, qk::ATTN_NORM);
			if (G->ad_map_falldmgwater > 0.0f)
			{
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmgwater, qk::ad_DAMARMOR);
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
				game::self ().set (&qfields::deathtype, qstr::falling);
			}
		}
		else if (E (G->self)->jump_flag < G->ad_map_fallspeedhigh)
		{
			if (G->ad_map_falldmg > 0.0f)
			{
				qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_falldmg, qk::ad_DAMARMOR);
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land2_wav, 1.0f, qk::ATTN_NORM);
				game::self ().set (&qfields::deathtype, qstr::falling);
			}
			else
			{
				qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
			}
		}
		else
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::player_land_wav, 1.0f, qk::ATTN_NORM);
		}
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	if (E (G->self)->ad_touchedliquid < G->time && QCPP_SNE (E (G->self)->ad_touchedsound, qstr::empty))
	{
		qc::sound (G->self, qk::CHAN_BODY, Str (QI (E (G->self)->ad_touchedsound.bits ())), 1.0f, qk::ATTN_NORM);
		game::self ().set (&qfields::ad_touchedsound, qstr::empty);
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND)))
	{
		game::self ().set (&qfields::jump_flag, E (G->self)->velocity.z);
	}
	else
	{
		game::self ().set (&qfields::jump_flag, 0.0f);
	}
	qc::ad_ClientPowerups (game::self ());
	qc::ad_ClientDeBuff ();
}

// ad/ad_client.qc:1393
void ad_PlayerJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_PlayerJump);
	if ((float)((int)self->flags & (int)qk::FL_WATERJUMP) != 0.0f)
	{
		return;
	}
	if (self->waterlevel >= 2.0f)
	{
		if (self->watertype == qk::CONTENT_WATER)
		{
			QSETF (self, fld::velocity_z, 490493, 100.0f);
		}
		else if (self->watertype == qk::CONTENT_SLIME)
		{
			QSETF (self, fld::velocity_z, 490499, 80.0f);
		}
		else
		{
			QSETF (self, fld::velocity_z, 490502, 50.0f);
		}
		if (self->ad_swim_flag < G->time)
		{
			self.set (&qfields::ad_swim_flag, G->time + 1.0f);
			if (qbi::random () < 0.5f)
			{
				qc::sound (self, qk::CHAN_BODY, qstr::misc_water1_wav, 1.0f, qk::ATTN_NORM);
				return;
			}
			qc::sound (self, qk::CHAN_BODY, qstr::misc_water2_wav, 1.0f, qk::ATTN_NORM);
		}
		return;
	}
	if ((float)((int)self->ad_moditems & (int)qk::ad_IT_ARTJUMPBOOTS) != 0.0f)
	{
		if ((float)((int)self->flags & (int)qk::FL_ONGROUND) != 0.0f)
		{
			if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
			{
				return;
			}
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			self.set (&qfields::button2, 0.0f);
			self.set (&qfields::ad_jumpboots_sound, 0.0f);
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_ONGROUND));
			self.set (&qfields::ad_jumpboots_onground, 0.0f);
			self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
			qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3A), 1.0f, qk::ATTN_NORM);
			QSETF (self, fld::velocity_z, 490568, self->velocity.z + G->ad_map_jumpheight);
		}
		else
		{
			if ((self->ad_jumpboots_airmax == -1.0f) || (self->ad_jumpboots_airlvl >= 1.0f) || self->ad_jumpboots_onground)
			{
				if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
				{
					return;
				}
				self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
				self.set (&qfields::button2, 0.0f);
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.400000006f);
				if (self->ad_jumpboots_onground != 0.0f)
				{
					self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airmax);
				}
				self.set (&qfields::ad_jumpboots_onground, 0.0f);
				self.set (&qfields::ad_jumpboots_airlvl, self->ad_jumpboots_airlvl - 1.0f);
				qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3B), 1.0f, qk::ATTN_NORM);
				QSETF (self, fld::velocity_z, 490614, self->ad_jumpboots_height);
			}
			else if (self->ad_jumpboots_sound < G->time)
			{
				self.set (&qfields::ad_jumpboots_sound, G->time + 0.200000003f);
				qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_ARTJUMPBOOTS3C), 1.0f, qk::ATTN_NORM);
			}
		}
		if (!(self->ad_jumpboots_forward > 0.0f))
		{
			return;
		}
		self.set (&qfields::pos1, self->origin);
		self.set (&qfields::pos2, self->velocity);
		QSETF (self, fld::pos2_z, 490638, 0.0f);
		QSETF (self, fld::pos1_z, 490640, 0.0f);
		self.set (&qfields::ad_pos3, self->pos1 + self->pos2);
		self.set (&qfields::t_length, qbi::vlen (self->ad_pos3 - self->pos1));
		if (!(self->t_length < self->ad_jumpboots_forward))
		{
			return;
		}
		bi::makevectors (self->v_angle);
		self.set (&qfields::finalangle, qbi::normalize (G->v_forward));
		self.set (&qfields::velocity, self->velocity + (self->finalangle * (self->ad_jumpboots_forward - self->t_length)));
		return;
	}
	if (self->ad_onladder == qk::ad_LADDER_VEL)
	{
		self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
		// don't stairwalk
		self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
		self.set (&qfields::button2, 0.0f);
		qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, qk::ATTN_NORM);
		bi::makevectors (self->v_angle);
		self.set (&qfields::velocity, G->v_forward * G->ad_map_jumpheight);
		return;
	}
	if (!QI ((float)((int)self->flags & (int)qk::FL_ONGROUND)))
	{
		return;
	}
	// don't pogo stick
	if (!QI ((float)((int)self->flags & (int)qk::FL_JUMPRELEASED)))
	{
		return;
	}
	self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
	// don't stairwalk
	self.set (&qfields::flags, self->flags - qk::FL_ONGROUND);
	self.set (&qfields::button2, 0.0f);
	qc::sound (self, qk::CHAN_BODY, Str (G->ad_SOUND_PLAYER_JUMP), 1.0f, qk::ATTN_NORM);
	QSETF (self, fld::velocity_z, 490728, self->velocity.z + G->ad_map_jumpheight);
}

// ad/ad_client.qc:1534
void ad_WaterMove ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_WaterMove);
	if (E (G->self)->movetype == qk::MOVETYPE_NOCLIP)
	{
		if (E (G->self)->ad_air_finished < (G->time + 2.0f))
		{
			game::self ().set (&qfields::ad_air_finished, G->time + 2.0f);
		}
		return;
	}
	if (E (G->self)->health < 0.0f)
	{
		return;
	}
	if (E (G->self)->waterlevel != 3.0f)
	{
		if (E (G->self)->ad_air_finished < G->time)
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gasp2_wav, 1.0f, qk::ATTN_NORM);
			// else if (self.ad_air_finished < time + (ad_WATER_AIR-3))
		}
		else if (E (G->self)->ad_air_finished < (G->time + 9.0f))
		{
			qc::sound (G->self, qk::CHAN_VOICE, qstr::player_gasp1_wav, 1.0f, qk::ATTN_NORM);
		}
		QSETF (G->self, fld::ad_air_finished, 490770, G->time + qk::ad_WATER_AIR);
		game::self ().set (&qfields::dmg, G->ad_map_hazarddmg_x);
		// drown!
	}
	else if (E (G->self)->ad_air_finished < G->time)
	{
		if (E (G->self)->ad_pain_finished < G->time)
		{
			game::self ().set (&qfields::dmg, E (G->self)->dmg + G->ad_map_hazarddmg_x);
			if (E (G->self)->dmg > 15.0f)
			{
				game::self ().set (&qfields::dmg, 10.0f);
			}
			qc::ad_T_Damage (G->self, G->world, G->world, E (G->self)->dmg, qk::ad_DAMARMOR);
			QSETF (G->self, fld::ad_pain_finished, 490797, G->time + 1.0f);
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
		if ((float)((int)E (G->self)->ad_moditems & (int)qk::ad_IT_ARTLAVASHIELD) != 0.0f)
		{
			qc::ad_PlayLavaShieldSound (G->self);
		}
		else if (E (G->self)->ad_dmgtime < G->time)
		{
			if (E (G->self)->ad_radsuit_finished > G->time)
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
			}
			else
			{
				game::self ().set (&qfields::ad_dmgtime, G->time + 0.200000003f);
			}
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_z * E (G->self)->waterlevel, qk::ad_DAMARMOR);
		}
		// do damage
	}
	else if (E (G->self)->watertype == qk::CONTENT_SLIME)
	{
		if (E (G->self)->ad_dmgtime < G->time && E (G->self)->ad_radsuit_finished < G->time)
		{
			game::self ().set (&qfields::ad_dmgtime, G->time + 1.0f);
			qc::ad_T_Damage (G->self, G->world, G->world, G->ad_map_hazarddmg_y * E (G->self)->waterlevel, qk::ad_DAMARMOR);
		}
		// player enter water sound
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
		game::self ().set (&qfields::flags, E (G->self)->flags + qk::FL_INWATER);
		game::self ().set (&qfields::ad_dmgtime, 0.0f);
	}
	if (!QI ((float)((int)E (G->self)->flags & (int)qk::FL_WATERJUMP)))
	{
		game::self ().set (&qfields::velocity,
		                   E (G->self)->velocity -
		                       (((0.800000012f * E (G->self)->waterlevel) * G->frametime) * E (G->self)->velocity));
	}
}

// ad/ad_client.qc:1610
void ad_CheckWaterJump (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_CheckWaterJump);
	bi::makevectors (self->angles);
	glm::vec3 ad_start = self->origin;
	ad_start.z = ad_start.z + 8.0f;
	G->v_forward.z = 0.0f;
	qbi::normalize (G->v_forward);
	glm::vec3 ad_end = ad_start + (G->v_forward * 24.0f);
	bi::traceline (ad_start, ad_end, 1.0f, self);
	// solid at waist
	if (G->trace_fraction < 1.0f)
	{
		ad_start.z = (ad_start.z + self->maxs.z) - 8.0f;
		ad_end = ad_start + (G->v_forward * 24.0f);
		self.set (&qfields::movedir, G->trace_plane_normal * -50.0f);
		bi::traceline (ad_start, ad_end, 1.0f, self);
		// open at eye level
		if (G->trace_fraction == 1.0f)
		{
			self.set (&qfields::flags, (float)((int)self->flags | (int)qk::FL_WATERJUMP));
			QSETF (self, fld::velocity_z, 490953, 225.0f);
			self.set (&qfields::flags, self->flags - (float)((int)self->flags & (int)qk::FL_JUMPRELEASED));
			// safety net
			self.set (&qfields::teleport_time, G->time + 2.0f);
			return;
		}
	}
}

// ad/ad_client.qc:1645
void ad_ClientRespawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientRespawn);
	qc::ad_rnd_ResetRandomSeed (game::self (), qk::ad_RND_NORESETDEATH);
	if (G->coop != 0.0f)
	{
		// make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// get the spawn parms as they were at level start
		qc::setspawnparms (G->self);
		// respawn
		qc::ad_PutClientInServer ();
		return;
	}
	if (G->deathmatch != 0.0f)
	{
		// make a copy of the dead body for appearances sake
		qc::ad_CopyToBodyQue (G->self);
		// set default spawn parms
		qc::ad_SetNewParms ();
		// respawn
		qc::ad_PutClientInServer ();
		return;
	}
	bi::localcmd (qstr::restart_nl);
}

// ad/ad_client.qc:1665
void ad_ClientDeath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientDeath);
	if ((float)((int)E (G->self)->flags & (int)qk::FL_ONGROUND) != 0.0f)
	{
		float ad_forward = qbi::vlen (E (G->self)->velocity);
		ad_forward = ad_forward - 20.0f;
		if (ad_forward <= 0.0f)
		{
			game::self ().set (&qfields::velocity, glm::vec3 (0.0f, 0.0f, 0.0f));
		}
		else
		{
			glm::vec3 v0 = ad_forward * qbi::normalize (E (G->self)->velocity);
			game::self ().set (&qfields::velocity, v0);
		}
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
	if ((!E (G->self)->button2 && !E (G->self)->button1) && !E (G->self)->button0)
	{
		return;
	}
	game::self ().set (&qfields::button2, 0.0f);
	game::self ().set (&qfields::button1, 0.0f);
	game::self ().set (&qfields::button0, 0.0f);
	qc::ad_ClientRespawn ();
}

// ad/ad_client.qc:1737
void ad_ClientObituary (Ent ad_targ, Ent ad_attacker)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ClientObituary);
	int ad_clientstring = I (77227); // (read before written on a path: the VM's slot)
	int ad_clientstring2 = I (77228); // (read before written on a path: the VM's slot)
	float ad_rnum = qbi::random ();
	if ((float)((int)E (ad_targ)->flags & (int)qk::FL_CLIENT) != 0.0f)
	{
		if (QCPP_SEQ (E (ad_attacker)->classname, qstr::teledeath))
		{
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (qstr::was_telefragged_by);
			bi::bprint (E (E (ad_attacker)->owner)->netname);
			bi::bprint (qstr::nl_2);
			E (ad_attacker)->owner.set (&qfields::frags, E (E (ad_attacker)->owner)->frags + 1.0f);
			return;
		}
		if (QCPP_SEQ (E (ad_attacker)->classname, qstr::teledeath2))
		{
			bi::bprint (qstr::satan_s_power_deflects);
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (qstr::s_telefrag_nl);
			ad_targ.set (&qfields::frags, E (ad_targ)->frags - 1.0f);
			return;
		}
		if ((float)((int)E (ad_attacker)->flags & (int)qk::FL_CLIENT) != 0.0f)
		{
			if (ad_targ == ad_attacker)
			{
				QSETF (ad_attacker, fld::frags, 491127, E (ad_attacker)->frags - 1.0f);
				bi::bprint (E (ad_targ)->netname);
				if ((E (ad_targ)->weapon == 64.0f) && (E (ad_targ)->waterlevel > 1.0f))
				{
					bi::bprint (qstr::discharges_into_the_water_nl);
					return;
				}
				if (E (ad_targ)->weapon == qk::IT_GRENADE_LAUNCHER)
				{
					bi::bprint (qstr::tries_to_put_the_pin_back);
					return;
				}
				bi::bprint (qstr::becomes_bored_with_life_nl);
				return;
			}
			if ((G->teamplay == 2.0f) && (E (ad_targ)->team > 0.0f) && (E (ad_targ)->team == E (ad_attacker)->team))
			{
				if (ad_rnum < 0.25f)
				{
					ad_clientstring = qstr::mows_down_a_teammate_nl.id ();
				}
				else if (ad_rnum < 0.5f)
				{
					ad_clientstring = qstr::checks_his_glasses_nl.id ();
				}
				else if (ad_rnum < 0.75f)
				{
					ad_clientstring = qstr::gets_a_frag_for_the_other.id ();
				}
				else
				{
					ad_clientstring = qstr::loses_another_friend_nl.id ();
				}
				bi::bprint (E (ad_attacker)->netname);
				bi::bprint (Str (ad_clientstring));
				ad_attacker.set (&qfields::frags, E (ad_attacker)->frags - 1.0f);
				return;
			}
			ad_attacker.set (&qfields::frags, E (ad_attacker)->frags + 1.0f);
			ad_rnum = E (ad_attacker)->weapon;
			if (ad_rnum == qk::IT_AXE)
			{
				ad_clientstring = qstr::was_ax_murdered_by.id ();
				ad_clientstring2 = qstr::nl_2.id ();
			}
			if (ad_rnum == qk::IT_SHOTGUN)
			{
				ad_clientstring = qstr::chewed_on.id ();
				ad_clientstring2 = qstr::s_boomstick_nl.id ();
			}
			if (ad_rnum == qk::IT_SUPER_SHOTGUN)
			{
				ad_clientstring = qstr::ate_2_loads_of.id ();
				ad_clientstring2 = qstr::s_buckshot_nl.id ();
			}
			if (ad_rnum == qk::IT_NAILGUN)
			{
				ad_clientstring = qstr::was_nailed_by.id ();
				ad_clientstring2 = qstr::nl_2.id ();
			}
			if (ad_rnum == qk::IT_SUPER_NAILGUN)
			{
				ad_clientstring = qstr::was_punctured_by.id ();
				ad_clientstring2 = qstr::nl_2.id ();
			}
			if (ad_rnum == qk::IT_GRENADE_LAUNCHER)
			{
				ad_clientstring = qstr::eats.id ();
				ad_clientstring2 = qstr::s_pineapple_nl.id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = qstr::was_gibbed_by.id ();
					ad_clientstring2 = qstr::s_grenade_nl.id ();
				}
			}
			if (ad_rnum == qk::IT_ROCKET_LAUNCHER)
			{
				ad_clientstring = qstr::rides.id ();
				ad_clientstring2 = qstr::s_rocket_nl.id ();
				if (E (ad_targ)->health < -40.0f)
				{
					ad_clientstring = qstr::was_gibbed_by.id ();
					ad_clientstring2 = qstr::s_rocket_nl.id ();
				}
			}
			if (ad_rnum == qk::IT_LIGHTNING)
			{
				ad_clientstring = qstr::accepts.id ();
				if (E (ad_attacker)->waterlevel > 1.0f)
				{
					ad_clientstring2 = qstr::s_discharge_nl.id ();
				}
				else
				{
					ad_clientstring2 = qstr::s_shaft_nl.id ();
				}
			}
			bi::bprint (E (ad_targ)->netname);
			bi::bprint (Str (ad_clientstring));
			bi::bprint (E (ad_attacker)->netname);
			bi::bprint (Str (ad_clientstring2));
			return;
		}
		QSETF (ad_targ, fld::frags, 491246, E (ad_targ)->frags - 1.0f);
		bi::bprint (E (ad_targ)->netname);
		if ((E (ad_attacker)->ad_bossflag > 0.0f) || (float)((int)E (ad_attacker)->flags & (int)qk::FL_MONSTER))
		{
			if (QI (QCPP_SNE (E (ad_attacker)->ad_deathstring, qstr::empty)))
			{
				bi::bprint (E (ad_attacker)->ad_deathstring);
				return;
			}
			bi::bprint (qstr::was_killed_by_quake_nl);
			return;
		}
		if ((E (ad_attacker)->solid == qk::SOLID_BSP) && (ad_attacker != G->world))
		{
			bi::bprint (qstr::was_squished_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_EXPLO_BOX)
		{
			bi::bprint (qstr::blew_up_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SPIKESHOOTER)
		{
			bi::bprint (qstr::did_not_stick_around_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GRENADESHOOTER)
		{
			bi::bprint (qstr::was_pineappled_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_ROCKETSHOOTER)
		{
			bi::bprint (qstr::was_blasted_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_LIGHTSHOOTER)
		{
			bi::bprint (qstr::was_struck_down_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_GASSHOOTER)
		{
			bi::bprint (qstr::was_burnt_to_a_crisp_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_PENDULUM)
		{
			bi::bprint (qstr::was_cleaved_in_two_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_SAWBLADE)
		{
			bi::bprint (qstr::was_sliced_to_pieces_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_FIREBALL)
		{
			bi::bprint (qstr::ate_a_lavaball_nl);
			return;
		}
		if (E (ad_attacker)->ad_classtype == qk::ad_CT_TRIGLEVEL)
		{
			bi::bprint (qstr::tried_to_leave_nl);
			return;
		}
		if (E (ad_targ)->watertype == -3.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (qstr::sleeps_with_the_fishes_nl);
				return;
			}
			bi::bprint (qstr::sucks_it_down_nl);
			return;
		}
		if (E (ad_targ)->watertype == -4.0f)
		{
			if (qbi::random () < 0.5f)
			{
				bi::bprint (qstr::gulped_a_load_of_slime_nl);
				return;
			}
			bi::bprint (qstr::can_t_exist_on_slime_alone);
			return;
		}
		if (E (ad_targ)->watertype == -5.0f)
		{
			if (E (ad_targ)->health < -15.0f)
			{
				bi::bprint (qstr::burst_into_flames_nl);
				return;
			}
			if (qbi::random () < 0.5f)
			{
				bi::bprint (qstr::turned_into_hot_slag_nl);
				return;
			}
			bi::bprint (qstr::visits_the_volcano_god_nl);
			return;
		}
		if (E (ad_targ)->ad_burning != 0.0f)
		{
			bi::bprint (qstr::was_burnt_to_a_crisp_nl);
			return;
		}
		if (E (ad_targ)->ad_poisoned != 0.0f)
		{
			bi::bprint (qstr::was_poisoned_nl);
			return;
		}
		if (E (ad_targ)->ad_bleeding != 0.0f)
		{
			bi::bprint (qstr::bled_to_death_nl);
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, qstr::loadingevil))
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (qstr::is_too_evil_to_live_again);
			return;
		}
		if (QCPP_SEQ (E (ad_targ)->deathtype, qstr::falling))
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (qstr::fell_to_his_death_nl);
			return;
		}
		if (E (ad_targ)->ad_touchedvoid != 0.0f)
		{
			ad_targ.set (&qfields::deathtype, G->ad_string_null);
			bi::bprint (qstr::touched_the_void_nl);
			return;
		}
		bi::bprint (qstr::is_dead_jim_nl);
	}
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
