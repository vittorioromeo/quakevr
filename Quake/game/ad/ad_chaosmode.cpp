// ad_chaosmode.cpp -- the game code of QuakeC's ad/ad_chaosmode.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_chaosmode.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
constexpr int ad_randomseed = 25559;
constexpr int ad_randomprev = 25566;
} // namespace g
namespace fld
{
constexpr int classname = 28;
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_rnd_cachesounds = 9843;
constexpr int ad_rnd_playsurprise = 9844;
constexpr int ad_rnd_checkseedrange = 9845;
constexpr int ad_set_randflags = 9846;
constexpr int ad_disable_randflags = 9847;
constexpr int ad_check_randflags = 9848;
constexpr int ad_check_customflags = 9849;
constexpr int ad_clean_randflags = 9850;
constexpr int ad_read_randflags = 9851;
constexpr int ad_displaycenter_randomseed = 9852;
constexpr int ad_warning_chaosmode = 9853;
constexpr int ad_displaydebug_randflags = 9854;
constexpr int ad_displaydebug_weaponupgrades = 9855;
constexpr int ad_generate_randomseed = 9856;
constexpr int ad_setup_randomseed = 9857;
constexpr int ad_fetch_randomnumber = 9858;
constexpr int ad_rnd_generateseeds = 9859;
constexpr int ad_monster_checkrandomizer = 9860;
constexpr int ad_health_checkrandomizer = 9861;
constexpr int ad_ammo_checkrandomizer = 9862;
constexpr int ad_armour_checkrandomizer = 9863;
constexpr int ad_artifact_checkrandomizer = 9864;
constexpr int ad_rnd_dogfamily = 9865;
constexpr int ad_rnd_fishfamily = 9866;
constexpr int ad_rnd_armyfamily = 9867;
constexpr int ad_rnd_zombiefamily = 9868;
constexpr int ad_rnd_knightfamily = 9869;
constexpr int ad_rnd_enforcerfamily = 9870;
constexpr int ad_rnd_wizardfamily = 9871;
constexpr int ad_rnd_tarbabyfamily = 9872;
constexpr int ad_rnd_ogrefamily = 9873;
constexpr int ad_rnd_hknightfamily = 9874;
constexpr int ad_rnd_demonfamily = 9875;
constexpr int ad_rnd_shalrathfamily = 9876;
constexpr int ad_rnd_shamblerfamily = 9877;
constexpr int ad_rnd_bboxspawns = 9878;
constexpr int ad_rnd_familyspawns = 9879;
constexpr int ad_monster_gibrandomizer = 9880;
constexpr int ad_ammo_touchrandomizer = 9881;
constexpr int ad_health_touchrandomizer = 9882;
constexpr int ad_armour_touchrandomizer = 9883;
constexpr int ad_artifact_touchrandomizer = 9884;
constexpr int ad_rnd_upgwpnmax_shadowaxe = 9885;
constexpr int ad_rnd_upgwpnmax_widowmaker = 9886;
constexpr int ad_rnd_upgwpnmax_plasmagun = 9887;
constexpr int ad_rnd_displaydebug = 9888;
constexpr int ad_rnd_fetchrange = 9889;
constexpr int ad_rnd_validaterange = 9890;
constexpr int ad_rnd_prevnumber = 9891;
constexpr int ad_rnd_resethealth = 9892;
constexpr int ad_rnd_resetspawnflags = 9893;
constexpr int ad_rnd_resetzombieflags = 9894;
constexpr int ad_rnd_addpoison = 9895;
constexpr int ad_rnd_CheckNoQuickLoad = 9896;
constexpr int ad_rnd_CheckSaveGameReboot = 9897;
constexpr int ad_simple_bitshift = 9898;
constexpr int ad_magicshift = 9899;
constexpr int ad_srandom = 9900;
constexpr int ad_rnd_ResetRandomSeed = 9901;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm ammo_qty_l_e_location_nl {67000}; // "Ammo        Qty L E Location\n"
constexpr game::StrImm ammo_seed {66968}; // ") Ammo Seed  ("
constexpr game::StrImm armor_seed {66970}; // ") Armor Seed ("
constexpr game::StrImm bf_nl {53897}; // "bf\n"
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm box_size {67070}; // "box size ("
constexpr game::StrImm chaos {67080}; // ".......... Chaos ("
constexpr game::StrImm chaos_mode {67076}; // ".......... Chaos Mode ("
constexpr game::StrImm chaos_mode_disabled_nl {67075}; // ".......... Chaos Mode Disabled!\n"
constexpr game::StrImm chaos_system_not_active_nl {66957}; // "Chaos System not active!\n"
constexpr game::StrImm checking_load_exceptions_nl {67074}; // ".......... Checking load exceptions!\n"
constexpr game::StrImm chlvl {66982}; // " +ChLvl"
constexpr game::StrImm current_settings_nl {66962}; // ") current settings --]\n"
constexpr game::StrImm death {66984}; // " +Death"
constexpr game::StrImm dot_dot_dot_dot_dot {66965}; // "....."
constexpr game::StrImm dot_dot_dot_dot_dot_dot {66976}; // "............"
constexpr game::StrImm dot_dot_dot_dot_dot_dot_2 {66977}; // "............."
constexpr game::StrImm dot_dot_dot_dot_dot_dot_3 {66979}; // "....................."
constexpr game::StrImm dot_dot_dot_dot_dot_dot_4 {66986}; // "........"
constexpr game::StrImm dot_dot_dot_space {67061}; // "... "
constexpr game::StrImm enabled {66987}; // "Enabled"
constexpr game::StrImm family_groups {66975}; // "Family Groups"
constexpr game::StrImm force_restart_command_nl {67079}; // ".......... Force Restart command!\n"
constexpr game::StrImm is_active_nl_nl {66960}; // ") is active!\n\n"
constexpr game::StrImm is_be_warned_nl {66959}; // ") is ......., be warned!\n"
constexpr game::StrImm item_armor1 {51088}; // "item_armor1"
constexpr game::StrImm item_armor2 {51089}; // "item_armor2"
constexpr game::StrImm item_armorinv {51090}; // "item_armorInv"
constexpr game::StrImm item_artifact_envirosuit {53999}; // "item_artifact_envirosuit"
constexpr game::StrImm item_artifact_invisibility {53998}; // "item_artifact_invisibility"
constexpr game::StrImm item_artifact_invulnerability {53997}; // "item_artifact_invulnerability"
constexpr game::StrImm item_artifact_super_damage {54001}; // "item_artifact_super_damage"
constexpr game::StrImm item_backpack_armour {67011}; // "item_backpack_armour"
constexpr game::StrImm item_cells {51087}; // "item_cells"
constexpr game::StrImm item_cells_2 {67002}; // "Item_cells   "
constexpr game::StrImm item_health {54263}; // "item_health"
constexpr game::StrImm item_plasma {51086}; // "item_plasma"
constexpr game::StrImm item_plasma_2 {67003}; // "Item_plasma  "
constexpr game::StrImm item_shells {51081}; // "item_shells"
constexpr game::StrImm item_shells_2 {67001}; // "Item_shells  "
constexpr game::StrImm large {67071}; // "LARGE)"
constexpr game::StrImm level_seed_not_changed_nl {67087}; // "............ Level Seed not changed!\n"
constexpr game::StrImm level_seed_not_changed_nl_2 {67088}; // "........... Level Seed not changed!\n"
constexpr game::StrImm level_seed_reset_nl {67085}; // "........... Level Seed reset!\n"
constexpr game::StrImm level_seed_reset_nl_2 {67086}; // "........... Level Seed reset!\n"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_army_grenade {57085}; // "monster_army_grenade"
constexpr game::StrImm monster_army_plasma {57090}; // "monster_army_plasma"
constexpr game::StrImm monster_army_rocket {57089}; // "monster_army_rocket"
constexpr game::StrImm monster_boglord {57109}; // "monster_boglord"
constexpr game::StrImm monster_boil {57110}; // "monster_boil"
constexpr game::StrImm monster_centurion {57098}; // "monster_centurion"
constexpr game::StrImm monster_dcrossbow {57078}; // "monster_dcrossbow"
constexpr game::StrImm monster_death_guard {57111}; // "monster_death_guard"
constexpr game::StrImm monster_death_lord {57112}; // "monster_death_lord"
constexpr game::StrImm monster_defender {57086}; // "monster_defender"
constexpr game::StrImm monster_deflector {57093}; // "monster_deflector"
constexpr game::StrImm monster_demon1 {53520}; // "monster_demon1"
constexpr game::StrImm monster_dfury {57100}; // "monster_dfury"
constexpr game::StrImm monster_dguard {57079}; // "monster_dguard"
constexpr game::StrImm monster_dknight {53864}; // "monster_dknight"
constexpr game::StrImm monster_dog {53519}; // "monster_dog"
constexpr game::StrImm monster_dprince {57102}; // "monster_dprince"
constexpr game::StrImm monster_drole {57104}; // "monster_drole"
constexpr game::StrImm monster_dsergeant {57101}; // "monster_dsergeant"
constexpr game::StrImm monster_eel {53522}; // "monster_eel"
constexpr game::StrImm monster_eliminator {57091}; // "monster_eliminator"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm monster_fish {53523}; // "monster_fish"
constexpr game::StrImm monster_fumigator {57115}; // "monster_fumigator"
constexpr game::StrImm monster_gargoyle {57096}; // "monster_gargoyle"
constexpr game::StrImm monster_gaunt {57097}; // "monster_gaunt"
constexpr game::StrImm monster_golem {53867}; // "monster_golem"
constexpr game::StrImm monster_health_itm {66988}; // "Monster Health Itm ("
constexpr game::StrImm monster_hell_knight {53638}; // "monster_hell_knight"
constexpr game::StrImm monster_hogre {57094}; // "monster_hogre"
constexpr game::StrImm monster_hogreham {57099}; // "monster_hogreham"
constexpr game::StrImm monster_hogremac {57095}; // "monster_hogremac"
constexpr game::StrImm monster_hp_reset {66985}; // "Monster HP Reset   ("
constexpr game::StrImm monster_jim {57088}; // "monster_jim"
constexpr game::StrImm monster_justice {57119}; // "monster_justice"
constexpr game::StrImm monster_knight {53524}; // "monster_knight"
constexpr game::StrImm monster_minotaur {57103}; // "monster_minotaur"
constexpr game::StrImm monster_mummy {53721}; // "monster_mummy"
constexpr game::StrImm monster_nour {57121}; // "monster_nour"
constexpr game::StrImm monster_ogre {53624}; // "monster_ogre"
constexpr game::StrImm monster_pyro {57092}; // "monster_pyro"
constexpr game::StrImm monster_scorpion {57083}; // "monster_scorpion"
constexpr game::StrImm monster_seed {66967}; // "Monster Seed ("
constexpr game::StrImm monster_sentinel {57126}; // "monster_sentinel"
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm monster_shambler {53630}; // "monster_shambler"
constexpr game::StrImm monster_skullwiz {53868}; // "monster_skullwiz"
constexpr game::StrImm monster_spawn_type {66974}; // "Monster Spawn type ("
constexpr game::StrImm monster_spider {57080}; // "monster_spider"
constexpr game::StrImm monster_tarbaby {53521}; // "monster_tarbaby"
constexpr game::StrImm monster_voreling {57081}; // "monster_voreling"
constexpr game::StrImm monster_wizard {53633}; // "monster_wizard"
constexpr game::StrImm monster_wraith {53869}; // "monster_wraith"
constexpr game::StrImm monster_zombie {53635}; // "monster_zombie"
constexpr game::StrImm monster_zombiek {57077}; // "monster_zombiek"
constexpr game::StrImm n {56270}; // "N"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm new_seed {67008}; // "........... New Seed ("
constexpr game::StrImm newlvl {66980}; // "+NewLvl"
constexpr game::StrImm nl {66963}; // "------------------------------------------\n"
constexpr game::StrImm nl_2 {62831}; // ")\n"
constexpr game::StrImm nl_3 {66997}; // "    -- / --\n"
constexpr game::StrImm nl_4 {53510}; // "\n"
constexpr game::StrImm nl_artifct_seed {66971}; // ")\nArtifct Seed ("
constexpr game::StrImm nl_health_seed {66969}; // ")\nHealth Seed  ("
constexpr game::StrImm nl_mode {66958}; // "\n..... mode ("
constexpr game::StrImm nl_mode_2 {66961}; // "\n[-- ..... Mode ("
constexpr game::StrImm nl_nl {66973}; // ")\n\n"
constexpr game::StrImm offset {67009}; // ") Offset ("
constexpr game::StrImm origin_seed {66964}; // "Origin Seed  ("
constexpr game::StrImm plasma_gun {66999}; // "Plasma Gun  "
constexpr game::StrImm poisonous_monsters {66990}; // "Poisonous Monsters ("
constexpr game::StrImm priv_keys {66972}; // ") Priv Keys ("
constexpr game::StrImm random_seed {66955}; // "Random Seed ("
constexpr game::StrImm random_seed_not_set {66954}; // "Random Seed ( Not Set )"
constexpr game::StrImm random_seed_reset {66978}; // "Random Seed Reset  ("
constexpr game::StrImm rp {66956}; // ")"
constexpr game::StrImm save {67077}; // ") Save ("
constexpr game::StrImm saved_seed {66966}; // ") Saved Seed ("
constexpr game::StrImm scratch2 {51104}; // "scratch2"
constexpr game::StrImm scratch3 {51105}; // "scratch3"
constexpr game::StrImm seed {67081}; // ".......... Seed ("
constexpr game::StrImm shadow_axe {66993}; // "Shadow Axe  "
constexpr game::StrImm skill_4_quickload {66989}; // "Skill 4 Quickload  ("
constexpr game::StrImm small_ {67072}; // "SMALL)"
constexpr game::StrImm space {53739}; // " "
constexpr game::StrImm space_dash {67068}; // " -"
constexpr game::StrImm space_dot_dot_dot_dot_dot {66981}; // " ......"
constexpr game::StrImm space_dot_dot_dot_dot_dot_2 {66983}; // " ......"
constexpr game::StrImm space_dot_dot_dot_space {67069}; // " ... "
constexpr game::StrImm space_dot_dot_space {67064}; // " .. "
constexpr game::StrImm space_dot_dot_space_2 {67066}; // " .. "
constexpr game::StrImm space_dot_dot_space_3 {67067}; // " .. "
constexpr game::StrImm space_dot_space {67062}; // " . "
constexpr game::StrImm space_dot_space_2 {67063}; // " . "
constexpr game::StrImm space_slash_space {66996}; // " / "
constexpr game::StrImm space_space_space_space {66995}; // "    "
constexpr game::StrImm system_disabled_missing_spawn_type_nl {67010}; // "........... System disabled, missing spawn type!\n"
constexpr game::StrImm used_red_armour {67054}; // "used red armour"
constexpr game::StrImm weapon_inv_found_qty_map_qty {66992}; // "Weapon     Inv  Found Qty   Map Qty\n"
constexpr game::StrImm weapon_upgrades_nl {66991}; // ") weapon upgrades --]\n"
constexpr game::StrImm widowmaker {66998}; // "Widowmaker  "
constexpr game::StrImm wrong_nl {67078}; // ") Wrong!\n"
constexpr game::StrImm y {66994}; // "Y"
constexpr game::StrImm you_also_found_aegis_of_chthon {67058}; // "You also found Aegis of Chthon!\n"
constexpr game::StrImm you_also_found_the_blast_belt {67056}; // "You also found the Blast Belt!\n"
constexpr game::StrImm you_also_found_the_environment_suit {67053}; // "You also found the Environment Suit!\n"
constexpr game::StrImm you_also_found_the_jump_boots {67060}; // "You also found the Jump Boots!\n"
constexpr game::StrImm you_found_a_plasma_fragment_nl {67049}; // "You found a Plasma Fragment\n"
constexpr game::StrImm you_found_a_shotgun_fragment_nl {67047}; // "You found a Shotgun Fragment\n"
constexpr game::StrImm you_found_an_axe_fragment_nl {67045}; // "You found an Axe Fragment\n"
constexpr game::StrImm you_got_a_mouldy_megahealth_nl {67051}; // "You got a mouldy MegaHealth!\n"
constexpr game::StrImm you_got_the_aegis_of_chthon {67057}; // "You got the Aegis of Chthon\n"
constexpr game::StrImm you_got_the_blast_belt_nl {67055}; // "You got the Blast Belt\n"
constexpr game::StrImm you_got_the_environment_suit_nl {67052}; // "You got the Environment Suit\n"
constexpr game::StrImm you_got_the_jump_boots_nl {67059}; // "You got the Jump Boots\n"
constexpr game::StrImm you_got_the_plasma_gun_nl {67050}; // "You got the Plasma Gun!!!\n"
constexpr game::StrImm you_got_the_shadow_axe_nl {67046}; // "You got the Shadow Axe!!!\n"
constexpr game::StrImm you_got_the_widowmaker_shotgun_nl {67048}; // "You got the Widowmaker Shotgun!!!\n"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// ad/ad_chaosmode.qc:13
void ArraySet_ad_randomseed (float indexs___, float value___)
{
	QCPP_ENTERF (24958);
	// float  ad_randomseed[6]; // Random seed for monster, items etc
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 6.0f))
		{
			if (indexs___ < 4.0f)
			{
				if (indexs___ < 1.0f)
				{
					G->ad_randomseed[0] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 2.0f)
				{
					G->ad_randomseed[1] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 3.0f)
				{
					G->ad_randomseed[2] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 4.0f)
			{
				G->ad_randomseed[3] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 5.0f)
			{
				G->ad_randomseed[4] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 6.0f)
			{
				G->ad_randomseed[5] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// ad/ad_chaosmode.qc:13
void ArrayGet_ad_randomseed (float __indexg)
{
	QCPP_ENTERF (24959);
	// float  ad_randomseed[6]; // Random seed for monster, items etc
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 4.0f)
		{
			if (__indexg < 1.0f)
			{
				QCPP_RETURNG (g::ad_randomseed);
				return;
			}
			if (__indexg < 2.0f)
			{
				QCPP_RETURNG (g::ad_randomseed + 1);
				return;
			}
			if (__indexg < 3.0f)
			{
				QCPP_RETURNG (g::ad_randomseed + 2);
				return;
			}
		}
		if (__indexg < 4.0f)
		{
			QCPP_RETURNG (g::ad_randomseed + 3);
			return;
		}
		if (__indexg < 5.0f)
		{
			QCPP_RETURNG (g::ad_randomseed + 4);
			return;
		}
		if (__indexg < 6.0f)
		{
			QCPP_RETURNG (g::ad_randomseed + 5);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 6.0f));
	QCPP_RETURNG (g::ad_randomseed + 5);
	return;
}

// ad/ad_chaosmode.qc:15
void ArrayGet_ad_randomprev (float __indexg)
{
	QCPP_ENTERF (24960);
	// float  ad_randomprev[16]; // Previous random selection
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 9.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::ad_randomprev);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::ad_randomprev + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::ad_randomprev + 2);
					return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::ad_randomprev + 3);
					return;
				}
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 7);
				return;
			}
		}
		if (__indexg < 13.0f)
		{
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::ad_randomprev + 11);
				return;
			}
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::ad_randomprev + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::ad_randomprev + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::ad_randomprev + 14);
			return;
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG (g::ad_randomprev + 15);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 16.0f));
	QCPP_RETURNG (g::ad_randomprev + 15);
	return;
}

// ad/ad_chaosmode.qc:15
void ArraySet_ad_randomprev (float indexs___, float value___)
{
	QCPP_ENTERF (24961);
	// float  ad_randomprev[16]; // Previous random selection
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 16.0f))
		{
			if (indexs___ < 9.0f)
			{
				if (indexs___ < 5.0f)
				{
					if (indexs___ < 1.0f)
					{
						G->ad_randomprev[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->ad_randomprev[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->ad_randomprev[2] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 4.0f)
					{
						G->ad_randomprev[3] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 5.0f)
				{
					G->ad_randomprev[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->ad_randomprev[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->ad_randomprev[6] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 8.0f)
				{
					G->ad_randomprev[7] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 9.0f)
				{
					G->ad_randomprev[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->ad_randomprev[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->ad_randomprev[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->ad_randomprev[11] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 13.0f)
			{
				G->ad_randomprev[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->ad_randomprev[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->ad_randomprev[14] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 16.0f)
			{
				G->ad_randomprev[15] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// ad/ad_chaosmode.qc:222
void ad_rnd_cachesounds ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_cachesounds);
	// if (ad_randomcache) return;
	if (G->ad_randomcache != 0.0f)
	{
		return;
	}
	// ad_randomcache = ad_TRUE;
	G->ad_randomcache = G->TRUE_;
	// precache_sound(ad_RND_SURPRISEPOS);
	bi::precache_sound (Str (G->ad_RND_SURPRISEPOS));
	// precache_sound(ad_RND_SURPRISENEG);
	bi::precache_sound (Str (G->ad_RND_SURPRISENEG));
	// };
}

// ad/ad_chaosmode.qc:230
void ad_rnd_playsurprise (Ent ad_targ, Str ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_playsurprise);
	// if (ad_randomcache <= 0) return;
	if (G->ad_randomcache <= 0.0f)
	{
		return;
	}
	// sound(ad_targ, ad_CHAN_AUTO, ad_soundtype, 1, ad_ATTN_NORM);
	qc::sound (ad_targ, G->cVR_OffHand, ad_soundtype, 1.0f, G->TRUE_);
	// };
}

// ad/ad_chaosmode.qc:236
float ad_rnd_checkseedrange (float ad_rseed)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_checkseedrange);
	float ad_ret_val;
	// if (ad_rseed <= 0) ad_ret_val = 1;
	if (ad_rseed <= 0.0f)
	{
		ad_ret_val = 1.0f;
		// else if (ad_rseed > ad_RND_RANGEMAX)
	}
	else if (ad_rseed > G->ad_RND_RANGEMAX)
	{
		// ad_ret_val = ad_rseed - ad_RND_RANGEMAX;
		ad_ret_val = ad_rseed - G->ad_RND_RANGEMAX;
		// else ad_ret_val = ad_rseed;
	}
	else
	{
		ad_ret_val = ad_rseed;
		// return floor(ad_ret_val);
	}
	return qbi::floor (ad_ret_val);
}

// ad/ad_chaosmode.qc:253
void ad_set_randflags (float ad_newval)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_set_randflags);
	// cvar_set("scratch3", ftos(ad_newval));
	bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (ad_newval).bits ())));
	// };
}

// ad/ad_chaosmode.qc:261
void ad_disable_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_disable_randflags);
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	// ad_randomflags = ad_randomflags - (ad_randomflags & ad_RND_DISABLE);
	G->ad_randomflags = G->ad_randomflags - (float)((int)G->ad_randomflags & (int)G->VR_GRAB_AMMO_POUCH_);
	// cvar_set("scratch3", ftos(ad_randomflags));
	bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
	// };
}

// ad/ad_chaosmode.qc:272
float ad_check_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_randflags);
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) return ad_TRUE;
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else if (ad_randomflags & ad_RND_BBOXSPAWN) return ad_TRUE;
	if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:279
float ad_check_customflags (float ad_customflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_check_customflags);
	// if (ad_customflags & ad_RND_FAMILYSPAWN) return ad_TRUE;
	if ((float)((int)ad_customflags & (int)G->TRUE_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else if (ad_customflags & ad_RND_BBOXSPAWN) return ad_TRUE;
	if ((float)((int)ad_customflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:289
float ad_clean_randflags (float ad_cleanflags)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_clean_randflags);
	float ad_ret_val;
	// ad_ret_val = ad_cleanflags;
	ad_ret_val = ad_cleanflags;
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVERESET);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVECHLVL);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_ACTIVEDEATH);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->QVR_VRBITS0_MAINHAND_BUSY_);
	// ad_ret_val = ad_ret_val - (ad_ret_val & ad_RND_SYNCRESTART);
	ad_ret_val = ad_ret_val - (float)((int)ad_ret_val & (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:304
float ad_read_randflags ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_read_randflags);
	float ad_ret_val;
	// ad_ret_val = ad_clean_randflags(cvar("scratch3"));
	ad_ret_val = qc::ad_clean_randflags (bi::cvar (qstr::scratch3));
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:314
void ad_displaycenter_randomseed (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaycenter_randomseed);
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_TRUE) {
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		// if (ad_randomorg <= 0) ad_centerprint(self, "Random Seed ( Not Set )");
		if (G->ad_randomorg <= 0.0f)
		{
			qc::ad_centerprint (self, qstr::random_seed_not_set);
			// else ad_centerprint3(self, "Random Seed (", ftos(ad_randomorg), ")");
			return;
		}
		bi::ftos (G->ad_randomorg);
		qc::ad_centerprint3 (self, qstr::random_seed, Str (QI (F (OFS_RETURN))), qstr::rp);
		// };
		return;
	}
	// else ad_centerprint(self, "Chaos System not active!\n");
	qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
	// };
}

// ad/ad_chaosmode.qc:325
void ad_warning_chaosmode (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_warning_chaosmode);
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_TRUE) {
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->TRUE_)
	{
		// sprint(self, "\n\bChaos\b mode ("); sprint(self, ftos(ad_randomflags));
		qc::sprint (self, qstr::nl_mode);
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
		// sprint(self, ") is \benabled\b, be warned!\n");
		qc::sprint (self, qstr::is_be_warned_nl);
		// sprint(self, "Random Seed ("); sprint(self, ftos(ad_randomorg));
		qc::sprint (self, qstr::random_seed);
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
		// sprint(self, ") is active!\n\n");
		qc::sprint (self, qstr::is_active_nl_nl);
	}
	// };
}

// ad/ad_chaosmode.qc:341
void ad_displaydebug_randflags (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_randflags);
	float t0;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) {
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_centerprint(self, "Chaos System not active!\n");
		qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
		// return;
		return;
	}
	// sprint(self, "\n[-- \bChaos\b Mode (");
	qc::sprint (self, qstr::nl_mode_2);
	// sprint(self, ftos(ad_randomflags));
	qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
	// sprint(self, ") current settings --]\n");
	qc::sprint (self, qstr::current_settings_nl);
	// sprint(self,   "------------------------------------------\n");
	qc::sprint (self, qstr::nl);
	// sprint(self, "Origin Seed  (");
	qc::sprint (self, qstr::origin_seed);
	// if (ad_randomorg <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomorg <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomorg));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
		// sprint(self, ") Saved Seed (");
	}
	qc::sprint (self, qstr::saved_seed);
	// if (cvar("scratch2") <= 0) sprint(self, "\bEmpty\b");
	t0 = bi::cvar (qstr::scratch2) <= 0.0f;
	if (QI (t0))
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(cvar("scratch2")));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (bi::cvar (qstr::scratch2)).bits ())));
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Monster Seed (");
	qc::sprint (self, qstr::monster_seed);
	// if (ad_randomseed[ad_RND_SEEDMONSTER] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[0] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDMONSTER]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[0]).bits ())));
		// sprint(self, ") Ammo Seed  (");
	}
	qc::sprint (self, qstr::ammo_seed);
	// if (ad_randomseed[ad_RND_SEEDAMMO] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[1] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDAMMO]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[1]).bits ())));
		// sprint(self, ")\nHealth Seed  (");
	}
	qc::sprint (self, qstr::nl_health_seed);
	// if (ad_randomseed[ad_RND_SEEDHEALTH] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[2] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDHEALTH]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[2]).bits ())));
		// sprint(self, ") Armor Seed (");
	}
	qc::sprint (self, qstr::armor_seed);
	// if (ad_randomseed[ad_RND_SEEDARMOUR] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[3] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARMOUR]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[3]).bits ())));
		// sprint(self, ")\nArtifct Seed (");
	}
	qc::sprint (self, qstr::nl_artifct_seed);
	// if (ad_randomseed[ad_RND_SEEDARTIFACT] <= 0) sprint(self, "\bEmpty\b");
	if (G->ad_randomseed[4] <= 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot);
		// else sprint(self, ftos(ad_randomseed[ad_RND_SEEDARTIFACT]));
	}
	else
	{
		qc::sprint (self, Str (QI (bi::ftos (G->ad_randomseed[4]).bits ())));
		// sprint(self, ") Priv Keys (");
	}
	qc::sprint (self, qstr::priv_keys);
	// sprint(self, ftos(ad_magicseed_x)); sprint(self, " ");
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_x).bits ())));
	qc::sprint (self, qstr::space);
	// sprint(self, ftos(ad_magicseed_y)); sprint(self, " ");
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_y).bits ())));
	qc::sprint (self, qstr::space);
	// sprint(self, ftos(ad_magicseed_z));
	qc::sprint (self, Str (QI (bi::ftos (G->ad_magicseed_z).bits ())));
	// sprint(self, ")\n\n");
	qc::sprint (self, qstr::nl_nl);
	// sprint(self, "Monster Spawn type (");
	qc::sprint (self, qstr::monster_spawn_type);
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) sprint(self, "Family Groups");
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		qc::sprint (self, qstr::family_groups);
		// else if (ad_randomflags & ad_RND_BBOXSPAWN) sprint(self, "\bBounding Box\b");
	}
	else if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot);
		// else sprint(self, "\bNothing Set!!\b");
	}
	else
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_2);
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Random Seed Reset  (");
	qc::sprint (self, qstr::random_seed_reset);
	// if (ad_randomflags & ad_RND_NORESETNEWLVL) sprint(self, "\b-NewLvl -ChLvl -Death\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_3);
		// else {
		// sprint(self, "+NewLvl");
	}
	else
	{
		qc::sprint (self, qstr::newlvl);
		// if (ad_randomflags & ad_RND_NORESETCHLVL) sprint(self, " \b-ChLvl\b");
		if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			qc::sprint (self, qstr::space_dot_dot_dot_dot_dot);
			// else sprint(self, " +ChLvl");
		}
		else
		{
			qc::sprint (self, qstr::chlvl);
			// if (ad_randomflags & ad_RND_NORESETDEATH) sprint(self, " \b-Death\b");
		}
		if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
		{
			qc::sprint (self, qstr::space_dot_dot_dot_dot_dot_2);
			// else sprint(self, " +Death");
		}
		else
		{
			qc::sprint (self, qstr::death);
			// sprint(self, ")\n");
		}
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Monster HP Reset   (");
	qc::sprint (self, qstr::monster_hp_reset);
	// if (ad_randomflags & ad_RND_NORESETHP) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint (self, qstr::enabled);
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Monster Health Itm (");
	qc::sprint (self, qstr::monster_health_itm);
	// if (ad_randomflags & ad_RND_NOHEALTHPACK) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->FL_MONSTER_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint (self, qstr::enabled);
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Skill 4 Quickload  (");
	qc::sprint (self, qstr::skill_4_quickload);
	// if (ad_randomflags & ad_RND_NOQUICKLOAD) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->VR_HANDGUARD_MAIN_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint (self, qstr::enabled);
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self, "Poisonous Monsters (");
	qc::sprint (self, qstr::poisonous_monsters);
	// if (ad_randomflags & ad_RND_NOPOISON) sprint(self, "\bDisabled\b");
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::sprint (self, qstr::dot_dot_dot_dot_dot_dot_4);
		// else sprint(self, "Enabled");
	}
	else
	{
		qc::sprint (self, qstr::enabled);
		// sprint(self, ")\n");
	}
	qc::sprint (self, qstr::nl_2);
	// sprint(self,   "------------------------------------------\n");
	qc::sprint (self, qstr::nl);
	// };
}

// ad/ad_chaosmode.qc:423
void ad_displaydebug_weaponupgrades (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_displaydebug_weaponupgrades);
	float ad_wpnupg, ad_shellfound, ad_shellmax, ad_cellfound, ad_cellmax;
	int ad_entlist;
	// if (!(self.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)self->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) {
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		// ad_centerprint(self, "Chaos System not active!\n");
		qc::ad_centerprint (self, qstr::chaos_system_not_active_nl);
		// return;
		return;
	}
	// ad_shellfound = ad_shellmax = 0;
	ad_shellmax = 0.0f;
	ad_shellfound = 0.0f;
	// ad_entlist = find(world, classname, "item_shells");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_shells).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_shellmax = ad_shellmax + 1;
			ad_shellmax = ad_shellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_shellfound = ad_shellfound + 1;
				ad_shellfound = ad_shellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_shells");
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_shells).ofs ();
	}
	// }
	// ad_cellfound = ad_cellmax = 0;
	ad_cellmax = 0.0f;
	ad_cellfound = 0.0f;
	// ad_entlist = find(world, classname, "item_cells");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_cells).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cellmax = ad_cellmax + 1;
			ad_cellmax = ad_cellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_cellfound = ad_cellfound + 1;
				ad_cellfound = ad_cellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_cells");
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	// }
	// ad_entlist = find(world, classname, "item_plasma");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_plasma).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// if (ad_entlist.spawnflags & ad_A_LARGE) {
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			// ad_cellmax = ad_cellmax + 1;
			ad_cellmax = ad_cellmax + 1.0f;
			// if (ad_entlist.ad_estate == ad_ESTATE_OFF)
			if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
			{
				// ad_cellfound = ad_cellfound + 1;
				ad_cellfound = ad_cellfound + 1.0f;
			}
			// ad_entlist = find(ad_entlist, classname, "item_cells");
		}
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	// }
	// sprint(self, "\n[-- \bChaos\b Mode (");
	qc::sprint (self, qstr::nl_mode_2);
	// sprint(self, ftos(ad_randomflags));
	qc::sprint (self, Str (QI (bi::ftos (G->ad_randomflags).bits ())));
	// sprint(self, ") weapon upgrades --]\n");
	qc::sprint (self, qstr::weapon_upgrades_nl);
	// sprint(self, "------------------------------------------\n");
	qc::sprint (self, qstr::nl);
	// sprint(self, "Weapon     Inv  Found Qty   Map Qty\n");
	qc::sprint (self, qstr::weapon_inv_found_qty_map_qty);
	// sprint(self, "Shadow Axe  ");
	qc::sprint (self, qstr::shadow_axe);
	// if (self.ad_moditems & ad_IT_UPGRADE_AXE) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		qc::sprint (self, qstr::y);
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint (self, qstr::n);
		// sprint(self, "    ");
	}
	qc::sprint (self, qstr::space_space_space_space);
	// ad_lftos(self,self.ad_randomgibs,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, self->ad_randomgibs, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint (self, qstr::space_slash_space);
	// ad_wpnupg = ad_rnd_upgwpnmax_shadowaxe();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe ();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    -- / --\n");
	qc::sprint (self, qstr::nl_3);
	// sprint(self, "Widowmaker  ");
	qc::sprint (self, qstr::widowmaker);
	// if (self.ad_moditems & ad_IT_UPGRADE_SSG) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::sprint (self, qstr::y);
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint (self, qstr::n);
		// sprint(self, "    ");
	}
	qc::sprint (self, qstr::space_space_space_space);
	// ad_lftos(self,self.ad_randomshells,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, self->ad_randomshells, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint (self, qstr::space_slash_space);
	// ad_wpnupg = ad_rnd_upgwpnmax_widowmaker();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker ();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    ");
	qc::sprint (self, qstr::space_space_space_space);
	// ad_lftos(self,ad_shellfound,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_shellfound, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint (self, qstr::space_slash_space);
	// ad_lftos(self,ad_shellmax,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_shellmax, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "\n");
	qc::sprint (self, qstr::nl_4);
	// sprint(self, "Plasma Gun  ");
	qc::sprint (self, qstr::plasma_gun);
	// if (self.ad_moditems & ad_IT_UPGRADE_LG) sprint(self, "Y");
	if ((float)((int)self->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		qc::sprint (self, qstr::y);
		// else sprint(self,"N");
	}
	else
	{
		qc::sprint (self, qstr::n);
		// sprint(self, "    ");
	}
	qc::sprint (self, qstr::space_space_space_space);
	// ad_lftos(self,self.ad_randomcells,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, self->ad_randomcells, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint (self, qstr::space_slash_space);
	// ad_wpnupg = ad_rnd_upgwpnmax_plasmagun();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun ();
	// ad_lftos(self,ad_wpnupg,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_wpnupg, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "    ");
	qc::sprint (self, qstr::space_space_space_space);
	// ad_lftos(self,ad_cellfound,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_cellfound, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, " / ");
	qc::sprint (self, qstr::space_slash_space);
	// ad_lftos(self,ad_cellmax,2,0,ad_BUFFER_SPRINT);
	qc::ad_lftos (self, ad_cellmax, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
	// sprint(self, "\n");
	qc::sprint (self, qstr::nl_4);
	// sprint(self, "------------------------------------------\n");
	qc::sprint (self, qstr::nl);
	// sprint(self, "Ammo        Qty L E Location\n");
	qc::sprint (self, qstr::ammo_qty_l_e_location_nl);
	// ad_entlist = find(world, classname, "item_shells");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_shells).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// sprint(self, "Item_shells  ");
		qc::sprint (self, qstr::item_shells_2);
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint (self, qstr::space);
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// sprint(self,vtos(ad_entlist.origin));
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		// sprint(self,"\n");
		qc::sprint (self, qstr::nl_4);
		// ad_entlist = find(ad_entlist, classname, "item_shells");
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_shells).ofs ();
	}
	// }
	// ad_entlist = find(world, classname, "item_cells");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_cells).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// sprint(self, "Item_cells   ");
		qc::sprint (self, qstr::item_cells_2);
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint (self, qstr::space);
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// sprint(self,vtos(ad_entlist.origin));
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		// sprint(self,"\n");
		qc::sprint (self, qstr::nl_4);
		// ad_entlist = find(ad_entlist, classname, "item_cells");
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_cells).ofs ();
	}
	// }
	// ad_entlist = find(world, classname, "item_plasma");
	ad_entlist = bi::find (G->world, fld::classname, qstr::item_plasma).ofs ();
	// while(ad_entlist) {
	for (;;)
	{
		frame.loop ();
		if (!ad_entlist)
			break;
		// sprint(self, "Item_plasma  ");
		qc::sprint (self, qstr::item_plasma_2);
		// ad_lftos(self,ad_entlist.aflag,2,0,ad_BUFFER_SPRINT);
		qc::ad_lftos (self, E (ad_entlist)->aflag, 2.0f, 0.0f, G->VR_ATT_DAGGER_);
		// sprint(self, " ");
		qc::sprint (self, qstr::space);
		// if (ad_entlist.spawnflags & ad_A_LARGE) sprint(self,"Y");
		if ((float)((int)E (ad_entlist)->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// if (ad_entlist.ad_estate == ad_ESTATE_OFF) sprint(self,"Y");
		if (E (ad_entlist)->ad_estate == G->VR_ATT_DAGGER_)
		{
			qc::sprint (self, qstr::y);
			// else sprint(self,"N");
		}
		else
		{
			qc::sprint (self, qstr::n);
			// sprint(self, " ");
		}
		qc::sprint (self, qstr::space);
		// sprint(self,vtos(ad_entlist.origin));
		qc::sprint (self, Str (QI (bi::vtos (E (ad_entlist)->origin).bits ())));
		// sprint(self,"\n");
		qc::sprint (self, qstr::nl_4);
		// ad_entlist = find(ad_entlist, classname, "item_plasma");
		ad_entlist = bi::find (Ent (ad_entlist), fld::classname, qstr::item_plasma).ofs ();
	}
	// }
	// };
}

// ad/ad_chaosmode.qc:587
float ad_generate_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_generate_randomseed);
	float ad_rndcount, ad_rndloop, ad_flip_val, ad_ret_val, t0;
	// ad_rndcount = floor(1+ (random() * 3));
	t0 = qbi::random () * 3.0f;
	ad_rndcount = qbi::floor (1.0f + t0);
	// for (ad_rndloop=ad_rndcount, ad_ret_val=0;ad_rndloop > 0;ad_rndloop--) {
	ad_rndloop = ad_rndcount;
	ad_ret_val = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(ad_rndloop > 0.0f))
			break;
		// ad_ret_val = floor(ad_ret_val + (random() * (ad_RND_RANGEMAX/ad_rndcount)));
		F (OFS_RETURN) = qbi::random ();
		ad_ret_val = qbi::floor (ad_ret_val + (F (OFS_RETURN) * (G->ad_RND_RANGEMAX / ad_rndcount)));
		// }
		ad_rndloop = ad_rndloop + -1.0f;
	}
	// if (random() < 0.5 ) {
	t0 = qbi::random () < 0.5f;
	if (QI (t0))
	{
		// ad_flip_val = ad_RND_RANGEMAX/2;
		ad_flip_val = 4194303.5f;
		// if (ad_ret_val < ad_flip_val) ad_ret_val = ad_ret_val + ad_flip_val;
		if (ad_ret_val < ad_flip_val)
		{
			ad_ret_val = ad_ret_val + ad_flip_val;
		}
		// ad_ret_val = ad_ret_val - ad_flip_val;
		ad_ret_val = ad_ret_val - ad_flip_val;
	}
	// ad_ret_val = ad_rnd_checkseedrange(ad_ret_val);
	ad_ret_val = qc::ad_rnd_checkseedrange (ad_ret_val);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:610
void ad_setup_randomseed ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_setup_randomseed);
	float ad_i, ad_rndoffset;
	// ad_rnd_cachesounds();
	qc::ad_rnd_cachesounds ();
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	// if (ad_randomorg <= 0) {
	if (G->ad_randomorg <= 0.0f)
	{
		// ad_randomorg = cvar("scratch2");
		G->ad_randomorg = bi::cvar (qstr::scratch2);
		// if (ad_randomorg <= 0) ad_randomorg = ad_generate_randomseed();
		if (G->ad_randomorg <= 0.0f)
		{
			G->ad_randomorg = qc::ad_generate_randomseed ();
		}
		// cvar_set("scratch2", ftos(ad_randomorg));
		bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_randomorg).bits ())));
		// ad_randomseed[ad_RND_SEEDMONSTER] = ad_rnd_checkseedrange(ad_randomorg);
		G->ad_randomseed[0] = qc::ad_rnd_checkseedrange (G->ad_randomorg);
		// for(ad_i=0;ad_i<ad_RND_SEEDMAX;ad_i++) {
		ad_i = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(ad_i < G->AID_LAVA_NAILS_))
				break;
			// ad_rndoffset = (ad_RND_RANGEMAX/16)*(ad_i+1);
			ad_rndoffset = 524287.938f * (ad_i + 1.0f);
			// if (ad_randomorg > ad_RND_RANGEMAX/2)
			if (G->ad_randomorg > 4194303.5f)
			{
				// ad_randomseed[ad_i] = ad_randomorg - ad_rndoffset;
				qc::ArraySet_ad_randomseed (ad_i, G->ad_randomorg - ad_rndoffset);
				// else ad_randomseed[ad_i] = ad_randomorg + ad_rndoffset;
			}
			else
			{
				qc::ArraySet_ad_randomseed (ad_i, G->ad_randomorg + ad_rndoffset);
				// ad_randomseed[ad_i] = ad_rnd_checkseedrange(ad_randomseed[ad_i]);
			}
			F (OFS_RETURN) = qc::ad_rnd_checkseedrange ((qc::ArrayGet_ad_randomseed (ad_i), F (OFS_RETURN)));
			qc::ArraySet_ad_randomseed (ad_i, F (OFS_RETURN));
			// }
			ad_i = ad_i + 1.0f;
		}
		// dprint("\b[RND_SETUP]\b New Seed ("); dprint(ftos(ad_randomorg));
		// dprint(") Offset ("); dprint(ftos(ad_RND_OFFSET)); dprint(")\n");
		game::dprint (qstr::new_seed, G->ad_randomorg, qstr::offset, G->ad_RND_OFFSET, qstr::nl_2);
	}
	// if (ad_savegamechaos == 0) {
	if (G->ad_savegamechaos == 0.0f)
	{
		// ad_savegamechaos = ad_randomflags;
		G->ad_savegamechaos = G->ad_randomflags;
		// ad_savegameseed = ad_randomorg;
		G->ad_savegameseed = G->ad_randomorg;
	}
	// };
}

// ad/ad_chaosmode.qc:668
float ad_fetch_randomnumber (float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_fetch_randomnumber);
	float ad_ret_val;
	// ad_ret_val = ad_srandom(ad_randomseed[ad_seedno]);
	ad_ret_val = qc::ad_srandom ((qc::ArrayGet_ad_randomseed (ad_seedno), F (OFS_RETURN)));
	// ad_randomseed[ad_seedno] = ad_randomseed[ad_seedno] + ad_RND_OFFSET;
	qc::ArrayGet_ad_randomseed (ad_seedno);
	qc::ArraySet_ad_randomseed (ad_seedno, F (OFS_RETURN) + G->ad_RND_OFFSET);
	// ad_randomseed[ad_seedno] = ad_rnd_checkseedrange(ad_randomseed[ad_seedno]);
	F (OFS_RETURN) = qc::ad_rnd_checkseedrange ((qc::ArrayGet_ad_randomseed (ad_seedno), F (OFS_RETURN)));
	qc::ArraySet_ad_randomseed (ad_seedno, F (OFS_RETURN));
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:682
void ad_rnd_generateseeds (Ent self, float ad_seedno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_generateseeds);
	// self.ad_randomclass = self.classname;
	self.set (&qfields::ad_randomclass, self->classname);
	// self.ad_randomized = ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randomized, qc::ad_fetch_randomnumber (ad_seedno));
	// self.ad_randomupg = ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randomupg, qc::ad_fetch_randomnumber (ad_seedno));
	// self.ad_randompoison = ad_fetch_randomnumber(ad_seedno);
	self.set (&qfields::ad_randompoison, qc::ad_fetch_randomnumber (ad_seedno));
	// };
}

// ad/ad_chaosmode.qc:697
float ad_monster_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_checkrandomizer);
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed ();
	// if (ad_randomflags & ad_RND_FAMILYSPAWN) ad_rnd_familyspawns();
	if ((float)((int)G->ad_randomflags & (int)G->TRUE_) != 0.0f)
	{
		qc::ad_rnd_familyspawns (game::self ());
		// else if (ad_randomflags & ad_RND_BBOXSPAWN) ad_rnd_bboxspawns();
	}
	else if ((float)((int)G->ad_randomflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		qc::ad_rnd_bboxspawns (game::self ());
		// else {
		// ad_disable_randflags();
	}
	else
	{
		qc::ad_disable_randflags ();
		// dprint("\b[RND_SETUP]\b System disabled, missing spawn type!\n");
		bi::dprint (qstr::system_disabled_missing_spawn_type_nl);
		// return ad_FALSE;
		return 0.0f;
		// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	}
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD (E (G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:735
float ad_health_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_checkrandomizer);
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed ();
	// if (self.spawnflags & ad_H_ROTTEN) {
	if ((float)((int)E (G->self)->spawnflags & (int)G->TRUE_) != 0.0f)
	{
		// if (ad_randomflags & ad_RND_NOHEALTHPACK) return ad_FALSE;
		if ((float)((int)G->ad_randomflags & (int)G->FL_MONSTER_) != 0.0f)
		{
			return 0.0f;
		}
		// ad_rnd_generateseeds(ad_RND_SEEDHEALTH);
		qc::ad_rnd_generateseeds (game::self (), G->VR_ATT_DAGGER_);
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E (G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.spawnflags = 1; // Ambush
			game::self ().set (&qfields::spawnflags, 1.0f);
			// self.origin = self.origin + '0 0 32';
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 32.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '16 16 0';
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (16.0f, 16.0f, 0.0f));
			}
			// self.healamount = ad_HEAL_ROT;
			game::self ().set (&qfields::healamount, G->VR_GRAB_AMMO_POUCH_);
			// self.angles_y = floor(rint(random()*359));
			F (OFS_RETURN) = qbi::floor (qbi::rint (qbi::random () * 359.0f));
			QSETF (G->self, fld::angles_y, 449496, F (OFS_RETURN));
			// if (self.ad_randomupg > ad_RND_LOW) {
			if (E (G->self)->ad_randomupg > G->IID_MULTI_ROCKET_)
			{
				// self.classname = "monster_tarbaby";
				game::self ().set (&qfields::classname, qstr::monster_tarbaby);
				// self.ad_th_randfunc = ad_monster_tarbaby;
				game::self ().set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
				// if (self.ad_randomupg < ad_RND_LOW)
				if (E (G->self)->ad_randomupg < G->IID_MULTI_ROCKET_)
				{
					// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
					game::self ().set (&qfields::spawnflags,
					                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				}
				// ad_rnd_addpoison(ad_FALSE);
				qc::ad_rnd_addpoison (game::self (), G->cVR_OffHand);
				// if (self.ad_poisonous) self.ad_exactskin = floor(2+(random()*4));
				if (E (G->self)->ad_poisonous != 0.0f)
				{
					t0 = qbi::random () * 4.0f;
					game::self ().set (&qfields::ad_exactskin, qbi::floor (2.0f + t0));
				}
				// else {
				// self.classname = "monster_boil";
			}
			else
			{
				game::self ().set (&qfields::classname, qstr::monster_boil);
				// self.ad_th_randfunc = ad_monster_boil;
				game::self ().set (&qfields::ad_th_randfunc, G->ad_monster_boil);
				// ad_rnd_displaydebug();
			}
		}
		qc::ad_rnd_displaydebug (game::self ());
		// else if (self.spawnflags & ad_H_MEGA) {
	}
	else if ((float)((int)E (G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// precache_sound ((self.noise1 = ad_SOUND_ARTSUIT1));
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTSUIT1));
		bi::precache_sound (Str (G->ad_SOUND_ARTSUIT1));
		// precache_sound ((self.noise2 = ad_SOUND_ARTSUIT2));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTSUIT2));
		bi::precache_sound (Str (G->ad_SOUND_ARTSUIT2));
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD (E (G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:808
float ad_ammo_checkrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_checkrandomizer);
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (self->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// if (ad_randomammo >= ad_RND_MAXAMMOUP) return ad_FALSE;
	if (G->ad_randomammo >= G->AID_LAVA_NAILS_)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed ();
	// if (self.classname == "item_shells" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ (self->classname, qstr::item_shells) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds (self, G->TRUE_);
		// if (self.ad_randomized < ad_RND_LOW) {
		if (self->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (self);
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (self.classname == "item_cells" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ (self->classname, qstr::item_cells) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds (self, G->TRUE_);
		// if (self.ad_randomized < ad_RND_HIGH) {
		if (self->ad_randomized < G->ad_RND_HIGH)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (self);
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (self.classname == "item_plasma" && !(self.spawnflags & ad_A_LARGE)) {
	if (QCPP_SEQ (self->classname, qstr::item_plasma) && !(float)((int)self->spawnflags & (int)G->TRUE_))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDAMMO);
		qc::ad_rnd_generateseeds (self, G->TRUE_);
		// if (self.ad_randomized < ad_RND_HIGH) {
		if (self->ad_randomized < G->ad_RND_HIGH)
		{
			// ad_randomammo = ad_randomammo + 1;
			G->ad_randomammo = G->ad_randomammo + 1.0f;
			// self.spawnflags = self.spawnflags | ad_A_LARGE;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->TRUE_));
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (self);
	}
	// return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:866
float ad_armour_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_checkrandomizer);
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed ();
	// if (self.classname == "item_armor1") {
	if (QCPP_SEQ (E (G->self)->classname, qstr::item_armor1))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARMOUR);
		qc::ad_rnd_generateseeds (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (game::self ());
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E (G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_backpack_armour";
			game::self ().set (&qfields::classname, qstr::item_backpack_armour);
			// self.ad_th_randfunc = ad_item_backpack_armour;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_backpack_armour);
			// if (random() < 0.5) self.spawnflags = self.spawnflags | ad_BACKPACK_YELTYPE;
			t0 = qbi::random () < 0.5f;
			if (QI (t0))
			{
				game::self ().set (&qfields::spawnflags, (float)((int)E (G->self)->spawnflags | (int)G->VR_ATT_DAGGER_));
				// else self.spawnflags = self.spawnflags | ad_BACKPACK_REDTYPE;
			}
			else
			{
				game::self ().set (&qfields::spawnflags,
				                   (float)((int)E (G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
				// else if (self.ad_randomized > ad_RND_HIGH) {
			}
		}
		else if (E (G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_armor2";
			game::self ().set (&qfields::classname, qstr::item_armor2);
			// self.ad_th_randfunc = ad_item_armor2;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armor2);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (game::self ());
		// else if (self.classname == "item_armor2") {
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_armor2))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARMOUR);
		qc::ad_rnd_generateseeds (game::self (), G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (game::self ());
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E (G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_armor1";
			game::self ().set (&qfields::classname, qstr::item_armor1);
			// self.ad_th_randfunc = ad_item_armor1;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armor1);
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E (G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_armorInv";
			game::self ().set (&qfields::classname, qstr::item_armorinv);
			// self.ad_th_randfunc = ad_item_armorInv;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_armorInv);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (game::self ());
		// else if (self.classname == "item_armorInv") {
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_armorinv))
	{
		// precache_sound ((self.noise1 = ad_SOUND_ARTBLASTBELT1));
		game::self ().set (&qfields::noise1, game::Str (G->ad_SOUND_ARTBLASTBELT1));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT1));
		// precache_sound ((self.noise2 = ad_SOUND_ARTBLASTBELT2));
		game::self ().set (&qfields::noise2, game::Str (G->ad_SOUND_ARTBLASTBELT2));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT2));
		// precache_sound ((self.noise3 = ad_SOUND_ARTBLASTBELT3));
		game::self ().set (&qfields::noise3, game::Str (G->ad_SOUND_ARTBLASTBELT3));
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD (E (G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:935
float ad_artifact_checkrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_checkrandomizer);
	// if (ad_check_randflags() == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (self.ad_randomized != 0) return ad_FALSE;
	if (E (G->self)->ad_randomized != 0.0f)
	{
		return 0.0f;
	}
	// if (ad_framecount > 0) return ad_FALSE;
	if (G->ad_framecount > 0.0f)
	{
		return 0.0f;
	}
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_setup_randomseed();
	qc::ad_setup_randomseed ();
	// if (self.classname == "item_artifact_invisibility") {
	if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_invisibility))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARTIFACT);
		qc::ad_rnd_generateseeds (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (game::self ());
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E (G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_health";
			game::self ().set (&qfields::classname, qstr::item_health);
			// self.ad_th_randfunc = ad_item_health;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_health);
			// self.spawnflags = ad_H_MEGA;
			game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
			// self.origin = self.origin + '0 0 24';
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '-16 -16 0';
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (-16.0f, -16.0f, 0.0f));
			}
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E (G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_artifact_super_damage";
			game::self ().set (&qfields::classname, qstr::item_artifact_super_damage);
			// self.ad_th_randfunc = ad_item_artifact_super_damage;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_artifact_super_damage);
		}
		// ad_rnd_displaydebug();
		qc::ad_rnd_displaydebug (game::self ());
		// else if (self.classname == "item_artifact_envirosuit") {
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_envirosuit))
	{
		// ad_rnd_generateseeds(ad_RND_SEEDARTIFACT);
		qc::ad_rnd_generateseeds (game::self (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (game::self ());
		// if (self.ad_randomized < ad_RND_LOW) {
		if (E (G->self)->ad_randomized < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "item_health";
			game::self ().set (&qfields::classname, qstr::item_health);
			// self.ad_th_randfunc = ad_item_health;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_health);
			// self.spawnflags = ad_H_MEGA;
			game::self ().set (&qfields::spawnflags, G->VR_ATT_DAGGER_);
			// self.origin = self.origin + '0 0 24';
			game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (0.0f, 0.0f, 24.0f));
			// if (ad_query_configflag(ad_SVR_ITEMOFFSET) == ad_FALSE) {
			F (OFS_RETURN) = qc::ad_query_configflag (G->QVR_VRBITS0_MAINHAND_RELOADING_);
			if (F (OFS_RETURN) == G->cVR_OffHand)
			{
				// self.origin = self.origin + '-16 -16 0';
				game::self ().set (&qfields::origin, E (G->self)->origin + glm::vec3 (-16.0f, -16.0f, 0.0f));
			}
			// else if (self.ad_randomized > ad_RND_HIGH) {
		}
		else if (E (G->self)->ad_randomized > G->ad_RND_HIGH)
		{
			// self.classname = "item_artifact_invulnerability";
			game::self ().set (&qfields::classname, qstr::item_artifact_invulnerability);
			// self.ad_th_randfunc = ad_item_artifact_invulnerability;
			game::self ().set (&qfields::ad_th_randfunc, G->ad_item_artifact_invulnerability);
			// else {
			// precache_sound (ad_SOUND_ARTJUMPBOOTS1);
		}
		else
		{
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS1));
			// precache_sound (ad_SOUND_ARTJUMPBOOTS2);
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS2));
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3A); // First jump
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3A));
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3B); // Second
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3B));
			// precache_sound (ad_SOUND_ARTJUMPBOOTS3C); // No more
			bi::precache_sound (Str (G->ad_SOUND_ARTJUMPBOOTS3C));
			// ad_rnd_displaydebug();
		}
		qc::ad_rnd_displaydebug (game::self ());
		// else if (self.classname == "item_artifact_invulnerability") {
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_invulnerability))
	{
		// precache_sound (ad_SOUND_ARTLSHIELD1);
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD1));
		// precache_sound (ad_SOUND_ARTLSHIELD2);
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD2));
		// precache_sound (ad_SOUND_ARTLSHIELD3);
		bi::precache_sound (Str (G->ad_SOUND_ARTLSHIELD3));
		// else if (self.classname == "item_artifact_super_damage") {
	}
	else if (QCPP_SEQ (E (G->self)->classname, qstr::item_artifact_super_damage))
	{
		// precache_sound (ad_SOUND_ARTBLASTBELT1);
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT1));
		// precache_sound (ad_SOUND_ARTBLASTBELT2);
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT2));
		// precache_sound (ad_SOUND_ARTBLASTBELT3);
		bi::precache_sound (Str (G->ad_SOUND_ARTBLASTBELT3));
	}
	// if (self.ad_randomized > 0 && self.ad_th_randfunc) {
	if ((E (G->self)->ad_randomized > 0.0f) && E (G->self)->ad_th_randfunc.bits ())
	{
		// self.ad_th_randfunc();
		QCALLD (E (G->self)->ad_th_randfunc);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else return ad_FALSE;
	return 0.0f;
}

// ad/ad_chaosmode.qc:1034
void ad_rnd_dogfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_dogfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 0;
	self.set (&qfields::ad_randomindex, 0.0f);
	// ad_randomrange = '10 30 70';
	ad_randomrange = glm::vec3 (10.0f, 30.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_scorpion";
		self.set (&qfields::classname, qstr::monster_scorpion);
		// self.ad_th_randfunc = ad_monster_scorpion;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_scorpion);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_SCORPION_STINGER;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_voreling";
		self.set (&qfields::classname, qstr::monster_voreling);
		// self.ad_th_randfunc = ad_monster_voreling;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_voreling);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_VORELING_LARGE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_spider";
		self.set (&qfields::classname, qstr::monster_spider);
		// self.ad_th_randfunc = ad_monster_spider;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_spider);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_SPIDER_LARGE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// self.classname = "monster_dog";
	self.set (&qfields::classname, qstr::monster_dog);
	// self.ad_th_randfunc = ad_monster_dog;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_dog);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1068
void ad_rnd_fishfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_fishfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 1;
	self.set (&qfields::ad_randomindex, 1.0f);
	// ad_randomrange = '10 20 60';
	ad_randomrange = glm::vec3 (10.0f, 20.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_tarbaby";
		self.set (&qfields::classname, qstr::monster_tarbaby);
		// self.ad_th_randfunc = ad_monster_tarbaby;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_zombie";
		self.set (&qfields::classname, qstr::monster_zombie);
		// self.ad_th_randfunc = ad_monster_zombie;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombie);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags (self);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_eel";
		self.set (&qfields::classname, qstr::monster_eel);
		// self.ad_th_randfunc = ad_monster_eel;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_eel);
		// self.spawnflags = self.spawnflags | ad_MON_LIQUIDBLOCK;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_fish";
	self.set (&qfields::classname, qstr::monster_fish);
	// self.ad_th_randfunc = ad_monster_fish;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_fish);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1100
void ad_rnd_armyfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_armyfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 2;
	self.set (&qfields::ad_randomindex, 2.0f);
	// ad_randomrange = '10 50 70';
	ad_randomrange = glm::vec3 (10.0f, 50.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_army_plasma";
		self.set (&qfields::classname, qstr::monster_army_plasma);
		// self.ad_th_randfunc = ad_monster_army_plasma;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_army_plasma);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// if (self.ad_randompoison < ad_RND_MIDDLE) {
		if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
		{
			// self.classname = "monster_army_grenade";
			self.set (&qfields::classname, qstr::monster_army_grenade);
			// self.ad_th_randfunc = ad_monster_army_grenade;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_army_grenade);
			// else {
			return;
		}
		// self.classname = "monster_jim";
		self.set (&qfields::classname, qstr::monster_jim);
		// self.ad_th_randfunc = ad_monster_jim;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_jim);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// if (self.ad_randompoison > ad_RND_LOW) {
		if (self->ad_randompoison > G->IID_MULTI_ROCKET_)
		{
			// self.classname = "monster_army_rocket";
			self.set (&qfields::classname, qstr::monster_army_rocket);
			// self.ad_th_randfunc = ad_monster_army_rocket;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_army_rocket);
			// else {
			return;
		}
		// self.classname = "monster_jim";
		self.set (&qfields::classname, qstr::monster_jim);
		// self.ad_th_randfunc = ad_monster_jim;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_jim);
		// self.spawnflags = self.spawnflags | ad_MON_JIM_ROCKET;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_army";
	self.set (&qfields::classname, qstr::monster_army);
	// self.ad_th_randfunc = ad_monster_army;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_army);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1141
void ad_rnd_zombiefamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_zombiefamily);
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 3;
	self.set (&qfields::ad_randomindex, 3.0f);
	// ad_randomrange = '10 40 70';
	ad_randomrange = glm::vec3 (10.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_tarbaby";
		self.set (&qfields::classname, qstr::monster_tarbaby);
		// self.ad_th_randfunc = ad_monster_tarbaby;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// self.ad_poisonous = ad_TRUE;
		self.set (&qfields::ad_poisonous, G->TRUE_);
		// self.ad_exactskin = floor(2+(random()*4));
		t3 = QI (qbi::random () * 4.0f);
		self.set (&qfields::ad_exactskin, qbi::floor (2.0f + QF (t3)));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_boil";
		self.set (&qfields::classname, qstr::monster_boil);
		// self.ad_th_randfunc = ad_monster_boil;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boil);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_zombiek";
		self.set (&qfields::classname, qstr::monster_zombiek);
		// self.ad_th_randfunc = ad_monster_zombiek;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombiek);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// if (self.ad_randompoison < ad_RND_MIDDLE) {
	if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
	{
		// self.classname = "monster_zombie";
		self.set (&qfields::classname, qstr::monster_zombie);
		// self.ad_th_randfunc = ad_monster_zombie;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_zombie);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags (self);
		// };
		return;
	}
	// self.classname = "monster_mummy";
	self.set (&qfields::classname, qstr::monster_mummy);
	// self.ad_th_randfunc = ad_monster_mummy;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_mummy);
	// };
}

// ad/ad_chaosmode.qc:1179
void ad_rnd_knightfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_knightfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 4;
	self.set (&qfields::ad_randomindex, 4.0f);
	// ad_randomrange = '10 40 70';
	ad_randomrange = glm::vec3 (10.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_death_guard";
		self.set (&qfields::classname, qstr::monster_death_guard);
		// self.ad_th_randfunc = ad_monster_death_guard;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_death_guard);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_dcrossbow";
		self.set (&qfields::classname, qstr::monster_dcrossbow);
		// self.ad_th_randfunc = ad_monster_dcrossbow;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dcrossbow);
		// if (self.ad_randomupg < ad_RND_LOW)
		if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
		{
			// self.spawnflags = self.spawnflags | ad_MON_DCROSSSNIPER;
			self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		}
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_dguard";
		self.set (&qfields::classname, qstr::monster_dguard);
		// self.ad_th_randfunc = ad_monster_dguard;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dguard);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_knight";
	self.set (&qfields::classname, qstr::monster_knight);
	// self.ad_th_randfunc = ad_monster_knight;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_knight);
	// if (self.ad_randompoison < ad_RND_LOW) {
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// self.spawnflags = self.spawnflags | ad_MON_STATUE | ad_MON_NOTFROZEN;
		self.set (&qfields::spawnflags,
		          (float)((int)(float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_) |
		                  (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// if (!self.ad_poisonous) self.ad_exactskin = -1;
	if (!QI (self->ad_poisonous))
	{
		self.set (&qfields::ad_exactskin, -1.0f);
	}
	// };
}

// ad/ad_chaosmode.qc:1222
void ad_rnd_enforcerfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_enforcerfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 5;
	self.set (&qfields::ad_randomindex, 5.0f);
	// ad_randomrange = '5 40 60';
	ad_randomrange = glm::vec3 (5.0f, 40.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_deflector";
		self.set (&qfields::classname, qstr::monster_deflector);
		// self.ad_th_randfunc = ad_monster_deflector;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_deflector);
		// if (self.ad_randompoison < ad_RND_LOW)
		if (!(self->ad_randompoison < G->IID_MULTI_ROCKET_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_DEFLECTOR_PLASMA;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_eliminator";
		self.set (&qfields::classname, qstr::monster_eliminator);
		// self.ad_th_randfunc = ad_monster_eliminator;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_eliminator);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// if (self.ad_randompoison < ad_RND_LOW) {
		if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
		{
			// self.classname = "monster_centurion";
			self.set (&qfields::classname, qstr::monster_centurion);
			// self.ad_th_randfunc = ad_monster_centurion;
			self.set (&qfields::ad_th_randfunc, G->ad_monster_centurion);
			// else {
			return;
		}
		// self.classname = "monster_defender";
		self.set (&qfields::classname, qstr::monster_defender);
		// self.ad_th_randfunc = ad_monster_defender;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_defender);
		// };
		return;
	}
	// if (self.ad_randompoison < ad_RND_LOW) {
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// self.classname = "monster_pyro";
		self.set (&qfields::classname, qstr::monster_pyro);
		// self.ad_th_randfunc = ad_monster_pyro;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_pyro);
		// };
		return;
	}
	// self.classname = "monster_enforcer";
	self.set (&qfields::classname, qstr::monster_enforcer);
	// self.ad_th_randfunc = ad_monster_enforcer;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_enforcer);
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1264
void ad_rnd_wizardfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_wizardfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 6;
	self.set (&qfields::ad_randomindex, 6.0f);
	// ad_randomrange = '5 40 70';
	ad_randomrange = glm::vec3 (5.0f, 40.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_wraith";
		self.set (&qfields::classname, qstr::monster_wraith);
		// self.ad_th_randfunc = ad_monster_wraith;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_wraith);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y)  {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_gargoyle";
		self.set (&qfields::classname, qstr::monster_gargoyle);
		// self.ad_th_randfunc = ad_monster_gargoyle;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_gargoyle);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_gaunt";
		self.set (&qfields::classname, qstr::monster_gaunt);
		// self.ad_th_randfunc = ad_monster_gaunt;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_gaunt);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_wizard";
	self.set (&qfields::classname, qstr::monster_wizard);
	// self.ad_th_randfunc = ad_monster_wizard;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_wizard);
	// if (self.ad_randomupg < ad_RND_LOW)
	if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_WIZARD_ABOVE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// };
}

// ad/ad_chaosmode.qc:1296
void ad_rnd_tarbabyfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_tarbabyfamily);
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 7;
	self.set (&qfields::ad_randomindex, 7.0f);
	// ad_randomrange = '10 30 50';
	ad_randomrange = glm::vec3 (10.0f, 30.0f, 50.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_fumigator";
		self.set (&qfields::classname, qstr::monster_fumigator);
		// self.ad_th_randfunc = ad_monster_fumigator;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_fumigator);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_sentinel";
		self.set (&qfields::classname, qstr::monster_sentinel);
		// self.ad_th_randfunc = ad_monster_sentinel;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_sentinel);
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_boil";
		self.set (&qfields::classname, qstr::monster_boil);
		// self.ad_th_randfunc = ad_monster_boil;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boil);
		// };
		return;
	}
	// self.classname = "monster_tarbaby";
	self.set (&qfields::classname, qstr::monster_tarbaby);
	// self.ad_th_randfunc = ad_monster_tarbaby;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_tarbaby);
	// if (self.ad_randomupg < ad_RND_LOW)
	if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_TARBYLESSJUMP;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// ad_rnd_addpoison(ad_FALSE);
	qc::ad_rnd_addpoison (self, G->cVR_OffHand);
	// if (self.ad_poisonous) self.ad_exactskin = floor(2+(random()*4));
	if (self->ad_poisonous != 0.0f)
	{
		t3 = QI (qbi::random () * 4.0f);
		self.set (&qfields::ad_exactskin, qbi::floor (2.0f + QF (t3)));
	}
	// };
}

// ad/ad_chaosmode.qc:1328
void ad_rnd_ogrefamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ogrefamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 8;
	self.set (&qfields::ad_randomindex, 8.0f);
	// ad_randomrange = '30 60 80';
	ad_randomrange = glm::vec3 (30.0f, 60.0f, 80.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_hogreham";
		self.set (&qfields::classname, qstr::monster_hogreham);
		// self.ad_th_randfunc = ad_monster_hogreham;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogreham);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_hogremac";
		self.set (&qfields::classname, qstr::monster_hogremac);
		// self.ad_th_randfunc = ad_monster_hogremac;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogremac);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_hogre";
		self.set (&qfields::classname, qstr::monster_hogre);
		// self.ad_th_randfunc = ad_monster_hogre;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_hogre);
		// if (self.ad_randompoison < ad_RND_MIDDLE)
		if (!(self->ad_randompoison < G->MG3_BASE_HEALTH_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_HOGRE_METAL;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.classname = "monster_ogre";
	self.set (&qfields::classname, qstr::monster_ogre);
	// self.ad_th_randfunc = ad_monster_ogre;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_ogre);
	// if (self.ad_randompoison < ad_RND_MIDDLE)
	if (self->ad_randompoison < G->MG3_BASE_HEALTH_)
	{
		// self.spawnflags = self.spawnflags | ad_MON_OGRE_GREEN;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
		// };
		return;
	}
	// self.spawnflags = self.spawnflags | ad_MON_OGRE_NAIL;
	self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
	// };
}

// ad/ad_chaosmode.qc:1369
void ad_rnd_hknightfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_hknightfamily);
	int t4 = I (86474); // (read before written on a path: the VM's slot)
	int t3;
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 9;
	self.set (&qfields::ad_randomindex, 9.0f);
	// ad_randomrange = '10 30 70';
	ad_randomrange = glm::vec3 (10.0f, 30.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_dprince";
		self.set (&qfields::classname, qstr::monster_dprince);
		// self.ad_th_randfunc = ad_monster_dprince;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dprince);
		// if (self.ad_randompoison > ad_RND_LOW)
		if (!(self->ad_randompoison > G->IID_MULTI_ROCKET_))
		{
			return;
		}
		// self.spawnflags = self.spawnflags | ad_MON_DPRINCE_FIRE;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_death_lord";
		self.set (&qfields::classname, qstr::monster_death_lord);
		// self.ad_th_randfunc = ad_monster_death_lord;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_death_lord);
		// };
		return;
	}
	// else if (self.ad_randomized > ad_randomrange_z) {
	if (self->ad_randomized > ad_randomrange.z)
	{
		// self.classname = "monster_dfury";
		self.set (&qfields::classname, qstr::monster_dfury);
		// self.ad_th_randfunc = ad_monster_dfury;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dfury);
		// if (self.ad_randomupg < ad_RND_LOW) self.jump_flag = -1;
		if (self->ad_randomupg < G->IID_MULTI_ROCKET_)
		{
			self.set (&qfields::jump_flag, -1.0f);
		}
		// ad_rnd_addpoison(ad_FALSE);
		qc::ad_rnd_addpoison (self, G->cVR_OffHand);
		// };
		return;
	}
	// self.classname = "monster_dknight";
	self.set (&qfields::classname, qstr::monster_dknight);
	// self.ad_th_randfunc = ad_monster_dknight;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_dknight);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison (self, G->IID_MULTI_ROCKET_);
	// if (!self.ad_poisonous && self.ad_randomupg > ad_RND_LOW)
	t3 = QI (!self->ad_poisonous);
	if (t3)
	{
		t4 = QI (self->ad_randomupg > G->IID_MULTI_ROCKET_);
	}
	if (QF (t3) && QF (t4))
	{
		// self.ad_exactskin = 1;  // Red skin
		self.set (&qfields::ad_exactskin, 1.0f);
	}
	// };
}

// ad/ad_chaosmode.qc:1404
void ad_rnd_demonfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_demonfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 10;
	self.set (&qfields::ad_randomindex, 10.0f);
	// ad_randomrange = '10 30 60';
	ad_randomrange = glm::vec3 (10.0f, 30.0f, 60.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_golem";
		self.set (&qfields::classname, qstr::monster_golem);
		// self.ad_th_randfunc = ad_monster_golem;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_golem);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_minotaur";
		self.set (&qfields::classname, qstr::monster_minotaur);
		// self.ad_th_randfunc = ad_monster_minotaur;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_minotaur);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_drole";
		self.set (&qfields::classname, qstr::monster_drole);
		// self.ad_th_randfunc = ad_monster_drole;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_drole);
		// };
		return;
	}
	// self.classname = "monster_demon1";
	self.set (&qfields::classname, qstr::monster_demon1);
	// self.ad_th_randfunc = ad_monster_demon1;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_demon1);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison (self, G->IID_MULTI_ROCKET_);
	// };
}

// ad/ad_chaosmode.qc:1435
void ad_rnd_shalrathfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shalrathfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 11;
	self.set (&qfields::ad_randomindex, 11.0f);
	// ad_randomrange = '30 70 100';
	ad_randomrange = glm::vec3 (30.0f, 70.0f, 100.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_skullwiz";
		self.set (&qfields::classname, qstr::monster_skullwiz);
		// self.ad_th_randfunc = ad_monster_skullwiz;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_skullwiz);
		// self.spawnflags = self.spawnflags | ad_MON_SKULLWIZ_GUARDIAN;
		self.set (&qfields::spawnflags, (float)((int)self->spawnflags | (int)G->VR_ATT_DAGGER_));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_dsergeant";
		self.set (&qfields::classname, qstr::monster_dsergeant);
		// self.ad_th_randfunc = ad_monster_dsergeant;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_dsergeant);
		// ad_rnd_addpoison(ad_RND_LOW);
		qc::ad_rnd_addpoison (self, G->IID_MULTI_ROCKET_);
		// };
		return;
	}
	// self.classname = "monster_shalrath";
	self.set (&qfields::classname, qstr::monster_shalrath);
	// self.ad_th_randfunc = ad_monster_shalrath;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_shalrath);
	// ad_rnd_addpoison(ad_RND_LOW);
	qc::ad_rnd_addpoison (self, G->IID_MULTI_ROCKET_);
	// };
}

// ad/ad_chaosmode.qc:1461
void ad_rnd_shamblerfamily (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_shamblerfamily);
	glm::vec3 ad_randomrange;
	// self.ad_randomindex = 12;
	self.set (&qfields::ad_randomindex, 12.0f);
	// ad_randomrange = '30 60 70';
	ad_randomrange = glm::vec3 (30.0f, 60.0f, 70.0f);
	// ad_rnd_prevnumber(ad_randomrange,self.ad_randomindex);
	qc::ad_rnd_prevnumber (self, ad_randomrange, self->ad_randomindex);
	// self.ad_idmins = ad_VEC_HULL2_MIN;
	self.set (&qfields::ad_idmins, G->VEC_HULL2_MIN_);
	// self.ad_idmaxs = ad_VEC_HULL2_MAX;
	self.set (&qfields::ad_idmaxs, G->VEC_HULL2_MAX_);
	// if (self.ad_randomized < ad_randomrange_x) {
	if (self->ad_randomized < ad_randomrange.x)
	{
		// self.classname = "monster_boglord";
		self.set (&qfields::classname, qstr::monster_boglord);
		// self.ad_th_randfunc = ad_monster_boglord;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_boglord);
		// if (self.health <= 1) self.health = 900;
		if (!(self->health <= 1.0f))
		{
			return;
		}
		self.set (&qfields::health, 900.0f);
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_y) {
	if (self->ad_randomized < ad_randomrange.y)
	{
		// self.classname = "monster_justice";
		self.set (&qfields::classname, qstr::monster_justice);
		// self.ad_th_randfunc = ad_monster_justice;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_justice);
		// self.ad_exactskin = floor(random()*2);
		self.set (&qfields::ad_exactskin, qbi::floor (qbi::random () * 2.0f));
		// };
		return;
	}
	// else if (self.ad_randomized < ad_randomrange_z) {
	if (self->ad_randomized < ad_randomrange.z)
	{
		// self.classname = "monster_nour";
		self.set (&qfields::classname, qstr::monster_nour);
		// self.ad_th_randfunc = ad_monster_nour;
		self.set (&qfields::ad_th_randfunc, G->ad_monster_nour);
		// if (self.health <= 1) self.health = 800;
		if (self->health <= 1.0f)
		{
			self.set (&qfields::health, 800.0f);
		}
		// self.ad_attack_chance = 0.7;
		self.set (&qfields::ad_attack_chance, 0.699999988f);
		// };
		return;
	}
	// self.classname = "monster_shambler";
	self.set (&qfields::classname, qstr::monster_shambler);
	// self.ad_th_randfunc = ad_monster_shambler;
	self.set (&qfields::ad_th_randfunc, G->ad_monster_shambler);
	// if (self.ad_randompoison < ad_RND_LOW)
	if (self->ad_randompoison < G->IID_MULTI_ROCKET_)
	{
		// self.ad_attack_sniper = ad_TRUE;
		self.set (&qfields::ad_attack_sniper, G->TRUE_);
	}
	// };
}

// ad/ad_chaosmode.qc:1502
void ad_rnd_bboxspawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_bboxspawns);
	// if (self.classname == "monster_enforcer") {
	if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// ad_rnd_resethealth(ad_HP_MONENFORCER);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_zombie") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONZOMBIE);
		qc::ad_rnd_resethealth (self, G->VR_MELEE_TIPJUMP_);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags (self);
		// else if (self.classname == "monster_tarbaby") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// ad_rnd_resethealth(ad_HP_MONTARBABY);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_knight") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONKNIGHT);
		qc::ad_rnd_resethealth (self, G->VR_PROP_BREAK_HEALTH_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_hell_knight") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		// self.ad_randombbox = ad_RND_BBOX1;
		self.set (&qfields::ad_randombbox, G->TRUE_);
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// if (self.spawnflags & ad_MON_POINT_KNIGHT) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONHELLK);
		qc::ad_rnd_resethealth (self, G->VR_THROW_MISSILE_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_dog") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONDOG);
		qc::ad_rnd_resethealth (self, G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_ogre") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONOGRE);
		qc::ad_rnd_resethealth (self, G->MAX_CHARMER_DISTANCE_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_demon1") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONDEMON1);
		qc::ad_rnd_resethealth (self, G->VR_GRENSHOT_KNOCK_MIN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_shalrath") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONSHALRATH);
		qc::ad_rnd_resethealth (self, G->GH_HOLD_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_shambler") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// self.ad_randombbox = ad_RND_BBOX2;
		self.set (&qfields::ad_randombbox, G->VR_ATT_DAGGER_);
		// ad_rnd_resethealth(ad_HP_MONSHAMBLER);
		qc::ad_rnd_resethealth (self, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// else if (self.classname == "monster_wizard") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		// ad_rnd_resethealth(ad_HP_MONWIZARD);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_wizardfamily();
		qc::ad_rnd_wizardfamily (self);
		// else if (self.classname == "monster_fish") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_fish))
	{
		// ad_rnd_resethealth(ad_HP_MONFISH);
		qc::ad_rnd_resethealth (self, G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_fishfamily();
		qc::ad_rnd_fishfamily (self);
		// else if (self.classname == "monster_army") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// ad_rnd_resethealth(ad_HP_MONARMY);
		qc::ad_rnd_resethealth (self, G->IID_LAVA_NAILGUN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_armyfamily();
		qc::ad_rnd_armyfamily (self);
	}
	// if (self.ad_randombbox == ad_RND_BBOX1) {
	if (self->ad_randombbox == G->TRUE_)
	{
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// if (self.ad_randomupg < 10) ad_rnd_armyfamily();
		if (self->ad_randomupg < 10.0f)
		{
			qc::ad_rnd_armyfamily (self);
			// else if (self.ad_randomupg < 30) ad_rnd_enforcerfamily();
		}
		else if (self->ad_randomupg < 30.0f)
		{
			qc::ad_rnd_enforcerfamily (self);
			// else if (self.ad_randomupg < 45) ad_rnd_zombiefamily();
		}
		else if (self->ad_randomupg < 45.0f)
		{
			qc::ad_rnd_zombiefamily (self);
			// else if (self.ad_randomupg < 65) ad_rnd_tarbabyfamily();
		}
		else if (self->ad_randomupg < 65.0f)
		{
			qc::ad_rnd_tarbabyfamily (self);
			// else if (self.ad_randomupg < 85) ad_rnd_knightfamily();
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_knightfamily (self);
			// else ad_rnd_hknightfamily();
		}
		else
		{
			qc::ad_rnd_hknightfamily (self);
			// else if (self.ad_randombbox == ad_RND_BBOX2) {
		}
	}
	else if (self->ad_randombbox == G->VR_ATT_DAGGER_)
	{
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// if (self.ad_randomupg < 20) ad_rnd_dogfamily();
		if (self->ad_randomupg < 20.0f)
		{
			qc::ad_rnd_dogfamily (self);
			// else if (self.ad_randomupg < 40) ad_rnd_ogrefamily();
		}
		else if (self->ad_randomupg < 40.0f)
		{
			qc::ad_rnd_ogrefamily (self);
			// else if (self.ad_randomupg < 70) ad_rnd_demonfamily();
		}
		else if (self->ad_randomupg < 70.0f)
		{
			qc::ad_rnd_demonfamily (self);
			// else if (self.ad_randomupg < 85) ad_rnd_shalrathfamily();
		}
		else if (self->ad_randomupg < 85.0f)
		{
			qc::ad_rnd_shalrathfamily (self);
			// else ad_rnd_shamblerfamily();
		}
		else
		{
			qc::ad_rnd_shamblerfamily (self);
			// ad_rnd_displaydebug();
		}
	}
	qc::ad_rnd_displaydebug (self);
	// };
	QCPP_DONE ();
	return;
}

// ad/ad_chaosmode.qc:1655
void ad_rnd_familyspawns (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_familyspawns);
	// if (self.classname == "monster_dog") {
	if (QCPP_SEQ (self->classname, qstr::monster_dog))
	{
		// ad_rnd_resethealth(ad_HP_MONDOG);
		qc::ad_rnd_resethealth (self, G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_dogfamily();
		qc::ad_rnd_dogfamily (self);
		// else if (self.classname == "monster_fish") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_fish))
	{
		// ad_rnd_resethealth(ad_HP_MONFISH);
		qc::ad_rnd_resethealth (self, G->IID_ROCKETS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_fishfamily();
		qc::ad_rnd_fishfamily (self);
		// else if (self.classname == "monster_army") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_army))
	{
		// ad_rnd_resethealth(ad_HP_MONARMY);
		qc::ad_rnd_resethealth (self, G->IID_LAVA_NAILGUN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_armyfamily();
		qc::ad_rnd_armyfamily (self);
		// else if (self.classname == "monster_zombie") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_zombie))
	{
		// if (self.spawnflags & ad_MON_ZOMCRUCIFIED) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONZOMBIE);
		qc::ad_rnd_resethealth (self, G->VR_MELEE_TIPJUMP_);
		// ad_rnd_resetzombieflags();
		qc::ad_rnd_resetzombieflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_zombiefamily();
		qc::ad_rnd_zombiefamily (self);
		// else if (self.classname == "monster_knight") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_knight))
	{
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONKNIGHT);
		qc::ad_rnd_resethealth (self, G->VR_PROP_BREAK_HEALTH_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_knightfamily();
		qc::ad_rnd_knightfamily (self);
		// else if (self.classname == "monster_enforcer") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_enforcer))
	{
		// ad_rnd_resethealth(ad_HP_MONENFORCER);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_enforcerfamily();
		qc::ad_rnd_enforcerfamily (self);
		// else if (self.classname == "monster_wizard") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_wizard))
	{
		// ad_rnd_resethealth(ad_HP_MONWIZARD);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_wizardfamily();
		qc::ad_rnd_wizardfamily (self);
		// else if (self.classname == "monster_tarbaby") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_tarbaby))
	{
		// ad_rnd_resethealth(ad_HP_MONTARBABY);
		qc::ad_rnd_resethealth (self, G->VR_TD_FROM_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_tarbabyfamily();
		qc::ad_rnd_tarbabyfamily (self);
		// else if (self.classname == "monster_ogre") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_ogre))
	{
		// ad_rnd_resethealth(ad_HP_MONOGRE);
		qc::ad_rnd_resethealth (self, G->MAX_CHARMER_DISTANCE_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_ogrefamily();
		qc::ad_rnd_ogrefamily (self);
		// else if (self.classname == "monster_hell_knight") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_hell_knight))
	{
		// if (self.spawnflags & ad_MON_STATUE) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// if (self.spawnflags & ad_MON_POINT_KNIGHT) return ad_FALSE;
		if ((float)((int)self->spawnflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
		{
			I (OFS_RETURN) = I (616);
			return;
		}
		// ad_rnd_resethealth(ad_HP_MONHELLK);
		qc::ad_rnd_resethealth (self, G->VR_THROW_MISSILE_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_hknightfamily();
		qc::ad_rnd_hknightfamily (self);
		// else if (self.classname == "monster_demon1") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_demon1))
	{
		// ad_rnd_resethealth(ad_HP_MONDEMON1);
		qc::ad_rnd_resethealth (self, G->VR_GRENSHOT_KNOCK_MIN_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_demonfamily();
		qc::ad_rnd_demonfamily (self);
		// else if (self.classname == "monster_shalrath") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shalrath))
	{
		// ad_rnd_resethealth(ad_HP_MONSHALRATH);
		qc::ad_rnd_resethealth (self, G->GH_HOLD_SPEED_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_shalrathfamily();
		qc::ad_rnd_shalrathfamily (self);
		// else if (self.classname == "monster_shambler") {
	}
	else if (QCPP_SEQ (self->classname, qstr::monster_shambler))
	{
		// ad_rnd_resethealth(ad_HP_MONSHAMBLER);
		qc::ad_rnd_resethealth (self, G->VR_TRAILER_CLEAN_RADIUS_);
		// ad_rnd_resetspawnflags();
		qc::ad_rnd_resetspawnflags (self);
		// ad_rnd_generateseeds(ad_RND_SEEDMONSTER);
		qc::ad_rnd_generateseeds (self, G->cVR_OffHand);
		// ad_rnd_shamblerfamily();
		qc::ad_rnd_shamblerfamily (self);
	}
	// ad_rnd_displaydebug();
	qc::ad_rnd_displaydebug (self);
	// };
	QCPP_DONE ();
	return;
}

// ad/ad_chaosmode.qc:1777
void ad_monster_gibrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_gibrandomizer);
	const Ent self = game::self ();
	float ad_wpnupg;
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(self.ad_activate.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (self->ad_activate)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_activate.ad_moditems & ad_IT_UPGRADE_AXE) return;
	if ((float)((int)E (self->ad_activate)->ad_moditems & (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_) != 0.0f)
	{
		return;
	}
	// self.ad_activate.ad_randomgibs = self.ad_activate.ad_randomgibs + 1;
	self->ad_activate.set (&qfields::ad_randomgibs, E (self->ad_activate)->ad_randomgibs + 1.0f);
	// ad_wpnupg = ad_rnd_upgwpnmax_shadowaxe();
	ad_wpnupg = qc::ad_rnd_upgwpnmax_shadowaxe ();
	// if (self.ad_activate.ad_randomgibs < ad_wpnupg)
	if (E (self->ad_activate)->ad_randomgibs < ad_wpnupg)
	{
		// sprint(self.ad_activate, "You found an Axe Fragment\n");
		qc::sprint (self->ad_activate, qstr::you_found_an_axe_fragment_nl);
		// };
		return;
	}
	// else if (self.ad_activate.ad_randomgibs == ad_wpnupg) {
	if (E (self->ad_activate)->ad_randomgibs == ad_wpnupg)
	{
		// self.ad_activate.items = self.ad_activate.items | ad_IT_AXE;
		self->ad_activate.set (&qfields::items,
		                       (float)((int)E (self->ad_activate)->items | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// self.ad_activate.ad_moditems = self.ad_activate.ad_moditems | ad_IT_UPGRADE_AXE;
		self->ad_activate.set (&qfields::ad_moditems,
		                       (float)((int)E (self->ad_activate)->ad_moditems |
		                               (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
		// ad_rnd_playsurprise(self.ad_activate, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise (self->ad_activate, Str (G->ad_RND_SURPRISEPOS));
		// ad_centerprint(self.ad_activate,"You got the Shadow Axe!!!\n");
		qc::ad_centerprint (self->ad_activate, qstr::you_got_the_shadow_axe_nl);
		// stuffcmd (self.ad_activate, "bf\n");
		qc::stuffcmd (self->ad_activate, qstr::bf_nl);
		// self.ad_activate.weapon = ad_IT_AXE;
		self->ad_activate.set (&qfields::weapon, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
		// ad_W_SetCurrentAmmo(self.ad_activate);
		qc::ad_W_SetCurrentAmmo (self->ad_activate);
	}
	// };
}

// ad/ad_chaosmode.qc:1811
void ad_ammo_touchrandomizer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_ammo_touchrandomizer);
	const Ent self = game::self ();
	float ad_wpnupg;
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (!(self.spawnflags & ad_A_LARGE)) return;
	if (!QI ((float)((int)self->spawnflags & (int)G->TRUE_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_AMMOSHELLS) {
	if (self->ad_classtype == G->ad_CT_AMMOSHELLS)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_SSG) return;
		if ((float)((int)E (G->other)->ad_moditems & (int)G->VR_ATT_DAGGER_) != 0.0f)
		{
			return;
		}
		// other.ad_randomshells = other.ad_randomshells + 1;
		G->other.set (&qfields::ad_randomshells, E (G->other)->ad_randomshells + 1.0f);
		// ad_wpnupg = ad_rnd_upgwpnmax_widowmaker();
		ad_wpnupg = qc::ad_rnd_upgwpnmax_widowmaker ();
		// if (other.ad_randomshells < ad_wpnupg)
		if (E (G->other)->ad_randomshells < ad_wpnupg)
		{
			// sprint(other, "You found a Shotgun Fragment\n");
			qc::sprint (G->other, qstr::you_found_a_shotgun_fragment_nl);
			// else if (other.ad_randomshells == ad_wpnupg) {
			return;
		}
		if (!(E (G->other)->ad_randomshells == ad_wpnupg))
		{
			return;
		}
		// other.items = other.items | ad_IT_SUPER_SHOTGUN;
		G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)G->VR_ATT_DAGGER_));
		// other.ad_moditems = other.ad_moditems | ad_IT_UPGRADE_SSG;
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)G->VR_ATT_DAGGER_));
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		// ad_centerprint(other,"You got the Widowmaker Shotgun!!!\n");
		qc::ad_centerprint (G->other, qstr::you_got_the_widowmaker_shotgun_nl);
		// stuffcmd (other, "bf\n");
		qc::stuffcmd (G->other, qstr::bf_nl);
		// other.weapon = ad_IT_SUPER_SHOTGUN;
		G->other.set (&qfields::weapon, G->VR_ATT_DAGGER_);
		// ad_W_SetCurrentAmmo(other);
		qc::ad_W_SetCurrentAmmo (G->other);
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_AMMOCELLS) {
	if (self->ad_classtype == G->ad_CT_AMMOCELLS)
	{
		// if (other.ad_moditems & ad_IT_UPGRADE_LG) return;
		if ((float)((int)E (G->other)->ad_moditems & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
		{
			return;
		}
		// other.ad_randomcells = other.ad_randomcells + 1;
		G->other.set (&qfields::ad_randomcells, E (G->other)->ad_randomcells + 1.0f);
		// ad_wpnupg = ad_rnd_upgwpnmax_plasmagun();
		ad_wpnupg = qc::ad_rnd_upgwpnmax_plasmagun ();
		// if (other.ad_randomcells < ad_wpnupg)
		if (E (G->other)->ad_randomcells < ad_wpnupg)
		{
			// sprint(other, "You found a Plasma Fragment\n");
			qc::sprint (G->other, qstr::you_found_a_plasma_fragment_nl);
			// };
			return;
		}
		// else if (other.ad_randomcells == ad_wpnupg) {
		if (E (G->other)->ad_randomcells == ad_wpnupg)
		{
			// other.items = other.items | ad_IT_LIGHTNING;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// other.ad_moditems = other.ad_moditems | ad_IT_UPGRADE_LG;
			G->other.set (&qfields::ad_moditems,
			              (float)((int)E (G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
			// ad_centerprint(other,"You got the Plasma Gun!!!\n");
			qc::ad_centerprint (G->other, qstr::you_got_the_plasma_gun_nl);
			// stuffcmd (other, "bf\n");
			qc::stuffcmd (G->other, qstr::bf_nl);
			// other.weapon = ad_IT_LIGHTNING;
			G->other.set (&qfields::weapon, G->QVR_VRBITS0_OFFHAND_RELOADING_);
			// ad_W_SetCurrentAmmo(other);
			qc::ad_W_SetCurrentAmmo (G->other);
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1871
void ad_health_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_health_touchrandomizer);
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_HEALMEGA) {
	if (self->ad_classtype == G->ad_CT_HEALMEGA)
	{
		// self.ad_randomized = random();
		self.set (&qfields::ad_randomized, qbi::random ());
		// if (self.ad_randomized < ad_RND_NEGATIVE) {
		if (self->ad_randomized < G->ad_RND_NEGATIVE)
		{
			// sprint (other, "You got a mouldy MegaHealth!\n");
			qc::sprint (G->other, qstr::you_got_a_mouldy_megahealth_nl);
			// self.ad_rotting_qty = 5;
			self.set (&qfields::ad_rotting_qty, 5.0f);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISENEG);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISENEG));
			// };
			return;
		}
		// else if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_rad_time = 1;
			G->other.set (&qfields::ad_rad_time, 1.0f);
			// other.ad_radsuit_finished = time + ad_POWERUP_TIMER;
			G->other.set (&qfields::ad_radsuit_finished, G->time + G->IID_LAVA_NAILGUN_);
			// other.items = other.items | ad_IT_SUIT;
			G->other.set (&qfields::items, (float)((int)E (G->other)->items | (int)G->QVR_VRBITS0_OFFHAND_PRIMARY_));
			// sprint (other, "You got the Environment Suit\n");
			qc::sprint (G->other, qstr::you_got_the_environment_suit_nl);
			// stuffcmd (other, "bf\n");
			qc::stuffcmd (G->other, qstr::bf_nl);
			// ad_centerprint(other,"You also found the Environment Suit!\n");
			qc::ad_centerprint (G->other, qstr::you_also_found_the_environment_suit);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1904
void ad_armour_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_armour_touchrandomizer);
	float t0;
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_ARMORINV) {
	if (self->ad_classtype == G->ad_CT_ARMORINV)
	{
		// self.ad_randomized = random();
		self.set (&qfields::ad_randomized, qbi::random ());
		// if (self.ad_randomized < ad_RND_NEGATIVE) {
		if (self->ad_randomized < G->ad_RND_NEGATIVE)
		{
			// self.armorvalue = 125 + (random()*50);
			t0 = qbi::random () * 50.0f;
			self.set (&qfields::armorvalue, 125.0f + t0);
			// self.netname = "used red armour";
			self.set (&qfields::netname, qstr::used_red_armour);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISENEG);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISENEG));
			// };
			return;
		}
		// else if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_blastbelt_time = 1;
			G->other.set (&qfields::ad_blastbelt_time, 1.0f);
			// other.ad_blastbelt_volume = 1;
			G->other.set (&qfields::ad_blastbelt_volume, 1.0f);
			// other.ad_blastbelt_finished = time + ad_POWERUP_TIMER;
			G->other.set (&qfields::ad_blastbelt_finished, G->time + G->IID_LAVA_NAILGUN_);
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTBLASTBELT;
			G->other.set (&qfields::ad_moditems,
			              (float)((int)E (G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
			// sprint (other, "You got the Blast Belt\n");
			qc::sprint (G->other, qstr::you_got_the_blast_belt_nl);
			// stuffcmd (other, "bf\n");
			qc::stuffcmd (G->other, qstr::bf_nl);
			// ad_centerprint(other,"You also found the Blast Belt!\n");
			qc::ad_centerprint (G->other, qstr::you_also_found_the_blast_belt);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1938
void ad_artifact_touchrandomizer (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_artifact_touchrandomizer);
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (!(other.flags & ad_FL_CLIENT)) return;
	if (!QI ((float)((int)E (G->other)->flags & (int)G->FL_CLIENT_)))
	{
		return;
	}
	// if (self.ad_classtype == ad_CT_ARTPENT) {
	if (self->ad_classtype == G->ad_CT_ARTPENT)
	{
		// self.ad_randomized = random();
		self.set (&qfields::ad_randomized, qbi::random ());
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (!(self->ad_randomized > G->ad_RND_POSITIVE))
		{
			return;
		}
		// other.ad_lavashield_time = 1;
		G->other.set (&qfields::ad_lavashield_time, 1.0f);
		// other.ad_lavashield_volume = 1;
		G->other.set (&qfields::ad_lavashield_volume, 1.0f);
		// other.ad_lavashield_finished = time + self.cnt;
		G->other.set (&qfields::ad_lavashield_finished, G->time + self->cnt);
		// other.ad_moditems = other.ad_moditems | ad_IT_ARTLAVASHIELD;
		G->other.set (&qfields::ad_moditems, (float)((int)E (G->other)->ad_moditems | (int)G->SPAWNFLAG_SF_AI_BBOX_CHECK_));
		// sprint (other, "You got the Aegis of Chthon\n");
		qc::sprint (G->other, qstr::you_got_the_aegis_of_chthon);
		// stuffcmd (other, "bf\n");
		qc::stuffcmd (G->other, qstr::bf_nl);
		// ad_centerprint(other,"You also found Aegis of Chthon!\n");
		qc::ad_centerprint (G->other, qstr::you_also_found_aegis_of_chthon);
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_ARTQUAD) {
	if (self->ad_classtype == G->ad_CT_ARTQUAD)
	{
		// self.ad_randomized = random();
		self.set (&qfields::ad_randomized, qbi::random ());
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (!(self->ad_randomized > G->ad_RND_POSITIVE))
		{
			return;
		}
		// other.ad_blastbelt_time = 1;
		G->other.set (&qfields::ad_blastbelt_time, 1.0f);
		// other.ad_blastbelt_volume = 1;
		G->other.set (&qfields::ad_blastbelt_volume, 1.0f);
		// other.ad_blastbelt_finished = time + self.cnt;
		G->other.set (&qfields::ad_blastbelt_finished, G->time + self->cnt);
		// other.ad_moditems = other.ad_moditems | ad_IT_ARTBLASTBELT;
		G->other.set (&qfields::ad_moditems,
		              (float)((int)E (G->other)->ad_moditems | (int)G->QVR_VRBITS0_OFFHAND_SECONDARY_));
		// sprint (other, "You got the Blast Belt\n");
		qc::sprint (G->other, qstr::you_got_the_blast_belt_nl);
		// stuffcmd (other, "bf\n");
		qc::stuffcmd (G->other, qstr::bf_nl);
		// ad_centerprint(other,"You also found the Blast Belt!\n");
		qc::ad_centerprint (G->other, qstr::you_also_found_the_blast_belt);
		// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
		qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		// };
		return;
	}
	// else if (self.ad_classtype == ad_CT_ARTSUIT) {
	if (self->ad_classtype == G->ad_CT_ARTSUIT)
	{
		// self.ad_randomized = random();
		self.set (&qfields::ad_randomized, qbi::random ());
		// if (self.ad_randomized > ad_RND_POSITIVE) {
		if (self->ad_randomized > G->ad_RND_POSITIVE)
		{
			// other.ad_jumpboots_time = 1;
			G->other.set (&qfields::ad_jumpboots_time, 1.0f);
			// other.ad_jumpboots_airlvl = 0;
			G->other.set (&qfields::ad_jumpboots_airlvl, 0.0f);
			// other.ad_jumpboots_airmax = 1;
			G->other.set (&qfields::ad_jumpboots_airmax, 1.0f);
			// other.ad_jumpboots_height = ad_ART_JUMPHEIGHT;
			G->other.set (&qfields::ad_jumpboots_height, G->ad_ART_JUMPHEIGHT);
			// other.ad_jumpboots_forward = 0;
			G->other.set (&qfields::ad_jumpboots_forward, 0.0f);
			// other.ad_jumpboots_finished = time + self.cnt;
			G->other.set (&qfields::ad_jumpboots_finished, G->time + self->cnt);
			// other.ad_moditems = other.ad_moditems | ad_IT_ARTJUMPBOOTS;
			G->other.set (&qfields::ad_moditems,
			              (float)((int)E (G->other)->ad_moditems | (int)G->QVR_VRBITS0_MAINHAND_SECONDARY_));
			// sprint (other, "You got the Jump Boots\n");
			qc::sprint (G->other, qstr::you_got_the_jump_boots_nl);
			// stuffcmd (other, "bf\n");
			qc::stuffcmd (G->other, qstr::bf_nl);
			// ad_centerprint(other,"You also found the Jump Boots!\n");
			qc::ad_centerprint (G->other, qstr::you_also_found_the_jump_boots);
			// ad_rnd_playsurprise(other, ad_RND_SURPRISEPOS);
			qc::ad_rnd_playsurprise (G->other, Str (G->ad_RND_SURPRISEPOS));
		}
		// };
	}
}

// ad/ad_chaosmode.qc:1998
float ad_rnd_upgwpnmax_shadowaxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_shadowaxe);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGAXE;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->AID_LAVA_NAILS_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGAXE+4;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 9.0f;
		// else ad_ret_val = ad_RND_FRAGAXE+8;
	}
	else
	{
		ad_ret_val = 13.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2011
float ad_rnd_upgwpnmax_widowmaker ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_widowmaker);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGSHELL;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->QVR_HS_LEFT_SHOULDER_HOLSTER_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGSHELL+1;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 4.0f;
		// else ad_ret_val = ad_RND_FRAGSHELL+2;
	}
	else
	{
		ad_ret_val = 5.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2024
float ad_rnd_upgwpnmax_plasmagun ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_upgwpnmax_plasmagun);
	float ad_ret_val;
	// if (ad_skill == ad_SKILL_EASY) ad_ret_val = ad_RND_FRAGCELL;
	if (G->ad_skill == G->cVR_OffHand)
	{
		ad_ret_val = G->TRUE_;
		// else if (ad_skill == ad_SKILL_NORMAL) ad_ret_val = ad_RND_FRAGCELL+1;
	}
	else if (G->ad_skill == G->TRUE_)
	{
		ad_ret_val = 2.0f;
		// else ad_ret_val = ad_RND_FRAGCELL+2;
	}
	else
	{
		ad_ret_val = 3.0f;
		// if (ad_ret_val < 1) ad_ret_val = 1;
	}
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2037
void ad_rnd_displaydebug (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_displaydebug);
	float t0;
	int t1 = I (86474); // (read before written on a path: the VM's slot)
	// dprint("\bRnd\b ");
	bi::dprint (qstr::dot_dot_dot_space);
	// ad_lftos(self,self.ad_randomized,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos (self, self->ad_randomized, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bU\b ");
	bi::dprint (qstr::space_dot_space);
	// ad_lftos(self,self.ad_randomupg,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos (self, self->ad_randomupg, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bP\b ");
	bi::dprint (qstr::space_dot_space_2);
	// ad_lftos(self,self.ad_randompoison,2,0,ad_BUFFER_DPRINT);
	qc::ad_lftos (self, self->ad_randompoison, 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bIn\b ");
	bi::dprint (qstr::space_dot_dot_space);
	// ad_lftos(self,ad_randomprev[self.ad_randomindex], 2,0,ad_BUFFER_DPRINT);
	qc::ArrayGet_ad_randomprev (self->ad_randomindex);
	qc::ad_lftos (self, F (OFS_RETURN), 2.0f, 0.0f, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// dprint(" \bPo\b "); dprint(ftos(self.ad_poisonous));
	bi::dprint (qstr::space_dot_dot_space_2);
	bi::dprint (bi::ftos (self->ad_poisonous));
	// if (self.health > 0) {
	if (self->health > 0.0f)
	{
		// dprint(" \bHP\b "); dprint(ftos(self.health));
		bi::dprint (qstr::space_dot_dot_space_3);
		bi::dprint (bi::ftos (self->health));
	}
	// dprint(" -"); dprint(self.ad_randomclass);
	bi::dprint (qstr::space_dash);
	bi::dprint (self->ad_randomclass);
	// dprint(" ... ");
	bi::dprint (qstr::space_dot_dot_dot_space);
	// if (self.classname == "item_shells" || self.classname == "item_cells" ||
	t0 = QCPP_SEQ (self->classname, qstr::item_shells);
	if (!QI (t0))
	{
		t1 = QI (QCPP_SEQ (self->classname, qstr::item_cells));
	}
	t0 = t0 || QF (t1);
	if (!QI (t0))
	{
		// self.classname == "item_plasma") {
		t1 = QI (QCPP_SEQ (self->classname, qstr::item_plasma));
	}
	if (t0 || QF (t1))
	{
		// dprint("box size (");
		bi::dprint (qstr::box_size);
		// if (self.spawnflags & ad_A_LARGE) dprint("LARGE)");
		if ((float)((int)self->spawnflags & (int)G->TRUE_) != 0.0f)
		{
			bi::dprint (qstr::large);
			// else dprint("SMALL)");
		}
		else
		{
			bi::dprint (qstr::small_);
			// else dprint(self.classname);
		}
	}
	else
	{
		bi::dprint (self->classname);
		// dprint("\n");
	}
	bi::dprint (qstr::nl_4);
	// };
}

// ad/ad_chaosmode.qc:2064
float ad_rnd_fetchrange (glm::vec3 ad_rndvec, float ad_rndno)
{
	const FnFrame frame (fnum::ad_rnd_fetchrange);
	// if (ad_rndno < ad_rndvec_x) return 1;
	if (ad_rndno < ad_rndvec.x)
	{
		return 1.0f;
	}
	// else if (ad_rndno < ad_rndvec_y) return 2;
	if (ad_rndno < ad_rndvec.y)
	{
		return 2.0f;
	}
	// else if (ad_rndno < ad_rndvec_z) return 3;
	if (ad_rndno < ad_rndvec.z)
	{
		return 3.0f;
	}
	// else return 4;
	return 4.0f;
}

// ad/ad_chaosmode.qc:2077
float ad_rnd_validaterange (float ad_rndno)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_validaterange);
	float ad_ret_val;
	// ad_ret_val = floor(ad_rndno);
	ad_ret_val = qbi::floor (ad_rndno);
	// while (ad_ret_val >= ad_RND_RETMAX) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_ret_val >= G->VR_SHOVE_MINSPEED_))
			break;
		// ad_ret_val = ad_ret_val - ad_RND_RETMAX;
		ad_ret_val = ad_ret_val - G->VR_SHOVE_MINSPEED_;
	}
	// }
	// if (ad_ret_val < 1) ad_ret_val = 1;
	if (ad_ret_val < 1.0f)
	{
		ad_ret_val = 1.0f;
	}
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2089
void ad_rnd_prevnumber (Ent self, glm::vec3 ad_rndvec, float ad_prevind)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_prevnumber);
	float ad_rndgroup, t0;
	// ad_rndgroup = ad_rnd_fetchrange(ad_rndvec, self.ad_randomized);
	ad_rndgroup = qc::ad_rnd_fetchrange (ad_rndvec, self->ad_randomized);
	// if (ad_randomprev[ad_prevind] > ad_RND_DUPOFFSET)
	qc::ArrayGet_ad_randomprev (ad_prevind);
	if (F (OFS_RETURN) > G->VR_GREN_BOUNCE_)
	{
		// ad_randomprev[ad_prevind] = ad_randomprev[ad_prevind] - ad_RND_DUPOFFSET;
		qc::ArrayGet_ad_randomprev (ad_prevind);
		qc::ArraySet_ad_randomprev (ad_prevind, F (OFS_RETURN) - G->VR_GREN_BOUNCE_);
	}
	// if (ad_randomprev[ad_prevind] == ad_rndgroup) {
	t0 = (qc::ArrayGet_ad_randomprev (ad_prevind), F (OFS_RETURN)) == ad_rndgroup;
	if (QI (t0))
	{
		// self.ad_randomized = self.ad_randomized + ad_RND_MIDDLE;
		self.set (&qfields::ad_randomized, self->ad_randomized + G->MG3_BASE_HEALTH_);
		// self.ad_randomized = ad_rnd_validaterange(self.ad_randomized);
		self.set (&qfields::ad_randomized, qc::ad_rnd_validaterange (self->ad_randomized));
		// ad_rndgroup = ad_RND_DUPOFFSET + ad_rnd_fetchrange(ad_rndvec, self.ad_randomized);
		F (OFS_RETURN) = qc::ad_rnd_fetchrange (ad_rndvec, self->ad_randomized);
		ad_rndgroup = G->VR_GREN_BOUNCE_ + F (OFS_RETURN);
	}
	// ad_randomprev[ad_prevind] = ad_rndgroup;
	qc::ArraySet_ad_randomprev (ad_prevind, ad_rndgroup);
	// };
}

// ad/ad_chaosmode.qc:2112
void ad_rnd_resethealth (Ent self, float ad_hpvalue)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_resethealth);
	// if (ad_randomflags & ad_RND_NORESETHP) return;
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVGRABBING_) != 0.0f)
	{
		return;
	}
	// else self.health = ad_hpvalue;
	self.set (&qfields::health, ad_hpvalue);
	// };
}

// ad/ad_chaosmode.qc:2119
void ad_rnd_resetspawnflags (Ent self)
{
	const FnFrame frame (fnum::ad_rnd_resetspawnflags);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & 2);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)2.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 4);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)4.0f);
	self.set (&qfields::spawnflags, t0);
	// };
}

// ad/ad_chaosmode.qc:2124
void ad_rnd_resetzombieflags (Ent self)
{
	const FnFrame frame (fnum::ad_rnd_resetzombieflags);
	float t0;
	// self.spawnflags = self.spawnflags - (self.spawnflags & 1);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)1.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 2);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)2.0f);
	self.set (&qfields::spawnflags, t0);
	// self.spawnflags = self.spawnflags - (self.spawnflags & 4);
	t0 = self->spawnflags - (float)((int)self->spawnflags & (int)4.0f);
	self.set (&qfields::spawnflags, t0);
	// };
}

// ad/ad_chaosmode.qc:2133
void ad_rnd_addpoison (Ent self, float ad_rndperc)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_addpoison);
	// if (ad_randomflags & ad_RND_NOPOISON) return;
	if ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_) != 0.0f)
	{
		return;
	}
	// if (ad_rndperc == 0) ad_rndperc = ad_RND_MIDDLE;
	if (ad_rndperc == 0.0f)
	{
		ad_rndperc = G->MG3_BASE_HEALTH_;
	}
	// if (self.ad_randompoison < ad_rndperc) self.ad_poisonous = ad_TRUE;
	if (self->ad_randompoison < ad_rndperc)
	{
		self.set (&qfields::ad_poisonous, G->TRUE_);
	}
	// };
}

// ad/ad_chaosmode.qc:2146
float ad_rnd_CheckNoQuickLoad ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckNoQuickLoad);
	// dprint("\b[RND_LOAD]\b Checking load exceptions!\n");
	bi::dprint (qstr::checking_load_exceptions_nl);
	// if (ad_check_customflags(ad_savegamechaos) == ad_FALSE) return ad_FALSE;
	F (OFS_RETURN) = qc::ad_check_customflags (G->ad_savegamechaos);
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return 0.0f;
	}
	// if (ad_skill < ad_SKILL_EVIL) return ad_FALSE;
	if (G->ad_skill < G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if (!(ad_savegamechaos & ad_RND_NOQUICKLOAD)) return ad_FALSE;
	if (!QI ((float)((int)G->ad_savegamechaos & (int)G->VR_HANDGUARD_MAIN_)))
	{
		return 0.0f;
	}
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_chaosmode.qc:2163
float ad_rnd_CheckSaveGameReboot ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_CheckSaveGameReboot);
	float ad_currentseed, ad_cleanflags, ad_cleansavegame;
	// if (deathmatch > 0) return ad_FALSE;
	if (G->deathmatch > 0.0f)
	{
		return 0.0f;
	}
	// ad_randomflags = cvar("scratch3");
	G->ad_randomflags = bi::cvar (qstr::scratch3);
	// ad_currentseed = cvar("scratch2");
	ad_currentseed = bi::cvar (qstr::scratch2);
	// ad_cleanflags = ad_clean_randflags(ad_randomflags);
	ad_cleanflags = qc::ad_clean_randflags (G->ad_randomflags);
	// ad_cleansavegame = ad_clean_randflags(ad_savegamechaos);
	ad_cleansavegame = qc::ad_clean_randflags (G->ad_savegamechaos);
	// if (ad_cleanflags == 0 && ad_cleansavegame == 0) {
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame == 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode Disabled!\n");
		bi::dprint (qstr::chaos_mode_disabled_nl);
		// return ad_FALSE;
		return 0.0f;
	}
	// else if (ad_cleanflags == 0 && ad_cleansavegame > 0) {
	if ((ad_cleanflags == 0.0f) && (ad_cleansavegame > 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode (");
		// dprint(ftos(ad_cleanflags)); dprint(") Save (");
		// dprint(ftos(ad_cleansavegame)); dprint(") Wrong!\n");
		game::dprint (qstr::chaos_mode, ad_cleanflags, qstr::save, ad_cleansavegame, qstr::wrong_nl);
		// cvar_set("scratch3", ftos(ad_cleansavegame));
		bi::cvar_set (qstr::scratch3, Str (QI (bi::ftos (ad_cleansavegame).bits ())));
		// cvar_set("scratch2", ftos(ad_savegameseed));
		bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_savegameseed).bits ())));
		// dprint("\b[RND_SYNC]\b Force Restart command!\n");
		bi::dprint (qstr::force_restart_command_nl);
		// return ad_TRUE;
		return G->TRUE_;
	}
	// else if (ad_cleanflags > 0 && ad_cleansavegame == 0) {
	if ((ad_cleanflags > 0.0f) && (ad_cleansavegame == 0.0f))
	{
		// dprint("\b[RND_SYNC]\b Chaos Mode (");
		// dprint(ftos(ad_cleanflags)); dprint(") Save (");
		// dprint(ftos(ad_cleansavegame)); dprint(") Wrong!\n");
		game::dprint (qstr::chaos_mode, ad_cleanflags, qstr::save, ad_cleansavegame, qstr::wrong_nl);
		// ad_savegamechaos = ad_cleanflags;
		G->ad_savegamechaos = ad_cleanflags;
		// ad_savegameseed = ad_currentseed;
		G->ad_savegameseed = ad_currentseed;
		// return ad_FALSE;
		return 0.0f;
	}
	// dprint("\b[RND_SYNC]\b Chaos (");
	// dprint(ftos(ad_randomflags)); dprint(") Save (");
	// dprint(ftos(ad_savegamechaos)); dprint(")\n");
	// dprint("\b[RND_SYNC]\b Seed (");
	// dprint(ftos(ad_currentseed)); dprint(") Save (");
	// dprint(ftos(ad_savegameseed));
	game::dprint (qstr::chaos,
	              G->ad_randomflags,
	              qstr::save,
	              G->ad_savegamechaos,
	              qstr::nl_2,
	              qstr::seed,
	              ad_currentseed,
	              qstr::save,
	              G->ad_savegameseed);
	// if (ad_currentseed == ad_savegameseed) {
	if (ad_currentseed == G->ad_savegameseed)
	{
		// dprint(")\n");
		bi::dprint (qstr::nl_2);
		// return ad_FALSE;
		return 0.0f;
	}
	// dprint(") Wrong!\n");
	bi::dprint (qstr::wrong_nl);
	// cvar_set("scratch2", ftos(ad_savegameseed));
	bi::cvar_set (qstr::scratch2, Str (QI (bi::ftos (G->ad_savegameseed).bits ())));
	// dprint("\b[RND_SYNC]\b Force Restart command!\n");
	bi::dprint (qstr::force_restart_command_nl);
	// return ad_TRUE;
	return G->TRUE_;
}

// ad/ad_chaosmode.qc:2240
float ad_simple_bitshift (float ad_number, float ad_exp)
{
	const FnFrame frame (fnum::ad_simple_bitshift);
	float ad_digit, ad_ret_val;
	// ad_digit = fabs(ad_exp);
	ad_digit = qbi::fabs (ad_exp);
	// ad_ret_val = ad_number;
	ad_ret_val = ad_number;
	// while (ad_digit > 0) {
	for (;;)
	{
		frame.loop ();
		if (!(ad_digit > 0.0f))
			break;
		// if (ad_ret_val <= 0) break;
		if (ad_ret_val <= 0.0f)
		{
			// return ad_ret_val;
			return ad_ret_val;
		}
		// if (ad_exp > 0) ad_ret_val = floor(ad_ret_val * 2);
		if (ad_exp > 0.0f)
		{
			ad_ret_val = qbi::floor (ad_ret_val * 2.0f);
			// else ad_ret_val = floor(ad_ret_val / 2);
		}
		else
		{
			ad_ret_val = qbi::floor (ad_ret_val / 2.0f);
			// ad_digit = ad_digit - 1;
		}
		ad_digit = ad_digit - 1.0f;
	}
	// }
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2260
glm::vec3 ad_magicshift (glm::vec3 ad_seedvec, float bitshift)
{
	const FnFrame frame (fnum::ad_magicshift);
	float t0;
	// if (bitshift > 0) {
	if (bitshift > 0.0f)
	{
		// while (bitshift --> 0) {
		for (;;)
		{
			frame.loop ();
			t0 = bitshift;
			bitshift = t0 + -1.0f;
			if (!(t0 > 0.0f))
			{
				return ad_seedvec;
			}
			// ad_seedvec_y = (ad_seedvec_y*2)&0xfffe;
			ad_seedvec.y = (float)((int)(ad_seedvec.y * 2.0f) & (int)65534.0f);
			// ad_seedvec_y |= (ad_seedvec_x/0x8000)&1;
			ad_seedvec.y = (float)((int)ad_seedvec.y | (int)(float)((int)(ad_seedvec.x / 32768.0f) & (int)1.0f));
			// ad_seedvec_x = (ad_seedvec_x*2)&0xfffe;
			ad_seedvec.x = (float)((int)(ad_seedvec.x * 2.0f) & (int)65534.0f);
		}
		// }
	}
	// bitshift *= -1;
	bitshift = bitshift * -1.0f;
	// while (bitshift --> 0) {
	for (;;)
	{
		frame.loop ();
		t0 = bitshift;
		bitshift = t0 + -1.0f;
		if (!(t0 > 0.0f))
			break;
		// ad_seedvec_x = (ad_seedvec_x/2)&0x7fff;
		ad_seedvec.x = (float)((int)(ad_seedvec.x / 2.0f) & (int)32767.0f);
		// ad_seedvec_x |= (ad_seedvec_y&1)*0x8000;
		ad_seedvec.x = (float)((int)ad_seedvec.x | (int)((float)((int)ad_seedvec.y & (int)1.0f) * 32768.0f));
		// ad_seedvec_y = (ad_seedvec_y/2)&0x7fff;
		ad_seedvec.y = (float)((int)(ad_seedvec.y / 2.0f) & (int)32767.0f);
	}
	// }
	// return ad_seedvec;
	return ad_seedvec;
}

// ad/ad_chaosmode.qc:2285
float ad_srandom (float ad_seedstart)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_srandom);
	float ad_ret_val;
	glm::vec3 ad_seedval = QV (77501); // (read before written on a path: the VM's slot)
	glm::vec3 v0, v1, v2, v3, v4, v5, v6, v7, v8;
	// if (ad_seedstart <= 0) ad_seedstart = 1;
	if (ad_seedstart <= 0.0f)
	{
		ad_seedstart = 1.0f;
	}
	// if (ad_seedstart > ad_RND_RANGEMAX) ad_seedstart = ad_RND_RANGEMAX;
	if (ad_seedstart > G->ad_RND_RANGEMAX)
	{
		ad_seedstart = G->ad_RND_RANGEMAX;
	}
	// ad_seedval_x = ad_seedstart & ad_RND_LOWMASK;
	ad_seedval.x = (float)((int)ad_seedstart & (int)G->GH_TAG_MAX_);
	// if (ad_seedstart < ad_RND_16BIT) ad_seedval_y = 0;
	if (ad_seedstart < G->SPAWNFLAG_SF_SILENT_WAKEUP_)
	{
		ad_seedval.y = 0.0f;
		// else ad_seedval_y = ad_simple_bitshift(ad_seedstart, -16);
	}
	else
	{
		ad_seedval.y = qc::ad_simple_bitshift (ad_seedstart, -16.0f);
		// if (ad_magicseed_x <= 0) ad_magicseed_x = ad_RND_MAGICA;
	}
	if (G->ad_magicseed_x <= 0.0f)
	{
		G->ad_magicseed_x = G->IID_HORN_OF_CONJURING_;
	}
	// if (ad_magicseed_y <= 0) ad_magicseed_y = ad_RND_MAGICB;
	if (G->ad_magicseed_y <= 0.0f)
	{
		G->ad_magicseed_y = G->ad_RND_MAGICB;
	}
	// if (ad_magicseed_z <= 0) ad_magicseed_z = ad_RND_MAGICC;
	if (G->ad_magicseed_z <= 0.0f)
	{
		G->ad_magicseed_z = G->AID_LAVA_NAILS_;
	}
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_x));
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_x);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	v0 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	v1 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v2.x = (float)((int)(float)((int)ad_seedval.x & (int)v0.x) | (int)(float)((int)F (OFS_RETURN) & (int)v1.x));
	v2.y = (float)((int)(float)((int)ad_seedval.y & (int)v0.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v1.y));
	v2.z = (float)((int)(float)((int)ad_seedval.z & (int)v0.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v1.z));
	ad_seedval = v2;
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_y));
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_y);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	v3 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	v4 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v5.x = (float)((int)(float)((int)ad_seedval.x & (int)v3.x) | (int)(float)((int)F (OFS_RETURN) & (int)v4.x));
	v5.y = (float)((int)(float)((int)ad_seedval.y & (int)v3.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v4.y));
	v5.z = (float)((int)(float)((int)ad_seedval.z & (int)v3.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v4.z));
	ad_seedval = v5;
	// ad_seedval ^= ad_magicshift(ad_seedval, rint(ad_magicseed_z));
	F (OFS_RETURN) = qbi::rint (G->ad_magicseed_z);
	QSETV (OFS_RETURN, qc::ad_magicshift (ad_seedval, F (OFS_RETURN)));
	v6 = glm::vec3 (-1.0f, -1.0f, -1.0f) - QV (OFS_RETURN);
	v7 = glm::vec3 (-1.0f, -1.0f, -1.0f) - ad_seedval;
	v8.x = (float)((int)(float)((int)ad_seedval.x & (int)v6.x) | (int)(float)((int)F (OFS_RETURN) & (int)v7.x));
	v8.y = (float)((int)(float)((int)ad_seedval.y & (int)v6.y) | (int)(float)((int)F (OFS_RETURN + 1) & (int)v7.y));
	v8.z = (float)((int)(float)((int)ad_seedval.z & (int)v6.z) | (int)(float)((int)F (OFS_RETURN + 2) & (int)v7.z));
	ad_seedval = v8;
	// ad_ret_val = (ad_seedval_y / ad_RND_16BIT) + (ad_seedval_x / (ad_RND_16BIT*ad_RND_16BIT));
	ad_ret_val = (ad_seedval.y / G->SPAWNFLAG_SF_SILENT_WAKEUP_) + (ad_seedval.x / 4.2949673e+09f);
	// ad_ret_val = floor(ad_ret_val*100000);
	ad_ret_val = qbi::floor (ad_ret_val * 100000.0f);
	// ad_ret_val = ad_rnd_validaterange(ad_ret_val);
	ad_ret_val = qc::ad_rnd_validaterange (ad_ret_val);
	// return ad_ret_val;
	return ad_ret_val;
}

// ad/ad_chaosmode.qc:2325
void ad_rnd_ResetRandomSeed (Ent self, float ad_entrypoint)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_rnd_ResetRandomSeed);
	// if (deathmatch > 0) return;
	if (G->deathmatch > 0.0f)
	{
		return;
	}
	// if (ad_check_randflags() == ad_FALSE) return;
	F (OFS_RETURN) = qc::ad_check_randflags ();
	if (F (OFS_RETURN) == G->cVR_OffHand)
	{
		return;
	}
	// if (ad_entrypoint & ad_RND_ACTIVERESET) {
	if ((float)((int)ad_entrypoint & (int)G->SPAWNFLAG_SF_SILENT_WAKEUP_) != 0.0f)
	{
		// cvar_set("scratch2", "0");
		bi::cvar_set (qstr::scratch2, qstr::n0);
		// if (self.flags & ad_FL_CLIENT)
		if ((float)((int)self->flags & (int)G->FL_CLIENT_) != 0.0f)
		{
			// sprint (self, "\b[RND_RESET]\b Level Seed reset!\n");
			qc::sprint (self, qstr::level_seed_reset_nl);
			// else dprint ("\b[RND_RESET]\b Level Seed reset!\n");
			return;
		}
		bi::dprint (qstr::level_seed_reset_nl);
		// };
		return;
	}
	// else if (ad_entrypoint & ad_RND_NORESETCHLVL) {
	if ((float)((int)ad_entrypoint & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_) != 0.0f)
	{
		// if (!(ad_randomflags & ad_RND_NORESETCHLVL)) {
		if (!QI ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_MAINHAND_PREVRELOADFLICKING_)))
		{
			// cvar_set("scratch2", "0");
			bi::cvar_set (qstr::scratch2, qstr::n0);
			// dprint ("\b[RND_DEATH]\b Level Seed reset!\n");
			bi::dprint (qstr::level_seed_reset_nl_2);
			// else dprint ("\b[RND_CHGLVL]\b Level Seed not changed!\n");
			return;
		}
		bi::dprint (qstr::level_seed_not_changed_nl);
		// };
		return;
	}
	// else if (ad_entrypoint & ad_RND_NORESETDEATH) {
	if ((float)((int)ad_entrypoint & (int)G->QVR_VRBITS0_HANDSTRACKED_) != 0.0f)
	{
		// if (!(ad_randomflags & ad_RND_NORESETDEATH)) {
		if (!QI ((float)((int)G->ad_randomflags & (int)G->QVR_VRBITS0_HANDSTRACKED_)))
		{
			// cvar_set("scratch2", "0");
			bi::cvar_set (qstr::scratch2, qstr::n0);
			// dprint ("\b[RND_DEATH]\b Level Seed reset!\n");
			bi::dprint (qstr::level_seed_reset_nl_2);
			// };
			return;
		}
		// else dprint ("\b[RND_DEATH]\b Level Seed not changed!\n");
		bi::dprint (qstr::level_seed_not_changed_nl_2);
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_ad_randomseed ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_randomseed (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_ad_randomseed ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_randomseed (F (OFS_PARM0));
}
void ArrayGet_ad_randomprev ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_ad_randomprev (F (OFS_PARM0));
}
void ArraySet_ad_randomprev ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_ad_randomprev (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_rnd_cachesounds ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_cachesounds ();
	QCPP_DONEG ();
}
void ad_rnd_playsurprise ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_playsurprise (Ent (I (OFS_PARM0)), Str (I (OFS_PARM1)));
	QCPP_DONEG ();
}
void ad_rnd_checkseedrange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_checkseedrange (F (OFS_PARM0));
}
void ad_set_randflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_set_randflags (F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_disable_randflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_disable_randflags ();
	QCPP_DONEG ();
}
void ad_check_randflags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_randflags ();
}
void ad_check_customflags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_check_customflags (F (OFS_PARM0));
}
void ad_clean_randflags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_clean_randflags (F (OFS_PARM0));
}
void ad_read_randflags ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_read_randflags ();
}
void ad_displaycenter_randomseed ()
{
	float* const qg = qcvm->globals;
	qc::ad_displaycenter_randomseed (game::self ());
	QCPP_DONEG ();
}
void ad_warning_chaosmode ()
{
	float* const qg = qcvm->globals;
	qc::ad_warning_chaosmode (game::self ());
	QCPP_DONEG ();
}
void ad_displaydebug_randflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_displaydebug_randflags (game::self ());
	QCPP_DONEG ();
}
void ad_displaydebug_weaponupgrades ()
{
	float* const qg = qcvm->globals;
	qc::ad_displaydebug_weaponupgrades (game::self ());
	QCPP_DONEG ();
}
void ad_generate_randomseed ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_generate_randomseed ();
}
void ad_setup_randomseed ()
{
	float* const qg = qcvm->globals;
	qc::ad_setup_randomseed ();
	QCPP_DONEG ();
}
void ad_fetch_randomnumber ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_fetch_randomnumber (F (OFS_PARM0));
}
void ad_rnd_generateseeds ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_generateseeds (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_monster_checkrandomizer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_monster_checkrandomizer ();
}
void ad_health_checkrandomizer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_health_checkrandomizer ();
}
void ad_ammo_checkrandomizer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_ammo_checkrandomizer (game::self ());
}
void ad_armour_checkrandomizer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_armour_checkrandomizer ();
}
void ad_artifact_checkrandomizer ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_artifact_checkrandomizer ();
}
void ad_rnd_dogfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_dogfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_fishfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_fishfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_armyfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_armyfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_zombiefamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_zombiefamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_knightfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_knightfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_enforcerfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_enforcerfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_wizardfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_wizardfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_tarbabyfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_tarbabyfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_ogrefamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_ogrefamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_hknightfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_hknightfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_demonfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_demonfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_shalrathfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_shalrathfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_shamblerfamily ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_shamblerfamily (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_bboxspawns ()
{
	qc::ad_rnd_bboxspawns (game::self ());
}
void ad_rnd_familyspawns ()
{
	qc::ad_rnd_familyspawns (game::self ());
}
void ad_monster_gibrandomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_monster_gibrandomizer ();
	QCPP_DONEG ();
}
void ad_ammo_touchrandomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_ammo_touchrandomizer ();
	QCPP_DONEG ();
}
void ad_health_touchrandomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_health_touchrandomizer (game::self ());
	QCPP_DONEG ();
}
void ad_armour_touchrandomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_armour_touchrandomizer (game::self ());
	QCPP_DONEG ();
}
void ad_artifact_touchrandomizer ()
{
	float* const qg = qcvm->globals;
	qc::ad_artifact_touchrandomizer (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_upgwpnmax_shadowaxe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_upgwpnmax_shadowaxe ();
}
void ad_rnd_upgwpnmax_widowmaker ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_upgwpnmax_widowmaker ();
}
void ad_rnd_upgwpnmax_plasmagun ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_upgwpnmax_plasmagun ();
}
void ad_rnd_displaydebug ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_displaydebug (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_fetchrange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_fetchrange (QV (OFS_PARM0), F (OFS_PARM1));
}
void ad_rnd_validaterange ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_validaterange (F (OFS_PARM0));
}
void ad_rnd_prevnumber ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_prevnumber (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ad_rnd_resethealth ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_resethealth (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_rnd_resetspawnflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_resetspawnflags (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_resetzombieflags ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_resetzombieflags (game::self ());
	QCPP_DONEG ();
}
void ad_rnd_addpoison ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_addpoison (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
void ad_rnd_CheckNoQuickLoad ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_CheckNoQuickLoad ();
}
void ad_rnd_CheckSaveGameReboot ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_rnd_CheckSaveGameReboot ();
}
void ad_simple_bitshift ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_simple_bitshift (F (OFS_PARM0), F (OFS_PARM1));
}
void ad_magicshift ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::ad_magicshift (QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void ad_srandom ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::ad_srandom (F (OFS_PARM0));
}
void ad_rnd_ResetRandomSeed ()
{
	float* const qg = qcvm->globals;
	qc::ad_rnd_ResetRandomSeed (game::self (), F (OFS_PARM0));
	QCPP_DONEG ();
}
} // namespace qct
