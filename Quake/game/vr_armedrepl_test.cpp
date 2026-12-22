// vr_armedrepl_test.cpp -- the game code of QuakeC's vr_armedrepl_test.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
// A test file: built only with the tests (QVR_TESTS: not in a release, QVR_NO_TESTS).
#include "game_rt.h"
#include "decls/vr.h"
#include "decls/combat.h"
#include "decls/orig_mon_enforcer.h"
#include "decls/orig_mon_soldier.h"
#include "decls/vr_ad.h"
#include "decls/vr_armedgrunt.h"
#include "decls/vr_wpnholster.h"
#include "gview/vr_armedrepl_test.h"
#include "game_fields.h"
#include "game_ent.h"

#ifdef QVR_TESTS

namespace
{
namespace g
{
constexpr int vr_agrt_keep = 45226;
constexpr int vr_agrt_res = 45267;
} // namespace g
namespace fld
{
constexpr int angles_y = 20;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int VR_AGRT_CvarName = 21317;
constexpr int VR_AGRT_Save = 21318;
constexpr int VR_AGRT_Restore = 21319;
constexpr int VR_AGRT_Set = 21320;
constexpr int VR_AGRT_Roll = 21321;
constexpr int VR_AGRT_Share = 21322;
constexpr int VR_AGRT_Own = 21323;
constexpr int VR_AGRT_Make = 21324;
constexpr int VR_AGRT_Ahead = 21325;
constexpr int VR_AGRT_Remove = 21326;
constexpr int VR_AGRT_Stats = 21327;
constexpr int VR_AGRT_Clear = 21328;
constexpr int VR_AGRT_Shots = 21329;
constexpr int VR_AGRT_CountDrops = 21330;
constexpr int VR_AGRT_Balance = 21331;
constexpr int VR_AGRT_StepCheck = 21332;
constexpr int VR_AGRT_OnAxe = 21333;
constexpr int VR_AGRT_GunAxe = 21334;
constexpr int VR_AGRT_Census = 21335;
constexpr int VR_AGRT_Frame = 21336;
constexpr int VR_AGRT_Begin = 21337;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm balance_s_damage_a_second_within {74117}; // "balance %s: damage a second within 25%%"
constexpr game::StrImm balance_s_damage_a_shot_accuracy {74119}; // "balance %s: damage a shot (accuracy) within 20%%"
constexpr game::StrImm balance_s_replaced_g_shots_2f {74114}; // "balance %s replaced: %g shots (%.2f/s), %g damage events,..."
constexpr game::StrImm balance_s_shots_a_second_within {74118}; // "balance %s: shots a second within 25%%"
constexpr game::StrImm balance_s_vanilla_g_shots_2f {74113}; // "balance %s vanilla: %g shots (%.2f/s), %g damage events, ..."
constexpr game::StrImm bounds_check_failed_0_g_g {76598}; // "bounds check failed (0 <= %g < %g is false)\n"
constexpr game::StrImm bounds_check_failed_nl {76599}; // "bounds check failed\n"
constexpr game::StrImm carried {74126}; // "carried"
constexpr game::StrImm common_0_3_easy_x0_5 {74081}; // "common 0.3, easy (x0.5)"
constexpr game::StrImm common_0_3_hard_x1_5 {74082}; // "common 0.3, hard (x1.5), enforcer"
constexpr game::StrImm common_0_3_nightmare_x2 {74085}; // "common 0.3, nightmare (x2)"
constexpr game::StrImm common_0_3_normal {74080}; // "common 0.3, normal"
constexpr game::StrImm common_1_uncommon_1_capped_common {74094}; // "common 1 + uncommon 1 (capped): common"
constexpr game::StrImm common_1_uncommon_1_capped_its {74093}; // "common 1 + uncommon 1 (capped): its own gun"
constexpr game::StrImm determinism_the_same_seeds_twice_g {74105}; // "determinism: the same seeds twice: %g, %g"
constexpr game::StrImm drops_s_a_gun_from_each {74120}; // "drops %s: a gun from each, the same backpacks"
constexpr game::StrImm drops_s_no_extra_weapon_from {74121}; // "drops %s: no extra weapon from a replaced one, the vanill..."
constexpr game::StrImm drops_s_replaced_g_kills_guns {74116}; // "drops %s replaced (%g kills): guns %g, backpacks %g (ammo..."
constexpr game::StrImm drops_s_vanilla_g_kills_guns {74115}; // "drops %s vanilla (%g kills): guns %g, backpacks %g (ammo ..."
constexpr game::StrImm dual_0_5_common_guns {74095}; // "dual 0.5 (common guns)"
constexpr game::StrImm elsewhere {60456}; // "elsewhere"
constexpr game::StrImm empty {53425}; // ""
constexpr game::StrImm enforcer {55673}; // "enforcer"
constexpr game::StrImm grunt {55662}; // "grunt"
constexpr game::StrImm gun_and_a_melee_weapon_1 {74098}; // "gun and a melee weapon 1, grunt"
constexpr game::StrImm gun_and_a_melee_weapon_axe {74099}; // "gun and a melee weapon, axe 1 dagger 1: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_axe_2 {74100}; // "gun and a melee weapon, axe 3 dagger 1, enforcer: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_axe_3 {74103}; // "gun and a melee weapon, axe 0: daggers"
constexpr game::StrImm gun_and_a_melee_weapon_dagger {74102}; // "gun and a melee weapon, dagger 0: daggers"
constexpr game::StrImm gun_and_axe_0_4_enforcer {74096}; // "gun and axe 0.4, enforcer"
constexpr game::StrImm gun_and_axe_a_gun_lying {74130}; // "gun and axe: a gun lying near, taken up (%g pickups, %s a..."
constexpr game::StrImm gun_and_axe_at_range_the {74124}; // "gun and axe: at range, the gun fires (%g shots, the axe %s)"
constexpr game::StrImm gun_and_axe_backed_off_the {74128}; // "gun and axe: backed off, the gun again (%g shots, %g swit..."
constexpr game::StrImm gun_and_axe_held_in_their {74123}; // "gun and axe: held in their hands: the gun %.1f right of t..."
constexpr game::StrImm gun_and_axe_its_gun_spent {74129}; // "gun and axe: its gun spent, none near: the axe (%s, %g away)"
constexpr game::StrImm gun_and_axe_spawned_with_s {74122}; // "gun and axe: spawned with %s and %s"
constexpr game::StrImm gun_and_axe_up_close_the {74127}; // "gun and axe: up close, the axe swung (%g blows, %g switches)"
constexpr game::StrImm gun_and_dagger_at_range_the {74132}; // "gun and dagger: at range, the gun fires (%g shots, the da..."
constexpr game::StrImm gun_and_dagger_backed_off_the {74134}; // "gun and dagger: backed off, the gun again (%g shots, %g s..."
constexpr game::StrImm gun_and_dagger_spawned_with_s {74131}; // "gun and dagger: spawned with %s and %s"
constexpr game::StrImm gun_and_dagger_up_close_the {74133}; // "gun and dagger: up close, the dagger drawn and it hits (%..."
constexpr game::StrImm in_its_left_hand {74135}; // "in its left hand"
constexpr game::StrImm in_use {74125}; // "in use"
constexpr game::StrImm map_s_grunts_and_enforcers_g {74137}; // "map %s: grunts and enforcers %g, replaced %g: own gun %g,..."
constexpr game::StrImm map_s_killed_g_of_g {74139}; // "map %s: killed %g of %g"
constexpr game::StrImm map_s_loadouts_hash_g_map {74138}; // "map %s: loadouts hash %g (map seed %g)"
constexpr game::StrImm map_s_monsters_g_live_g {74136}; // "map %s: monsters %g, live %g (waiting %g), killed %g"
constexpr game::StrImm monster_army {53651}; // "monster_army"
constexpr game::StrImm monster_enforcer {53646}; // "monster_enforcer"
constexpr game::StrImm n0 {53525}; // "0"
constexpr game::StrImm n1 {54853}; // "1"
constexpr game::StrImm n3 {54890}; // "3"
constexpr game::StrImm n4 {54990}; // "4"
constexpr game::StrImm n7 {58852}; // "7"
constexpr game::StrImm nothing {54842}; // "nothing"
constexpr game::StrImm off_enforcer_its_own_gun {74079}; // "off, enforcer: its own gun"
constexpr game::StrImm off_grunt_its_own_gun {74078}; // "off, grunt: its own gun"
constexpr game::StrImm progs_backpack_mdl {54033}; // "progs/backpack.mdl"
constexpr game::StrImm rare_0_5_any_map {74092}; // "rare 0.5, any map"
constexpr game::StrImm rare_0_5_on_s_map {74091}; // "rare 0.5 on %s (map index %g, from 4)"
constexpr game::StrImm spawns_16_with_a_gun_and {74104}; // "spawns: 16 with a gun and a melee weapon: %g axes, %g dag..."
constexpr game::StrImm spawns_g_of_12_armed_replacements {74107}; // "spawns: %g of 12 armed replacements, %g with their own gun"
constexpr game::StrImm spawns_off_a_grunt_as_it {74109}; // "spawns: off, a grunt as it was"
constexpr game::StrImm spawns_the_same_spots_twice_the {74108}; // "spawns: the same spots twice, the same loadouts (%g, %g)"
constexpr game::StrImm spawns_vr_test_spawn_0_with {74110}; // "spawns: vr_test_spawn 0 with replacements on, a plain gru..."
constexpr game::StrImm stats_s_g_of_g_3f {74077}; // "stats %s: %g of %g (%.3f, want %.2f..%.2f)"
constexpr game::StrImm thrown_weapon {53762}; // "thrown_weapon"
constexpr game::StrImm uncommon_0_5_none_owned {74087}; // "uncommon 0.5, none owned"
constexpr game::StrImm uncommon_0_5_none_owned_no {74088}; // "uncommon 0.5, none owned: no super shotgun"
constexpr game::StrImm uncommon_0_5_the_super_shotgun {74089}; // "uncommon 0.5, the super shotgun owned"
constexpr game::StrImm uncommon_0_5_the_super_shotgun_2 {74090}; // "uncommon 0.5, the super shotgun owned: all super shotguns"
constexpr game::StrImm vr_agrunt_range {51362}; // "vr_agrunt_range"
constexpr game::StrImm vr_agrunt_repl {51372}; // "vr_agrunt_repl"
constexpr game::StrImm vr_agrunt_repl_common {51374}; // "vr_agrunt_repl_common"
constexpr game::StrImm vr_agrunt_repl_dual {51377}; // "vr_agrunt_repl_dual"
constexpr game::StrImm vr_agrunt_repl_gunaxe {51378}; // "vr_agrunt_repl_gunaxe"
constexpr game::StrImm vr_agrunt_repl_id {51379}; // "vr_agrunt_repl_id"
constexpr game::StrImm vr_agrunt_repl_rare {51381}; // "vr_agrunt_repl_rare"
constexpr game::StrImm vr_agrunt_repl_rare_map {51382}; // "vr_agrunt_repl_rare_map"
constexpr game::StrImm vr_agrunt_repl_seed {51383}; // "vr_agrunt_repl_seed"
constexpr game::StrImm vr_agrunt_repl_seed_7_shuffles {74106}; // "vr_agrunt_repl_seed 7 shuffles them: %g"
constexpr game::StrImm vr_agrunt_repl_uncommon {51388}; // "vr_agrunt_repl_uncommon"
constexpr game::StrImm vr_agrunt_test {51441}; // "vr_agrunt_test"
constexpr game::StrImm vr_agrunt_w_axe {51497}; // "vr_agrunt_w_axe"
constexpr game::StrImm vr_agrunt_w_dagger {51500}; // "vr_agrunt_w_dagger"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::SelfScope;
using game::Str;
} // namespace

namespace qc
{

// vr_armedrepl_test.qc:24
void ArraySet_vr_agrt_keep (float indexs___, float value___)
{
	QCPP_ENTERF (25155);
	// float vr_agrt_keep[16];   // the settings put back at the end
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
						G->vr_agrt_keep[0] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 2.0f)
					{
						G->vr_agrt_keep[1] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 3.0f)
					{
						G->vr_agrt_keep[2] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 4.0f)
					{
						G->vr_agrt_keep[3] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 5.0f)
				{
					G->vr_agrt_keep[4] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 6.0f)
				{
					G->vr_agrt_keep[5] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 7.0f)
				{
					G->vr_agrt_keep[6] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 8.0f)
				{
					G->vr_agrt_keep[7] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 13.0f)
			{
				if (indexs___ < 9.0f)
				{
					G->vr_agrt_keep[8] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 10.0f)
				{
					G->vr_agrt_keep[9] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 11.0f)
				{
					G->vr_agrt_keep[10] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 12.0f)
				{
					G->vr_agrt_keep[11] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 13.0f)
			{
				G->vr_agrt_keep[12] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 14.0f)
			{
				G->vr_agrt_keep[13] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 15.0f)
			{
				G->vr_agrt_keep[14] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 16.0f)
			{
				G->vr_agrt_keep[15] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}

// vr_armedrepl_test.qc:24
void ArrayGet_vr_agrt_keep (float __indexg)
{
	QCPP_ENTERF (25156);
	// float vr_agrt_keep[16];   // the settings put back at the end
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 9.0f)
		{
			if (__indexg < 5.0f)
			{
				if (__indexg < 1.0f)
				{
					QCPP_RETURNG (g::vr_agrt_keep);
					return;
				}
				if (__indexg < 2.0f)
				{
					QCPP_RETURNG (g::vr_agrt_keep + 1);
					return;
				}
				if (__indexg < 3.0f)
				{
					QCPP_RETURNG (g::vr_agrt_keep + 2);
					return;
				}
				if (__indexg < 4.0f)
				{
					QCPP_RETURNG (g::vr_agrt_keep + 3);
					return;
				}
			}
			if (__indexg < 5.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 4);
				return;
			}
			if (__indexg < 6.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 5);
				return;
			}
			if (__indexg < 7.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 6);
				return;
			}
			if (__indexg < 8.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 7);
				return;
			}
		}
		if (__indexg < 13.0f)
		{
			if (__indexg < 9.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 8);
				return;
			}
			if (__indexg < 10.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 9);
				return;
			}
			if (__indexg < 11.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 10);
				return;
			}
			if (__indexg < 12.0f)
			{
				QCPP_RETURNG (g::vr_agrt_keep + 11);
				return;
			}
		}
		if (__indexg < 13.0f)
		{
			QCPP_RETURNG (g::vr_agrt_keep + 12);
			return;
		}
		if (__indexg < 14.0f)
		{
			QCPP_RETURNG (g::vr_agrt_keep + 13);
			return;
		}
		if (__indexg < 15.0f)
		{
			QCPP_RETURNG (g::vr_agrt_keep + 14);
			return;
		}
		if (__indexg < 16.0f)
		{
			QCPP_RETURNG (g::vr_agrt_keep + 15);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 16.0f));
	QCPP_RETURNG (g::vr_agrt_keep + 15);
	return;
}

// vr_armedrepl_test.qc:407
void ArrayGet_vr_agrt_res (float __indexg)
{
	QCPP_ENTERF (25157);
	// float vr_agrt_res[32];         // per case (kind * 2 + replaced): shots, hits, dmg, guns, packs, ammo, extra, n
	if (!(__indexg < 0.0f))
	{
		if (__indexg < 17.0f)
		{
			if (__indexg < 9.0f)
			{
				if (__indexg < 5.0f)
				{
					if (__indexg < 1.0f)
					{
						QCPP_RETURNG (g::vr_agrt_res);
						return;
					}
					if (__indexg < 2.0f)
					{
						QCPP_RETURNG (g::vr_agrt_res + 1);
						return;
					}
					if (__indexg < 3.0f)
					{
						QCPP_RETURNG (g::vr_agrt_res + 2);
						return;
					}
					if (__indexg < 4.0f)
					{
						QCPP_RETURNG (g::vr_agrt_res + 3);
						return;
					}
				}
				if (__indexg < 5.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 4);
					return;
				}
				if (__indexg < 6.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 5);
					return;
				}
				if (__indexg < 7.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 6);
					return;
				}
				if (__indexg < 8.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 7);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				if (__indexg < 9.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 8);
					return;
				}
				if (__indexg < 10.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 9);
					return;
				}
				if (__indexg < 11.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 10);
					return;
				}
				if (__indexg < 12.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 11);
					return;
				}
			}
			if (__indexg < 13.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 12);
				return;
			}
			if (__indexg < 14.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 13);
				return;
			}
			if (__indexg < 15.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 14);
				return;
			}
			if (__indexg < 16.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 15);
				return;
			}
		}
		if (__indexg < 25.0f)
		{
			if (__indexg < 21.0f)
			{
				if (__indexg < 17.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 16);
					return;
				}
				if (__indexg < 18.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 17);
					return;
				}
				if (__indexg < 19.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 18);
					return;
				}
				if (__indexg < 20.0f)
				{
					QCPP_RETURNG (g::vr_agrt_res + 19);
					return;
				}
			}
			if (__indexg < 21.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 20);
				return;
			}
			if (__indexg < 22.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 21);
				return;
			}
			if (__indexg < 23.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 22);
				return;
			}
			if (__indexg < 24.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 23);
				return;
			}
		}
		if (__indexg < 29.0f)
		{
			if (__indexg < 25.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 24);
				return;
			}
			if (__indexg < 26.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 25);
				return;
			}
			if (__indexg < 27.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 26);
				return;
			}
			if (__indexg < 28.0f)
			{
				QCPP_RETURNG (g::vr_agrt_res + 27);
				return;
			}
		}
		if (__indexg < 29.0f)
		{
			QCPP_RETURNG (g::vr_agrt_res + 28);
			return;
		}
		if (__indexg < 30.0f)
		{
			QCPP_RETURNG (g::vr_agrt_res + 29);
			return;
		}
		if (__indexg < 31.0f)
		{
			QCPP_RETURNG (g::vr_agrt_res + 30);
			return;
		}
		if (__indexg < 32.0f)
		{
			QCPP_RETURNG (g::vr_agrt_res + 31);
			return;
		}
	}
	bi::error (bi::sprintf (qstr::bounds_check_failed_0_g_g, __indexg, 32.0f));
	QCPP_RETURNG (g::vr_agrt_res + 31);
	return;
}

// vr_armedrepl_test.qc:407
void ArraySet_vr_agrt_res (float indexs___, float value___)
{
	QCPP_ENTERF (25158);
	// float vr_agrt_res[32];         // per case (kind * 2 + replaced): shots, hits, dmg, guns, packs, ammo, extra, n
	if (!(indexs___ < 0.0f))
	{
		if (!(indexs___ >= 32.0f))
		{
			if (indexs___ < 17.0f)
			{
				if (indexs___ < 9.0f)
				{
					if (indexs___ < 5.0f)
					{
						if (indexs___ < 1.0f)
						{
							G->vr_agrt_res[0] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 2.0f)
						{
							G->vr_agrt_res[1] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 3.0f)
						{
							G->vr_agrt_res[2] = value___;
							QCPP_LEAVE ();
							return;
						}
						if (indexs___ < 4.0f)
						{
							G->vr_agrt_res[3] = value___;
							QCPP_LEAVE ();
							return;
						}
					}
					if (indexs___ < 5.0f)
					{
						G->vr_agrt_res[4] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 6.0f)
					{
						G->vr_agrt_res[5] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 7.0f)
					{
						G->vr_agrt_res[6] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 8.0f)
					{
						G->vr_agrt_res[7] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					if (indexs___ < 9.0f)
					{
						G->vr_agrt_res[8] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 10.0f)
					{
						G->vr_agrt_res[9] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 11.0f)
					{
						G->vr_agrt_res[10] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 12.0f)
					{
						G->vr_agrt_res[11] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 13.0f)
				{
					G->vr_agrt_res[12] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 14.0f)
				{
					G->vr_agrt_res[13] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 15.0f)
				{
					G->vr_agrt_res[14] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 16.0f)
				{
					G->vr_agrt_res[15] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 25.0f)
			{
				if (indexs___ < 21.0f)
				{
					if (indexs___ < 17.0f)
					{
						G->vr_agrt_res[16] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 18.0f)
					{
						G->vr_agrt_res[17] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 19.0f)
					{
						G->vr_agrt_res[18] = value___;
						QCPP_LEAVE ();
						return;
					}
					if (indexs___ < 20.0f)
					{
						G->vr_agrt_res[19] = value___;
						QCPP_LEAVE ();
						return;
					}
				}
				if (indexs___ < 21.0f)
				{
					G->vr_agrt_res[20] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 22.0f)
				{
					G->vr_agrt_res[21] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 23.0f)
				{
					G->vr_agrt_res[22] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 24.0f)
				{
					G->vr_agrt_res[23] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 29.0f)
			{
				if (indexs___ < 25.0f)
				{
					G->vr_agrt_res[24] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 26.0f)
				{
					G->vr_agrt_res[25] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 27.0f)
				{
					G->vr_agrt_res[26] = value___;
					QCPP_LEAVE ();
					return;
				}
				if (indexs___ < 28.0f)
				{
					G->vr_agrt_res[27] = value___;
					QCPP_LEAVE ();
					return;
				}
			}
			if (indexs___ < 29.0f)
			{
				G->vr_agrt_res[28] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 30.0f)
			{
				G->vr_agrt_res[29] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 31.0f)
			{
				G->vr_agrt_res[30] = value___;
				QCPP_LEAVE ();
				return;
			}
			if (indexs___ < 32.0f)
			{
				G->vr_agrt_res[31] = value___;
				QCPP_LEAVE ();
				return;
			}
		}
	}
	bi::error (qstr::bounds_check_failed_nl);
	QCPP_LEAVE ();
	return;
}


// vr_armedrepl_test.qc:28
Str VR_AGRT_CvarName (float i)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_CvarName);
	// if(i == 0) { return "vr_agrunt_repl"; }
	if (i == 0.0f)
	{
		return qstr::vr_agrunt_repl;
	}
	// if(i == 1) { return "vr_agrunt_repl_common"; }
	if (i == 1.0f)
	{
		return qstr::vr_agrunt_repl_common;
	}
	// if(i == 2) { return "vr_agrunt_repl_uncommon"; }
	if (i == 2.0f)
	{
		return qstr::vr_agrunt_repl_uncommon;
	}
	// if(i == 3) { return "vr_agrunt_repl_rare"; }
	if (i == 3.0f)
	{
		return qstr::vr_agrunt_repl_rare;
	}
	// if(i == 4) { return "vr_agrunt_repl_rare_map"; }
	if (i == 4.0f)
	{
		return qstr::vr_agrunt_repl_rare_map;
	}
	// if(i == 5) { return "vr_agrunt_repl_dual"; }
	if (i == 5.0f)
	{
		return qstr::vr_agrunt_repl_dual;
	}
	// if(i == 6) { return "vr_agrunt_repl_gunaxe"; }
	if (i == 6.0f)
	{
		return qstr::vr_agrunt_repl_gunaxe;
	}
	// if(i == 7) { return "vr_agrunt_repl_seed"; }
	if (i == 7.0f)
	{
		return qstr::vr_agrunt_repl_seed;
	}
	// if(i == 8) { return "vr_agrunt_repl_id"; }
	if (i == 8.0f)
	{
		return qstr::vr_agrunt_repl_id;
	}
	// if(i == 9) { return "vr_agrunt_w_axe"; }
	if (i == 9.0f)
	{
		return qstr::vr_agrunt_w_axe;
	}
	// if(i == 10) { return "vr_agrunt_w_dagger"; }
	if (i == 10.0f)
	{
		return qstr::vr_agrunt_w_dagger;
	}
	// return "";
	return qstr::empty;
}

// vr_armedrepl_test.qc:45
void VR_AGRT_Save ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Save);
	float i;
	// for(i = 0; i < VR_AGRT_NCVARS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_WETSUIT_))
			break;
		// vr_agrt_keep[i] = cvar(VR_AGRT_CvarName(i));
		qc::ArraySet_vr_agrt_keep (i, bi::cvar (Str (QI (qc::VR_AGRT_CvarName (i).bits ()))));
		// }
		i = i + 1.0f;
	}
	// vr_agrt_skill = skill;
	G->vr_agrt_skill = G->skill;
	// };
}

// vr_armedrepl_test.qc:55
void VR_AGRT_Restore ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Restore);
	float i, t0;
	// for(i = 0; i < VR_AGRT_NCVARS; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < G->IID_WETSUIT_))
			break;
		// cvar_set(VR_AGRT_CvarName(i), ftos(vr_agrt_keep[i]));
		I (OFS_RETURN) = qc::VR_AGRT_CvarName (i).id ();
		t0 = F (OFS_RETURN);
		bi::cvar_set (Str (QI (t0)), Str (QI (bi::ftos ((qc::ArrayGet_vr_agrt_keep (i), F (OFS_RETURN))).bits ())));
		// }
		i = i + 1.0f;
	}
	// skill = vr_agrt_skill;
	G->skill = G->vr_agrt_skill;
	// };
}

// vr_armedrepl_test.qc:66
void VR_AGRT_Set (float common, float uncommon, float rare, float dual, float gunaxe)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Set);
	// cvar_set("vr_agrunt_repl", "1");
	bi::cvar_set (qstr::vr_agrunt_repl, qstr::n1);
	// cvar_set("vr_agrunt_repl_id", "1");
	bi::cvar_set (qstr::vr_agrunt_repl_id, qstr::n1);
	// cvar_set("vr_agrunt_repl_common", ftos(common));
	bi::cvar_set (qstr::vr_agrunt_repl_common, Str (QI (bi::ftos (common).bits ())));
	// cvar_set("vr_agrunt_repl_uncommon", ftos(uncommon));
	bi::cvar_set (qstr::vr_agrunt_repl_uncommon, Str (QI (bi::ftos (uncommon).bits ())));
	// cvar_set("vr_agrunt_repl_rare", ftos(rare));
	bi::cvar_set (qstr::vr_agrunt_repl_rare, Str (QI (bi::ftos (rare).bits ())));
	// cvar_set("vr_agrunt_repl_dual", ftos(dual));
	bi::cvar_set (qstr::vr_agrunt_repl_dual, Str (QI (bi::ftos (dual).bits ())));
	// cvar_set("vr_agrunt_repl_gunaxe", ftos(gunaxe));
	bi::cvar_set (qstr::vr_agrunt_repl_gunaxe, Str (QI (bi::ftos (gunaxe).bits ())));
	// cvar_set("vr_agrunt_repl_rare_map", "4");
	bi::cvar_set (qstr::vr_agrunt_repl_rare_map, qstr::n4);
	// cvar_set("vr_agrunt_repl_seed", "0");
	bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n0);
	// };
}

// vr_armedrepl_test.qc:92
void VR_AGRT_Roll (float kind, float n, float base)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Roll);
	float i;
	glm::vec3 s;
	// vr_agrt_n = n;
	G->vr_agrt_n = n;
	// vr_agrt_native = 0;
	G->vr_agrt_native = 0.0f;
	// vr_agrt_t1 = 0;
	G->vr_agrt_t1 = 0.0f;
	// vr_agrt_t2 = 0;
	G->vr_agrt_t2 = 0.0f;
	// vr_agrt_t3 = 0;
	G->vr_agrt_t3 = 0.0f;
	// vr_agrt_dual = 0;
	G->vr_agrt_dual = 0.0f;
	// vr_agrt_gunaxe = 0;
	G->vr_agrt_gunaxe = 0.0f;
	// vr_agrt_gundagger = 0;
	G->vr_agrt_gundagger = 0.0f;
	// vr_agrt_ssg = 0;
	G->vr_agrt_ssg = 0.0f;
	// vr_agrt_hash = 0;
	G->vr_agrt_hash = 0.0f;
	// for(i = 0; i < n; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < n))
			break;
		// s_x = VR_AGR_Mod((base + i) * 37 + 11, 30011);
		s.x = qc::VR_AGR_Mod (((base + i) * 37.0f) + 11.0f, 30011.0f);
		// s_y = VR_AGR_Mod((base + i) * 101 + 5, 30011);
		s.y = qc::VR_AGR_Mod (((base + i) * 101.0f) + 5.0f, 30011.0f);
		// s_z = kind + 1;
		s.z = kind + 1.0f;
		// VR_AGR_Pick(kind, s);
		qc::VR_AGR_Pick (kind, s);
		// if(vr_agr_tier == 0) { vr_agrt_native = vr_agrt_native + 1; }
		if (G->vr_agr_tier == 0.0f)
		{
			G->vr_agrt_native = G->vr_agrt_native + 1.0f;
		}
		// if(vr_agr_tier == 1) { vr_agrt_t1 = vr_agrt_t1 + 1; }
		if (G->vr_agr_tier == 1.0f)
		{
			G->vr_agrt_t1 = G->vr_agrt_t1 + 1.0f;
		}
		// if(vr_agr_tier == 2) { vr_agrt_t2 = vr_agrt_t2 + 1; }
		if (G->vr_agr_tier == 2.0f)
		{
			G->vr_agrt_t2 = G->vr_agrt_t2 + 1.0f;
		}
		// if(vr_agr_tier == 3) { vr_agrt_t3 = vr_agrt_t3 + 1; }
		if (G->vr_agr_tier == 3.0f)
		{
			G->vr_agrt_t3 = G->vr_agrt_t3 + 1.0f;
		}
		// if(vr_agr_code2 > 0 && !vr_agr_gunaxe) { vr_agrt_dual = vr_agrt_dual + 1; }
		if ((G->vr_agr_code2 > 0.0f) && (!G->vr_agr_gunaxe))
		{
			G->vr_agrt_dual = G->vr_agrt_dual + 1.0f;
		}
		// if(vr_agr_gunaxe) { vr_agrt_gunaxe = vr_agrt_gunaxe + 1; }
		if (G->vr_agr_gunaxe != 0.0f)
		{
			G->vr_agrt_gunaxe = G->vr_agrt_gunaxe + 1.0f;
		}
		// if(vr_agr_gunaxe && vr_agr_code2 == VR_AG_CODE_DAGGER) { vr_agrt_gundagger = vr_agrt_gundagger + 1; }
		if (G->vr_agr_gunaxe && (G->vr_agr_code2 == G->ad_PARTICLE_STYLE_MEGAH))
		{
			G->vr_agrt_gundagger = G->vr_agrt_gundagger + 1.0f;
		}
		// if(vr_agr_code == WID_SUPER_SHOTGUN || vr_agr_code2 == WID_SUPER_SHOTGUN) { vr_agrt_ssg = vr_agrt_ssg + 1; }
		if ((G->vr_agr_code == 5.0f) || (G->vr_agr_code2 == 5.0f))
		{
			G->vr_agrt_ssg = G->vr_agrt_ssg + 1.0f;
		}
		// vr_agrt_hash = VR_AGR_Mod(vr_agrt_hash * 7 + vr_agr_code * 3 + vr_agr_code2 + vr_agr_gunaxe, 30011);
		G->vr_agrt_hash = qc::VR_AGR_Mod ((((G->vr_agrt_hash * 7.0f) + (G->vr_agr_code * 3.0f)) + G->vr_agr_code2) +
		                                      G->vr_agr_gunaxe,
		                                  30011.0f);
		// }
		i = i + 1.0f;
	}
	// };
}

// vr_armedrepl_test.qc:125
void VR_AGRT_Share (Str what, float count, float lo, float hi)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Share);
	float f;
	// float f = count / max(1, vr_agrt_n);
	f = count / qbi::max_ (1.0f, G->vr_agrt_n);
	// VR_AGT_Check(sprintf("stats %s: %g of %g (%.3f, want %.2f..%.2f)", what, count, vr_agrt_n, f, lo, hi), f >= lo && f <= hi);
	bi::sprintf (qstr::stats_s_g_of_g_3f, what, count, G->vr_agrt_n, f, lo, hi);
	qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((f >= lo) && (f <= hi)));
	// };
}

// vr_armedrepl_test.qc:131
void VR_AGRT_Own (float wid, float has)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Own);
	// if(has)
	if (has != 0.0f)
	{
		// VR_WeaponUtil_EntAddWeapon(vr_agt_player, wid);
		qc::VR_WeaponUtil_EntAddWeapon (G->vr_agt_player, wid);
		// };
		return;
	}
	// VR_WeaponUtil_EntDelWeapon(vr_agt_player, wid);
	qc::VR_WeaponUtil_EntDelWeapon (G->vr_agt_player, wid);
	// };
}

// vr_armedrepl_test.qc:144
Ent VR_AGRT_Make (float kind, glm::vec3 at, float repl)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Make);
	int ternary, oldself, ternary_77506, g_;
	// cvar_set("vr_agrunt_repl", repl ? "1" : "0");
	if (repl != 0.0f)
	{
		ternary = qstr::n1.id ();
	}
	else
	{
		ternary = qstr::n0.id ();
	}
	bi::cvar_set (qstr::vr_agrunt_repl, Str (ternary));
	// entity oldself = self;
	oldself = G->self.ofs ();
	// self = spawn();
	G->self = Ent (bi::spawn ().ofs ());
	// self.classname = kind == VR_AM_ENFORCER ? "monster_enforcer" : "monster_army";
	if (kind == G->TRUE_)
	{
		ternary_77506 = qstr::monster_enforcer.id ();
	}
	else
	{
		ternary_77506 = qstr::monster_army.id ();
	}
	game::self ().set (&qfields::classname, game::Str (ternary_77506));
	// setorigin(self, at);
	bi::setorigin (G->self, at);
	// self.angles_y = vectoyaw(vr_agt_player.origin - at);
	bi::vectoyaw (E (G->vr_agt_player)->origin - at);
	QSETF (G->self, fld::angles_y, 748771, F (OFS_RETURN));
	// if(kind == VR_AM_ENFORCER) { monster_enforcer(); } else { monster_army(); }
	if (kind == G->TRUE_)
	{
		qc::monster_enforcer ();
	}
	else
	{
		qc::monster_army ();
		// entity g = self;
	}
	g_ = G->self.ofs ();
	// self = oldself;
	G->self = Ent (oldself);
	// return g;
	return Ent (g_);
}

// vr_armedrepl_test.qc:159
glm::vec3 VR_AGRT_Ahead (float fw, float side)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Ahead);
	glm::vec3 f, l;
	// makevectors(vr_agt_player.angles);
	bi::makevectors (E (G->vr_agt_player)->angles);
	// vector f = v_forward;
	f = G->v_forward;
	// f_z = 0;
	f.z = 0.0f;
	// f = normalize(f);
	f = qbi::normalize (f);
	// vector l = '0 0 0';
	l = glm::vec3 (0.0f, 0.0f, 0.0f);
	// l_x = -f_y;
	l.x = 0.0f - f.y;
	// l_y = f_x;
	l.y = f.x;
	// return vr_agrt_home + f * fw + l * side;
	return (G->vr_agrt_home + (f * fw)) + (l * side);
}

// vr_armedrepl_test.qc:171
void VR_AGRT_Remove (Ent g_)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Remove);
	// if(g.vr_ag)
	if (E (g_)->vr_ag != 0.0f)
	{
		// VR_AGT_Remove(g);
		qc::VR_AGT_Remove (g_);
		// return;
		return;
	}
	// remove(g);
	bi::remove (g_);
	// };
}

// An armed grunt's reach for a weapon on the floor cut short (its think no longer the take's, as in pain): that weapon stays
// there and it keeps the one it held, whichever hand each is for (a gun and an axe, `melee`; two guns), and whether or not a
// blow on the weapons `swapped` the two in between.
static void VR_AGRT_ReachCut (bool melee, bool swapped, const char* what)
{
	QCPP_VM ();
	qc::VR_AGRT_Set (melee ? 0.0f : 1.0f, 0.0f, 0.0f, melee ? 0.0f : 1.0f, melee ? 1.0f : 0.0f);
	bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
	const Ent g_ = qc::VR_AGRT_Make (0.0f, qc::VR_AGRT_Ahead (200.0f, 0.0f), G->TRUE_);
	const Ent lying = qc::VR_AG_DropHeld (g_, glm::vec3 (0.0f)); // (its gun: the other one is its first now)
	const Ent gun = lying ? E (lying)->weaponinst : G->world;
	const Ent held = E (g_)->vr_ag_prop ? E (E (g_)->vr_ag_prop)->weaponinst : G->world;
	bool reached = false, kept = false;
	if (gun && held)
	{
		const SelfScope selfScope (g_);
		const auto think = E (g_)->think;
		g_.set (&qfields::think, G->vr_ag_takestep);
		g_.set (&qfields::vr_ag_seek, lying);
		qc::VR_AG_TakeBegin ();
		const Ent second = E (g_)->vr_ag_prop2;
		reached = second && E (second)->weaponinst == gun;
		if (swapped)
		{
			qc::VR_AG_Swap (g_);
		}
		g_.set (&qfields::think, think);
		qc::VR_AG_PlaceProp (g_, E (g_)->vr_ag_prop);
		const Ent left = E (g_)->vr_ag_prop;
		kept = left && !E (g_)->vr_ag_prop2 && E (left)->weaponinst == held;
	}
	qc::VR_AGT_Check (game::Str (PR_SetEngineString (what)), reached && kept ? 1.0f : 0.0f);
	for (Ent e = bi::nextent (G->world); e;)
	{
		const Ent next = bi::nextent (e);
		if (gun && E (e)->weaponinst == gun && QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
		{
			bi::remove (e);
		}
		e = next;
	}
	qc::VR_AGRT_Remove (g_);
}

// vr_armedrepl_test.qc:185
void VR_AGRT_Stats ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Stats);
	float n, st, wk, nax, ndg, bad, dg, ax, h1, k, sum1, sum2, armed, native, plain, pass, code, ternary, ternary_77520,
	    tplain, t0, t1;
	int wg, wb, g_, v, t;
	// float n = 500; // (each case a frame of its own: QuakeC's instruction budget)
	n = 500.0f;
	// float st = vr_agrt_step;
	st = G->vr_agrt_step;
	// vr_agrt_step = st + 1;
	G->vr_agrt_step = st + 1.0f;
	// skill = 1;
	G->skill = 1.0f;
	// if(st == 0)
	if (st == 0.0f)
	{
		// VR_AGRT_Save();
		qc::VR_AGRT_Save ();
		// vr_agrt_home = vr_agt_player.origin;
		G->vr_agrt_home = E (G->vr_agt_player)->origin;
		// VR_AGRT_Own(WID_SUPER_SHOTGUN, FALSE);
		qc::VR_AGRT_Own (5.0f, G->cVR_OffHand);
		// VR_AGRT_Own(WID_NAILGUN, FALSE);
		qc::VR_AGRT_Own (6.0f, G->cVR_OffHand);
		// VR_AGRT_Own(WID_SUPER_NAILGUN, FALSE);
		qc::VR_AGRT_Own (7.0f, G->cVR_OffHand);
		// VR_AGRT_Own(WID_ROCKET_LAUNCHER, FALSE);
		qc::VR_AGRT_Own (10.0f, G->cVR_OffHand);
		// VR_AGRT_Set(0, 0, 0, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("off, grunt: its own gun", vr_agrt_native, 1, 1);
		qc::VR_AGRT_Share (qstr::off_grunt_its_own_gun, G->vr_agrt_native, 1.0f, 1.0f);
		// VR_AGRT_Roll(1, n, 0);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		// VR_AGRT_Share("off, enforcer: its own gun", vr_agrt_native, 1, 1);
		qc::VR_AGRT_Share (qstr::off_enforcer_its_own_gun, G->vr_agrt_native, 1.0f, 1.0f);
		// return;
		return;
	}
	// if(st == 1)
	if (st == 1.0f)
	{
		// VR_AGRT_Set(0.3, 0, 0, 0, 0);
		qc::VR_AGRT_Set (0.300000012f, 0.0f, 0.0f, 0.0f, 0.0f);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("common 0.3, normal", vr_agrt_t1, 0.24, 0.36);
		qc::VR_AGRT_Share (qstr::common_0_3_normal, G->vr_agrt_t1, 0.239999995f, 0.360000014f);
		// return;
		return;
	}
	// if(st == 2)
	if (st == 2.0f)
	{
		// skill = 0;
		G->skill = 0.0f;
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("common 0.3, easy (x0.5)", vr_agrt_t1, 0.10, 0.20);
		qc::VR_AGRT_Share (qstr::common_0_3_easy_x0_5, G->vr_agrt_t1, 0.100000001f, 0.200000003f);
		// return;
		return;
	}
	// if(st == 3)
	if (st == 3.0f)
	{
		// skill = 2;
		G->skill = 2.0f;
		// VR_AGRT_Roll(1, n, 0);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		// VR_AGRT_Share("common 0.3, hard (x1.5), enforcer", vr_agrt_t1, 0.39, 0.51);
		qc::VR_AGRT_Share (qstr::common_0_3_hard_x1_5, G->vr_agrt_t1, 0.389999986f, 0.50999999f);
		// return;
		return;
	}
	// if(st == 4)
	if (st == 4.0f)
	{
		// skill = 3;
		G->skill = 3.0f;
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("common 0.3, nightmare (x2)", vr_agrt_t1, 0.53, 0.67);
		qc::VR_AGRT_Share (qstr::common_0_3_nightmare_x2, G->vr_agrt_t1, 0.529999971f, 0.670000017f);
		// return;
		return;
	}
	// if(st == 5)
	if (st == 5.0f)
	{
		// VR_AGRT_Set(0, 0.5, 0, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.5f, 0.0f, 0.0f, 0.0f);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("uncommon 0.5, none owned", vr_agrt_t2, 0, 0);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_none_owned, G->vr_agrt_t2, 0.0f, 0.0f);
		// VR_AGRT_Share("uncommon 0.5, none owned: no super shotgun", vr_agrt_ssg, 0, 0);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_none_owned_no, G->vr_agrt_ssg, 0.0f, 0.0f);
		// return;
		return;
	}
	// if(st == 6)
	if (st == 6.0f)
	{
		// VR_AGRT_Set(0, 0.5, 0, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.5f, 0.0f, 0.0f, 0.0f);
		// VR_AGRT_Own(WID_SUPER_SHOTGUN, TRUE);
		qc::VR_AGRT_Own (5.0f, G->TRUE_);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("uncommon 0.5, the super shotgun owned", vr_agrt_t2, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_the_super_shotgun, G->vr_agrt_t2, 0.430000007f, 0.569999993f);
		// VR_AGRT_Share("uncommon 0.5, the super shotgun owned: all super shotguns", vr_agrt_ssg, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::uncommon_0_5_the_super_shotgun_2, G->vr_agrt_ssg, 0.430000007f, 0.569999993f);
		// return;
		return;
	}
	// if(st == 7)
	if (st == 7.0f)
	{
		// VR_AGRT_Set(0, 0, 0.5, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.5f, 0.0f, 0.0f);
		// VR_AGRT_Own(WID_ROCKET_LAUNCHER, TRUE);
		qc::VR_AGRT_Own (10.0f, G->TRUE_);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share(sprintf("rare 0.5 on %s (map index %g, from 4)", mapname, VR_AGR_MapIndex()), vr_agrt_t3, 0, 0);
		F (OFS_RETURN) = qc::VR_AGR_MapIndex ();
		F (OFS_PARM0) = bi::sprintf (qstr::rare_0_5_on_s_map, G->mapname, F (OFS_RETURN)).bits ();
		F (OFS_PARM1) = G->vr_agrt_t3;
		F (OFS_PARM2) = 0.0f;
		F (OFS_PARM3) = 0.0f;
		QCPP_CALL (748980, 4, qct::VR_AGRT_Share);
		// return;
		return;
	}
	// if(st == 8)
	if (st == 8.0f)
	{
		// VR_AGRT_Set(0, 0, 0.5, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.5f, 0.0f, 0.0f);
		// cvar_set("vr_agrunt_repl_rare_map", "0");
		bi::cvar_set (qstr::vr_agrunt_repl_rare_map, qstr::n0);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("rare 0.5, any map", vr_agrt_t3, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::rare_0_5_any_map, G->vr_agrt_t3, 0.430000007f, 0.569999993f);
		// return;
		return;
	}
	// if(st == 9)
	if (st == 9.0f)
	{
		// VR_AGRT_Set(1, 1, 0, 0, 0);
		qc::VR_AGRT_Set (1.0f, 1.0f, 0.0f, 0.0f, 0.0f);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("common 1 + uncommon 1 (capped): its own gun", vr_agrt_native, 0, 0);
		qc::VR_AGRT_Share (qstr::common_1_uncommon_1_capped_its, G->vr_agrt_native, 0.0f, 0.0f);
		// VR_AGRT_Share("common 1 + uncommon 1 (capped): common", vr_agrt_t1, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::common_1_uncommon_1_capped_common, G->vr_agrt_t1, 0.430000007f, 0.569999993f);
		// return;
		return;
	}
	// if(st == 10)
	if (st == 10.0f)
	{
		// VR_AGRT_Set(1, 0, 0, 0.5, 0);
		qc::VR_AGRT_Set (1.0f, 0.0f, 0.0f, 0.5f, 0.0f);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("dual 0.5 (common guns)", vr_agrt_dual, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::dual_0_5_common_guns, G->vr_agrt_dual, 0.430000007f, 0.569999993f);
		// return;
		return;
	}
	// if(st == 11)
	if (st == 11.0f)
	{
		// VR_AGRT_Set(0, 0, 0, 0, 0.4);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.400000006f);
		// VR_AGRT_Roll(1, n, 0);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		// VR_AGRT_Share("gun and axe 0.4, enforcer", vr_agrt_gunaxe, 0.33, 0.47);
		qc::VR_AGRT_Share (qstr::gun_and_axe_0_4_enforcer, G->vr_agrt_gunaxe, 0.330000013f, 0.469999999f);
		// VR_AGRT_Set(0, 0, 0, 0, 1);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		// cvar_set("vr_agrunt_w_axe", "1");
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		// cvar_set("vr_agrunt_w_dagger", "1");
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
		// VR_AGRT_Roll(0, n, 0);
		qc::VR_AGRT_Roll (0.0f, n, 0.0f);
		// VR_AGRT_Share("gun and a melee weapon 1, grunt", vr_agrt_gunaxe, 1, 1);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_1, G->vr_agrt_gunaxe, 1.0f, 1.0f);
		// VR_AGRT_Share("gun and a melee weapon, axe 1 dagger 1: daggers", vr_agrt_gundagger, 0.43, 0.57);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe, G->vr_agrt_gundagger, 0.430000007f, 0.569999993f);
		// cvar_set("vr_agrunt_w_axe", "3");
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n3);
		// VR_AGRT_Roll(1, n, 0);
		qc::VR_AGRT_Roll (1.0f, n, 0.0f);
		// VR_AGRT_Share("gun and a melee weapon, axe 3 dagger 1, enforcer: daggers", vr_agrt_gundagger, 0.19, 0.31);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe_2, G->vr_agrt_gundagger, 0.189999998f, 0.310000002f);
		// return;
		return;
	}
	// if(st == 12)
	if (st == 12.0f)
	{
		// float nax = 0;
		nax = 0.0f;
		// float ndg = 0;
		ndg = 0.0f;
		// float bad = 0;
		bad = 0.0f;
		// VR_AGRT_Set(0, 0, 0, 0, 1);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		// cvar_set("vr_agrunt_w_axe", "1");
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		// cvar_set("vr_agrunt_w_dagger", "0");
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n0);
		// VR_AGRT_Roll(0, 200, 0);
		qc::VR_AGRT_Roll (0.0f, 200.0f, 0.0f);
		// VR_AGRT_Share("gun and a melee weapon, dagger 0: daggers", vr_agrt_gundagger, 0, 0);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_dagger, G->vr_agrt_gundagger, 0.0f, 0.0f);
		// cvar_set("vr_agrunt_w_axe", "0");
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n0);
		// cvar_set("vr_agrunt_w_dagger", "1");
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
		// VR_AGRT_Roll(1, 200, 0);
		qc::VR_AGRT_Roll (1.0f, 200.0f, 0.0f);
		// VR_AGRT_Share("gun and a melee weapon, axe 0: daggers", vr_agrt_gundagger, 1, 1);
		qc::VR_AGRT_Share (qstr::gun_and_a_melee_weapon_axe_3, G->vr_agrt_gundagger, 1.0f, 1.0f);
		// cvar_set("vr_agrunt_w_axe", "1");
		bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n1);
		// for(wk = 0; wk < 16; wk++)
		wk = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(wk < 16.0f))
				break;
			// entity wg = VR_AGRT_Make(wk & 1, VR_AGRT_Ahead(200 + floor(wk / 4) * 60, (wk & 3) * 60 - 90), TRUE);
			t0 = (float)((int)wk & (int)1.0f);
			t1 = qbi::floor (wk / 4.0f) * 60.0f;
			t1 = 200.0f + t1;
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (t1, ((float)((int)wk & (int)3.0f) * 60.0f) - 90.0f));
			wg = qc::VR_AGRT_Make (t0, QV (OFS_RETURN), G->TRUE_).ofs ();
			// entity wb = wg.vr_ag_prop2;
			wb = E (wg)->vr_ag_prop2.ofs ();
			// float dg = wb && wb.weapon == WID_SWORD && VR_ADMelee_Kind(wb.weaponflags) == VR_SWORDKIND_DAGGER;
			if (wb)
			{
				t0 = E (wb)->weapon == 13.0f;
			}
			t0 = QF (wb) && t0;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (wb)->weaponflags);
				t1 = F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
			}
			dg = t0 && t1;
			// float ax = wb && wb.weapon == WID_AXE;
			if (wb)
			{
				t0 = E (wb)->weapon == 2.0f;
			}
			ax = QF (wb) && t0;
			// nax = nax + ax;
			nax = nax + ax;
			// ndg = ndg + dg;
			ndg = ndg + dg;
			// bad = bad + (!wg.vr_ag_gunaxe || !wg.vr_ag_prop || wg.vr_ag_prop.vr_ag_left || !wb || !wb.vr_ag_left || !(ax || dg));
			t0 = !E (wg)->vr_ag_gunaxe;
			if (!QI (t0))
			{
				t1 = QCPP_ENOT (E (wg)->vr_ag_prop);
			}
			t0 = (t0 || t1) || E (E (wg)->vr_ag_prop)->vr_ag_left;
			t1 = QCPP_ENOT (wb);
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = !E (wb)->vr_ag_left;
			}
			t0 = t0 || t1;
			if (!QI (t0))
			{
				t1 = !(ax || dg);
			}
			bad = bad + (t0 || t1);
			// VR_AGRT_Remove(wg);
			qc::VR_AGRT_Remove (Ent (wg));
			// }
			wk = wk + 1.0f;
		}
		// nax, ndg, bad), nax >= 3 && ndg >= 3 && bad == 0);
		bi::sprintf (qstr::spawns_16_with_a_gun_and, nax, ndg, bad);
		t0 = (nax >= 3.0f) && (ndg >= 3.0f);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (t0 && (bad == 0.0f)));
		// return;
		return;
	}
	// if(st == 13)
	if (st == 13.0f)
	{
		// VR_AGRT_Set(0.3, 0.3, 0, 0.2, 0.2);
		qc::VR_AGRT_Set (0.300000012f, 0.300000012f, 0.0f, 0.200000003f, 0.200000003f);
		// VR_AGRT_Roll(0, 300, 5);
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		// float h1 = vr_agrt_hash;
		h1 = G->vr_agrt_hash;
		// VR_AGRT_Roll(0, 300, 5);
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		// VR_AGT_Check(sprintf("determinism: the same seeds twice: %g, %g", h1, vr_agrt_hash), h1 == vr_agrt_hash);
		bi::sprintf (qstr::determinism_the_same_seeds_twice_g, h1, G->vr_agrt_hash);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (h1 == G->vr_agrt_hash));
		// cvar_set("vr_agrunt_repl_seed", "7");
		bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n7);
		// VR_AGRT_Roll(0, 300, 5);
		qc::VR_AGRT_Roll (0.0f, 300.0f, 5.0f);
		// VR_AGT_Check(sprintf("vr_agrunt_repl_seed 7 shuffles them: %g", vr_agrt_hash), h1 != vr_agrt_hash);
		bi::sprintf (qstr::vr_agrunt_repl_seed_7_shuffles, G->vr_agrt_hash);
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float (h1 != G->vr_agrt_hash));
		// cvar_set("vr_agrunt_repl_seed", "0");
		bi::cvar_set (qstr::vr_agrunt_repl_seed, qstr::n0);
		// return;
		return;
	}
	// if(st == 14)
	if (st == 14.0f)
	{
		// VR_AGRT_Set(0.4, 0.3, 0, 0.2, 0.2);
		qc::VR_AGRT_Set (0.400000006f, 0.300000012f, 0.0f, 0.200000003f, 0.200000003f);
		// float sum1 = 0;
		sum1 = 0.0f;
		// float sum2 = 0;
		sum2 = 0.0f;
		// float armed = 0;
		armed = 0.0f;
		// float native = 0;
		native = 0.0f;
		// float plain = 0;
		plain = 0.0f;
		// for(pass = 0; pass < 2; pass++)
		pass = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(pass < 2.0f))
				break;
			// for(k = 0; k < 12; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 12.0f))
					break;
				// entity g = VR_AGRT_Make(k & 1, VR_AGRT_Ahead(200 + floor(k / 4) * 60, (k & 3) * 60 - 90), TRUE);
				t0 = (float)((int)k & (int)1.0f);
				t1 = qbi::floor (k / 4.0f) * 60.0f;
				QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (200.0f + t1, ((float)((int)k & (int)3.0f) * 60.0f) - 90.0f));
				g_ = qc::VR_AGRT_Make (t0, QV (OFS_RETURN), G->TRUE_).ofs ();
				// float code = (g.vr_ag_prop ? g.vr_ag_prop.weapon : -1) * 31 + (g.vr_ag_prop2 ? g.vr_ag_prop2.weapon : -1);
				if (E (g_)->vr_ag_prop)
				{
					ternary = E (E (g_)->vr_ag_prop)->weapon;
				}
				else
				{
					ternary = -1.0f;
				}
				t0 = ternary * 31.0f;
				if (E (g_)->vr_ag_prop2)
				{
					ternary_77520 = E (E (g_)->vr_ag_prop2)->weapon;
				}
				else
				{
					ternary_77520 = -1.0f;
				}
				code = t0 + ternary_77520;
				// if(pass == 0)
				if (pass == 0.0f)
				{
					// sum1 = VR_AGR_Mod(sum1 * 7 + code, 30011);
					sum1 = qc::VR_AGR_Mod ((sum1 * 7.0f) + code, 30011.0f);
					// armed = armed + (g.vr_ag && g.vr_agr);
					t0 = E (g_)->vr_ag;
					armed = armed + (t0 && E (g_)->vr_agr);
					// native = native + (g.vr_ag_prop.vr_ag_native || g.vr_ag_prop2.vr_ag_native);
					t0 = E (E (g_)->vr_ag_prop)->vr_ag_native;
					t1 = t0 != 0.0f;
					if (!QI (t1))
					{
						t1 = E (E (g_)->vr_ag_prop2)->vr_ag_native;
					}
					native = native + (t0 || t1);
					// else
					// sum2 = VR_AGR_Mod(sum2 * 7 + code, 30011);
				}
				else
				{
					sum2 = qc::VR_AGR_Mod ((sum2 * 7.0f) + code, 30011.0f);
					// VR_AGRT_Remove(g);
				}
				qc::VR_AGRT_Remove (Ent (g_));
				// }
				k = k + 1.0f;
			}
			// }
			pass = pass + 1.0f;
		}
		// entity v = VR_AGRT_Make(0, VR_AGRT_Ahead(200, 0), FALSE);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (200.0f, 0.0f));
		v = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), G->cVR_OffHand).ofs ();
		// plain = (!v.vr_ag) * (v.classname == "monster_army");
		plain = (!E (v)->vr_ag) * QCPP_SEQ (E (v)->classname, qstr::monster_army);
		// VR_AGRT_Remove(v);
		qc::VR_AGRT_Remove (Ent (v));
		// VR_AGT_Check(sprintf("spawns: %g of 12 armed replacements, %g with their own gun", armed, native), armed == 12 && native > 0 && native < 12);
		bi::sprintf (qstr::spawns_g_of_12_armed_replacements, armed, native);
		t1 = F (OFS_RETURN);
		t0 = (armed == 12.0f) && (native > 0.0f);
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && (native < 12.0f)));
		// VR_AGT_Check(sprintf("spawns: the same spots twice, the same loadouts (%g, %g)", sum1, sum2), sum1 == sum2);
		bi::sprintf (qstr::spawns_the_same_spots_twice_the, sum1, sum2);
		t0 = sum1 == sum2;
		qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), t0);
		// VR_AGT_Check("spawns: off, a grunt as it was", plain);
		qc::VR_AGT_Check (qstr::spawns_off_a_grunt_as_it, plain);
		// cvar_set("vr_agrunt_repl", "1");
		bi::cvar_set (qstr::vr_agrunt_repl, qstr::n1);
		// entity t = VR_Test_Spawn(world, 0, VR_AGRT_Ahead(200, 0), -1);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (200.0f, 0.0f));
		t = qc::VR_Test_Spawn (G->world, 0.0f, QV (OFS_RETURN), -1.0f).ofs ();
		// float tplain = t && !t.vr_ag && !t.vr_agr && t.classname == "monster_army";
		if (t)
		{
			t0 = !E (t)->vr_ag;
		}
		t0 = QF (t) && t0;
		if (QI (t0))
		{
			t1 = !E (t)->vr_agr;
		}
		tplain = (t0 && t1) && QCPP_SEQ (E (t)->classname, qstr::monster_army);
		// if(t) { VR_AGRT_Remove(t); }
		if (t)
		{
			qc::VR_AGRT_Remove (Ent (t));
		}
		// VR_AGT_Check(sprintf("spawns: vr_test_spawn 0 with replacements on, a plain grunt (%g), the hold back to %g", tplain, vr_agr_hold),
		// tplain && vr_agr_hold == 0);
		t0 = bi::sprintf (qstr::spawns_vr_test_spawn_0_with, tplain, G->vr_agr_hold).bits ();
		qc::VR_AGT_Check (Str (QI (t0)), float (tplain && (G->vr_agr_hold == 0.0f)));
		VR_AGRT_ReachCut (true, false, "a reach cut short: a gun-and-axe grunt keeps its axe, the gun stays on the floor");
		VR_AGRT_ReachCut (true, true, "a reach cut short after a blow swapped the two: the axe kept all the same");
		VR_AGRT_ReachCut (false, false, "a reach cut short: a two-gun grunt keeps the gun it held");
		VR_AGRT_ReachCut (false, true, "a reach cut short after a blow swapped the two: the gun it held kept all the same");
		// VR_AGRT_Restore();
		qc::VR_AGRT_Restore ();
		// cvar_set("vr_agrunt_test", "0");
		bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	}
	// };
}

// vr_armedrepl_test.qc:417
void VR_AGRT_Clear ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Clear);
	float t0;
	int e, next;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = nextent(e);
		next = bi::nextent (Ent (e)).ofs ();
		// if(e.vr_agrt_mark || e == vr_agrt_g)
		t0 = E (e)->vr_agrt_mark;
		if (t0 || (e == G->vr_agrt_g.ofs ()))
		{
			// VR_AGRT_Remove(e);
			qc::VR_AGRT_Remove (Ent (e));
		}
		// e = next;
		e = next;
	}
	// }
	// vr_agrt_g = world;
	G->vr_agrt_g = G->world;
	// };
}

// vr_armedrepl_test.qc:431
float VR_AGRT_Shots ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Shots);
	float ternary;
	// float() VR_AGRT_Shots = { return (vr_agrt_case >= 2) ? vr_agr_shots_enf : vr_agr_shots_grunt; };
	if (G->vr_agrt_case >= 2.0f)
	{
		ternary = G->vr_agr_shots_enf;
		return ternary;
	}
	ternary = G->vr_agr_shots_grunt;
	return ternary;
}

// vr_armedrepl_test.qc:435
void VR_AGRT_CountDrops (float c)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_CountDrops);
	float t1 = F (77506); // (read before written on a path: the VM's slot)
	float t2 = F (87718); // (read before written on a path: the VM's slot)
	float at, on, mine;
	int e, next, t0;
	// float at = max(0, c) * 8;
	at = qbi::max_ (0.0f, c) * 8.0f;
	// float on = c >= 0;
	on = c >= 0.0f;
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// while(e)
	for (;;)
	{
		frame.loop ();
		if (!e)
			break;
		// entity next = nextent(e);
		next = bi::nextent (Ent (e)).ofs ();
		// if(e.classname == "thrown_weapon")
		if (QCPP_SEQ (E (e)->classname, qstr::thrown_weapon))
		{
			// if(e.weapon == WID_GRUNTGUN || e.weapon == WID_ENFRIFLE)
			t0 = QI (E (e)->weapon == 15.0f);
			if (!t0)
			{
				t1 = E (e)->weapon == 16.0f;
			}
			if (QF (t0) || t1)
			{
				// vr_agrt_res[at + 3] = vr_agrt_res[at + 3] + on;
				t0 = QI (at + 3.0f);
				t1 = (qc::ArrayGet_vr_agrt_res (at + 3.0f), F (OFS_RETURN)) + on;
				qc::ArraySet_vr_agrt_res (QF (t0), t1);
				// else
				// vr_agrt_res[at + 6] = vr_agrt_res[at + 6] + on;
			}
			else
			{
				t0 = QI (at + 6.0f);
				t1 = (qc::ArrayGet_vr_agrt_res (at + 6.0f), F (OFS_RETURN)) + on;
				qc::ArraySet_vr_agrt_res (QF (t0), t1);
				// e.weaponinst = world;
			}
			Ent (e).set (&qfields::weaponinst, G->world);
			// remove(e);
			bi::remove (Ent (e));
			// else if(e.model == "progs/backpack.mdl" && (!on || e.vr_wp_state != VR_WP_WORN)) // (a dead grunt's worn pack: its loot)
		}
		else
		{
			// (an enforcer's is its own model since enfpack, 12-02: VR_WP_Model)
			t0 = QI (QCPP_SEQ (E (e)->model, qstr::progs_backpack_mdl) ||
			         QCPP_SEQ (E (e)->model, qc::VR_WP_Model (G->TRUE_)));
			if (t0)
			{
				t1 = !on;
				if (!QI (t1))
				{
					t2 = E (e)->vr_wp_state != G->TRUE_;
				}
				t1 = t1 || t2;
			}
			if (QF (t0) && t1)
			{
				// float mine = on && (!e.vr_wp_state || e.vr_wp_wearer.vr_agrt_mark);
				t0 = QI (on != 0.0f);
				if (t0)
				{
					t0 = QI (!E (e)->vr_wp_state);
					if (!t0)
					{
						t1 = E (E (e)->vr_wp_wearer)->vr_agrt_mark;
					}
					t0 = QI (QF (t0) || t1);
				}
				mine = on && QF (t0);
				// vr_agrt_res[at + 4] = vr_agrt_res[at + 4] + mine;
				t0 = QI (at + 4.0f);
				t1 = (qc::ArrayGet_vr_agrt_res (at + 4.0f), F (OFS_RETURN)) + mine;
				qc::ArraySet_vr_agrt_res (QF (t0), t1);
				// vr_agrt_res[at + 5] = vr_agrt_res[at + 5] + mine * (e.ammo_shells + e.ammo_cells + e.ammo_nails + e.ammo_rockets);
				t0 = QI (at + 5.0f);
				qc::ArrayGet_vr_agrt_res (at + 5.0f);
				t1 = E (e)->ammo_shells + E (e)->ammo_cells;
				t1 = t1 + E (e)->ammo_nails;
				t2 = E (e)->ammo_rockets;
				t1 = F (OFS_RETURN) + (mine * (t1 + t2));
				qc::ArraySet_vr_agrt_res (QF (t0), t1);
				// remove(e);
				bi::remove (Ent (e));
			}
			// e = next;
		}
		e = next;
	}
	// }
	// };
}

// vr_armedrepl_test.qc:469
void VR_AGRT_Balance ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Balance);
	float t1 = F (77520); // (read before written on a path: the VM's slot)
	float kind, repl, k, a, b, dpsA, dpsB, accA, accB, rateA, rateB, c, j, up, t0, t2;
	int pl, nm, ternary, g_, m, e;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// float kind = floor(vr_agrt_case / 2);
	kind = qbi::floor (G->vr_agrt_case / 2.0f);
	// float repl = vr_agrt_case - 2 * floor(vr_agrt_case / 2);
	t0 = 2.0f * qbi::floor (G->vr_agrt_case / 2.0f);
	repl = G->vr_agrt_case - t0;
	// if(vr_agrt_step == 0)
	if (G->vr_agrt_step == 0.0f)
	{
		// if(vr_agrt_case >= 4)
		if (G->vr_agrt_case >= 4.0f)
		{
			// for(k = 0; k < 2; k++)
			k = 0.0f;
			for (;;)
			{
				frame.loop ();
				if (!(k < 2.0f))
					break;
				// float a = k * 2;
				a = k * 2.0f;
				// float b = a + 1;
				b = a + 1.0f;
				// string nm = k ? "enforcer" : "grunt";
				if (k != 0.0f)
				{
					ternary = qstr::enforcer.id ();
				}
				else
				{
					ternary = qstr::grunt.id ();
				}
				nm = ternary;
				// float dpsA = vr_agrt_res[a * 8 + 2] / VR_AGRT_FIGHT;
				qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 2.0f);
				dpsA = F (OFS_RETURN) / G->MIN_CHARMER_DISTANCE_;
				// float dpsB = vr_agrt_res[b * 8 + 2] / VR_AGRT_FIGHT;
				qc::ArrayGet_vr_agrt_res ((b * 8.0f) + 2.0f);
				dpsB = F (OFS_RETURN) / G->MIN_CHARMER_DISTANCE_;
				// float accA = vr_agrt_res[a * 8 + 2] / max(1, vr_agrt_res[a * 8]); // (damage a shot: its accuracy; a hit may deal in parts)
				qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 2.0f);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_agrt_res (a * 8.0f);
				accA = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
				// float accB = vr_agrt_res[b * 8 + 2] / max(1, vr_agrt_res[b * 8]);
				qc::ArrayGet_vr_agrt_res ((b * 8.0f) + 2.0f);
				t0 = F (OFS_RETURN);
				qc::ArrayGet_vr_agrt_res (b * 8.0f);
				accB = t0 / qbi::max_ (1.0f, F (OFS_RETURN));
				// float rateA = vr_agrt_res[a * 8] / VR_AGRT_FIGHT;
				qc::ArrayGet_vr_agrt_res (a * 8.0f);
				rateA = F (OFS_RETURN) / G->MIN_CHARMER_DISTANCE_;
				// float rateB = vr_agrt_res[b * 8] / VR_AGRT_FIGHT;
				qc::ArrayGet_vr_agrt_res (b * 8.0f);
				rateB = F (OFS_RETURN) / G->MIN_CHARMER_DISTANCE_;
				// nm, vr_agrt_res[a * 8], rateA, vr_agrt_res[a * 8 + 1], accA, dpsA, vr_agrt_res[a * 8 + 7]));
				qc::ArrayGet_vr_agrt_res (a * 8.0f);
				F (OFS_PARM0) = (a * 8.0f) + 1.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749600, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (a * 8.0f) + 7.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (749604, 1, qct::ArrayGet_vr_agrt_res);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::balance_s_vanilla_g_shots_2f, nm, t0, rateA, t1, accA, dpsA, F (OFS_RETURN)).bits ())));
				// nm, vr_agrt_res[b * 8], rateB, vr_agrt_res[b * 8 + 1], accB, dpsB, vr_agrt_res[b * 8 + 7]));
				qc::ArrayGet_vr_agrt_res (b * 8.0f);
				F (OFS_PARM0) = (b * 8.0f) + 1.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749621, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (b * 8.0f) + 7.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (749625, 1, qct::ArrayGet_vr_agrt_res);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::balance_s_replaced_g_shots_2f, nm, t0, rateB, t1, accB, dpsB, F (OFS_RETURN)).bits ())));
				// nm, VR_AGRT_KILLS, vr_agrt_res[a * 8 + 3], vr_agrt_res[a * 8 + 4], vr_agrt_res[a * 8 + 5], vr_agrt_res[a * 8 + 6]));
				qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 3.0f);
				F (OFS_PARM0) = (a * 8.0f) + 4.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749643, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (a * 8.0f) + 5.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (749647, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (a * 8.0f) + 6.0f;
				t2 = F (OFS_RETURN);
				QCPP_CALL (749651, 1, qct::ArrayGet_vr_agrt_res);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::drops_s_vanilla_g_kills_guns, nm, G->IID_ANTIGRAV_, t0, t1, t2, F (OFS_RETURN)).bits ())));
				// nm, VR_AGRT_KILLS, vr_agrt_res[b * 8 + 3], vr_agrt_res[b * 8 + 4], vr_agrt_res[b * 8 + 5], vr_agrt_res[b * 8 + 6]));
				qc::ArrayGet_vr_agrt_res ((b * 8.0f) + 3.0f);
				F (OFS_PARM0) = (b * 8.0f) + 4.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749668, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (b * 8.0f) + 5.0f;
				t1 = F (OFS_RETURN);
				QCPP_CALL (749672, 1, qct::ArrayGet_vr_agrt_res);
				F (OFS_PARM0) = (b * 8.0f) + 6.0f;
				t2 = F (OFS_RETURN);
				QCPP_CALL (749676, 1, qct::ArrayGet_vr_agrt_res);
				qc::VR_AGT_Print (Str (QI (
				    bi::sprintf (qstr::drops_s_replaced_g_kills_guns, nm, G->IID_ANTIGRAV_, t0, t1, t2, F (OFS_RETURN))
				        .bits ())));
				// VR_AGT_Check(sprintf("balance %s: damage a second within 25%%", nm), fabs(dpsB - dpsA) <= 0.25 * max(0.1, dpsA));
				bi::sprintf (qstr::balance_s_damage_a_second_within, nm);
				t0 = F (OFS_RETURN);
				t1 = qbi::fabs (dpsB - dpsA);
				t2 = 0.25f * qbi::max_ (0.100000001f, dpsA);
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 <= t2));
				// VR_AGT_Check(sprintf("balance %s: shots a second within 25%%", nm), fabs(rateB - rateA) <= 0.25 * max(0.01, rateA));
				bi::sprintf (qstr::balance_s_shots_a_second_within, nm);
				t0 = F (OFS_RETURN);
				t1 = qbi::fabs (rateB - rateA);
				t2 = 0.25f * qbi::max_ (0.00999999978f, rateA);
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 <= t2));
				// VR_AGT_Check(sprintf("balance %s: damage a shot (accuracy) within 20%%", nm), fabs(accB - accA) <= 0.2 * max(0.1, accA));
				bi::sprintf (qstr::balance_s_damage_a_shot_accuracy, nm);
				t0 = F (OFS_RETURN);
				t1 = qbi::fabs (accB - accA);
				t2 = 0.200000003f * qbi::max_ (0.100000001f, accA);
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 <= t2));
				// VR_AGT_Check(sprintf("drops %s: a gun from each, the same backpacks", nm),
				bi::sprintf (qstr::drops_s_a_gun_from_each, nm);
				// vr_agrt_res[a * 8 + 3] == VR_AGRT_KILLS && vr_agrt_res[b * 8 + 3] == VR_AGRT_KILLS &&
				F (OFS_PARM0) = (a * 8.0f) + 3.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749738, 1, qct::ArrayGet_vr_agrt_res);
				t1 = F (OFS_RETURN) == G->IID_ANTIGRAV_;
				if (QI (t1))
				{
					qc::ArrayGet_vr_agrt_res ((b * 8.0f) + 3.0f);
					t2 = F (OFS_RETURN) == G->IID_ANTIGRAV_;
				}
				t1 = t1 && t2;
				if (QI (t1))
				{
					// vr_agrt_res[a * 8 + 4] == vr_agrt_res[b * 8 + 4] && vr_agrt_res[a * 8 + 5] == vr_agrt_res[b * 8 + 5]);
					qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 4.0f);
					F (OFS_PARM0) = (b * 8.0f) + 4.0f;
					t2 = F (OFS_RETURN);
					QCPP_CALL (749753, 1, qct::ArrayGet_vr_agrt_res);
					t2 = t2 == F (OFS_RETURN);
				}
				t1 = t1 && t2;
				if (QI (t1))
				{
					qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 5.0f);
					F (OFS_PARM0) = (b * 8.0f) + 5.0f;
					t2 = F (OFS_RETURN);
					QCPP_CALL (749763, 1, qct::ArrayGet_vr_agrt_res);
					t2 = t2 == F (OFS_RETURN);
				}
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
				// VR_AGT_Check(sprintf("drops %s: no extra weapon from a replaced one, the vanilla one's chance kept", nm),
				bi::sprintf (qstr::drops_s_no_extra_weapon_from, nm);
				// vr_agrt_res[b * 8 + 6] == 0 && vr_agrt_res[a * 8 + 6] > 0);
				F (OFS_PARM0) = (b * 8.0f) + 6.0f;
				t0 = F (OFS_RETURN);
				QCPP_CALL (749775, 1, qct::ArrayGet_vr_agrt_res);
				t1 = F (OFS_RETURN) == 0.0f;
				if (QI (t1))
				{
					t2 = (qc::ArrayGet_vr_agrt_res ((a * 8.0f) + 6.0f), F (OFS_RETURN)) > 0.0f;
				}
				qc::VR_AGT_Check (Str (QI (t0)), float (t1 && t2));
				// }
				k = k + 1.0f;
			}
			// VR_AGRT_Restore();
			qc::VR_AGRT_Restore ();
			// cvar_set("vr_agrunt_range", ftos(vr_agrt_range_keep));
			bi::cvar_set (qstr::vr_agrunt_range, Str (QI (bi::ftos (G->vr_agrt_range_keep).bits ())));
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
			// return;
			return;
		}
		// if(vr_agrt_case == 0)
		if (G->vr_agrt_case == 0.0f)
		{
			// VR_AGRT_Save();
			qc::VR_AGRT_Save ();
			// vr_agrt_range_keep = cvar_hget(cvarh_vr_agrunt_range);
			G->vr_agrt_range_keep = qbi::cvar_hget (G->cvarh_vr_agrunt_range);
			// cvar_set("vr_agrunt_range", "0");
			bi::cvar_set (qstr::vr_agrunt_range, qstr::n0);
			// vr_agrt_home = pl.origin;
			G->vr_agrt_home = E (pl)->origin;
		}
		// VR_AGRT_Set(0, 0, 0, 0, 0);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
		// vr_agrt_g = VR_AGRT_Make(kind, VR_AGRT_Ahead(320, 0), repl);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
		G->vr_agrt_g = qc::VR_AGRT_Make (kind, QV (OFS_RETURN), repl);
		// vr_agrt_step = 1;
		G->vr_agrt_step = 1.0f;
		// vr_agrt_until = time + 0.6;
		G->vr_agrt_until = G->time + 0.600000024f;
		// return;
		return;
	}
	// entity g = vr_agrt_g;
	g_ = G->vr_agrt_g.ofs ();
	// if(vr_agrt_step == 1)
	if (G->vr_agrt_step == 1.0f)
	{
		// if(time < vr_agrt_until) { return; }
		if (G->time < G->vr_agrt_until)
		{
			return;
		}
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
		// vr_agrt_shots0 = VR_AGRT_Shots();
		G->vr_agrt_shots0 = qc::VR_AGRT_Shots ();
		// vr_agrt_hits0 = vr_agr_pl_hits;
		G->vr_agrt_hits0 = G->vr_agr_pl_hits;
		// vr_agrt_dmg0 = vr_agr_pl_dmg;
		G->vr_agrt_dmg0 = G->vr_agr_pl_dmg;
		// vr_agrt_step = 2;
		G->vr_agrt_step = 2.0f;
		// vr_agrt_until = time + VR_AGRT_FIGHT;
		G->vr_agrt_until = G->time + G->MIN_CHARMER_DISTANCE_;
		// vr_agrt_dsum = 0;
		G->vr_agrt_dsum = 0.0f;
		// vr_agrt_dn = 0;
		G->vr_agrt_dn = 0.0f;
		// return;
		return;
	}
	// if(vr_agrt_step == 2)
	if (G->vr_agrt_step == 2.0f)
	{
		// if(g.enemy != pl && g.health > 0)
		t0 = E (g_)->enemy.ofs () != pl;
		if (QI (t0))
		{
			t1 = E (g_)->health > 0.0f;
		}
		if (t0 && t1)
		{
			// VR_AGT_Hunt(g); // (always on the player)
			qc::VR_AGT_Hunt (Ent (g_));
		}
		// vr_agrt_dsum = vr_agrt_dsum + vlen(g.origin - pl.origin);
		G->vr_agrt_dsum = G->vr_agrt_dsum + qbi::vlen (E (g_)->origin - E (pl)->origin);
		// vr_agrt_dn = vr_agrt_dn + 1;
		G->vr_agrt_dn = G->vr_agrt_dn + 1.0f;
		// if(time < vr_agrt_until) { return; }
		if (G->time < G->vr_agrt_until)
		{
			return;
		}
		// float c = vr_agrt_case;
		c = G->vr_agrt_case;
		// vr_agrt_res[c * 8] = VR_AGRT_Shots() - vr_agrt_shots0;
		t0 = c * 8.0f;
		F (OFS_RETURN) = qc::VR_AGRT_Shots ();
		qc::ArraySet_vr_agrt_res (t0, F (OFS_RETURN) - G->vr_agrt_shots0);
		// vr_agrt_res[c * 8 + 1] = vr_agr_pl_hits - vr_agrt_hits0;
		qc::ArraySet_vr_agrt_res ((c * 8.0f) + 1.0f, G->vr_agr_pl_hits - G->vr_agrt_hits0);
		// vr_agrt_res[c * 8 + 2] = vr_agr_pl_dmg - vr_agrt_dmg0;
		qc::ArraySet_vr_agrt_res ((c * 8.0f) + 2.0f, G->vr_agr_pl_dmg - G->vr_agrt_dmg0);
		// vr_agrt_res[c * 8 + 7] = vr_agrt_dsum / max(1, vr_agrt_dn); // (its mean distance from you)
		t0 = (c * 8.0f) + 7.0f;
		F (OFS_RETURN) = qbi::max_ (1.0f, G->vr_agrt_dn);
		qc::ArraySet_vr_agrt_res (t0, G->vr_agrt_dsum / F (OFS_RETURN));
		// VR_AGRT_Clear();
		qc::VR_AGRT_Clear ();
		// vr_agrt_killed = 0;
		G->vr_agrt_killed = 0.0f;
		// vr_agrt_step = 3;
		G->vr_agrt_step = 3.0f;
		// vr_agrt_until = time + 0.2; // (what it dropped lands)
		G->vr_agrt_until = G->time + 0.200000003f;
		// return;
		return;
	}
	// if(vr_agrt_step == 3)
	if (G->vr_agrt_step == 3.0f)
	{
		// if(vr_agrt_killed >= VR_AGRT_KILLS)
		if (G->vr_agrt_killed >= G->IID_ANTIGRAV_)
		{
			// vr_agrt_case = vr_agrt_case + 1;
			G->vr_agrt_case = G->vr_agrt_case + 1.0f;
			// vr_agrt_step = 0;
			G->vr_agrt_step = 0.0f;
			// return;
			return;
		}
		// if(vr_agrt_killed == 0)
		if (G->vr_agrt_killed == 0.0f)
		{
			// if(time < vr_agrt_until) { return; }
			if (G->time < G->vr_agrt_until)
			{
				return;
			}
			// VR_AGRT_CountDrops(-1); // (none counted: what lay about before)
			qc::VR_AGRT_CountDrops (-1.0f);
		}
		// for(j = 0; j < 8; j++)
		j = 0.0f;
		for (;;)
		{
			frame.loop ();
			if (!(j < 8.0f))
				break;
			// entity m = VR_AGRT_Make(kind, VR_AGRT_Ahead(260, (j - 3.5) * 48), repl);
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (260.0f, (j - 3.5f) * 48.0f));
			m = qc::VR_AGRT_Make (kind, QV (OFS_RETURN), repl).ofs ();
			// m.vr_agrt_mark = 1;
			Ent (m).set (&qfields::vr_agrt_mark, 1.0f);
			// }
			j = j + 1.0f;
		}
		// vr_agrt_killed = vr_agrt_killed + 8;
		G->vr_agrt_killed = G->vr_agrt_killed + 8.0f;
		// vr_agrt_step = 4;
		G->vr_agrt_step = 4.0f;
		// vr_agrt_until = time + 1;
		G->vr_agrt_until = G->time + 1.0f;
		// return;
		return;
	}
	// if(time < vr_agrt_until) { return; }
	if (G->time < G->vr_agrt_until)
	{
		return;
	}
	// entity e = nextent(world);
	e = bi::nextent (G->world).ofs ();
	// if(vr_agrt_step == 4)
	if (G->vr_agrt_step == 4.0f)
	{
		// float up = 0;
		up = 0.0f;
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.vr_agrt_mark && e.health > 0)
			t0 = E (e)->vr_agrt_mark;
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			if (t0 && t1)
			{
				// T_Damage(e, pl, pl, e.health + 10);
				qc::T_Damage (Ent (e), Ent (pl), Ent (pl), E (e)->health + 10.0f);
				// up = up + (e.health > 0);
				up = up + (E (e)->health > 0.0f);
			}
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// if(up > 0)
		if (up > 0.0f)
		{
			// return; // (again next frame: its plates break at last)
			return;
		}
		// vr_agrt_step = 5;
		G->vr_agrt_step = 5.0f;
		// vr_agrt_until = time + 1.5;
		G->vr_agrt_until = G->time + 1.5f;
		// return;
		return;
	}
	// VR_AGRT_CountDrops(vr_agrt_case);
	qc::VR_AGRT_CountDrops (G->vr_agrt_case);
	// VR_AGRT_Clear();
	qc::VR_AGRT_Clear ();
	// vr_agrt_step = 3;
	G->vr_agrt_step = 3.0f;
	// };
}

// vr_armedrepl_test.qc:620
void VR_AGRT_StepCheck (Str what, float ok)
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_StepCheck);
	// VR_AGT_Check(what, ok);
	qc::VR_AGT_Check (what, ok);
	// vr_agrt_step = vr_agrt_step + 1;
	G->vr_agrt_step = G->vr_agrt_step + 1.0f;
	// vr_agrt_until = time + VR_AGRT_GIVEUP;
	G->vr_agrt_until = G->time + G->VR_MELEE_JUMP_;
	// };
}

// vr_armedrepl_test.qc:626
float VR_AGRT_OnAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_OnAxe);
	float t1 = F (87717); // (read before written on a path: the VM's slot)
	int t0;
	// float() VR_AGRT_OnAxe = { return vr_agrt_g.vr_ag_prop && VR_AG_Class(vr_agrt_g.vr_ag_wid) == VR_AG_CLASS_MELEE; };
	t0 = E (G->vr_agrt_g)->vr_ag_prop.ofs ();
	if (t0)
	{
		t1 = qc::VR_AG_Class (E (G->vr_agrt_g)->vr_ag_wid) == 1.0f;
	}
	return QF (t0) && t1;
}

// vr_armedrepl_test.qc:629
void VR_AGRT_GunAxe ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_GunAxe);
	float timedOut, gunSide, axeSide, gunR, stabbed, dagger, t0, t1, t2;
	int pl, g_, ternary, ternary_77505, gunP, ternary_77507, ternary_77509, b, ternary_77511, d, ternary_77515;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// entity g = vr_agrt_g;
	g_ = G->vr_agrt_g.ofs ();
	// float timedOut = vr_agrt_step > 0 && time > vr_agrt_until;
	t0 = G->vr_agrt_step > 0.0f;
	t1 = G->time > G->vr_agrt_until;
	timedOut = t0 && t1;
	// if(g && g.health > 0 && g.enemy != pl && vr_agrt_step > 0)
	if (g_)
	{
		t0 = E (g_)->health > 0.0f;
	}
	t0 = (QF (g_) && t0) && E (g_)->enemy.ofs () != pl;
	t1 = G->vr_agrt_step > 0.0f;
	if (t0 && t1)
	{
		// VR_AGT_Hunt(g);
		qc::VR_AGT_Hunt (Ent (g_));
	}
	// if(vr_agrt_step == 0)
	if (G->vr_agrt_step == 0.0f)
	{
		// VR_AGRT_Save();
		qc::VR_AGRT_Save ();
		// vr_agrt_home = pl.origin;
		G->vr_agrt_home = E (pl)->origin;
		// VR_AGRT_Set(0, 0, 0, 0, 1);
		qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
		// cvar_set("vr_agrunt_w_dagger", "0"); // (the axe here: the dagger's case after it, steps 6..8)
		bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n0);
		// vr_agrt_g = VR_AGRT_Make(0, VR_AGRT_Ahead(320, 0), TRUE);
		QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
		G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), G->TRUE_);
		// g = vr_agrt_g;
		g_ = G->vr_agrt_g.ofs ();
		// VR_AGT_Check(sprintf("gun and axe: spawned with %s and %s", g.vr_ag_prop.netname, g.vr_ag_prop2.netname),
		bi::sprintf (qstr::gun_and_axe_spawned_with_s,
		             E (E (g_)->vr_ag_prop)->netname.bits (),
		             E (E (g_)->vr_ag_prop2)->netname.bits ());
		// g.vr_ag_gunaxe && g.vr_ag_prop.vr_ag_native && g.vr_ag_prop2.weapon == WID_AXE && g.vr_ag_prop2.vr_ag_left);
		t0 = E (g_)->vr_ag_gunaxe;
		t1 = F (OFS_RETURN);
		t2 = t0 != 0.0f;
		if (QI (t2))
		{
			t2 = E (E (g_)->vr_ag_prop)->vr_ag_native;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop2)->weapon == 2.0f;
		}
		t0 = t0 && t2;
		if (QI (t0))
		{
			t2 = E (E (g_)->vr_ag_prop2)->vr_ag_left;
		}
		qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
		// vr_agrt_step = 1;
		G->vr_agrt_step = 1.0f;
		// vr_agrt_until = time + VR_AGRT_GIVEUP;
		G->vr_agrt_until = G->time + G->VR_MELEE_JUMP_;
		// vr_agrt_shots0 = g.vr_ag_total_shots;
		G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		// return;
		return;
	}
	// if(vr_agrt_step == 1) // at range: the gun fired
	if (G->vr_agrt_step == 1.0f)
	{
		// if(g.vr_ag_total_shots > vr_agrt_shots0 || timedOut)
		if ((E (g_)->vr_ag_total_shots > G->vr_agrt_shots0) || timedOut)
		{
			// makevectors(g.angles);
			bi::makevectors (E (g_)->angles);
			// float gunSide = (g.vr_ag_prop.origin - g.origin) * v_right;
			gunSide = qdot (E (E (g_)->vr_ag_prop)->origin - E (g_)->origin, G->v_right);
			// float axeSide = (g.vr_ag_prop2.origin - g.origin) * v_right;
			axeSide = qdot (E (E (g_)->vr_ag_prop2)->origin - E (g_)->origin, G->v_right);
			// gunSide - axeSide, gunSide, axeSide), gunSide - axeSide > 8);
			bi::sprintf (qstr::gun_and_axe_held_in_their, gunSide - axeSide, gunSide, axeSide);
			qc::VR_AGT_Check (Str (QI (F (OFS_RETURN))), float ((gunSide - axeSide) > 8.0f));
			// VR_AGRT_OnAxe() ? "in use" : "carried"), !VR_AGRT_OnAxe() && !timedOut);
			t0 = qc::VR_AGRT_OnAxe () != 0.0f;
			if (QI (t0))
			{
				ternary = qstr::in_use.id ();
			}
			else
			{
				ternary = qstr::carried.id ();
			}
			t0 = bi::sprintf (qstr::gun_and_axe_at_range_the, E (g_)->vr_ag_total_shots, ternary).bits ();
			t1 = !qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// setorigin(g, VR_AGRT_Ahead(56, 0)); // (up close)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (56.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			// vr_agrt_shots0 = g.vr_ag_strikes;
			G->vr_agrt_shots0 = E (g_)->vr_ag_strikes;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 2) // up close: the axe swung
	if (G->vr_agrt_step == 2.0f)
	{
		// if((VR_AGRT_OnAxe() && g.vr_ag_strikes > vr_agrt_shots0) || timedOut)
		t0 = qc::VR_AGRT_OnAxe ();
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = E (g_)->vr_ag_strikes > G->vr_agrt_shots0;
		}
		if ((t0 && t1) || timedOut)
		{
			// g.vr_agr_switches), !timedOut);
			bi::sprintf (qstr::gun_and_axe_up_close_the, E (g_)->vr_ag_strikes, E (g_)->vr_agr_switches);
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (!timedOut));
			// setorigin(g, VR_AGRT_Ahead(330, 0)); // (backed off)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (330.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			// vr_agrt_shots0 = g.vr_ag_total_shots;
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 3) // backed off: the gun again
	if (G->vr_agrt_step == 3.0f)
	{
		// if((!VR_AGRT_OnAxe() && g.vr_ag_total_shots > vr_agrt_shots0) || timedOut)
		t0 = !qc::VR_AGRT_OnAxe ();
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_total_shots > G->vr_agrt_shots0;
		}
		if ((t0 && t1) || timedOut)
		{
			// g.vr_ag_total_shots, g.vr_agr_switches), !timedOut);
			bi::sprintf (qstr::gun_and_axe_backed_off_the, E (g_)->vr_ag_total_shots, E (g_)->vr_agr_switches);
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (!timedOut));
			// VR_AGRT_Remove(g);
			qc::VR_AGRT_Remove (Ent (g_));
			// VR_AGRT_Set(1, 0, 0, 0, 1);
			qc::VR_AGRT_Set (1.0f, 0.0f, 0.0f, 0.0f, 1.0f);
			// vr_agrt_g = VR_AGRT_Make(0, VR_AGRT_Ahead(320, 0), TRUE);
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
			G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), G->TRUE_);
			// g = vr_agrt_g;
			g_ = G->vr_agrt_g.ofs ();
			// if(g.vr_ag_prop.weapon == WID_SHOTGUN || g.vr_ag_prop.weapon == WID_NAILPISTOL)
			t0 = E (E (g_)->vr_ag_prop)->weapon == 4.0f;
			if (!QI (t0))
			{
				t1 = E (E (g_)->vr_ag_prop)->weapon == 29.0f;
			}
			if (t0 || t1)
			{
				// g.vr_ag_prop.weaponinst.wi_clip = 0;
				Ent (E (E (g_)->vr_ag_prop)->weaponinst).set (&qfields::wi_clip, 0.0f);
				// g.vr_ag_reserve = 0;
				Ent (g_).set (&qfields::vr_ag_reserve, 0.0f);
			}
			// return;
		}
		return;
	}
	// if(vr_agrt_step == 4)
	if (G->vr_agrt_step == 4.0f)
	{
		// if((VR_AGRT_OnAxe() && !g.vr_ag_prop2) || timedOut)
		t0 = qc::VR_AGRT_OnAxe ();
		t1 = t0 != 0.0f;
		if (QI (t1))
		{
			t1 = QCPP_ENOT (E (g_)->vr_ag_prop2);
		}
		if ((t0 && t1) || timedOut)
		{
			// g.vr_ag_prop ? g.vr_ag_prop.netname : "nothing", vlen(g.origin - pl.origin)), VR_AGRT_OnAxe() && !timedOut);
			if (E (g_)->vr_ag_prop)
			{
				ternary_77505 = E (E (g_)->vr_ag_prop)->netname.id ();
			}
			else
			{
				ternary_77505 = qstr::nothing.id ();
			}
			F (OFS_RETURN) = qbi::vlen (E (g_)->origin - E (pl)->origin);
			t0 = bi::sprintf (qstr::gun_and_axe_its_gun_spent, ternary_77505, F (OFS_RETURN)).bits ();
			t1 = qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// VR_AGT_ClearWeapons(); // (its spent gun)
			qc::VR_AGT_ClearWeapons ();
			// makevectors(g.angles);
			bi::makevectors (E (g_)->angles);
			// CreateThrownWeapon(g, WID_SHOTGUN, 0, WeaponInst_New(VR_AG_ClipSize(WID_SHOTGUN)), g.origin + v_right * 40 + '0 0 8',
			I (OFS_RETURN) = qc::WeaponInst_New (qc::VR_AG_ClipSize (4.0f)).ofs ();
			// '0 0 0', '0 0 0', '0 0 0', FALSE, FALSE, 0);
			F (54559) = G->cVR_OffHand;
			F (54562) = G->cVR_OffHand;
			F (54605) = 0.0f;
			QCALL (qc::CreateThrownWeapon,
			       g_,
			       4.0f,
			       0.0f,
			       F (OFS_RETURN),
			       (E (g_)->origin + (G->v_right * 40.0f)) + glm::vec3 (0.0f, 0.0f, 8.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f),
			       glm::vec3 (0.0f, 0.0f, 0.0f));
			// setorigin(pl, VR_AGRT_Ahead(-250, 0));
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (-250.0f, 0.0f));
			bi::setorigin (Ent (pl), QV (OFS_RETURN));
			// vr_agrt_shots0 = g.vr_ag_pickups;
			G->vr_agrt_shots0 = E (g_)->vr_ag_pickups;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 5)
	if (G->vr_agrt_step == 5.0f)
	{
		// if(g.vr_ag_pickups > vr_agrt_shots0 || timedOut)
		if ((E (g_)->vr_ag_pickups > G->vr_agrt_shots0) || timedOut)
		{
			// entity gunP = VR_AG_Class(g.vr_ag_wid) == VR_AG_CLASS_MELEE ? g.vr_ag_prop2 : g.vr_ag_prop;
			t0 = qc::VR_AG_Class (E (g_)->vr_ag_wid) == 1.0f;
			if (QI (t0))
			{
				ternary_77507 = E (g_)->vr_ag_prop2.ofs ();
			}
			else
			{
				ternary_77507 = E (g_)->vr_ag_prop.ofs ();
			}
			gunP = ternary_77507;
			// float gunR = g.vr_ag_prop2 && gunP.weapon == WID_SHOTGUN && !gunP.vr_ag_left; // (the gun in its right hand)
			t0 = E (g_)->vr_ag_prop2.bits ();
			if (QI (t0))
			{
				t1 = E (gunP)->weapon == 4.0f;
			}
			gunR = (t0 && t1) && !E (gunP)->vr_ag_left;
			// g.vr_ag_prop.netname, g.vr_ag_prop2 ? g.vr_ag_prop2.netname : "nothing"), gunR && !timedOut);
			t0 = E (g_)->vr_ag_prop.bits ();
			if (E (g_)->vr_ag_prop2)
			{
				ternary_77509 = E (E (g_)->vr_ag_prop2)->netname.id ();
			}
			else
			{
				ternary_77509 = qstr::nothing.id ();
			}
			t0 = bi::sprintf (qstr::gun_and_axe_a_gun_lying, E (g_)->vr_ag_pickups, E (QI (t0))->netname.bits (), ternary_77509)
			         .bits ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (gunR && (!timedOut)));
			// VR_AGRT_Remove(g);
			qc::VR_AGRT_Remove (Ent (g_));
			// setorigin(pl, vr_agrt_home);
			bi::setorigin (Ent (pl), G->vr_agrt_home);
			// cvar_set("vr_agrunt_w_axe", "0");
			bi::cvar_set (qstr::vr_agrunt_w_axe, qstr::n0);
			// cvar_set("vr_agrunt_w_dagger", "1");
			bi::cvar_set (qstr::vr_agrunt_w_dagger, qstr::n1);
			// VR_AGRT_Set(0, 0, 0, 0, 1);
			qc::VR_AGRT_Set (0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
			// vr_agrt_g = VR_AGRT_Make(0, VR_AGRT_Ahead(320, 0), TRUE);
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (320.0f, 0.0f));
			G->vr_agrt_g = qc::VR_AGRT_Make (0.0f, QV (OFS_RETURN), G->TRUE_);
			// g = vr_agrt_g;
			g_ = G->vr_agrt_g.ofs ();
			// entity b = g.vr_ag_prop2;
			b = E (g_)->vr_ag_prop2.ofs ();
			// VR_AGT_Check(sprintf("gun and dagger: spawned with %s and %s", g.vr_ag_prop.netname, b.netname),
			bi::sprintf (qstr::gun_and_dagger_spawned_with_s, E (E (g_)->vr_ag_prop)->netname.bits (), E (b)->netname.bits ());
			// g.vr_ag_gunaxe && g.vr_ag_prop.vr_ag_native && b.weapon == WID_SWORD &&
			t0 = E (g_)->vr_ag_gunaxe;
			t1 = F (OFS_RETURN);
			t2 = t0 != 0.0f;
			if (QI (t2))
			{
				t2 = E (E (g_)->vr_ag_prop)->vr_ag_native;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = E (b)->weapon == 13.0f;
			}
			t0 = t0 && t2;
			if (QI (t0))
			{
				// VR_ADMelee_Kind(b.weaponflags) == VR_SWORDKIND_DAGGER && b.vr_ag_left && !g.vr_ag_prop.vr_ag_left);
				F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (b)->weaponflags);
				t2 = F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
			}
			t0 = t0 && t2;
			t2 = E (b)->vr_ag_left;
			t0 = t0 && t2;
			if (QI (t0))
			{
				t2 = !E (E (g_)->vr_ag_prop)->vr_ag_left;
			}
			qc::VR_AGT_Check (Str (QI (t1)), float (t0 && t2));
			// vr_agrt_shots0 = g.vr_ag_total_shots;
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 6) // at range: the gun fired
	if (G->vr_agrt_step == 6.0f)
	{
		// if(g.vr_ag_total_shots > vr_agrt_shots0 || timedOut)
		if ((E (g_)->vr_ag_total_shots > G->vr_agrt_shots0) || timedOut)
		{
			// g.vr_ag_total_shots, VR_AGRT_OnAxe() ? "in use" : "carried"), !VR_AGRT_OnAxe() && !timedOut);
			t0 = qc::VR_AGRT_OnAxe () != 0.0f;
			if (QI (t0))
			{
				ternary_77511 = qstr::in_use.id ();
			}
			else
			{
				ternary_77511 = qstr::carried.id ();
			}
			t0 = bi::sprintf (qstr::gun_and_dagger_at_range_the, E (g_)->vr_ag_total_shots, ternary_77511).bits ();
			t1 = !qc::VR_AGRT_OnAxe ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (t1 && (!timedOut)));
			// setorigin(g, VR_AGRT_Ahead(56, 0)); // (up close)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (56.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			// vr_agrt_shots0 = g.vr_ag_strikes;
			G->vr_agrt_shots0 = E (g_)->vr_ag_strikes;
			// vr_agrt_dmg0 = -1; // (the damage dealt you when the dagger comes out)
			G->vr_agrt_dmg0 = -1.0f;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 7) // up close: the dagger drawn, swung, and it hits
	if (G->vr_agrt_step == 7.0f)
	{
		// if(VR_AGRT_OnAxe() && vr_agrt_dmg0 < 0)
		t0 = qc::VR_AGRT_OnAxe ();
		if (t0 && (G->vr_agrt_dmg0 < 0.0f))
		{
			// vr_agrt_dmg0 = vr_ag_player_dmg;
			G->vr_agrt_dmg0 = G->vr_ag_player_dmg;
		}
		// float stabbed = VR_AGRT_OnAxe() && vr_agrt_dmg0 >= 0 && g.vr_ag_strikes > vr_agrt_shots0 &&
		t0 = qc::VR_AGRT_OnAxe ();
		t1 = G->vr_agrt_dmg0 >= 0.0f;
		t0 = (t0 && t1) && E (g_)->vr_ag_strikes > G->vr_agrt_shots0;
		// vr_ag_player_dmg > vr_agrt_dmg0;
		t1 = G->vr_ag_player_dmg > G->vr_agrt_dmg0;
		stabbed = t0 && t1;
		// if(stabbed || timedOut)
		if (stabbed || timedOut)
		{
			// entity d = g.vr_ag_prop;
			d = E (g_)->vr_ag_prop.ofs ();
			// float dagger = d.weapon == WID_SWORD && VR_ADMelee_Kind(d.weaponflags) == VR_SWORDKIND_DAGGER;
			t0 = E (d)->weapon == 13.0f;
			if (QI (t0))
			{
				F (OFS_RETURN) = qc::VR_ADMelee_Kind (E (d)->weaponflags);
				t1 = F (OFS_RETURN) == G->IID_EMPATHY_SHIELDS_;
			}
			dagger = t0 && t1;
			// d.netname, g.vr_ag_strikes - vr_agrt_shots0, vr_ag_player_dmg - max(0, vr_agrt_dmg0), g.vr_agr_switches),
			t0 = E (g_)->vr_ag_strikes - G->vr_agrt_shots0;
			F (OFS_RETURN) = qbi::max_ (0.0f, G->vr_agrt_dmg0);
			// dagger && !timedOut);
			t0 = bi::sprintf (qstr::gun_and_dagger_up_close_the,
			                  E (d)->netname.bits (),
			                  t0,
			                  G->vr_ag_player_dmg - F (OFS_RETURN),
			                  E (g_)->vr_agr_switches)
			         .bits ();
			qc::VR_AGRT_StepCheck (Str (QI (t0)), float (dagger && (!timedOut)));
			// setorigin(g, VR_AGRT_Ahead(330, 0)); // (backed off)
			QSETV (OFS_RETURN, qc::VR_AGRT_Ahead (330.0f, 0.0f));
			bi::setorigin (Ent (g_), QV (OFS_RETURN));
			// vr_agrt_shots0 = g.vr_ag_total_shots;
			G->vr_agrt_shots0 = E (g_)->vr_ag_total_shots;
		}
		// return;
		return;
	}
	// if(vr_agrt_step == 8) // backed off: the gun again, the dagger carried in its left hand
	if (G->vr_agrt_step == 8.0f)
	{
		// if((!VR_AGRT_OnAxe() && g.vr_ag_total_shots > vr_agrt_shots0) || timedOut)
		t0 = !qc::VR_AGRT_OnAxe ();
		if (QI (t0))
		{
			t1 = E (g_)->vr_ag_total_shots > G->vr_agrt_shots0;
		}
		if ((t0 && t1) || timedOut)
		{
			// g.vr_ag_total_shots, g.vr_agr_switches, g.vr_ag_prop2.vr_ag_left ? "in its left hand" : "elsewhere"),
			if (E (E (g_)->vr_ag_prop2)->vr_ag_left != 0.0f)
			{
				ternary_77515 = qstr::in_its_left_hand.id ();
			}
			else
			{
				ternary_77515 = qstr::elsewhere.id ();
			}
			bi::sprintf (qstr::gun_and_dagger_backed_off_the, E (g_)->vr_ag_total_shots, E (g_)->vr_agr_switches, ternary_77515);
			// g.vr_ag_prop2.vr_ag_left && !timedOut);
			t0 = E (E (g_)->vr_ag_prop2)->vr_ag_left;
			qc::VR_AGRT_StepCheck (Str (QI (F (OFS_RETURN))), float (t0 && (!timedOut)));
			// VR_AGRT_Remove(g);
			qc::VR_AGRT_Remove (Ent (g_));
			// setorigin(pl, vr_agrt_home);
			bi::setorigin (Ent (pl), G->vr_agrt_home);
			// VR_AGRT_Restore();
			qc::VR_AGRT_Restore ();
			// cvar_set("vr_agrunt_test", "0");
			bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
		}
		// return;
		return;
	}
	// };
}

// vr_armedrepl_test.qc:794
void VR_AGRT_Census ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Census);
	float live, armed, native, varied, waiting, pending, humans, lh, t0, t1;
	int pl, e;
	// entity pl = vr_agt_player;
	pl = G->vr_agt_player.ofs ();
	// if(vr_agrt_step == 0)
	if (G->vr_agrt_step == 0.0f)
	{
		// vr_agrt_until = time + 3; // (the map's monsters down on their floors, its replacements rolled)
		G->vr_agrt_until = G->time + 3.0f;
		// vr_agrt_step = 1;
		G->vr_agrt_step = 1.0f;
		// return;
		return;
	}
	// if(time < vr_agrt_until) { return; }
	if (G->time < G->vr_agrt_until)
	{
		return;
	}
	// if(vr_agrt_step == 1)
	if (G->vr_agrt_step == 1.0f)
	{
		// float live = 0;
		live = 0.0f;
		// float armed = 0;
		armed = 0.0f;
		// float native = 0;
		native = 0.0f;
		// float varied = 0;
		varied = 0.0f;
		// float waiting = 0;
		waiting = 0.0f;
		// float pending = 0;
		pending = 0.0f;
		// float humans = 0;
		humans = 0.0f;
		// float lh = 7; // (the loadouts' and armour's hash, in edict order: the map content seed's check, vr_fresh_map_seeds)
		lh = 7.0f;
		// entity e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if(e.MG_deferred)
			if (E (e)->MG_deferred != 0.0f)
			{
				// waiting = waiting + 1;
				waiting = waiting + 1.0f;
				// else if((e.flags & FL_MONSTER) && e.health > 0)
			}
			else
			{
				t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
				t1 = t0 != 0.0f;
				if (QI (t1))
				{
					t1 = E (e)->health > 0.0f;
				}
				if (t0 && t1)
				{
					// live = live + 1;
					live = live + 1.0f;
					// lh = VR_AGR_Mod(lh * 31 + e.weapon * 7 + e.weapon2 * 13 + e.vr_ar_type * 5 + VR_AGR_Mod(e.vr_ar_mask, 1021), 30011);
					t0 = (lh * 31.0f) + (E (e)->weapon * 7.0f);
					t0 = t0 + (E (e)->weapon2 * 13.0f);
					t1 = E (e)->vr_ar_type * 5.0f;
					t0 = t0 + t1;
					lh = qc::VR_AGR_Mod (t0 + qc::VR_AGR_Mod (E (e)->vr_ar_mask, 1021.0f), 30011.0f);
					// humans = humans + (e.classname == "monster_army" || e.classname == "monster_enforcer");
					t0 = QCPP_SEQ (E (e)->classname, qstr::monster_army);
					if (!QI (t0))
					{
						t1 = QCPP_SEQ (E (e)->classname, qstr::monster_enforcer);
					}
					humans = humans + (t0 || t1);
					// if(e.vr_agr)
					if (E (e)->vr_agr != 0.0f)
					{
						// armed = armed + 1;
						armed = armed + 1.0f;
						// native = native + VR_AGR_NativeAlone(e);
						native = native + qc::VR_AGR_NativeAlone (Ent (e));
						// varied = varied + !VR_AGR_NativeAlone(e);
						t0 = !qc::VR_AGR_NativeAlone (Ent (e));
						varied = varied + t0;
						// pending = pending + e.vr_agr_pending;
						pending = pending + E (e)->vr_agr_pending;
					}
					// e = nextent(e);
				}
			}
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// killed_monsters));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::map_s_monsters_g_live_g, G->mapname, G->total_monsters, live, waiting, G->killed_monsters)
		        .bits ())));
		// native, varied, pending));
		qc::VR_AGT_Print (Str (QI (
		    bi::sprintf (qstr::map_s_grunts_and_enforcers_g, G->mapname, humans, armed, native, varied, pending).bits ())));
		// VR_AGT_Print(sprintf("map %s: loadouts hash %g (map seed %g)", mapname, lh, vr_map_content_seed));
		qc::VR_AGT_Print (
		    Str (QI (bi::sprintf (qstr::map_s_loadouts_hash_g_map, G->mapname, lh, G->vr_map_content_seed).bits ())));
		// e = nextent(world);
		e = bi::nextent (G->world).ofs ();
		// while(e)
		for (;;)
		{
			frame.loop ();
			if (!e)
				break;
			// if((e.flags & FL_MONSTER) && e.health > 0 && !e.MG_deferred)
			t0 = (float)((int)E (e)->flags & (int)G->FL_MONSTER_);
			t1 = t0 != 0.0f;
			if (QI (t1))
			{
				t1 = E (e)->health > 0.0f;
			}
			t0 = t0 && t1;
			if (QI (t0))
			{
				t1 = !E (e)->MG_deferred;
			}
			if (t0 && t1)
			{
				// T_Damage(e, pl, pl, e.health + 100);
				qc::T_Damage (Ent (e), Ent (pl), Ent (pl), E (e)->health + 100.0f);
			}
			// e = nextent(e);
			e = bi::nextent (Ent (e)).ofs ();
		}
		// }
		// vr_agrt_until = time + 2;
		G->vr_agrt_until = G->time + 2.0f;
		// vr_agrt_step = 2;
		G->vr_agrt_step = 2.0f;
		// return;
		return;
	}
	// VR_AGT_Print(sprintf("map %s: killed %g of %g", mapname, killed_monsters, total_monsters));
	qc::VR_AGT_Print (
	    Str (QI (bi::sprintf (qstr::map_s_killed_g_of_g, G->mapname, G->killed_monsters, G->total_monsters).bits ())));
	// cvar_set("vr_agrunt_test", "0");
	bi::cvar_set (qstr::vr_agrunt_test, qstr::n0);
	// };
}

// vr_armedrepl_test.qc:858
void VR_AGRT_Frame (float t)
{
	const FnFrame frame (fnum::VR_AGRT_Frame);
	// if(t == 70) { VR_AGRT_Stats(); }
	if (t == 70.0f)
	{
		qc::VR_AGRT_Stats ();
		// };
		return;
	}
	// else if(t == 71) { VR_AGRT_Balance(); }
	if (t == 71.0f)
	{
		qc::VR_AGRT_Balance ();
		// };
		return;
	}
	// else if(t == 72) { VR_AGRT_GunAxe(); }
	if (t == 72.0f)
	{
		qc::VR_AGRT_GunAxe ();
		// };
		return;
	}
	// else if(t == 73) { VR_AGRT_Census(); }
	if (t == 73.0f)
	{
		qc::VR_AGRT_Census ();
	}
	// };
}

// vr_armedrepl_test.qc:867
void VR_AGRT_Begin ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::VR_AGRT_Begin);
	float i;
	// vr_agrt_step = 0;
	G->vr_agrt_step = 0.0f;
	// vr_agrt_case = 0;
	G->vr_agrt_case = 0.0f;
	// vr_agrt_g = world;
	G->vr_agrt_g = G->world;
	// for(i = 0; i < 32; i++)
	i = 0.0f;
	for (;;)
	{
		frame.loop ();
		if (!(i < 32.0f))
			break;
		// vr_agrt_res[i] = 0;
		qc::ArraySet_vr_agrt_res (i, 0.0f);
		// }
		i = i + 1.0f;
	}
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ArraySet_vr_agrt_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agrt_keep (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void ArrayGet_vr_agrt_keep ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agrt_keep (F (OFS_PARM0));
}
void ArrayGet_vr_agrt_res ()
{
	float* const qg = qcvm->globals;
	qc::ArrayGet_vr_agrt_res (F (OFS_PARM0));
}
void ArraySet_vr_agrt_res ()
{
	float* const qg = qcvm->globals;
	qc::ArraySet_vr_agrt_res (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGRT_CvarName ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRT_CvarName (F (OFS_PARM0)).id ();
}
void VR_AGRT_Save ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Save ();
	QCPP_DONEG ();
}
void VR_AGRT_Restore ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Restore ();
	QCPP_DONEG ();
}
void VR_AGRT_Set ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Set (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3), F (OFS_PARM4));
	QCPP_DONEG ();
}
void VR_AGRT_Roll ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Roll (F (OFS_PARM0), F (OFS_PARM1), F (OFS_PARM2));
	QCPP_DONEG ();
}
void VR_AGRT_Share ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Share (Str (I (OFS_PARM0)), F (OFS_PARM1), F (OFS_PARM2), F (OFS_PARM3));
	QCPP_DONEG ();
}
void VR_AGRT_Own ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Own (F (OFS_PARM0), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGRT_Make ()
{
	float* const qg = qcvm->globals;
	I (OFS_RETURN) = qc::VR_AGRT_Make (F (OFS_PARM0), QV (OFS_PARM1), F (OFS_PARM2)).ofs ();
}
void VR_AGRT_Ahead ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::VR_AGRT_Ahead (F (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void VR_AGRT_Remove ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Remove (Ent (I (OFS_PARM0)));
	QCPP_DONEG ();
}
void VR_AGRT_Stats ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Stats ();
	QCPP_DONEG ();
}
void VR_AGRT_Clear ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Clear ();
	QCPP_DONEG ();
}
void VR_AGRT_Shots ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRT_Shots ();
}
void VR_AGRT_CountDrops ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_CountDrops (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGRT_Balance ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Balance ();
	QCPP_DONEG ();
}
void VR_AGRT_StepCheck ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_StepCheck (Str (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void VR_AGRT_OnAxe ()
{
	float* const qg = qcvm->globals;
	F (OFS_RETURN) = qc::VR_AGRT_OnAxe ();
}
void VR_AGRT_GunAxe ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_GunAxe ();
	QCPP_DONEG ();
}
void VR_AGRT_Census ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Census ();
	QCPP_DONEG ();
}
void VR_AGRT_Frame ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Frame (F (OFS_PARM0));
	QCPP_DONEG ();
}
void VR_AGRT_Begin ()
{
	float* const qg = qcvm->globals;
	qc::VR_AGRT_Begin ();
	QCPP_DONEG ();
}
} // namespace qct

#endif // QVR_TESTS
